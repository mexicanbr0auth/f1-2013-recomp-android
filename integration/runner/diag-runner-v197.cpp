// Diagnostic entry harness for already-translated PPC programs.
#include "ppc_recomp_shared.h"
#include "ppc-diagnostic-launcher.h"
#include "guest-module.h"
#include "guest-virtual-memory.h"
#include "xbox-memory-imports.h"
#include "runtime-services.h"
#include "xbox-thread-runtime.h"
#include "xbox-physical-memory.h"
#include "xenos_vk/xenos_device.h"
#include "xenos_vk/vulkan_device.h"
#include "xenos_vk/vulkan_queue_fence.h"
#include "runner_vulkan_bridge.h"
#include "f1_draw_integration.h"
#include <algorithm>
#include <csignal>
#include <cstring>
#include <chrono>
#include <fstream>
#include <array>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <tuple>
#include <dlfcn.h>
#include <ucontext.h>
#include <linux/perf_event.h>
#include <linux/hw_breakpoint.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <cerrno>
#include <sys/syscall.h>
#include <unistd.h>
#include <memory>
#include <map>
#include <stdexcept>
#include <mutex>
#include <unordered_map>
#include <vector>
#include <sys/mman.h>
#include "f1_input_audio_pure.h"  // v197: IPC input + conversao audio + ring
#include "xenos_draw/f1_log_gate.h"  // r58: log verboso opt-in (F1_DIAG_VERBOSE)
#if defined(__linux__)
#include <execinfo.h>  // r51c fault diag v2
#include <pthread.h>
#endif

static GuestArena* guest_arena = nullptr;

// r58perf guest/HLE fast (device v237: ~2365 HLE/swap v235; stall
// STALL_HLE_TOP = RtlEnter/LeaveCriticalSection + KeTlsGetValue).
// Custos legados por chamada: KeTlsGet/Set = mutex global de slots +
// mutex da arena (read/write_be32 com scan de permissoes); sync dos
// campos guest da CS = 3 write_be32 = 3 locks da arena por transicao
// enter/leave, contendendo com read_guest/worker. Fast: mascara
// atomica de slots TLS + load/store BE direto na pagina guest (mesmo
// acesso plain que o wrapper do titulo faz nos campos da CS e no TLS
// da thread corrente, alocados RW e vivos enquanto a CS/thread vive).
// Rollback F1_R58_HLE_FAST=0 = legado exato (mutexes+validacao).
static bool r58_hle_fast_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R58_HLE_FAST");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
static void r58_direct_write_be32(uint32_t address, uint32_t value) {
    uint32_t be = __builtin_bswap32(value);
    std::memcpy(guest_arena->base() + address, &be, sizeof(be));
}
static uint32_t r58_direct_read_be32(uint32_t address) {
    uint32_t be = 0;
    std::memcpy(&be, guest_arena->base() + address, sizeof(be));
    return __builtin_bswap32(be);
}

// ---- v197: contadores de diagnostico (STALL_DIAG) + filesDir ----
// filesDir = diretorio do XEX (argv[2]); no aparelho o XEX fica na raiz do
// filesDir do app, ao lado de input.state/audio.cfg/runner.log.
static std::string runner_files_dir;
static std::atomic<uint64_t> diag_hle_calls{0};
static std::atomic<uint64_t> diag_pm4_ib{0};
static std::atomic<uint64_t> diag_pm4_ib_dwords{0};
static std::atomic<uint64_t> diag_pm4_type3{0};
static std::atomic<uint64_t> diag_pm4_draw_packets{0};
static std::atomic<uint64_t> diag_swap_count{0};
// Rodada14 frente D (flicker rosa): VdSwap é a fronteira de present real
// do título; a integração PM4 latcha o snapshot de present no primeiro
// draw front após o swap (ver runner_vulkan_bridge.h). Ponteiro setado na
// inicialização do draw (host Android ou estado headless da VM).
static std::atomic<F1SharedFrameState*> diag_shared_frame{nullptr};
static const auto r51c_process_t0 = std::chrono::steady_clock::now();
static uint64_t diag_note_vd_swap() {
    const uint64_t count =
        diag_swap_count.fetch_add(1, std::memory_order_relaxed) + 1;
    // r51c: boot tempo-ate-menu proxy (swap176/250/300, r49c), elapsed
    // desde o 1o swap e desde o start do processo (init estatico).
    // Rollback F1_R51C_BOOT_LOG=0. So log, sem semantica.
    if (count == 1 || count == 176 || count == 250 || count == 300 ||
        count == 350) {
        static const bool r51c_boot = [] {
            const char* e = std::getenv("F1_R51C_BOOT_LOG");
            return !e || std::strcmp(e, "0") != 0;
        }();
        static std::atomic<int64_t> r51c_first_swap_ms{-1};
        if (r51c_boot) {
            const int64_t now_ms = std::chrono::duration_cast<
                std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - r51c_process_t0).count();
            int64_t first = r51c_first_swap_ms.load(
                std::memory_order_relaxed);
            if (count == 1) {
                r51c_first_swap_ms.store(now_ms,
                    std::memory_order_relaxed);
                first = now_ms;
            }
            std::fprintf(stderr,
                "R51C_BOOT swap=%llu elapsed_ms=%lld since_first_swap_ms=%lld\n",
                static_cast<unsigned long long>(count),
                static_cast<long long>(now_ms),
                static_cast<long long>(first >= 0 ? now_ms - first : 0));
            std::fflush(stderr);
        }
    }
    if (F1SharedFrameState* shared =
            diag_shared_frame.load(std::memory_order_acquire))
        shared->swap_count.fetch_add(1, std::memory_order_release);
    return count;
}
static std::atomic<uint64_t> diag_wait_polls{0};
static std::atomic<uint64_t> diag_threads_entered{0};
static std::atomic<int64_t> diag_last_hle_ms{0};
static std::atomic<int64_t> diag_last_pm4_ms{0};
static std::atomic<int64_t> diag_last_draw_ms{0};
static std::atomic<int64_t> diag_last_swap_ms{0};
static std::atomic<int64_t> diag_last_wait_ms{0};
static std::atomic<int64_t> diag_last_audio_ms{0};
static std::atomic<uint32_t> diag_last_wait_addr{0};
static std::atomic<uint32_t> diag_last_wait_value{0};
static int64_t diag_now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}
static void f1_v197_start_stall_diag();  // definido no bloco v197 abaixo
static std::array<std::atomic<uint32_t>, 128> watched_guest_store_addresses{};
static std::atomic<uint32_t> watched_guest_store_count{0};
static std::atomic<uintptr_t> list_watch_host_page{0};
static std::atomic<uint32_t> list_watch_armed{0};
static std::atomic<int> list_hw_watch_fd{-1};
static thread_local PPCContext* active_context = nullptr;
static std::atomic<uint64_t> v174_list_store_sequence{0};

static void f1_v187_emit_overlap(const char*, uint8_t*, uint32_t, uint32_t, uint32_t);

// rodada13 crash pos-fence: guest morre em sub_824B4200 (dest=NULL+176)
// chamado de sub_824B81D0 com r3=[global 0x83364410 +304] (getter
// sub_827878E8) e byte global+2132 != 0; caller sub_824C3E50. Trace
// env-gated (F1_R13_TRACE=1) das funcoes que inicializam +300/+304
// (sub_827996D0), o flag +2132 (init grande sub_827AC2F8), o ctor do
// global (sub_827991A8) e a fila de apresentacao do kernel guest
// (sub_82B15F20=VdSwap guest, sub_82B15DF0=vblank drain). Override
// forte das weak aliases; sem env so repassa p/ __imp__.
// rodada14 frente A: F1_DIAG_WAIT=1 loga criacao/sinalizacao/resume de
// objetos de sincronizacao e entrada/saida de waits longos com tid+lr,
// p/ montar a cadeia de espera do loading (quem cria, quem deveria
// sinalizar, quem espera). So log; nenhuma mudanca de semantica.
static bool diag_wait_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_DIAG_WAIT");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
// rodada14: dump dos enderecos de codigo na stack guest (cadeia de
// chamadores aproximada) no primeiro WAIT_LONG de cada espera.
static void diag_dump_guest_stack(const char* tag, uint32_t r1) {
    if (!diag_wait_enabled() || !guest_arena || !r1) return;
    std::fprintf(stderr, "DIAG_WAIT stack %s tid=%u r1=0x%08x code:",
        tag, f1_thread_runtime::GuestThread::current_thread_id(), r1);
    int shown = 0;
    for (uint32_t off = 0; off < 1024 && shown < 40; off += 4) {
        uint32_t w = 0;
        if (!guest_arena->read_be32(r1 + off, w)) break;
        if (w >= 0x82000000u && w < 0x84000000u) {
            std::fprintf(stderr, " +%u=%08x", off, w);
            ++shown;
        }
    }
    std::fprintf(stderr, "\n");
    std::fflush(stderr);
}
// rodada14: amostrador de PC host p/ threads guest em spin sem HLE
// (Update Task/core_4_low). SIGUSR2 so com F1_DIAG_WAIT=1; handler so
// grava RIP/pc em atomicos. dladdr no snapshot resolve sub_XXXXXXXX.
// rodada16 frente A: arrays p/ tids altos (Bink Snd/IO passa de 6000) e
// handler via TLS (busca linear em 8192 nao achava tid>=8192 e custava
// no caminho do sinal).
static std::array<std::atomic<long>, 262144> diag_host_tid_by_guest{};
static std::array<std::atomic<uintptr_t>, 262144> diag_sample_pc{};
static std::array<std::atomic<uint64_t>, 262144> diag_sample_count{};
static thread_local uint32_t diag_tls_guest_tid = 0;
static std::array<std::atomic<PPCContext*>, 262144> diag_ctx_by_guest{};
static void diag_sample_handler(int, siginfo_t*, void* raw) {
    uintptr_t sample_pc_addr = 0;
    if (raw) {
        auto* uctx = static_cast<ucontext_t*>(raw);
#if defined(__x86_64__)
        sample_pc_addr =
            static_cast<uintptr_t>(uctx->uc_mcontext.gregs[REG_RIP]);
#elif defined(__aarch64__)
        sample_pc_addr = static_cast<uintptr_t>(uctx->uc_mcontext.pc);
#endif
    }
    const uint32_t tid = diag_tls_guest_tid;
    if (tid && tid < diag_sample_pc.size()) {
        diag_sample_pc[tid].store(sample_pc_addr, std::memory_order_relaxed);
        diag_sample_count[tid].fetch_add(1, std::memory_order_relaxed);
    }
}
static void diag_sample_install() {
    if (!diag_wait_enabled()) return;
    static std::atomic<bool> installed{false};
    if (installed.exchange(true, std::memory_order_relaxed)) return;
    struct sigaction action{};
    action.sa_sigaction = diag_sample_handler;
    action.sa_flags = SA_SIGINFO;
    sigemptyset(&action.sa_mask);
    (void)sigaction(SIGUSR2, &action, nullptr);
}
// rodada16 frente B: F1_R16B=1 remove caps dos dumps de scheduler/job
// e loga XMsg/XamTaskSchedule por chamada (quem deveria despachar o
// job pos-video). So log env-gated, sem mudanca de semantica.
static bool r16b_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R16B");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
// rodada16 frente B A/B: F1_R16B_XMSG_OK=1 faz XMsg p/ app 0xfa
// (UI do sistema, msg 0x7001a/1b no sting) retornar sucesso em vez de
// 1167. So p/ discriminar gate de UI; default inalterado.
static bool r16b_xmsg_ok() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R16B_XMSG_OK");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
// rodada18 frente A diag (F1_R18A=1): produtor dos eventos do Update
// Task (tid3, WAIT_MULTI count=2). Registra os handles desse wait e
// loga Set/Clear deles (throttle) + enter/exit do wait + stack guest
// na criacao dos handles 0x180..0x1a0 (janela do trio 195/196/197).
// So log env-gated, sem mudanca de semantica.
static bool r18a_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R18A");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
static std::array<std::atomic<uint32_t>, 8> r18a_watched{};
static void r18a_watch(uint32_t handle) {
    for (auto& slot : r18a_watched) {
        uint32_t cur = slot.load(std::memory_order_relaxed);
        if (cur == handle) return;
        if (!cur && slot.compare_exchange_strong(
                        cur, handle, std::memory_order_relaxed))
            return;
    }
}
static bool r18a_is_watched(uint32_t handle) {
    for (auto& slot : r18a_watched)
        if (slot.load(std::memory_order_relaxed) == handle) return true;
    return false;
}
// rodada24 frente A diag (F1_R24A=1): discriminador PC guest por
// thread SEM sinal. O sampler SIGUSR2 (diag_sample_*) so roda sob
// F1_DIAG_SNAPSHOT_S e o pkill externo da rodada23 casou o cmdline do
// `timeout` (sem handler): timeout morreu exit140 e o runner ficou
// orfao PPID=1 rodando. Aqui: registro cooperativo por thread
// atualizado em thread_checkpoint (todo HLE) e na entrada/saida dos
// waits (RAII), + thread de snapshot que le ctx lr/r1/stack guest e
// /proc/self/task/<host_tid>/{stat,syscall} (estado R/S, utime delta,
// syscall de bloqueio). Spin guest sem HLE = hle_age cresce + proc R +
// utime delta alto + lr/r1 do ctx; espera = wait_kind/idade/objeto.
// So log env-gated, sem mudanca de semantica, nenhum sinal enviado.
static bool r24a_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R24A");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
struct R24aThread {
    std::atomic<uint64_t> hle_count{0};
    std::atomic<int64_t> last_hle_ms{0};
    std::atomic<uint32_t> last_lr{0};
    std::atomic<uint32_t> last_r1{0};
    std::atomic<uintptr_t> caller{0};
    std::atomic<int64_t> wait_enter_ms{0};
    std::atomic<uint32_t> wait_kind{0};  // 1 single 2 multi 3 ke-single 4 delay 5 cs
    std::atomic<uint32_t> wait_lr{0};
    std::atomic<uint32_t> wait_count{0};
    std::atomic<uint32_t> wait_all{0};
    std::array<std::atomic<uint32_t>, 8> wait_labels{};
};
static std::array<R24aThread, 131072> r24a_threads;
static R24aThread* r24a_slot(uint32_t tid) {
    return (r24a_enabled() && tid && tid < r24a_threads.size())
               ? &r24a_threads[tid] : nullptr;
}
static void r24a_record_hle(uint32_t tid, uintptr_t caller) {
    R24aThread* slot = r24a_slot(tid);
    if (!slot) return;
    slot->hle_count.fetch_add(1, std::memory_order_relaxed);
    slot->last_hle_ms.store(diag_now_ms(), std::memory_order_relaxed);
    slot->caller.store(caller, std::memory_order_relaxed);
    if (tid < diag_ctx_by_guest.size()) {
        if (PPCContext* ctx = diag_ctx_by_guest[tid].load(
                std::memory_order_relaxed)) {
            slot->last_lr.store(uint32_t(ctx->lr),
                                std::memory_order_relaxed);
            slot->last_r1.store(ctx->r1.u32, std::memory_order_relaxed);
        }
    }
}
// RAII de espera: registra na entrada, limpa na saida (so se o registro
// ainda e o desta espera; waits aninhados via APC nao apagam o externo
// ao sair fora de ordem porque o enter_ms difere).
struct R24aWaitGuard {
    R24aThread* slot = nullptr;
    int64_t enter_ms = 0;
    R24aWaitGuard(uint32_t kind, uint64_t lr, const uint32_t* labels,
                  size_t count, bool wait_all) {
        const uint32_t tid =
            f1_thread_runtime::GuestThread::current_thread_id();
        slot = r24a_slot(tid);
        if (!slot) return;
        enter_ms = diag_now_ms();
        slot->wait_kind.store(kind, std::memory_order_relaxed);
        slot->wait_lr.store(uint32_t(lr), std::memory_order_relaxed);
        slot->wait_count.store(uint32_t(count),
                               std::memory_order_relaxed);
        slot->wait_all.store(wait_all ? 1 : 0, std::memory_order_relaxed);
        for (size_t i = 0; i < slot->wait_labels.size(); ++i)
            slot->wait_labels[i].store(
                labels && i < count ? labels[i] : 0,
                std::memory_order_relaxed);
        slot->wait_enter_ms.store(enter_ms, std::memory_order_relaxed);
    }
    ~R24aWaitGuard() {
        if (slot && slot->wait_enter_ms.load(std::memory_order_relaxed) ==
                        enter_ms) {
            slot->wait_enter_ms.store(0, std::memory_order_relaxed);
            slot->wait_kind.store(0, std::memory_order_relaxed);
        }
    }
    R24aWaitGuard(const R24aWaitGuard&) = delete;
    R24aWaitGuard& operator=(const R24aWaitGuard&) = delete;
};
// rodada22 frente C diag (F1_R22C=1): snapshot periodico pos-video
// (thread propria, F1_R22C_MS default 10000) com mgr/sched/job counts,
// listas de estado do manager (state140 por modulo), Bink
// frame_num/frames, opens/transfers/closes de arquivo e estado dos
// eventos do trio Update {195,196,197} (handles registrados pelo
// wait do tid3 via r18a_watched; sem hardcode de handle). So log
// env-gated, leitura sem lock guest (pode rasgar), sem semantica.
static bool r22c_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R22C");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
static std::atomic<uint64_t> r22c_mgr_n{0}, r22c_sched_n{0},
    r22c_job_n{0}, r22c_job2_n{0}, r22c_opens{0}, r22c_transfers{0},
    r22c_file_closes{0};
// rodada18 frente D experimento discriminador (VM only, env diag,
// fora do build final): F1_R18D_SIGNAL195=1 sinaliza manualmente o
// work do trio {work,ack,quit} do Update Task (tid3, WAIT_MULTI
// count=2 wait-any, quit=work+2; handle registrado do wait, sem
// hardcode) quando o wait passa de F1_R18D_AFTER_MS (default 5000)
// sem SetEvent guest. Apos o 1o sinal manual (latch), waits
// seguintes sinalizam apos F1_R18D_INTERVAL_MS (default 100) se o
// guest nao sinalizar antes: ritmo limitado ~10Hz, nao flood.
// F1_R18D_SIGNAL197=1 = variante quit (sinaliza quit em vez do
// work; run curto separado, nunca no principal). Sem env, semantica
// identica. Pergunta: gate e so produtor/pace do tid1, ou o Update
// Task quebra sem trabalho real postado?
static bool r18d_env_on(const char* name) {
    const char* e = std::getenv(name);
    return e && std::strcmp(e, "0") != 0;
}
static bool r18d_signal195() {
    static const bool on = r18d_env_on("F1_R18D_SIGNAL195");
    return on;
}
static bool r18d_signal197() {
    static const bool on = r18d_env_on("F1_R18D_SIGNAL197");
    return on;
}
static int64_t r18d_env_ms(const char* name, int64_t fallback) {
    const char* e = std::getenv(name);
    if (!e || !*e) return fallback;
    const long long v = std::atoll(e);
    return v > 0 ? static_cast<int64_t>(v) : fallback;
}
static int64_t r18d_after_ms() {
    static const int64_t v = r18d_env_ms("F1_R18D_AFTER_MS", 5000);
    return v;
}
static int64_t r18d_interval_ms() {
    static const int64_t v = r18d_env_ms("F1_R18D_INTERVAL_MS", 100);
    return v;
}
static std::atomic<bool> r18d_latched{false};
static std::atomic<uint64_t> r18d_manual_n{0};
static void r18a_dump_stack(const char* tag, uint32_t r1) {
    if (!guest_arena || !r1) return;
    std::fprintf(stderr, "R18A stack %s r1=0x%08x code:", tag, r1);
    int shown = 0;
    for (uint32_t off = 0; off < 1024 && shown < 32; off += 4) {
        uint32_t w = 0;
        if (!guest_arena->read_be32(r1 + off, w)) break;
        if (w >= 0x82000000u && w < 0x84000000u) {
            std::fprintf(stderr, " +%u=%08x", off, w);
            ++shown;
        }
    }
    std::fprintf(stderr, "\n");
    std::fflush(stderr);
}
static bool r13_trace_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R13_TRACE");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
static void r13_trace(const char* name, const char* phase, uint64_t n,
                      PPCContext& ctx) {
    constexpr uint32_t kGlobal = 0x83364410u;
    auto rd = [](uint32_t addr) -> uint32_t {
        uint32_t v = 0xdeadbeefu;
        if (guest_arena) (void)guest_arena->read_be32(addr, v);
        return v;
    };
    uint32_t flag2132 = 0xdeadbeefu;
    if (guest_arena && guest_arena->is_accessible(kGlobal + 2132, 1, PROT_READ))
        flag2132 = guest_arena->base()[kGlobal + 2132];
    auto byte_at = [](uint32_t off) -> uint32_t {
        if (guest_arena &&
            guest_arena->is_accessible(kGlobal + off, 1, PROT_READ))
            return guest_arena->base()[kGlobal + off];
        return 0xdeadbeefu;
    };
    std::fprintf(stderr,
        "R13_TRACE %s %s n=%llu lr=0x%08llx r3=%08x r4=%08x r5=%08x "
        "r6=%08x tid=%u swap=%llu g140=%08x g228=%08x g232=%08x g300=%08x "
        "g304=%08x g516=%08x g536=%08x g800=%08x flag2132=%02x "
        "g132=%08x g156=%08x g156vt4=%08x b148=%02x b149=%02x b692=%02x b694=%02x "
        "b696=%02x b697=%02x b699=%02x b725=%02x this0=%08x "
        "this408=%08x t7152=%08x t7128=%08x t7088=%08x t7092=%08x "
        "t7104=%08x t7160=%02x t7148=%02x t7168=%02x t7240=%02x "
        "t7268=%02x t7252=%08x sched20=%08x sched24=%08x "
        "g128=%08x g128vt=%08x g128mod=%08x g136=%08x g144=%08x\n",
        name, phase, static_cast<unsigned long long>(n),
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32,
        ctx.r5.u32, ctx.r6.u32,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<unsigned long long>(
            diag_swap_count.load(std::memory_order_relaxed)),
        rd(kGlobal + 140), rd(kGlobal + 228), rd(kGlobal + 232),
        rd(kGlobal + 300),
        rd(kGlobal + 304), rd(kGlobal + 516), rd(kGlobal + 536),
        rd(kGlobal + 800), flag2132, rd(kGlobal + 132),
        rd(kGlobal + 156), rd(rd(rd(kGlobal + 156)) + 4), byte_at(148),
        byte_at(149), byte_at(692),
        byte_at(694), byte_at(696), byte_at(697), byte_at(699),
        byte_at(725), rd(ctx.r3.u32), rd(ctx.r3.u32 + 408),
        rd(ctx.r3.u32 + 7152), rd(ctx.r3.u32 + 7128),
        rd(ctx.r3.u32 + 7088), rd(ctx.r3.u32 + 7092),
        rd(ctx.r3.u32 + 7104),
        guest_arena && guest_arena->is_accessible(ctx.r3.u32 + 7160, 1, PROT_READ) ? guest_arena->base()[ctx.r3.u32 + 7160] : 0xdeadbeefu,
        guest_arena && guest_arena->is_accessible(ctx.r3.u32 + 7148, 1, PROT_READ) ? guest_arena->base()[ctx.r3.u32 + 7148] : 0xdeadbeefu,
        guest_arena && guest_arena->is_accessible(ctx.r3.u32 + 7168, 1, PROT_READ) ? guest_arena->base()[ctx.r3.u32 + 7168] : 0xdeadbeefu,
        guest_arena && guest_arena->is_accessible(ctx.r3.u32 + 7240, 1, PROT_READ) ? guest_arena->base()[ctx.r3.u32 + 7240] : 0xdeadbeefu,
        guest_arena && guest_arena->is_accessible(ctx.r3.u32 + 7268, 1, PROT_READ) ? guest_arena->base()[ctx.r3.u32 + 7268] : 0xdeadbeefu,
        rd(ctx.r3.u32 + 7252), rd(ctx.r3.u32 + 20), rd(ctx.r3.u32 + 24),
        rd(kGlobal + 128), rd(rd(kGlobal + 128)),
        rd(rd(kGlobal + 128) + 8), rd(kGlobal + 136), rd(kGlobal + 144));
    std::fflush(stderr);
}
#define R13_WRAP(name, cap)                                                  \
    extern "C" PPC_FUNC(__imp__sub_##name);                                  \
    PPC_FUNC(sub_##name) {                                                   \
        if (!r13_trace_enabled()) { __imp__sub_##name(ctx, base); return; }  \
        static std::atomic<uint64_t> seen{0};                                \
        const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1; \
        const bool log = n <= (cap) || n % 60 == 0 ||                        \
                         ctx.r3.u32 == 0x83364410u;                          \
        if (log) r13_trace(#name, "enter", n, ctx);                          \
        __imp__sub_##name(ctx, base);                                        \
        if (log) r13_trace(#name, "exit", n, ctx);                           \
    }
R13_WRAP(827991A8, 8)
R13_WRAP(827AC2F8, 8)
R13_WRAP(827996D0, 8)
R13_WRAP(82799680, 8)
R13_WRAP(8278ED28, 8)
R13_WRAP(825D2218, 8)
R13_WRAP(827853F0, 8)
R13_WRAP(824F7E38, 8)
R13_WRAP(827C6B18, 8)
R13_WRAP(827A0DA0, 8)
R13_WRAP(824C3E50, 8)
R13_WRAP(824B81D0, 8)
R13_WRAP(82B15F20, 4)
R13_WRAP(82B15DF0, 4)
#undef R13_WRAP
// Manager lifecycle (829E cluster) + big update que chama a view:
// loga so quando this=global ou sempre (update), cap pequeno.
#define R13_WRAP_GLOBAL(name)                                                \
    extern "C" PPC_FUNC(__imp__sub_##name);                                  \
    PPC_FUNC(sub_##name) {                                                   \
        const bool log = r13_trace_enabled() && ctx.r3.u32 == 0x83364410u;   \
        if (log) r13_trace(#name, "enter", 0, ctx);                          \
        __imp__sub_##name(ctx, base);                                        \
        if (log) r13_trace(#name, "exit", 0, ctx);                           \
    }
R13_WRAP_GLOBAL(829E9FE0)
R13_WRAP_GLOBAL(829EA5C8)
R13_WRAP_GLOBAL(829E9330)
R13_WRAP_GLOBAL(829E46A0)
R13_WRAP_GLOBAL(82787EE0)
R13_WRAP_GLOBAL(82788320)
R13_WRAP_GLOBAL(82790E38)
R13_WRAP_GLOBAL(82793DE0)
R13_WRAP_GLOBAL(827980D0)
#undef R13_WRAP_GLOBAL
extern "C" PPC_FUNC(__imp__sub_825757A0);
PPC_FUNC(sub_825757A0) {
    if (r22c_enabled() || r24a_enabled()) r22c_mgr_n.fetch_add(1, std::memory_order_relaxed);
    static std::atomic<uint64_t> seen{0};
    const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1;
    const bool log = r13_trace_enabled() && (n <= 4 || n % 20 == 0);
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT mgr_update n=%llu tid=%u lr=0x%08llx swap=%llu\n",
            static_cast<unsigned long long>(n),
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr),
            static_cast<unsigned long long>(diag_swap_count.load(std::memory_order_relaxed)));
    if (log) {
        r13_trace("825757A0", "enter", n, ctx);
        auto rd = [](uint32_t a) {
            uint32_t v = 0xdeadbeefu;
            if (guest_arena) (void)guest_arena->read_be32(a, v);
            return v;
        };
        const uint32_t mgr = rd(0x83364410u + 132);
        const uint32_t offs[4] = {144, 160, 176, 192};
        const char* names[4] = {"initialise", "finalise", "update",
                                "unload"};
        for (int k = 0; k < 4; ++k) {
            const uint32_t begin = rd(mgr + offs[k]);
            const uint32_t end = rd(mgr + offs[k] + 4);
            std::fprintf(stderr, "R13_STATES %s mgr=%08x", names[k], mgr);
            if (begin && end > begin && end - begin <= 12 * 64) {
                for (uint32_t p = begin; p < end; p += 12)
                    std::fprintf(stderr, " %08x:%u", rd(p),
                                 rd(rd(p) + 140));
            }
            std::fprintf(stderr, "\n");
        }
        std::fflush(stderr);
    }
    __imp__sub_825757A0(ctx, base);
    if (log) r13_trace("825757A0", "exit", n, ctx);
}
#define R13_WRAP_ANY(name)                                                   \
    extern "C" PPC_FUNC(__imp__sub_##name);                                  \
    PPC_FUNC(sub_##name) {                                                   \
        static std::atomic<uint64_t> seen{0};                                \
        const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1; \
        const bool log = r13_trace_enabled() && n <= 16;                     \
        if (log) r13_trace(#name, "enter", n, ctx);                          \
        __imp__sub_##name(ctx, base);                                        \
        if (log) r13_trace(#name, "exit", n, ctx);                           \
    }
R13_WRAP_ANY(829EA550)
R13_WRAP_ANY(829EA7F8)
R13_WRAP_ANY(8254FA08)
R13_WRAP_ANY(8259E708)
R13_WRAP_ANY(82507A30)
R13_WRAP_ANY(82504378)
R13_WRAP_ANY(829BCE40)
R13_WRAP_ANY(829BCC00)
R13_WRAP_ANY(829BCC58)
R13_WRAP_ANY(829BCCF0)
R13_WRAP_ANY(8254D8C8)
R13_WRAP_ANY(8258FB28)
R13_WRAP_ANY(82521E18)
R13_WRAP_ANY(82521F00)
R13_WRAP_ANY(827ADE00)
R13_WRAP_ANY(827C1D58)
#undef R13_WRAP_ANY

// rodada13 lifecycle: registro do wrapper (829E7C18(container,wrapper,
// nome=[modulo+144])), ctor wrapper, carga XML (829EA198 path em r4),
// parser das listas do flow (829D6560), slot3 do FEPlugin (827853F0)
// e despachante dos setters FinalisePlugins (82522010). So log
// env-gated + forward; overrides fortes das weak aliases (nota R13).
static void r13_log_cstr(const char* tag, uint32_t addr) {
    char buf[96] = {0};
    if (guest_arena && guest_arena->is_accessible(addr, 1, PROT_READ)) {
        const uint8_t* b = guest_arena->base() + addr;
        size_t i = 0;
        while (i < sizeof(buf) - 1 && b[i] >= 0x20 && b[i] < 0x7f) {
            buf[i] = static_cast<char>(b[i]);
            ++i;
        }
    }
    std::fprintf(stderr, "R13_STR %s addr=%08x '%s'\n", tag, addr, buf);
}
#define R13_WRAP_CAP(name, cap)                                              \
    extern "C" PPC_FUNC(__imp__sub_##name);                                  \
    PPC_FUNC(sub_##name) {                                                   \
        static std::atomic<uint64_t> seen{0};                                \
        const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1; \
        const bool log = r13_trace_enabled() && n <= (cap);                  \
        if (log) {                                                           \
            r13_trace(#name, "enter", n, ctx);                               \
            r13_log_cstr(#name ".r4", ctx.r4.u32);                           \
            r13_log_cstr(#name ".r5", ctx.r5.u32);                           \
        }                                                                    \
        __imp__sub_##name(ctx, base);                                        \
        if (log) r13_trace(#name, "exit", n, ctx);                           \
    }
R13_WRAP_CAP(829E7C18, 96)
R13_WRAP_CAP(829E80C0, 96)
R13_WRAP_CAP(829EA198, 64)
R13_WRAP_CAP(829D6560, 24)
R13_WRAP_CAP(82522010, 24)
R13_WRAP_CAP(82522028, 24)
R13_WRAP_CAP(829C3C08, 24)
R13_WRAP_CAP(82587758, 48)
R13_WRAP_CAP(829E7EE0, 24)
R13_WRAP_CAP(8285ACD0, 24)
R13_WRAP_CAP(829D0C10, 24)
R13_WRAP_CAP(82BBFB20, 48)
R13_WRAP_CAP(829C8AA8, 24)
R13_WRAP_CAP(8299C630, 24)
R13_WRAP_CAP(829D4A88, 24)
R13_WRAP_CAP(8241E468, 24)
R13_WRAP_CAP(8299BF88, 24)
R13_WRAP_CAP(829AFE48, 64)
R13_WRAP_CAP(8298D340, 24)
R13_WRAP_CAP(829C3D80, 24)
#undef R13_WRAP_CAP

// Job graph run (829B0458): estado+20, grafo parseado+384, recurso+552,
// path string+116, args+60. Grafo null => estado4+evento, sem tasks.
extern "C" PPC_FUNC(__imp__sub_829B0458);
PPC_FUNC(sub_829B0458) {
    if (r22c_enabled() || r24a_enabled()) r22c_job_n.fetch_add(1, std::memory_order_relaxed);
    static std::atomic<uint64_t> seen{0};
    const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1;
    const bool log = r13_trace_enabled() && (n <= 24 || r16b_enabled());
    const uint32_t job = ctx.r3.u32;
    auto rd = [](uint32_t a) {
        uint32_t v = 0xdeadbeefu;
        if (guest_arena) (void)guest_arena->read_be32(a, v);
        return v;
    };
    if (log) {
        r13_trace("829B0458", "enter", n, ctx);
        std::fprintf(stderr,
            "R13_JOB enter n=%llu job=%08x state20=%u f32=%08x f56=%08x "
            "f60=%08x graph384=%08x f388=%08x f392=%08x res552=%08x "
            "byte556=%02x path116=%08x f40=%08x f64=%08x f68=%08x f380=%08x f448=%08x f452=%08x f504=%u\n",
            static_cast<unsigned long long>(n), job, rd(job + 20),
            rd(job + 32), rd(job + 56), rd(job + 60), rd(job + 384),
            rd(job + 388), rd(job + 392), rd(job + 552),
            guest_arena && guest_arena->is_accessible(job + 556, 1, PROT_READ)
                ? guest_arena->base()[job + 556] : 0xdeadbeefu,
            rd(job + 116), rd(job + 40), rd(job + 64), rd(job + 68),
            rd(job + 380), rd(job + 448), rd(job + 452), rd(job + 504));
        r13_log_cstr("829B0458.path", rd(job + 116));
    }
    __imp__sub_829B0458(ctx, base);
    if (log) {
        r13_trace("829B0458", "exit", n, ctx);
        std::fprintf(stderr,
            "R13_JOB exit n=%llu job=%08x state20=%u graph384=%08x "
            "graph0=%08x graph16=%08x graph24=%u res552=%08x r3=%08x state20b=%u f452=%08x\n",
            static_cast<unsigned long long>(n), job, rd(job + 20),
            rd(job + 384), rd(rd(job + 384)), rd(rd(job + 384) + 16),
            rd(rd(job + 384) + 24), rd(job + 552), ctx.r3.u32,
            rd(job + 20), rd(job + 452));
        std::fflush(stderr);
    }
}

// Job phase2 (829CC4C8 vt+28): state1->2 parse XML via [job+68] vt+12,
// state2 executa grafo via [job+452] vt+4. Dump campos do job.
extern "C" PPC_FUNC(__imp__sub_829CC4C8);
PPC_FUNC(sub_829CC4C8) {
    if (r22c_enabled()) r22c_job2_n.fetch_add(1, std::memory_order_relaxed);
    static std::atomic<uint64_t> seen{0};
    const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1;
    const bool log = r13_trace_enabled() && (n <= 40 || r16b_enabled());
    const uint32_t job = ctx.r3.u32;
    auto rd = [](uint32_t a) {
        uint32_t v = 0xdeadbeefu;
        if (guest_arena) (void)guest_arena->read_be32(a, v);
        return v;
    };
    if (log) {
        r13_trace("829CC4C8", "enter", n, ctx);
        std::fprintf(stderr,
            "R13_JOB2 enter n=%llu job=%08x state20=%u f40=%08x f64=%08x "
            "f68=%08x f68vt=%08x f68vt12=%08x f380=%08x f384=%08x "
            "f388=%08x f400hi=%08x f400lo=%08x f448=%08x f452=%08x "
            "f452vt=%08x f452vt4=%08x f504=%u path116=%08x\n",
            static_cast<unsigned long long>(n), job, rd(job + 20),
            rd(job + 40), rd(job + 64), rd(job + 68), rd(rd(job + 68)),
            rd(rd(rd(job + 68)) + 12), rd(job + 380), rd(job + 384),
            rd(job + 388), rd(job + 400), rd(job + 404), rd(job + 448),
            rd(job + 452), rd(rd(job + 452)), rd(rd(rd(job + 452)) + 4),
            rd(job + 504), rd(job + 116));
        r13_log_cstr("829CC4C8.path", rd(job + 116));
    }
    __imp__sub_829CC4C8(ctx, base);
    if (log) {
        r13_trace("829CC4C8", "exit", n, ctx);
        std::fprintf(stderr,
            "R13_JOB2 exit n=%llu job=%08x state20=%u f452=%08x "
            "f504=%u r3=%08x\n",
            static_cast<unsigned long long>(n), job, rd(job + 20),
            rd(job + 452), rd(job + 504), ctx.r3.u32);
        std::fflush(stderr);
    }
}

// XML graph parse (829C8BF8): retorno 5 = substituicao %N% fora da
// faixa ou parser XML falhou. Dump contagens/hash, sem conteudo.
extern "C" PPC_FUNC(__imp__sub_829C8BF8);
PPC_FUNC(sub_829C8BF8) {
    static std::atomic<uint64_t> seen{0};
    const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1;
    const bool log = r13_trace_enabled() && n <= 24;
    const uint32_t job = ctx.r3.u32, buf = ctx.r4.u32, len = ctx.r5.u32;
    auto rd = [](uint32_t a) {
        uint32_t v = 0xdeadbeefu;
        if (guest_arena) (void)guest_arena->read_be32(a, v);
        return v;
    };
    if (log) {
        r13_trace("829C8BF8", "enter", n, ctx);
        uint32_t pct = 0, pctnum = 0, maxidx = 0;
        uint64_t hash = 1469598103934665603ull;
        if (guest_arena && len <= 0x100000 &&
            guest_arena->is_accessible(buf, len, PROT_READ)) {
            const uint8_t* b = guest_arena->base() + buf;
            for (uint32_t i = 0; i < len; ++i) {
                hash ^= b[i]; hash *= 1099511628211ull;
                if (b[i] == '%') {
                    ++pct;
                    uint32_t v = 0; bool any = false;
                    for (uint32_t j = i + 1; j < len && b[j] >= '0' && b[j] <= '9'; ++j) {
                        v = v * 10 + (b[j] - '0'); any = true;
                    }
                    if (any) { ++pctnum; if (v > maxidx) maxidx = v; }
                }
            }
        }
        const uint32_t a0 = rd(job + 416), a1 = rd(job + 420), a2 = rd(job + 424);
        std::fprintf(stderr,
            "R13_PARSE enter n=%llu job=%08x buf=%08x len=%u hash=%016llx "
            "pct=%u pctnum=%u maxidx=%u args416=%08x args420=%08x "
            "args424=%08x argcount=%u f408=%08x f412=%08x\n",
            static_cast<unsigned long long>(n), job, buf, len,
            static_cast<unsigned long long>(hash), pct, pctnum, maxidx,
            a0, a1, a2, (a1 - a0) / 44, rd(job + 408), rd(job + 412));
        r13_log_cstr("829C8BF8.path", rd(job + 116));
        for (uint32_t i = 0; i < (a1 - a0) / 44 && i < 8; ++i) {
            const uint32_t e = a0 + i * 44;
            std::fprintf(stderr,
                "R13_PARSE arg%u entry=%08x f0=%08x f4=%08x f8=%08x "
                "f12=%08x f16=%08x f20=%08x\n",
                i, e, rd(e), rd(e + 4), rd(e + 8), rd(e + 12),
                rd(e + 16), rd(e + 20));
            r13_log_cstr("829C8BF8.arg", rd(e + 8));
            if (guest_arena && guest_arena->is_accessible(e, 44, PROT_READ)) {
                const uint8_t* b = guest_arena->base() + e;
                std::fprintf(stderr, "R13_PARSE arg%u bytes=", i);
                for (int k = 0; k < 44; ++k) std::fprintf(stderr, "%02x", b[k]);
                std::fprintf(stderr, "\n");
            }
        }
    }
    __imp__sub_829C8BF8(ctx, base);
    if (log) {
        r13_trace("829C8BF8", "exit", n, ctx);
        std::fprintf(stderr, "R13_PARSE exit n=%llu job=%08x r3=%u state20=%u f448=%08x\n",
            static_cast<unsigned long long>(n), job, ctx.r3.u32,
            rd(job + 20), rd(job + 448));
        std::fflush(stderr);
    }
}
// XML parser (82D7E180) so quando chamado pelo parse de grafo.
extern "C" PPC_FUNC(__imp__sub_82D7E180);
PPC_FUNC(sub_82D7E180) {
    const bool log = r13_trace_enabled() && ctx.lr == 0x829C8E54u;
    if (log) {
        std::fprintf(stderr, "R13_XMLPARSE enter out=%08x text=%08x len=%u tid=%u\n",
            ctx.r3.u32, ctx.r4.u32, ctx.r5.u32,
            f1_thread_runtime::GuestThread::current_thread_id());
        const uint32_t text = ctx.r4.u32, len = ctx.r5.u32;
        if (guest_arena && len <= 0x100000 &&
            guest_arena->is_accessible(text, len, PROT_READ)) {
            const uint8_t* b = guest_arena->base() + text;
            uint32_t lt = 0, gt = 0, nul = 0, pct = 0, ctrl = 0;
            uint64_t hash = 1469598103934665603ull;
            for (uint32_t i = 0; i < len; ++i) {
                hash ^= b[i]; hash *= 1099511628211ull;
                if (b[i] == '<') ++lt; else if (b[i] == '>') ++gt;
                else if (b[i] == 0) ++nul; else if (b[i] == '%') ++pct;
                else if (b[i] < 9 || (b[i] > 13 && b[i] < 32)) ++ctrl;
            }
            std::fprintf(stderr,
                "R13_XMLPARSE textstats hash=%016llx lt=%u gt=%u nul=%u "
                "pct=%u ctrl=%u first=%02x%02x%02x%02x last=%02x%02x%02x%02x\n",
                static_cast<unsigned long long>(hash), lt, gt, nul, pct, ctrl,
                b[0], b[1], b[2], b[3],
                b[len-4], b[len-3], b[len-2], b[len-1]);
        }
    }
    __imp__sub_82D7E180(ctx, base);
    if (log) { std::fprintf(stderr, "R13_XMLPARSE exit r3=%u\n", ctx.r3.u32); std::fflush(stderr); }
}

// String copy ctor (8220B2F0): dst+12 SSO 32B <- src+12.
extern "C" PPC_FUNC(__imp__sub_8220B2F0);
PPC_FUNC(sub_8220B2F0) {
    static std::atomic<uint64_t> seen{0};
    const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1;
    const bool log = r13_trace_enabled() &&
        (ctx.lr == 0x82587810u || (ctx.r3.u32 >= 0x543e3000u && ctx.r3.u32 < 0x543e3400u));
    const uint32_t dst = ctx.r3.u32, src = ctx.r4.u32;
    if (log) {
        std::fprintf(stderr, "R13_STRCPY enter n=%llu lr=%08llx dst=%08x src=%08x tid=%u\n",
            static_cast<unsigned long long>(n),
            static_cast<unsigned long long>(ctx.lr), dst, src,
            f1_thread_runtime::GuestThread::current_thread_id());
        r13_log_cstr("8220B2F0.src12", src + 12);
    }
    __imp__sub_8220B2F0(ctx, base);
    if (log) {
        r13_log_cstr("8220B2F0.dst12", dst + 12);
        std::fflush(stderr);
    }
}

// Construcao da arg string em 8258FB28: literal + enum string.
extern "C" PPC_FUNC(__imp__sub_82BBD8A8);
PPC_FUNC(sub_82BBD8A8) {
    const bool log = r13_trace_enabled() && ctx.lr == 0x8258FC04u;
    if (log) {
        std::fprintf(stderr, "R13_ARGSTR copy dst=%08x src=%08x n=%u\n",
            ctx.r3.u32, ctx.r4.u32, ctx.r5.u32);
        r13_log_cstr("82BBD8A8.src", ctx.r4.u32);
    }
    __imp__sub_82BBD8A8(ctx, base);
    if (log) { r13_log_cstr("82BBD8A8.dst", ctx.r3.u32); std::fflush(stderr); }
}
// Rodada14: o fix do enum de idioma 82BBEB58 (default EC38 = mr/blr,
// r11 presetado "eng"; replica rodada10 somava 20960) saiu daqui e
// foi p/ o TU242 (round10/fixes/ppc_recomp.242.rodada10-jumptable-
// fix.cpp), que e a fonte aplicada do build. Auditoria da classe:
// round10/check_midfunction_defaults.py.
extern "C" PPC_FUNC(__imp__sub_82BBD770);
PPC_FUNC(sub_82BBD770) {
    const bool log = r13_trace_enabled() && ctx.lr == 0x8258FC2Cu;
    if (log) {
        std::fprintf(stderr, "R13_ARGSTR append dst=%08x src=%08x n=%u\n",
            ctx.r3.u32, ctx.r4.u32, ctx.r5.u32);
        r13_log_cstr("82BBD770.dst", ctx.r3.u32);
        r13_log_cstr("82BBD770.src", ctx.r4.u32);
    }
    __imp__sub_82BBD770(ctx, base);
    if (log) { r13_log_cstr("82BBD770.result", ctx.r3.u32); std::fflush(stderr); }
}
// Scheduler 829CCA38: dumpa a lista de tasks ([r3+8] sentinela,
// task+0 next, +16 objeto, +32, +40/+52/+53/+54 bytes, +44/+48
// mascaras) p/ ver quais objetos rodam e quais ficam gated.
extern "C" PPC_FUNC(__imp__sub_829CCA38);
PPC_FUNC(sub_829CCA38) {
    if (r22c_enabled() || r24a_enabled()) r22c_sched_n.fetch_add(1, std::memory_order_relaxed);
    static std::atomic<uint64_t> seen{0};
    const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1;
    const bool log = r13_trace_enabled() &&
                     (n <= 32 || (r16b_enabled() && n % 300 == 0));
    if (diag_wait_enabled() && (n <= 64 || n % 60 == 0))
        std::fprintf(stderr, "DIAG_WAIT sched_run n=%llu sched=0x%08x tid=%u lr=0x%08llx swap=%llu\n",
            static_cast<unsigned long long>(n), ctx.r3.u32,
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr),
            static_cast<unsigned long long>(diag_swap_count.load(std::memory_order_relaxed)));
    if (log) {
        r13_trace("829CCA38", "enter", n, ctx);
        auto rd = [](uint32_t a) {
            uint32_t v = 0xdeadbeefu;
            if (guest_arena) (void)guest_arena->read_be32(a, v);
            return v;
        };
        auto rb = [](uint32_t a) -> uint32_t {
            if (guest_arena && guest_arena->is_accessible(a, 1, PROT_READ))
                return guest_arena->base()[a];
            return 0xdeadbeefu;
        };
        const uint32_t sched = ctx.r3.u32;
        const uint32_t sentinel = rd(sched + 8);
        std::fprintf(stderr,
                     "R13_SCHED n=%llu sched=%08x mask20=%08x mask24=%08x "
                     "sentinel=%08x tasks:",
                     static_cast<unsigned long long>(n), sched,
                     rd(sched + 20), rd(sched + 24), sentinel);
        uint32_t task = rd(sentinel);
        for (int i = 0; i < 40 && task && task != sentinel; ++i) {
            const uint32_t obj = rd(task + 16);
            std::fprintf(stderr,
                         " [%08x next=%08x f4=%08x f8=%08x f12=%08x "
                         "obj=%08x vt=%08x vt4=%08x vt8=%08x m44=%08x "
                         "m48=%08x f32=%u b40=%02x b52=%02x b53=%02x "
                         "b54=%02x]",
                         task, rd(task), rd(task + 4), rd(task + 8),
                         rd(task + 12), obj, rd(obj), rd(rd(obj) + 4),
                         rd(rd(obj) + 8),
                         rd(task + 44),
                         rd(task + 48), rd(task + 32), rb(task + 40),
                         rb(task + 52), rb(task + 53), rb(task + 54));
            task = rd(task);
        }
        std::fprintf(stderr, "\n");
        std::fflush(stderr);
    }
    __imp__sub_829CCA38(ctx, base);
    if (log) r13_trace("829CCA38", "exit", n, ctx);
}
// 829EBE00 carrega o flow: listas initialise(+144)/finalise(+160)/
// update(+176)/unload(+192) no manager (r3), entradas de 12 bytes
// (modulo, ?, ?). Dumpa as listas na saida p/ ver em quais o global
// 0x83364410 aparece.
extern "C" PPC_FUNC(__imp__sub_829EBE00);
PPC_FUNC(sub_829EBE00) {
    const bool log = r13_trace_enabled();
    const uint32_t mgr = ctx.r3.u32;
    if (log) r13_trace("829EBE00", "enter", 0, ctx);
    __imp__sub_829EBE00(ctx, base);
    if (log) {
        r13_trace("829EBE00", "exit", 0, ctx);
        auto rd = [](uint32_t a) {
            uint32_t v = 0xdeadbeefu;
            if (guest_arena) (void)guest_arena->read_be32(a, v);
            return v;
        };
        const uint32_t offs[4] = {144, 160, 176, 192};
        const char* names[4] = {"initialise", "finalise", "update",
                                "unload"};
        for (int k = 0; k < 4; ++k) {
            const uint32_t begin = rd(mgr + offs[k]);
            const uint32_t end = rd(mgr + offs[k] + 4);
            std::fprintf(stderr, "R13_FLOW %s mgr=%08x begin=%08x end=%08x",
                         names[k], mgr, begin, end);
            if (begin && end > begin && end - begin <= 12 * 64) {
                for (uint32_t p = begin; p < end; p += 12)
                    std::fprintf(stderr, " [%08x,%08x,%08x st=%u]",
                                 rd(p), rd(p + 4), rd(p + 8),
                                 rd(rd(p) + 140));
            }
            std::fprintf(stderr, "\n");
        }
        std::fflush(stderr);
    }
}
// Lifecycle de modulo (estado em +140): 829952A8 exige estado 2 e
// chama slot5 (+20); 82995308 estado 3 -> slot6 (+24); 82995368
// estado 4 -> slot8 (+32). Loga so quando o modulo e o global.
#define R13_WRAP_MODULE(name)                                                \
    extern "C" PPC_FUNC(__imp__sub_##name);                                  \
    PPC_FUNC(sub_##name) {                                                   \
        static std::atomic<uint64_t> seen{0};                                \
        const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1; \
        const bool log = r13_trace_enabled() &&                              \
                         (ctx.r4.u32 == 0x83364410u || n <= 64);             \
        if (log) r13_trace(#name, "enter", n, ctx);                          \
        __imp__sub_##name(ctx, base);                                        \
        if (log) r13_trace(#name, "exit", n, ctx);                           \
    }
R13_WRAP_MODULE(829952A8)
R13_WRAP_MODULE(82995308)
R13_WRAP_MODULE(82995368)
#undef R13_WRAP_MODULE
// 829953B8/82995468 recebem wrapper em r3; modulo = [r3+8].
// 829953B8 chama slot3 (+12) e seta estado140=2 (prepara ativacao).
#define R13_WRAP_WRAPPER(name)                                               \
    extern "C" PPC_FUNC(__imp__sub_##name);                                  \
    PPC_FUNC(sub_##name) {                                                   \
        static std::atomic<uint64_t> seen{0};                                \
        const uint64_t n = seen.fetch_add(1, std::memory_order_relaxed) + 1; \
        uint32_t mod = 0, mstate = 0xdeadbeefu;                              \
        if (guest_arena) {                                                   \
            (void)guest_arena->read_be32(ctx.r3.u32 + 8, mod);               \
            (void)guest_arena->read_be32(mod + 140, mstate);                 \
        }                                                                    \
        const bool log = r13_trace_enabled() &&                              \
                         (mod == 0x83364410u || n <= 64);                    \
        if (log) {                                                           \
            std::fprintf(stderr, "R13_WRAPMOD %s n=%llu mod=%08x st=%u\n",   \
                         #name, static_cast<unsigned long long>(n), mod,     \
                         mstate);                                            \
            r13_trace(#name, "enter", n, ctx);                               \
        }                                                                    \
        __imp__sub_##name(ctx, base);                                        \
        if (log) r13_trace(#name, "exit", n, ctx);                           \
    }
R13_WRAP_WRAPPER(829953B8)
R13_WRAP_WRAPPER(82995468)
#undef R13_WRAP_WRAPPER
extern "C" PPC_FUNC(__imp__sub_82C02AE8);
PPC_FUNC(sub_82C02AE8) {
    const bool log = r13_trace_enabled() &&
                     ((ctx.lr >= 0x827AC2F8u && ctx.lr < 0x827AE000u) ||
                      ctx.lr == 0x829B04FCu || ctx.lr == 0x829EBE80u);
    const uint32_t out = ctx.r3.u32;
    __imp__sub_82C02AE8(ctx, base);
    if (log && guest_arena) {
        auto rd = [](uint32_t a) {
            uint32_t v = 0xdeadbeefu;
            if (guest_arena) (void)guest_arena->read_be32(a, v);
            return v;
        };
        const uint32_t obj = rd(out);
        std::fprintf(stderr,
                     "R13_C02AE8 out=%08x obj=%08x obj0=%08x obj16=%08x "
                     "obj16vt4=%08x obj24=%08x r3=%08x\n",
                     out, obj, rd(obj), rd(obj + 16), rd(rd(obj + 16) + 4),
                     rd(obj + 24), ctx.r3.u32);
    }
}
// Resource load via [global+156] vtable+4 (sub_824BAEE0): loga so as
// chamadas do init sub_827AC2F8 (lr na faixa) p/ ver quais ids voltam
// NULL (ex.: +516 id1268/1270).
extern "C" PPC_FUNC(__imp__sub_824BAEE0);
PPC_FUNC(sub_824BAEE0) {
    const bool log = r13_trace_enabled() &&
                     ((ctx.lr >= 0x827AC2F8u && ctx.lr < 0x827AE000u) ||
                      ctx.lr == 0x829B04FCu || ctx.lr == 0x829EBE80u);
    const uint32_t id5 = ctx.r5.u32, id6 = ctx.r6.u32, arg7 = ctx.r7.u32;
    const uint64_t lr = ctx.lr;
    __imp__sub_824BAEE0(ctx, base);
    if (log)
        std::fprintf(stderr,
                     "R13_RESLOAD lr=0x%08llx r5=%u r6=%u r7=%u -> r3=%08x "
                     "swap=%llu\n",
                     static_cast<unsigned long long>(lr), id5, id6, arg7,
                     ctx.r3.u32,
                     static_cast<unsigned long long>(
                         diag_swap_count.load(std::memory_order_relaxed)));
}

extern "C" void f1_v174_list_store(PPCContext& ctx, uint8_t* base, uint32_t address, uint32_t value, uint32_t source_line) {
    const uint32_t canonical = address & 0x0FFFFFFFu;
    const bool target = canonical == 0x0CDFC458u || canonical == 0x0CDFC459u ||
        (canonical >= 0x0CDFD260u && canonical <= 0x0CDFD2CCu);
    if (target) {
        const uint64_t seq = v174_list_store_sequence.fetch_add(1, std::memory_order_relaxed);
        uint32_t old = 0;
        const bool readable = guest_arena && guest_arena->read_be32(address, old);
        std::fprintf(stderr, "TRACE_V174_LIST_STORE stage=before seq=%llu source_line=%u ea=%08x old=%s%08x new=%08x guest_tid=%u host_tid=%ld lr=%08llx r25=%08x r29=%08x r31=%08x r10=%08x r11=%08x bytes=",
            static_cast<unsigned long long>(seq), source_line, address, readable ? "" : "????????", old, value,
            f1_thread_runtime::GuestThread::current_thread_id(), static_cast<long>(syscall(SYS_gettid)),
            static_cast<unsigned long long>(ctx.lr), ctx.r25.u32, ctx.r29.u32, ctx.r31.u32, ctx.r10.u32, ctx.r11.u32);
        for (uint32_t i=0;i<4;++i) std::fprintf(stderr,"%02x",unsigned(base[address+i]));
        std::fputc('\n',stderr); std::fflush(stderr);
    }
    if (canonical == 0x0CDFC458u || canonical == 0x0CDFC459u)
        f1_v187_emit_overlap("list-store-before",base,address,address,0xFCDFD2BCu);
    PPC_STORE_U32(address, value);
    if (canonical == 0x0CDFC458u || canonical == 0x0CDFC459u)
        f1_v187_emit_overlap("list-store-after",base,address,address,0xFCDFD2BCu);
    if (target) {
        const uint64_t seq = v174_list_store_sequence.fetch_add(1, std::memory_order_relaxed);
        uint32_t now = 0;
        const bool readable = guest_arena && guest_arena->read_be32(address, now);
        std::fprintf(stderr, "TRACE_V174_LIST_STORE stage=after seq=%llu source_line=%u ea=%08x value=%s%08x guest_tid=%u host_tid=%ld lr=%08llx bytes=",
            static_cast<unsigned long long>(seq), source_line, address, readable ? "" : "????????", now,
            f1_thread_runtime::GuestThread::current_thread_id(), static_cast<long>(syscall(SYS_gettid)),
            static_cast<unsigned long long>(ctx.lr));
        for (uint32_t i=0;i<4;++i) std::fprintf(stderr,"%02x",unsigned(base[address+i]));
        std::fputc('\n',stderr); std::fflush(stderr);
    }
}
static runtime_services::Handles diagnostic_handles{0x0ffffffe};
static std::atomic<uint32_t> next_guest_thread_id{2};
static std::unique_ptr<f1_thread_runtime::ThreadServices> thread_services;
static std::unique_ptr<XboxPhysicalMemory> physical_memory;
static GuestVirtualMemory* active_pages4k = nullptr;
static GuestVirtualMemory* active_pages64k = nullptr;
static xenos_vk::XenosGraphicsDevice* graphics_device = nullptr;
static uint32_t active_guest_ring_address = 0;
static uint32_t active_guest_ring_bytes = 0;
static std::mutex graphics_callback_mutex;
static uint32_t graphics_callback_address = 0;
static std::atomic<uint32_t> graphics_user_data{0};
// rodada10: endereco do GPU identifier do system command buffer
// (VdSetSystemCommandBufferGpuIdentifierAddress). A pagina do identifier
// (alloc 0x80) fica imediatamente abaixo do heap GPU; o D3D guest faz poll
// do fence em [identifier-8] e do endereco do IB em [identifier-4],
// enquanto o EVENT_WRITE_SHD escreve fence/IB na base do heap
// (identifier_page+0x1000). Sem espelhar, *fence fica em 1 e a thread de
// render gira em sub_82B1A4A0 esperando o fence avancar.
static std::atomic<uint32_t> system_gpu_identifier_address{0};
// rodada12: mirror de fence DIFERIDO ate a conclusao do batch do
// worker (after_fence/Vulkan). Antes o mirror era imediato no
// EVENT_WRITE_SHD durante o parse do PM4: o produtor via o fence
// avancar antes do parser de segmento (thread guest D3D) consumir
// os segmentos enfileirados, racava ~36 segmentos a frente, limpava/
// reusava o segmento e o parser andava sobre zeros (stall pos-~100
// swaps). GPU real so escreve o fence apos completar o trabalho
// anterior na fila; diferir p/ o after_fence restaura essa ordem
// sem forcar/dormir no worker (F1_FENCE_DELAY_MS bloqueava o worker
// e piorava). NAO flush em WAIT_REG_MEM: o mirror cai em
// identifier_page+0, mesmo dword do handshake do system CB (+0=4);
// flush durante o WAIT clobbera o 4 e trava o worker. Flush so no
// after_fence, sequencial no worker entre batches.
static std::mutex pending_fence_mirror_mutex;
static std::map<uint32_t, uint32_t> pending_fence_mirrors;
// rodada24: publicacao de fence nao era monotona. Replay de copias de
// segmento (coalesce/interrupt re-enqueue) reexecuta EVENT_WRITE com
// fence antigo e sobrescrevia pending + fence_page direto: fence
// publicado regredia (r24a a1: 10771->10725, alvo tid1 10853, next
// 10969 congelado, swap/job congelados 55s+). GPU real executa o
// stream FIFO uma vez. Guard: dword de fence (addr&4==0; +4=IB ptr
// intacto) nunca regride; so preserva max ja executado, nao inventa
// valor. F1_FENCE_MONOTONIC=0 = rollback A/B mesmo binario.
static bool fence_monotonic_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_FENCE_MONOTONIC");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
static std::atomic<uint64_t> fence_regressive_skips{0};
// rodada24 integrador discriminador IB perdido (diag, sem semantica):
// max payload de fence EXECUTADO (writeback identifier/fence_page) e
// max payload EVENT_WRITE visto na cauda de IB com framing incompleto
// (pode ainda executar via resync). Janela = desde o snapshot R24A
// anterior (exchange no snapshot). Freeze com alvo~next-18 acima dos
// dois max = IB nunca submetido/snapshot sobrescrito; tail_max acima
// do executado e do alvo = framing/resync descartando o fence.
static std::atomic<uint32_t> r24i_fence_max{0}, r24i_fence_win_max{0};
static std::atomic<uint32_t> r24i_tail_max{0}, r24i_tail_win_max{0};
static std::atomic<uint64_t> r24i_fence_n{0}, r24i_framing_n{0},
    r24i_tail_event_n{0};
static void r24i_atomic_max(std::atomic<uint32_t>& slot, uint32_t v) {
    uint32_t cur = slot.load(std::memory_order_relaxed);
    while (v > cur && !slot.compare_exchange_weak(
               cur, v, std::memory_order_relaxed)) {
    }
}
static void r24i_note_fence_executed(uint32_t v) {
    if (v >= 1000000u) return;  // fence logico, nao ptr/handshake
    r24i_fence_n.fetch_add(1, std::memory_order_relaxed);
    r24i_atomic_max(r24i_fence_max, v);
    r24i_atomic_max(r24i_fence_win_max, v);
}
static void fence_note_regressive_skip(uint32_t address, uint32_t current,
                                       uint32_t value, const char* site) {
    const uint64_t n =
        fence_regressive_skips.fetch_add(1, std::memory_order_relaxed) + 1;
    if (n <= 20 || n % 1000 == 0)
        std::fprintf(stderr,
                     "FENCE_MONOTONIC_SKIP n=%llu site=%s addr=0x%08x "
                     "current=%u value=%u\n",
                     static_cast<unsigned long long>(n), site, address,
                     current, value);
}
// Requer pending_fence_mirror_mutex.
static void pending_fence_store_locked(uint32_t address, uint32_t value) {
    auto& slot = pending_fence_mirrors[address];
    if (fence_monotonic_enabled() && !(address & 4u) && value < slot) {
        fence_note_regressive_skip(address, slot, value, "pending");
        return;
    }
    slot = value;
}
static std::atomic<int> segment_parser_active{0};
static std::atomic<bool> pending_fence_any{false};
// rodada31 frente B: progresso do parser (enter+exit) p/ o escape do
// gate de fence distinguir parser lento-mas-drenando (device: drain
// >100ms com sink lento; publicar fence ai deixa o produtor reusar o
// segmento e o parser perde IB/fence -> GPU hung permanente) de
// parser travado (escape rodada13 continua valendo).
static std::atomic<uint64_t> segment_parser_progress{0};
static void flush_pending_fence_mirrors();
extern "C" void f1_segment_parser_enter() {
    segment_parser_active.fetch_add(1, std::memory_order_relaxed);
    segment_parser_progress.fetch_add(1, std::memory_order_relaxed);
}
extern "C" void f1_segment_parser_exit() {
    segment_parser_progress.fetch_add(1, std::memory_order_relaxed);
    if (segment_parser_active.fetch_sub(1, std::memory_order_relaxed) ==
            1 &&
        pending_fence_any.load(std::memory_order_relaxed)) {
        // Drain terminou: publica o fence pendente agora, sem esperar
        // o retry de 10ms do checkpoint nem o escape de 100ms. E o
        // ponto seguro (parser nao esta lendo o segmento) e fecha a
        // janela ociosa curta que o gate amostrado perdia (rodada13).
        flush_pending_fence_mirrors();
    }
}
// rodada12 throughput: log quente (por IB/writeback/evento/doorbell)
// throttle; stderr sem buffer + lock por fprintf serializava
// worker/guest e custava ~17s sys em 45s de VM (703k linhas).
// r58: 20+cada1000 ainda rendia TRACE_EVENT 712 + PM4_IB 223 no device
// v237; default 5 + cada 10000, F1_DIAG_VERBOSE=1 (ou HOTLOG) restaura.
static bool diag_hotlog_due(std::atomic<uint64_t>& counter) {
    if (f1log::verbose()) return true;
    const uint64_t n = counter.fetch_add(1, std::memory_order_relaxed);
    return n < 5 || n % 10000 == 0;
}
// Rodada19: TRACE por thread guest (enter/leave/dispatch) custava
// ~200 linhas/s no device (churn 63 threads/s x3) com lock de stderr
// no caminho quente. Default desligado; F1_DIAG_TRACE=1 restaura.
static bool diag_trace_on() {
    static const bool on = std::getenv("F1_DIAG_TRACE") != nullptr;
    return on;
}
// Backlog da fila de segmentos do parser D3D (filas por CPU em
// device+11576+108*cpu, +84 produzido/+88 consumido; mesma base do
// enqueue/coalesce no TU230 sub_82B30F08).
// Rodada19: havia +0x20 a mais aqui — backlog lia memória vizinha e
// retornava 0 sempre, enquanto o anel real estava cheio (gap 4 em
// 100% das amostras r19). Gate do fence decidia com backlog falso.
static uint32_t segment_parser_backlog() {
    const uint32_t device = graphics_user_data.load(
        std::memory_order_relaxed);
    if (!guest_arena || !device) return 0;
    uint32_t worst = 0;
    for (uint32_t cpu = 2; cpu <= 3; ++cpu) {
        const uint32_t queue = device + 11576u + 108u * cpu;
        uint32_t produced = 0, consumed = 0;
        if (!guest_arena->read_be32(queue + 84, produced) ||
            !guest_arena->read_be32(queue + 88, consumed))
            continue;
        if (produced >= consumed && produced - consumed < 10000)
            worst = std::max(worst, produced - consumed);
    }
    return worst;
}
// rodada31 frente B diag: produzido/consumido por fila de segmento
// (cpu2/3) na linha R24A; backlog sozinho escondia qual fila parou.
static uint32_t segment_queue_counter(uint32_t cpu, uint32_t off) {
    const uint32_t device =
        graphics_user_data.load(std::memory_order_relaxed);
    if (!guest_arena || !device) return 0;
    uint32_t v = 0;
    (void)guest_arena->read_be32(device + 11576u + 108u * cpu + off, v);
    return v;
}
// Rodada37 plateau fence (causa fechada): parser de segmento drena em
// D3D_SEGMENT_ZERO_END quando o produtor limpa/reusa o segmento antes
// do consumo (fence publicado pelo escape do gate, present concluido
// via vblank ou drain de fence desligado); os pacotes restantes do
// segmento (callbacks que submetem os IBs do fence seguinte) se
// perdem e o produtor espera p/ sempre um fence nunca submetido
// (gate0 r36: zero-end em q454, fence10289 alvo10487; drain0 r37:
// zero-end q397, fence8677 alvo9203). Gate de fence nao serializa o
// reuso (present/vblank tambem libera o produtor). Correcao: snapshot
// do segmento NO ENQUEUE p/ shadow em memoria fisica (alias C, mesma
// codificacao de chain do parser sub_82B31A90); a fila guest recebe o
// shadow e o produtor pode reusar o original livremente. Coalesce
// continua por segmento original (mapa shadow->original). Pacote
// desconhecido/extent grande/slot ocupado = fallback legado (original
// na fila, comportamento r36). F1_R37_SEG_SNAP=0 desliga (A/B).
struct F1SegSnapSlot {
    uint32_t seg = 0;
    std::vector<uint8_t> bytes;
    std::vector<std::pair<uint32_t, uint32_t>> chunks;  // src,len
    uint64_t last_use = 0;
    uint32_t restores = 0;
    // r48c closure: lista referenciada fora/invalida no snapshot.
    int closure_incomplete = 0;
    uint32_t closure_chunks = 0;
    // r50c IB closure
    uint32_t ib_chunks = 0;
    uint32_t ib_bytes = 0;
    int ib_incomplete = 0;
    uint32_t snap_fence_max = 0;
    uint64_t gen_seq = 0;  // r53c: seq do snapshot guardado (so diag)
    int r54c_early = 0;  // r54c: origem (early snap NAO promovido; sempre 0)
    int r55c_origin = 0;  // r55c: 0=enqueue 1=watch 2=concl (watch/concl NAO promovidos; sempre 0)
    int r56c_origin = 0;  // r56c: 0=enqueue 2=concl-fence (concl-fence NAO promovido/OFF; sempre 0)
    int r56c_store = 0;   // r56c: store via concl-fence (OFF; sempre 0)
};
static std::mutex f1_seg_snap_mutex;
// r53c contadores (ring de geracoes NAO promovido: mecanismo
// GEN_KEEP refutado em campo, keep=0; so vigilancia barata).
static std::atomic<uint64_t> r53c_prepare_n{0}, r53c_keep_n{0},
    r53c_store_n{0}, r53c_partial_keep_n{0};
// r54c: early snapshot NAO promovido (captura real ~33/90s mas o
// evento-alvo seg grande ib88 seguiu vetado r54c_early=0 e custo no
// caminho do produtor nao e zero). So contadores baratos de
// vigilancia: retornos cedo do prepare + partial hdr=0. Sem scan,
// sem gatilhos flush/vdswap/doorbell, sem env early-snap.
static std::atomic<uint64_t> r54c_partial_hdr0_n{0},
    r54c_ret_early_n{0}, r54c_ret_device_n{0}, r54c_ret_cap_n{0},
    r54c_ret_noslot_n{0};
// r55c: snapshot no sinal de conclusao TU230 + watcher NAO promovidos
// (captura provada nas 2 vias, mas veto nao reproduziu nem no off;
// concl dobra prepares, watcher custa thread+walk). So contadores de
// vigilancia + r55c_origin no veto/restore: sem hook TU230, sem thread,
// sem env concl/watch. Veto r50c intacto.
static std::atomic<uint64_t> r55c_watch_store_n{0},
    r55c_concl_call_n{0}, r55c_concl_store_n{0},
    r55c_partial_skip_n{0}, r55c_incomplete_skip_n{0};
// r56c: concl-large/dedupe-hash REFUTADOS em campo (veto ib88 com
// template identico; ablacacao sem dedupe vetou ib22 pequeno);
// concl-fence e candidato isolado OFF/opt-in (caminho stale nunca
// exercido, veto nao reproduziu nas pernas fence/hogs). NAO
// promovido: so contadores de vigilancia + r56c_origin/r56c_store
// no veto/restore. Sem hook TU230, sem pre-walk, sem env concl.
// Veto r50c intacto.
static std::atomic<uint64_t> r56c_concl_n{0}, r56c_fresh_skip_n{0},
    r56c_stale_bypass_n{0}, r56c_large_prepare_n{0}, r56c_store_n{0},
    r56c_partial_n{0}, r56c_incomplete_n{0}, r56c_keep_n{0};
static std::array<F1SegSnapSlot, 512> f1_seg_snap_slots{};
extern "C" int f1_segment_snapshot_prepare(uint8_t* base, uint32_t seg,
                                           uint32_t cpu,
                                           uint32_t* out_addr,
                                           uint32_t* out_queue) {
    static const bool enabled = [] {
        const char* e = std::getenv("F1_R37_SEG_SNAP");
        return !e || std::strcmp(e, "0") != 0;
    }();
    if (!enabled || !base || !guest_arena || !physical_memory ||
        cpu >= 6 || seg < 0x10000u) {
        r54c_ret_early_n.fetch_add(1, std::memory_order_relaxed);
        return 0;
    }
    const uint32_t device =
        graphics_user_data.load(std::memory_order_relaxed);
    if (!device) {
        r54c_ret_device_n.fetch_add(1, std::memory_order_relaxed);
        return 0;
    }
    {
        const uint64_t pn =
            r53c_prepare_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (pn % 200 == 0)
            std::fprintf(stderr,
                "R53C_STATS prepare=%llu keep=%llu store=%llu "
                "partial_keep=%llu\n",
                (unsigned long long)pn,
                (unsigned long long)r53c_keep_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r53c_store_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r53c_partial_keep_n.load(
                    std::memory_order_relaxed));
        if (pn % 200 == 0)
            std::fprintf(stderr,
                "R54C_STATS partial_hdr0=%llu ret_early=%llu "
                "ret_device=%llu ret_cap=%llu ret_noslot=%llu\n",
                (unsigned long long)r54c_partial_hdr0_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r54c_ret_early_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r54c_ret_device_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r54c_ret_cap_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r54c_ret_noslot_n.load(
                    std::memory_order_relaxed));
        if (pn % 200 == 0)
            std::fprintf(stderr,
                "R55C_STATS watch_store=%llu concl_call=%llu "
                "concl_store=%llu partial_skip=%llu "
                "incomplete_skip=%llu\n",
                (unsigned long long)r55c_watch_store_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r55c_concl_call_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r55c_concl_store_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r55c_partial_skip_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r55c_incomplete_skip_n.load(
                    std::memory_order_relaxed));
        if (pn % 200 == 0)
            std::fprintf(stderr,
                "R56C_STATS concl=%llu fresh_skip=%llu "
                "stale_bypass=%llu large_prepare=%llu store=%llu "
                "partial=%llu incomplete=%llu keep=%llu\n",
                (unsigned long long)r56c_concl_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r56c_fresh_skip_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r56c_stale_bypass_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r56c_large_prepare_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r56c_store_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r56c_partial_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r56c_incomplete_n.load(
                    std::memory_order_relaxed),
                (unsigned long long)r56c_keep_n.load(
                    std::memory_order_relaxed));
    }
    const uint32_t queue = device + 11576u + 108u * cpu;
    *out_queue = queue;
    auto rd32 = [&](uint32_t ea) {
        return __builtin_bswap32(
            *reinterpret_cast<uint32_t*>(base + ea));
    };
    // Walk dos pacotes (gramatica dos dois parsers guest):
    // sub_82B31A90: batch bit31=0 len=(hdr>>16)&0x7fff apos header;
    // 0x8c=12B set-callback; 0x8d=8B set-mask; 0xc0000000=fim;
    // outro 0xcxxxxxxx=chain p/ hdr+4. Demais hdr bit31=1 vao p/
    // sub_82B31720, comprimentos por byte alto: 0x80=252 (init
    // 248B), 0x81/0x8f=8, 0x83/84/85/86/87/8b=4, 0x88=8, 0x89=12,
    // 0x8a=20, 0x8e=16. 0x82 (loop sem avanco no parser B) e 0x90
    // (sub_82B2C768, avanco variavel) abortam p/ legado. Loops
    // 0x84/85/87 voltam a pkt salvo em state+372/376/380: no shadow
    // os ponteiros salvos sao do shadow, semantica preservada.
    // Entrada: dword em seg+0, primeiro pacote em seg+4
    // (parser: r3=entry+4, seg84=entry).
    struct Chunk {
        uint32_t src;
        uint32_t len;
        uint32_t chain_off;  // offset do chain hdr no chunk anterior
    };
    std::vector<Chunk> chunks;
    uint32_t total = 0;
    uint32_t chunk_src = seg;
    uint32_t pkt = seg + 4;
    uint32_t chain_off = 0xffffffffu;
    bool walk_complete = false;
    uint32_t walk_fail_hdr = 0;
    std::vector<uint32_t> r48c_list_ptrs;
    std::vector<std::pair<uint32_t,uint32_t>> r50c_ib_refs;  // (gpu_addr,dwords)
    for (int guard = 0; guard < 100000; ++guard) {
        if (pkt < 0x10000u || pkt >= 0xe0000000u || (pkt & 3u))
            break;
        const uint32_t hdr = rd32(pkt);
        walk_fail_hdr = hdr;
        if (hdr == 0) break;  // parcial: tail ainda nao escrito/limpo
        if (!(hdr & 0x80000000u)) {
            pkt += 4u + ((hdr >> 16) & 0x7fffu);
            continue;
        }
        if (hdr == 0x8c000000u) {
            pkt += 12;
            continue;
        }
        if (hdr == 0x8d000000u) {
            pkt += 8;
            continue;
        }
        if (hdr == 0x89000000u) {
            r48c_list_ptrs.push_back(rd32(pkt + 4));
            r48c_list_ptrs.push_back(rd32(pkt + 8));
            pkt += 12;
            continue;
        }
        if (hdr == 0x8a000000u) {
            r48c_list_ptrs.push_back(rd32(pkt + 8));
            r48c_list_ptrs.push_back(rd32(pkt + 12));
            pkt += 20;
            continue;
        }
        if ((hdr >> 24) == 0x81u || (hdr >> 24) == 0x8fu) {
            // r50c: submit IB (sub_82B1DA80 elem {hdr,w1}):
            // hdr&0xffffff = dwords, w1 = gpu addr do IB.
            r50c_ib_refs.emplace_back(rd32(pkt + 4), hdr & 0xffffffu);
            pkt += 8; continue;
        }
        if ((hdr >> 24) == 0x8eu) {
            // elem {w2,w3}: um e len, outro addr (ordem por plausibilidade)
            const uint32_t w2 = rd32(pkt + 8), w3 = rd32(pkt + 12);
            if (w2 && w2 < 0x100000u && w3 >= 0x10000u)
                r50c_ib_refs.emplace_back(w3, w2);
            else if (w3 && w3 < 0x100000u && w2 >= 0x10000u)
                r50c_ib_refs.emplace_back(w2, w3);
            pkt += 16; continue;
        }
        switch (hdr >> 24) {
            case 0x80: pkt += 252; continue;
            case 0x81: case 0x8f: case 0x88: pkt += 8; continue;
            case 0x83: case 0x84: case 0x85: case 0x86: case 0x87:
            case 0x8b: pkt += 4; continue;
            case 0x89: pkt += 12; continue;
            case 0x8a: pkt += 20; continue;
            case 0x8e: pkt += 16; continue;
            default: break;
        }
        if ((hdr & 0xc0000000u) == 0xc0000000u) {
            const uint32_t len = pkt + 4 - chunk_src;
            chunks.push_back({chunk_src, len, chain_off});
            total += len;
            if (hdr == 0xc0000000u) {
                walk_complete = true;
                break;
            }
            chain_off = total - 4;  // chain hdr = ultimo dword copiado
            chunk_src = hdr + 4;     // primeiro pacote do chunk seguinte
            pkt = chunk_src;
            if (chunks.size() > 512) break;
            continue;
        }
        static std::atomic<uint64_t> unknown_n{0};
        const uint64_t n =
            unknown_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (f1log::verbose() ? (n < 20 || n % 1000 == 0) : (n < 5 || n % 10000 == 0))
            std::fprintf(stderr,
                         "SEG_SNAP_UNKNOWN n=%llu seg=0x%08x pkt=0x%08x "
                         "hdr=0x%08x (fallback legado)\n",
                         static_cast<unsigned long long>(n), seg, pkt,
                         hdr);
        break;
    }
    if (!walk_complete && walk_fail_hdr == 0)
        r54c_partial_hdr0_n.fetch_add(1, std::memory_order_relaxed);
    if (!walk_complete) {
        // Snapshot parcial ate o pkt da falha (inclusive): restore
        // dos pacotes anteriores ainda salva o drain; descartar tudo
        // deixava o plateau BP12 sem slot (zero-end seg+4).
        if (pkt >= chunk_src && pkt < 0xe0000000u) {
            const uint32_t len = pkt + 4 - chunk_src;
            chunks.push_back({chunk_src, len, chain_off});
            total += len;
        }
        static std::atomic<uint64_t> partial_n{0};
        const uint64_t n =
            partial_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (f1log::verbose() ? (n < 20 || n % 1000 == 0) : (n < 5 || n % 10000 == 0))
            std::fprintf(stderr,
                         "SEG_SNAP_PARTIAL n=%llu seg=0x%08x pkt=0x%08x "
                         "hdr=0x%08x total=%u chunks=%zu\n",
                         static_cast<unsigned long long>(n), seg, pkt,
                         walk_fail_hdr, total, chunks.size());
        if (!total) return 0;
    }
    // Rodada38: funde chunks com gap pequeno (<=4KB) num chunk
    // contiguo copiando tambem o gap. Restore falhava
    // pkt-fora-snapshot (plateau seq235-239, fence6479): o pkt que o
    // parser le cai entre chunks do walk (chain salta p/ hdr+4 e o
    // conteudo entre o fim do chunk e o proximo src nao era
    // snapshotado). Gap grande = outra alocacao, nao funde.
    if (chunks.size() > 1) {
        std::vector<Chunk> merged;
        merged.push_back(chunks[0]);
        for (size_t i = 1; i < chunks.size(); ++i) {
            Chunk& last = merged.back();
            const uint32_t last_end = last.src + last.len;
            if (chunks[i].src >= last.src &&
                chunks[i].src <= last_end + 4096u &&
                chunks[i].src + chunks[i].len > last_end) {
                last.len = chunks[i].src + chunks[i].len - last.src;
            } else if (chunks[i].src + chunks[i].len <= last_end &&
                       chunks[i].src >= last.src) {
                // contido no anterior: nada a copiar
            } else {
                merged.push_back(chunks[i]);
            }
        }
        chunks = std::move(merged);
        total = 0;
        for (const Chunk& chunk : chunks) total += chunk.len;
    }
    // Observe-only: guarda copia host do segmento (slot estavel por
    // seg, refresh append-only; geracao nova substitui se nao ha
    // copia pendente na fila). A fila guest recebe o original
    // (return 0 = legado): shadow na fila quebrou a semantica guest
    // (plateau fence2367, mgr139, sem zero-end). O restore acontece
    // so na perda provada (zero-end no parser, f1_segment_restore).
    static const bool r50c_ib_on = [] {
        const char* e = std::getenv("F1_R50C_IB_CLOSURE");
        return !e || std::strcmp(e, "0") != 0;  // r50 default ON; =0 rollback (junto c/ stale guard)
    }();
    const uint32_t kSlotBytes = r50c_ib_on ? 256u * 1024u : 16u * 1024u;
    constexpr uint32_t kSlots = 512;
    if (!total || total > kSlotBytes) {
        r54c_ret_cap_n.fetch_add(1, std::memory_order_relaxed);
        return 0;
    }
    // r48c closure (default ON; F1_R48C_CLOSURE=0 rollback): snapshot
    // tambem das listas
    // referenciadas por 0x89 (w1/w2) e 0x8a (w2/w3), estrutura C90
    // node->end=*node, entradas [node+4,end), term=*end
    // (0xc0000000 ou proximo node). Crash lr82b30c98: restore do
    // segmento sozinho replaya 0x89 cuja lista foi limpa fora do
    // snapshot (term em seg+0x1084 = 0). Sem closure valida,
    // closure_incomplete marca o slot p/ guarda vetar o restore.
    static const bool closure_on = [] {
        const char* e = std::getenv("F1_R48C_CLOSURE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    int closure_incomplete = 0;
    uint32_t closure_chunks = 0;
    if (closure_on && walk_complete) {
        auto sane = [](uint32_t a) {
            return a >= 0x10000u && a < 0xe0000000u && !(a & 3u);
        };
        const std::vector<uint32_t>& list_ptrs = r48c_list_ptrs;
        for (uint32_t node : list_ptrs) {
            if (!node) continue;  // 31668 guarda r4!=0 no 2o uso
            bool ok = sane(node);
            for (int li = 0; ok && li < 8; ++li) {
                const uint32_t end = rd32(node);
                if (!sane(end) || end <= node || end - node > 8192u) {
                    ok = false; break;
                }
                const uint32_t len = end + 4 - node;
                bool covered = false;
                for (const Chunk& c : chunks)
                    if (node >= c.src && node + len <= c.src + c.len)
                        covered = true;
                if (!covered) {
                    if (total + len > kSlotBytes) { ok = false; break; }
                    chunks.push_back({node, len, 0xffffffffu});
                    total += len; ++closure_chunks;
                }
                const uint32_t term = rd32(end);
                if (term == 0xc0000000u) break;
                if (!sane(term)) { ok = false; break; }
                node = term;
                if (li == 7) ok = false;
            }
            if (!ok) closure_incomplete = 1;
        }
    }

    // r50c IB closure (default ON; F1_R50C_IB_CLOSURE=0 rollback): plateau fence-gap
    // ~450 sem WAIT pending pos-SEG_RESTORE seg+4 (c6/c8b/r49a-off2/
    // r49b-off2): closure r48c restaurou segmento+listas, mas os IBs
    // referenciados pelos pacotes 0x81/0x8f/0x8e ja tinham sido
    // reusados pelo produtor: replay submete IB de geracao mista
    // (PM4_IB_TRUNCATED/FRAMING_SKIPPED + FENCE_TAIL antigo +
    // MONOTONIC_SKIP logo apos o restore), o fence do tail se perde
    // e o guest espera p/ sempre (HOST_FENCE_TIMEOUT 10s, next
    // sobe ~82/ciclo). Snapshot tambem do payload de cada IB
    // (recursivo via pacotes INDIRECT 0x3f/0x37 enquadrados);
    // restore reaplica segmento+listas+IBs da mesma geracao.
    uint32_t ib_chunks = 0, ib_bytes = 0;
    int ib_incomplete = 0;
    if (r50c_ib_on && walk_complete && !r50c_ib_refs.empty()) {
        std::vector<std::pair<uint32_t,uint32_t>> stack = r50c_ib_refs;
        std::vector<std::pair<uint32_t,uint32_t>> seen;
        auto guest_alias = [](uint32_t gpu) {
            return (gpu & 0x1fffffffu) | 0xd0000000u;  // alias do segmento
        };
        while (!stack.empty()) {
            auto [gpu, dwords] = stack.back(); stack.pop_back();
            if (!gpu || !dwords || dwords > 16384u) {
                ib_incomplete = 1; continue;
            }
            const uint32_t src = guest_alias(gpu);
            const uint32_t len = dwords * 4u;
            bool dup = false;
            for (auto& p : seen) if (p.first == src && p.second >= len) dup = true;
            if (dup) continue;
            seen.emplace_back(src, len);
            bool covered = false;
            for (const Chunk& c : chunks)
                if (src >= c.src && src + len <= c.src + c.len) covered = true;
            if (!covered) {
                if (total + len > kSlotBytes) { ib_incomplete = 1; continue; }
                chunks.push_back({src, len, 0xffffffffu});
                total += len; ++ib_chunks; ib_bytes += len;
            }
            // nested INDIRECT: walk PM4 enquadrado do payload
            uint32_t cur = 0;
            while (cur < dwords) {
                const uint32_t h = rd32(src + cur * 4u);
                const uint32_t type = h >> 30;
                uint32_t payload = 0;
                if (type == 0 || type == 3) payload = ((h >> 16) & 0x3fffu) + 1;
                else if (type == 1) payload = 2;
                else if (type == 2 && h == 0x80000000u) payload = 0;
                else break;
                if (cur + 1 + payload > dwords) break;
                if (type == 3 && payload == 2 &&
                    (((h >> 8) & 0xffu) == 0x3fu || ((h >> 8) & 0xffu) == 0x37u)) {
                    const uint32_t a = rd32(src + (cur + 1) * 4u);
                    const uint32_t l = rd32(src + (cur + 2) * 4u) & 0xfffffu;
                    if (a && l && l <= 16384u) stack.emplace_back(a, l);
                }
                cur += 1 + payload;
            }
        }
        static std::atomic<uint64_t> ib_n{0};
        const uint64_t n = ib_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (f1log::verbose() ? (n < 20 || n % 1000 == 0) : (n < 5 || n % 10000 == 0))
            std::fprintf(stderr,
                "R50C_IB_CLOSURE n=%llu seg=0x%08x refs=%zu ib_chunks=%u "
                "ib_bytes=%u total=%u incomplete=%d\n",
                (unsigned long long)n, seg, r50c_ib_refs.size(),
                ib_chunks, ib_bytes, total, ib_incomplete);
    }
    auto& snap_mutex = f1_seg_snap_mutex;
    auto& slots = f1_seg_snap_slots;
    static uint64_t use_counter = 0;
    static std::atomic<uint64_t> snap_n{0}, max_extent{0}, gen_n{0};
    std::lock_guard lock(snap_mutex);
    auto seg_pending = [&](uint32_t target) {
        for (uint32_t c = 0; c < 6; ++c) {
            const uint32_t q = device + 11576u + 108u * c;
            uint32_t p = 0, cons = 0;
            if (!guest_arena->read_be32(q + 84, p) ||
                !guest_arena->read_be32(q + 88, cons) ||
                p < cons || p - cons >= 10000)
                continue;
            const uint32_t begin = p - cons > 4 ? p - 4 : cons;
            for (uint32_t i = begin; i < p; ++i) {
                uint32_t entry = 0;
                if (guest_arena->read_be32(q + 92 + (i & 3u) * 4,
                                           entry) &&
                    entry == target)
                    return true;
            }
        }
        return false;
    };
    uint32_t slot = kSlots;
    for (uint32_t i = 0; i < kSlots; ++i)
        if (slots[i].seg == seg) {
            slot = i;
            break;
        }
    if (slot == kSlots) {
        uint64_t oldest = UINT64_MAX;
        for (uint32_t i = 0; i < kSlots; ++i) {
            if (!slots[i].seg) {
                slot = i;
                break;
            }
            if (slots[i].last_use < oldest &&
                !seg_pending(slots[i].seg)) {
                oldest = slots[i].last_use;
                slot = i;
            }
        }
        if (slot == kSlots) {
            r54c_ret_noslot_n.fetch_add(1, std::memory_order_relaxed);
            return 0;
        }
        slots[slot] = F1SegSnapSlot{};
        slots[slot].seg = seg;
    }
    std::vector<uint8_t> fresh(total);
    uint32_t off = 0;
    for (const Chunk& chunk : chunks) {
        std::memcpy(fresh.data() + off, base + chunk.src, chunk.len);
        off += chunk.len;
    }
    const auto& stored = slots[slot].bytes;
    if (!walk_complete && total <= stored.size()) {
        r53c_partial_keep_n.fetch_add(1, std::memory_order_relaxed);
        // Parcial curto (segmento ja limpo no enqueue) nao substitui
        // snapshot bom maior: era o SEG_RESTORE_FAIL snapshot-zero.
        slots[slot].last_use = ++use_counter;
        return 0;
    }
    const bool append_only =
        stored.empty() ||
        (total >= stored.size() &&
         (stored.size() <= 4 ||
          std::memcmp(stored.data(), fresh.data(),
                      stored.size() - 4) == 0));
    if (!append_only && seg_pending(seg)) {
        r53c_keep_n.fetch_add(1, std::memory_order_relaxed);
        // Geracao nova com copia velha ainda na fila: mantem o
        // snapshot velho p/ restore; nao substitui.
        const uint64_t n =
            gen_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (f1log::verbose() ? (n < 20 || n % 1000 == 0) : (n < 5 || n % 10000 == 0))
            std::fprintf(stderr,
                         "SEG_SNAP_GEN_KEEP n=%llu seg=0x%08x "
                         "stored=%zu total=%u\n",
                         static_cast<unsigned long long>(n), seg,
                         stored.size(), total);
        slots[slot].last_use = ++use_counter;
        return 0;
    }
    if (!append_only) {
        const uint64_t n =
            gen_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (f1log::verbose() ? (n < 20 || n % 1000 == 0) : (n < 5 || n % 10000 == 0))
            std::fprintf(stderr,
                         "SEG_SNAP_GEN n=%llu seg=0x%08x stored=%zu "
                         "total=%u\n",
                         static_cast<unsigned long long>(n), seg,
                         stored.size(), total);
        slots[slot].restores = 0;
    }
    // r50c stale guard: max fence EVENT_WRITE_SHD no snapshot
    // (segmento+IBs). Restore de snapshot de geracao velha
    // (spin250: snap fence~195, fence atual 10891) replaya IBs
    // antigos em loop (q2 468->1985, MONOTONIC_SKIP x6024) e
    // congela o produtor: veto no restore, nao mascara fence.
    uint32_t snap_fence_max = 0;
    static const bool stale_scan = [] {
        const char* e = std::getenv("F1_R50C_STALE_GUARD");
        return !e || std::strcmp(e, "0") != 0;  // r50 default ON; =0 rollback
    }();
    for (size_t i = 0; stale_scan && i + 16 <= fresh.size(); i += 4) {
        auto be = [&](size_t o) {
            uint32_t v; std::memcpy(&v, fresh.data() + o, 4);
            return __builtin_bswap32(v);
        };
        if (be(i) != 0xc0025800u) continue;
        const uint32_t init = be(i + 4), addr = be(i + 8), val = be(i + 12);
        if (init < 64u && (addr & 3u) == 2u && (addr & ~3u) && val < 1000000u)
            snap_fence_max = std::max(snap_fence_max, val);
    }
    ++slots[slot].gen_seq;
    r53c_store_n.fetch_add(1, std::memory_order_relaxed);
    slots[slot].snap_fence_max = snap_fence_max;
    slots[slot].closure_incomplete = closure_incomplete;
    slots[slot].closure_chunks = closure_chunks;
    slots[slot].ib_chunks = ib_chunks;
    slots[slot].ib_bytes = ib_bytes;
    slots[slot].ib_incomplete = ib_incomplete;
    slots[slot].bytes = std::move(fresh);
    slots[slot].chunks.clear();
    for (const Chunk& chunk : chunks)
        slots[slot].chunks.emplace_back(chunk.src, chunk.len);
    slots[slot].last_use = ++use_counter;
    uint64_t prev_max = max_extent.load(std::memory_order_relaxed);
    while (total > prev_max &&
           !max_extent.compare_exchange_weak(
               prev_max, total, std::memory_order_relaxed)) {
    }
    const uint64_t n =
        snap_n.fetch_add(1, std::memory_order_relaxed) + 1;
    if (f1log::verbose() ? (n < 20 || n % 1000 == 0) : (n < 5 || n % 10000 == 0))
        std::fprintf(stderr,
                     "SEG_SNAP n=%llu seg=0x%08x total=%u chunks=%zu "
                     "max_extent=%llu gen=%llu\n",
                     static_cast<unsigned long long>(n), seg, total,
                     chunks.size(),
                     static_cast<unsigned long long>(
                         max_extent.load(std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         gen_n.load(std::memory_order_relaxed)));
    (void)out_addr;
    return 0;
}

// Rodada37 restore: parser bateu em header zero/0x0000ffff (segmento
// limpo/reusado pelo produtor antes do consumo). Restaura o snapshot
// do enqueue sobre o segmento original e o parser retenta o mesmo
// pkt. Limite por slot p/ nao virar loop se o snapshot tambem tiver
// zero ali. Retorna 1 se restaurou e o pkt ficou nao-zero.
extern "C" int f1_segment_restore(uint8_t* base, uint32_t seg,
                                  uint32_t pkt) {
    static const bool enabled = [] {
        const char* e = std::getenv("F1_R37_SEG_SNAP");
        return !e || std::strcmp(e, "0") != 0;
    }();
    if (!enabled || !base || !seg) return 0;
    std::lock_guard lock(f1_seg_snap_mutex);
    auto fail = [&](const char* why) {
        static std::atomic<uint64_t> fail_n{0};
        const uint64_t n =
            fail_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (n < 40 || n % 100 == 0)
            std::fprintf(stderr,
                         "SEG_RESTORE_FAIL n=%llu seg=0x%08x pkt=0x%08x "
                         "why=%s\n",
                         static_cast<unsigned long long>(n), seg, pkt,
                         why);
        return 0;
    };
    for (auto& slot : f1_seg_snap_slots) {
        if (slot.seg != seg || slot.bytes.empty()) continue;
        uint32_t off = 0xffffffffu;
        uint32_t acc = 0;
        for (const auto& [src, len] : slot.chunks) {
            if (pkt >= src && pkt + 4 <= src + len) {
                off = acc + (pkt - src);
                break;
            }
            acc += len;
        }
        if (off == 0xffffffffu || off + 4 > slot.bytes.size()) {
            std::fprintf(stderr,
                         "SEG_RESTORE_GAP seg=0x%08x pkt=0x%08x "
                         "bytes=%zu chunks:",
                         seg, pkt, slot.bytes.size());
            for (const auto& [src, len] : slot.chunks)
                std::fprintf(stderr, " [0x%08x+%u]", src, len);
            std::fprintf(stderr, "\n");
            return fail("pkt-fora-snapshot");
        }
        uint32_t snap_hdr = 0;
        std::memcpy(&snap_hdr, slot.bytes.data() + off, 4);
        snap_hdr = __builtin_bswap32(snap_hdr);
        if (snap_hdr == 0 || snap_hdr == 0x0000ffffu)
            return fail("snapshot-zero");
        {
            static const bool stale_guard = [] {
                const char* e = std::getenv("F1_R50C_STALE_GUARD");
                return !e || std::strcmp(e, "0") != 0;  // r50 default ON; =0 rollback
            }();
            const uint32_t cur_fence =
                r24i_fence_max.load(std::memory_order_relaxed);
            if (stale_guard && slot.snap_fence_max &&
                cur_fence > slot.snap_fence_max + 512u) {
                std::fprintf(stderr,
                    "R50C_STALE_VETO seg=0x%08x pkt=0x%08x snap_fence_max=%u "
                    "cur_fence=%u ib_chunks=%u r53c_seq=%llu "
                    "r54c_early=%d r55c_origin=%d "
                    "r56c_origin=%d r56c_store=%d\n",
                    seg, pkt, slot.snap_fence_max, cur_fence,
                    slot.ib_chunks,
                    (unsigned long long)slot.gen_seq,
                    slot.r54c_early, slot.r55c_origin,
                    slot.r56c_origin, slot.r56c_store);
                return fail("snapshot-stale-fence");
            }
        }
        if (slot.restores >= 8) return fail("limite-restores");
        // Rodada39 guarda anti-stale (F1_R39_RESTORE_GUARD=0 legado):
        // crash r38 def90b pos-restore hdr=0x80000000 pkt=seg+4,
        // parser chamou callback ctr=0 (snapshot de geracao ja
        // limpa/reusada). Valida a gramatica do snapshot a partir
        // do pkt: 0x8c set-callback com callback==0 ou zero antes
        // do fim 0xc0000000 = snapshot stale, nao restaura (plateau
        // nomeado em vez de crash). E restaura so do pkt em diante
        // no chunk dele + chunks seguintes: bytes ja consumidos
        // nao voltam (loop 0x84/85/87 releria pacote stale).
        static const bool guard_on = [] {
            const char* e = std::getenv("F1_R39_RESTORE_GUARD");
            return !e || std::strcmp(e, "0") != 0;
        }();
        size_t pkt_chunk = slot.chunks.size();
        {
            uint32_t a2 = 0;
            for (size_t ci = 0; ci < slot.chunks.size(); ++ci) {
                const auto& [src, len] = slot.chunks[ci];
                if (pkt >= src && pkt + 4 <= src + len) {
                    pkt_chunk = ci;
                    break;
                }
                a2 += len;
            }
            (void)a2;
        }
        if (guard_on) {
            auto snap32 = [&](uint32_t guest_addr) -> uint32_t {
                uint32_t a2 = 0;
                for (const auto& [src, len] : slot.chunks) {
                    if (guest_addr >= src &&
                        guest_addr + 4 <= src + len) {
                        uint32_t v = 0;
                        std::memcpy(&v,
                                    slot.bytes.data() + a2 +
                                        (guest_addr - src),
                                    4);
                        return __builtin_bswap32(v);
                    }
                    a2 += len;
                }
                return 0xffffffffu;
            };
            uint32_t cur = pkt;
            bool walk_ok = false;
            for (int step = 0; step < 100000; ++step) {
                const uint32_t hdr = snap32(cur);
                if (hdr == 0xffffffffu) { walk_ok = true; break; }
                if (hdr == 0 || hdr == 0x0000ffffu)
                    return fail("snapshot-stale-zero");
                if (!(hdr & 0x80000000u)) {
                    cur += 4u + ((hdr >> 16) & 0x7fffu);
                    continue;
                }
                if (hdr == 0x8c000000u) {
                    if (snap32(cur + 4) == 0)
                        return fail("snapshot-callback-zero");
                    cur += 12;
                    continue;
                }
                if (hdr == 0x8d000000u) { cur += 8; continue; }
                if (hdr == 0x89000000u || hdr == 0x8a000000u) {
                    // r48c: lista referenciada tem que estar no
                    // snapshot (closure) ou valida na memoria atual;
                    // term=0 fora do snapshot = crash 82b30c98.
                    static const bool closure_on = [] {
                        const char* e = std::getenv("F1_R48C_CLOSURE");
                        return !e || std::strcmp(e, "0") != 0;
                    }();
                    if (closure_on) {
                        if (slot.closure_incomplete)
                            return fail("snapshot-closure-incomplete");
                        const uint32_t ptrs[2] = {
                            snap32(cur + (hdr == 0x89000000u ? 4 : 8)),
                            snap32(cur + (hdr == 0x89000000u ? 8 : 12))};
                        for (uint32_t node : ptrs) {
                            if (!node) continue;
                            for (int li = 0; li < 8; ++li) {
                                const uint32_t end = snap32(node);
                                if (end == 0xffffffffu)
                                    return fail("snapshot-list-fora");
                                const uint32_t term = snap32(end);
                                if (term == 0xc0000000u) break;
                                if (term == 0 || term == 0xffffffffu ||
                                    term < 0x10000u || term >= 0xe0000000u)
                                    return fail("snapshot-list-term");
                                node = term;
                            }
                        }
                    }
                    cur += (hdr == 0x89000000u) ? 12 : 20;
                    continue;
                }
                switch (hdr >> 24) {
                    case 0x80: cur += 252; continue;
                    case 0x81: case 0x8f: case 0x88:
                        cur += 8; continue;
                    case 0x83: case 0x84: case 0x85: case 0x86:
                    case 0x87: case 0x8b:
                        cur += 4; continue;
                    case 0x8e: cur += 16; continue;
                    default: break;
                }
                if ((hdr & 0xc0000000u) == 0xc0000000u) {
                    if (hdr == 0xc0000000u) { walk_ok = true; break; }
                    cur = hdr + 4;  // chain
                    continue;
                }
                walk_ok = true;  // opcode fora da gramatica: nao veta
                break;
            }
            if (!walk_ok) return fail("snapshot-walk-longo");
        }
        ++slot.restores;
        acc = 0;
        for (size_t ci = 0; ci < slot.chunks.size(); ++ci) {
            const auto& [src, len] = slot.chunks[ci];
            if (guard_on && ci < pkt_chunk) { acc += len; continue; }
            if (guard_on && ci == pkt_chunk && pkt > src) {
                const uint32_t skip = pkt - src;
                std::memcpy(base + pkt,
                            slot.bytes.data() + acc + skip,
                            len - skip);
            } else {
                std::memcpy(base + src, slot.bytes.data() + acc, len);
            }
            acc += len;
        }
        static std::atomic<uint64_t> restore_n{0};
        const uint64_t n =
            restore_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (n < 40 || n % 100 == 0)
            std::fprintf(stderr,
                         "SEG_RESTORE n=%llu seg=0x%08x pkt=0x%08x "
                         "off=%u bytes=%zu hdr=0x%08x restores=%u "
                         "ib_chunks=%u ib_bytes=%u ib_incomplete=%d "
                         "r53c_seq=%llu r54c_early=%d r55c_origin=%d "
                         "r56c_origin=%d r56c_store=%d\n",
                         static_cast<unsigned long long>(n), seg, pkt,
                         off, slot.bytes.size(), snap_hdr,
                         slot.restores, slot.ib_chunks, slot.ib_bytes,
                         slot.ib_incomplete,
                         (unsigned long long)slot.gen_seq,
                         slot.r54c_early, slot.r55c_origin,
                         slot.r56c_origin, slot.r56c_store);
        return 1;
    }
    return fail("sem-slot");
}
// Rodada39 drain orientado a evento (definido apos o vblank loop):
// conclusao de fence/apresentacao pede dispatch source=0 imediato
// (coalescido na fila IRQ + rate-limit), em vez de esperar o tick
// de vblank 60Hz quantizar o WAIT descriptor+4==0 (~15,7ms avg,
// pkt60 21,1s/90s r38; 240Hz derrubou p/ 2,9s mas cadencia livre
// nao foi promovida). F1_R39_DRAIN_EVENT=1 liga (A/B); o tick
// 60Hz continua existindo (clock de apresentacao do guest).
static void request_drain_event();
// Rodada41 (sem testes ainda, default OFF): trailing-edge p/ os dois
// drops que re-quantizam o WAIT pkt60 no tick de vblank 16,7ms.
// (A) F1_R41_DRAIN_TRAILING=1: request_drain_event rate-limited
//     (1ms) DESCARTA o evento; se era o ultimo da rajada, o proximo
//     source=0 e o proximo flush ou o tick. US=0 piorou (r40:
//     seq315 steady0,90), entao o limite fica e so ganha a borda
//     final: um dispatch agendado p/ last+intervalo, coalescido
//     (1 pendente), taxa maxima inalterada.
// (B) F1_R41_FLUSH_TRAILING=1: flush bloqueado pelo escape do gate
//     ou pelo handshake current==4 retorna sem retry agendado; o
//     retry existente e o thread_checkpoint com throttle de 10ms
//     ou o proximo after_fence/parser_exit. Agenda 1 retry
//     coalescido (escape: no deadline do escape; handshake: 1ms).
//     O ramo progress-renew NAO agenda: parser drenando ja tem
//     evento (parser_exit) e retry frequente renovaria
//     blocked_since, adiando o escape (semantica do gate muda).
// Rollback: flags ausentes/0 = comportamento r40 (sem dispatch,
// retry ou log extra; r41_schedule_trailing nem e chamado).
// Delay >20ms nao agenda (o tick
// de 16,7ms chega antes; thread destacada longa nao vale).
static bool r41_drain_trailing_enabled() {
    // r59 device: default ON (A/B X11/APK loading; =0 rollback).
    static const bool on = [] {
        const char* e = std::getenv("F1_R41_DRAIN_TRAILING");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
static bool r41_flush_trailing_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R41_FLUSH_TRAILING");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
// scheduled deve ter vida de programa (static); limpa a flag ANTES
// de chamar fn p/ o fn poder reagendar se ainda estiver bloqueado.
static bool r41_schedule_trailing(std::atomic<bool>& scheduled,
                                  int64_t delay_us, void (*fn)()) {
    if (delay_us <= 0 || delay_us > 20000) return false;
    if (scheduled.exchange(true, std::memory_order_relaxed))
        return false;
    try {
        std::thread([&scheduled, delay_us, fn] {
            std::this_thread::sleep_for(
                std::chrono::microseconds(delay_us));
            scheduled.store(false, std::memory_order_relaxed);
            fn();
        }).detach();
    } catch (...) {
        scheduled.store(false, std::memory_order_relaxed);
        return false;
    }
    return true;
}
static std::atomic<bool> r41_flush_trailing_scheduled{false};
static void r41_flush_trailing_schedule(int64_t delay_us,
                                        const char* site) {
    if (!r41_flush_trailing_enabled()) return;
    if (!r41_schedule_trailing(r41_flush_trailing_scheduled, delay_us,
                               &flush_pending_fence_mirrors))
        return;
    static std::atomic<uint64_t> n{0};
    const uint64_t count =
        n.fetch_add(1, std::memory_order_relaxed) + 1;
    if (count < 20 || count % 1000 == 0)
        std::fprintf(stderr,
                     "R41_FLUSH_TRAILING n=%llu site=%s delay_us=%lld\n",
                     static_cast<unsigned long long>(count), site,
                     static_cast<long long>(delay_us));
}
static void flush_pending_fence_mirrors() {
    // rodada12 throughput/race: fence (direto no identifier ou mirror
    // da fence page) so e publicado quando o parser de segmento
    // drenou (nenhuma entrada ativa + backlog de copias zero). Antes
    // o fence avancava com IBs do produtor enquanto o parser ainda
    // submetia os IBs do segmento: produtor limpava/reusava o
    // segmento, parser drenava em zero-end/callback nulo sem submeter
    // os IBs que avancariam o fence seguinte (HOST_FENCE_TIMEOUT).
    // GPU real executa o segmento em ordem no stream; segurar a
    // publicacao do fence ate o parser consumir restaura essa ordem
    // sem inventar fence (valor so cai apos execucao real do batch,
    // no after_fence/checkpoint). F1_FENCE_GATE=0 desliga o gate.
    static const bool gate = [] {
        const char* e = std::getenv("F1_FENCE_GATE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    std::map<uint32_t, uint32_t> pending;
    {
        std::lock_guard lock(pending_fence_mirror_mutex);
        if (pending_fence_mirrors.empty()) return;
        if (gate && (segment_parser_active.load(
                         std::memory_order_relaxed) > 0 ||
                     segment_parser_backlog() > 0)) {
            // rodada13: o gate global starvava o fence. Com o spinner
            // do loading produzindo segmentos sem parar, o parser
            // (cpu2) esta ativo em praticamente todo checkpoint e o
            // mirror nunca publica: *identifier fica 4 (handshake),
            // Present gira em sub_82B1D5B0/sub_82B1A4A0 esperando
            // fence >= alvo e VdSwap para em ~60-68, com draws
            // continuando. O valor pendente ja executou no worker
            // (after_fence); segurar so protege contra o produtor
            // reusar o segmento antes do parser consumir. Escape por
            // idade: bloqueado >100 ms publica mesmo assim (parser
            // teve janela de sobra p/ consumir; sem isso e deadlock
            // logico, nao ordenacao).
            // rodada18 integrador (discriminador E, F1_R18E): alvo
            // sempre <=next-18 (IB ja submetido), delta ate 150,
            // parser_active=1/backlog=0 permanente: escape de 100 ms
            // e o caminho de publicacao do mirror. A/B gate=0 e
            // escape 5 ms c/ backlog=0 NAO fecharam menu e a run
            // final piorou (swaps 157 vs 196/300 s, IB_FRAMING
            // 1175): revertido p/ 100 ms conhecido. Pace VM e
            // throughput do worker lavapipe, nao deadlock de fence.
            static int64_t blocked_since_ms = 0;
            static uint64_t blocked_progress = 0;
            static const bool progress_aware = [] {
                const char* e = std::getenv("F1_FENCE_GATE_PROGRESS");
                return !e || std::strcmp(e, "0") != 0;
            }();
            const int64_t now_ms = diag_now_ms();
            // Progresso composto: enter/exit do parser + IBs
            // snapshotados (drain longo de um segmento so) + fences
            // executados no worker (parser bloqueado em wait_for_space
            // enquanto o worker drena). Sem isso um drain unico
            // >100ms nao gera enter/exit e o escape disparava no
            // meio dele (freeze r31b6 seq215, escape n=19 no onset).
            const uint64_t progress =
                segment_parser_progress.load(std::memory_order_relaxed) +
                diag_pm4_ib.load(std::memory_order_relaxed) +
                r24i_fence_n.load(std::memory_order_relaxed);
            if (!blocked_since_ms) {
                blocked_since_ms = now_ms;
                blocked_progress = progress;
            }
            if (progress_aware && progress != blocked_progress) {
                // Parser entrou/saiu desde o bloqueio: esta drenando,
                // nao travado. Renova a janela em vez de publicar o
                // fence no meio do drain (reuso de segmento/IB pelo
                // produtor = IB snapshot de geracao mista, fence do
                // tail perdido, produtor em GPU hung p/ sempre).
                // F1_FENCE_GATE_PROGRESS=0 = escape legado A/B.
                blocked_since_ms = now_ms;
                blocked_progress = progress;
                return;
            }
            // Rodada36: escape configuravel p/ A/B do plateau
            // (F1_FENCE_GATE_ESCAPE_MS; 100 = legado, valor alto =
            // nunca publicar com parser ativo/backlog).
            static const int64_t escape_ms = [] {
                const char* e = std::getenv("F1_FENCE_GATE_ESCAPE_MS");
                return e ? int64_t(std::atoll(e)) : int64_t(100);
            }();
            if (now_ms - blocked_since_ms < escape_ms) {
                // R41-B (OFF): retry no deadline do escape em vez
                // de esperar o throttle de 10ms do checkpoint.
                r41_flush_trailing_schedule(
                    (escape_ms - (now_ms - blocked_since_ms)) * 1000,
                    "escape");
                return;
            }
            static std::atomic<uint64_t> escape_n{0};
            const uint64_t n =
                escape_n.fetch_add(1, std::memory_order_relaxed) + 1;
            if (n < 20 || n % 100 == 0)
                std::fprintf(stderr,
                    "FENCE_GATE_ESCAPE n=%llu blocked_ms=%lld "
                    "parser_active=%d backlog=%u pending=%zu\n",
                    static_cast<unsigned long long>(n),
                    static_cast<long long>(now_ms - blocked_since_ms),
                    segment_parser_active.load(
                        std::memory_order_relaxed),
                    segment_parser_backlog(),
                    pending_fence_mirrors.size());
            blocked_since_ms = 0;
        }
        // identifier+0/descriptor+0 tambem e o comando do handshake
        // de interrupt (4 = callback pendente, handler limpa p/ 0).
        // Publicar o fence diferido por cima do 4 quebra o WAIT do
        // stream seguinte; espera o handshake fechar.
        if (guest_arena) {
            for (const auto& [address, value] : pending_fence_mirrors) {
                (void)value;
                if (address & 4u) continue;  // +4 = IB, nao comando
                uint32_t current = 0;
                if (guest_arena->read_be32(address, current) &&
                    current == 4u) {
                    // R41-B (OFF): handshake fechando nao gera
                    // evento; retry 1ms em vez de checkpoint 10ms/
                    // proximo flush. Nao pede drain aqui: quem limpa
                    // o 4 e o handler source=1, nao o drain source=0
                    // (hipotese a discriminar se B nao ganhar).
                    r41_flush_trailing_schedule(1000, "handshake");
                    return;
                }
            }
        }
        pending.swap(pending_fence_mirrors);
        pending_fence_any.store(false, std::memory_order_relaxed);
    }
    if (!guest_arena) return;
    for (const auto& [address, value] : pending) {
        if (fence_monotonic_enabled() && !(address & 4u)) {
            uint32_t current = 0;
            if (guest_arena->read_be32(address, current) &&
                current != 4u && value < current) {
                fence_note_regressive_skip(address, current, value,
                                           "flush");
                continue;
            }
        }
        guest_arena->write_be32(address, value);
    }
    if (!pending.empty()) request_drain_event();
}
static std::mutex title_termination_mutex;
static std::map<uint32_t, uint32_t> title_termination_callbacks;
static uintptr_t runner_image_base = 0;

static void f1_v187_emit_overlap(const char* phase, uint8_t* base,
                                 uint32_t ea_ppc, uint32_t ea_host,
                                 uint32_t node) {
    F1_LOG_COUNT("trace_hook");  // r58: TRACE_* so com F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    constexpr uint32_t window = 0xFCDFC458u;
    if (!guest_arena || !guest_arena->is_accessible(window, 5, PROT_READ)) return;
    uint32_t node_plus8=0, node_plus12=0;
    const bool node8=guest_arena->read_be32(node+8,node_plus8);
    const bool node12=guest_arena->read_be32(node+12,node_plus12);
    const auto page_alloc=physical_memory
        ? physical_memory->allocation_identity(window,5) : std::nullopt;
    const auto node_alloc=physical_memory
        ? physical_memory->allocation_identity(node,16) : std::nullopt;
    std::fprintf(stderr,
        "TRACE_V187_OVERLAP phase=%s ea_ppc=0x%08x ea_host_guest=0x%08x host_address=%p allocation_id=",
        phase,ea_ppc,ea_host,static_cast<void*>(base+ea_host));
    if(page_alloc) std::fprintf(stderr,"%llu allocation_base=0x%08x physical_base=0x%08x allocation_bytes=0x%llx",
        static_cast<unsigned long long>(page_alloc->id),page_alloc->guest_base,
        page_alloc->physical_base,static_cast<unsigned long long>(page_alloc->size));
    else std::fputs("none",stderr);
    std::fprintf(stderr," node=0x%08x node_alloc_id=",node);
    if(node_alloc) std::fprintf(stderr,"%llu node_alloc_base=0x%08x node_physical_base=0x%08x",
        static_cast<unsigned long long>(node_alloc->id),node_alloc->guest_base,node_alloc->physical_base);
    else std::fputs("none",stderr);
    std::fprintf(stderr," node_plus8=%s%08x node_plus12=%s%08x window_start=0x%08x bytes=",
        node8?"":"????????",node_plus8,node12?"":"????????",node_plus12,window);
    for(uint32_t i=0;i<5;++i) std::fprintf(stderr,"%02x",unsigned(base[window+i]));
    std::fputc('\n',stderr); std::fflush(stderr);
}
extern "C" void f1_trace_ring_pop(PPCContext& ctx, uint8_t*) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    static std::atomic<unsigned> seen{0};
    const uint32_t queue = ctx.r3.u32;
    if ((queue & 0x0FFFFFFFu) != 0x0CDFC76Cu || !guest_arena ||
        queue > GuestArena::guest_size - 0x80 ||
        !guest_arena->is_accessible(queue, 0x80, PROT_READ)) return;
    const unsigned call = seen.fetch_add(1, std::memory_order_relaxed);
    if (call >= 128) return;
    std::fprintf(stderr,
        "TRACE_RING_TARGET call=%u q=0x%08x out=0x%08x lr=0x%08llx active=%u guest_tid=%u host_tid=%ld ctx=%p words:",
        call, queue, ctx.r4.u32, static_cast<unsigned long long>(ctx.lr),
        unsigned(active_context == &ctx), f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)), static_cast<void*>(&ctx));
    for (uint32_t off=0; off<0x80; off+=4) {
        uint32_t word=0;
        if (!guest_arena->read_be32(queue+off, word)) break;
        std::fprintf(stderr, " +%02x=%08x", off, word);
    }
    std::fputc('\n', stderr);
}



extern "C" void f1_trace_list_init_entry(PPCContext& ctx, uint8_t*, uint32_t function) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    static std::atomic<unsigned> seen{0};
    if (seen.fetch_add(1, std::memory_order_relaxed) >= 64) return;
    std::fprintf(stderr,
        "TRACE_LIST_INIT_ENTRY function=0x%08x caller_lr=0x%08llx r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x r28=%08x r29=%08x r30=%08x r31=%08x guest_tid=%u host_tid=%ld fields=",
        function,static_cast<unsigned long long>(ctx.lr),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r6.u32,ctx.r7.u32,ctx.r8.u32,ctx.r28.u32,ctx.r29.u32,ctx.r30.u32,ctx.r31.u32,
        f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
    for (uint32_t offset=0; offset<0x20; offset+=4) {
        uint32_t value=0;
        if (!guest_arena || !guest_arena->read_be32(ctx.r3.u32+offset,value)) { std::fprintf(stderr," +%02x=<unreadable>",offset); break; }
        std::fprintf(stderr," +%02x=%08x",offset,value);
    }
    std::fputc('\n',stderr);
}

extern "C" void f1_trace_guest_store_target(PPCContext& ctx, uint8_t* base, uint32_t address, uint32_t width, uint64_t value, uint32_t site, uint32_t guest_pc) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    uint32_t watched=0;
    bool watched_target=false;
    const uint32_t canonical=address & 0x0FFFFFFFu;
    const uint32_t watch_count=std::min<uint32_t>(watched_guest_store_count.load(std::memory_order_relaxed), watched_guest_store_addresses.size());
    for(uint32_t i=0;i<watch_count;++i) {
        const uint32_t candidate=watched_guest_store_addresses[i].load(std::memory_order_relaxed);
        if(!candidate) continue;
        const uint32_t watch_canonical=candidate & 0x0FFFFFFFu;
        if(uint64_t(canonical)<uint64_t(watch_canonical)+4 && uint64_t(canonical)+width>watch_canonical) {
            watched=candidate;
            watched_target=true;
            break;
        }
    }
    const bool old_target=canonical==0x0CDFC778u;
    const bool queue_page_target=canonical>=0x0CDFC454u && canonical<0x0CDFC460u;
    const bool list_membership_target=canonical==0x0CDFD2C8u;
    if (list_membership_target) { watched=0xFCDFD2C8u; watched_target=true; }
    if ((!old_target && !watched_target && !queue_page_target) || !guest_arena) return;
    uint32_t old=0, r25_next=0;
    const bool readable=guest_arena->read_be32(address,old);
    const bool source_readable=guest_arena->read_be32(ctx.r25.u32+4,r25_next);
    std::fprintf(stderr,
        "TRACE_TARGET_FIELD_WRITE watched=%u watch_ea=0x%08x site=%u pc=0x%08x ea=0x%08x width=%u old=%s%08x value=0x%016llx lr=0x%08llx r3=%08x r4=%08x r5=%08x r9=%08x r10=%08x r11=%08x r25=%08x r25_plus4=%s%08x r28=%08x r29=%08x r30=%08x r31=%08x guest_tid=%u host_tid=%ld\n",
        unsigned(watched_target),watched,site,guest_pc,address,width,readable?"":"????????",old,static_cast<unsigned long long>(value),
        static_cast<unsigned long long>(ctx.lr),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r9.u32,ctx.r10.u32,ctx.r11.u32,ctx.r25.u32,source_readable?"":"????????",r25_next,ctx.r28.u32,ctx.r29.u32,ctx.r30.u32,ctx.r31.u32,
        f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
    if(queue_page_target && guest_arena->is_accessible(address,width,PROT_READ)) {
        std::fprintf(stderr,"TRACE_QUEUE_PAGE_STORE pc=0x%08x ea=0x%08x width=%u value=0x%016llx base_match=%u bytes=",guest_pc,address,width,static_cast<unsigned long long>(value),unsigned(base==guest_arena->base()));
        for(uint32_t i=0;i<width;++i) std::fprintf(stderr,"%02x",unsigned(base[address+i]));
        std::fputc('\n',stderr);
    }
}


extern "C" void f1_trace_ring_store(PPCContext& ctx, uint8_t* base, uint32_t address,
                                      uint64_t value, uint32_t width, uint32_t site, uint32_t guest_pc) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    if (guest_pc==0x82F88B68u && (address & 0x0FFFFFFFu)==0x0CDFC459u)
        f1_v187_emit_overlap("insert-before-stw",base,address,address,ctx.r3.u32);
    if (!guest_arena || width != 4) return;
    const uint32_t canonical = address & 0x0FFFFFFFu;
    const bool ring_target = canonical >= 0x0CDFC75Cu && canonical < 0x0CDFC79Cu;
    const bool list_link_target = canonical == 0x0CDFD2C8u;
    if ((!ring_target && !list_link_target) || !guest_arena) return;
    uint32_t old = 0;
    const bool readable = guest_arena->read_be32(address, old);
    std::fprintf(stderr,
        "%s site=%u pc=0x%08x ea=0x%08x old=%s%08x new=%08x lr=0x%08llx r3=%08x r4=%08x r9=%08x r10=%08x r11=%08x r30=%08x r31=%08x tid=%u host=%ld\n",
        list_link_target ? "TRACE_LIST_LINK_STORE" : "TRACE_RING_STORE",
        site, guest_pc, address, readable ? "" : "????????", old, uint32_t(value),
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32, ctx.r9.u32,
        ctx.r10.u32, ctx.r11.u32, ctx.r30.u32, ctx.r31.u32,
        f1_thread_runtime::GuestThread::current_thread_id(), static_cast<long>(syscall(SYS_gettid)));
}

extern "C" void f1_trace_unmapped_guest_access(PPCContext& ctx, uint8_t*,
                                                  uint32_t stage, uint32_t address,
                                                  uint32_t width, uint32_t write_access) {
    if (!guest_arena || guest_arena->is_accessible(address, width,
            write_access ? PROT_WRITE : PROT_READ)) return;
    if (!F1_LOG_DUE("trace_unmapped", 5, 1000)) return;  // r58
    std::fprintf(stderr,
        "TRACE_UNMAPPED_GUEST_ACCESS stage=%u kind=%s ea=0x%08x width=%u lr=0x%08llx r3=%08x r4=%08x r9=%08x r10=%08x r11=%08x r26=%08x r31=%08x\n",
        stage, write_access ? "store" : "load", address, width,
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32,
        ctx.r9.u32, ctx.r10.u32, ctx.r11.u32, ctx.r26.u32, ctx.r31.u32);
}

extern "C" void f1_trace_sub_83005b28_entry(PPCContext& ctx, uint8_t*) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    static std::atomic<unsigned> seen{0};
    const uint32_t watched=ctx.r4.u32+8;
    const uint32_t watch_index=watched_guest_store_count.fetch_add(1,std::memory_order_relaxed);
    if(watch_index<watched_guest_store_addresses.size())
        watched_guest_store_addresses[watch_index].store(watched,std::memory_order_relaxed);
    if (seen.fetch_add(1,std::memory_order_relaxed)>=128) return;
    std::fprintf(stderr,
        "TRACE_SUB_83005B28_ENTRY caller_lr=0x%08llx r3=0x%08x r4=0x%08x r5=0x%08x watch_ea=0x%08x guest_tid=%u host_tid=%ld fields=",
        static_cast<unsigned long long>(ctx.lr),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,watched,
        f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
    for(uint32_t off=0;off<48;off+=4) {
        uint32_t value=0;
        if(!guest_arena || !guest_arena->read_be32(ctx.r5.u32+off,value)) {
            std::fprintf(stderr," +%02x=<unreadable>",off); break;
        }
        std::fprintf(stderr," +%02x=%08x",off,value);
    }
    std::fputs(" r4_fields=",stderr);
    for(uint32_t off=0;off<48;off+=4) {
        uint32_t value=0;
        if(!guest_arena || !guest_arena->read_be32(ctx.r4.u32+off,value)) {
            std::fprintf(stderr," +%02x=<unreadable>",off); break;
        }
        std::fprintf(stderr," +%02x=%08x",off,value);
    }
    std::fputc('\n',stderr);
}

extern "C" void f1_trace_list_pointer_load(PPCContext& ctx, uint8_t*, uint32_t stage) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    if (!guest_arena || stage < 1 || stage > 3) return;
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    uint32_t raw_value = 0;
    const bool raw_read = guest_arena->read_be32(ctx.r11.u32, raw_value);
    std::fprintf(stderr,
        "TRACE_LIST_POINTER_LOAD stage=%u tid=%u host_tid=%ld lr=0x%08llx r31=0x%08x r11=0x%08x r10=0x%08x raw_at_r11=%s%08x",
        stage, tid, static_cast<long>(syscall(SYS_gettid)),
        static_cast<unsigned long long>(ctx.lr), ctx.r31.u32, ctx.r11.u32, ctx.r10.u32,
        raw_read ? "" : "????????", raw_value);
    if (guest_arena->is_accessible(ctx.r11.u32, 4, PROT_READ)) {
        std::fputs(" bytes=", stderr);
        for (uint32_t i = 0; i < 4; ++i)
            std::fprintf(stderr, "%02x", unsigned(guest_arena->base()[ctx.r11.u32 + i]));
    }
    std::fputc('\n', stderr);
}

extern "C" void f1_trace_list_call_args(PPCContext& ctx, uint8_t*, uint32_t site) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    if (!guest_arena || (site != 0x82FE9030u && site != 0x82FE9050u)) return;
    auto word=[](uint32_t address, uint32_t& value) { return guest_arena->read_be32(address,value); };
    std::fprintf(stderr,"TRACE_LIST_CALL_ARGS guest_tid=%u host_tid=%ld site=0x%08x r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x r9=%08x r24=%08x r23=%08x r30=%08x r31=%08x lr=0x%08llx sp=%08x",
        f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)),site,ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r6.u32,ctx.r7.u32,ctx.r8.u32,ctx.r9.u32,ctx.r24.u32,ctx.r23.u32,ctx.r30.u32,ctx.r31.u32,
        static_cast<unsigned long long>(ctx.lr),ctx.r1.u32);
    for (uint32_t off : {80u,84u,88u,92u,96u,100u}) { uint32_t value=0; if(word(ctx.r1.u32+off,value)) std::fprintf(stderr," stack+%02x=%08x",off,value); else std::fprintf(stderr," stack+%02x=?",off); }
    for (uint32_t object : {ctx.r5.u32,ctx.r7.u32,ctx.r24.u32,ctx.r23.u32}) {
        std::fprintf(stderr," obj@%08x",object);
        for(uint32_t off : {0u,4u,8u,12u,16u,20u}) { uint32_t value=0; if(word(object+off,value)) std::fprintf(stderr," +%02x=%08x",off,value); else std::fprintf(stderr," +%02x=?",off); }
    }
    std::fputc('\n',stderr);
}

extern "C" void f1_arm_list_pointer_page_watch(PPCContext& ctx, uint8_t* base, uint32_t address, uint32_t value, uint32_t guest_pc) {
    if (!guest_arena || (address & 0x0FFFFFFFu) != 0x0CDFC458u || value != 0xFCDFC455u) return;
    if (list_hw_watch_fd.load(std::memory_order_acquire) >= 0) return;
    perf_event_attr attr{};
    attr.type=PERF_TYPE_BREAKPOINT;
    attr.size=sizeof(attr);
    attr.bp_type=HW_BREAKPOINT_W;
    attr.bp_addr=reinterpret_cast<uintptr_t>(base+(address & ~uint32_t(3)));
    attr.bp_len=HW_BREAKPOINT_LEN_4;
    attr.sample_period=1;
    attr.disabled=1;
    attr.exclude_kernel=1;
    attr.exclude_hv=1;
    const pid_t tid=static_cast<pid_t>(syscall(SYS_gettid));
    const int fd=static_cast<int>(syscall(SYS_perf_event_open,&attr,tid,-1,-1,PERF_FLAG_FD_CLOEXEC));
    if(fd<0) {
        std::fprintf(stderr,"TRACE_LIST_HW_WATCH_ARM_FAILED pc=0x%08x ea=0x%08x errno=%d tid=%u host_tid=%ld\n",guest_pc,address,errno,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(tid));
        return;
    }
    f_owner_ex owner{}; owner.type=F_OWNER_TID; owner.pid=tid;
    bool ok=fcntl(fd,F_SETOWN_EX,&owner)==0 && fcntl(fd,F_SETSIG,SIGTRAP)==0 &&
        fcntl(fd,F_SETFL,O_ASYNC|O_NONBLOCK)==0 && ioctl(fd,PERF_EVENT_IOC_RESET,0)==0 &&
        ioctl(fd,PERF_EVENT_IOC_ENABLE,0)==0;
    if(!ok) {
        const int err=errno; close(fd);
        std::fprintf(stderr,"TRACE_LIST_HW_WATCH_ARM_FAILED pc=0x%08x ea=0x%08x errno=%d stage=fcntl-ioctl tid=%u host_tid=%ld\n",guest_pc,address,err,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(tid));
        return;
    }
    list_hw_watch_fd.store(fd,std::memory_order_release);
    uint32_t raw=0; guest_arena->read_be32(address,raw);
    std::fprintf(stderr,"TRACE_LIST_HW_WATCH_ARM pc=0x%08x ea=0x%08x host_ea=%p width=4 access=write initial=0x%08x tid=%u host_tid=%ld fd=%d\n",
        guest_pc,address,static_cast<void*>(base+address),raw,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(tid),fd);
    (void)ctx;
}

extern "C" void f1_rearm_list_pointer_page_watch(PPCContext&, uint8_t*, uint32_t) {}

extern "C" void f1_trace_list_function_store(PPCContext& ctx, uint8_t* base, uint32_t site, uint32_t address, uint32_t width, uint64_t value, uint32_t guest_pc, uint32_t after) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    const uint32_t canonical=address & 0x0FFFFFFFu;
    const bool target=(canonical>=0x0CDFC454u && canonical<0x0CDFC461u) || (canonical>=0x0CDFD274u && canonical<0x0CDFD2CCu);
    if (!guest_arena || !target) return;
    if ((guest_pc==0x8300C388u || guest_pc==0x8300C398u) &&
        canonical>=0x0CDFC454u && canonical<0x0CDFC460u) {
        const char* phase = guest_pc==0x8300C388u
            ? (after ? "transfer-8300c388-after" : "transfer-8300c388-before")
            : (after ? "transfer-8300c398-after" : "transfer-8300c398-before");
        f1_v187_emit_overlap(phase,base,address,address,0xFCDFD2BCu);
        std::fprintf(stderr,
            "TRACE_V187_TRANSFER_STORE phase=%s site=%u pc=0x%08x ea_ppc=0x%08x width=%u value=0x%08llx r3=%08x r4=%08x r9=%08x r10=%08x r11=%08x r25=%08x r29=%08x r30=%08x r31=%08x\n",
            after ? "after" : "before",site,guest_pc,address,width,
            static_cast<unsigned long long>(value),ctx.r3.u32,ctx.r4.u32,ctx.r9.u32,
            ctx.r10.u32,ctx.r11.u32,ctx.r25.u32,ctx.r29.u32,ctx.r30.u32,ctx.r31.u32);
    }
    uint32_t aligned_value=0;
    guest_arena->read_be32(address & ~uint32_t(3), aligned_value);
    std::fprintf(stderr,"TRACE_LIST_FUNCTION_STORE site=%u stage=%s pc=0x%08x ea=0x%08x aligned_ea=0x%08x aligned_value=%08x width=%u value=0x%016llx tid=%u host_tid=%ld r3=%08x r4=%08x r5=%08x r10=%08x r11=%08x r25=%08x r29=%08x r30=%08x r31=%08x bytes=",
        site,after?"after":"before",guest_pc,address,address & ~uint32_t(3),aligned_value,width,static_cast<unsigned long long>(value),f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r10.u32,ctx.r11.u32,ctx.r25.u32,ctx.r29.u32,ctx.r30.u32,ctx.r31.u32);
    if(guest_arena->is_accessible(address,width,PROT_READ)) for(uint32_t i=0;i<width;i++) std::fprintf(stderr,"%02x",unsigned(base[address+i])); else std::fputs("<unreadable>",stderr);
    std::fputc('\n',stderr);
    if(guest_pc==0x8300C398u && (address & 0x0FFFFFFFu)==0x0CDFC458u)
        f1_v187_emit_overlap(after ? "drain-after" : "drain-before",base,address,address,0xFCDFD2BCu);
    if(after && guest_pc==0x8300C398u && (address & 0x0FFFFFFFu)==0x0CDFC458u && uint32_t(value)==0xFCDFC455u)
        f1_arm_list_pointer_page_watch(ctx,base,address,uint32_t(value),guest_pc);
}

extern "C" void f1_trace_list_function_load(PPCContext& ctx, uint8_t* base, uint32_t site, uint32_t address, uint32_t value, uint32_t guest_pc) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    const uint32_t canonical=address & 0x0FFFFFFFu;
    const bool target=(canonical>=0x0CDFC454u && canonical<0x0CDFC461u) || (canonical>=0x0CDFD274u && canonical<0x0CDFD2CCu);
    if (!guest_arena || !target) return;
    const uint32_t aligned=address & ~uint32_t(3);
    uint32_t aligned_value=0;
    for(uint32_t i=0;i<4;i++) aligned_value=(aligned_value<<8)|uint32_t(base[aligned+i]);
    std::fprintf(stderr,"TRACE_LIST_FUNCTION_LOAD site=%u pc=0x%08x ea=0x%08x value=0x%08x aligned_ea=0x%08x aligned_value=0x%08x tid=%u host_tid=%ld bytes=",site,guest_pc,address,value,aligned,aligned_value,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
    if(guest_arena->is_accessible(address,4,PROT_READ)) for(uint32_t i=0;i<4;i++) std::fprintf(stderr,"%02x",unsigned(base[address+i])); else std::fputs("<unreadable>",stderr);
    std::fputc('\n',stderr);
}

extern "C" void f1_trace_list_insert_store(PPCContext& ctx, uint8_t* base,
                                               uint32_t phase, uint32_t address,
                                               uint32_t value) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    const uint32_t canonical = address & 0x0FFFFFFFu;
    const bool queue_link = canonical >= 0x0CDFC454u && canonical < 0x0CDFC460u;
    const bool watched_node_link = canonical == 0x0CDFD2C8u;
    if (!guest_arena || (!queue_link && !watched_node_link)) return;
    std::fprintf(stderr,
        "TRACE_LIST_INSERT_STORE phase=%u tid=%u host_tid=%ld ea=0x%08x value=0x%08x lr=0x%08llx r3=0x%08x r4=0x%08x r31=0x%08x r11=0x%08x bytes=",
        phase, f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)), address, value,
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32,
        ctx.r31.u32, ctx.r11.u32);
    if (guest_arena->is_accessible(address, 4, PROT_READ)) {
        for (uint32_t i = 0; i < 4; ++i)
            std::fprintf(stderr, "%02x", unsigned(base[address + i]));
    } else std::fputs("<unreadable>", stderr);
    std::fputc('\n', stderr);
}

extern "C" void f1_trace_list_handler_entry(PPCContext& ctx, uint8_t* base) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    static std::atomic<unsigned> seen{0};
    if(!guest_arena) return;
    uint32_t object_link=0, object_flags=0;
    const bool link_readable=guest_arena->read_be32(ctx.r5.u32+12,object_link);
    const bool flags_readable=guest_arena->read_be32(ctx.r5.u32,object_flags);
    const bool sentinel_link=(link_readable && ((object_link & 0x0FFFFFFFu)==0x0CDFC455u)) ||
        ((ctx.r7.u32 & 0x0FFFFFFFu)==0x0CDFC455u);
    if(!sentinel_link) return;
    const unsigned call=seen.fetch_add(1,std::memory_order_relaxed);
    const uint64_t head_ea64=uint64_t(object_link)+4;
    const uint32_t head_ea=uint32_t(head_ea64);
    std::fprintf(stderr,
        "TRACE_LIST_SENTINEL_ENTRY call=%u guest_tid=%u host_tid=%ld lr=0x%08llx r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x r9=%08x object_flags=%s%08x object_link=%s%08x first_ea=0x%08x base=%p arena=%p base_match=%u",
        call,f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)),static_cast<unsigned long long>(ctx.lr),ctx.r3.u32,ctx.r4.u32,ctx.r5.u32,ctx.r6.u32,ctx.r7.u32,ctx.r8.u32,ctx.r9.u32,
        flags_readable?"":"????????",object_flags,link_readable?"":"????????",object_link,head_ea,
        static_cast<void*>(base),static_cast<void*>(guest_arena->base()),unsigned(base==guest_arena->base()));
    if(head_ea64<=UINT32_MAX && guest_arena->is_accessible(head_ea,4,PROT_READ)) {
        const uint32_t aligned_ea=head_ea & ~uint32_t(3);
        const uint32_t aligned_value=PPC_LOAD_U32(aligned_ea);
        const uint32_t raw_be=(uint32_t(base[head_ea])<<24)|(uint32_t(base[head_ea+1])<<16)|(uint32_t(base[head_ea+2])<<8)|uint32_t(base[head_ea+3]);
        std::fprintf(stderr," first_load=%08x raw_be=%08x aligned_ea=0x%08x aligned_value=%08x bytes=",PPC_LOAD_U32(head_ea),raw_be,aligned_ea,aligned_value);
        for(uint32_t i=0;i<4;++i) std::fprintf(stderr,"%02x",unsigned(base[head_ea+i]));
    } else std::fputs(" first_load=<unreadable>",stderr);
    const uint32_t q_addr=ctx.r7.u32 & ~uint32_t(3);
    std::fprintf(stderr," r7_aligned=0x%08x words=",q_addr);
    for(uint32_t off=0;off<16;off+=4) {
        uint32_t qword=0;
        if(guest_arena->read_be32(q_addr+off,qword)) std::fprintf(stderr,"%s%08x",off?",":"",qword);
        else { std::fputs("<unreadable>",stderr); break; }
    }
    std::fputs(" object_fields=",stderr);
    for(uint32_t off=0;off<0x18;off+=4) {
        uint32_t value=0;
        if(guest_arena->read_be32(ctx.r5.u32+off,value)) std::fprintf(stderr," +%02x=%08x",off,value);
        else { std::fprintf(stderr," +%02x=<unreadable>",off); break; }
    }
    std::fputc('\n',stderr);
}

extern "C" void f1_trace_queue_helper_entry(PPCContext& ctx, uint8_t*) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    static std::atomic<unsigned> seen{0};
    if (!(ctx.r5.u32 & 1u) || seen.fetch_add(1, std::memory_order_relaxed) >= 64) return;
    std::fprintf(stderr,
        "TRACE_QUEUE_HELPER_ENTRY caller_lr=0x%08llx r3=0x%08x r4=0x%08x r5=0x%08x guest_tid=%u host_tid=%ld\n",
        static_cast<unsigned long long>(ctx.lr), ctx.r3.u32, ctx.r4.u32, ctx.r5.u32,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)));
}

extern "C" void f1_trace_marked_link_step(PPCContext& ctx, uint8_t* base, uint32_t stage) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    const uint32_t link = ctx.r30.u32;
    const uint32_t ea = link + 4;
    const uint32_t canonical = link & 0x0FFFFFFFu;
    if ((canonical != 0x0CDFC76Du && canonical != 0x0CDFC455u) || !guest_arena ||
        !guest_arena->is_accessible(ea, 4, PROT_READ)) return;
    const uint32_t start = ea & ~uint32_t(3);
    const auto physical = physical_memory ? physical_memory->physical_address(ea, 4) : std::nullopt;
    const auto allocation = physical_memory ? physical_memory->allocation_identity(ea, 4) : std::nullopt;
    std::fprintf(stderr,
        "TRACE_V188_MARKED_LINK stage=%u link=0x%08x ea_ppc=0x%08x ea_host_guest=0x%08x host_address=%p physical=",
        stage, link, ea, ea, static_cast<void*>(base + ea));
    if (physical) std::fprintf(stderr, "0x%08x", *physical); else std::fputs("none", stderr);
    std::fputs(" allocation_id=", stderr);
    if (allocation) std::fprintf(stderr, "%llu allocation_guest_base=0x%08x allocation_physical_base=0x%08x allocation_size=0x%llx",
        static_cast<unsigned long long>(allocation->id), allocation->guest_base, allocation->physical_base,
        static_cast<unsigned long long>(allocation->size));
    else std::fputs("none", stderr);
    std::fprintf(stderr,
        " aligned_ea=0x%08x r3=0x%08x r4=0x%08x r11=0x%08x lr=0x%08llx guest_tid=%u host_tid=%ld bytes=",
        ea & ~uint32_t(3), ctx.r3.u32, ctx.r4.u32, ctx.r11.u32,
        static_cast<unsigned long long>(ctx.lr),
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)));
    for (uint32_t i = 0; i < 12; ++i) {
        const uint32_t address = start + i;
        if (!guest_arena->is_accessible(address, 1, PROT_READ)) break;
        std::fprintf(stderr, "%02x", guest_arena->base()[address]);
    }
    std::fputc('\n', stderr);
    if (canonical == 0x0CDFC455u)
        f1_v187_emit_overlap(stage == 1 ? "insert-after-lwz" : "insert-after-stw", base, ea, ea, ctx.r3.u32);
}

extern "C" void f1_trace_queue_store_small(PPCContext& ctx, uint8_t*, uint32_t address,
                                               uint32_t value, uint32_t width) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    uint32_t old_value = 0;
    if (guest_arena) {
        if (width == 1) {
            uint8_t byte = 0;
            if (guest_arena->is_accessible(address, 1, PROT_READ)) {
                byte = guest_arena->base()[address];
                old_value = byte;
            }
        } else if (width == 2) {
            uint32_t word = 0;
            if (guest_arena->read_be32(address & ~uint32_t(3), word))
                old_value = (address & 2u) ? word & 0xffffu : word >> 16;
        }
    }
    const uintptr_t host_pc = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    std::fprintf(stderr,
        "TRACE_QUEUE_STORE_SMALL guest=0x%08x width=%u old=0x%x new=0x%x lr=0x%08llx regs-r3=%08x-r4=%08x-r9=%08x-r10=%08x-r11=%08x-r14=%08x-r26=%08x-r31=%08x host_offset=0x%llx\n",
        address, width, old_value, value, static_cast<unsigned long long>(ctx.lr),
        ctx.r3.u32, ctx.r4.u32, ctx.r9.u32, ctx.r10.u32, ctx.r11.u32, ctx.r14.u32,
        ctx.r26.u32, ctx.r31.u32,
        static_cast<unsigned long long>(host_pc >= runner_image_base ?
            host_pc - runner_image_base : 0));
}

extern "C" void f1_trace_queue_store64(PPCContext& ctx, uint8_t*, uint32_t address,
                                        uint64_t value) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    uint32_t high = 0, low = 0;
    const bool readable = guest_arena && guest_arena->read_be32(address, high) &&
        guest_arena->read_be32(address + 4, low);
    const uintptr_t host_pc = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    std::fprintf(stderr,
        "TRACE_QUEUE_STORE64 guest=0x%08x old=%08x%08x new=0x%016llx lr=0x%08llx "
        "regs-r3=%08x-r4=%08x-r9=%08x-r10=%08x-r11=%08x-r14=%08x-r26=%08x-r31=%08x host_offset=0x%llx\n",
        address, readable ? high : 0, readable ? low : 0,
        static_cast<unsigned long long>(value), static_cast<unsigned long long>(ctx.lr),
        ctx.r3.u32, ctx.r4.u32, ctx.r9.u32, ctx.r10.u32, ctx.r11.u32, ctx.r14.u32,
        ctx.r26.u32, ctx.r31.u32,
        static_cast<unsigned long long>(host_pc >= runner_image_base ?
            host_pc - runner_image_base : 0));
}

extern "C" void f1_trace_queue_store(PPCContext& ctx, uint8_t*, uint32_t address,
                                      uint32_t value) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    uint32_t old_value = 0;
    const bool readable = guest_arena && guest_arena->read_be32(address, old_value);
    const uintptr_t host_pc = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
    static std::atomic<unsigned> seen{0};
    if (seen.fetch_add(1, std::memory_order_relaxed) >= 512u) return;
    std::fprintf(stderr,
        "TRACE_QUEUE_STORE guest=0x%08x old=0x%08x new=0x%08x lr=0x%08llx guest_tid=%u host_tid=%ld regs-r3=%08x-r4=%08x-r9=%08x-r10=%08x-r11=%08x-r14=%08x-r26=%08x-r31=%08x host_offset=0x%llx\n",
        address, readable ? old_value : 0, value,
        static_cast<unsigned long long>(ctx.lr),
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)), ctx.r3.u32, ctx.r4.u32, ctx.r9.u32,
        ctx.r10.u32, ctx.r11.u32, ctx.r14.u32, ctx.r26.u32, ctx.r31.u32,
        static_cast<unsigned long long>(host_pc >= runner_image_base ?
            host_pc - runner_image_base : 0));
}

extern "C" void f1_trace_queue_insert(PPCContext& ctx, uint8_t*) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    static std::atomic<unsigned> seen{0};
    if ((ctx.r5.u32 & 0x0FFFFFFFu) != 0x0CDFC76Du || !guest_arena ||
        seen.fetch_add(1, std::memory_order_relaxed) >= 8u) return;
    std::fprintf(stderr,
        "TRACE_QUEUE_INSERT owner=0x%08x item=0x%08x link=0x%08x r28=0x%08x r29=0x%08x lr=0x%08llx guest_tid=%u host_tid=%ld\n",
        ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r28.u32, ctx.r29.u32,
        static_cast<unsigned long long>(ctx.lr),
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)));
    for (const auto [name, address] : std::array<std::pair<const char*, uint32_t>, 3>{{
            {"owner", ctx.r3.u32}, {"item", ctx.r29.u32},
            {"link-aligned", ctx.r5.u32 & ~uint32_t(3)}}}) {
        std::fprintf(stderr, "TRACE_QUEUE_FIELDS %s=0x%08x", name, address);
        for (uint32_t offset = 0; offset < 0x30; offset += 4) {
            uint32_t word = 0;
            if (!guest_arena->read_be32(address + offset, word)) break;
            std::fprintf(stderr, " +%02x=%08x", offset, word);
        }
        std::fputc('\n', stderr);
    }
}

extern "C" void f1_trace_q_list_store(PPCContext& ctx, uint8_t* base, uint32_t address,
                                      uint64_t value, uint32_t site, uint32_t width,
                                      uint32_t guest_pc) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    if (!guest_arena || (width != 4 && width != 8)) return;
    uint32_t q = 0;
    if (!guest_arena->read_be32(ctx.r1.u32 + 440, q) || (q & 3u) ||
        !guest_arena->is_accessible(q, 16, PROT_READ)) return;
    const uint64_t end = uint64_t(address) + width;
    if (address >= q + 8 || end <= q) return;
    if ((q & 0x0FFFFFFFu) == 0x0CDFC454u && address == q + 4 && site == 6)
        f1_arm_list_pointer_page_watch(ctx, base, q + 5, 0, guest_pc);
    uint32_t raw_head=0, aligned_head=0;
    const uint32_t head_ea=q+5;
    if (guest_arena->is_accessible(head_ea,4,PROT_READ)) {
        for(uint32_t i=0;i<4;i++) raw_head=(raw_head<<8)|uint32_t(base[head_ea+i]);
        const uint32_t aligned=head_ea&~uint32_t(3);
        for(uint32_t i=0;i<4;i++) aligned_head=(aligned_head<<8)|uint32_t(base[aligned+i]);
    }
    uint32_t head0=0, head1=0, link0=0, link1=0;
    const bool readable = guest_arena->read_be32(q, head0) &&
        guest_arena->read_be32(q + 4, head1) &&
        guest_arena->read_be32(q + 8, link0) &&
        guest_arena->read_be32(q + 12, link1);
    static std::atomic<unsigned> seen{0};
    if (seen.fetch_add(1, std::memory_order_relaxed) >= 256u) return;
    std::fprintf(stderr,
        "TRACE_Q_LIST_STORE stage=%s site=%u pc=0x%08x q=0x%08x ea=0x%08x width=%u value=0x%016llx "
        "old_heads=%08x,%08x links=%08x,%08x raw_at_q_plus5=%08x aligned_at_q_plus4=%08x lr=0x%08llx guest_tid=%u host_tid=%ld\n",
        (site & 0x8000u) ? "after" : "before", (site & 0x7FFFu), guest_pc, q, address, width, static_cast<unsigned long long>(value),
        readable ? head0 : 0, readable ? head1 : 0,
        readable ? link0 : 0, readable ? link1 : 0, raw_head, aligned_head,
        static_cast<unsigned long long>(ctx.lr),
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<long>(syscall(SYS_gettid)));
}

extern "C" void f1_trace_guest_queue(PPCContext& ctx, uint8_t*, uint32_t stage) {
    F1_LOG_COUNT("trace_hook");  // r58: so F1_DIAG_VERBOSE
    if (!f1log::verbose()) return;
    static std::array<std::atomic<unsigned>, 3> seen{};
    if (stage >= seen.size() || seen[stage].fetch_add(1, std::memory_order_relaxed) >= 32u)
        return;
    const uint32_t address = ctx.r3.u32;
    const auto physical = physical_memory
        ? physical_memory->physical_address(address, 64) : std::nullopt;
    const bool accessible = guest_arena && address <= GuestArena::guest_size - 64 &&
        guest_arena->is_accessible(address, 64, PROT_READ);
    std::fprintf(stderr,
        "TRACE_QUEUE stage=%u count=%u lr=0x%08llx guest=0x%08x aligned4=%u accessible64=%u physical=",
        stage, seen[stage].load(std::memory_order_relaxed),
        static_cast<unsigned long long>(ctx.lr), address, unsigned((address & 3u) == 0),
        unsigned(accessible));
    if (physical) std::fprintf(stderr, "0x%08x", *physical);
    else std::fprintf(stderr, "none");
    if (accessible) {
        std::fputs(" words:", stderr);
        for (uint32_t offset = 0; offset < 64; offset += 4) {
            uint32_t value = 0;
            if (guest_arena->read_be32(address + offset, value))
                std::fprintf(stderr, " +%02x=%08x", offset, value);
            else std::fprintf(stderr, " +%02x=?", offset);
        }
    }
    std::fputc('\n', stderr);

}

static void fault(int signal, siginfo_t* info, void* raw_context) {
    char message[] = "guest fault signal=00 host-address=0x0000000000000000\n";
    const char hex[] = "0123456789abcdef";
    message[19] = char('0' + signal / 10);
    message[20] = char('0' + signal % 10);
    auto address = reinterpret_cast<uintptr_t>(info->si_addr);
    for (size_t i = 0; i < 16; ++i) {
        message[sizeof(message) - 3 - i] = hex[address & 15];
        address >>= 4;
    }
    (void)write(STDERR_FILENO, message, sizeof(message) - 1);
    uintptr_t host_pc = 0;
    if (raw_context)
        host_pc = reinterpret_cast<ucontext_t*>(raw_context)->uc_mcontext.pc;
    const uintptr_t fault_host = reinterpret_cast<uintptr_t>(info->si_addr);
    const int perf_fd=list_hw_watch_fd.load(std::memory_order_acquire);
    if(signal==SIGTRAP && perf_fd>=0 &&
        (info->si_fd==perf_fd || info->si_code==TRAP_HWBKPT || info->si_code==TRAP_PERF)) {
        list_hw_watch_fd.store(-1,std::memory_order_release);
        (void)ioctl(perf_fd,PERF_EVENT_IOC_DISABLE,0); (void)close(perf_fd);
        std::fprintf(stderr,"TRACE_LIST_HW_WATCH_HIT code=%d si_fd=%d host_pc=0x%016llx image_offset=0x%016llx host_addr=0x%016llx guest_ea=0xfcdfc458 tid=%u host_tid=%ld\n",
            info->si_code,info->si_fd,static_cast<unsigned long long>(host_pc),
            static_cast<unsigned long long>(host_pc>=runner_image_base?host_pc-runner_image_base:0),
            static_cast<unsigned long long>(fault_host),f1_thread_runtime::GuestThread::current_thread_id(),static_cast<long>(syscall(SYS_gettid)));
        if(active_context) {
            uint32_t saved_caller=0;
            const uint32_t caller_slot=active_context->r1.u32+104;
            const bool caller_read=guest_arena && guest_arena->read_be32(caller_slot,saved_caller);
            std::fprintf(stderr,"TRACE_LIST_HW_WATCH_CONTEXT lr=0x%08llx r1=%08x r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x r9=%08x r10=%08x r11=%08x r12=%08x r25=%08x r28=%08x r29=%08x r30=%08x r31=%08x saved_caller=%s%08x caller_slot=%08x\n",
                static_cast<unsigned long long>(active_context->lr),active_context->r1.u32,active_context->r3.u32,active_context->r4.u32,active_context->r5.u32,active_context->r6.u32,active_context->r7.u32,active_context->r8.u32,active_context->r9.u32,active_context->r10.u32,active_context->r11.u32,active_context->r12.u32,active_context->r25.u32,active_context->r28.u32,active_context->r29.u32,active_context->r30.u32,active_context->r31.u32,caller_read?"":"????????",saved_caller,caller_slot);
            if(caller_read && saved_caller==0x82F6A474u) {
                const uint32_t owner=active_context->r31.u32-972;
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_OWNER owner=%08x cleanup=%08x block=%08x zero_start=%08x zero_length=%08x list_head=%08x words=",owner,active_context->r31.u32,active_context->r30.u32,active_context->r3.u32,active_context->r5.u32,0xFCDFC458u);
                for(uint32_t off=0;off<=0x60;off+=4) { uint32_t v=0; if(guest_arena->read_be32(owner+off,v)) std::fprintf(stderr," +%03x=%08x",off,v); else std::fprintf(stderr," +%03x=?",off); }
                for(uint32_t off=0x3C0;off<=0x3E8;off+=4) { uint32_t v=0; if(guest_arena->read_be32(owner+off,v)) std::fprintf(stderr," +%03x=%08x",off,v); else std::fprintf(stderr," +%03x=?",off); }
                std::fputc('\n',stderr);
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_BLOCK block=%08x words=",active_context->r30.u32);
                for(uint32_t off=0x440;off<=0x480;off+=4) { uint32_t v=0; if(guest_arena->read_be32(active_context->r30.u32+off,v)) std::fprintf(stderr," +%03x=%08x",off,v); else std::fprintf(stderr," +%03x=?",off); }
                std::fputc('\n',stderr);
                const uint32_t parent_sp=active_context->r1.u32+112;
                uint32_t parent_backchain=0, outer_caller=0;
                const bool backchain_read=guest_arena->read_be32(parent_sp,parent_backchain);
                const bool outer_read=guest_arena->read_be32(parent_sp+248,outer_caller);
                uint32_t higher_caller=0;
                const bool higher_read=backchain_read && guest_arena->read_be32(parent_backchain+152,higher_caller);
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_CALLCHAIN parent_sp=%08x backchain=%s%08x saved_lr=%s%08x lr_slot=%08x higher_saved_lr=%s%08x higher_lr_slot=%08x\n",parent_sp,backchain_read?"":"????????",parent_backchain,outer_read?"":"????????",outer_caller,parent_sp+248,higher_read?"":"????????",higher_caller,parent_backchain+152);
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_NODE node=fcdfd274 words=");
                for(uint32_t off=0;off<=0x20;off+=4) { uint32_t v=0; if(guest_arena->read_be32(0xFCDFD274u+off,v)) std::fprintf(stderr," +%02x=%08x",off,v); else std::fprintf(stderr," +%02x=?",off); }
                std::fputc('\n',stderr);
                std::fprintf(stderr,"TRACE_LIST_CLEANUP_STALE_NODE node=fcdfd2bc words=");
                for(uint32_t off=0;off<=0x20;off+=4) { uint32_t v=0; if(guest_arena->read_be32(0xFCDFD2BCu+off,v)) std::fprintf(stderr," +%02x=%08x",off,v); else std::fprintf(stderr," +%02x=?",off); }
                std::fputc('\n',stderr);
            }
        }
        return;
    }
    const uintptr_t watched_page = list_watch_host_page.load(std::memory_order_relaxed);
    if (signal == SIGSEGV && list_watch_armed.load(std::memory_order_acquire) && watched_page &&
        (fault_host & ~uintptr_t(0xfff)) == watched_page) {
        list_watch_armed.store(0, std::memory_order_release);
        const long rc = syscall(SYS_mprotect, watched_page, 0x1000, PROT_READ | PROT_WRITE);
        std::fprintf(stderr, "TRACE_LIST_PAGE_WATCH_HIT host_pc=0x%016llx image_offset=0x%016llx host_fault=0x%016llx guest_ea=0x%08x tid=%u host_tid=%ld mprotect_rc=%ld\n",
            static_cast<unsigned long long>(host_pc),
            static_cast<unsigned long long>(host_pc >= runner_image_base ? host_pc-runner_image_base : 0),
            static_cast<unsigned long long>(fault_host),
            guest_arena ? uint32_t(fault_host-reinterpret_cast<uintptr_t>(guest_arena->base())) : 0,
            f1_thread_runtime::GuestThread::current_thread_id(), static_cast<long>(syscall(SYS_gettid)), rc);
        if (active_context) std::fprintf(stderr, "TRACE_LIST_PAGE_WATCH_CONTEXT lr=0x%08llx r1=%08x r3=%08x r4=%08x r10=%08x r11=%08x r25=%08x r28=%08x r29=%08x r30=%08x r31=%08x\n",
            static_cast<unsigned long long>(active_context->lr), active_context->r1.u32, active_context->r3.u32,
            active_context->r4.u32, active_context->r10.u32, active_context->r11.u32, active_context->r25.u32,
            active_context->r28.u32, active_context->r29.u32, active_context->r30.u32, active_context->r31.u32);
        return;
    }
    std::fprintf(stderr, "host fault pc=0x%016llx image_offset=0x%016llx\n",
        static_cast<unsigned long long>(host_pc),
        static_cast<unsigned long long>(host_pc >= runner_image_base ?
            host_pc - runner_image_base : 0));
    // rodada24 frente C: contexto incondicional do fault fatal. Antes o
    // dump guest so saia se si_addr caia na arena: fault pc=0 (call
    // indireto guest p/ entrada nula da tabela de lookup, ou callback
    // host nulo) nao imprimia tid/lr/ctr e nao dava p/ discriminar
    // guest bctrl de worker. So log no caminho fatal, sem semantica.
    {
        std::fprintf(stderr,
            "R24C_FAULT signal=%d si_code=%d guest_tid=%u host_tid=%ld "
            "active_ctx=%p\n",
            signal, info->si_code,
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<long>(syscall(SYS_gettid)),
            static_cast<void*>(active_context));
        if (active_context)
            std::fprintf(stderr,
                "R24C_FAULT_GUEST lr=0x%08llx ctr=0x%08x r1=0x%08x "
                "r3=0x%08x r4=0x%08x r5=0x%08x r11=0x%08x r12=0x%08x "
                "r30=0x%08x r31=0x%08x\n",
                static_cast<unsigned long long>(active_context->lr),
                active_context->ctr.u32, active_context->r1.u32,
                active_context->r3.u32, active_context->r4.u32,
                active_context->r5.u32, active_context->r11.u32,
                active_context->r12.u32, active_context->r30.u32,
                active_context->r31.u32);
        const uint32_t identifier =
            system_gpu_identifier_address.load(std::memory_order_relaxed);
        if (guest_arena && identifier >= 0x1008) {
            for (uint32_t page : {identifier - 8 - 0x1000, identifier - 8}) {
                std::fprintf(stderr, "R24C_FAULT_PAGE guest=0x%08x words:",
                             page);
                for (uint32_t off = 0; off < 0x20; off += 4) {
                    uint32_t v = 0;
                    if (guest_arena->read_be32(page + off, v))
                        std::fprintf(stderr, " +%02x=%08x", off, v);
                    else
                        std::fprintf(stderr, " +%02x=?", off);
                }
                std::fputc('\n', stderr);
            }
        }
#if defined(__x86_64__)
        if (raw_context) {
            const auto& gregs =
                reinterpret_cast<ucontext_t*>(raw_context)
                    ->uc_mcontext.gregs;
            const uintptr_t rsp = static_cast<uintptr_t>(gregs[REG_RSP]);
            uintptr_t ret = 0;
            if (rsp) std::memcpy(&ret, reinterpret_cast<const void*>(rsp),
                                 sizeof(ret));
            Dl_info dl{};
            const char* sym = "?";
            uintptr_t sym_off = 0;
            if (ret && dladdr(reinterpret_cast<void*>(ret), &dl)) {
                if (dl.dli_sname) sym = dl.dli_sname;
                sym_off = ret - reinterpret_cast<uintptr_t>(dl.dli_saddr);
            }
            std::fprintf(stderr,
                "R24C_FAULT_HOST rip=0x%016llx rsp=0x%016llx "
                "ret=0x%016llx ret_sym=%s+0x%llx rax=0x%016llx "
                "rbx=0x%016llx rcx=0x%016llx rdx=0x%016llx "
                "rsi=0x%016llx rdi=0x%016llx rbp=0x%016llx\n",
                static_cast<unsigned long long>(gregs[REG_RIP]),
                static_cast<unsigned long long>(rsp),
                static_cast<unsigned long long>(ret), sym,
                static_cast<unsigned long long>(sym_off),
                static_cast<unsigned long long>(gregs[REG_RAX]),
                static_cast<unsigned long long>(gregs[REG_RBX]),
                static_cast<unsigned long long>(gregs[REG_RCX]),
                static_cast<unsigned long long>(gregs[REG_RDX]),
                static_cast<unsigned long long>(gregs[REG_RSI]),
                static_cast<unsigned long long>(gregs[REG_RDI]),
                static_cast<unsigned long long>(gregs[REG_RBP]));
        }
#elif defined(__aarch64__)
        if (raw_context) {
            const auto& mctx =
                reinterpret_cast<ucontext_t*>(raw_context)->uc_mcontext;
            Dl_info dl{};
            const char* sym = "?";
            uintptr_t sym_off = 0;
            if (mctx.regs[30] &&
                dladdr(reinterpret_cast<void*>(mctx.regs[30]), &dl)) {
                if (dl.dli_sname) sym = dl.dli_sname;
                sym_off = uintptr_t(mctx.regs[30]) -
                          reinterpret_cast<uintptr_t>(dl.dli_saddr);
            }
            std::fprintf(stderr,
                "R24C_FAULT_HOST sp=0x%016llx x30=0x%016llx "
                "x30_sym=%s+0x%llx x0=0x%016llx x1=0x%016llx\n",
                static_cast<unsigned long long>(mctx.sp),
                static_cast<unsigned long long>(mctx.regs[30]), sym,
                static_cast<unsigned long long>(sym_off),
                static_cast<unsigned long long>(mctx.regs[0]),
                static_cast<unsigned long long>(mctx.regs[1]));
        }
#endif
#if defined(__linux__) && defined(__x86_64__)
        // r51c: o dump r24c so symbolizava [rsp] (lixo quando rsp nao e
        // frame) e nunca o RIP: fault em DSO (llvmpipe/libc) ficava sem
        // dono. Diag fatal-only: dladdr(RIP), nome da thread host,
        // diag_tls_guest_tid, backtrace e scan da stack por ponteiros
        // executaveis symbolizaveis. Rollback F1_R51C_FAULT_DIAG=0.
        {
            static const bool r51c_diag = [] {
                const char* e = std::getenv("F1_R51C_FAULT_DIAG");
                return !e || std::strcmp(e, "0") != 0;
            }();
            if (r51c_diag && raw_context) {
                const auto& g =
                    reinterpret_cast<ucontext_t*>(raw_context)
                        ->uc_mcontext.gregs;
                const uintptr_t rip = static_cast<uintptr_t>(g[REG_RIP]);
                const uintptr_t rsp = static_cast<uintptr_t>(g[REG_RSP]);
                Dl_info dl{};
                const bool have_dl = dladdr(
                    reinterpret_cast<void*>(rip), &dl) != 0;
                char tname[64] = "?";
                pthread_getname_np(pthread_self(), tname, sizeof(tname));
                std::fprintf(stderr,
                    "R51C_FAULT rip=0x%016llx dso=%s dso_base=0x%016llx "
                    "dso_off=0x%llx sym=%s sym_off=0x%llx thread=%s "
                    "diag_tls_guest_tid=%u r8=0x%016llx r9=0x%016llx "
                    "r10=0x%016llx r11=0x%016llx r12=0x%016llx "
                    "r13=0x%016llx r14=0x%016llx r15=0x%016llx\n",
                    static_cast<unsigned long long>(rip),
                    have_dl && dl.dli_fname ? dl.dli_fname : "?",
                    static_cast<unsigned long long>(
                        have_dl ? reinterpret_cast<uintptr_t>(dl.dli_fbase)
                                : 0),
                    static_cast<unsigned long long>(
                        have_dl ? rip - reinterpret_cast<uintptr_t>(
                                             dl.dli_fbase)
                                : 0),
                    have_dl && dl.dli_sname ? dl.dli_sname : "?",
                    static_cast<unsigned long long>(
                        have_dl && dl.dli_saddr
                            ? rip - reinterpret_cast<uintptr_t>(dl.dli_saddr)
                            : 0),
                    tname, diag_tls_guest_tid,
                    static_cast<unsigned long long>(g[REG_R8]),
                    static_cast<unsigned long long>(g[REG_R9]),
                    static_cast<unsigned long long>(g[REG_R10]),
                    static_cast<unsigned long long>(g[REG_R11]),
                    static_cast<unsigned long long>(g[REG_R12]),
                    static_cast<unsigned long long>(g[REG_R13]),
                    static_cast<unsigned long long>(g[REG_R14]),
                    static_cast<unsigned long long>(g[REG_R15]));
                void* bt[32];
                const int bt_n = backtrace(bt, 32);
                std::fprintf(stderr, "R51C_BT n=%d\n", bt_n);
                if (bt_n > 0) backtrace_symbols_fd(bt, bt_n, STDERR_FILENO);
                int shown = 0;
                for (int i = 0; i < 256 && shown < 24; ++i) {
                    uintptr_t v = 0;
                    std::memcpy(&v,
                        reinterpret_cast<const void*>(rsp + i * 8),
                        sizeof(v));
                    if (v < 0x10000) continue;
                    Dl_info sd{};
                    if (!dladdr(reinterpret_cast<void*>(v), &sd) ||
                        !sd.dli_sname)
                        continue;
                    std::fprintf(stderr,
                        "R51C_STACK +%d 0x%016llx %s+0x%llx (%s)\n", i * 8,
                        static_cast<unsigned long long>(v), sd.dli_sname,
                        static_cast<unsigned long long>(
                            v - reinterpret_cast<uintptr_t>(sd.dli_saddr)),
                        sd.dli_fname ? sd.dli_fname : "?");
                    ++shown;
                }
            }
        }
#endif
        std::fflush(stderr);
    }
#if defined(__aarch64__)
    if (raw_context) {
        const auto& regs = reinterpret_cast<ucontext_t*>(raw_context)->uc_mcontext.regs;
        std::fprintf(stderr, "host fault operands x8=0x%016llx x9=0x%016llx "
            "x10=0x%016llx x11=0x%016llx x19=0x%016llx x20=0x%016llx\n",
            static_cast<unsigned long long>(regs[8]),
            static_cast<unsigned long long>(regs[9]),
            static_cast<unsigned long long>(regs[10]),
            static_cast<unsigned long long>(regs[11]),
            static_cast<unsigned long long>(regs[19]),
            static_cast<unsigned long long>(regs[20]));
    }
#endif
    if (guest_arena && active_context) {
        const uintptr_t base = reinterpret_cast<uintptr_t>(guest_arena->base());
        const uintptr_t fault_address = reinterpret_cast<uintptr_t>(info->si_addr);
        if (fault_address >= base && fault_address - base < GuestArena::guest_size) {
            std::fprintf(stderr,
                "guest address=0x%08x lr=0x%08llx r1=0x%08x r3=0x%08x "
                "r4=0x%08x r10=0x%08x r11=0x%08x r12=0x%08x "
                "r13=0x%08x r14=0x%08x r25=0x%08x r28=0x%08x "
                "r29=0x%08x r30=0x%08x r31=0x%08x ctr=0x%08x\n",
                static_cast<uint32_t>(fault_address - base),
                static_cast<unsigned long long>(active_context->lr),
                active_context->r1.u32, active_context->r3.u32,
                active_context->r4.u32, active_context->r10.u32,
                active_context->r11.u32, active_context->r12.u32,
                active_context->r13.u32, active_context->r14.u32,
                active_context->r25.u32, active_context->r28.u32,
                active_context->r29.u32, active_context->r30.u32,
                active_context->r31.u32, active_context->ctr.u32);
            const uint32_t iterator = active_context->r14.u32;
            if (iterator <= GuestArena::guest_size - 44 &&
                guest_arena->is_accessible(iterator + 28, 16, PROT_READ)) {
                std::fprintf(stderr, "guest iterator r14 fields:");
                for (uint32_t offset : std::array<uint32_t, 4>{28, 32, 36, 40}) {
                    uint32_t value = 0;
                    if (guest_arena->read_be32(iterator + offset, value))
                        std::fprintf(stderr, " +%u=0x%08x", offset, value);
                    else
                        std::fprintf(stderr, " +%u=<unreadable>", offset);
                }
                std::fputc('\n', stderr);
            }
            const uint32_t fault_guest = uint32_t(fault_address - base);
            const uint32_t fault_page = fault_guest & ~uint32_t(0xfff);
            const bool target_accessible = guest_arena->is_accessible(fault_guest, 4, PROT_READ);
            const bool target_4k_reserved = active_pages4k &&
                active_pages4k->contains_range(fault_page, 0x1000);
            const bool target_64k_reserved = active_pages64k &&
                active_pages64k->contains_range(fault_page, 0x10000);
            std::fprintf(stderr,
                "guest fault page=0x%08x accessible=%u 4k-reserved=%u 64k-reserved=%u\n",
                fault_page, unsigned(target_accessible), unsigned(target_4k_reserved),
                unsigned(target_64k_reserved));
            const uint32_t object_address = active_context->r3.u32;
            const uint32_t object_dump = object_address & ~uint32_t(0x3f);
            if (object_dump <= GuestArena::guest_size - 0x80 &&
                guest_arena->is_accessible(object_dump, 0x80, PROT_READ)) {
                std::fprintf(stderr, "guest r3 object words at 0x%08x:", object_dump);
                for (uint32_t offset = 0; offset < 0x80; offset += 4) {
                    uint32_t value = 0;
                    if (guest_arena->read_be32(object_dump + offset, value))
                        std::fprintf(stderr, " +%02x=%08x", offset, value);
                    else
                        std::fprintf(stderr, " +%02x=<unreadable>", offset);
                }
                std::fputc('\n', stderr);
            }
            const uint32_t lr_address = active_context->r1.u32 + 136;
            if (lr_address <= GuestArena::guest_size - sizeof(uint32_t)) {
                uint32_t saved_lr = 0;
                std::memcpy(&saved_lr, reinterpret_cast<const void*>(base + lr_address), sizeof(saved_lr));
                std::fprintf(stderr, "guest saved-lr at r1+136=0x%08x\n",
                    __builtin_bswap32(saved_lr));
            }
            const uint32_t object = active_context->r31.u32;
            constexpr uint32_t fields[] = {88, 92, 96, 100, 104, 108, 112, 116, 124, 128, 132};
            if (object <= GuestArena::guest_size - 136 &&
                guest_arena->is_accessible(object + 88, 48, PROT_READ)) {
                std::fprintf(stderr, "heap object r31+fields:");
                for (uint32_t offset : fields) {
                    uint32_t value = 0;
                    if (guest_arena->read_be32(object + offset, value))
                        std::fprintf(stderr, " +%u=0x%08x", offset, value);
                    else
                        std::fprintf(stderr, " +%u=<unreadable>", offset);
                }
                std::fputc('\n', stderr);
            }
        }
    }
    _exit(128 + signal);
}

static std::vector<uint8_t> header_bytes;
static XboxMemoryImports* memory_imports = nullptr;
static uint32_t tls_slot_count = 0;
static uint32_t tls_data_size = 0;
static uint32_t tls_raw_address = 0;
static uint32_t tls_raw_size = 0;
static uint32_t xex_region_mask = 0;
static uint32_t tls_static_address = 0;
static uint32_t tls_dynamic_address = 0;
static uint32_t ex_thread_object_type_address = 0;
static std::array<bool, 2048> tls_slots{};
static std::mutex tls_slots_mutex;
// r58perf: espelho atomico de tls_slots p/ Get/Set sem mutex global.
// Alloc seta o bit so apos limpar o slot em todas as threads (Get
// concorrente ve 0 e cai no legado bloqueado no mutex); Free limpa o
// bit antes de limpar valores (idem). Set fast correndo com Free pode
// escrever apos o clear, mas o proximo Alloc limpa de novo antes de
// setar o bit: nao observavel.
static std::array<std::atomic<uint64_t>, 32> tls_slot_mask{};
static bool r58_tls_slot_live(uint32_t slot) {
    return slot < tls_slot_count && slot < tls_slots.size() &&
        (tls_slot_mask[slot >> 6].load(std::memory_order_acquire) >>
             (slot & 63)) & 1u;
}
static std::mutex guest_threads_mutex;
static std::vector<std::weak_ptr<f1_thread_runtime::GuestThread>> guest_threads;
static std::mutex guest_inline_events_mutex;
static std::unordered_map<uint32_t, std::shared_ptr<f1_thread_runtime::EventObject>> guest_inline_events;

// rodada31 frente C (guest CPU): wait_multiple_impl fazia poll de 1 ms
// por thread. Pool de jobs do menu: ~21 threads x 1000 wakeups/s =
// 21k wakeups/s (device: finish_task_switch 9,8% no simpleperf r30),
// cada um com thread_checkpoint+peek+clock_nanosleep. Agora o waiter
// registra interesse por objeto e dorme numa CV propria; quem sinaliza
// (set/release/enqueue) acorda so os waiters daquele objeto (sem
// thundering herd de notify_all global). Fallback de 25 ms = mesmo
// quantum do wait single: cobre sinal sem hook (thread complete,
// abandon) e APC alertable, com latencia maxima igual a do single.
// F1_R31_WAIT_CV=0 volta ao poll de 1 ms (A/B mesmo binario).
static bool wait_multi_cv_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R31_WAIT_CV");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
struct WaitMultiWaiter {
    std::mutex mutex;
    std::condition_variable cv;
    uint64_t generation = 0;
};
static std::mutex wait_multi_registry_mutex;
static std::unordered_map<const void*,
                          std::vector<std::weak_ptr<WaitMultiWaiter>>>
    wait_multi_registry;
static void wait_multi_register(
    const void* object, const std::shared_ptr<WaitMultiWaiter>& waiter) {
    if (!object) return;
    std::lock_guard lock(wait_multi_registry_mutex);
    auto& list = wait_multi_registry[object];
    if (list.size() > 64) {
        std::erase_if(list, [](const std::weak_ptr<WaitMultiWaiter>& w) {
            return w.expired();
        });
    }
    list.push_back(waiter);
}
static void wait_multi_notify(const void* object) {
    if (!object || !wait_multi_cv_enabled()) return;
    std::vector<std::shared_ptr<WaitMultiWaiter>> targets;
    {
        std::lock_guard lock(wait_multi_registry_mutex);
        auto it = wait_multi_registry.find(object);
        if (it == wait_multi_registry.end()) return;
        std::erase_if(it->second,
                      [&targets](const std::weak_ptr<WaitMultiWaiter>& w) {
                          if (auto live = w.lock()) {
                              targets.push_back(live);
                              return false;
                          }
                          return true;
                      });
    }
    for (auto& target : targets) {
        {
            std::lock_guard lock(target->mutex);
            ++target->generation;
        }
        target->cv.notify_all();
    }
}

// v178 diagnostic only: correlate guest inline-event identities with physical-page reuse.
static void trace_inline_events_in_range(const char* operation, uint32_t base, uint64_t size) {
    if (!size || uint64_t(base) + size > (uint64_t(1) << 32)) return;
    std::lock_guard lock(guest_inline_events_mutex);
    for (const auto& [address, event] : guest_inline_events) {
        if (uint64_t(address) >= base && uint64_t(address) < uint64_t(base) + size) {
            uint32_t guest_state = 0;
            const bool readable = guest_arena && guest_arena->read_be32(address + 4, guest_state);
            std::fprintf(stderr, "TRACE_INLINE_EVENT_RANGE op=%s address=0x%08x base=0x%08x size=0x%llx guest_state=%s%08x tid=%u\n",
                operation, address, base, static_cast<unsigned long long>(size), readable ? "" : "unreadable:",
                readable ? guest_state : 0u, f1_thread_runtime::GuestThread::current_thread_id());
        }
    }
}
struct GuestObjectReference {
    std::shared_ptr<f1_thread_runtime::Waitable> object;
    uint32_t page;
};
static std::mutex guest_object_references_mutex;
static std::unordered_map<uint32_t, GuestObjectReference> guest_object_references;
static std::mutex guest_mutants_mutex;
static std::vector<std::weak_ptr<f1_thread_runtime::MutantObject>> guest_mutants;
static void register_guest_mutant(const std::shared_ptr<f1_thread_runtime::MutantObject>& mutant) {
    std::lock_guard lock(guest_mutants_mutex);
    guest_mutants.emplace_back(mutant);
}
static void abandon_guest_mutants(uint32_t thread_id) {
    std::lock_guard lock(guest_mutants_mutex);
    for (auto it = guest_mutants.begin(); it != guest_mutants.end();) {
        if (auto mutant = it->lock()) { mutant->abandon(thread_id); ++it; }
        else it = guest_mutants.erase(it);
    }
}
class GuestCriticalSection {
    std::mutex mutex_;
    std::condition_variable cv_;
    uint32_t owner_ = 0;
    uint32_t recursion_ = 0;
    uint32_t waiters_ = 0;
    uint32_t lock_count_locked() const {
        return owner_ ? recursion_ - 1 + waiters_
                      : (waiters_ ? waiters_ - 1 : UINT32_MAX);
    }
public:
    // rodada14: os campos guest da CS (+16 lock_count, +20 recursion,
    // +24 owner) sao lidos pelo wrapper do titulo (fast-path/owner).
    // Escreve-los fora do mutex da secao permitia enter/leave de outra
    // thread intercalar e deixar a memoria guest divergente do estado
    // host (owner=0 com CS ocupada etc). O callback sync roda sob o
    // mutex em toda transicao, inclusive ao enfileirar waiter.
    template <typename Sync>
    void enter(uint32_t id, Sync&& sync) {
        std::unique_lock lock(mutex_);
        if (owner_ && owner_ != id) {
            ++waiters_;
            sync(lock_count_locked(), recursion_, owner_);
            cv_.wait(lock, [&] { return owner_ == 0; });
            --waiters_;
        }
        if (!owner_) owner_ = id;
        ++recursion_;
        sync(lock_count_locked(), recursion_, owner_);
    }
    template <typename Sync>
    bool try_enter(uint32_t id, Sync&& sync) {
        std::lock_guard lock(mutex_);
        if (owner_ && owner_ != id) return false;
        owner_ = id;
        ++recursion_;
        sync(lock_count_locked(), recursion_, owner_);
        return true;
    }
    template <typename Sync>
    bool leave(uint32_t id, Sync&& sync) {
        std::lock_guard lock(mutex_);
        if (!id || owner_ != id || !recursion_) return false;
        if (--recursion_ == 0) owner_ = 0;
        sync(lock_count_locked(), recursion_, owner_);
        if (!owner_) cv_.notify_one();
        return true;
    }
    template <typename Sync>
    bool abandon(uint32_t id, Sync&& sync) {
        std::lock_guard lock(mutex_);
        if (owner_ != id || !recursion_) return false;
        owner_ = 0;
        recursion_ = 0;
        sync(lock_count_locked(), recursion_, owner_);
        cv_.notify_all();
        return true;
    }
    bool state(uint32_t& owner, uint32_t& recursion, uint32_t& lock_count) {
        std::lock_guard lock(mutex_);
        owner = owner_;
        recursion = recursion_;
        lock_count = owner_ ? int32_t(recursion_ - 1 + waiters_) :
            (waiters_ ? int32_t(waiters_ - 1) : -1);
        return true;
    }
};
static std::mutex guest_critical_sections_mutex;
static std::unordered_map<uint32_t, std::shared_ptr<GuestCriticalSection>> guest_critical_sections;
// r55 (device v235: RtlEnter+Leave = 7,7M chamadas/5440 swaps =
// 1415/swap, todas pelo mutex global + unordered_map + shared_ptr
// atomico, com 48 threads guest vivas): cache TLS de 4 entradas
// addr->secao, validado por epoch. O epoch sobe em todo
// RtlInitializeCriticalSection* (unico caminho que substitui uma
// secao no mapa; nada apaga entradas), entao hit com epoch atual e
// a mesma secao que o mapa devolveria. Rollback F1_R55_CS_FAST=0 =
// legado exato (mutex+mapa+validacao a cada chamada).
static std::atomic<uint64_t> guest_cs_epoch{1};
static bool r55_cs_fast_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R55_CS_FAST");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
static void bump_cs_epoch() {
    guest_cs_epoch.fetch_add(1, std::memory_order_acq_rel);
}
static std::shared_ptr<GuestCriticalSection> find_critical_section(uint32_t address) {
    if (r55_cs_fast_on()) {
        struct Slot {
            uint32_t address = 0;
            uint64_t epoch = 0;
            std::shared_ptr<GuestCriticalSection> section;
        };
        static thread_local Slot slots[4];
        static thread_local uint32_t cursor = 0;
        const uint64_t epoch =
            guest_cs_epoch.load(std::memory_order_acquire);
        for (auto& slot : slots)
            if (slot.address == address && slot.epoch == epoch &&
                slot.section)
                return slot.section;
        std::shared_ptr<GuestCriticalSection> found;
        {
            std::lock_guard lock(guest_critical_sections_mutex);
            auto it = guest_critical_sections.find(address);
            if (it != guest_critical_sections.end()) found = it->second;
        }
        if (found) {
            Slot& slot = slots[cursor++ & 3];
            slot.address = address;
            slot.epoch = epoch;
            slot.section = found;
        }
        return found;
    }
    std::lock_guard lock(guest_critical_sections_mutex);
    auto it = guest_critical_sections.find(address);
    return it == guest_critical_sections.end() ? nullptr : it->second;
}
static void abandon_guest_critical_sections(uint32_t id) {
    std::lock_guard lock(guest_critical_sections_mutex);
    for (auto& [address, section] : guest_critical_sections) {
        (void)section->abandon(id,
            [address](uint32_t lock_count, uint32_t recursion,
                      uint32_t owner) {
                if (guest_arena &&
                    guest_arena->is_accessible(address, 28, PROT_WRITE)) {
                    (void)guest_arena->write_be32(address + 16, lock_count);
                    (void)guest_arena->write_be32(address + 20, recursion);
                    (void)guest_arena->write_be32(address + 24, owner);
                }
            });
    }
}
static constexpr uint32_t diagnostic_xam_module = 0x00013000;
static constexpr uint32_t xam_party_get_user_list = 0x8317CD20;
static constexpr uint32_t xam_party_send_game_invites = 0x8317CD30;
static constexpr uint32_t xam_party_set_custom_data = 0x8317CD40;
static constexpr uint32_t xam_unimplemented_export = 0x8317CD50;

static uint32_t encode_diagnostic_handle(uint32_t id) {
    return id && id <= 0x0ffffffe ? 0xE0000000u | id : 0;
}
static uint32_t decode_diagnostic_handle(uint32_t handle) {
    return (handle & 0xF0000000u) == 0xE0000000u ? handle & 0x0FFFFFFFu : 0;
}
// rodada10 diag: histograma de HLE por endereco de retorno do import
// (quem chama thread_checkpoint), p/ identificar spin em stall.
struct DiagHleSlot {
    std::atomic<uintptr_t> addr{0};
    std::atomic<uint64_t> count{0};
};
static std::array<DiagHleSlot, 512> diag_hle_slots;
// rodada13 diag: ultimo HLE por thread guest (tid<256), p/ distinguir
// thread ativa/spin de thread estacionada em wait no snapshot periodico.
struct DiagThreadHle {
    std::atomic<uint64_t> count{0};
    std::atomic<int64_t> last_ms{0};
    std::atomic<uintptr_t> caller{0};
};
static std::array<DiagThreadHle, 256> diag_thread_hle;
static void diag_hle_record(uintptr_t caller) {
    size_t i = (caller >> 4) & 511;
    for (size_t probe = 0; probe < 512; ++probe) {
        auto& slot = diag_hle_slots[(i + probe) & 511];
        uintptr_t expected = slot.addr.load(std::memory_order_relaxed);
        if (expected == caller) {
            slot.count.fetch_add(1, std::memory_order_relaxed);
            return;
        }
        if (!expected && slot.addr.compare_exchange_strong(
                expected, caller, std::memory_order_relaxed)) {
            slot.count.fetch_add(1, std::memory_order_relaxed);
            return;
        }
    }
}
static void thread_checkpoint() {
    {
        // Re-tenta flush do fence gateado quando o parser drena
        // (throttle 10ms; so com F1_FENCE_BACKLOG_MAX setado).
        static std::atomic<int64_t> last_fence_flush_ms{0};
        if (pending_fence_any.load(std::memory_order_relaxed)) {
            const int64_t now_ms = diag_now_ms();
            int64_t last =
                last_fence_flush_ms.load(std::memory_order_relaxed);
            if (now_ms - last >= 10 &&
                last_fence_flush_ms.compare_exchange_strong(
                    last, now_ms, std::memory_order_relaxed))
                flush_pending_fence_mirrors();
        }
    }
    const uint64_t hle_n =
        diag_hle_calls.fetch_add(1, std::memory_order_relaxed);
    // r55: o registro diag (hash probe atomico + clock + r24a +
    // slot por thread) rodava em TODA chamada HLE (device v235:
    // 2365 HLE/swap). Amostra 1/64: STALL_HLE_TOP vira estimativa
    // (count amostrado, ranking preservado), diag_last_hle_ms
    // atualiza a cada ~64 chamadas (stall age tem resolucao de
    // segundos). Semantica intocada: fence flush acima e
    // thread->checkpoint() abaixo seguem por chamada.
    // Rollback F1_R55_HLE_DIAG_SAMPLE=0 = registro por chamada.
    static const bool r55_sample = [] {
        const char* e = std::getenv("F1_R55_HLE_DIAG_SAMPLE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    if (!r55_sample || (hle_n & 63) == 0) {
        const uintptr_t diag_caller = reinterpret_cast<uintptr_t>(
            __builtin_return_address(0));
        diag_hle_record(diag_caller);
        const int64_t now = diag_now_ms();
        {
            const uint32_t tid =
                f1_thread_runtime::GuestThread::current_thread_id();
            r24a_record_hle(tid, diag_caller);
            if (tid < diag_thread_hle.size()) {
                auto& slot = diag_thread_hle[tid];
                slot.count.fetch_add(1, std::memory_order_relaxed);
                slot.last_ms.store(now, std::memory_order_relaxed);
                slot.caller.store(diag_caller,
                                  std::memory_order_relaxed);
            }
        }
        if (now - diag_last_hle_ms.load(std::memory_order_relaxed) > 50)
            diag_last_hle_ms.store(now, std::memory_order_relaxed);
    }
    if (auto* thread = f1_thread_runtime::GuestThread::current()) thread->checkpoint();
}
static uint32_t dispatch_guest_entry(uint32_t address, PPCContext& ctx, uint8_t* base) {
    static thread_local uint32_t thread_dispatch_count = 0;
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    if (diag_trace_on() && tid > 1 && thread_dispatch_count++ < 8) {
        std::fprintf(stderr,
            "TRACE_GUEST_DISPATCH tid=%u host_tid=%ld target=0x%08x r1=0x%08x r3=0x%08x r4=0x%08x r13=0x%08x lr=0x%08llx\n",
            tid, static_cast<long>(syscall(SYS_gettid)), address, ctx.r1.u32,
            ctx.r3.u32, ctx.r4.u32, ctx.r13.u32,
            static_cast<unsigned long long>(ctx.lr));
    }
    ppc_diagnostic::dispatch_checked(ctx, base, address);
    return ctx.r3.u32;
}

// rodada10: APC de arquivo. NtReadFile/NtWriteFile sao sincronos aqui,
// mas o guest passa ApcRoutine e espera alertable pela conclusao; antes
// a rotina era ignorada e wait alertable retornava 0xC0000002
// (NOT_IMPLEMENTED) -> erro 1 -> XamShowDirtyDiscErrorUI. Agora a
// conclusao enfileira APC p/ a thread chamadora e waits alertable
// entregam (invocam a rotina) retornando STATUS_USER_APC (0xC0).
struct GuestApc {
    uint32_t routine = 0;
    uint32_t context = 0;
    uint32_t iosb = 0;
};
static std::mutex guest_apc_mutex;
static std::unordered_map<uint32_t, std::vector<GuestApc>> guest_apc_queues;
static void queue_guest_apc(uint32_t tid, GuestApc apc) {
    if (!apc.routine) return;
    if (F1_LOG_DUE("guest_apc", 5, 1000))
    std::fprintf(stderr,
                 "GUEST_APC queue tid=%u routine=0x%08x context=0x%08x "
                 "iosb=0x%08x\n", tid, apc.routine, apc.context, apc.iosb);
    std::lock_guard lock(guest_apc_mutex);
    guest_apc_queues[tid].push_back(apc);
}
static bool guest_apc_pending(uint32_t tid) {
    std::lock_guard lock(guest_apc_mutex);
    const auto it = guest_apc_queues.find(tid);
    return it != guest_apc_queues.end() && !it->second.empty();
}
// Entrega 1 APC pendente da thread atual, se houver. Retorna true se
// entregou (o wait deve retornar STATUS_USER_APC).
static bool deliver_guest_apc(PPCContext& ctx, uint8_t* base) {
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    GuestApc apc;
    {
        std::lock_guard lock(guest_apc_mutex);
        auto it = guest_apc_queues.find(tid);
        if (it == guest_apc_queues.end() || it->second.empty()) return false;
        apc = it->second.front();
        it->second.erase(it->second.begin());
    }
    // O guest passa a rotina com bit0 setado (ori r5,r5,1 no caller);
    // o kernel Xbox mascara esse bit ao entregar o APC.
    apc.routine &= ~1u;
    if (!ppc_diagnostic::valid_target(apc.routine)) {
        std::fprintf(stderr, "GUEST_APC invalid routine=0x%08x tid=%u\n",
                     apc.routine, tid);
        return true;  // consome p/ nao travar o wait em loop
    }
    if (F1_LOG_DUE("guest_apc", 5, 1000))
    std::fprintf(stderr,
                 "GUEST_APC deliver tid=%u routine=0x%08x context=0x%08x "
                 "iosb=0x%08x\n", tid, apc.routine, apc.context, apc.iosb);
    const uint64_t saved_r1 = ctx.r1.u64;
    const uint64_t saved_r13 = ctx.r13.u64;
    const uint64_t saved_lr = ctx.lr;
    // Frame proprio abaixo do r1 atual (APC roda na stack da thread).
    ctx.r1.u64 = (saved_r1 - 0x100) & ~uint64_t(0xF);
    ctx.r3.u64 = apc.context;
    ctx.r4.u64 = apc.iosb;
    ctx.r5.u64 = 0;
    ctx.lr = 0;
    dispatch_guest_entry(apc.routine, ctx, base);
    ctx.r1.u64 = saved_r1;
    ctx.r13.u64 = saved_r13;
    ctx.lr = saved_lr;
    return true;
}
// rodada31 frente C (guest CPU/churn): cada interrupt grafico criava
// uma GuestThread nova (vblank 60/s + PM4 source=1): reserve/commit de
// stack + 3 paginas + host thread + tid novo a cada disparo (14.400
// threads em 240 s de VM). No console o handler roda na CPU do
// interrupt, serial. Agora uma GuestThread persistente (como o pump
// XAudio) drena uma fila serial: source=0 (vblank) coalesce se ja ha
// um pendente nao iniciado (display real nao enfileira vblanks),
// source=1 enfileira todos. Callback lido no despacho (troca de
// callback vale p/ fila pendente, como no spawn que lia no disparo).
// F1_R31_IRQ_PERSIST=0 volta ao spawn por interrupt (A/B).
static bool irq_persist_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R31_IRQ_PERSIST");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
constexpr uint32_t kIrqPumpEntry = 0x8317CD70u;  // sintetico, gap do XAudio
struct IrqQueue {
    std::mutex mutex;
    std::condition_variable cv;
    // source, user_data, enqueue_ns (steady)
    std::deque<std::tuple<uint32_t, uint32_t, int64_t>> pending;
    bool vblank_pending = false;
    bool started = false;
    bool failed = false;
    std::shared_ptr<f1_thread_runtime::GuestThread> thread;
    std::atomic<uint64_t> dispatched{0};
    std::atomic<uint64_t> coalesced{0};
    // Rodada38 diag: latencia enqueue->start e duracao do handler por
    // source (0=vblank, 1=system CB). WAIT descriptor+4==0 dorme
    // ~15,7ms avg (pkt60 16,2s/1028 slept r38 base90): quem quantiza
    // e a fila serial do pump ou o handler guest?
    std::atomic<uint64_t> stat_n[2]{};
    std::atomic<uint64_t> stat_wait_ns[2]{};
    std::atomic<uint64_t> stat_run_ns[2]{};
    std::atomic<uint64_t> stat_wait_max_ns[2]{};
    std::atomic<uint64_t> stat_run_max_ns[2]{};
    std::atomic<uint64_t> depth_max{0};
};
static int64_t irq_now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}
// Rodada38: F1_R38_IRQ_PRIO=1 poe source=1 (system CB, handshake que
// o worker espera no WAIT) na frente de vblank pendente nao iniciado
// (vblank coalesce de qualquer forma; ordem entre fontes nao e
// garantida no HW). Default legado ate A/B VM provar.
static bool irq_prio_enabled() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R38_IRQ_PRIO");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
static IrqQueue irq_queue;
static void irq_pump_entry(PPCContext& ctx, uint8_t* base);
static void dispatch_guest_graphics_interrupt(uint32_t source,
                                              uint32_t user_data,
                                              uint32_t cpu) {
    uint32_t callback = 0;
    {
        std::lock_guard lock(graphics_callback_mutex);
        callback = graphics_callback_address;
    }
    if (!callback) return;
    if (!ppc_diagnostic::valid_target(callback) || !thread_services || cpu >= 6)
        throw std::runtime_error("invalid guest graphics interrupt callback state");
    if (irq_persist_enabled()) {
        std::lock_guard lock(irq_queue.mutex);
        if (!irq_queue.failed) {
            if (!irq_queue.started) {
                const uint32_t tid = next_guest_thread_id.fetch_add(
                    1, std::memory_order_relaxed);
                auto thread = tid ? f1_thread_runtime::GuestThread::create(
                                        *thread_services, tid, 0x4000, 0,
                                        kIrqPumpEntry, 0, 1u, 0)
                                  : nullptr;
                uint32_t previous_affinity = 0;
                uint32_t previous_suspend_count = 0;
                if (thread &&
                    thread->set_affinity(1u << cpu, previous_affinity)) {
                    {
                        std::lock_guard threads_lock(guest_threads_mutex);
                        guest_threads.emplace_back(thread);
                    }
                    if (thread->resume(previous_suspend_count)) {
                        irq_queue.thread = thread;
                        irq_queue.started = true;
                        std::fprintf(stderr,
                                     "IRQ_PUMP start guest_tid=%u cpu=%u\n",
                                     tid, cpu);
                        std::fflush(stderr);
                    }
                }
                if (!irq_queue.started) {
                    irq_queue.failed = true;
                    std::fprintf(stderr,
                                 "IRQ_PUMP create failed (spawn legado)\n");
                    std::fflush(stderr);
                }
            }
            if (irq_queue.started) {
                if (source == 0 && irq_queue.vblank_pending) {
                    irq_queue.coalesced.fetch_add(
                        1, std::memory_order_relaxed);
                    return;
                }
                if (source == 0) irq_queue.vblank_pending = true;
                const auto item =
                    std::make_tuple(source, user_data, irq_now_ns());
                if (source == 1 && irq_prio_enabled() &&
                    !irq_queue.pending.empty() &&
                    std::get<0>(irq_queue.pending.front()) == 0)
                    irq_queue.pending.push_front(item);
                else
                    irq_queue.pending.push_back(item);
                const uint64_t depth = irq_queue.pending.size();
                uint64_t prev_max =
                    irq_queue.depth_max.load(std::memory_order_relaxed);
                while (depth > prev_max &&
                       !irq_queue.depth_max.compare_exchange_weak(
                           prev_max, depth, std::memory_order_relaxed)) {
                }
                irq_queue.cv.notify_one();
                return;
            }
        }
    }
    const uint32_t tid = next_guest_thread_id.fetch_add(1, std::memory_order_relaxed);
    if (!tid) throw std::runtime_error("guest thread id space exhausted for graphics interrupt");
    auto interrupt_thread = f1_thread_runtime::GuestThread::create(
        *thread_services, tid, 0x4000, 0, callback, source, 1u, user_data);
    if (!interrupt_thread)
        throw std::runtime_error("could not allocate guest graphics interrupt context");
    uint32_t previous_affinity = 0;
    if (!interrupt_thread->set_affinity(1u << cpu, previous_affinity))
        throw std::runtime_error("could not select guest CPU for graphics interrupt");
    {
        std::lock_guard lock(guest_threads_mutex);
        guest_threads.emplace_back(interrupt_thread);
    }
    uint32_t previous_suspend_count = 0;
    if (!interrupt_thread->resume(previous_suspend_count))
        throw std::runtime_error("could not resume guest graphics interrupt callback");
}
static void irq_pump_entry(PPCContext& ctx, uint8_t* base) {
    for (;;) {
        std::tuple<uint32_t, uint32_t, int64_t> item;
        {
            std::unique_lock lock(irq_queue.mutex);
            irq_queue.cv.wait(lock,
                              [] { return !irq_queue.pending.empty(); });
            item = irq_queue.pending.front();
            irq_queue.pending.pop_front();
            if (std::get<0>(item) == 0) irq_queue.vblank_pending = false;
        }
        const int64_t start_ns = irq_now_ns();
        thread_checkpoint();  // suspend/terminate da GuestThread
        uint32_t callback = 0;
        {
            std::lock_guard lock(graphics_callback_mutex);
            callback = graphics_callback_address;
        }
        if (!callback || !ppc_diagnostic::valid_target(callback)) continue;
        const uint64_t saved_r1 = ctx.r1.u64;
        const uint64_t saved_r13 = ctx.r13.u64;
        ctx.r3.u64 = std::get<0>(item);
        ctx.r4.u64 = std::get<1>(item);
        ctx.lr = kIrqPumpEntry;
        irq_queue.dispatched.fetch_add(1, std::memory_order_relaxed);
        dispatch_guest_entry(callback, ctx, base);
        ctx.r1.u64 = saved_r1;
        ctx.r13.u64 = saved_r13;
        // Rodada38 diag (F1_DIAG_TIMING): stats por source a cada 600.
        static const bool diag = std::getenv("F1_DIAG_TIMING") != nullptr;
        if (diag) {
            const uint32_t src = std::get<0>(item) < 2
                                     ? std::get<0>(item)
                                     : 1;
            const uint64_t wait_ns =
                uint64_t(start_ns - std::get<2>(item));
            const uint64_t run_ns = uint64_t(irq_now_ns() - start_ns);
            const uint64_t n =
                irq_queue.stat_n[src].fetch_add(
                    1, std::memory_order_relaxed) +
                1;
            irq_queue.stat_wait_ns[src].fetch_add(
                wait_ns, std::memory_order_relaxed);
            irq_queue.stat_run_ns[src].fetch_add(
                run_ns, std::memory_order_relaxed);
            uint64_t prev = irq_queue.stat_wait_max_ns[src].load(
                std::memory_order_relaxed);
            while (wait_ns > prev &&
                   !irq_queue.stat_wait_max_ns[src].compare_exchange_weak(
                       prev, wait_ns, std::memory_order_relaxed)) {
            }
            prev = irq_queue.stat_run_max_ns[src].load(
                std::memory_order_relaxed);
            while (run_ns > prev &&
                   !irq_queue.stat_run_max_ns[src].compare_exchange_weak(
                       prev, run_ns, std::memory_order_relaxed)) {
            }
            if (n % 600 == 0) {
                std::fprintf(
                    stderr,
                    "IRQ_DIAG src=%u n=%llu wait_ms=%llu wait_max_ms=%llu "
                    "run_ms=%llu run_max_ms=%llu depth_max=%llu "
                    "coalesced=%llu\n",
                    src, (unsigned long long)n,
                    (unsigned long long)(
                        irq_queue.stat_wait_ns[src].load(
                            std::memory_order_relaxed) /
                        1000000),
                    (unsigned long long)(
                        irq_queue.stat_wait_max_ns[src].load(
                            std::memory_order_relaxed) /
                        1000000),
                    (unsigned long long)(
                        irq_queue.stat_run_ns[src].load(
                            std::memory_order_relaxed) /
                        1000000),
                    (unsigned long long)(
                        irq_queue.stat_run_max_ns[src].load(
                            std::memory_order_relaxed) /
                        1000000),
                    (unsigned long long)irq_queue.depth_max.load(
                        std::memory_order_relaxed),
                    (unsigned long long)irq_queue.coalesced.load(
                        std::memory_order_relaxed));
            }
        }
    }
}

// rodada13 (fence tid14 / loading->menu): faltava o interrupt de
// vblank (source=0). O handler guest registrado via
// VdSetGraphicsInterruptCallback (sub_82B1D2E8) discrimina a fonte:
// source=1 = system command buffer (callback+contexto em device+11028,
// limpa bit da CPU), source=0 = apresentacao: se o status MMIO
// 0x7fc86544 bit0 estiver setado, chama sub_82B15DF0, que drena a fila
// de apresentacoes concluidas (device+16980, head+17108/tail+17112),
// incrementa device+16976 por apresentacao concluida e sinaliza o
// evento device+24460. So despachavamos source=1 (PM4_INTERRUPT e
// system interrupt): +16976 ficava 0 para sempre, o pendente
// (submetidas device+16968 - concluidas +16976) passava de 15 e o
// Present (sub_82B16CB8) girava no poll de watchdog sub_82B1A4A0
// (ret=1, elapsed=0 porque o dono do device e a propria thread e
// device+11148=1 reseta a base do timeout a cada poll) sem nunca
// chamar VdSwap de novo (swaps parados em 58-68, draws continuando).
// Modelo: display real gera vblank ~60 Hz; seta o bit de status que o
// handler le (load plain na arena, nao PPC_MM_LOAD: a pagina precisa
// estar mapeada) e despacha source=0 na CPU do interrupt grafico
// (mask 0x4 vista nos PM4_SYSTEM_INTERRUPT). F1_VBLANK=0 desliga (A/B).
static void graphics_vblank_loop() {
    constexpr uint32_t kStatusPage = 0x7fc86000u;
    constexpr uint32_t kStatusAddress = 0x7fc86544u;
    bool page_ready = false;
    bool page_failed_logged = false;
    uint64_t count = 0;
    // Rodada38 A/B: periodo do vblank configuravel. WAIT
    // descriptor+4==0 so libera quando o drain (handler source=0)
    // conclui: a 60Hz a liberacao quantiza em ate 16,7ms e o worker
    // dorme pkt60 16-21s/90s VM. F1_R38_VBLANK_US=4167 (240Hz) testa
    // se o handshake e o gargalo; risco: cadencia guest/present e
    // produtor a frente do parser (plateau). Default 16667 legado.
    // r59 device (meta 30 FPS loading): tick 60Hz quantizava o WAIT
    // descriptor+4 (pkt60 27-34s/75-90s, 11,5-12,2 FPS). 180Hz +
    // drain livre + sem fence drain por batch = 34,3 FPS X11 e
    // 240Hz = 41,2; 120Hz = 26,0. Default 5555us (180Hz);
    // rollback F1_R38_VBLANK_US=16667 (clock guest 60Hz legado).
    static const int64_t vblank_us = [] {
        const char* e = std::getenv("F1_R38_VBLANK_US");
        const long v = e ? std::atol(e) : 5555;
        return int64_t(v < 1000 ? 1000 : v);
    }();
    auto next = std::chrono::steady_clock::now() +
                std::chrono::microseconds(vblank_us);
    for (;;) {
        std::this_thread::sleep_until(next);
        next += std::chrono::microseconds(vblank_us);
        const auto now = std::chrono::steady_clock::now();
        if (next < now) next = now + std::chrono::microseconds(vblank_us);
        uint32_t callback = 0;
        {
            std::lock_guard lock(graphics_callback_mutex);
            callback = graphics_callback_address;
        }
        if (!callback || !guest_arena) continue;
        if (!page_ready) {
            page_ready = guest_arena->protect(
                kStatusPage, 0x1000, PROT_READ | PROT_WRITE);
            if (!page_ready && !page_failed_logged) {
                page_failed_logged = true;
                std::fprintf(stderr,
                    "VBLANK status page protect failed 0x%08x\n",
                    kStatusPage);
            }
        }
        if (page_ready) {
            uint32_t status = 0;
            (void)guest_arena->read_be32(kStatusAddress, status);
            (void)guest_arena->write_be32(kStatusAddress, status | 1u);
        }
        ++count;
        if (count == 1 || count % 600 == 0) {
            // Diag rodada13: fila de apresentacao do device
            // (contador vblank+16952, submetidas+16968,
            // concluidas+16976, head+17108, tail+17112).
            const uint32_t device = graphics_user_data.load(
                std::memory_order_relaxed);
            uint32_t f[5] = {};
            uint32_t status = 0;
            if (device)
                for (int i = 0; i < 5; ++i)
                    (void)guest_arena->read_be32(
                        device + (i == 0 ? 16952u : i == 1 ? 16968u :
                                  i == 2 ? 16976u : i == 3 ? 17108u
                                                           : 17112u),
                        f[i]);
            (void)guest_arena->read_be32(kStatusAddress, status);
            size_t pending_mirrors = 0;
            {
                std::lock_guard lock(pending_fence_mirror_mutex);
                pending_mirrors = pending_fence_mirrors.size();
            }
            std::fprintf(stderr,
                "VBLANK source=0 count=%llu status=0x%x "
                "f16952=%u f16968=%u f16976=%u head=%u tail=%u "
                "parser_active=%d backlog=%u pending_mirrors=%zu\n",
                static_cast<unsigned long long>(count), status, f[0],
                f[1], f[2], f[3], f[4],
                segment_parser_active.load(std::memory_order_relaxed),
                segment_parser_backlog(), pending_mirrors);
            // rodada18 integrador discriminador E (F1_R18E=1, diag VM):
            // valores pendentes do mirror + fence/next do device p/
            // cruzar com R18E_FENCE_WAIT (alvo do guest).
            static const bool r18e = [] {
                const char* e = std::getenv("F1_R18E");
                return e && std::strcmp(e, "0") != 0;
            }();
            if (r18e && device) {
                uint32_t fence_ptr = 0, fence = 0, next = 0;
                uint32_t byte2b3d = 0;
                (void)guest_arena->read_be32(device + 11024, fence_ptr);
                if (fence_ptr)
                    (void)guest_arena->read_be32(fence_ptr, fence);
                (void)guest_arena->read_be32(device + 11036, next);
                {
                    uint32_t w = 0;
                    if (guest_arena->read_be32(
                            (device + 11069) & ~3u, w))
                        byte2b3d = (w >> (24 - 8 * ((device + 11069) & 3u))) & 0xffu;
                }
                std::fprintf(stderr,
                    "R18E_VBLANK count=%llu dev=0x%08x fence_ptr=0x%08x "
                    "fence=%u next=%u byte2b3d=%u pending=[",
                    static_cast<unsigned long long>(count), device,
                    fence_ptr, fence, next, byte2b3d);
                {
                    std::lock_guard lock(pending_fence_mirror_mutex);
                    bool first = true;
                    for (const auto& [addr, value] :
                         pending_fence_mirrors) {
                        std::fprintf(stderr, "%s0x%08x=%u",
                                     first ? "" : " ", addr, value);
                        first = false;
                    }
                }
                std::fprintf(stderr, "]\n");
            }
        }
        try {
            dispatch_guest_graphics_interrupt(
                0u, graphics_user_data.load(std::memory_order_relaxed), 2u);
        } catch (const std::exception& e) {
            std::fprintf(stderr, "VBLANK dispatch failed: %s\n", e.what());
            return;
        }
    }
}
static void request_drain_event() {
    // Default ON r39 (A/B VM: pkt60 22,1->7,7s/90s, seq337->386,
    // sem fault/plateau; F1_R39_DRAIN_EVENT=0 = legado so tick).
    static const bool enabled = [] {
        const char* e = std::getenv("F1_R39_DRAIN_EVENT");
        return !e || std::strcmp(e, "0") != 0;
    }();
    if (!enabled || !guest_arena) return;
    // Rate-limit: handler source=0 roda ~7us avg (IRQ_DIAG r38) e a
    // fila coalesce vblank pendente; sem limite, flush de fence em
    // rajada viraria dispatch por batch. Default 1ms
    // (F1_R39_DRAIN_EVENT_US sobrescreve; 0 = sem limite).
    static const int64_t min_interval_us = [] {
        const char* e = std::getenv("F1_R39_DRAIN_EVENT_US");
        // r59: sem rate-limit (handler ~7us, fila coalesce);
        // rollback F1_R39_DRAIN_EVENT_US=1000.
        return e ? int64_t(std::atoll(e)) : int64_t(0);
    }();
    static std::atomic<int64_t> last_us{0};
    static std::atomic<uint64_t> event_n{0}, limited_n{0};
    const int64_t now_us =
        std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch())
            .count();
    int64_t prev = last_us.load(std::memory_order_relaxed);
    // R41-A (F1_R41_DRAIN_TRAILING, OFF): evento rate-limited nao e
    // descartado, agenda a borda final em prev+min_interval. Se outro
    // dispatch cair no meio, o trailing reagenda (flag limpa antes
    // da chamada) e a taxa continua <= 1/min_interval + tick.
    static std::atomic<bool> trailing_scheduled{false};
    static std::atomic<uint64_t> trailing_n{0};
    const auto schedule_trailing = [&](int64_t delay_us) {
        if (!r41_drain_trailing_enabled()) return;
        if (!r41_schedule_trailing(trailing_scheduled, delay_us,
                                   &request_drain_event))
            return;
        const uint64_t count =
            trailing_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (count < 20 || count % 1000 == 0)
            std::fprintf(stderr,
                         "R41_DRAIN_TRAILING n=%llu delay_us=%lld\n",
                         static_cast<unsigned long long>(count),
                         static_cast<long long>(delay_us));
    };
    if (min_interval_us > 0 && now_us - prev < min_interval_us) {
        limited_n.fetch_add(1, std::memory_order_relaxed);
        schedule_trailing(min_interval_us - (now_us - prev));
        return;
    }
    if (!last_us.compare_exchange_strong(prev, now_us,
                                         std::memory_order_relaxed)) {
        // Corrida: outro flush acabou de consumir o slot; mesmo
        // drop do rate-limit, mesma borda final.
        schedule_trailing(min_interval_us);
        return;
    }
    uint32_t callback = 0;
    {
        std::lock_guard lock(graphics_callback_mutex);
        callback = graphics_callback_address;
    }
    if (!callback) return;
    // Mesmo bit de status que o tick de vblank seta e o handler
    // source=0 le (0x7fc86544 bit0); sem ele o drain nao roda.
    constexpr uint32_t kStatusAddress = 0x7fc86544u;
    // Pagina de status precisa estar mapeada antes do handler ler
    // 0x7fc86544 (load plain); o tick de vblank faz o protect, mas
    // o evento pode disparar antes do primeiro tick (crash r39
    // drain90 guest fault 0x7fc86544 lr=0x82b1d2f0).
    static std::atomic<bool> status_page_ready{false};
    if (!status_page_ready.load(std::memory_order_relaxed)) {
        if (!guest_arena->protect(0x7fc86000u, 0x1000,
                                  PROT_READ | PROT_WRITE))
            return;
        status_page_ready.store(true, std::memory_order_relaxed);
    }
    uint32_t status = 0;
    if (guest_arena->read_be32(kStatusAddress, status))
        (void)guest_arena->write_be32(kStatusAddress, status | 1u);
    const uint64_t n =
        event_n.fetch_add(1, std::memory_order_relaxed) + 1;
    if (F1_LOG_DUE("drain_event", 5, 10000))
        std::fprintf(stderr,
                     "DRAIN_EVENT n=%llu limited=%llu\n",
                     static_cast<unsigned long long>(n),
                     static_cast<unsigned long long>(
                         limited_n.load(std::memory_order_relaxed)));
    try {
        dispatch_guest_graphics_interrupt(
            0u, graphics_user_data.load(std::memory_order_relaxed), 2u);
    } catch (const std::exception& e) {
        std::fprintf(stderr, "DRAIN_EVENT dispatch failed: %s\n",
                     e.what());
    }
}
static void start_graphics_vblank() {
    static std::atomic<bool> started{false};
    const char* e = std::getenv("F1_VBLANK");
    if (e && std::strcmp(e, "0") == 0) return;
    if (started.exchange(true, std::memory_order_relaxed)) return;
    std::thread(graphics_vblank_loop).detach();
}

static bool initialize_graphics_backend(xenos_vk::VulkanDeviceOwner& owner,
        xenos_vk::VulkanDeviceView& view,
        xenos_vk::XenosGraphicsDevice& device,
        f1_integration::DrawIntegration& draw_integration,
        std::string& error,
        const F1RunnerVulkanContext* external_vulkan) {
    if (external_vulkan) {
        if (!xenos_vk::VulkanDeviceView::attach(
                external_vulkan->physical_device, external_vulkan->device,
                external_vulkan->graphics_queue,
                external_vulkan->graphics_queue_family, view, error,
                external_vulkan->graphics_queue_mutex))
            return false;
        std::fprintf(stderr,
            "Vulkan/Xenos device attached to APK ANativeWindow owner: %s\n",
            view.properties.deviceName);
    } else if (!owner.create_headless(view, error)) {
        return false;
    }
    xenos_vk::XenosGuestBridge bridge{
        [](uint32_t address, std::span<uint32_t> words) {
            if (!guest_arena || address % 4 ||
                uint64_t(address) + words.size_bytes() > GuestArena::guest_size ||
                !guest_arena->is_accessible(address, words.size_bytes(), PROT_READ))
                return false;
            for (size_t i = 0; i < words.size(); ++i)
                if (!guest_arena->read_be32(address + uint32_t(i * 4), words[i]))
                    return false;
            return true;
        },
        [](uint32_t address, uint32_t value) {
            return guest_arena && guest_arena->write_be32(address, value);
        },
        []() { flush_pending_fence_mirrors(); },
        [](uint32_t gpu_address, uint32_t dword_count,
           std::vector<uint32_t>& words, std::string& error) {
            if (!guest_arena || !physical_memory || !dword_count ||
                dword_count > (1u << 20)) {
                error = "indirect buffer has no checked guest-memory mapping";
                return false;
            }
            const uint64_t byte_count = uint64_t(dword_count) * sizeof(uint32_t);
            std::optional<uint32_t> guest_address =
                physical_memory->guest_address_from_physical(gpu_address, byte_count);
            if (!guest_address &&
                physical_memory->physical_address(gpu_address, byte_count))
                guest_address = gpu_address;
            if (!guest_address) {
                error = "indirect buffer address is outside tracked Xbox physical allocations";
                std::fprintf(stderr,
                    "PM4_IB_RESOLVE_FAILED gpu=0x%08x dwords=%u\n",
                    gpu_address, dword_count);
                return false;
            }
            {
                static std::atomic<uint64_t> log_n{0};
                if (diag_hotlog_due(log_n))
                    std::fprintf(stderr,
                        "PM4_IB gpu=0x%08x guest=0x%08x dwords=%u\n",
                        gpu_address, *guest_address, dword_count);
            }
            try {
                words.resize(dword_count);
            } catch (const std::bad_alloc&) {
                error = "could not snapshot indirect-buffer guest dwords";
                return false;
            }
            for (uint32_t i = 0; i < dword_count; ++i) {
                if (!guest_arena->read_be32(*guest_address + i * 4u, words[i])) {
                    words.clear();
                    error = "indirect-buffer guest memory became unreadable";
                    return false;
                }
            }
            auto framing = xenos_vk::frame_complete_pm4_prefix(words);
            // Rodada36 plateau: snapshot de IB com framing incompleto
            // pode ser geracao mista (produtor reusando o segmento
            // enquanto o parser submete). Rele ate 3x com pausa curta:
            // se os dwords mudarem e o framing fechar/melhorar, usa a
            // leitura nova (o fence do tail nao se perde). Sem mudanca
            // = comportamento legado (resync/fence-tail no pm4).
            // F1_R36_IB_REREAD=0 desliga.
            static const bool ib_reread = [] {
                const char* e = std::getenv("F1_R36_IB_REREAD");
                return !e || std::strcmp(e, "0") != 0;
            }();
            if (ib_reread &&
                framing.code != xenos_vk::ParseCode::complete &&
                framing.code != xenos_vk::ParseCode::empty) {
                for (int attempt = 0; attempt < 3; ++attempt) {
                    std::this_thread::sleep_for(
                        std::chrono::microseconds(200));
                    std::vector<uint32_t> again(dword_count);
                    bool read_ok = true;
                    for (uint32_t i = 0; i < dword_count; ++i) {
                        if (!guest_arena->read_be32(
                                *guest_address + i * 4u, again[i])) {
                            read_ok = false;
                            break;
                        }
                    }
                    if (!read_ok || again == words) continue;
                    const auto framing2 =
                        xenos_vk::frame_complete_pm4_prefix(again);
                    static std::atomic<uint64_t> reread_n{0};
                    const uint64_t n =
                        reread_n.fetch_add(1, std::memory_order_relaxed) +
                        1;
                    if (n <= 20 || n % 1000 == 0)
                        std::fprintf(stderr,
                            "PM4_IB_REREAD n=%llu attempt=%d "
                            "complete=%zu->%zu total=%u code=%u->%u\n",
                            (unsigned long long)n, attempt,
                            framing.complete_dwords,
                            framing2.complete_dwords, dword_count,
                            unsigned(framing.code),
                            unsigned(framing2.code));
                    if (framing2.code == xenos_vk::ParseCode::complete ||
                        framing2.complete_dwords >
                            framing.complete_dwords) {
                        words = std::move(again);
                        framing = framing2;
                        if (framing.code ==
                            xenos_vk::ParseCode::complete)
                            break;
                    }
                }
            }
            if (framing.code != xenos_vk::ParseCode::complete &&
                framing.code != xenos_vk::ParseCode::empty) {
                r24i_framing_n.fetch_add(1, std::memory_order_relaxed);
                const uint32_t ident = system_gpu_identifier_address.load(
                    std::memory_order_relaxed);
                const uint32_t ident_phys =
                    ident >= 8 ? (ident - 8) & 0x1fffffffu : 0;
                for (size_t i = framing.complete_dwords;
                     i + 3 < words.size(); ++i) {
                    if (words[i] != 0xc0025800u) continue;
                    const uint32_t addr = words[i + 2];
                    if ((addr & 4u) || words[i + 3] >= 1000000u) continue;
                    if (ident_phys &&
                        ((addr & 0x1fffffffu) & ~3u) != ident_phys)
                        continue;
                    r24i_tail_event_n.fetch_add(
                        1, std::memory_order_relaxed);
                    r24i_atomic_max(r24i_tail_max, words[i + 3]);
                    r24i_atomic_max(r24i_tail_win_max, words[i + 3]);
                }
                if (F1_LOG_DUE("pm4_ib_framing", 5, 1000)) {
                std::fprintf(stderr,
                    "PM4_IB_FRAMING code=%u complete=%zu total=%zu tail=%zu header=0x%08x first:",
                    unsigned(framing.code), framing.complete_dwords, words.size(),
                    words.size() - framing.complete_dwords, framing.offending_header);
                for (size_t i = 0; i < std::min<size_t>(words.size(), 16); ++i)
                    std::fprintf(stderr, " %08x", words[i]);
                std::fputs(" tail_words:", stderr);
                for (size_t i = framing.complete_dwords; i < words.size(); ++i)
                    std::fprintf(stderr, " %08x", words[i]);
                std::fputc('\n', stderr);
                }
            }
            diag_pm4_ib.fetch_add(1, std::memory_order_relaxed);
            diag_pm4_ib_dwords.fetch_add(dword_count,
                                         std::memory_order_relaxed);
            diag_last_pm4_ms.store(diag_now_ms(), std::memory_order_relaxed);
            return true;
        },
        [](uint32_t gpu_address, uint32_t& value, std::string& error) {
            if (!guest_arena || !physical_memory) {
                error = "WAIT_REG_MEM has no guest physical-memory mapping";
                return false;
            }
            const uint32_t physical_address = gpu_address & ~3u;
            std::optional<uint32_t> guest_address =
                physical_memory->guest_address_from_physical(physical_address, 4);
            if (!guest_address &&
                physical_memory->physical_address(physical_address, 4))
                guest_address = physical_address;
            if (!guest_address || !guest_arena->read_be32(*guest_address, value)) {
                error = "WAIT_REG_MEM address is outside tracked guest physical allocations";
                return false;
            }
            // rodada10: read_be32 ja entrega o valor como o CPU guest ve
            // (BE). Aplicar o endian mode do endereco por cima trocava o
            // valor de novo: WAIT_REG_MEM do handshake de interrupt lia
            // callback/contexto/comando byte-swapped e nunca casava com a
            // referencia do pacote.
            (void)gpu_address;
            {
                // rodada10: a pagina do descriptor de interrupt que o
                // handler guest le (device+11028, alloc 32B) fica uma pagina
                // abaixo da pagina do identifier (device+11024, alloc
                // 128B) no nosso allocator, mas o WAIT_REG_MEM endereca a
                // pagina do identifier. O handler limpa +0 na pagina dele;
                // sem sincronizar, o WAIT +0==0 nunca ve a limpeza.
                const uint32_t identifier =
                    system_gpu_identifier_address.load(
                        std::memory_order_relaxed);
                if (identifier >= 8) {
                    // rodada12: identifier pode vir no alias fisico
                    // 0xbc...... ou 0xfc...... (mesma pagina, mascara
                    // 0x1fffffff); comparar endereco cru fazia o
                    // mirror/sync sumir conforme o alias da run.
                    const uint32_t page = identifier - 8;
                    const uint32_t phys = *guest_address & 0x1fffffffu;
                    const uint32_t page_phys = page & 0x1fffffffu;
                    if (phys >= page_phys && phys < page_phys + 0x20 &&
                        page >= 0x1000) {
                        uint32_t alias_value = value;
                        if (guest_arena->read_be32(
                                page - 0x1000 + (phys - page_phys),
                                alias_value) &&
                            alias_value != value) {
                            // rodada13: so devolve o valor do
                            // descriptor p/ o WAIT; escrever de volta
                            // no identifier clobberava o fence em +0
                            // com o comando do handshake (4/0) e o
                            // Present nunca via o fence avancar.
                            value = alias_value;
                        }
                    }
                }
            }
            diag_wait_polls.fetch_add(1, std::memory_order_relaxed);
            diag_last_wait_addr.store(gpu_address, std::memory_order_relaxed);
            diag_last_wait_value.store(value, std::memory_order_relaxed);
            diag_last_wait_ms.store(diag_now_ms(), std::memory_order_relaxed);
            return true;
        },
        [](uint32_t gpu_address, uint32_t value, std::string& error) {
            if (!guest_arena || !physical_memory) {
                error = "PM4 guest writeback has no guest physical-memory mapping";
                return false;
            }
            const uint32_t physical_address = gpu_address & ~3u;
            std::optional<uint32_t> guest_address =
                physical_memory->guest_address_from_physical(physical_address, 4);
            if (!guest_address &&
                physical_memory->physical_address(physical_address, 4))
                guest_address = physical_address;
            const uint32_t identifier =
                system_gpu_identifier_address.load(std::memory_order_relaxed);
            // rodada12 alias A: EVENT_WRITE_SHD do fence/IB endereca
            // direto a pagina do identifier (gpu 0x1cdff002/6, endian
            // mode 2); pm4.cpp ja aplicou swap_gpu_word, entao o valor
            // chega byte-swapped (0x0d000000) e write_be32 cru fazia o
            // guest ler fence gigante/swapped: sub_82B1D5B0 calcula
            // f11036-*ptr e nunca saia do wait (timeout 5s, fault
            // 0x7fc81740 com 15 IBs). No alias E o mirror p/ identifier
            // ja fazia bswap e mascarava. Grava fence/IB (+0/+4) com
            // bswap p/ o guest ler o valor logico BE (13, 0xbcb0b0a0).
            uint32_t stored_value = value;
            if (identifier >= 8 && guest_address) {
                const uint32_t phys = *guest_address & 0x1fffffffu;
                const uint32_t ident_phys =
                    (identifier - 8) & 0x1fffffffu;
                // rodada12 throughput: pm4.cpp agora passa o endian
                // mode nos low2 do endereco (EVENT_WRITE/REG_TO_MEM/
                // MEM_WRITE); mirror de sistema (regs 0x578/0x57c)
                // passa mode 0 com valor logico. Mode 2 = valor ja
                // byte-swapped pelo swap_gpu_word: desfaz p/ o guest
                // ler o logico BE. Heuristica anterior por forma do
                // valor (N<<24) quebrava fence >= 0x100 (0x103 chegava
                // 0x03010000, low24 != 0, guest lia swapped e estourava
                // HOST_FENCE_TIMEOUT com alvo 0x105).
                if ((gpu_address & 3u) == 2u &&
                    (phys == ident_phys || phys == ident_phys + 4))
                    stored_value = __builtin_bswap32(value);
            }
            if (!guest_address) {
                error = "PM4 guest writeback address is outside writable tracked Xbox physical allocations";
                return false;
            }
            {
                // rodada12: EVENT_WRITE mode2 direto no identifier
                // (+0 fence/+4 IB) e diferido p/ pending (flush gated
                // por parser drenado, ver flush_pending_fence_mirrors).
                const uint32_t phys = *guest_address & 0x1fffffffu;
                const uint32_t ident_phys =
                    identifier >= 8 ? (identifier - 8) & 0x1fffffffu : 0;
                if (identifier >= 8 && (gpu_address & 3u) == 2u &&
                    (phys == ident_phys || phys == ident_phys + 4)) {
                    if (phys == ident_phys)
                        r24i_note_fence_executed(stored_value);
                    std::lock_guard lock(pending_fence_mirror_mutex);
                    pending_fence_store_locked(*guest_address, stored_value);
                    // rodada13: sem mirror p/ descriptor+0/+4: la +0
                    // e o comando do handshake, nao fence.
                    pending_fence_any.store(true,
                                            std::memory_order_relaxed);
                    return true;
                }
                // rodada13: mirror de sistema (scratch 0x578/0x57c,
                // mode 0) e o handshake de interrupt: comando+0,
                // callback+16, contexto+20 vivem na pagina do
                // descriptor (device+11028, uma pagina abaixo no
                // nosso allocator), nao no identifier. Escrever no
                // identifier clobberava o fence em +0 com 4 a cada
                // callback e o wait do Present nunca liberava.
                // rodada15: faixa inteira +0..+28 (scratch 0x578..0x57f);
                // +4 mode-0 sem redirect clobberava o IB ptr em
                // identifier+4. Fence/IB mode-2 retornam antes (diferidos).
                if (identifier >= 0x1008 && (gpu_address & 3u) == 0u &&
                    phys >= ident_phys && phys < ident_phys + 0x20) {
                    const uint32_t descriptor =
                        identifier - 8 - 0x1000 + (phys - ident_phys);
                    if (!guest_arena->write_be32(descriptor,
                                                 stored_value)) {
                        error = "system descriptor mirror write failed";
                        return false;
                    }
                    return true;
                }
            }
            bool skip_direct_write = false;
            if (fence_monotonic_enabled() && identifier >= 8) {
                const uint32_t phys = *guest_address & 0x1fffffffu;
                const uint32_t fence_phys =
                    (identifier - 8 + 0x1000u) & 0x1fffffffu;
                if (phys == fence_phys) {
                    uint32_t current = 0;
                    if (guest_arena->read_be32(*guest_address, current) &&
                        current != 4u && stored_value < current) {
                        fence_note_regressive_skip(*guest_address, current,
                                                   stored_value, "direct");
                        skip_direct_write = true;
                    }
                }
            }
            if (!skip_direct_write &&
                !guest_arena->write_be32(*guest_address, stored_value)) {
                error = "PM4 guest writeback address is outside writable tracked Xbox physical allocations";
                return false;
            }
            {
                static std::atomic<uint64_t> log_n{0};
                if (diag_hotlog_due(log_n))
                    std::fprintf(stderr,
                                 "PM4_WRITEBACK gpu=0x%08x guest=0x%08x value=0x%08x\n",
                                 gpu_address, *guest_address, stored_value);
            }
            if (identifier >= 8) {
                const uint32_t identifier_page = identifier - 8;
                const uint32_t fence_page = identifier_page + 0x1000;
                // rodada12: alias fisico 0xbc/0xfc da mesma pagina
                // (mascara 0x1fffffff) nos dois mirrors.
                const uint32_t phys = *guest_address & 0x1fffffffu;
                const uint32_t ident_phys =
                    identifier_page & 0x1fffffffu;
                const uint32_t fence_phys = fence_page & 0x1fffffffu;
                if (phys >= ident_phys && phys < ident_phys + 0x20 &&
                    identifier_page >= 0x1000) {
                    // Espelha p/ a pagina do descriptor do handler guest
                    // (uma pagina abaixo, ver WAIT_REG_MEM acima).
                    guest_arena->write_be32(
                        identifier_page - 0x1000 + (phys - ident_phys),
                        stored_value);
                }
                if (phys == fence_phys)
                    r24i_note_fence_executed(__builtin_bswap32(value));
                if (phys == fence_phys || phys == fence_phys + 4) {
                    // rodada12: enfileira o mirror; flush no
                    // after_fence do batch (notify_fence_completion).
                    const uint32_t mirror = identifier_page +
                        (phys - fence_phys);
                    {
                        std::lock_guard lock(pending_fence_mirror_mutex);
                        pending_fence_store_locked(
                            mirror, __builtin_bswap32(value));
                        // rodada13: sem mirror p/ descriptor (handshake).
                        pending_fence_any.store(true,
                                                std::memory_order_relaxed);
                    }
                    {
                        static std::atomic<uint64_t> log_n{0};
                        if (diag_hotlog_due(log_n))
                            std::fprintf(stderr,
                                         "PM4_FENCE_MIRROR guest=0x%08x mirror=0x%08x "
                                         "value=0x%08x deferred=1\n",
                                         *guest_address, mirror,
                                         __builtin_bswap32(value));
                    }
                }
            }
            return true;
        }};
    // v193: DrawBackend como handler type-3 (antes handler vazio = draw
    // faultava o worker). read_reg usa o caminho unlocked do handler (sem
    // mmio_mutex_, sem relock); read_guest resolve endereço físico GPU ->
    // guest via alocações físicas rastreadas e copia os bytes crus (BE) —
    // endian é aplicado pelo decoder conforme a fetch constant.
    {
        f1_integration::DrawIntegrationConfig draw_config{};
        draw_config.physical = view.physical;
        draw_config.device = view.device;
        draw_config.queue = view.graphics_queue;
        draw_config.queue_family = view.graphics_queue_family;
        draw_config.queue_mutex = view.graphics_queue_mutex;
        if (external_vulkan && external_vulkan->bridge_version >= 2) {
            draw_config.rt_extent = external_vulkan->swapchain_extent;
            draw_config.rt_format = external_vulkan->swapchain_format;
            draw_config.shared_frame = external_vulkan->shared_frame;
        } else {
            // Headless (VM): estado próprio p/ o latch por VdSwap e o dump
            // do frame latched funcionarem igual ao APK (sem swapchain).
            static F1SharedFrameState headless_shared_frame;
            draw_config.shared_frame = &headless_shared_frame;
        }
        // Rodada14 frente D: VdSwap incrementa swap_count deste estado.
        draw_config.shared_frame->swap_count.store(
            0, std::memory_order_release);
        diag_shared_frame.store(draw_config.shared_frame,
                                std::memory_order_release);
        draw_config.read_reg = [&device](uint32_t index) {
            return device.read_register_from_pm4_handler(index);
        };
        // Rodada53 frente B: bulk reader (fn-ptr+ctx, sem
        // std::function por registrador; mesmo caminho unlocked).
        draw_config.read_reg_bulk = {
            &device,
            [](void* ctx, std::span<const uint32_t> indices,
               std::span<uint32_t> out) {
                auto& dev =
                    *static_cast<xenos_vk::XenosGraphicsDevice*>(ctx);
                dev.read_registers_bulk_from_pm4_handler(indices, out);
            }};
        // r55 frente A: cache TLS de intervalos de alocacao fisica no
        // read_guest. Legado por chamada: mutex + scan linear de
        // allocations_ + is_accessible (mutex + scan de paginas) 2x
        // (dentro de guest_address_from_physical e de novo aqui) --
        // ~15-20us medidos r54a, pagos por fingerprint/attr/tex/ssbo/
        // index/shader. Agora: hit TLS (16 intervalos MRU) validado
        // por XboxPhysicalMemory::generation() (sobe em allocate/
        // release, unico caminho que muda alocacoes/protecao de
        // alias fisico) copia direto, sem lock nem scan. Miss resolve
        // pelo caminho legado via resolve_interval (intervalo inteiro
        // + generation sob o mesmo lock) e preenche o cache; a 2a
        // checagem is_accessible do legado sai no miss porque
        // resolve_interval ja validou o mesmo range/alias sob lock
        // (redundante). Generation re-checada apos o memcpy do hit:
        // mudou durante a copia (free/realloc concorrente, corrida
        // que o legado tambem tem entre resolve e memcpy) => refaz
        // pelo caminho lento 1x. Rollback F1_R55_READ_GUEST_CACHE=0 =
        // legado exato (inclusive a 2a is_accessible). Verify opt-in
        // F1_R55_READ_GUEST_VERIFY=1: hit tambem resolve pelo lento e
        // compara endereco+bytes; mismatch usa o lento e invalida.
        // write_guest (resolve) intocado: frequencia baixa e PROT_WRITE
        // nao pode sair de intervalo validado so p/ leitura.
        draw_config.read_guest = [](uint32_t guest_address,
                                    std::span<std::byte> output) {
            static std::atomic<uint64_t> unmapped_logs{0};
            static const bool cache_on = [] {
                const char* e = std::getenv("F1_R55_READ_GUEST_CACHE");
                return !e || std::strcmp(e, "0") != 0;
            }();
            static const bool verify_on =
                std::getenv("F1_R55_READ_GUEST_VERIFY") != nullptr;
            static const bool stats_on =
                std::getenv("F1_DIAG_TIMING") != nullptr;
            struct RgEntry {
                uint32_t phys_begin = 0;
                uint64_t phys_end = 0;
                uint32_t guest_begin = 0;
                uint64_t generation = 0;
            };
            struct RgStats {
                uint64_t calls = 0, hits = 0, misses = 0, gen_stale = 0;
                uint64_t unmapped = 0, vok = 0, vmis = 0, vgen = 0, bytes_hit = 0;
            };
            static thread_local RgEntry rg_cache[16];
            static thread_local const void* rg_owner = nullptr;
            static thread_local RgStats rg_stats;
            if (!guest_arena || !physical_memory || output.empty())
                return false;
            const uint32_t physical = guest_address & 0x1FFFFFFFu;
            const uint64_t bytes = output.size();
            ++rg_stats.calls;
            if (stats_on && (rg_stats.calls & 0x3FFFu) == 0)
                std::fprintf(stderr,
                    "R55A_RG calls=%llu hits=%llu misses=%llu gen_stale=%llu "
                    "unmapped=%llu vok=%llu vmis=%llu vgen=%llu bytes_hit=%llu "
                    "cache_on=%d verify=%d\n",
                    (unsigned long long)rg_stats.calls,
                    (unsigned long long)rg_stats.hits,
                    (unsigned long long)rg_stats.misses,
                    (unsigned long long)rg_stats.gen_stale,
                    (unsigned long long)rg_stats.unmapped,
                    (unsigned long long)rg_stats.vok,
                    (unsigned long long)rg_stats.vmis,
                    (unsigned long long)rg_stats.vgen,
                    (unsigned long long)rg_stats.bytes_hit,
                    cache_on ? 1 : 0, verify_on ? 1 : 0);
            if (cache_on) {
                if (rg_owner != physical_memory.get()) {
                    rg_owner = physical_memory.get();
                    for (auto& entry : rg_cache) entry = RgEntry{};
                }
                const uint64_t generation = physical_memory->generation();
                for (int i = 0; i < 16; ++i) {
                    RgEntry& entry = rg_cache[i];
                    if (physical < entry.phys_begin ||
                        uint64_t(physical) + bytes > entry.phys_end)
                        continue;
                    if (entry.generation != generation) {
                        ++rg_stats.gen_stale;
                        break;
                    }
                    const uint32_t guest = entry.guest_begin +
                        (physical - entry.phys_begin);
                    std::memcpy(output.data(),
                                guest_arena->base() + guest, bytes);
                    if (physical_memory->generation() != generation) {
                        ++rg_stats.gen_stale;
                        break;  // refaz pelo lento abaixo
                    }
                    if (i != 0) std::swap(rg_cache[0], entry);
                    if (verify_on) {
                        uint32_t ip = 0, ig = 0;
                        uint64_t isz = 0, igen = 0;
                        const auto slow =
                            physical_memory->resolve_interval(
                                physical, bytes, false, ip, isz, ig, igen);
                        if (igen != generation) ++rg_stats.vgen;
                        if (slow && *slow == guest) {
                            ++rg_stats.vok;
                        } else {
                            ++rg_stats.vmis;
                            rg_cache[0].generation = 0;
                            if (!slow) return false;
                            std::memcpy(output.data(),
                                        guest_arena->base() + *slow, bytes);
                        }
                    }
                    ++rg_stats.hits;
                    rg_stats.bytes_hit += bytes;
                    return true;
                }
            }
            ++rg_stats.misses;
            if (!cache_on) {
                // Rollback: legado exato.
                std::optional<uint32_t> guest =
                    physical_memory->guest_address_from_physical(physical,
                                                                 bytes);
                if (!guest) {
                    ++rg_stats.unmapped;
                    const uint64_t count =
                        unmapped_logs.fetch_add(1, std::memory_order_relaxed);
                    if (count == 0 || count % 600 == 0)
                        std::fprintf(stderr,
                            "PM4_DRAW_GUEST_READ_UNMAPPED physical=0x%08x bytes=%zu "
                            "[ocorrencias=%llu] (fora das alocacoes fisicas rastreadas)\n",
                            physical, output.size(),
                            static_cast<unsigned long long>(count + 1));
                    return false;
                }
                if (!guest_arena->is_accessible(*guest, bytes, PROT_READ))
                    return false;
                std::memcpy(output.data(), guest_arena->base() + *guest,
                            bytes);
                return true;
            }
            uint32_t interval_physical = 0, interval_guest = 0;
            uint64_t interval_size = 0, interval_generation = 0;
            std::optional<uint32_t> guest =
                physical_memory->resolve_interval(
                    physical, bytes, false, interval_physical,
                    interval_size, interval_guest, interval_generation);
            if (!guest) {
                ++rg_stats.unmapped;
                const uint64_t count =
                    unmapped_logs.fetch_add(1, std::memory_order_relaxed);
                if (count == 0 || count % 600 == 0)
                    std::fprintf(stderr,
                        "PM4_DRAW_GUEST_READ_UNMAPPED physical=0x%08x bytes=%zu "
                        "[ocorrencias=%llu] (fora das alocacoes fisicas rastreadas)\n",
                        physical, output.size(),
                        static_cast<unsigned long long>(count + 1));
                return false;
            }
            // Insere na frente (MRU); intervalo repetido so atualiza.
            RgEntry fresh{interval_physical,
                          uint64_t(interval_physical) + interval_size,
                          interval_guest, interval_generation};
            int slot = 15;
            for (int i = 0; i < 16; ++i)
                if (rg_cache[i].phys_begin == fresh.phys_begin &&
                    rg_cache[i].phys_end == fresh.phys_end) { slot = i; break; }
            for (int i = slot; i > 0; --i) rg_cache[i] = rg_cache[i - 1];
            rg_cache[0] = fresh;
            std::memcpy(output.data(), guest_arena->base() + *guest, bytes);
            return true;
        };
        // Rodada56 frente B: borrow guest p/ SSBO lazy em 1 passada
        // (swap-copy guest->mapped direto, sem staging). Mesma
        // validacao do read_guest (resolve_interval: range inteiro
        // numa alocacao fisica rastreada + PROT_READ); generation
        // revalidada apos a copia pelo record -- free/realloc
        // concorrente descarta e refaz pelo read_guest legado.
        draw_config.guest_borrow = {
            nullptr,
            [](void*, uint32_t guest_address, uint64_t bytes,
               uint64_t* generation_out) -> const uint8_t* {
                if (!guest_arena || !physical_memory || !bytes)
                    return nullptr;
                const uint32_t physical = guest_address & 0x1FFFFFFFu;
                // Cache TLS de intervalos (padrao r55a): hit validado
                // so pela generation (allocate/release e o unico
                // caminho que muda alocacoes/protecao) pula mutex +
                // scan + is_accessible do resolve_interval.
                struct BorrowEntry {
                    uint32_t phys_begin = 0;
                    uint64_t phys_end = 0;
                    uint32_t guest_begin = 0;
                    uint64_t generation = 0;
                };
                static thread_local BorrowEntry cache[8];
                static thread_local const void* owner = nullptr;
                if (owner != physical_memory.get()) {
                    owner = physical_memory.get();
                    for (auto& entry : cache) entry = BorrowEntry{};
                }
                const uint64_t generation =
                    physical_memory->generation();
                for (int i = 0; i < 8; ++i) {
                    BorrowEntry& entry = cache[i];
                    if (entry.generation != generation ||
                        physical < entry.phys_begin ||
                        uint64_t(physical) + bytes > entry.phys_end)
                        continue;
                    if (generation_out) *generation_out = generation;
                    const uint32_t guest = entry.guest_begin +
                        (physical - entry.phys_begin);
                    if (i != 0) std::swap(cache[0], entry);
                    return guest_arena->base() + guest;
                }
                uint32_t interval_physical = 0, interval_guest = 0;
                uint64_t interval_size = 0, interval_generation = 0;
                const auto guest = physical_memory->resolve_interval(
                    physical, bytes, false, interval_physical,
                    interval_size, interval_guest, interval_generation);
                if (!guest) return nullptr;
                for (int i = 7; i > 0; --i) cache[i] = cache[i - 1];
                cache[0] = {interval_physical,
                            uint64_t(interval_physical) + interval_size,
                            interval_guest, interval_generation};
                if (generation_out)
                    *generation_out = interval_generation;
                return guest_arena->base() + *guest;
            },
            [](void*, uint64_t generation) {
                return physical_memory &&
                       physical_memory->generation() == generation;
            }};
        // v194: write_guest do resolve EDRAM (antes nao injetado ->
        // PM4_RESOLVE_GUEST_WRITE_GATE e textura guest nunca atualizada).
        // Mesma resolucao fisico->guest do read_guest, com range inteiro
        // validado (alocacao fisica rastreada + PROT_WRITE) antes de copiar.
        draw_config.write_guest = [](uint32_t guest_address,
                                     std::span<const std::byte> data) {
            static std::atomic<uint64_t> unmapped_logs{0};
            if (!guest_arena || !physical_memory || data.empty())
                return false;
            const uint32_t physical = guest_address & 0x1FFFFFFFu;
            std::optional<uint32_t> guest =
                physical_memory->guest_address_from_physical(physical,
                                                             data.size());
            if (!guest) {
                const uint64_t count =
                    unmapped_logs.fetch_add(1, std::memory_order_relaxed);
                if (count == 0 || count % 600 == 0)
                    std::fprintf(stderr,
                        "PM4_RESOLVE_GUEST_WRITE_UNMAPPED physical=0x%08x "
                        "bytes=%zu [ocorrencias=%llu] (fora das alocacoes "
                        "fisicas rastreadas)\n",
                        physical, data.size(),
                        static_cast<unsigned long long>(count + 1));
                return false;
            }
            if (!guest_arena->is_accessible(*guest, data.size(), PROT_WRITE))
                return false;
            std::memcpy(guest_arena->base() + *guest, data.data(),
                        data.size());
            return true;
        };
        draw_config.log = [](const std::string& line) {
            std::fprintf(stderr, "%s\n", line.c_str());
            std::fflush(stderr);
        };
        std::string draw_error;
        if (!draw_integration.attach(std::move(draw_config), draw_error)) {
            error = "DrawIntegration: " + draw_error;
            owner.shutdown();
            return false;
        }
    }
    if (!device.initialize(view, std::move(bridge),
            [&draw_integration](const xenos_vk::PacketView& packet,
                                std::string& packet_error) {
                diag_pm4_type3.fetch_add(1, std::memory_order_relaxed);
                diag_last_pm4_ms.store(diag_now_ms(),
                                       std::memory_order_relaxed);
                if (packet.opcode == 0x22 || packet.opcode == 0x36 ||
                    packet.opcode == 0x34 || packet.opcode == 0x35) {
                    diag_pm4_draw_packets.fetch_add(
                        1, std::memory_order_relaxed);
                    diag_last_draw_ms.store(diag_now_ms(),
                                            std::memory_order_relaxed);
                }
                return draw_integration.handle_packet(packet, packet_error);
            }, error)) {
        draw_integration.shutdown();
        owner.shutdown();
        return false;
    }
    std::fprintf(stderr, external_vulkan
                     ? "Shared ANativeWindow Vulkan device ready for guest command processing: %s\n"
                     : "Headless Vulkan device ready for guest command processing: %s\n",
                 view.properties.deviceName);
    return true;
}

extern "C" uint32_t ppc_mm_load_u32(uint8_t* base, uint32_t address) {
    constexpr uint32_t mmio_begin = 0x7FC80000u;
    constexpr uint32_t mmio_end = 0x7FC90000u;
    if (address >= mmio_begin && address < mmio_end) {
        uint32_t value = 0;
        if (!graphics_device || (address & 3u) ||
            !graphics_device->read_register((address - mmio_begin) / 4, value)) {
            std::fprintf(stderr, "GPU MMIO load 0x%08x failed\n", address);
            _Exit(78);
        }
        return value;
    }
    uint32_t value = 0;
    std::memcpy(&value, base + address, sizeof(value));
    return __builtin_bswap32(value);
}

extern "C" void ppc_mm_store_u32(uint8_t* base, uint32_t address,
                                   uint32_t value) {
    constexpr uint32_t mmio_begin = 0x7FC80000u;
    constexpr uint32_t mmio_end = 0x7FC90000u;
    if (address >= mmio_begin && address < mmio_end) {
        if (!graphics_device || (address & 3u)) {
            std::fprintf(stderr, "GPU MMIO store before device init or unaligned: 0x%08x\n",
                         address);
            _Exit(78);
        }
        const uint32_t register_index = (address - mmio_begin) / 4;
        if (register_index == 0x1C5u) {
            // rodada12: dump de 32 dwords por doorbell era o maior
            // log quente (256k linhas/45s); so primeiras 4 ou hotlog.
            static std::atomic<uint64_t> doorbell_n{0};
            if (f1log::verbose() || doorbell_n.fetch_add(1,
                    std::memory_order_relaxed) < 1) {
            std::fprintf(stderr,
                "CP_RB_WPTR guest=0x%08x bytes=0x%x wptr=0x%08x\n",
                active_guest_ring_address, active_guest_ring_bytes, value);
            const uint32_t dwords = std::min<uint32_t>(value,
                active_guest_ring_bytes / 4u);
            for (uint32_t i = 0; i < std::min<uint32_t>(dwords, f1log::verbose() ? 32u : 8u); ++i) {
                uint32_t word = 0;
                if (!guest_arena || !guest_arena->read_be32(
                        active_guest_ring_address + i * 4u, word)) break;
                std::fprintf(stderr, "CP_RB_DWORD[%u]=0x%08x\n", i, word);
            }
            }
        }
        static const bool diag_doorbell =
            std::getenv("F1_DIAG_DOORBELL") != nullptr;
        if (register_index == 0x1C5u && diag_doorbell) {
            static std::atomic<uint64_t> db_n{0};
            const uint64_t n = db_n.fetch_add(1, std::memory_order_relaxed);
            if (n < 2000 && n % 50 == 0)
                std::fprintf(stderr,
                    "DIAG_DOORBELL n=%llu guest_tid=%u host_tid=%ld "
                    "backlog=%u wptr=0x%08x\n",
                    (unsigned long long)n,
                    f1_thread_runtime::GuestThread::current_thread_id(),
                    (long)syscall(SYS_gettid), segment_parser_backlog(),
                    value);
        }
        const auto result = graphics_device->write_mmio(register_index, value);
        if (result.status != xenos_vk::XenosDeviceStatus::ready) {
            std::fprintf(stderr, "GPU MMIO 0x%08x=0x%08x failed: %s\n",
                         address, value, result.error.c_str());
            _Exit(78);
        }
        return;
    }
    value = __builtin_bswap32(value);
    std::memcpy(base + address, &value, sizeof(value));
}
static void guest_thread_enter(PPCContext* ctx, uint32_t id) {
#if defined(__x86_64__)
    // r46b: csr zerado desmascara MXCSR no 1o storeFromGuest; semeia
    // mask bits (ver KeEnableFpuExceptions). Rollback F1_R46B_FPE_MASK=0.
    static const bool r46b_fpe_mask = [] {
        const char* e = std::getenv("F1_R46B_FPE_MASK");
        return !e || std::strcmp(e, "0") != 0;
    }();
    if (r46b_fpe_mask && ctx) {
        ctx->fpscr.csr |= 0x1f80u;
        ctx->fpscr.setcsr(ctx->fpscr.csr);
    }
#endif
    diag_threads_entered.fetch_add(1, std::memory_order_relaxed);
    diag_tls_guest_tid = id;
    if (id < diag_ctx_by_guest.size())
        diag_ctx_by_guest[id].store(ctx, std::memory_order_relaxed);
    if (id < diag_host_tid_by_guest.size())
        diag_host_tid_by_guest[id].store(
            static_cast<long>(syscall(SYS_gettid)),
            std::memory_order_relaxed);
    active_context = ctx;
    if (diag_trace_on()) std::fprintf(stderr,
        "TRACE_GUEST_THREAD_ENTER tid=%u host_tid=%ld context=%p r1=0x%08x r13=0x%08x\n",
        id, static_cast<long>(syscall(SYS_gettid)), static_cast<void*>(ctx),
        ctx->r1.u32, ctx->r13.u32);
}
static void guest_thread_leave() {
    const uint32_t id = f1_thread_runtime::GuestThread::current_thread_id();
    if (diag_trace_on()) std::fprintf(stderr,
        "TRACE_GUEST_THREAD_LEAVE tid=%u host_tid=%ld context=%p lr=0x%08llx r3=0x%08x\n",
        id, static_cast<long>(syscall(SYS_gettid)), static_cast<void*>(active_context),
        active_context ? static_cast<unsigned long long>(active_context->lr) : 0ull,
        active_context ? active_context->r3.u32 : 0u);
    abandon_guest_mutants(id);
    abandon_guest_critical_sections(id);
    active_context = nullptr;
}

static std::shared_ptr<f1_thread_runtime::Waitable> get_waitable(uint32_t handle) {
    const uint32_t id = decode_diagnostic_handle(handle);
    return id ? diagnostic_handles.get<f1_thread_runtime::Waitable>(id) : nullptr;
}

// rodada13 diag (loading interno): descreve o objeto de um wait longo
// sem consumir sinal (semaphore/mutant/thread nao tem peek publico;
// so o tipo ja discrimina pool ocioso de listener/evento de conclusao).
static std::string describe_waitable(
        const std::shared_ptr<f1_thread_runtime::Waitable>& object) {
    if (!object) return "invalid";
    if (auto ev = std::dynamic_pointer_cast<
            f1_thread_runtime::EventObject>(object))
        return ev->is_set() ? "event:set" : "event:clear";
    if (auto listener = std::dynamic_pointer_cast<
            f1_thread_runtime::NotifyListenerObject>(object)) {
        char buf[48];
        std::snprintf(buf, sizeof(buf), "notify-listener:mask=0x%llx",
                      static_cast<unsigned long long>(listener->mask()));
        return buf;
    }
    if (auto sem = std::dynamic_pointer_cast<
            f1_thread_runtime::SemaphoreObject>(object)) {
        char buf[48];
        std::snprintf(buf, sizeof(buf), "semaphore:count=%u", sem->count());
        return buf;
    }
    if (auto mutant = std::dynamic_pointer_cast<
            f1_thread_runtime::MutantObject>(object)) {
        uint32_t owner = 0, recursion = 0;
        mutant->state(owner, recursion);
        char buf[64];
        std::snprintf(buf, sizeof(buf), "mutant:owner_tid=%u:recursion=%u",
                      owner, recursion);
        return buf;
    }
    if (std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(object))
        return "thread";
    return "waitable";
}

static void prepare_title_thread(GuestVirtualMemory& pages4k, PPCContext& ctx) {
    constexpr uint32_t tls_block = 0x00010000;
    constexpr uint32_t thread_block = 0x00011000;
    constexpr uint32_t pcr_block = 0x00012000;
    constexpr uint32_t module_block = diagnostic_xam_module;
    constexpr uint32_t thread_id = 1;
    const uint64_t tls_total = uint64_t(tls_data_size) + uint64_t(tls_slot_count) * 4;
    if (!tls_slot_count || tls_slot_count > tls_slots.size() || tls_data_size > 0x1000 ||
        tls_raw_size > tls_data_size || tls_total > 0x1000 ||
        !pages4k.reserve_at(tls_block, 0x1000) ||
        !pages4k.reserve_at(thread_block, 0x1000) ||
        !pages4k.reserve_at(pcr_block, 0x1000) ||
        !pages4k.reserve_at(module_block, 0x1000) ||
        !pages4k.commit(tls_block, 0x1000) ||
        !pages4k.commit(thread_block, 0x1000) ||
        !pages4k.commit(pcr_block, 0x1000) ||
        !pages4k.commit(module_block, 0x1000)) {
        std::fputs("Could not reserve guest TLS/thread/PCR blocks\n", stderr);
        std::exit(78);
    }
    if (!guest_arena->write_be32(module_block + 24, 0)) {
        std::fputs("Could not initialize diagnostic XAM module record\n", stderr);
        std::exit(78);
    }
    tls_static_address = tls_block;
    tls_dynamic_address = tls_block + tls_data_size;
    if (tls_raw_size) {
        if (!guest_arena->is_accessible(tls_raw_address, tls_raw_size, PROT_READ)) {
            std::fprintf(stderr, "XEX TLS raw data is not mapped: 0x%08x + 0x%x\n",
                         tls_raw_address, tls_raw_size);
            std::exit(78);
        }
        std::memcpy(guest_arena->base() + tls_static_address,
                    guest_arena->base() + tls_raw_address, tls_raw_size);
    }
    auto* base = guest_arena->base();
    // X_KTHREAD fields consumed by current startup shims and PCR.
    guest_module::put32(base + thread_block + 0x5c, 0x70200000);
    guest_module::put32(base + thread_block + 0x60, 0x70000000);
    guest_module::put32(base + thread_block + 0x68, tls_static_address);
    guest_module::put32(base + thread_block + 0xB0, 0); // KTHREAD APC disable depth
    guest_module::put32(base + thread_block + 0x14c, thread_id);
    guest_module::put32(base + thread_block + 0x160, 0);
    // X_KPCR: TLS pointer, self pointer, stack bounds, current thread, CPU.
    guest_module::put32(base + pcr_block + 0x00, tls_static_address);
    guest_module::put32(base + pcr_block + 0x30, pcr_block);
    guest_module::put32(base + pcr_block + 0x70, 0x70200000);
    guest_module::put32(base + pcr_block + 0x74, 0x70000000);
    guest_module::put32(base + pcr_block + 0x100, thread_block);
    base[pcr_block + 0x10c] = 0;
    guest_module::put32(base + pcr_block + 0x150, 0);
    ctx.r13.u64 = pcr_block;
    // rodada16 frente A: main guest (tid1) nao passa por
    // guest_thread_enter; registra p/ o sampler de PC (F1_DIAG_WAIT).
    diag_tls_guest_tid = thread_id;
    diag_ctx_by_guest[thread_id].store(&ctx, std::memory_order_relaxed);
    diag_host_tid_by_guest[thread_id].store(
        static_cast<long>(syscall(SYS_gettid)), std::memory_order_relaxed);
    std::fprintf(stderr,
        "Prepared single diagnostic Xbox thread: r13/PCR=0x%08x TLS=%u bytes slots=%u raw=%u\n",
        pcr_block, unsigned(tls_total), tls_slot_count, tls_raw_size);
}

static uint32_t current_tls_dynamic_address() {
    if (auto* thread = f1_thread_runtime::GuestThread::current())
        return thread->tls_dynamic_address();
    return tls_dynamic_address;
}
static bool clear_tls_slot_for_all_threads(uint32_t slot) {
    if (!guest_arena->write_be32(tls_dynamic_address + slot * 4, 0)) return false;
    std::lock_guard lock(guest_threads_mutex);
    for (auto it = guest_threads.begin(); it != guest_threads.end();) {
        if (auto thread = it->lock()) {
            if (!guest_arena->write_be32(thread->tls_dynamic_address() + slot * 4, 0)) return false;
            ++it;
        } else it = guest_threads.erase(it);
    }
    return true;
}


// ================= v194 guest-path: HLE faltante + VFS =================
// Frente "caminho guest ate o menu" (guest-path/REPORT.md). Semantica
// publica Xbox 360/Xenia (BSD-3) como referencia; codigo original.
// Stub que pode travar o fluxo loga HLE_STUB <nome> uma vez, nunca silencio
// nem _Exit(78) como os traps de traps-v100.cpp faziam.
#include <dirent.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <thread>
#include <set>
#include <cmath>
#include "../../guest-path/guest-hle-pure.h"

namespace {
constexpr uint32_t kStatusSuccess = 0;
constexpr uint32_t kStatusInvalidHandle = 0xC0000008;
constexpr uint32_t kStatusInvalidParameter = 0xC000000D;
constexpr uint32_t kStatusNoSuchFile = 0xC000000F;
constexpr uint32_t kStatusEndOfFile = 0xC0000011;
constexpr uint32_t kStatusInfoLengthMismatch = 0xC0000004;
constexpr uint32_t kStatusObjectNameNotFound = 0xC0000034;
constexpr uint32_t kStatusObjectPathNotFound = 0xC000003A;
constexpr uint32_t kStatusObjectNameCollision = 0xC0000035;
constexpr uint32_t kStatusNotSupported = 0xC00000BB;
constexpr uint32_t kStatusNoMoreFiles = 0x80000006;
constexpr uint32_t kStatusTimeout = 0x00000102;
constexpr uint32_t kStatusAbandonedWait0 = 0x00000080;

std::atomic<bool> guest_runtime_alive{true};
std::mutex hle_stub_mutex;
std::set<std::string> hle_stub_logged;
void hle_stub_once(const char* name) {
    std::lock_guard lock(hle_stub_mutex);
    if (hle_stub_logged.insert(name).second)
        std::fprintf(stderr, "HLE_STUB %s (semantica parcial, guest continua)\n", name);
}

bool guest_write_u32(uint32_t addr, uint32_t v) {
    return addr && guest_arena && guest_arena->write_be32(addr, v);
}
bool guest_write_u64(uint32_t addr, uint64_t v) {
    return guest_write_u32(addr, uint32_t(v >> 32)) &&
           guest_write_u32(addr + 4, uint32_t(v));
}
bool guest_write_u16(uint32_t addr, uint16_t v) {
    const uint8_t b[2] = {uint8_t(v >> 8), uint8_t(v)};
    return addr && guest_arena && guest_arena->write_bytes(addr, b, 2);
}
bool guest_read_u32(uint32_t addr, uint32_t& v) {
    return addr && guest_arena && guest_arena->read_be32(addr, v);
}
bool guest_read_u64(uint32_t addr, uint64_t& v) {
    uint32_t hi = 0, lo = 0;
    if (!guest_read_u32(addr, hi) || !guest_read_u32(addr + 4, lo)) return false;
    v = (uint64_t(hi) << 32) | lo;
    return true;
}
std::optional<std::string> guest_read_cstr(uint32_t addr, size_t max_len = 1024) {
    if (!addr || !guest_arena) return std::nullopt;
    size_t len = 0;
    if (!guest_arena->c_string_length(addr, max_len, len)) return std::nullopt;
    std::string s(len, '\0');
    if (len && !guest_arena->read_bytes(addr, s.data(), len)) return std::nullopt;
    return s;
}
// ANSI_STRING {u16 length; u16 maximum; u32 buffer} (BE, como no runner).
std::optional<std::string> guest_read_ansi_string(uint32_t desc) {
    uint32_t lengths = 0, buffer = 0;
    if (!guest_read_u32(desc, lengths) || !guest_read_u32(desc + 4, buffer))
        return std::nullopt;
    const uint16_t len = uint16_t(lengths >> 16);
    if (!len) return std::string{};
    if (!buffer || !guest_arena->is_accessible(buffer, len, PROT_READ))
        return std::nullopt;
    std::string s(len, '\0');
    if (!guest_arena->read_bytes(buffer, s.data(), len)) return std::nullopt;
    return s;
}
void write_io_status(uint32_t iosb, uint32_t status, uint32_t information) {
    if (!iosb) return;
    (void)guest_write_u32(iosb, status);
    (void)guest_write_u32(iosb + 4, information);
}
uint64_t nt_ticks_now() {
    constexpr uint64_t epoch = 116444736000000000ull;
    const auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return epoch + uint64_t(ns / 100);
}
uint64_t monotonic_ns() {
    return uint64_t(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
}

// ---------------- VFS ----------------
struct VfsRoots {
    std::string game, save, cache;
    bool initialized = false;
};
VfsRoots vfs_roots;
std::mutex vfs_mutex;
std::vector<std::pair<std::string, std::string>> vfs_symbolic_links;
std::set<std::string> vfs_missing_logged;
std::atomic<uint64_t> vfs_open_log_count{0};

bool host_is_dir(const std::string& p) {
    struct stat st{};
    return ::stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
bool host_exists(const std::string& p, bool* is_dir = nullptr) {
    struct stat st{};
    if (::stat(p.c_str(), &st) != 0) return false;
    if (is_dir) *is_dir = S_ISDIR(st.st_mode);
    return true;
}
void host_mkdir_p(const std::string& path) {
    std::string cur;
    for (size_t i = 0; i <= path.size(); ++i) {
        if (i == path.size() || path[i] == '/') {
            if (!cur.empty() && cur != "/") ::mkdir(cur.c_str(), 0777);
            if (i < path.size()) cur += '/';
        } else cur += path[i];
    }
}
std::string host_dirname(const std::string& p) {
    const size_t slash = p.find_last_of('/');
    return slash == std::string::npos ? std::string(".") : p.substr(0, slash);
}

void vfs_init(const char* xex_path) {
    std::lock_guard lock(vfs_mutex);
    if (vfs_roots.initialized) return;
    vfs_roots.initialized = true;
    const std::string xex_dir = host_dirname(xex_path ? xex_path : ".");
    // Config opcional ao lado do XEX: f1recomp.cfg com game_dir=/save_dir=/cache_dir=
    std::map<std::string, std::string> cfg;
    if (FILE* f = std::fopen((xex_dir + "/f1recomp.cfg").c_str(), "r")) {
        char line[1024];
        while (std::fgets(line, sizeof(line), f)) {
            std::string s(line);
            const size_t eq = s.find('=');
            if (eq == std::string::npos) continue;
            std::string value = s.substr(eq + 1);
            while (!value.empty() && (value.back() == '\n' || value.back() == '\r' ||
                   value.back() == ' ' || value.back() == '\t')) value.pop_back();
            cfg[s.substr(0, eq)] = value;
        }
        std::fclose(f);
    }
    auto pick = [&](const char* env, const char* key) -> std::string {
        if (const char* e = std::getenv(env); e && *e) return e;
        auto it = cfg.find(key);
        return it != cfg.end() ? it->second : std::string{};
    };
    vfs_roots.game = pick("F1_GAME_DIR", "game_dir");
    if (vfs_roots.game.empty()) {
        // Candidatos ao lado do XEX (filesDir no aparelho): game/, "F1 2013/",
        // ou o proprio diretorio do XEX.
        for (const char* cand : {"game", "F1 2013", "f1 2013"}) {
            if (host_is_dir(xex_dir + "/" + cand)) {
                vfs_roots.game = xex_dir + "/" + cand;
                break;
            }
        }
        if (vfs_roots.game.empty()) vfs_roots.game = xex_dir;
    }
    vfs_roots.save = pick("F1_SAVE_DIR", "save_dir");
    if (vfs_roots.save.empty()) vfs_roots.save = xex_dir + "/save";
    vfs_roots.cache = pick("F1_CACHE_DIR", "cache_dir");
    if (vfs_roots.cache.empty()) vfs_roots.cache = xex_dir + "/cache";
    // rodada13: save/cache sao mounts do sistema, nao diretorios que o
    // titulo cria. Sem a raiz no host, abrir "cache:\"/ "save:\" com
    // disposition OPEN falhava OBJECT_NAME_NOT_FOUND (log r12long
    // GUEST_FILE_MISSING cache:\) mesmo com o mount logico presente.
    // game: nao criar (ausencia = arquivos do titulo nao importados).
    host_mkdir_p(vfs_roots.save);
    host_mkdir_p(vfs_roots.cache);
    std::fprintf(stderr, "GUEST_VFS_ROOT game=%s save=%s cache=%s\n",
                 vfs_roots.game.c_str(), vfs_roots.save.c_str(),
                 vfs_roots.cache.c_str());
    runner_files_dir = xex_dir;  // v197: input.state/audio.cfg ao lado do XEX
    f1_v197_start_stall_diag();
}

std::string vfs_root_for(guest_hle_pure::Mount m) {
    switch (m) {
        case guest_hle_pure::Mount::game: return vfs_roots.game;
        case guest_hle_pure::Mount::save: return vfs_roots.save;
        case guest_hle_pure::Mount::cache: return vfs_roots.cache;
        default: return {};
    }
}

struct HostPath {
    std::string path;
    bool exists = false;
    bool is_dir = false;
};
// Resolve componentes case-insensitive (o titulo pede um case, o disco tem
// outro). Componente final ausente devolve o path pretendido (p/ criar).
HostPath vfs_resolve_host(const guest_hle_pure::ResolvedPath& rp) {
    HostPath out;
    std::string cur = vfs_root_for(rp.mount);
    if (cur.empty()) return out;
    out.path = cur;
    out.exists = host_exists(cur, &out.is_dir);
    if (rp.relative.empty()) return out;
    size_t start = 0;
    while (start <= rp.relative.size()) {
        const size_t slash = rp.relative.find('/', start);
        const std::string comp = rp.relative.substr(
            start, slash == std::string::npos ? std::string::npos : slash - start);
        const bool last = slash == std::string::npos;
        std::string next = cur + "/" + comp;
        bool is_dir = false;
        if (host_exists(next, &is_dir)) {
            cur = next;
            out = {cur, true, is_dir};
        } else {
            // procura case-insensitive no diretorio atual
            std::string found;
            if (DIR* d = ::opendir(cur.c_str())) {
                const std::string want = guest_hle_pure::lower_ascii(comp);
                while (dirent* e = ::readdir(d)) {
                    if (guest_hle_pure::lower_ascii(e->d_name) == want) {
                        found = e->d_name;
                        break;
                    }
                }
                ::closedir(d);
            }
            if (!found.empty()) {
                cur = cur + "/" + found;
                out = {cur, true, host_exists(cur, &is_dir) && is_dir};
            } else {
                // monta o restante como pretendido e para
                cur = next;
                if (!last) cur += "/" + rp.relative.substr(slash + 1);
                out = {cur, false, false};
                return out;
            }
        }
        if (last) break;
        start = slash + 1;
    }
    return out;
}

void vfs_log_missing(const std::string& guest_path) {
    std::lock_guard lock(vfs_mutex);
    if (vfs_missing_logged.insert(guest_path).second)
        std::fprintf(stderr, "GUEST_FILE_MISSING %s\n", guest_path.c_str());
}

struct GuestFileObject {
    int fd = -1;
    bool is_dir = false;
    bool delete_on_close = false;
    std::string host_path;
    std::string guest_path;
    uint64_t position = 0;
    size_t dir_cursor = 0;
    std::mutex mutex;
    ~GuestFileObject() {
        if (fd >= 0) ::close(fd);
        if (delete_on_close && !host_path.empty()) ::unlink(host_path.c_str());
    }
};
std::shared_ptr<GuestFileObject> get_guest_file(uint32_t handle) {
    const uint32_t id = decode_diagnostic_handle(handle);
    return id ? diagnostic_handles.get<GuestFileObject>(id) : nullptr;
}

struct OpenResult {
    uint32_t status;
    uint32_t information;  // FILE_OPENED/CREATED/...
    std::shared_ptr<GuestFileObject> file;
};
OpenResult vfs_open(const std::string& guest_path, uint32_t desired_access,
                    uint32_t disposition, bool want_directory) {
    using namespace guest_hle_pure;
    ResolvedPath rp;
    {
        std::lock_guard lock(vfs_mutex);
        rp = resolve_guest_path(guest_path, vfs_symbolic_links);
    }
    if (!rp.valid) {
        vfs_log_missing(guest_path);
        return {kStatusObjectPathNotFound, 0, nullptr};
    }
    const HostPath hp = vfs_resolve_host(rp);
    const bool want_write = desired_access & (0x40000000u | 0x00000002u |
                                              0x00000004u | 0x00000100u);
    const bool create = disposition == 0 || disposition == 2 ||
                        disposition == 3 || disposition == 5;
    const bool must_not_exist = disposition == 2;
    const bool truncate = disposition == 0 || disposition == 4 ||
                          disposition == 5;
    if (!hp.exists && !create) {
        vfs_log_missing(guest_path);
        return {kStatusObjectNameNotFound, 0, nullptr};
    }
    if (hp.exists && must_not_exist)
        return {kStatusObjectNameCollision, 0, nullptr};
    if (hp.exists && hp.is_dir && !want_directory && disposition != 1 &&
        disposition != 3) {
        // Abrir diretorio como arquivo p/ query e comum; so bloqueia escrita.
        if (want_write) return {0xC0000022, 0, nullptr};  // ACCESS_DENIED
    }
    if (!hp.exists) {
        // save/cache: cria a arvore; game: so o pai se ja existir a raiz.
        if (rp.mount != Mount::game) host_mkdir_p(host_dirname(hp.path));
        else if (!host_is_dir(host_dirname(hp.path))) {
            vfs_log_missing(guest_path);
            return {kStatusObjectPathNotFound, 0, nullptr};
        }
    }
    int flags = want_write ? O_RDWR : O_RDONLY;
    if (!hp.exists && create) flags |= O_CREAT;
    if (truncate && hp.exists && !hp.is_dir) flags |= O_TRUNC;
    if (hp.is_dir) flags = O_RDONLY | O_DIRECTORY;
    int fd = ::open(hp.path.c_str(), flags, 0666);
    if (fd < 0 && want_write && hp.exists && !hp.is_dir) {
        // Asset somente-leitura: abre RO em vez de falhar o startup.
        fd = ::open(hp.path.c_str(), O_RDONLY);
        if (fd >= 0)
            std::fprintf(stderr, "GUEST_FILE_READONLY %s\n", guest_path.c_str());
    }
    if (fd < 0) {
        if (errno == ENOENT) vfs_log_missing(guest_path);
        std::fprintf(stderr, "GUEST_FILE_OPEN_FAILED %s errno=%d\n",
                     guest_path.c_str(), errno);
        return {errno == EACCES ? 0xC0000022u : kStatusObjectNameNotFound,
                0, nullptr};
    }
    auto file = std::make_shared<GuestFileObject>();
    file->fd = fd;
    file->is_dir = hp.is_dir;
    file->host_path = hp.path;
    file->guest_path = guest_path;
    const uint32_t information = !hp.exists ? 2 : (truncate ? 3 : 1);
    if (r22c_enabled()) r22c_opens.fetch_add(1, std::memory_order_relaxed);
    if (vfs_open_log_count.fetch_add(1) < 500)
        std::fprintf(stderr, "GUEST_FILE_OPEN %s -> %s %s\n", guest_path.c_str(),
                     hp.path.c_str(), hp.exists ? "exists" : "created");
    return {kStatusSuccess, information, file};
}

uint32_t guest_file_handle(const std::shared_ptr<GuestFileObject>& file) {
    const uint32_t id = diagnostic_handles.insert(file);
    return encode_diagnostic_handle(id);
}

// Extrai o path de OBJECT_ATTRIBUTES {root, name_desc, attributes}.
std::optional<std::string> object_attributes_path(uint32_t obj_attr,
                                                  uint32_t& root_out) {
    uint32_t root = 0, name_desc = 0;
    if (!guest_read_u32(obj_attr, root) ||
        !guest_read_u32(obj_attr + 4, name_desc))
        return std::nullopt;
    root_out = root;
    auto name = guest_read_ansi_string(name_desc);
    if (!name) return std::nullopt;
    if (root && root != 0xFFFFFFFD) {
        // Root relativo a um diretorio aberto: prefixa o path guest dele.
        if (auto dir = get_guest_file(root))
            return dir->guest_path + "\\" + *name;
        return std::nullopt;
    }
    return name;
}

uint64_t file_time_ticks(const struct stat& st, int which) {
    // which: 0 creation(mtime aprox), 1 access, 2 write, 3 change
    const timespec ts = which == 1 ? st.st_atim :
                        which == 3 ? st.st_ctim : st.st_mtim;
    return 116444736000000000ull + uint64_t(ts.tv_sec) * 10000000ull +
           uint64_t(ts.tv_nsec) / 100;
}
bool write_file_basic(uint32_t out, const struct stat& st, bool is_dir) {
    for (int i = 0; i < 4; ++i)
        if (!guest_write_u64(out + i * 8, file_time_ticks(st, i))) return false;
    return guest_write_u32(out + 32, is_dir ? 0x10 : 0x20);  // DIRECTORY/ARCHIVE
}
} // namespace

namespace {
// ---------------- pool guest (ExAllocatePool/XamAlloc) ----------------
std::mutex pool_mutex;
std::map<uint32_t, uint64_t> pool_allocations;  // addr -> bytes reservados
uint32_t pool_allocate(uint32_t size) {
    if (!active_pages4k || !size) return 0;
    const uint64_t rounded = (uint64_t(size) + 0xFFF) & ~uint64_t(0xFFF);
    const auto addr = active_pages4k->reserve(rounded, 0x1000, true);
    if (!addr || !active_pages4k->commit(*addr, rounded)) {
        if (addr) (void)active_pages4k->release(*addr);
        return 0;
    }
    std::memset(guest_arena->base() + *addr, 0, size_t(rounded));
    std::lock_guard lock(pool_mutex);
    pool_allocations[*addr] = rounded;
    return *addr;
}
bool pool_free(uint32_t addr) {
    uint64_t size = 0;
    {
        std::lock_guard lock(pool_mutex);
        auto it = pool_allocations.find(addr);
        if (it == pool_allocations.end()) return false;
        size = it->second;
        pool_allocations.erase(it);
    }
    (void)size;
    return active_pages4k && active_pages4k->release(addr);
}

// ---------------- overlapped / enumerator vazio ----------------
// XOVERLAPPED: {u32 result; u32 length; u32 context; u32 event; ...}
void complete_overlapped(uint32_t overlapped, uint32_t result) {
    if (!overlapped) return;
    (void)guest_write_u32(overlapped, result);
    uint32_t event_handle = 0;
    if (guest_read_u32(overlapped + 12, event_handle) && event_handle) {
        if (auto ev = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(
                get_waitable(event_handle))) {
            ev->set();
            wait_multi_notify(ev.get());
        }
    }
}
// Procura um overlapped plausivel entre os args (evento conhecido em +12).
void complete_overlapped_from_args(std::initializer_list<uint32_t> args,
                                   uint32_t result) {
    for (uint32_t a : args) {
        uint32_t event_handle = 0;
        if (a && guest_read_u32(a + 12, event_handle) && event_handle &&
            get_waitable(event_handle)) {
            complete_overlapped(a, result);
            return;
        }
    }
}
struct EmptyEnumerator {};
uint32_t make_empty_enumerator() {
    const uint32_t id = diagnostic_handles.insert(
        std::make_shared<EmptyEnumerator>());
    return encode_diagnostic_handle(id);
}
bool is_empty_enumerator(uint32_t handle) {
    const uint32_t id = decode_diagnostic_handle(handle);
    return id && diagnostic_handles.get<EmptyEnumerator>(id) != nullptr;
}

// ---------------- timer ----------------
struct GuestTimer : std::enable_shared_from_this<GuestTimer> {
    std::shared_ptr<f1_thread_runtime::EventObject> event =
        std::make_shared<f1_thread_runtime::EventObject>(true, false);
    std::atomic<uint64_t> generation{0};
    std::atomic<bool> cancelled{false};
    ~GuestTimer() { cancelled = true; ++generation; }
    void arm(uint64_t delay_100ns, uint32_t period_ms) {
        const uint64_t gen = ++generation;
        cancelled = false;
        auto self = shared_from_this();
        std::thread([self, this, gen, delay_100ns, period_ms] {
            uint64_t wait = delay_100ns;
            for (;;) {
                const auto deadline = std::chrono::steady_clock::now() +
                    std::chrono::nanoseconds(wait * 100);
                while (std::chrono::steady_clock::now() < deadline) {
                    if (cancelled || generation != gen) return;
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
                if (cancelled || generation != gen) return;
                event->set();
                wait_multi_notify(event.get());
                if (!period_ms) return;
                wait = uint64_t(period_ms) * 10000;
            }
        }).detach();
    }
    void cancel() { cancelled = true; ++generation; event->reset(); }
};
std::shared_ptr<GuestTimer> get_guest_timer(uint32_t handle) {
    const uint32_t id = decode_diagnostic_handle(handle);
    return id ? diagnostic_handles.get<GuestTimer>(id) : nullptr;
}

// ---------------- spinlocks ----------------
struct GuestSpinLock {
    std::mutex mutex;
    std::condition_variable cv;
    uint32_t owner = 0;
};
std::mutex spinlocks_mutex;
std::unordered_map<uint32_t, std::shared_ptr<GuestSpinLock>> spinlocks;
std::shared_ptr<GuestSpinLock> spinlock_for(uint32_t addr) {
    std::lock_guard lock(spinlocks_mutex);
    auto& slot = spinlocks[addr];
    if (!slot) slot = std::make_shared<GuestSpinLock>();
    return slot;
}
void spinlock_acquire(uint32_t addr) {
    auto lock_obj = spinlock_for(addr);
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    std::unique_lock lock(lock_obj->mutex);
    if (lock_obj->owner == tid) {
        // Spinlock nao e recursivo; re-aquisicao travaria o guest p/ sempre.
        hle_stub_once("spinlock-recursive");
        return;
    }
    lock_obj->cv.wait(lock, [&] { return lock_obj->owner == 0; });
    lock_obj->owner = tid;
}
void spinlock_release(uint32_t addr) {
    auto lock_obj = spinlock_for(addr);
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    {
        std::lock_guard lock(lock_obj->mutex);
        if (lock_obj->owner != tid) return;
        lock_obj->owner = 0;
    }
    lock_obj->cv.notify_one();
}

// ---------------- SHA contexts (host-side por endereco guest) ----------------
std::mutex sha_mutex;
std::map<uint32_t, guest_hle_pure::Sha1> sha1_ctx;
std::map<uint32_t, guest_hle_pure::Sha256> sha256_ctx;
std::map<uint32_t, guest_hle_pure::Sha512> sha512_ctx;
bool guest_span_readable(uint32_t addr, uint32_t len) {
    return guest_arena && addr && len &&
           guest_arena->is_accessible(addr, len, PROT_READ);
}

// ---------------- printf guest (args em r3..r10) ----------------
// Subconjunto: %d %i %u %x %X %o %c %s %f %e %g %% com flags/largura/
// precisao numericas e ll/l/h. Args alem dos registradores: HLE_STUB.
struct GuestVarArgs {
    PPCContext& ctx;
    int next_reg;  // indice a partir de r3
    uint32_t next_u32() {
        PPCRegister* regs[8] = {&ctx.r3, &ctx.r4, &ctx.r5, &ctx.r6,
                                &ctx.r7, &ctx.r8, &ctx.r9, &ctx.r10};
        if (next_reg >= 8) { hle_stub_once("printf-stack-args"); return 0; }
        return regs[next_reg++]->u32;
    }
    uint64_t next_u64() {  // PPC32: par de registradores (hi, lo)
        if (next_reg % 2) ++next_reg;
        const uint64_t hi = next_u32();
        return (hi << 32) | next_u32();
    }
    double next_double() {
        // Xenon varargs: double vai nos registradores inteiros (par) e f1..
        const uint64_t bits = next_u64();
        double d;
        std::memcpy(&d, &bits, 8);
        return d;
    }
};
std::string guest_format(const std::string& fmt, GuestVarArgs& args) {
    std::string out;
    for (size_t i = 0; i < fmt.size(); ++i) {
        if (fmt[i] != '%') { out += fmt[i]; continue; }
        size_t j = i + 1;
        if (j < fmt.size() && fmt[j] == '%') { out += '%'; i = j; continue; }
        std::string spec = "%";
        while (j < fmt.size() && std::strchr("-+ #0", fmt[j])) spec += fmt[j++];
        if (j < fmt.size() && fmt[j] == '*') { spec += std::to_string(int32_t(args.next_u32())); ++j; }
        while (j < fmt.size() && std::isdigit((unsigned char)fmt[j])) spec += fmt[j++];
        if (j < fmt.size() && fmt[j] == '.') {
            spec += fmt[j++];
            if (j < fmt.size() && fmt[j] == '*') { spec += std::to_string(int32_t(args.next_u32())); ++j; }
            while (j < fmt.size() && std::isdigit((unsigned char)fmt[j])) spec += fmt[j++];
        }
        int length = 0;  // 0=int 1=long 2=llong
        while (j < fmt.size() && (fmt[j] == 'l' || fmt[j] == 'h' || fmt[j] == 'z')) {
            if (fmt[j] == 'l') ++length;
            ++j;
        }
        if (j >= fmt.size()) break;
        const char conv = fmt[j];
        i = j;
        char buf[512];
        auto emit = [&](const std::string& host_spec, auto value) {
            std::snprintf(buf, sizeof(buf), host_spec.c_str(), value);
            out += buf;
        };
        switch (conv) {
            case 'd': case 'i':
                if (length >= 2) emit(spec + "lld", (long long)args.next_u64());
                else emit(spec + "d", int32_t(args.next_u32()));
                break;
            case 'u': case 'x': case 'X': case 'o':
                if (length >= 2) emit(spec + "ll" + conv, (unsigned long long)args.next_u64());
                else emit(spec + conv, args.next_u32());
                break;
            case 'c': emit(spec + "c", int(args.next_u32() & 0xFF)); break;
            case 's': {
                auto s = guest_read_cstr(args.next_u32(), 4096);
                emit(spec + "s", s ? s->c_str() : "(null)");
                break;
            }
            case 'f': case 'e': case 'E': case 'g': case 'G':
                emit(spec + conv, args.next_double());
                break;
            case 'p': emit(spec + "x", args.next_u32()); break;
            default:
                hle_stub_once("printf-conversion");
                out += '%'; out += conv;
                break;
        }
    }
    return out;
}
} // namespace

// The XEX contains this exact two-instruction indirect-call target outside the
// generated function map: li r3,0; blr. Preserve its decoded return semantics.
static PPC_FUNC(f1_guest_82c5ce38) {
    ctx.r3.u64 = 0;
}

// 0x82C5CEF0 selects table index 5; that entry reaches 0x82C5CF08,
// whose decoded body returns 0x2D0.
static PPC_FUNC(f1_guest_82c5cef0) {
    ctx.r3.u64 = 0x2D0;
}

static PPC_FUNC(f1_xam_unimplemented_export) {
    // v194: stub nomeado retornando sucesso vazio; antes _Exit(78).
    hle_stub_once("f1_xam_unimplemented_export");
    std::fprintf(stderr, "HLE_STUB f1_xam_unimplemented_export lr=0x%08llx -> 0\n",
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

static PPC_FUNC(f1_xam_party_get_user_list) {
    // v194: stub nomeado retornando sucesso vazio; antes _Exit(78).
    hle_stub_once("f1_xam_party_get_user_list");
    std::fprintf(stderr, "HLE_STUB f1_xam_party_get_user_list lr=0x%08llx -> 0\n",
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

static PPC_FUNC(f1_xam_party_set_custom_data) {
    // v194: stub nomeado retornando sucesso vazio; antes _Exit(78).
    hle_stub_once("f1_xam_party_set_custom_data");
    std::fprintf(stderr, "HLE_STUB f1_xam_party_set_custom_data lr=0x%08llx -> 0\n",
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

static PPC_FUNC(f1_xam_party_send_game_invites) {
    // v194: stub nomeado retornando sucesso vazio; antes _Exit(78).
    hle_stub_once("f1_xam_party_send_game_invites");
    std::fprintf(stderr, "HLE_STUB f1_xam_party_send_game_invites lr=0x%08llx -> 0\n",
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

void __imp__KeGetCurrentProcessType(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Xenia initializes title processes as X_PROCTYPE_USER (1).
    ctx.r3.u64 = 1;
}

void __imp__XGetAVPack(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Xenia's documented stub selects VGA (6), one of the game's accepted AV packs.
    ctx.r3.u64 = 6;
}

void __imp__XexCheckExecutablePrivilege(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t privilege = ctx.r3.u32;
    if (privilege >= 32) {
        std::fprintf(stderr, "Out-of-range XEX privilege index: %u\n", privilege);
        std::exit(78);
    }
    uint32_t system_flags = 0;
    const uint32_t count = guest_module::be32(header_bytes.data() + 20);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t offset = 24 + 8 * i;
        if (guest_module::be32(header_bytes.data() + offset) == 0x00030000) {
            system_flags = guest_module::be32(header_bytes.data() + offset + 4);
            break;
        }
    }
    ctx.r3.u64 = (system_flags >> privilege) & 1;
}

static bool current_guest_kthread(PPCContext& ctx, uint32_t& address,
                                 uint32_t& apc_disable_count) {
    const uint32_t pcr = ctx.r13.u32;
    if (!guest_arena || pcr > UINT32_MAX - 0x103 ||
        !guest_arena->is_accessible(pcr + 0x100, 4, PROT_READ)) return false;
    if (!guest_arena->read_be32(pcr + 0x100, address) ||
        address > UINT32_MAX - 0xB3 ||
        !guest_arena->is_accessible(address + 0xB0, 4, PROT_READ | PROT_WRITE))
        return false;
    return guest_arena->read_be32(address + 0xB0, apc_disable_count);
}

void __imp__KeEnterCriticalRegion(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    uint32_t thread = 0, depth = 0;
    if (!current_guest_kthread(ctx, thread, depth) ||
        !guest_arena->write_be32(thread + 0xB0, depth - 1u)) {
        std::fputs("KeEnterCriticalRegion has no valid current KTHREAD\n", stderr);
        _Exit(78);
    }
}

void __imp__KeLeaveCriticalRegion(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    uint32_t thread = 0, depth = 0;
    if (!current_guest_kthread(ctx, thread, depth) ||
        !guest_arena->write_be32(thread + 0xB0, depth + 1u)) {
        std::fputs("KeLeaveCriticalRegion has no valid current KTHREAD\n", stderr);
        _Exit(78);
    }
}

// Xenia's xboxkrnl_video.cc marks both EDRAM retrain exports as stubs.
// Their defined stub result is zero; this means no retraining work is
// provided, and the caller branches to its non-retrain path.
void __imp__VdRetrainEDRAMWorker(PPCContext& ctx, uint8_t*) {
    ctx.r3.u32 = 0;
}

void __imp__VdRetrainEDRAM(PPCContext& ctx, uint8_t*) {
    ctx.r3.u32 = 0;
}

// The Xbox HSIO training block is not present in the Android host. Xenia's
// compatibility export reports this legacy training predicate as satisfied;
// this does not assert that Xbox HSIO training ran or that graphics is ready.
void __imp__VdIsHSIOTrainingSucceeded(PPCContext& ctx, uint8_t*) {
    ctx.r3.u32 = 1;
}

void __imp__RtlInitAnsiString(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t destination = ctx.r3.u32;
    const uint32_t source = ctx.r4.u32;
    if (!guest_arena || !destination ||
        !guest_arena->is_accessible(destination, 8, PROT_WRITE)) {
        std::fprintf(stderr, "RtlInitAnsiString invalid destination=0x%08x source=0x%08x\n",
                     destination, source);
        _Exit(78);
    }

    size_t source_length = 0;
    if (source && !guest_arena->c_string_length(source, 0xFFFF, source_length)) {
        std::fprintf(stderr, "RtlInitAnsiString source is not readable: 0x%08x\n", source);
        _Exit(78);
    }
    const uint16_t length = uint16_t(std::min<size_t>(source_length, 0xFFFE));
    const uint16_t maximum_length = source ? uint16_t(length + 1) : 0;
    const uint8_t descriptor[8] = {
        uint8_t(length >> 8), uint8_t(length),
        uint8_t(maximum_length >> 8), uint8_t(maximum_length),
        uint8_t(source >> 24), uint8_t(source >> 16),
        uint8_t(source >> 8), uint8_t(source)};
    if (!guest_arena->write_bytes(destination, descriptor, sizeof(descriptor))) {
        std::fprintf(stderr, "RtlInitAnsiString failed writing descriptor=0x%08x\n",
                     destination);
        _Exit(78);
    }
    if (F1_LOG_DUE("hle_create", 10, 1000))
    std::fprintf(stderr, "RtlInitAnsiString dst=0x%08x src=0x%08x length=%u max=%u\n",
                 destination, source, unsigned(length), unsigned(maximum_length));
}

void __imp__NtQueryFullAttributesFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    constexpr uint32_t kDosDevicesRoot = 0xFFFFFFFD;
    constexpr uint32_t kStatusInvalidParameter = 0xC000000D;
    constexpr uint32_t kStatusObjectNameInvalid = 0xC0000033;
    constexpr uint32_t kStatusNoSuchFile = 0xC000000F;
    const uint32_t object_attributes = ctx.r3.u32;
    const uint32_t file_information = ctx.r4.u32;
    uint32_t root_directory = 0, name_descriptor = 0, attributes = 0;
    if (!guest_arena || !object_attributes ||
        !guest_arena->is_accessible(object_attributes, 12, PROT_READ) ||
        !guest_arena->read_be32(object_attributes, root_directory) ||
        !guest_arena->read_be32(object_attributes + 4, name_descriptor) ||
        !guest_arena->read_be32(object_attributes + 8, attributes) || !name_descriptor) {
        ctx.r3.u32 = kStatusInvalidParameter;
        std::fprintf(stderr, "NtQueryFullAttributesFile invalid OBJECT_ATTRIBUTES=0x%08x\n",
                     object_attributes);
        return;
    }
    (void)attributes;
    if (root_directory != 0 && root_directory != kDosDevicesRoot) {
        ctx.r3.u32 = 0xC0000008; // STATUS_INVALID_HANDLE
        std::fprintf(stderr, "NtQueryFullAttributesFile unsupported root handle=0x%08x\n",
                     root_directory);
        return;
    }

    uint32_t lengths = 0, path_address = 0;
    if (!guest_arena->read_be32(name_descriptor, lengths) ||
        !guest_arena->read_be32(name_descriptor + 4, path_address)) {
        ctx.r3.u32 = kStatusInvalidParameter;
        return;
    }
    const uint16_t path_length = uint16_t(lengths >> 16);
    const uint16_t path_maximum = uint16_t(lengths);
    if (path_length > path_maximum || (path_length && !path_address) ||
        (path_length && !guest_arena->is_accessible(path_address, path_length, PROT_READ))) {
        ctx.r3.u32 = kStatusInvalidParameter;
        std::fprintf(stderr, "NtQueryFullAttributesFile invalid ANSI_STRING len=%u max=%u buffer=0x%08x\n",
                     unsigned(path_length), unsigned(path_maximum), path_address);
        return;
    }
    std::string path(path_length, '\0');
    if (path_length && !guest_arena->read_bytes(path_address, path.data(), path_length)) {
        ctx.r3.u32 = kStatusInvalidParameter;
        return;
    }
    const bool valid_ascii_path = std::all_of(path.begin(), path.end(), [](unsigned char c) {
        return c > 31 && c < 127 && c != '"' && c != '+' && c != ',' &&
               c != ';' && c != '<' && c != '=' && c != '>' && c != '|';
    });
    if (!valid_ascii_path) {
        ctx.r3.u32 = kStatusObjectNameInvalid;
        std::fprintf(stderr, "NtQueryFullAttributesFile invalid path bytes\n");
        return;
    }

    // v194: VFS real. ShaderDumpxe: continua miss nomeado (device de
    // debug, nao e conteudo do jogo); game:/d:/cache:/save: resolvem.
    std::string full_path = path;
    if (root_directory && root_directory != kDosDevicesRoot) {
        ctx.r3.u32 = 0xC0000008;
        return;
    }
    auto rp = guest_hle_pure::resolve_guest_path(full_path, vfs_symbolic_links);
    if (!rp.valid) {
        vfs_log_missing(full_path);
        ctx.r3.u32 = kStatusNoSuchFile;
        return;
    }
    const HostPath hp = vfs_resolve_host(rp);
    if (!hp.exists) {
        vfs_log_missing(full_path);
        ctx.r3.u32 = kStatusNoSuchFile;
        return;
    }
    if (file_information &&
        guest_arena->is_accessible(file_information, 56, PROT_WRITE)) {
        struct stat st{};
        ::stat(hp.path.c_str(), &st);
        write_file_basic(file_information, st, hp.is_dir);
        const uint64_t eof = hp.is_dir ? 0 : uint64_t(st.st_size);
        guest_write_u64(file_information + 40, (eof + 0xFFF) & ~uint64_t(0xFFF));
        guest_write_u64(file_information + 48, eof);
    }
    ctx.r3.u32 = kStatusSuccess;
}

// The XEX hash routine uses a byte table to branch into instruction
// boundaries of sub_82EBDD1C. Preserve those guest PCs and execute the
// original generated suffix from the selected instruction onward.
static PPC_FUNC(f1_guest_hash_tail) {
    switch (ctx.ctr.u32) {
    case 0x82EBDD90: goto guest_tail_82ebdd90;
    case 0x82EBDD84: goto guest_tail_82ebdd84;
    case 0x82EBDD78: goto guest_tail_82ebdd78;
    case 0x82EBDD6C: goto guest_tail_82ebdd6c;
    case 0x82EBDD64: goto guest_tail_82ebdd64;
    case 0x82EBDD58: goto guest_tail_82ebdd58;
    case 0x82EBDD4C: goto guest_tail_82ebdd4c;
    case 0x82EBDD40: goto guest_tail_82ebdd40;
    case 0x82EBDD34: goto guest_tail_82ebdd34;
    case 0x82EBDD28: goto guest_tail_82ebdd28;
    case 0x82EBDD1C: goto guest_tail_82ebdd1c;
    default:
        std::fprintf(stderr, "Unexpected hash tail target=0x%08x\n", ctx.ctr.u32);
        _Exit(78);
    }
guest_tail_82ebdd1c:
	// lbz r8,10(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 10);
	// rotlwi r8,r8,24
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 24);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
guest_tail_82ebdd28:
	// lbz r8,9(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 9);
	// rotlwi r8,r8,16
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 16);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
guest_tail_82ebdd34:
	// lbz r8,8(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 8);
	// rotlwi r8,r8,8
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 8);
	// add r10,r8,r10
	ctx.r10.u64 = ctx.r8.u64 + ctx.r10.u64;
guest_tail_82ebdd40:
	// lbz r8,7(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 7);
	// rotlwi r8,r8,24
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 24);
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
guest_tail_82ebdd4c:
	// lbz r8,6(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 6);
	// rotlwi r8,r8,16
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 16);
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
guest_tail_82ebdd58:
	// lbz r8,5(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 5);
	// rotlwi r8,r8,8
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 8);
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
guest_tail_82ebdd64:
	// lbz r8,4(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 4);
	// add r9,r8,r9
	ctx.r9.u64 = ctx.r8.u64 + ctx.r9.u64;
guest_tail_82ebdd6c:
	// lbz r8,3(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 3);
	// rotlwi r8,r8,24
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 24);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
guest_tail_82ebdd78:
	// lbz r8,2(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 2);
	// rotlwi r8,r8,16
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 16);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
guest_tail_82ebdd84:
	// lbz r8,1(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 1);
	// rotlwi r8,r8,8
	ctx.r8.u64 = __builtin_rotateleft32(ctx.r8.u32, 8);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
guest_tail_82ebdd90:
	// lbz r8,0(r3)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r3.u32 + 0);
	// add r11,r8,r11
	ctx.r11.u64 = ctx.r8.u64 + ctx.r11.u64;
	// subf r11,r10,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r10.s64;
	// rlwinm r8,r10,19,13,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 19) & 0x7FFFF;
	// subf r11,r9,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r9.s64;
	// subf r9,r10,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r10.s64;
	// xor r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r8.u64;
	// subf r9,r11,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r11.s64;
	// rlwinm r8,r11,8,0,23
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 8) & 0xFFFFFF00;
	// xor r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 ^ ctx.r8.u64;
	// subf r10,r9,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r9.s64;
	// rlwinm r8,r9,19,13,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 19) & 0x7FFFF;
	// subf r10,r11,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r11.s64;
	// xor r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 ^ ctx.r8.u64;
	// subf r11,r10,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r10.s64;
	// rlwinm r8,r10,20,12,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 20) & 0xFFFFF;
	// subf r11,r9,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r9.s64;
	// subf r9,r10,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r10.s64;
	// xor r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r8.u64;
	// subf r9,r11,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r11.s64;
	// rlwinm r8,r11,16,0,15
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 16) & 0xFFFF0000;
	// xor r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 ^ ctx.r8.u64;
	// subf r10,r9,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r9.s64;
	// rlwinm r8,r9,27,5,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 27) & 0x7FFFFFF;
	// subf r10,r11,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r11.s64;
	// xor r10,r10,r8
	ctx.r10.u64 = ctx.r10.u64 ^ ctx.r8.u64;
	// subf r11,r10,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r10.s64;
	// rlwinm r8,r10,29,3,31
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 29) & 0x1FFFFFFF;
	// subf r11,r9,r11
	ctx.r11.s64 = ctx.r11.s64 - ctx.r9.s64;
	// subf r9,r10,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r10.s64;
	// xor r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 ^ ctx.r8.u64;
	// subf r9,r11,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r11.s64;
	// rlwinm r8,r11,10,0,21
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 10) & 0xFFFFFC00;
	// xor r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 ^ ctx.r8.u64;
	// subf r10,r9,r10
	ctx.r10.s64 = ctx.r10.s64 - ctx.r9.s64;
	// rlwinm r9,r9,17,15,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 17) & 0x1FFFF;
	// subf r11,r11,r10
	ctx.r11.s64 = ctx.r10.s64 - ctx.r11.s64;
	// xor r3,r11,r9
	ctx.r3.u64 = ctx.r11.u64 ^ ctx.r9.u64;
	// blr 
	return;
}

void __imp__KeEnableFpuExceptions(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t enabled = ctx.r3.u32;
    if (enabled) {
        // v194: sem dispatch de excecao FP; mantem traps desligados e
        // continua (antes _Exit(78)).
        hle_stub_once("KeEnableFpuExceptions-enabled");
        std::fprintf(stderr, "HLE_STUB KeEnableFpuExceptions(enabled=1) lr=0x%08llx\n",
                     static_cast<unsigned long long>(ctx.lr));
    }
    // ARM64 FPCR.{IOE,DZE,OFE,UFE,IXE,IDE} are per-host-thread trap enables.
    // The observed title call passes false, so clear these bits and preserve
    // the rest of the thread's rounding/flush configuration.
    constexpr uint32_t kFpcrTrapEnableMask = (0x1Fu << 8) | (1u << 15);
    uint32_t fpcr = ctx.fpscr.getcsr() & ~kFpcrTrapEnableMask;
#if defined(__x86_64__)
    // r46b frente B (host VM): MXCSR mask bits sao 7-12, nao 8-12/15 do
    // FPCR; csr guest zerado + storeFromGuest desmascarava tudo e cada
    // FP div0/overflow virava SIGFPE (216k/90s, 3,7% CPU steady).
    // Mascara em csr p/ storeFromGuest/enableFlush preservarem.
    // Rollback: F1_R46B_FPE_MASK=0. ARM64 inalterado.
    static const bool r46b_fpe_mask = [] {
        const char* e = std::getenv("F1_R46B_FPE_MASK");
        return !e || std::strcmp(e, "0") != 0;
    }();
    if (r46b_fpe_mask) fpcr |= 0x1f80u;
#endif
    ctx.fpscr.csr = fpcr;
    ctx.fpscr.setcsr(fpcr);
    if (F1_LOG_DUE("hle_fpu", 3, 1000))
    std::fprintf(stderr, "KeEnableFpuExceptions enabled=0 guest lr=0x%08llx\n",
                 static_cast<unsigned long long>(ctx.lr));
}

void __imp__RtlInitializeCriticalSection(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (!guest_arena || address > UINT32_MAX - 28 ||
        !guest_arena->is_accessible(address, 28, PROT_WRITE)) {
        std::fprintf(stderr, "Invalid RtlInitializeCriticalSection address: 0x%08x\n", address);
        std::exit(78);
    }
    // Xbox RTL_CRITICAL_SECTION is 28 bytes. Match Xenia's observed fields;
    // preserve the preinitialized dispatch size and wait-list links.
    guest_arena->base()[address] = 1; // synchronization event type
    guest_arena->base()[address + 1] = 0; // spin count / 256
    if (!guest_arena->write_be32(address + 4, 0) ||
        !guest_arena->write_be32(address + 16, UINT32_MAX) ||
        !guest_arena->write_be32(address + 20, 0) ||
        !guest_arena->write_be32(address + 24, 0)) {
        std::fprintf(stderr, "Could not initialize guest critical section at 0x%08x\n", address);
        std::exit(78);
    }
    {
        std::lock_guard lock(guest_critical_sections_mutex);
        guest_critical_sections[address] = std::make_shared<GuestCriticalSection>();
    }
    bump_cs_epoch(); // r55: invalida cache TLS de CS
}

void __imp__RtlInitializeCriticalSectionAndSpinCount(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (!guest_arena || address % alignof(uint32_t) || address > UINT32_MAX - 28 ||
        !guest_arena->is_accessible(address, 28, PROT_WRITE)) {
        std::fprintf(stderr,
            "Invalid RtlInitializeCriticalSectionAndSpinCount address: 0x%08x\n", address);
        std::exit(78);
    }
    const uint64_t rounded = (uint64_t(ctx.r4.u32) + 255) >> 8;
    const uint8_t spin_count_div_256 = uint8_t(std::min<uint64_t>(rounded, 255));
    guest_arena->base()[address] = 1;
    guest_arena->base()[address + 1] = spin_count_div_256;
    if (!guest_arena->write_be32(address + 4, 0) ||
        !guest_arena->write_be32(address + 16, UINT32_MAX) ||
        !guest_arena->write_be32(address + 20, 0) ||
        !guest_arena->write_be32(address + 24, 0)) {
        std::fprintf(stderr,
            "Could not initialize guest critical section at 0x%08x\n", address);
        std::exit(78);
    }
    {
        std::lock_guard lock(guest_critical_sections_mutex);
        guest_critical_sections[address] = std::make_shared<GuestCriticalSection>();
    }
    bump_cs_epoch(); // r55: invalida cache TLS de CS
    ctx.r3.u64 = 0; // STATUS_SUCCESS
}

// Callback de sincronizacao dos campos guest da CS; roda sob o mutex
// da secao (ver GuestCriticalSection).
static auto sync_cs_fields(uint32_t address) {
    return [address](uint32_t lock_count, uint32_t recursion,
                     uint32_t owner) {
        if (r58_hle_fast_on()) {
            r58_direct_write_be32(address + 16, lock_count);
            r58_direct_write_be32(address + 20, recursion);
            r58_direct_write_be32(address + 24, owner);
            return;
        }
        (void)guest_arena->write_be32(address + 16, lock_count);
        (void)guest_arena->write_be32(address + 20, recursion);
        (void)guest_arena->write_be32(address + 24, owner);
    };
}
static bool valid_critical_section(uint32_t address) {
    return guest_arena && address % alignof(uint32_t) == 0 &&
        address <= UINT32_MAX - 28 &&
        guest_arena->is_accessible(address, 28, PROT_READ | PROT_WRITE);
}

void __imp__RtlEnterCriticalSection(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    auto section = find_critical_section(address);
    // r55: secao no mapa => endereco ja validado no init; revalidar
    // (is_accessible) a cada enter/leave e custo puro. Rollback
    // F1_R55_CS_FAST=0 mantem a validacao legada.
    if (!section ||
        (!r55_cs_fast_on() && !valid_critical_section(address))) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    const uint32_t id = f1_thread_runtime::GuestThread::current_thread_id();
    {
        // rodada10 diag: quem entra em qual CS (spin/deadlock)
        static std::atomic<uint64_t> cs_log{0};
        const uint64_t n = cs_log.fetch_add(1, std::memory_order_relaxed);
        if (n && (f1log::verbose() ? n % 200000 == 0
                                    : n % 2000000 == 0)) {
            uint32_t owner = 0, recursion = 0, lock_count = 0;
            section->state(owner, recursion, lock_count);
            std::fprintf(stderr,
                         "CS_ENTER_SAMPLE n=%llu addr=0x%08x tid=%u "
                         "owner=%u recursion=%u lr=0x%08llx\n",
                         static_cast<unsigned long long>(n), address, id,
                         owner, recursion,
                         static_cast<unsigned long long>(ctx.lr));
            if (address > 136 && guest_arena->is_accessible(
                    address - 136, 160, PROT_READ)) {
                const uint32_t obj = address - 136;
                for (uint32_t off = 0; off < 160; off += 16) {
                    uint32_t w[4]{};
                    for (int i = 0; i < 4; ++i)
                        guest_arena->read_be32(obj + off + i * 4, w[i]);
                    std::fprintf(stderr,
                                 "CS_OBJ obj=0x%08x +%u [%08x %08x %08x %08x]\n",
                                 obj, off, w[0], w[1], w[2], w[3]);
                }
            }
        }
    }
    if (diag_wait_enabled()) {
        uint32_t pre_owner = 0, pre_recursion = 0, pre_lock = 0;
        section->state(pre_owner, pre_recursion, pre_lock);
        if (pre_owner && pre_owner != id)
            std::fprintf(stderr,
                         "DIAG_WAIT cs_wait addr=0x%08x tid=%u owner_tid=%u "
                         "recursion=%u lr=0x%08llx\n",
                         address, id, pre_owner, pre_recursion,
                         static_cast<unsigned long long>(ctx.lr));
    }
    {
        R24aWaitGuard r24a_wait(5, ctx.lr, &address, 1, false);
        section->enter(id, sync_cs_fields(address));
    }
    ctx.r3.u64 = 0;
}

void __imp__RtlLeaveCriticalSection(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    auto section = find_critical_section(address);
    // r55: secao no mapa => endereco ja validado no init; revalidar
    // (is_accessible) a cada enter/leave e custo puro. Rollback
    // F1_R55_CS_FAST=0 mantem a validacao legada.
    if (!section ||
        (!r55_cs_fast_on() && !valid_critical_section(address))) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (!section->leave(
            f1_thread_runtime::GuestThread::current_thread_id(),
            sync_cs_fields(address))) {
        ctx.r3.u64 = 0xC0000046; // STATUS_MUTANT_NOT_OWNED
        return;
    }
    ctx.r3.u64 = 0;
}

void __imp__XexLoadImage(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t name_address = ctx.r3.u32;
    const uint32_t handle_out = ctx.r6.u32;
    char name[32]{};
    size_t length = 0;
    while (length < sizeof(name) - 1 && name_address <= UINT32_MAX - length &&
           guest_arena->is_accessible(name_address + uint32_t(length), 1, PROT_READ)) {
        name[length] = char(guest_arena->base()[name_address + length]);
        if (!name[length++]) break;
    }
    if (!length || name[length - 1] != '\0' || std::strcmp(name, "xam.xex") != 0 ||
        handle_out % alignof(uint32_t) || handle_out > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(handle_out, 4, PROT_WRITE)) {
        std::fprintf(stderr,
            "Unsupported XexLoadImage: name-address=0x%08x name=%s flags=0x%08x min-version=%u\n",
            name_address, length ? name : "<unreadable>", ctx.r4.u32, ctx.r5.u32);
        if (handle_out <= UINT32_MAX - 3 && handle_out % alignof(uint32_t) == 0 &&
            guest_arena->is_accessible(handle_out, 4, PROT_WRITE))
            (void)guest_arena->write_be32(handle_out, 0);
        ctx.r3.u64 = 0xC000000F; // STATUS_NO_SUCH_FILE / unsupported module
        return;
    }
    (void)guest_arena->write_be32(handle_out, diagnostic_xam_module);
    std::fprintf(stderr,
        "XexLoadImage resolved preloaded xam.xex flags=0x%08x min-version=%u -> 0x%08x\n",
        ctx.r4.u32, ctx.r5.u32, diagnostic_xam_module);
    ctx.r3.u64 = 0;
}

void __imp__XexGetModuleHandle(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t name_address = ctx.r3.u32;
    const uint32_t output = ctx.r4.u32;
    if (output % alignof(uint32_t) || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t module = 0;
    char name[64]{};
    size_t length = 0;
    if (!name_address) {
        module = guest_module::module; // The running XEX module.
        std::strcpy(name, "<executable>");
    } else {
        while (length < sizeof(name) - 1 && name_address <= UINT32_MAX - length &&
               guest_arena->is_accessible(name_address + uint32_t(length), 1, PROT_READ)) {
            name[length] = char(guest_arena->base()[name_address + length]);
            if (!name[length++]) break;
        }
        if (length && name[length - 1] == '\0' && std::strcmp(name, "xam.xex") == 0)
            module = diagnostic_xam_module;
        else if (length && name[length - 1] == '\0' &&
                 std::strcmp(name, "xboxkrnl.exe") == 0)
            module = diagnostic_xam_module + 0x1000;  // v194: krnl conhecido
    }
    if (!guest_arena->write_be32(output, module)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (!module) {
        std::fprintf(stderr, "XexGetModuleHandle not found name=%s address=0x%08x\n",
            length ? name : "<unreadable>", name_address);
        ctx.r3.u64 = 1168; // X_ERROR_NOT_FOUND; no module handle was fabricated.
        return;
    }
    if (F1_LOG_DUE("hle_create", 10, 1000))
    std::fprintf(stderr, "XexGetModuleHandle name=%s -> 0x%08x\n", name, module);
    ctx.r3.u64 = 0;
}

void __imp__XexGetProcedureAddress(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t module = ctx.r3.u32;
    const uint32_t ordinal = ctx.r4.u32;
    const uint32_t output = ctx.r5.u32;
    if (output % alignof(uint32_t) || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        std::fprintf(stderr,
            "Invalid XexGetProcedureAddress output pointer: module=0x%08x ordinal=0x%08x out=0x%08x\n",
            module, ordinal, output);
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    // Clear the output before any lookup failure. Callers must still check the
    // returned error status; an unresolved export never leaves a stale target.
    (void)guest_arena->write_be32(output, 0);
    if (module != diagnostic_xam_module &&
        module != diagnostic_xam_module + 0x1000) {
        std::fprintf(stderr,
            "HLE_STUB XexGetProcedureAddress module=0x%08x ordinal=0x%08x -> trap\n",
            module, ordinal);
        (void)guest_arena->write_be32(output, xam_unimplemented_export);
        ctx.r3.u64 = 0;
        return;
    }
    uint32_t target = 0;
    if (ordinal == 0xAFF) target = xam_party_get_user_list;
    else if (ordinal == 0xB00) target = xam_party_send_game_invites;
    else if (ordinal == 0xB0B) target = xam_party_set_custom_data;
    if (!target) target = xam_unimplemented_export;
    (void)guest_arena->write_be32(output, target);
    if (F1_LOG_DUE("hle_create", 10, 1000))
    std::fprintf(stderr, "XexGetProcedureAddress xam ordinal=0x%08x -> %s0x%08x\n",
        ordinal, target == xam_unimplemented_export ? "unimplemented trap " : "", target);
    ctx.r3.u64 = 0;
}

void __imp__XexUnloadImage(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (ctx.r3.u32 != diagnostic_xam_module) {
        ctx.r3.u64 = 0xC0000008;
        return;
    }
    // Xenia does not unload kernel modules through XexUnloadImage.
    ctx.r3.u64 = 0;
}

void __imp__ObReferenceObjectByHandle(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle = ctx.r3.u32;
    const uint32_t expected_type = ctx.r4.u32;
    const uint32_t output = ctx.r5.u32;
    if (!ex_thread_object_type_address ||
        expected_type != ex_thread_object_type_address) {
        ctx.r3.u64 = 0xC0000024; // STATUS_OBJECT_TYPE_MISMATCH
        return;
    }
    if (!output || output % 4 || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::shared_ptr<f1_thread_runtime::GuestThread> object;
    const bool current_thread_pseudo_handle = handle == 0xFFFFFFFEu;
    if (current_thread_pseudo_handle) {
        // NT's current-thread pseudo-handle resolves in the calling guest
        // thread's context; it is not an entry in the ordinary handle table.
        auto* current = f1_thread_runtime::GuestThread::current();
        if (current) {
            std::lock_guard lock(guest_threads_mutex);
            for (auto it = guest_threads.begin(); it != guest_threads.end();) {
                if (auto candidate = it->lock()) {
                    if (candidate.get() == current) {
                        object = std::move(candidate);
                        break;
                    }
                    ++it;
                } else {
                    it = guest_threads.erase(it);
                }
            }
        }
    } else {
        object = std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(
            get_waitable(handle));
    }
    if (!object) {
        const uint32_t status = decode_diagnostic_handle(handle) ?
            0xC0000024u : 0xC0000008u;
        std::fprintf(stderr,
            "ObReferenceObjectByHandle failed handle=0x%08x type=0x%08x tid=%u status=0x%08x\n",
            handle, expected_type, f1_thread_runtime::GuestThread::current_thread_id(),
            status);
        ctx.r3.u64 = status;
        return;
    }
    const auto page = active_pages4k ? active_pages4k->reserve(0x1000, 0x1000) : std::nullopt;
    if (!page || !active_pages4k->commit(*page, 0x1000)) {
        if (page) (void)active_pages4k->release(*page);
        ctx.r3.u64 = 0xC0000017;
        return;
    }
    // A guest-addressable proxy is the object identity; the handle table keeps
    // the real thread object alive for this explicit object reference.
    if (!guest_arena->write_be32(*page, 0x4F424A52) ||
        !guest_arena->write_be32(*page + 4, 0x1B) ||
        !guest_arena->write_be32(*page + 8, handle)) {
        (void)active_pages4k->release(*page);
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    {
        std::lock_guard lock(guest_object_references_mutex);
        if (!guest_object_references.emplace(*page,
                GuestObjectReference{std::move(object), *page}).second) {
            (void)active_pages4k->release(*page);
            ctx.r3.u64 = 0xC000009A;
            return;
        }
    }
    if (!guest_arena->write_be32(output, *page)) {
        std::lock_guard lock(guest_object_references_mutex);
        guest_object_references.erase(*page);
        (void)active_pages4k->release(*page);
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (F1_LOG_DUE("hle_obref", 5, 1000))
    std::fprintf(stderr,
        "ObReferenceObjectByHandle handle=0x%08x type=0x%08x tid=%u%s -> object=0x%08x\n",
        handle, expected_type, f1_thread_runtime::GuestThread::current_thread_id(),
        current_thread_pseudo_handle ? " current-thread-pseudo" : "", *page);
    ctx.r3.u64 = 0;
}

static std::shared_ptr<f1_thread_runtime::GuestThread> get_referenced_guest_thread(
        uint32_t address) {
    std::lock_guard lock(guest_object_references_mutex);
    const auto it = guest_object_references.find(address);
    return it == guest_object_references.end() ? nullptr :
        std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(it->second.object);
}

void __imp__KeSetBasePriorityThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto thread = get_referenced_guest_thread(ctx.r3.u32);
    if (!thread) { ctx.r3.u64 = 0xFFFFFFFFu; return; }
    const int32_t previous = thread->set_base_priority(ctx.r4.s32);
    ctx.r3.s64 = previous;
}

void __imp__KeQueryBasePriorityThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto thread = get_referenced_guest_thread(ctx.r3.u32);
    if (!thread) { ctx.r3.u64 = 0xFFFFFFFFu; return; }
    ctx.r3.s64 = thread->base_priority();
}

void __imp__KeSetAffinityThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto thread = get_referenced_guest_thread(ctx.r3.u32);
    const uint32_t mask = ctx.r4.u32;
    const uint32_t previous_address = ctx.r5.u32;
    if (!thread) { ctx.r3.u64 = 0xC0000008; return; }
    if (previous_address &&
        (previous_address % 4 || previous_address > UINT32_MAX - 3 ||
         !guest_arena->is_accessible(previous_address, 4, PROT_WRITE))) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t previous = 0;
    if (!thread->set_affinity(mask, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (previous_address && !guest_arena->write_be32(previous_address, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (F1_LOG_DUE("hle_affinity", 5, 1000))
    std::fprintf(stderr,
        "KeSetAffinityThread object=0x%08x mask=0x%08x previous=0x%08x guest-cpu=%u\n",
        ctx.r3.u32, mask, previous, thread->current_cpu());
    ctx.r3.u64 = 0;
}

void __imp__ObDereferenceObject(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (!address) return;
    GuestObjectReference removed{};
    {
        std::lock_guard lock(guest_object_references_mutex);
        const auto it = guest_object_references.find(address);
        if (it == guest_object_references.end()) {
            std::fprintf(stderr, "ObDereferenceObject unknown guest object=0x%08x\n", address);
            std::exit(78);
        }
        removed = std::move(it->second);
        guest_object_references.erase(it);
    }
    if (!active_pages4k || !active_pages4k->release(removed.page)) {
        std::fprintf(stderr, "ObDereferenceObject failed to release proxy page=0x%08x\n",
            removed.page);
        std::exit(78);
    }
    ctx.r3.u64 = 0;
}

void __imp__NtCreateSemaphore(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    const uint32_t attributes = ctx.r4.u32;
    const uint32_t initial_count = ctx.r5.u32;
    const uint32_t limit = ctx.r6.u32;
    if (!output || attributes || initial_count > limit || !limit ||
        limit > uint32_t(INT32_MAX) || output % 4 || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    auto object = std::make_shared<f1_thread_runtime::SemaphoreObject>(initial_count, limit);
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(object));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle || !guest_arena->write_be32(output, handle)) {
        if (id) diagnostic_handles.close(id);
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    if (F1_LOG_DUE("hle_create", 10, 1000))
    std::fprintf(stderr,
        "NtCreateSemaphore initial=%u limit=%u -> handle=0x%08x tid=%u lr=0x%08llx out=0x%08x\n",
        initial_count, limit, handle,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<unsigned long long>(ctx.lr), output);
    ctx.r3.u64 = 0;
}

void __imp__NtReleaseSemaphore(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto object = std::dynamic_pointer_cast<f1_thread_runtime::SemaphoreObject>(
        get_waitable(ctx.r3.u32));
    const uint32_t adjustment = ctx.r4.u32;
    const uint32_t previous_address = ctx.r5.u32;
    if (!object) { ctx.r3.u64 = 0xC0000008; return; }
    if (previous_address &&
        !guest_arena->is_accessible(previous_address, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t previous = 0;
    const auto result = object->release(adjustment, previous);
    if (result == f1_thread_runtime::SemaphoreObject::ReleaseResult::released)
        wait_multi_notify(object.get());
    if (result == f1_thread_runtime::SemaphoreObject::ReleaseResult::invalid_adjustment) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (result == f1_thread_runtime::SemaphoreObject::ReleaseResult::limit_exceeded) {
        ctx.r3.u64 = 0xC0000047;
        return;
    }
    if (previous_address && !guest_arena->write_be32(previous_address, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT NtReleaseSemaphore handle=0x%08x adj=%u previous=%u tid=%u lr=0x%08llx\n",
            ctx.r3.u32, adjustment, previous,
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}

void __imp__NtCreateMutant(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    const uint32_t attributes = ctx.r4.u32;
    const uint32_t initial_owner = ctx.r5.u32;
    if (attributes || initial_owner > 1 || output % 4 || output > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    auto object = std::make_shared<f1_thread_runtime::MutantObject>(
        initial_owner ? f1_thread_runtime::GuestThread::current_thread_id() : 0);
    register_guest_mutant(object);
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(object));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle || !guest_arena->write_be32(output, handle)) {
        if (id) diagnostic_handles.close(id);
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    if (F1_LOG_DUE("hle_create", 10, 1000))
    std::fprintf(stderr, "NtCreateMutant initial_owner=%u -> handle=0x%08x tid=%u lr=0x%08llx out=0x%08x\n",
        initial_owner, handle,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<unsigned long long>(ctx.lr), output);
    ctx.r3.u64 = 0;
}
void __imp__NtReleaseMutant(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto object = std::dynamic_pointer_cast<f1_thread_runtime::MutantObject>(get_waitable(ctx.r3.u32));
    if (!object) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r4.u32 && !guest_arena->is_accessible(ctx.r4.u32, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t previous = 0;
    if (!object->release(f1_thread_runtime::GuestThread::current_thread_id(), previous)) {
        ctx.r3.u64 = 0xC0000046; // STATUS_MUTANT_NOT_OWNED
        return;
    }
    wait_multi_notify(object.get());
    if (ctx.r4.u32 && !guest_arena->write_be32(ctx.r4.u32, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT NtReleaseMutant handle=0x%08x previous=%u tid=%u lr=0x%08llx\n",
            ctx.r3.u32, previous,
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}
static bool read_nt_timeout(uint32_t address, f1_thread_runtime::Clock::time_point& deadline) {
    using namespace std::chrono;
    if (!address) { deadline = f1_thread_runtime::Clock::time_point::max(); return true; }
    uint32_t high = 0, low = 0;
    if (address % 4 || address > UINT32_MAX - 7 ||
        !guest_arena->read_be32(address, high) || !guest_arena->read_be32(address + 4, low))
        return false;
    const int64_t ticks = int64_t((uint64_t(high) << 32) | low);
    if (ticks < 0) {
        const uint64_t magnitude = uint64_t(-(ticks + 1)) + 1;
        const auto now = f1_thread_runtime::Clock::now();
        const auto max_ticks = uint64_t(duration_cast<nanoseconds>(
            f1_thread_runtime::Clock::time_point::max() - now).count() / 100);
        deadline = magnitude >= max_ticks ? f1_thread_runtime::Clock::time_point::max() :
            now + nanoseconds(magnitude * 100);
        return true;
    }
    constexpr int64_t nt_epoch_ticks = 116444736000000000ll;
    const auto unix_ns = duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count();
    const int64_t now_ticks = nt_epoch_ticks + unix_ns / 100;
    if (ticks <= now_ticks) { deadline = f1_thread_runtime::Clock::now(); return true; }
    const uint64_t delta = uint64_t(ticks - now_ticks);
    const auto now = f1_thread_runtime::Clock::now();
    const auto max_ticks = uint64_t(duration_cast<nanoseconds>(
        f1_thread_runtime::Clock::time_point::max() - now).count() / 100);
    deadline = delta >= max_ticks ? f1_thread_runtime::Clock::time_point::max() :
        now + nanoseconds(delta * 100);
    return true;
}

void __imp__NtWaitForSingleObjectEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle = ctx.r3.u32;
    const uint32_t wait_mode = ctx.r4.u32;
    const uint32_t alertable = ctx.r5.u32;
    f1_thread_runtime::Clock::time_point deadline;
    if (wait_mode > 1 || alertable > 1 || !read_nt_timeout(ctx.r6.u32, deadline)) {
        ctx.r3.u64 = 0xC000000Du;
        return;
    }
    if (alertable && deliver_guest_apc(ctx, guest_arena->base())) {
        ctx.r3.u64 = 0x000000C0;  // STATUS_USER_APC
        return;
    }
    auto object = get_waitable(handle);
    if (!object) { ctx.r3.u64 = 0xC0000008; return; }
    R24aWaitGuard r24a_wait(1, ctx.lr, &handle, 1, false);
    uint32_t wait_status = 0;
    const auto wait_start = f1_thread_runtime::Clock::now();
    auto diag_exit = [&](uint32_t status) {
        if (diag_wait_enabled() &&
            f1_thread_runtime::Clock::now() - wait_start >
                std::chrono::seconds(1))
            std::fprintf(stderr, "DIAG_WAIT NtWaitSingle exit handle=0x%08x status=0x%08x elapsed_ms=%lld tid=%u lr=0x%08llx\n",
                handle, status,
                static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(f1_thread_runtime::Clock::now() - wait_start).count()),
                f1_thread_runtime::GuestThread::current_thread_id(),
                static_cast<unsigned long long>(ctx.lr));
    };
    auto next_log = wait_start + std::chrono::seconds(5);
    bool stack_dumped = false;
    for (;;) {
        if (f1_thread_runtime::Clock::now() >= next_log) {
            // r58: 1o aviso aos 5s; repeticao a cada 60s (era 5s x
            // ~48 threads = WAIT_SINGLE_LONG 2304 no device v237).
            next_log += std::chrono::seconds(f1log::verbose() ? 5 : 60);
            F1_LOG_EMITTED("wait_single_long");
            if (!stack_dumped) {
                stack_dumped = true;
                diag_dump_guest_stack("NtWaitSingle", ctx.r1.u32);
            }
            std::fprintf(stderr,
                         "WAIT_SINGLE_LONG tid=%u handle=0x%08x object=%s "
                         "alertable=%u lr=0x%08llx timeout_ptr=0x%08x\n",
                         f1_thread_runtime::GuestThread::current_thread_id(),
                         handle, describe_waitable(object).c_str(), alertable,
                         static_cast<unsigned long long>(ctx.lr), ctx.r6.u32);
        }
        thread_checkpoint();
        // rodada10: checar o objeto ANTES do deadline. Poll com timeout 0
        // (deadline=now) em evento ja sinalizado retornava TIMEOUT sem
        // olhar o sinal -> WaitForSingleObject(handle,0)=258 -> erro 60
        // -> erro 16 no init do content manager. wait_until com deadline
        // no passado ainda avalia o predicado (cv.wait_until).
        const auto now = f1_thread_runtime::Clock::now();
        const auto quantum = now + std::chrono::milliseconds(25);
        const auto result = object->wait_until(std::min(deadline, quantum),
            f1_thread_runtime::GuestThread::current_thread_id(), wait_status);
        if (result == runtime_services::WaitResult::ready) {
            ctx.r3.u64 = wait_status;
            diag_exit(ctx.r3.u32);
            return;
        }
        if (result == runtime_services::WaitResult::stopped) {
            ctx.r3.u64 = 0xC0000002; // STATUS_NOT_IMPLEMENTED
            diag_exit(ctx.r3.u32);
            return;
        }
        if (alertable && deliver_guest_apc(ctx, guest_arena->base())) {
            ctx.r3.u64 = 0x000000C0;  // STATUS_USER_APC
            diag_exit(ctx.r3.u32);
            return;
        }
        if (f1_thread_runtime::Clock::now() >= deadline) {
            ctx.r3.u64 = 0x00000102; // STATUS_TIMEOUT
            diag_exit(ctx.r3.u32);
            return;
        }
    }
}

void __imp__KeWaitForSingleObject(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t object_address = ctx.r3.u32;
    const uint32_t wait_reason = ctx.r4.u32;
    const uint32_t wait_mode = ctx.r5.u32;
    const uint32_t alertable = ctx.r6.u32;
    const uint32_t trace_tid = f1_thread_runtime::GuestThread::current_thread_id();
    if (diag_trace_on() && (trace_tid == 12 || trace_tid == 13)) {
        const bool readable = guest_arena && guest_arena->is_accessible(
            object_address, 8, PROT_READ);
        const bool writable = guest_arena && guest_arena->is_accessible(
            object_address, 8, PROT_WRITE);
        uint8_t bytes[8]{};
        const bool bytes_read = readable && guest_arena->read_bytes(
            object_address, bytes, sizeof(bytes));
        std::fprintf(stderr,
            "TRACE_KEWAIT_ENTER tid=%u host_tid=%ld object=0x%08x reason=%u mode=%u alertable=%u timeout=0x%08x lr=0x%08llx read=%u write=%u bytes_read=%u bytes=%02x%02x%02x%02x%02x%02x%02x%02x\n",
            trace_tid, static_cast<long>(syscall(SYS_gettid)), object_address,
            wait_reason, wait_mode, alertable, ctx.r7.u32,
            static_cast<unsigned long long>(ctx.lr), unsigned(readable),
            unsigned(writable), unsigned(bytes_read), bytes[0], bytes[1], bytes[2],
            bytes[3], bytes[4], bytes[5], bytes[6], bytes[7]);
    }
    if (wait_reason > 0x1Fu || wait_mode > 1 || alertable > 1) {
        ctx.r3.u64 = 0xC000000D; // STATUS_INVALID_PARAMETER
        return;
    }
    if (alertable && deliver_guest_apc(ctx, guest_arena->base())) {
        ctx.r3.u64 = 0x000000C0;  // STATUS_USER_APC
        return;
    }
    f1_thread_runtime::Clock::time_point deadline =
        f1_thread_runtime::Clock::time_point::max();
    if (!read_nt_timeout(ctx.r7.u32, deadline)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::shared_ptr<f1_thread_runtime::Waitable> object;
    {
        std::lock_guard lock(guest_object_references_mutex);
        const auto it = guest_object_references.find(object_address);
        if (it != guest_object_references.end()) object = it->second.object;
    }
    if (!object && guest_arena && object_address <= UINT32_MAX - 8 &&
        guest_arena->is_accessible(object_address, 8, PROT_READ | PROT_WRITE)) {
        std::lock_guard lock(guest_inline_events_mutex);
        auto& slot = guest_inline_events[object_address];
        if (!slot) {
            uint32_t initial_state = 0;
            if (!guest_arena->read_be32(object_address + 4, initial_state)) {
                ctx.r3.u64 = 0xC000000D;
                return;
            }
            const bool manual_reset = guest_arena->base()[object_address] != 1;
            slot = std::make_shared<f1_thread_runtime::EventObject>(
                manual_reset, initial_state != 0);
        }
        object = slot;
    }
    if (diag_trace_on() && (trace_tid == 12 || trace_tid == 13)) {
        bool inline_identity = false;
        {
            std::lock_guard lock(guest_inline_events_mutex);
            inline_identity = guest_inline_events.find(object_address) != guest_inline_events.end();
        }
        std::fprintf(stderr,
            "TRACE_KEWAIT_RESOLVE tid=%u object=0x%08x source=%s lr=0x%08llx\n",
            trace_tid, object_address, object ? (inline_identity ? "inline-event" : "referenced-object") : "invalid",
            static_cast<unsigned long long>(ctx.lr));
    }
    if (!object) {
        if (diag_trace_on() && (trace_tid == 12 || trace_tid == 13)) {
            std::fprintf(stderr,
                "TRACE_KEWAIT_INVALID_OBJECT tid=%u object=0x%08x lr=0x%08llx\n",
                trace_tid, object_address, static_cast<unsigned long long>(ctx.lr));
        }
        ctx.r3.u64 = 0xC0000008; // STATUS_INVALID_HANDLE
        return;
    }
    auto trace_wait_exit = [&](uint32_t status, const char* cause) {
        if (!diag_trace_on() || (trace_tid != 12 && trace_tid != 13)) return;
        const auto event = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(object);
        uint32_t guest_state = 0;
        const bool guest_state_read = guest_arena && object_address <= UINT32_MAX - 8 &&
            guest_arena->read_be32(object_address + 4, guest_state);
        std::fprintf(stderr,
            "TRACE_KEWAIT_EXIT tid=%u object=%08x cause=%s status=%08x host_object=%p host_event_signaled=%d guest_state_read=%u guest_signal=%08x lr=%08llx\n",
            trace_tid, object_address, cause, status, static_cast<void*>(object.get()),
            event ? int(event->is_set()) : -1, unsigned(guest_state_read), guest_state,
            static_cast<unsigned long long>(ctx.lr));
    };
    R24aWaitGuard r24a_wait(3, ctx.lr, &object_address, 1, false);
    uint32_t wait_status = 0;
    const auto wait_start = f1_thread_runtime::Clock::now();
    auto next_log = wait_start + std::chrono::seconds(5);
    for (;;) {
        thread_checkpoint();
        if (f1_thread_runtime::Clock::now() >= next_log) {
            next_log += std::chrono::seconds(f1log::verbose() ? 5 : 60);
            F1_LOG_EMITTED("kewait_long");
            std::fprintf(stderr,
                         "KEWAIT_LONG tid=%u object=0x%08x type=%s reason=%u "
                         "alertable=%u lr=0x%08llx\n",
                         trace_tid, object_address,
                         describe_waitable(object).c_str(), wait_reason,
                         alertable,
                         static_cast<unsigned long long>(ctx.lr));
        }
        // rodada10: mesmo fix do NtWaitForSingleObjectEx (poll timeout 0
        // em objeto sinalizado nao pode dar TIMEOUT sem checar o sinal).
        const auto now = f1_thread_runtime::Clock::now();
        const auto quantum = now + std::chrono::milliseconds(25);
        const auto result = object->wait_until(std::min(deadline, quantum),
            f1_thread_runtime::GuestThread::current_thread_id(), wait_status);
        if (result == runtime_services::WaitResult::ready) {
            ctx.r3.u64 = wait_status;
            trace_wait_exit(ctx.r3.u32, "ready");
            return;
        }
        if (result == runtime_services::WaitResult::stopped) {
            ctx.r3.u64 = 0xC0000002;
            trace_wait_exit(ctx.r3.u32, "stopped");
            return;
        }
        if (alertable && deliver_guest_apc(ctx, guest_arena->base())) {
            ctx.r3.u64 = 0x000000C0;  // STATUS_USER_APC
            trace_wait_exit(ctx.r3.u32, "user-apc");
            return;
        }
        if (f1_thread_runtime::Clock::now() >= deadline) {
            ctx.r3.u64 = 0x00000102; // STATUS_TIMEOUT
            trace_wait_exit(ctx.r3.u32, "deadline");
            return;
        }
    }
}

void __imp__NtClose(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (r22c_enabled()) {
        if (auto f = get_guest_file(ctx.r3.u32)) {
            r22c_file_closes.fetch_add(1, std::memory_order_relaxed);
            std::fprintf(stderr, "R22C file_close handle=0x%08x path=%s tid=%u swap=%llu\n",
                ctx.r3.u32, f->guest_path.c_str(),
                f1_thread_runtime::GuestThread::current_thread_id(),
                static_cast<unsigned long long>(diag_swap_count.load(std::memory_order_relaxed)));
            std::fflush(stderr);
        }
    }
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT NtClose handle=0x%08x tid=%u lr=0x%08llx\n",
            ctx.r3.u32, f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    if (auto timer = get_guest_timer(ctx.r3.u32)) timer->cancel();
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    ctx.r3.u64 = id && diagnostic_handles.close(id) ? 0 : 0xC0000008;
}

void __imp__NtResumeThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    auto object = id ? diagnostic_handles.get<f1_thread_runtime::Waitable>(id) : nullptr;
    auto thread = std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(object);
    if (!thread) { ctx.r3.u64 = 0xC0000008; return; }
    uint32_t previous = 0;
    if (ctx.r4.u32 && !guest_arena->is_accessible(ctx.r4.u32, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT NtResumeThread handle=0x%08x target_tid=%u suspend_before=%u tid=%u lr=0x%08llx\n",
            ctx.r3.u32, thread->id(), thread->suspend_count(),
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    if (!thread->resume(previous)) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r4.u32 && !guest_arena->write_be32(ctx.r4.u32, previous)) {
        // The pointer was prevalidated; failure indicates an arena invariant breach.
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    ctx.r3.u64 = 0; // NT_SUCCESS; PreviousSuspendCount is returned through r4.
}

void __imp__NtSuspendThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    auto object = id ? diagnostic_handles.get<f1_thread_runtime::Waitable>(id) : nullptr;
    auto thread = std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(object);
    if (!thread) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r4.u32 && !guest_arena->is_accessible(ctx.r4.u32, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t previous = 0;
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT NtSuspendThread handle=0x%08x target_tid=%u tid=%u lr=0x%08llx\n",
            ctx.r3.u32, thread->id(),
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    if (!thread->suspend(previous)) { ctx.r3.u64 = 0xC0000002; return; }
    if (ctx.r4.u32 && !guest_arena->write_be32(ctx.r4.u32, previous)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    ctx.r3.u64 = 0;
}

void __imp__NtTerminateThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    auto object = id ? diagnostic_handles.get<f1_thread_runtime::Waitable>(id) : nullptr;
    auto thread = std::dynamic_pointer_cast<f1_thread_runtime::GuestThread>(object);
    if (!thread) { ctx.r3.u64 = 0xC0000008; return; }
    const uint32_t status = ctx.r4.u32;
    if (!thread->terminate(status)) { ctx.r3.u64 = 0xC0000002; return; }
    if (thread.get() == f1_thread_runtime::GuestThread::current())
        throw f1_thread_runtime::GuestThread::ThreadTermination{status};
    ctx.r3.u64 = 0;
}

void __imp__ExTerminateThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto* thread = f1_thread_runtime::GuestThread::current();
    if (!thread) { ctx.r3.u64 = 0xC0000002; return; }
    throw f1_thread_runtime::GuestThread::ThreadTermination{ctx.r3.u32};
}

void __imp__RtlRaiseException(PPCContext& ctx, uint8_t*) {
    const uint32_t record = ctx.r3.u32;
    uint32_t code = 0, flags = 0, address = 0, parameter_count = 0;
    if (record % 4 || record > UINT32_MAX - 20 ||
        !guest_arena->read_be32(record, code) ||
        !guest_arena->read_be32(record + 4, flags) ||
        !guest_arena->read_be32(record + 12, address) ||
        !guest_arena->read_be32(record + 16, parameter_count) ||
        parameter_count > 15 || record > UINT32_MAX - 20 - parameter_count * 4) {
        std::fprintf(stderr, "RtlRaiseException invalid record=0x%08x thread=%u lr=0x%08llx\n",
            record, f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
        _Exit(78);
    }
    if (code == 0x406D1388u && flags == 0 && parameter_count == 4) {
        uint32_t type = 0, name_address = 0, target_thread = 0, name_flags = 0;
        if (!guest_arena->read_be32(record + 20, type) ||
            !guest_arena->read_be32(record + 24, name_address) ||
            !guest_arena->read_be32(record + 28, target_thread) ||
            !guest_arena->read_be32(record + 32, name_flags)) {
            std::fprintf(stderr,
                "Malformed MSVC thread-name exception record=0x%08x params=%u\n",
                record, parameter_count);
            _Exit(78);
        }
        // rodada10: target_thread pode ser id interno do guest (nao o
        // nosso tid) ao nomear thread recem-criada; notificacao de
        // debugger e sempre consumivel, nao matar o processo.
        if (type != 0x1000 || name_flags != 0 ||
            (target_thread != UINT32_MAX &&
             target_thread !=
                 f1_thread_runtime::GuestThread::current_thread_id())) {
            std::fprintf(stderr,
                "MSVC thread-name type=0x%x name=0x%08x target=%u "
                "flags=0x%x tid=%u (consumido)\n",
                type, name_address, target_thread, name_flags,
                f1_thread_runtime::GuestThread::current_thread_id());
        }
        char name[128]{};
        size_t length = 0;
        while (length < sizeof(name) - 1 && name_address <= UINT32_MAX - length &&
               guest_arena->is_accessible(name_address + uint32_t(length), 1, PROT_READ)) {
            name[length] = char(guest_arena->base()[name_address + length]);
            if (!name[length++]) break;
        }
        if (!length || name[length - 1] != '\0') {
            std::fprintf(stderr, "Invalid MSVC thread-name string at 0x%08x\n", name_address);
            _Exit(78);
        }
        std::fprintf(stderr, "RtlRaiseException consumed debugger thread-name notification name=%s tid=%u\n",
            name, f1_thread_runtime::GuestThread::current_thread_id());
        ctx.r3.u64 = 0;
        return;
    }
    std::fprintf(stderr,
        "RtlRaiseException unhandled record=0x%08x code=0x%08x flags=0x%08x address=0x%08x parameters=%u thread=%u lr=0x%08llx\n",
        record, code, flags, address, parameter_count,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<unsigned long long>(ctx.lr));
    _Exit(78);
}

void __imp__ExCreateThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle_out = ctx.r3.u32;
    const uint32_t requested_stack = ctx.r4.u32;
    const uint32_t thread_id_out = ctx.r5.u32;
    const uint32_t xapi_startup = ctx.r6.u32;
    const uint32_t start_address = ctx.r7.u32;
    const uint32_t start_context = ctx.r8.u32;
    const uint32_t flags = ctx.r9.u32;
    if (handle_out % 4 || handle_out > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(handle_out, 4, PROT_WRITE) ||
        (thread_id_out && (thread_id_out % 4 || thread_id_out > UINT32_MAX - 3 ||
         !guest_arena->is_accessible(thread_id_out, 4, PROT_WRITE))) ||
        !ppc_diagnostic::valid_target(start_address) ||
        (xapi_startup && !ppc_diagnostic::valid_target(xapi_startup))) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    // The observed path uses default affinity/priority and no unknown flags.
    // Preserve real create-suspended semantics; do not pretend to implement
    // affinity or priority flags that this runtime cannot honor.
    if (flags & ~1u) { ctx.r3.u64 = 0xC0000002; return; }
    const uint32_t tid = next_guest_thread_id.fetch_add(1, std::memory_order_relaxed);
    if (!tid) { ctx.r3.u64 = 0xC000009A; return; }
    auto thread = f1_thread_runtime::GuestThread::create(*thread_services, tid,
        requested_stack, xapi_startup, start_address, start_context, flags | 1u);
    if (!thread) { ctx.r3.u64 = 0xC0000017; return; }
    {
        std::lock_guard lock(guest_threads_mutex);
        guest_threads.emplace_back(thread);
    }
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(thread));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle) {
        thread->request_termination(0xC0000120);
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    if ((thread_id_out && !guest_arena->write_be32(thread_id_out, tid)) ||
        !guest_arena->write_be32(handle_out, handle)) {
        diagnostic_handles.close(id);
        thread->request_termination(0xC0000120);
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    if (F1_LOG_DUE("hle_thread", 10, 100))
    std::fprintf(stderr,
        "ExCreateThread created tid=%u stack=0x%x entry=0x%08x startup=0x%08x context=0x%08x flags=0x%x creator_tid=%u lr=0x%08llx handle=0x%08x\n",
        tid, requested_stack, start_address, xapi_startup, start_context, flags,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<unsigned long long>(ctx.lr), handle);
    if (diag_wait_enabled() && guest_arena) {
        std::fprintf(stderr, "DIAG_WAIT thread_context tid=%u context=0x%08x words:",
            tid, start_context);
        for (uint32_t off = 0; off < 64; off += 4) {
            uint32_t w = 0xdeadbeefu;
            (void)guest_arena->read_be32(start_context + off, w);
            std::fprintf(stderr, " +%u=%08x", off, w);
        }
        std::fprintf(stderr, "\n");
    }
    if (!(flags & 1u)) {
        uint32_t previous = 0;
        if (!thread->resume(previous)) {
            diagnostic_handles.close(id);
            ctx.r3.u64 = 0xC0000002;
            return;
        }
        if (F1_LOG_DUE("hle_thread", 10, 100))
            std::fprintf(stderr, "ExCreateThread resumed tid=%u\n", tid);
    }
    ctx.r3.u64 = 0;
}

void __imp__VdGetCurrentDisplayGamma(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t type_out = ctx.r3.u32;
    const uint32_t power_out = ctx.r4.u32;
    if (!guest_arena || !type_out || !power_out ||
        !guest_arena->is_accessible(type_out, 4, PROT_WRITE) ||
        !guest_arena->is_accessible(power_out, 4, PROT_WRITE) ||
        !guest_arena->write_be32(type_out, 1) ||
        !guest_arena->write_be32(power_out, 0x400E38E4)) { // Xenia default 2.22222233f
        std::fprintf(stderr,
            "VdGetCurrentDisplayGamma invalid outputs type=0x%08x power=0x%08x\n",
            type_out, power_out);
        _Exit(78);
    }
    std::fprintf(stderr, "VdGetCurrentDisplayGamma -> sRGB type=1 power=2.22222233\n");
}

void __imp__VdCallGraphicsNotificationRoutines(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (ctx.r3.u32 != 1) {
        hle_stub_once("VdCallGraphicsNotificationRoutines-selector");
        std::fprintf(stderr,
            "HLE_STUB VdCallGraphicsNotificationRoutines selector=%u args=0x%08x -> 0\n",
            ctx.r3.u32, ctx.r4.u32);
        ctx.r3.u64 = 0;
        return;
    }
    // Matches Xenia's documented sketchy implementation: selector 1 is accepted,
    // no notification callback is currently registered for this API, return 0.
    ctx.r3.u64 = 0;
}

void __imp__VdQueryVideoFlags(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Derived from the same virtual 1280x720 widescreen mode as VdQueryVideoMode.
    ctx.r3.u64 = 0x3; // widescreen + width >= 1024; below 1920.
}

void __imp__VdQueryVideoMode(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    if (!guest_arena || (output & 3u) || output > UINT32_MAX - 47 ||
        !guest_arena->is_accessible(output, 48, PROT_WRITE)) {
        std::fprintf(stderr, "VdQueryVideoMode invalid guest output=0x%08x\n", output);
        _Exit(78);
    }
    constexpr uint32_t words[12] = {
        1280, 720, 0, 1, 1, 0x42700000, 1, 0x4A, 1, 0, 0, 0
    };
    for (uint32_t i = 0; i < 12; ++i) {
        if (!guest_arena->write_be32(output + i * 4, words[i])) {
            std::fprintf(stderr, "VdQueryVideoMode output write failed at +%u\n", i * 4);
            _Exit(78);
        }
    }
    std::fprintf(stderr, "VdQueryVideoMode -> 1280x720 progressive widescreen 60Hz NTSC\n");
}

void __imp__XGetVideoMode(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    if (output % 4 || output > UINT32_MAX - 47 ||
        !guest_arena->is_accessible(output, 48, PROT_WRITE)) {
        std::fprintf(stderr, "XGetVideoMode invalid guest output=0x%08x\n", output);
        std::exit(78);
    }
    // Match the runtime's explicit default Xenon mode, not the Android
    // surface dimensions. Reserved words are zero as in X_VIDEO_MODE.
    constexpr uint32_t words[12] = {
        1280, 720, 0, 1, 1, 0x42700000, 1, 0x4A, 1, 0, 0, 0
    };
    for (uint32_t i = 0; i < 12; ++i) {
        if (!guest_arena->write_be32(output + i * 4, words[i])) {
            std::fprintf(stderr, "XGetVideoMode output write failed at +%u\n", i * 4);
            std::exit(78);
        }
    }
    std::fprintf(stderr, "XGetVideoMode -> 1280x720 progressive widescreen 60Hz NTSC\n");
}

void __imp__XamUserGetSigninState(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // v194: perfil local no user 0 (1=SignedInLocally), consistente com
    // XamUserGetName/XUID/SigninInfo. Antes: 0 p/ todos + log por chamada.
    hle_stub_once("XamUserGetSigninState-local-profile");
    ctx.r3.u64 = ctx.r3.u32 == 0 ? 1 : 0;
}

void __imp__RtlNtStatusToDosError(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t source_status = ctx.r3.u32;
    uint32_t status = source_status;
    uint32_t result = 317; // ERROR_MR_MID_NOT_FOUND for unmapped statuses.
    if (!status || (status & 0x20000000u)) {
        result = status;
    } else if ((status >> 16) == 0x8007u) {
        result = status & 0xffffu;
    } else {
        if ((status & 0xf0000000u) == 0xd0000000u)
            status &= ~0x30000000u;
        switch (status) {
        case 0x00000103: result = 997; break; // STATUS_PENDING -> ERROR_IO_PENDING
        case 0xc0000004: result = 24; break;  // STATUS_INFO_LENGTH_MISMATCH
        case 0xc0000005: result = 998; break; // STATUS_ACCESS_VIOLATION
        case 0xc0000008: result = 6; break;   // STATUS_INVALID_HANDLE
        case 0xc000000d: result = 87; break;  // STATUS_INVALID_PARAMETER
        case 0xc000000f: result = 2; break;   // STATUS_NO_SUCH_FILE
        case 0xc0000017: case 0xc000009a: result = 8; break; // memory exhaustion
        case 0xc0000022: result = 5; break;   // STATUS_ACCESS_DENIED
        case 0xc0000023: result = 122; break; // STATUS_BUFFER_TOO_SMALL
        case 0xc0000033: result = 123; break; // STATUS_OBJECT_NAME_INVALID
        case 0xc0000034: result = 2; break;   // STATUS_OBJECT_NAME_NOT_FOUND
        case 0xc0000035: result = 183; break; // STATUS_OBJECT_NAME_COLLISION
        case 0xc000003a: result = 3; break;   // STATUS_OBJECT_PATH_NOT_FOUND
        case 0xc0000043: result = 32; break;  // STATUS_SHARING_VIOLATION
        case 0xc00000bb: result = 50; break;  // STATUS_NOT_SUPPORTED
        case 0xc0000120: result = 995; break; // STATUS_CANCELLED
        case 0xc0000185: result = 1117; break;// STATUS_IO_DEVICE_ERROR
        default: break;
        }
    }
    if (result == 317 || F1_LOG_DUE("hle_ntstatus", 5, 1000))
    std::fprintf(stderr,
        "RtlNtStatusToDosError status=0x%08x -> %u%s tid=%u lr=0x%08llx\n",
        source_status, result, result == 317 ? " (unmapped status)" : "",
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = result;
}

// ================= v197: input IPC + audio XAudio->AAudio + stall diag ===
// Frente runner rodada 6. Logica pura em f1_input_audio_pure.h (testada em
// tests/test_input_audio_pure.cpp). HLE/VFS/PM4/draw do v194 intactos.
//
// INPUT: filesDir/input.state (mmap seqlock, contrato do InputStateWriter
// do app). Sem expiracao por idade do timestamp: segurar o acelerador parado
// nao gera update novo, entao expirar cortaria o throttle no meio da corrida.
// O app publica neutro no close(); se o processo do app morrer, o runner
// (mesmo app) morre junto. Trade-off aceito e documentado.
//
// AUDIO: XAudioRegisterRenderDriverClient(r3=&{callback,context} guest,
// r4=&driver OUT). O kernel chama callback a 187,5 Hz (256 amostras/48kHz)
// com r3 = ponteiro p/ celula guest que contem o context (wrapped arg,
// semantica publica Xenia/xsdk), e dentro do callback o guest chama
// XAudioSubmitRenderDriverFrame(driver, frame planar BE 6ch). O pump roda
// numa GuestThread persistente (mesma arquitetura de DPC/interrupt grafico:
// PPCContext/TLS/PCR proprios, dispatch_checked), nao thread host crua nem
// thread nova por frame. Submit converte p/ stereo e empurra em ring SPSC;
// AAudio (dlopen libaaudio.so, sem link) consome no callback de dados.
// Pacing: quem paceia e o pump; Submit so dorme no fallback sem pump
// (callback invalido/nao mapeado), p/ nao travar a thread guest em 2x.

namespace v197 {

// ---- input IPC ----
struct InputIpc {
    std::mutex open_mutex;
    const uint8_t* mapped = nullptr;
    int fd = -1;
    int64_t last_try_ms = 0;
    bool absent_logged = false;
    std::atomic<bool> ready{false};
    std::mutex state_mutex;
    f1_pure::InputState last{};
    uint32_t packet = 1;
    bool first_non_neutral_logged = false;
};
InputIpc input_ipc;

std::string input_ipc_path() {
    if (const char* e = std::getenv("F1_INPUT_STATE"); e && *e) return e;
    return (runner_files_dir.empty() ? std::string(".") : runner_files_dir) +
           "/input.state";
}

// Tenta mapear (throttle 1 s: o app pode criar o arquivo depois do runner).
// Logs so na transicao: INPUT_IPC ready/absent, sem flood por poll.
const uint8_t* input_ipc_ensure_mapped() {
    if (input_ipc.mapped) return input_ipc.mapped;
    std::lock_guard lock(input_ipc.open_mutex);
    if (input_ipc.mapped) return input_ipc.mapped;
    const int64_t now = diag_now_ms();
    if (input_ipc.last_try_ms && now - input_ipc.last_try_ms < 1000)
        return nullptr;
    input_ipc.last_try_ms = now;
    const std::string path = input_ipc_path();
    const int fd = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
    struct stat st {};
    void* map = MAP_FAILED;
    if (fd >= 0 && ::fstat(fd, &st) == 0 &&
        st.st_size >= off_t(f1_pure::kInputStateBytes))
        map = ::mmap(nullptr, f1_pure::kInputStateBytes, PROT_READ,
                     MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        const int saved_errno = errno;
        const bool too_small = fd >= 0 && st.st_size < off_t(f1_pure::kInputStateBytes);
        if (fd >= 0) ::close(fd);
        if (!input_ipc.absent_logged) {
            input_ipc.absent_logged = true;
            std::fprintf(stderr,
                         "INPUT_IPC absent path=%s %s errno=%d (controle "
                         "neutro; retry 1s)\n",
                         path.c_str(), too_small ? "size<64" : "open/mmap",
                         saved_errno);
            std::fflush(stderr);
        }
        return nullptr;
    }
    input_ipc.fd = fd;
    input_ipc.mapped = static_cast<const uint8_t*>(map);
    input_ipc.ready.store(true, std::memory_order_relaxed);
    std::fprintf(stderr, "INPUT_IPC ready path=%s (mmap seqlock 64B)\n",
                 path.c_str());
    std::fflush(stderr);
    return input_ipc.mapped;
}

// Estado atual ou neutro (arquivo ausente/magic errado/seq impar persistente).
f1_pure::InputState input_ipc_poll() {
    f1_pure::InputState state{};
    const uint8_t* mapped = input_ipc_ensure_mapped();
    if (!mapped || !f1_pure::read_input_seqlock(mapped, state))
        return f1_pure::InputState{};
    return state;
}

// ---- audio ----
constexpr uint32_t kXAudioDriverHandle = 0x41550001u;  // "AU" + cliente 1
constexpr uint32_t kXAudioPumpEntry = 0x8317CD60u;  // sintetico (gap CD20..CDFF)
constexpr uint32_t kXAudioPumpCpu = 4;  // hw thread do audio no console

struct XAudioState {
    std::mutex mutex;  // register/unregister/pump-start
    std::atomic<bool> registered{false};
    std::atomic<uint32_t> callback{0};
    std::atomic<uint32_t> arg_cell{0};
    std::atomic<bool> pump_running{false};
    std::atomic<uint64_t> callbacks{0};
    std::atomic<uint64_t> coalesced{0};
    std::atomic<uint64_t> submits{0};
    std::atomic<uint64_t> bad_frames{0};
    // rodada16 frente A: diag do clock Bink/audio. nonsilent separa
    // "guest submete silencio" de "Bink decodifica"; duracao do callback
    // separa pump starved (scheduler) de callback guest longo.
    std::atomic<uint64_t> nonsilent_submits{0};
    std::atomic<uint64_t> callback_us_total{0};
    std::atomic<uint64_t> callback_us_max{0};
    std::atomic<float> volume{1.0f};
    // Produtor: serializa Submits concorrentes; consumidor AAudio sem lock.
    std::mutex producer_mutex;
    f1_pure::StereoFrameRing<32> ring;  // 32 frames = 170 ms max
    float peak_since_log = 0.0f;        // sob producer_mutex
    std::shared_ptr<f1_thread_runtime::GuestThread> pump_thread;
};
XAudioState xaudio;

// ---- AAudio via dlopen (sem -laaudio; API 26+, fallback gracioso) ----
struct AAudioApi {
    void* lib = nullptr;
    void* stream = nullptr;
    std::atomic<bool> ready{false};
    std::atomic<bool> error_logged{false};
    int32_t (*create_builder)(void**) = nullptr;
    void (*builder_set_direction)(void*, int32_t) = nullptr;
    void (*builder_set_sample_rate)(void*, int32_t) = nullptr;
    void (*builder_set_channel_count)(void*, int32_t) = nullptr;
    void (*builder_set_format)(void*, int32_t) = nullptr;
    void (*builder_set_sharing_mode)(void*, int32_t) = nullptr;
    void (*builder_set_performance_mode)(void*, int32_t) = nullptr;
    void (*builder_set_frames_per_callback)(void*, int32_t) = nullptr;
    void (*builder_set_data_callback)(void*,
                                      int32_t (*)(void*, void*, void*, int32_t),
                                      void*) = nullptr;
    void (*builder_set_error_callback)(void*,
                                       void (*)(void*, void*, int32_t),
                                       void*) = nullptr;
    int32_t (*builder_open_stream)(void*, void**) = nullptr;
    int32_t (*delete_builder)(void*) = nullptr;
    int32_t (*stream_request_start)(void*) = nullptr;
    int32_t (*stream_close)(void*) = nullptr;
    int32_t (*stream_get_sample_rate)(void*) = nullptr;
    int32_t (*stream_get_channel_count)(void*) = nullptr;
    int32_t (*stream_get_format)(void*) = nullptr;
    int32_t (*stream_get_frames_per_burst)(void*) = nullptr;
};
AAudioApi aaudio;

int32_t aaudio_data_callback(void*, void*, void* data, int32_t frames) {
    // Thread de audio do sistema: sem lock, sem alocacao, sem log.
    if (frames > 0)
        xaudio.ring.pop_samples(static_cast<float*>(data), size_t(frames),
                                xaudio.submits.load(
                                    std::memory_order_relaxed) > 0);
    return 0;  // AAUDIO_CALLBACK_RESULT_CONTINUE
}
void aaudio_error_callback(void*, void*, int32_t error) {
    aaudio.ready.store(false, std::memory_order_relaxed);
    if (!aaudio.error_logged.exchange(true, std::memory_order_relaxed)) {
        std::fprintf(stderr,
                     "XAUDIO_OUT error=%d (stream morto; pump segue "
                     "paceando, sem som; sem reopen automatico)\n",
                     error);
        std::fflush(stderr);
    }
}

float read_volume_cfg() {
    const std::string path =
        (runner_files_dir.empty() ? std::string(".") : runner_files_dir) +
        "/audio.cfg";
    float volume = 1.0f;
    if (FILE* f = std::fopen(path.c_str(), "r")) {
        char text[1024]{};
        const size_t n = std::fread(text, 1, sizeof(text) - 1, f);
        text[n] = '\0';
        std::fclose(f);
        if (f1_pure::parse_volume_cfg(text, volume))
            std::fprintf(stderr, "XAUDIO_OUT volume=%.3f (%s)\n", volume,
                         path.c_str());
    }
    return volume;
}

// Abre a saida AAudio 1x (no primeiro register). Falha -> XAUDIO_OUT absent
// e o jogo segue sem som, com pacing do pump.
void aaudio_start_once() {
    static std::once_flag once;
    std::call_once(once, [] {
        xaudio.volume.store(read_volume_cfg(), std::memory_order_relaxed);
        constexpr int32_t kFormatPcmFloat = 2;
        constexpr int32_t kDirectionOutput = 0;
        constexpr int32_t kSharingShared = 0;
        constexpr int32_t kPerformanceLowLatency = 12;
        aaudio.lib = ::dlopen("libaaudio.so", RTLD_NOW | RTLD_LOCAL);
        if (!aaudio.lib) {
            std::fprintf(stderr, "XAUDIO_OUT absent dlopen=%s\n", ::dlerror());
            std::fflush(stderr);
            return;
        }
        auto sym = [](const char* name) {
            return ::dlsym(aaudio.lib, name);
        };
        aaudio.create_builder = reinterpret_cast<decltype(aaudio.create_builder)>(
            sym("AAudio_createStreamBuilder"));
        aaudio.builder_set_direction =
            reinterpret_cast<decltype(aaudio.builder_set_direction)>(
                sym("AAudioStreamBuilder_setDirection"));
        aaudio.builder_set_sample_rate =
            reinterpret_cast<decltype(aaudio.builder_set_sample_rate)>(
                sym("AAudioStreamBuilder_setSampleRate"));
        aaudio.builder_set_channel_count =
            reinterpret_cast<decltype(aaudio.builder_set_channel_count)>(
                sym("AAudioStreamBuilder_setChannelCount"));
        aaudio.builder_set_format =
            reinterpret_cast<decltype(aaudio.builder_set_format)>(
                sym("AAudioStreamBuilder_setFormat"));
        aaudio.builder_set_sharing_mode =
            reinterpret_cast<decltype(aaudio.builder_set_sharing_mode)>(
                sym("AAudioStreamBuilder_setSharingMode"));
        aaudio.builder_set_performance_mode =
            reinterpret_cast<decltype(aaudio.builder_set_performance_mode)>(
                sym("AAudioStreamBuilder_setPerformanceMode"));
        aaudio.builder_set_frames_per_callback =
            reinterpret_cast<decltype(aaudio.builder_set_frames_per_callback)>(
                sym("AAudioStreamBuilder_setFramesPerDataCallback"));
        aaudio.builder_set_data_callback =
            reinterpret_cast<decltype(aaudio.builder_set_data_callback)>(
                sym("AAudioStreamBuilder_setDataCallback"));
        aaudio.builder_set_error_callback =
            reinterpret_cast<decltype(aaudio.builder_set_error_callback)>(
                sym("AAudioStreamBuilder_setErrorCallback"));
        aaudio.builder_open_stream =
            reinterpret_cast<decltype(aaudio.builder_open_stream)>(
                sym("AAudioStreamBuilder_openStream"));
        aaudio.delete_builder =
            reinterpret_cast<decltype(aaudio.delete_builder)>(
                sym("AAudioStreamBuilder_delete"));
        aaudio.stream_request_start =
            reinterpret_cast<decltype(aaudio.stream_request_start)>(
                sym("AAudioStream_requestStart"));
        aaudio.stream_close = reinterpret_cast<decltype(aaudio.stream_close)>(
            sym("AAudioStream_close"));
        aaudio.stream_get_sample_rate =
            reinterpret_cast<decltype(aaudio.stream_get_sample_rate)>(
                sym("AAudioStream_getSampleRate"));
        aaudio.stream_get_channel_count =
            reinterpret_cast<decltype(aaudio.stream_get_channel_count)>(
                sym("AAudioStream_getChannelCount"));
        aaudio.stream_get_format =
            reinterpret_cast<decltype(aaudio.stream_get_format)>(
                sym("AAudioStream_getFormat"));
        aaudio.stream_get_frames_per_burst =
            reinterpret_cast<decltype(aaudio.stream_get_frames_per_burst)>(
                sym("AAudioStream_getFramesPerBurst"));
        if (!aaudio.create_builder || !aaudio.builder_open_stream ||
            !aaudio.builder_set_data_callback || !aaudio.stream_request_start) {
            std::fprintf(stderr,
                         "XAUDIO_OUT absent simbolos AAudio faltando\n");
            std::fflush(stderr);
            return;
        }
        void* builder = nullptr;
        int32_t rc = aaudio.create_builder(&builder);
        if (rc != 0 || !builder) {
            std::fprintf(stderr, "XAUDIO_OUT absent createBuilder rc=%d\n", rc);
            std::fflush(stderr);
            return;
        }
        if (aaudio.builder_set_direction)
            aaudio.builder_set_direction(builder, kDirectionOutput);
        if (aaudio.builder_set_sample_rate)
            aaudio.builder_set_sample_rate(builder, f1_pure::kAudioSampleRate);
        if (aaudio.builder_set_channel_count)
            aaudio.builder_set_channel_count(builder, 2);
        if (aaudio.builder_set_format)
            aaudio.builder_set_format(builder, kFormatPcmFloat);
        if (aaudio.builder_set_sharing_mode)
            aaudio.builder_set_sharing_mode(builder, kSharingShared);
        if (aaudio.builder_set_performance_mode)
            aaudio.builder_set_performance_mode(builder,
                                                kPerformanceLowLatency);
        if (aaudio.builder_set_frames_per_callback)
            aaudio.builder_set_frames_per_callback(
                builder, int32_t(f1_pure::kAudioFrameSamples));
        aaudio.builder_set_data_callback(builder, aaudio_data_callback,
                                         nullptr);
        if (aaudio.builder_set_error_callback)
            aaudio.builder_set_error_callback(builder, aaudio_error_callback,
                                              nullptr);
        void* stream = nullptr;
        rc = aaudio.builder_open_stream(builder, &stream);
        if (aaudio.delete_builder) aaudio.delete_builder(builder);
        if (rc != 0 || !stream) {
            std::fprintf(stderr, "XAUDIO_OUT absent openStream rc=%d\n", rc);
            std::fflush(stderr);
            return;
        }
        const int32_t rate = aaudio.stream_get_sample_rate
                                 ? aaudio.stream_get_sample_rate(stream)
                                 : 0;
        const int32_t channels = aaudio.stream_get_channel_count
                                     ? aaudio.stream_get_channel_count(stream)
                                     : 0;
        const int32_t format = aaudio.stream_get_format
                                   ? aaudio.stream_get_format(stream)
                                   : 0;
        const int32_t burst = aaudio.stream_get_frames_per_burst
                                  ? aaudio.stream_get_frames_per_burst(stream)
                                  : 0;
        // Sem resample nesta rodada: formato diferente do pedido = sem som
        // (melhor silencio nomeado que audio em velocidade errada).
        if (rate != int32_t(f1_pure::kAudioSampleRate) || channels != 2 ||
            format != kFormatPcmFloat) {
            std::fprintf(stderr,
                         "XAUDIO_OUT absent formato rate=%d channels=%d "
                         "format=%d (pedido 48000/2/float)\n",
                         rate, channels, format);
            std::fflush(stderr);
            if (aaudio.stream_close) aaudio.stream_close(stream);
            return;
        }
        rc = aaudio.stream_request_start(stream);
        if (rc != 0) {
            std::fprintf(stderr, "XAUDIO_OUT absent requestStart rc=%d\n", rc);
            std::fflush(stderr);
            if (aaudio.stream_close) aaudio.stream_close(stream);
            return;
        }
        aaudio.stream = stream;
        aaudio.ready.store(true, std::memory_order_relaxed);
        std::fprintf(stderr,
                     "XAUDIO_OUT ready rate=%d channels=%d format=float "
                     "burst=%d ring_frames=%zu volume=%.3f\n",
                     rate, channels, burst,
                     f1_pure::StereoFrameRing<32>::kCapacityFrames,
                     xaudio.volume.load(std::memory_order_relaxed));
        std::fflush(stderr);
    });
}

// Pump: roda na GuestThread persistente criada no register. Invoca o
// callback guest a cada 256/48000 s, serializado (callback longo coalesce
// ticks, nunca roda 2 callbacks em paralelo). r3 = celula com o context.
void xaudio_pump_entry(PPCContext& ctx, uint8_t* base) {
    constexpr auto kPeriod = std::chrono::nanoseconds(5333333);  // 256/48k
    xaudio.pump_running.store(true, std::memory_order_relaxed);
    std::fprintf(stderr,
                 "XAUDIO_PUMP start guest_tid=%u period_us=5333 "
                 "callback=0x%08x\n",
                 f1_thread_runtime::GuestThread::current_thread_id(),
                 xaudio.callback.load(std::memory_order_relaxed));
    std::fflush(stderr);
    for (;;) {
        auto next = std::chrono::steady_clock::now() + kPeriod;
        while (guest_runtime_alive.load(std::memory_order_relaxed) &&
               xaudio.registered.load(std::memory_order_relaxed)) {
            std::this_thread::sleep_until(next);
            if (!guest_runtime_alive.load(std::memory_order_relaxed) ||
                !xaudio.registered.load(std::memory_order_relaxed))
                break;
            const auto now = std::chrono::steady_clock::now();
            if (now > next + 2 * kPeriod) {
                // Atraso grande (callback longo/scheduler): descarta os
                // ticks perdidos em vez de disparar rajada p/ compensar.
                const uint64_t missed = uint64_t(
                    std::chrono::duration_cast<std::chrono::nanoseconds>(
                        now - next)
                        .count() /
                    kPeriod.count());
                xaudio.coalesced.fetch_add(missed,
                                           std::memory_order_relaxed);
                next += kPeriod * (missed + 1);
                continue;
            }
            next += kPeriod;
            thread_checkpoint();  // suspend/terminate da GuestThread
            const uint32_t callback =
                xaudio.callback.load(std::memory_order_relaxed);
            const uint32_t cell =
                xaudio.arg_cell.load(std::memory_order_relaxed);
            if (!callback || !cell) break;
            const uint64_t saved_r1 = ctx.r1.u64;
            const uint64_t saved_r13 = ctx.r13.u64;
            ctx.r3.u64 = cell;
            ctx.r4.u64 = 0;
            ctx.lr = kXAudioPumpEntry;
            xaudio.callbacks.fetch_add(1, std::memory_order_relaxed);
            const auto cb_start = std::chrono::steady_clock::now();
            dispatch_guest_entry(callback, ctx, base);
            const uint64_t cb_us = uint64_t(
                std::chrono::duration_cast<std::chrono::microseconds>(
                    std::chrono::steady_clock::now() - cb_start)
                    .count());
            xaudio.callback_us_total.fetch_add(cb_us,
                                               std::memory_order_relaxed);
            uint64_t cb_max =
                xaudio.callback_us_max.load(std::memory_order_relaxed);
            while (cb_us > cb_max &&
                   !xaudio.callback_us_max.compare_exchange_weak(
                       cb_max, cb_us, std::memory_order_relaxed)) {
            }
            ctx.r1.u64 = saved_r1;
            ctx.r13.u64 = saved_r13;
        }
        // Fecha a corrida unregister->register: so sai se continuar
        // desregistrado sob o mesmo mutex do register.
        std::lock_guard lock(xaudio.mutex);
        if (!guest_runtime_alive.load(std::memory_order_relaxed) ||
            !xaudio.registered.load(std::memory_order_relaxed)) {
            xaudio.pump_running.store(false, std::memory_order_relaxed);
            break;
        }
    }
    std::fprintf(stderr, "XAUDIO_PUMP stop callbacks=%llu coalesced=%llu\n",
                 static_cast<unsigned long long>(
                     xaudio.callbacks.load(std::memory_order_relaxed)),
                 static_cast<unsigned long long>(
                     xaudio.coalesced.load(std::memory_order_relaxed)));
    std::fflush(stderr);
    ctx.r3.u64 = 0;
}

void xaudio_register(PPCContext& ctx) {
    thread_checkpoint();
    const uint32_t client = ctx.r3.u32;
    const uint32_t driver_out = ctx.r4.u32;
    uint32_t callback = 0, context = 0;
    if (!client || !driver_out ||
        !guest_arena->is_accessible(client, 8, PROT_READ) ||
        !guest_arena->is_accessible(driver_out, 4, PROT_WRITE) ||
        !guest_read_u32(client, callback) ||
        !guest_read_u32(client + 4, context)) {
        std::fprintf(stderr,
                     "XAUDIO_REGISTER invalid client=0x%08x driver_out=0x%08x\n",
                     client, driver_out);
        ctx.r3.u64 = 0x80070057;  // E_INVALIDARG
        return;
    }
    // Publica o handle ANTES do primeiro callback (o guest submete com ele).
    (void)guest_write_u32(driver_out, kXAudioDriverHandle);
    const bool callback_ok =
        ppc_diagnostic::valid_target(callback) &&
        PPC_LOOKUP_FUNC(guest_arena->base(), callback) !=
            &ppc_diagnostic::unmapped_call;
    std::fprintf(stderr,
                 "XAUDIO_REGISTER callback=0x%08x context=0x%08x "
                 "driver=0x%08x callback_mapped=%u\n",
                 callback, context, kXAudioDriverHandle, unsigned(callback_ok));
    std::fflush(stderr);
    if (!callback_ok) {
        // Sem pump: Submit mantem o pacing por sleep do v194, guest segue.
        hle_stub_once("XAudioRegisterRenderDriverClient-callback-invalido");
        ctx.r3.u64 = 0;
        return;
    }
    // Celula guest nova a cada register (a antiga vaza 1 pagina; evita
    // reescrever o context sob um callback em voo).
    const auto cell_page =
        active_pages4k ? active_pages4k->reserve(0x1000, 0x1000)
                       : std::nullopt;
    if (!cell_page || !active_pages4k->commit(*cell_page, 0x1000) ||
        !guest_write_u32(*cell_page, context)) {
        std::fprintf(stderr, "XAUDIO_REGISTER arg cell alloc failed\n");
        ctx.r3.u64 = 0x8007000E;  // E_OUTOFMEMORY
        return;
    }
    aaudio_start_once();
    bool need_pump = false;
    {
        std::lock_guard lock(xaudio.mutex);
        const bool replaced =
            xaudio.registered.load(std::memory_order_relaxed);
        xaudio.callback.store(callback, std::memory_order_relaxed);
        xaudio.arg_cell.store(*cell_page, std::memory_order_relaxed);
        xaudio.registered.store(true, std::memory_order_relaxed);
        need_pump = !xaudio.pump_running.load(std::memory_order_relaxed);
        if (replaced)
            std::fprintf(stderr,
                         "XAUDIO_REGISTER replaced client (1 cliente "
                         "suportado; callback novo assume)\n");
    }
    if (need_pump && thread_services) {
        const uint32_t tid =
            next_guest_thread_id.fetch_add(1, std::memory_order_relaxed);
        auto thread = f1_thread_runtime::GuestThread::create(
            *thread_services, tid, 0x40000, 0, kXAudioPumpEntry,
            kXAudioDriverHandle, 1u);
        if (!thread) {
            std::fprintf(stderr,
                         "XAUDIO_PUMP create failed (Submit volta ao "
                         "pacing por sleep)\n");
            std::fflush(stderr);
        } else {
            uint32_t previous_affinity = 0;
            (void)thread->set_affinity(1u << kXAudioPumpCpu,
                                       previous_affinity);
            {
                std::lock_guard lock(guest_threads_mutex);
                guest_threads.emplace_back(thread);
            }
            {
                std::lock_guard lock(xaudio.mutex);
                xaudio.pump_thread = thread;
            }
            uint32_t previous_suspend = 0;
            (void)thread->resume(previous_suspend);
        }
    }
    ctx.r3.u64 = 0;
}

void xaudio_unregister(PPCContext& ctx) {
    {
        std::lock_guard lock(xaudio.mutex);
        xaudio.registered.store(false, std::memory_order_relaxed);
    }
    std::fprintf(stderr,
                 "XAUDIO_UNREGISTER driver=0x%08x callbacks=%llu submits=%llu\n",
                 ctx.r3.u32,
                 static_cast<unsigned long long>(
                     xaudio.callbacks.load(std::memory_order_relaxed)),
                 static_cast<unsigned long long>(
                     xaudio.submits.load(std::memory_order_relaxed)));
    std::fflush(stderr);
    ctx.r3.u64 = 0;
}

void xaudio_submit(PPCContext& ctx) {
    thread_checkpoint();
    const uint32_t driver = ctx.r3.u32;
    const uint32_t samples = ctx.r4.u32;
    diag_last_audio_ms.store(diag_now_ms(), std::memory_order_relaxed);
    const bool frame_ok =
        samples && guest_arena &&
        guest_arena->is_accessible(samples, f1_pure::kAudioFrameBytes,
                                   PROT_READ);
    float peak = 0.0f;
    if (frame_ok) {
        float stereo[f1_pure::kAudioFrameSamples * 2];
        peak = f1_pure::convert_planar_be_6ch_to_stereo(
            guest_arena->base() + samples, stereo,
            xaudio.volume.load(std::memory_order_relaxed));
        {
            // rodada16 frente A: peak/nonsilent sempre (antes so com
            // AAudio ready -> peak=0 artefato na VM/sem saida, nao prova
            // de silencio do guest).
            std::lock_guard lock(xaudio.producer_mutex);
            if (aaudio.ready.load(std::memory_order_relaxed))
                (void)xaudio.ring.push_frame(stereo);  // cheio: drop contado
            if (peak > xaudio.peak_since_log) xaudio.peak_since_log = peak;
        }
        if (peak > 0.001f)
            xaudio.nonsilent_submits.fetch_add(1,
                                               std::memory_order_relaxed);
    } else {
        const uint64_t bad =
            xaudio.bad_frames.fetch_add(1, std::memory_order_relaxed) + 1;
        if (bad == 1)
            std::fprintf(stderr,
                         "XAUDIO_SUBMIT_BAD_FRAME driver=0x%08x "
                         "samples=0x%08x (frame ilegivel, descartado)\n",
                         driver, samples);
    }
    const uint64_t count =
        xaudio.submits.fetch_add(1, std::memory_order_relaxed) + 1;
    if (count == 1) {
        std::fprintf(stderr,
                     "XAUDIO_SUBMIT first driver=0x%08x samples=0x%08x "
                     "format=planar-BE-f32 6ch(FL,FR,C,LFE,BL,BR)x256@48000 "
                     "downmix=stereo peak=%.3f aaudio=%u pump=%u\n",
                     driver, samples, peak,
                     unsigned(aaudio.ready.load(std::memory_order_relaxed)),
                     unsigned(xaudio.pump_running.load(
                         std::memory_order_relaxed)));
        std::fflush(stderr);
    } else if (count % 1875 == 0) {  // ~10 s a 187,5 Hz (era 6000=32 s)
        float log_peak;
        {
            std::lock_guard lock(xaudio.producer_mutex);
            log_peak = xaudio.peak_since_log;
            xaudio.peak_since_log = 0.0f;
        }
        const uint64_t cb_total =
            xaudio.callbacks.load(std::memory_order_relaxed);
        std::fprintf(stderr,
                     "XAUDIO_SUBMIT count=%llu callbacks=%llu coalesced=%llu "
                     "peak=%.3f nonsilent=%llu cb_avg_us=%llu cb_max_us=%llu "
                     "drops=%llu underrun_samples=%llu "
                     "ring_fill=%zu bad=%llu\n",
                     static_cast<unsigned long long>(count),
                     static_cast<unsigned long long>(cb_total),
                     static_cast<unsigned long long>(
                         xaudio.coalesced.load(std::memory_order_relaxed)),
                     log_peak,
                     static_cast<unsigned long long>(
                         xaudio.nonsilent_submits.load(
                             std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         cb_total ? xaudio.callback_us_total.load(
                                        std::memory_order_relaxed) /
                                        cb_total
                                  : 0),
                     static_cast<unsigned long long>(
                         xaudio.callback_us_max.exchange(
                             0, std::memory_order_relaxed)),
                     static_cast<unsigned long long>(xaudio.ring.drops()),
                     static_cast<unsigned long long>(
                         xaudio.ring.underrun_samples()),
                     xaudio.ring.fill_samples(),
                     static_cast<unsigned long long>(
                         xaudio.bad_frames.load(std::memory_order_relaxed)));
        std::fflush(stderr);
        // rodada16 frente A diag (F1_DIAG_BINK=1): estado do HBINK guest
        // via globais do Snd thread (lista 0x833de608, next +244; layout
        // publico Bink: Width/Height/Frames/FrameNum/LastFrameNum/
        // FrameRate/FrameRateDiv em +0..+24). So leitura, sem lock guest:
        // valores podem rasgar, serve p/ ver FrameNum avancar ou nao.
        static const bool diag_bink = std::getenv("F1_DIAG_BINK") != nullptr;
        if (diag_bink) {
            uint32_t snd_sys = 0, bink = 0, sleep_ms = 0;
            (void)guest_read_u32(0x833ddae8u, snd_sys);
            (void)guest_read_u32(0x833de608u, bink);
            (void)guest_read_u32(0x833de62cu, sleep_ms);
            std::fprintf(stderr,
                         "BINK_DIAG snd_sys=0x%08x sleep_ms=%u list=0x%08x\n",
                         snd_sys, sleep_ms, bink);
            for (int i = 0; i < 4 && bink; ++i) {
                uint32_t f[7]{}, paused76 = 0, track296 = 0, f340 = 0,
                         next = 0, track76 = 0, track352 = 0;
                for (int k = 0; k < 7; ++k)
                    (void)guest_read_u32(bink + 4 * k, f[k]);
                (void)guest_read_u32(bink + 76, paused76);
                (void)guest_read_u32(bink + 296, track296);
                (void)guest_read_u32(bink + 340, f340);
                (void)guest_read_u32(bink + 244, next);
                if (track296) {
                    (void)guest_read_u32(track296 + 76, track76);
                    (void)guest_read_u32(track296 + 352, track352);
                }
                std::fprintf(
                    stderr,
                    "BINK_DIAG [%d] handle=0x%08x %ux%u frames=%u "
                    "frame_num=%u last=%u rate=%u/%u f76=%u track=0x%08x "
                    "track76=%u track352=%u f340=0x%08x next=0x%08x\n",
                    i, bink, f[0], f[1], f[2], f[3], f[4], f[5], f[6],
                    paused76, track296, track76, track352, f340, next);
                // Tracks de som: array em f340, stride 384, count=+296.
                // Campos do gate do Snd (sub_8317D678): +0/+24 posicoes
                // do ring, +44 limiar, +64 frame, +76 estado, fn +344/
                // +348/+352 (ready/get-buffer/commit da interface).
                if (f340 && track296 <= 16) {
                    for (uint32_t t = 0; t < track296; ++t) {
                        const uint32_t tr = f340 + t * 384;
                        uint32_t v[19]{};
                        const uint32_t offs[19] = {0, 8, 16, 24, 44, 52,
                                                   64, 76, 80, 100, 104,
                                                   108, 112, 116, 128, 136,
                                                   140, 344, 352};
                        for (int k = 0; k < 19; ++k)
                            (void)guest_read_u32(tr + offs[k], v[k]);
                        std::fprintf(
                            stderr,
                            "BINK_DIAG track%u pos0=%u f8=%u f16=%u "
                            "pos24=%u lim44=%u f52=%u frame64=%u "
                            "state76=%u f80=%u started100=%u f104=%u "
                            "idx108=%d idx112=%d f116=%u bufsz128=%u "
                            "voice136=0x%08x buf140=0x%08x\n",
                            t, v[0], v[1], v[2], v[3], v[4], v[5], v[6],
                            v[7], v[8], v[9], v[10], int32_t(v[11]),
                            int32_t(v[12]), v[13], v[14], v[15], v[16]);
                    }
                }
                bink = next;
            }
            std::fflush(stderr);
        }
    }
    // Pacing: com pump ativo quem paceia e o pump (dormir aqui travaria a
    // thread guest de audio em 2x). Sem pump, mantem o sleep do v194.
    if (!xaudio.pump_running.load(std::memory_order_relaxed)) {
        static std::mutex pacing_mutex;
        static std::chrono::steady_clock::time_point next_frame{};
        std::lock_guard lock(pacing_mutex);
        const auto now = std::chrono::steady_clock::now();
        if (next_frame.time_since_epoch().count() && now < next_frame)
            std::this_thread::sleep_until(next_frame);
        const auto after = std::chrono::steady_clock::now();
        next_frame = std::max(after, next_frame) +
                     std::chrono::microseconds(5333);
        if (next_frame < after) next_frame = after;
    }
    ctx.r3.u64 = 0;
}

// ---- stall diag ----
// 1 linha a cada 5 s sem progresso de PM4/swap (o caso v196: PM4=81,
// draws=0, frames=0). So diagnostico, nenhuma correcao especulativa.
// rodada22 frente C: snapshot (ver r22c_enabled). Trio Update: handles
// em r18a_watched (registrados pelo WAIT_MULTI count=2 do tid3, que
// tambem registra ack via Set); descreve sem consumir.
static void r22c_snapshot_loop() {
    const char* e = std::getenv("F1_R22C_MS");
    const int64_t ms = e && std::atoll(e) > 0 ? std::atoll(e) : 10000;
    const auto t0 = std::chrono::steady_clock::now();
    for (;;) {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        if (!guest_arena) continue;
        auto rd = [](uint32_t a) {
            uint32_t v = 0xdeadbeefu;
            if (guest_arena) (void)guest_arena->read_be32(a, v);
            return v;
        };
        constexpr uint32_t kGlobal = 0x83364410u;
        const uint32_t mgr = rd(kGlobal + 132);
        const double t = std::chrono::duration<double>(
            std::chrono::steady_clock::now() - t0).count();
        std::fprintf(stderr,
            "R22C t=%.0f swap=%llu mgr_n=%llu sched_n=%llu job_n=%llu "
            "job2_n=%llu opens=%llu transfers=%llu file_closes=%llu "
            "g140=%u g300=%08x g304=%08x g516=%08x mgr=%08x trio:",
            t,
            static_cast<unsigned long long>(diag_swap_count.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(r22c_mgr_n.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(r22c_sched_n.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(r22c_job_n.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(r22c_job2_n.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(r22c_opens.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(r22c_transfers.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(r22c_file_closes.load(std::memory_order_relaxed)),
            rd(kGlobal + 140), rd(kGlobal + 300), rd(kGlobal + 304),
            rd(kGlobal + 516), mgr);
        for (auto& slot : r18a_watched) {
            const uint32_t h = slot.load(std::memory_order_relaxed);
            if (h) std::fprintf(stderr, " %08x=%s", h,
                                describe_waitable(get_waitable(h)).c_str());
        }
        std::fprintf(stderr, " bink:");
        uint32_t bink = rd(0x833de608u);
        for (int i = 0; i < 4 && bink && bink != 0xdeadbeefu; ++i) {
            std::fprintf(stderr, " [%08x %ux%u frame=%u/%u last=%u f76=%u]",
                         bink, rd(bink), rd(bink + 4), rd(bink + 12),
                         rd(bink + 8), rd(bink + 16), rd(bink + 76));
            bink = rd(bink + 244);
        }
        std::fprintf(stderr, "\n");
        const uint32_t offs[4] = {144, 160, 176, 192};
        const char* names[4] = {"initialise", "finalise", "update", "unload"};
        for (int k = 0; k < 4; ++k) {
            const uint32_t begin = rd(mgr + offs[k]);
            const uint32_t end = rd(mgr + offs[k] + 4);
            std::fprintf(stderr, "R22C_STATES %s", names[k]);
            if (begin && end > begin && end - begin <= 12 * 64) {
                for (uint32_t q = begin; q < end; q += 12)
                    std::fprintf(stderr, " %08x:%u", rd(q), rd(rd(q) + 140));
            }
            std::fprintf(stderr, "\n");
        }
        std::fflush(stderr);
    }
}
// rodada24 frente A: snapshot sem sinal (ver r24a_enabled). Linha
// R24A a cada F1_R24A_MS (default 10000); dump completo R24A_THREAD
// quando swap+job congelados >10s ou a cada F1_R24A_DUMP_MS
// (default 60000) p/ ter baseline pre-freeze. utime/hle deltas sao
// desde o dump anterior.
static bool r24a_proc_stat(long host_tid, char& state, uint64_t& utime,
                           uint64_t& stime, long& syscall_nr) {
    state = '?'; utime = stime = 0; syscall_nr = -2;
    char path[96];
    std::snprintf(path, sizeof(path), "/proc/self/task/%ld/stat",
                  host_tid);
    std::FILE* f = std::fopen(path, "r");
    if (!f) return false;
    char buf[1024];
    const size_t n = std::fread(buf, 1, sizeof(buf) - 1, f);
    std::fclose(f);
    if (!n) return false;
    buf[n] = 0;
    char* rp = std::strrchr(buf, ')');
    if (!rp) return false;
    // campos apos comm: state ppid pgrp session tty tpgid flags
    // minflt cminflt majflt cmajflt utime stime ...
    unsigned long long ut = 0, st = 0;
    if (std::sscanf(rp + 2, "%c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %llu %llu",
                    &state, &ut, &st) != 3)
        return false;
    utime = ut; stime = st;
    std::snprintf(path, sizeof(path), "/proc/self/task/%ld/syscall",
                  host_tid);
    f = std::fopen(path, "r");
    if (f) {
        long nr = -2;
        if (std::fscanf(f, "%ld", &nr) == 1) syscall_nr = nr;
        std::fclose(f);
    }
    return true;
}
static void r24a_snapshot_loop() {
    const char* e = std::getenv("F1_R24A_MS");
    const int64_t ms = e && std::atoll(e) > 0 ? std::atoll(e) : 10000;
    const char* de = std::getenv("F1_R24A_DUMP_MS");
    const int64_t dump_ms =
        de && std::atoll(de) > 0 ? std::atoll(de) : 60000;
    const auto t0 = std::chrono::steady_clock::now();
    uint64_t last_progress = ~0ull;
    int64_t progress_since_ms = diag_now_ms();
    int64_t last_dump_ms = 0;
    struct Prev { uint64_t hle = 0, utime = 0, stime = 0; bool set = false; };
    std::unordered_map<uint32_t, Prev> prev;
    for (;;) {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        if (!guest_arena) continue;
        const int64_t now = diag_now_ms();
        const double t = std::chrono::duration<double>(
            std::chrono::steady_clock::now() - t0).count();
        const uint64_t swap =
            diag_swap_count.load(std::memory_order_relaxed);
        const uint64_t job =
            r22c_job_n.load(std::memory_order_relaxed);
        const uint64_t progress = swap + job;
        if (progress != last_progress) {
            last_progress = progress;
            progress_since_ms = now;
        }
        const int64_t frozen_s = (now - progress_since_ms) / 1000;
        uint32_t fence_ptr = 0, fence = 0, next = 0;
        const uint32_t device =
            graphics_user_data.load(std::memory_order_relaxed);
        if (device) {
            (void)guest_arena->read_be32(device + 11024, fence_ptr);
            if (fence_ptr) (void)guest_arena->read_be32(fence_ptr, fence);
            (void)guest_arena->read_be32(device + 11036, next);
        }
        size_t pending_mirrors = 0;
        {
            std::lock_guard lock(pending_fence_mirror_mutex);
            pending_mirrors = pending_fence_mirrors.size();
        }
        std::fprintf(stderr,
            "R24A t=%.0f swap=%llu mgr_n=%llu sched_n=%llu job_n=%llu "
            "opens=%llu frozen_s=%lld fence=%u next=%u backlog=%u "
            "parser_active=%d pending_mirrors=%zu "
            "r24i_exec_max=%u r24i_exec_win=%u r24i_tail_max=%u "
            "r24i_tail_win=%u r24i_framing_n=%llu r24i_skip_n=%llu "
            "q2=%u/%u q3=%u/%u trio:",
            t, static_cast<unsigned long long>(swap),
            static_cast<unsigned long long>(
                r22c_mgr_n.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(
                r22c_sched_n.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(job),
            static_cast<unsigned long long>(
                r22c_opens.load(std::memory_order_relaxed)),
            static_cast<long long>(frozen_s), fence, next,
            segment_parser_backlog(),
            segment_parser_active.load(std::memory_order_relaxed),
            pending_mirrors,
            r24i_fence_max.load(std::memory_order_relaxed),
            r24i_fence_win_max.exchange(0, std::memory_order_relaxed),
            r24i_tail_max.load(std::memory_order_relaxed),
            r24i_tail_win_max.exchange(0, std::memory_order_relaxed),
            static_cast<unsigned long long>(
                r24i_framing_n.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(
                fence_regressive_skips.load(std::memory_order_relaxed)),
            segment_queue_counter(2, 84), segment_queue_counter(2, 88),
            segment_queue_counter(3, 84), segment_queue_counter(3, 88));
        for (auto& slot : r18a_watched) {
            const uint32_t h = slot.load(std::memory_order_relaxed);
            if (h) std::fprintf(stderr, " %08x=%s", h,
                                describe_waitable(get_waitable(h)).c_str());
        }
        std::fprintf(stderr, "\n");
        const bool dump = frozen_s >= 10 ||
                          (dump_ms && now - last_dump_ms >= dump_ms);
        if (!dump) { std::fflush(stderr); continue; }
        last_dump_ms = now;
        // tids vivos: guest_threads + tid1 + tids baixos com HLE.
        std::vector<uint32_t> tids;
        {
            std::lock_guard lock(guest_threads_mutex);
            for (auto& weak : guest_threads)
                if (auto thread = weak.lock();
                    thread && !thread->completed())
                    tids.push_back(thread->id());
        }
        for (uint32_t tid = 1; tid < 256; ++tid)
            if (r24a_threads[tid].hle_count.load(
                    std::memory_order_relaxed) &&
                std::find(tids.begin(), tids.end(), tid) == tids.end())
                tids.push_back(tid);
        std::sort(tids.begin(), tids.end());
        std::fprintf(stderr, "R24A_DUMP t=%.0f frozen_s=%lld threads=%zu\n",
                     t, static_cast<long long>(frozen_s), tids.size());
        for (uint32_t tid : tids) {
            if (tid >= r24a_threads.size()) continue;
            R24aThread& slot = r24a_threads[tid];
            const long host_tid =
                tid < diag_host_tid_by_guest.size()
                    ? diag_host_tid_by_guest[tid].load(
                          std::memory_order_relaxed)
                    : 0;
            char state = '?';
            uint64_t utime = 0, stime = 0;
            long syscall_nr = -2;
            const bool proc_ok = host_tid && r24a_proc_stat(
                host_tid, state, utime, stime, syscall_nr);
            if (!proc_ok && tid != 1) continue;  // tid morto/stale
            const uint64_t hle =
                slot.hle_count.load(std::memory_order_relaxed);
            Prev& pr = prev[tid];
            const uint64_t hle_d = pr.set ? hle - pr.hle : 0;
            const uint64_t utime_d =
                pr.set && proc_ok ? utime - pr.utime : 0;
            const uint64_t stime_d =
                pr.set && proc_ok ? stime - pr.stime : 0;
            pr.hle = hle; pr.utime = utime; pr.stime = stime;
            pr.set = proc_ok || pr.set;
            const int64_t last_hle =
                slot.last_hle_ms.load(std::memory_order_relaxed);
            const int64_t wait_enter =
                slot.wait_enter_ms.load(std::memory_order_relaxed);
            PPCContext* ctx =
                tid < diag_ctx_by_guest.size()
                    ? diag_ctx_by_guest[tid].load(
                          std::memory_order_relaxed)
                    : nullptr;
            const uint32_t ctx_lr = ctx ? uint32_t(ctx->lr) : 0;
            const uint32_t ctx_r1 = ctx ? ctx->r1.u32 : 0;
            Dl_info info{};
            const char* caller_name = "?";
            const uintptr_t caller =
                slot.caller.load(std::memory_order_relaxed);
            if (caller && dladdr(reinterpret_cast<void*>(caller), &info) &&
                info.dli_sname)
                caller_name = info.dli_sname;
            std::fprintf(stderr,
                "R24A_THREAD tid=%u host_tid=%ld proc=%c syscall=%ld "
                "utime_d=%llu stime_d=%llu hle=%llu hle_d=%llu "
                "hle_age_s=%lld last_lr=0x%08x ctx_lr=0x%08x "
                "ctx_r1=0x%08x caller=%s+0x%lx wait_kind=%u wait_age_s=%lld "
                "wait_lr=0x%08x wait_count=%u wait_all=%u wait=[",
                tid, host_tid, proc_ok ? state : '?', syscall_nr,
                static_cast<unsigned long long>(utime_d),
                static_cast<unsigned long long>(stime_d),
                static_cast<unsigned long long>(hle),
                static_cast<unsigned long long>(hle_d),
                static_cast<long long>(
                    last_hle ? (now - last_hle) / 1000 : -1),
                slot.last_lr.load(std::memory_order_relaxed), ctx_lr,
                ctx_r1, caller_name,
                static_cast<unsigned long>(caller),
                slot.wait_kind.load(std::memory_order_relaxed),
                static_cast<long long>(
                    wait_enter ? (now - wait_enter) / 1000 : -1),
                slot.wait_lr.load(std::memory_order_relaxed),
                slot.wait_count.load(std::memory_order_relaxed),
                slot.wait_all.load(std::memory_order_relaxed));
            const uint32_t wc =
                slot.wait_count.load(std::memory_order_relaxed);
            for (uint32_t i = 0; i < wc && i < 8; ++i) {
                const uint32_t label =
                    slot.wait_labels[i].load(std::memory_order_relaxed);
                // handle Nt (0xe000xxxx) descreve; endereco Ke/delay/cs
                // so o valor.
                if ((label & 0xf0000000u) == 0xe0000000u)
                    std::fprintf(stderr, "%s0x%08x:%s", i ? " " : "",
                                 label,
                                 describe_waitable(get_waitable(label))
                                     .c_str());
                else
                    std::fprintf(stderr, "%s0x%08x", i ? " " : "", label);
            }
            std::fprintf(stderr, "] stack:");
            if (ctx_r1 && guest_arena) {
                int shown = 0;
                for (uint32_t off = 0; off < 1024 && shown < 16;
                     off += 4) {
                    uint32_t w = 0;
                    if (!guest_arena->read_be32(ctx_r1 + off, w)) break;
                    if (w >= 0x82000000u && w < 0x84000000u) {
                        std::fprintf(stderr, " +%u=%08x", off, w);
                        ++shown;
                    }
                }
            }
            std::fprintf(stderr, "\n");
        }
        std::fflush(stderr);
    }
}
void stall_diag_loop() {
    const int64_t start_ms = diag_now_ms();
    uint64_t last_progress = 0;
    int64_t last_progress_ms = start_ms;
    int64_t last_log_ms = 0;
    bool stalled = false;
    // rodada13 diag: F1_DIAG_SNAPSHOT_S=N loga o mesmo snapshot a cada N s
    // mesmo com progresso de PM4 (loading com spinner nunca dispara o
    // STALL_DIAG). Default desligado.
    const int64_t snapshot_ms = [] {
        const char* env = std::getenv("F1_DIAG_SNAPSHOT_S");
        return env ? std::atoll(env) * 1000 : int64_t{0};
    }();
    int64_t last_snapshot_ms = start_ms;
    int64_t last_log_summary_ms = start_ms;  // r58 LOG_SUMMARY 10s
    while (guest_runtime_alive.load(std::memory_order_relaxed)) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (!guest_runtime_alive.load(std::memory_order_relaxed)) break;
        const int64_t now = diag_now_ms();
        if (now - last_log_summary_ms >= 10000) {
            last_log_summary_ms = now;
            f1log::print_summary((now - start_ms) / 1000);
        }
        const uint64_t progress =
            diag_pm4_ib.load(std::memory_order_relaxed) +
            diag_pm4_type3.load(std::memory_order_relaxed) +
            diag_swap_count.load(std::memory_order_relaxed);
        if (progress != last_progress) {
            if (stalled)
                std::fprintf(stderr,
                             "STALL_DIAG progress_resumed uptime_s=%lld "
                             "pm4_ib=%llu type3=%llu draws=%llu swaps=%llu\n",
                             static_cast<long long>((now - start_ms) / 1000),
                             static_cast<unsigned long long>(
                                 diag_pm4_ib.load(std::memory_order_relaxed)),
                             static_cast<unsigned long long>(diag_pm4_type3.load(
                                 std::memory_order_relaxed)),
                             static_cast<unsigned long long>(
                                 diag_pm4_draw_packets.load(
                                     std::memory_order_relaxed)),
                             static_cast<unsigned long long>(diag_swap_count.load(
                                 std::memory_order_relaxed)));
            last_progress = progress;
            last_progress_ms = now;
            stalled = false;
            if (!snapshot_ms || now - last_snapshot_ms < snapshot_ms)
                continue;
        } else if (!snapshot_ms || now - last_snapshot_ms < snapshot_ms) {
            if (now - last_progress_ms < 5000 || now - last_log_ms < 5000)
                continue;
        }
        const bool snapshot =
            snapshot_ms && now - last_snapshot_ms >= snapshot_ms;
        if (snapshot) last_snapshot_ms = now;
        last_log_ms = now;
        stalled = !snapshot;
        auto age_s = [now](int64_t last) -> long long {
            return last ? (now - last) / 1000 : -1;
        };
        size_t threads_alive = 0, threads_suspended = 0;
        {
            std::lock_guard lock(guest_threads_mutex);
            for (auto it = guest_threads.begin();
                 it != guest_threads.end();) {
                if (auto thread = it->lock()) {
                    if (!thread->completed()) {
                        ++threads_alive;
                        if (thread->suspend_count()) ++threads_suspended;
                    }
                    ++it;
                } else {
                    it = guest_threads.erase(it);
                }
            }
        }
        std::fprintf(stderr,
                     "STALL_DIAG uptime_s=%lld no_progress_s=%lld "
                     "pm4_ib=%llu ib_dwords=%llu type3=%llu draws=%llu "
                     "swaps=%llu hle=%llu threads_alive=%zu suspended=%zu "
                     "entered=%llu age_s[hle=%lld pm4=%lld draw=%lld "
                     "swap=%lld audio=%lld] wait_polls=%llu "
                     "wait_mem=0x%08x wait_value=0x%08x wait_age_s=%lld "
                     "input_ready=%u xaudio_registered=%u callbacks=%llu "
                     "submits=%llu\n",
                     static_cast<long long>((now - start_ms) / 1000),
                     static_cast<long long>((now - last_progress_ms) / 1000),
                     static_cast<unsigned long long>(
                         diag_pm4_ib.load(std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         diag_pm4_ib_dwords.load(std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         diag_pm4_type3.load(std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         diag_pm4_draw_packets.load(
                             std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         diag_swap_count.load(std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         diag_hle_calls.load(std::memory_order_relaxed)),
                     threads_alive, threads_suspended,
                     static_cast<unsigned long long>(
                         diag_threads_entered.load(
                             std::memory_order_relaxed)),
                     age_s(diag_last_hle_ms.load(std::memory_order_relaxed)),
                     age_s(diag_last_pm4_ms.load(std::memory_order_relaxed)),
                     age_s(diag_last_draw_ms.load(std::memory_order_relaxed)),
                     age_s(diag_last_swap_ms.load(std::memory_order_relaxed)),
                     age_s(diag_last_audio_ms.load(std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         diag_wait_polls.load(std::memory_order_relaxed)),
                     diag_last_wait_addr.load(std::memory_order_relaxed),
                     diag_last_wait_value.load(std::memory_order_relaxed),
                     age_s(diag_last_wait_ms.load(std::memory_order_relaxed)),
                     unsigned(input_ipc.ready.load(
                         std::memory_order_relaxed)),
                     unsigned(xaudio.registered.load(
                         std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         xaudio.callbacks.load(std::memory_order_relaxed)),
                     static_cast<unsigned long long>(
                         xaudio.submits.load(std::memory_order_relaxed)));
        {
            // Top HLE por endereco de retorno (rodada10 diag).
            std::array<std::pair<uint64_t, uintptr_t>, 512> top{};
            size_t n = 0;
            for (auto& slot : diag_hle_slots) {
                const uintptr_t a = slot.addr.load(std::memory_order_relaxed);
                if (a) top[n++] = {slot.count.load(
                    std::memory_order_relaxed), a};
            }
            std::sort(top.begin(), top.begin() + n,
                      [](auto& x, auto& y) { return x.first > y.first; });
            for (size_t i = 0; i < n && i < (f1log::verbose() ? 8u : 3u);
                 ++i) {
                Dl_info info{};
                const char* name = "?";
                uintptr_t offset = 0;
                if (dladdr(reinterpret_cast<void*>(top[i].second), &info)) {
                    if (info.dli_sname) name = info.dli_sname;
                    offset = top[i].second -
                        reinterpret_cast<uintptr_t>(info.dli_fbase);
                }
                std::fprintf(stderr,
                             "STALL_HLE_TOP rank=%zu count=%llu caller=%s+0x%lx\n",
                             i, static_cast<unsigned long long>(top[i].first),
                             name, static_cast<unsigned long>(offset));
            }
        }
        {
            const uint32_t identifier =
                system_gpu_identifier_address.load(std::memory_order_relaxed);
            if (identifier >= 8 && guest_arena) {
                std::fprintf(stderr, "STALL_IDENT_PAGE guest=0x%08x:",
                             identifier - 8);
                for (uint32_t off = 0; off < 0x20; off += 4) {
                    uint32_t v = 0;
                    guest_arena->read_be32(identifier - 8 + off, v);
                    std::fprintf(stderr, " +%02x=%08x", off, v);
                }
                std::fputc('\n', stderr);
            }
        }
        {
            std::lock_guard lock(guest_critical_sections_mutex);
            for (auto& [address, section] : guest_critical_sections) {
                uint32_t owner = 0, recursion = 0, lock_count = 0;
                section->state(owner, recursion, lock_count);
                if (owner)
                    std::fprintf(stderr,
                                 "STALL_CS addr=0x%08x owner_tid=%u "
                                 "recursion=%u lock_count=%d\n",
                                 address, owner, recursion,
                                 static_cast<int32_t>(lock_count));
            }
        }
        if (snapshot && diag_wait_enabled()) {
            // Amostra PC das threads sem HLE ha >5 s (spin guest).
            // rodada15: inclui tids altos (Bink IO/Snd 4993/4994) sem
            // piso de HLE; diag_thread_hle so cobre <256.
            // rodada16 frente A: amostra so threads vivas (a varredura
            // por faixa de tid mirava tids mortos e excluia Bink >=6000).
            std::vector<size_t> alive_tids;
            {
                std::lock_guard lock(guest_threads_mutex);
                for (auto& weak : guest_threads)
                    if (auto thread = weak.lock();
                        thread && !thread->completed())
                        alive_tids.push_back(thread->id());
            }
            // Main (tid1) e outras threads iniciais nao estao em
            // guest_threads; inclui tids baixos com HLE registrado.
            for (size_t tid = 1; tid < diag_thread_hle.size(); ++tid)
                if (diag_thread_hle[tid].count.load(
                        std::memory_order_relaxed) &&
                    std::find(alive_tids.begin(), alive_tids.end(), tid) ==
                        alive_tids.end())
                    alive_tids.push_back(tid);
            for (size_t tid : alive_tids) {
                if (tid >= diag_host_tid_by_guest.size()) continue;
                const long host_tid =
                    diag_host_tid_by_guest[tid].load(
                        std::memory_order_relaxed);
                if (!host_tid) continue;
                const uint64_t before =
                    diag_sample_count[tid].load(std::memory_order_relaxed);
                for (int sample = 0; sample < 3; ++sample) {
                    (void)syscall(SYS_tgkill, getpid(), host_tid, SIGUSR2);
                    std::this_thread::sleep_for(
                        std::chrono::milliseconds(5));
                }
                const uintptr_t sample_pc_addr =
                    diag_sample_pc[tid].load(std::memory_order_relaxed);
                Dl_info info{};
                const char* name = "?";
                const char* file = "?";
                uintptr_t offset = 0;
                if (sample_pc_addr &&
                    dladdr(reinterpret_cast<void*>(sample_pc_addr), &info)) {
                    if (info.dli_sname) name = info.dli_sname;
                    if (info.dli_fname) file = info.dli_fname;
                    offset = sample_pc_addr -
                        reinterpret_cast<uintptr_t>(info.dli_fbase);
                }
                std::fprintf(stderr,
                             "DIAG_WAIT spin_sample tid=%zu host_tid=%ld "
                             "sampled=%llu pc=0x%lx symbol=%s+0x%lx file=%s\n",
                             tid, host_tid,
                             static_cast<unsigned long long>(
                                 diag_sample_count[tid].load(
                                     std::memory_order_relaxed) - before),
                             static_cast<unsigned long>(sample_pc_addr), name,
                             static_cast<unsigned long>(offset), file);
                // rodada16 frente A: cadeia guest (lr + enderecos de
                // codigo na stack) p/ main e threads Bink; leitura sem
                // lock, pode rasgar, serve p/ nomear quem espera quem.
                if ((tid == 1 || tid >= 4000) && guest_arena) {
                    if (PPCContext* gctx = diag_ctx_by_guest[tid].load(
                            std::memory_order_relaxed)) {
                        std::fprintf(stderr,
                                     "DIAG_WAIT guest_stack tid=%zu "
                                     "lr=0x%08llx r1=0x%08x code:",
                                     tid,
                                     static_cast<unsigned long long>(
                                         gctx->lr),
                                     gctx->r1.u32);
                        int shown = 0;
                        for (uint32_t off = 0; off < 2048 && shown < 32;
                             off += 4) {
                            uint32_t w = 0;
                            if (!guest_arena->read_be32(gctx->r1.u32 + off,
                                                        w))
                                break;
                            if (w >= 0x82000000u && w < 0x84000000u) {
                                std::fprintf(stderr, " +%u=%08x", off, w);
                                ++shown;
                            }
                        }
                        std::fprintf(stderr, "\n");
                    }
                }
            }
            std::fflush(stderr);
        }
        if (snapshot) {
            // HLE por thread: count/idade do ultimo HLE separam thread
            // ativa ou em spin-com-HLE de thread estacionada/sem HLE.
            for (size_t tid = 1; tid < diag_thread_hle.size(); ++tid) {
                auto& slot = diag_thread_hle[tid];
                const uint64_t count =
                    slot.count.load(std::memory_order_relaxed);
                if (!count) continue;
                Dl_info info{};
                const char* name = "?";
                uintptr_t offset = 0;
                const uintptr_t caller =
                    slot.caller.load(std::memory_order_relaxed);
                if (caller &&
                    dladdr(reinterpret_cast<void*>(caller), &info)) {
                    if (info.dli_sname) name = info.dli_sname;
                    offset = caller -
                        reinterpret_cast<uintptr_t>(info.dli_fbase);
                }
                std::fprintf(stderr,
                             "DIAG_SNAPSHOT_THREAD tid=%zu hle=%llu "
                             "last_hle_age_s=%lld caller=%s+0x%lx\n",
                             tid, static_cast<unsigned long long>(count),
                             age_s(slot.last_ms.load(
                                 std::memory_order_relaxed)),
                             name, static_cast<unsigned long>(offset));
            }
        }
        std::fflush(stderr);
    }
}

}  // namespace v197

// rodada10: KTHREAD+0x58 (KernelTime, em ticks do clock interrupt) nunca
// avancava: o poll de fence do D3D guest (sub_82B1A4A0) le esse campo como
// timestamp, elapsed=0 < threshold=1, retorna "pending" para sempre e a
// thread de render gira sem chamar HLE (PM4 travado em 15 IB). O kernel
// real incrementa KernelTime a cada tick; aqui um updater escreve o tick
// decorrido (1 tick = 1 ms; threshold do fence = 5000 ticks) no KTHREAD de cada thread guest + main.
static void kthread_tick_loop() {
    const auto start = std::chrono::steady_clock::now();
    while (guest_runtime_alive.load(std::memory_order_relaxed)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        if (!guest_arena) continue;
        const uint32_t tick = static_cast<uint32_t>(
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - start).count());
        guest_arena->write_be32(0x00011000 + 0x58, tick);
        std::lock_guard lock(guest_threads_mutex);
        for (auto& weak : guest_threads) {
            if (auto thread = weak.lock())
                guest_arena->write_be32(thread->thread_record() + 0x58, tick);
        }
    }
}

static void f1_v197_start_stall_diag() {
    static std::atomic<bool> started{false};
    if (started.exchange(true, std::memory_order_relaxed)) return;
    diag_sample_install();
    std::thread(v197::stall_diag_loop).detach();
    if (r22c_enabled()) std::thread(v197::r22c_snapshot_loop).detach();
    if (r24a_enabled()) std::thread(v197::r24a_snapshot_loop).detach();
    std::thread(kthread_tick_loop).detach();
}

void __imp__XamInputGetState(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // v197: controle real via IPC (input.state); ausente/invalido = neutro
    // conectado, como no v194. XINPUT_STATE BE, packet so muda com o estado.
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    const uint32_t state = ctx.r5.u32;
    if (!state || !guest_arena->is_accessible(state, 16, PROT_WRITE)) {
        ctx.r3.u64 = 87;
        return;
    }
    const f1_pure::InputState current = v197::input_ipc_poll();
    uint32_t packet;
    {
        std::lock_guard lock(v197::input_ipc.state_mutex);
        if (!f1_pure::input_control_equal(v197::input_ipc.last, current)) {
            v197::input_ipc.last = current;
            ++v197::input_ipc.packet;
            const bool non_neutral =
                current.buttons || current.lt || current.rt || current.lx ||
                current.ly || current.rx || current.ry;
            if (non_neutral && !v197::input_ipc.first_non_neutral_logged) {
                v197::input_ipc.first_non_neutral_logged = true;
                std::fprintf(stderr,
                             "INPUT_IPC first_non_neutral buttons=0x%04x "
                             "lt=%u rt=%u lx=%d ly=%d rx=%d ry=%d\n",
                             current.buttons, current.lt, current.rt,
                             current.lx, current.ly, current.rx, current.ry);
                std::fflush(stderr);
            }
        }
        packet = v197::input_ipc.packet;
    }
    f1_pure::write_xinput_state_be(guest_arena->base() + state, packet,
                                   current);
    // rodada17 frente C diag (F1_DIAG_INPUT=1): quem le input, com que
    // frequencia e se ve os botoes injetados (skip do attract). Log a
    // cada 600 polls + toda transicao nao-neutra; default desligado.
    static const bool diag_input = [] {
        const char* e = std::getenv("F1_DIAG_INPUT");
        return e && std::strcmp(e, "0") != 0;
    }();
    if (diag_input) {
        static std::atomic<uint64_t> polls{0};
        static std::atomic<uint32_t> last_buttons{0};
        const uint64_t n = polls.fetch_add(1, std::memory_order_relaxed) + 1;
        const uint32_t prev =
            last_buttons.exchange(current.buttons, std::memory_order_relaxed);
        if (n % 600 == 0 || (current.buttons && current.buttons != prev)) {
            std::fprintf(stderr,
                         "INPUT_DIAG poll=%llu buttons=0x%04x packet=%u "
                         "flags_r4=0x%x lr=0x%08llx tid=%u swap=%llu\n",
                         static_cast<unsigned long long>(n), current.buttons,
                         packet, ctx.r4.u32,
                         static_cast<unsigned long long>(ctx.lr),
                         f1_thread_runtime::GuestThread::current_thread_id(),
                         static_cast<unsigned long long>(
                             diag_swap_count.load(std::memory_order_relaxed)));
            std::fflush(stderr);
        }
    }
    ctx.r3.u64 = 0;
}

static std::mutex notify_startup_mutex;
static bool notify_startup_sent = false;

void __imp__XamNotifyCreateListener(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // rodada13: assinatura (u64 mask, u32 max_version). No PPC Xenon o
    // u64 vai inteiro em r3 e o proximo arg em r4 — prova no guest:
    // wrapper sub_82AF8E18 faz "li r4,10; b XamNotifyCreateListener"
    // com a mask ja em r3, e call site direto faz r3=5/r4=10. O decode
    // anterior (r3<<32|r4, max=r5) transformava mask=0xef/max=10 em
    // mask=0xef0000000a/max=lixo(r5): mask&1 nunca casava, startup
    // nunca era enviado e enqueue rejeitava todo id de area 0.
    const uint64_t mask = ctx.r3.u64;
    const uint32_t max_version = std::min(ctx.r4.u32, 10u);
    auto listener = std::make_shared<f1_thread_runtime::NotifyListenerObject>(
        mask, max_version);
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(listener));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle) {
        ctx.r3.u64 = 0;
        return;
    }

    bool send_startup = false;
    if (mask & 1u) {
        std::lock_guard lock(notify_startup_mutex);
        if (!notify_startup_sent) {
            notify_startup_sent = true;
            send_startup = true;
        }
    }
    uint32_t startup_enqueued = 0;
    if (send_startup) {
        for (const auto& [event_id, data] : std::array<std::pair<uint32_t, uint32_t>, 8>{{
                 {0x09, 1}, {0x09, 0}, {0x0A, 1}, {0x0A, 1},
                 {0x12, 0}, {0x12, 0}, {0x13, 0}, {0x13, 0}}})
            startup_enqueued += listener->enqueue(event_id, data) ? 1 : 0;
        if (startup_enqueued) wait_multi_notify(listener.get());
    }
    std::fprintf(stderr,
        "XamNotifyCreateListener mask=0x%016llx max-version=%u -> handle=0x%08x startup=%u enqueued=%u tid=%u lr=0x%08llx\n",
        static_cast<unsigned long long>(mask), max_version, handle, send_startup,
        startup_enqueued,
        f1_thread_runtime::GuestThread::current_thread_id(),
        static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = handle;
}

void __imp__XNotifyGetNext(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle = ctx.r3.u32;
    const uint32_t match_id = ctx.r4.u32;
    const uint32_t id_out = ctx.r5.u32;
    const uint32_t data_out = ctx.r6.u32;
    if (!id_out || id_out % 4 || id_out > UINT32_MAX - 3 ||
        !guest_arena->is_accessible(id_out, 4, PROT_WRITE) ||
        (data_out && (data_out % 4 || data_out > UINT32_MAX - 3 ||
                      !guest_arena->is_accessible(data_out, 4, PROT_WRITE)))) {
        ctx.r3.u64 = 0;
        return;
    }
    auto base_waitable = get_waitable(handle);
    auto listener = std::dynamic_pointer_cast<f1_thread_runtime::NotifyListenerObject>(
        base_waitable);
    if (!listener) {
        (void)guest_arena->write_be32(id_out, 0);
        if (data_out) (void)guest_arena->write_be32(data_out, 0);
        ctx.r3.u64 = 0;
        return;
    }
    f1_thread_runtime::NotifyListenerObject::Notification notification{};
    const bool found = listener->dequeue(match_id, notification);
    if (!guest_arena->write_be32(id_out, found ? notification.id : 0) ||
        (data_out && !guest_arena->write_be32(data_out, found ? notification.data : 0))) {
        ctx.r3.u64 = 0;
        return;
    }
    // rodada13 diag: entrega de notificacao e rara e discriminante
    // (quem consome signin/ui/storage e com que id/data); miss e poll
    // quente e nao loga.
    if (found)
        std::fprintf(stderr,
            "XNOTIFY_GETNEXT handle=0x%08x match=0x%08x -> id=0x%08x "
            "data=0x%08x tid=%u lr=0x%08llx\n",
            handle, match_id, notification.id, notification.data,
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = found ? 1 : 0;
}

void __imp__XGetGameRegion(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = xex_region_mask;
    std::fprintf(stderr, "XGetGameRegion from original XEX security info -> 0x%08x\n",
        xex_region_mask);
}

void __imp__KeQueryPerformanceFrequency(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    constexpr uint64_t frequency =
        uint64_t(std::chrono::steady_clock::period::den) /
        uint64_t(std::chrono::steady_clock::period::num);
    ctx.r3.u64 = uint32_t(frequency); // Xenia returns its guest tick frequency as DWORD.
}

void __imp__NtCreateEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t output = ctx.r3.u32;
    const uint32_t attributes = ctx.r4.u32;
    const uint32_t event_type = ctx.r5.u32;
    const uint32_t initial_state = ctx.r6.u32;
    if (attributes || event_type > 1 || initial_state > 1 || output % 4 ||
        output > UINT32_MAX - 3 || !guest_arena->is_accessible(output, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    auto object = std::make_shared<f1_thread_runtime::EventObject>(
        event_type == 0, initial_state != 0);
    const uint32_t id = diagnostic_handles.insert(
        std::shared_ptr<f1_thread_runtime::Waitable>(object));
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle || !guest_arena->write_be32(output, handle)) {
        if (id) diagnostic_handles.close(id);
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    {
        static std::atomic<uint64_t> log_n{0};
        if (diag_hotlog_due(log_n))
            std::fprintf(stderr, "NtCreateEvent type=%u initial=%u -> handle=0x%08x tid=%u lr=0x%08llx out=0x%08x\n",
                event_type, initial_state, handle,
                f1_thread_runtime::GuestThread::current_thread_id(),
                static_cast<unsigned long long>(ctx.lr), output);
    }
    if (r18a_enabled() && (handle & 0xffffu) >= 0x180u &&
        (handle & 0xffffu) <= 0x1a0u) {
        char tag[64];
        std::snprintf(tag, sizeof(tag), "NtCreateEvent handle=0x%08x",
                      handle);
        r18a_dump_stack(tag, ctx.r1.u32);
    }
    ctx.r3.u64 = 0;
}
void __imp__NtSetEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle = ctx.r3.u32;
    auto object = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(get_waitable(handle));
    if (!object) { std::fprintf(stderr, "TRACE_EVENT op=NtSetEvent handle=0x%08x status=0xc0000008 tid=%u lr=0x%08llx\n", handle, f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr)); ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r4.u32 && !guest_arena->is_accessible(ctx.r4.u32, 4, PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    const bool previous = object->set();
    wait_multi_notify(object.get());
    if (r18a_enabled() && r18a_is_watched(handle)) {
        static std::atomic<uint64_t> set_n{0};
        const uint64_t n = set_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (n <= 20 || n % 60 == 0) {
            std::fprintf(stderr,
                         "R18A NtSetEvent watched n=%llu handle=0x%08x "
                         "previous=%u tid=%u lr=0x%08llx swap=%llu ms=%lld\n",
                         static_cast<unsigned long long>(n), handle,
                         previous ? 1u : 0u,
                         f1_thread_runtime::GuestThread::current_thread_id(),
                         static_cast<unsigned long long>(ctx.lr),
                         static_cast<unsigned long long>(
                             diag_swap_count.load(std::memory_order_relaxed)),
                         static_cast<long long>(diag_now_ms()));
            std::fflush(stderr);
            if (n <= 3) r18a_dump_stack("NtSetEvent watched", ctx.r1.u32);
        }
    }
    if (ctx.r4.u32 && !guest_arena->write_be32(ctx.r4.u32, previous ? 1u : 0u)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    { static std::atomic<uint64_t> log_n{0}; if (diag_wait_enabled() || diag_hotlog_due(log_n)) std::fprintf(stderr, "TRACE_EVENT op=NtSetEvent handle=0x%08x object=%p previous=%u signaled=%u status=0 tid=%u lr=0x%08llx\n", handle, static_cast<void*>(object.get()), previous ? 1u : 0u, object->is_set() ? 1u : 0u, f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr));
 }    ctx.r3.u64 = 0;
}
void __imp__NtClearEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto object = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(get_waitable(ctx.r3.u32));
    if (!object) { ctx.r3.u64 = 0xC0000008; return; }
    object->reset();
    { static std::atomic<uint64_t> log_n{0}; if (diag_wait_enabled() || diag_hotlog_due(log_n)) std::fprintf(stderr, "TRACE_EVENT op=NtClearEvent handle=0x%08x status=0 tid=%u lr=0x%08llx\n", ctx.r3.u32, f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr));
 }    ctx.r3.u64 = 0;
}
void __imp__KeSetEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (address > UINT32_MAX - 7 ||
        !guest_arena->is_accessible(address, 8, PROT_READ | PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::shared_ptr<f1_thread_runtime::EventObject> event;
    {
        std::lock_guard lock(guest_inline_events_mutex);
        auto& slot = guest_inline_events[address];
        if (!slot) {
            uint32_t state = 0;
            if (!guest_arena->read_be32(address + 4, state)) { ctx.r3.u64 = 0xC000000D; return; }
            const bool manual = guest_arena->base()[address] != 1;
            slot = std::make_shared<f1_thread_runtime::EventObject>(manual, state != 0);
        }
        event = slot;
    }
    const bool previous = event->set();
    wait_multi_notify(event.get());
    { static std::atomic<uint64_t> log_n{0}; if (diag_wait_enabled() || diag_hotlog_due(log_n)) std::fprintf(stderr, "TRACE_EVENT op=KeSetEvent address=0x%08x previous=%u guest_state_before=0x%08x tid=%u lr=0x%08llx\n", address, previous ? 1u : 0u, guest_arena->base()[address+4]*0x1000000u | guest_arena->base()[address+5]*0x10000u | guest_arena->base()[address+6]*0x100u | guest_arena->base()[address+7], f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr));
 }    if (!guest_arena->write_be32(address + 4, 1)) { ctx.r3.u64 = 0xC000000D; return; }
    ctx.r3.u64 = previous ? 1 : 0;
}
void __imp__KeResetEvent(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (address > UINT32_MAX - 7 ||
        !guest_arena->is_accessible(address, 8, PROT_READ | PROT_WRITE)) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    std::shared_ptr<f1_thread_runtime::EventObject> event;
    {
        std::lock_guard lock(guest_inline_events_mutex);
        auto& slot = guest_inline_events[address];
        if (!slot) {
            uint32_t state = 0;
            if (!guest_arena->read_be32(address + 4, state)) { ctx.r3.u64 = 0xC000000D; return; }
            const bool manual = guest_arena->base()[address] != 1;
            slot = std::make_shared<f1_thread_runtime::EventObject>(manual, state != 0);
        }
        event = slot;
    }
    const bool previous = event->reset();
    { static std::atomic<uint64_t> log_n{0}; if (diag_wait_enabled() || diag_hotlog_due(log_n)) std::fprintf(stderr, "TRACE_EVENT op=KeResetEvent address=0x%08x previous=%u guest_state_before=0x%08x tid=%u lr=0x%08llx\n", address, previous ? 1u : 0u, guest_arena->base()[address+4]*0x1000000u | guest_arena->base()[address+5]*0x10000u | guest_arena->base()[address+6]*0x100u | guest_arena->base()[address+7], f1_thread_runtime::GuestThread::current_thread_id(), static_cast<unsigned long long>(ctx.lr));
 }    if (!guest_arena->write_be32(address + 4, 0)) { ctx.r3.u64 = 0xC000000D; return; }
    ctx.r3.u64 = previous ? 1 : 0;
}
void __imp__KeQuerySystemTime(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    if (!guest_arena || address % alignof(uint32_t) || address > UINT32_MAX - 7 ||
        !guest_arena->is_accessible(address, 8, PROT_WRITE)) {
        std::fprintf(stderr, "Invalid KeQuerySystemTime output pointer: 0x%08x\n", address);
        std::exit(78);
    }
    constexpr uint64_t nt_epoch_ticks = 116444736000000000ull;
    const auto unix_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    const uint64_t nt_ticks = nt_epoch_ticks + uint64_t(unix_ns / 100);
    if (!guest_arena->write_be32(address, uint32_t(nt_ticks >> 32)) ||
        !guest_arena->write_be32(address + 4, uint32_t(nt_ticks))) {
        std::fprintf(stderr, "Could not write KeQuerySystemTime output at 0x%08x\n", address);
        std::exit(78);
    }
}

void __imp__KeTlsAlloc(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    std::lock_guard lock(tls_slots_mutex);
    for (uint32_t slot = 0; slot < tls_slot_count; ++slot) {
        if (tls_slots[slot]) continue;
        if (!clear_tls_slot_for_all_threads(slot)) {
            ctx.r3.u64 = UINT32_MAX;
            return;
        }
        tls_slots[slot] = true;
        tls_slot_mask[slot >> 6].fetch_or(uint64_t{1} << (slot & 63),
                                          std::memory_order_release);
        ctx.r3.u64 = slot;
        return;
    }
    ctx.r3.u64 = UINT32_MAX;
}

void __imp__KeTlsFree(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t slot = ctx.r3.u32;
    std::lock_guard lock(tls_slots_mutex);
    if (slot >= tls_slot_count || slot >= tls_slots.size() || !tls_slots[slot]) {
        ctx.r3.u64 = 0;
        return;
    }
    tls_slots[slot] = false;
    tls_slot_mask[slot >> 6].fetch_and(~(uint64_t{1} << (slot & 63)),
                                       std::memory_order_release);
    (void)clear_tls_slot_for_all_threads(slot);
    ctx.r3.u64 = 1;
}

void __imp__KeTlsGetValue(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t slot = ctx.r3.u32;
    if (r58_hle_fast_on() && guest_arena && r58_tls_slot_live(slot)) {
        const uint32_t address =
            current_tls_dynamic_address() + slot * 4;
        if (address && !(address & 3u)) {
            ctx.r3.u64 = r58_direct_read_be32(address);
            return;
        }
    }
    std::lock_guard lock(tls_slots_mutex);
    uint32_t value = 0;
    if (slot >= tls_slot_count || slot >= tls_slots.size() || !tls_slots[slot] ||
        !guest_arena->read_be32(current_tls_dynamic_address() + slot * 4, value)) value = 0;
    ctx.r3.u64 = value;
}

void __imp__KeTlsSetValue(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t slot = ctx.r3.u32;
    const uint32_t value = ctx.r4.u32;
    if (r58_hle_fast_on() && guest_arena && r58_tls_slot_live(slot)) {
        const uint32_t address =
            current_tls_dynamic_address() + slot * 4;
        if (address && !(address & 3u)) {
            r58_direct_write_be32(address, value);
            ctx.r3.u64 = 1;
            return;
        }
    }
    std::lock_guard lock(tls_slots_mutex);
    ctx.r3.u64 = slot < tls_slot_count && slot < tls_slots.size() && tls_slots[slot] &&
        guest_arena->write_be32(current_tls_dynamic_address() + slot * 4, value) ? 1 : 0;
}

void __imp__NtAllocateVirtualMemory(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (!memory_imports) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    memory_imports->NtAllocateVirtualMemory(ctx);
}

void __imp__MmGetPhysicalAddress(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const auto physical = physical_memory
        ? physical_memory->physical_address(ctx.r3.u32, 1) : std::nullopt;
    if (!physical) {
        std::fprintf(stderr, "MmGetPhysicalAddress rejected untracked guest address 0x%08x\n",
                     ctx.r3.u32);
        ctx.r3.u64 = 0;
        return;
    }
    ctx.r3.u64 = *physical;
}

void __imp__VdInitializeRingBuffer(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (!graphics_device || ctx.r4.u32 > 23) {
        std::fprintf(stderr, "VdInitializeRingBuffer invalid device/size (phys=0x%08x log2=%u)\n",
                     ctx.r3.u32, ctx.r4.u32);
        return;
    }
    const uint32_t bytes = uint32_t{1} << (ctx.r4.u32 + 3);
    const auto guest_address = physical_memory
        ? physical_memory->guest_address_from_physical(ctx.r3.u32, bytes, true)
        : std::nullopt;
    std::string error;
    if (!guest_address || !graphics_device->initialize_ring(*guest_address,
                                                             ctx.r4.u32, error)) {
        std::fprintf(stderr, "VdInitializeRingBuffer failed: phys=0x%08x bytes=0x%x %s\n",
                     ctx.r3.u32, bytes, error.c_str());
        return;
    }
    active_guest_ring_address = *guest_address;
    active_guest_ring_bytes = bytes;
    std::fprintf(stderr,
        "VdInitializeRingBuffer phys=0x%08x guest=0x%08x bytes=0x%x log2=%u\n",
        ctx.r3.u32, *guest_address, bytes, ctx.r4.u32);
}

void __imp__VdEnableRingBufferRPtrWriteBack(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const auto guest_address = physical_memory
        ? physical_memory->guest_address_from_physical(ctx.r3.u32, 4, true)
        : std::nullopt;
    std::string error;
    if (!graphics_device || !guest_address ||
        !graphics_device->enable_rptr_writeback(*guest_address, ctx.r4.u32, error))
        std::fprintf(stderr, "VdEnableRingBufferRPtrWriteBack failed: phys=0x%08x log2=%u %s\n",
                     ctx.r3.u32, ctx.r4.u32, error.c_str());
    else
        std::fprintf(stderr,
                     "VdEnableRingBufferRPtrWriteBack phys=0x%08x guest=0x%08x log2=%u\n",
                     ctx.r3.u32, *guest_address, ctx.r4.u32);
}

void __imp__VdSetGraphicsInterruptCallback(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t callback = ctx.r3.u32;
    const uint32_t user_data = ctx.r4.u32;
    std::fprintf(stderr,
        "VdSetGraphicsInterruptCallback callback=0x%08x user_data=0x%08x\n",
        callback, user_data);
    if (callback && !ppc_diagnostic::valid_target(callback)) {
        std::fprintf(stderr, "VdSetGraphicsInterruptCallback invalid target 0x%08x\n",
                     callback);
        return;
    }
    {
        std::lock_guard lock(graphics_callback_mutex);
        graphics_callback_address = callback;
    }
    graphics_user_data.store(user_data, std::memory_order_relaxed);
    if (graphics_device) {
        graphics_device->set_graphics_interrupt_dispatcher(
            callback ? std::function<void(uint32_t, uint32_t, uint32_t)>(
                dispatch_guest_graphics_interrupt) :
                std::function<void(uint32_t, uint32_t, uint32_t)>{}, user_data);
    }
    // rodada13: vblank source=0 a 60 Hz enquanto houver callback
    // (conclusao de apresentacao; ver graphics_vblank_loop).
    if (callback) start_graphics_vblank();
}

void __imp__VdInitializeEngines(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const bool mapped_microcode = guest_arena &&
        guest_arena->is_accessible(ctx.r6.u32, 4, PROT_READ) &&
        guest_arena->is_accessible(ctx.r7.u32, 4, PROT_READ);
    std::string error;
    if (!mapped_microcode || !graphics_device ||
        !graphics_device->initialize_software_engines(ctx.r6.u32, ctx.r7.u32,
                                                       error)) {
        std::fprintf(stderr,
            "VdInitializeEngines cannot start software PM4 engines PFP=0x%08x ME=0x%08x mapped=%u: %s\n",
            ctx.r6.u32, ctx.r7.u32, mapped_microcode ? 1u : 0u,
            mapped_microcode ? error.c_str() : "guest microcode address is unreadable");
        _Exit(78);
    }
    std::fprintf(stderr,
        "VdInitializeEngines started software PM4 command engines for PFP=0x%08x ME=0x%08x; firmware is not executed, unsupported PM4 still fails\n",
        ctx.r6.u32, ctx.r7.u32);
    ctx.r3.u64 = 1;
}

void __imp__ExGetXConfigSetting(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint16_t category = uint16_t(ctx.r3.u32);
    const uint16_t setting = uint16_t(ctx.r4.u32);
    const uint32_t buffer = ctx.r5.u32;
    const uint16_t buffer_size = uint16_t(ctx.r6.u32);
    const uint32_t required_size_address = ctx.r7.u32;
    constexpr uint32_t status_invalid_category = 0xC00000EF;
    constexpr uint32_t status_invalid_setting = 0xC00000F0;
    constexpr uint32_t status_invalid_buffer = 0xC00000F1;
    constexpr uint32_t status_buffer_too_small = 0xC0000023;

    uint8_t value[4]{};
    uint16_t value_size = 0;
    uint32_t dword_value = 0;
    bool recognized_category = true;
    bool recognized_setting = true;
    if (category == 0x0002 && setting == 0x0002) {
        value_size = 4; dword_value = 0x00001000; // XCONFIG_SECURED_AV_REGION
    } else if (category == 0x0003) {
        if (setting >= 0x0001 && setting <= 0x0007) {
            value_size = 4; dword_value = 0; // timezone values (Xenia default)
        } else if (setting == 0x0009) {
            value_size = 4; dword_value = 1; // XCONFIG_USER_LANGUAGE, English default
        } else if (setting == 0x000A) {
            value_size = 4; dword_value = 0x00040000; // XCONFIG_USER_VIDEO_FLAGS
        } else if (setting == 0x000C) {
            value_size = 4; dword_value = 0; // XCONFIG_USER_RETAIL_FLAGS
        } else if (setting == 0x000E) {
            value_size = 1; value[0] = 103; // XCONFIG_USER_COUNTRY, US default
        } else {
            recognized_setting = false;
        }
    } else {
        recognized_category = false;
    }

    uint32_t status = 0;
    if (!recognized_category) status = status_invalid_category;
    else if (!recognized_setting) status = status_invalid_setting;
    else {
        if (value_size == 4) {
            value[0] = uint8_t(dword_value >> 24);
            value[1] = uint8_t(dword_value >> 16);
            value[2] = uint8_t(dword_value >> 8);
            value[3] = uint8_t(dword_value);
        }
        if (buffer) {
            if (buffer_size < value_size) {
                status = status_buffer_too_small;
            } else if (!guest_arena ||
                       !guest_arena->is_accessible(buffer, value_size, PROT_WRITE) ||
                       !guest_arena->write_bytes(buffer, value, value_size)) {
                status = status_invalid_buffer;
            }
        } else if (buffer_size) {
            status = status_invalid_buffer;
        }
    }

    if (required_size_address && guest_arena) {
        const uint8_t size_bytes[2] = {uint8_t(value_size >> 8), uint8_t(value_size)};
        if (!guest_arena->write_bytes(required_size_address, size_bytes, sizeof(size_bytes)))
            status = status_invalid_buffer;
    }
    if (F1_LOG_DUE("hle_create", 10, 1000))
    std::fprintf(stderr,
        "ExGetXConfigSetting category=0x%04x setting=0x%04x buffer=0x%08x size=%u required=0x%08x -> status=0x%08x value_size=%u\n",
        category, setting, buffer, buffer_size, required_size_address, status, value_size);
    ctx.r3.u64 = status;
}

void __imp__KeInitializeDpc(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    const uint32_t routine = ctx.r4.u32;
    const uint32_t context = ctx.r5.u32;
    if (!guest_arena || (address & 3u) || !routine ||
        !ppc_diagnostic::valid_target(routine) ||
        !guest_arena->is_accessible(address, 32, PROT_WRITE)) {
        std::fprintf(stderr,
            "KeInitializeDpc invalid dpc=0x%08x routine=0x%08x context=0x%08x\n",
            address, routine, context);
        _Exit(78);
    }
    uint8_t bytes[32]{};
    auto put_be32 = [](uint8_t* out, uint32_t value) {
        out[0] = uint8_t(value >> 24);
        out[1] = uint8_t(value >> 16);
        out[2] = uint8_t(value >> 8);
        out[3] = uint8_t(value);
    };
    // 32-bit Xbox KDPC: type/importance/number, self-linked LIST_ENTRY,
    // DeferredRoutine, DeferredContext, two system arguments and DpcData.
    put_be32(bytes, 0x13010000u);
    put_be32(bytes + 4, address + 4);
    put_be32(bytes + 8, address + 4);
    put_be32(bytes + 12, routine);
    put_be32(bytes + 16, context);
    if (!guest_arena->write_bytes(address, bytes, sizeof(bytes))) {
        std::fprintf(stderr, "KeInitializeDpc could not write guest KDPC 0x%08x\n",
                     address);
        _Exit(78);
    }
    std::fprintf(stderr,
        "KeInitializeDpc dpc=0x%08x routine=0x%08x context=0x%08x\n",
        address, routine, context);
}

void __imp__KiApcNormalRoutineNop(PPCContext&, uint8_t*) {
    thread_checkpoint();
    // Xbox kernel export intentionally used as an empty APC normal routine.
}

void __imp__VdSetSystemCommandBufferGpuIdentifierAddress(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    system_gpu_identifier_address.store(ctx.r3.u32,
                                        std::memory_order_relaxed);
    if (graphics_device && ctx.r3.u32 >= 8)
        graphics_device->set_system_command_buffer_page(
            (ctx.r3.u32 - 8) & 0x1FFFFFFFu);
    std::fprintf(stderr,
        "VdSetSystemCommandBufferGpuIdentifierAddress value=0x%08x\n",
        ctx.r3.u32);
}

void __imp__ExRegisterTitleTerminateNotification(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    constexpr uint32_t registration_size = 16;
    const uint32_t registration = ctx.r3.u32;
    const bool create = ctx.r4.u32 != 0;
    uint32_t callback = 0;
    uint32_t priority = 0;
    if (!guest_arena || (registration & 3u) ||
        registration > UINT32_MAX - registration_size ||
        !guest_arena->is_accessible(registration, 8, PROT_READ) ||
        !guest_arena->read_be32(registration, callback) ||
        !guest_arena->read_be32(registration + 4, priority) ||
        !ppc_diagnostic::valid_target(callback)) {
        std::fprintf(stderr,
            "ExRegisterTitleTerminateNotification invalid registration=0x%08x create=%u callback=0x%08x priority=%u\n",
            registration, create ? 1u : 0u, callback, priority);
        _Exit(78);
    }
    std::lock_guard lock(title_termination_mutex);
    if (create) {
        title_termination_callbacks[callback] = priority;
    } else {
        title_termination_callbacks.erase(callback);
    }
}

void __imp__VdShutdownEngines(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (graphics_device) graphics_device->shutdown();
    ctx.r3.u64 = 0;
}

void __imp__MmFreePhysicalMemory(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t type = ctx.r3.u32;
    const uint32_t address = ctx.r4.u32;
    const auto allocation = physical_memory ? physical_memory->allocation_identity(address) : std::nullopt;
    const bool released = physical_memory && physical_memory->release(address);
    // The current title trace frees 4 KiB physical pages; this probe observes, but does not erase,
    // host event identities that might survive release/reallocation.
    if (released) trace_inline_events_in_range("free-4k-page", address, 0x1000);
    if (!released || F1_LOG_DUE("hle_mmfree", 5, 1000))
    std::fprintf(stderr,
        "MmFreePhysicalMemory type=0x%08x base=0x%08x allocation_id=%s%llu -> %s\n",
        type, address, allocation ? "" : "none/", allocation ? static_cast<unsigned long long>(allocation->id) : 0ull,
        released ? "released" : "rejected (not a live tracked allocation)");
}

void __imp__MmAllocatePhysicalMemoryEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (!physical_memory) { ctx.r3.u64 = 0; return; }
    const uint32_t flags = ctx.r3.u32;
    const uint32_t size = ctx.r4.u32;
    const uint32_t protection = ctx.r5.u32;
    const uint32_t min_physical = ctx.r6.u32;
    const uint32_t max_physical = ctx.r7.u32;
    const uint32_t alignment = ctx.r8.u32;
    const auto address = physical_memory->allocate(flags, size, protection,
        min_physical, max_physical, alignment);
    if (address) {
        const uint64_t tracked_size = (uint64_t(size) + 0xFFFu) & ~uint64_t(0xFFFu);
        trace_inline_events_in_range("allocate", *address, tracked_size);
    }
    const auto allocation = address && physical_memory
        ? physical_memory->allocation_identity(*address) : std::nullopt;
    {
        static std::atomic<uint64_t> log_n{0};
        if (diag_hotlog_due(log_n))
            std::fprintf(stderr,
                "MmAllocatePhysicalMemoryEx flags=0x%08x size=0x%08x protect=0x%08x range=0x%08x-0x%08x align=0x%08x -> 0x%08x allocation_id=%s%llu\n",
                flags, size, protection, min_physical, max_physical, alignment, address.value_or(0),
                allocation ? "" : "none/", allocation ? static_cast<unsigned long long>(allocation->id) : 0ull);
    }
    ctx.r3.u64 = address.value_or(0);
}

void __imp__NtFreeVirtualMemory(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    if (!memory_imports) {
        ctx.r3.u64 = 0xC000000D;
        return;
    }
    uint32_t freed_address = 0, freed_size = 0;
    if (guest_arena && guest_arena->read_be32(ctx.r3.u32, freed_address) &&
        guest_arena->read_be32(ctx.r4.u32, freed_size) &&
        (freed_address & ~uint32_t(0xfff)) == 0x34dfc000) {
        std::fprintf(stderr, "NtFreeVirtualMemory target-page address=0x%08x size=0x%08x type=0x%08x\n",
                     freed_address, freed_size, ctx.r5.u32);
    }
    memory_imports->NtFreeVirtualMemory(ctx);
}

void __imp__RtlImageXexHeaderField(PPCContext& ctx, uint8_t* base) {
    using namespace guest_module;
    if (ctx.r3.u32 != header) {
        std::fprintf(stderr, "Unrecognized executable header address: 0x%08x\n", ctx.r3.u32);
        std::exit(78);
    }
    const uint32_t key = ctx.r4.u32;
    const auto* bytes = base + header;
    const uint32_t count = be32(bytes + 20);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t offset = 24 + 8 * i;
        if (be32(bytes + offset) != key) continue;
        if ((key & 0xff) == 1) {
            ctx.r3.u64 = header + offset + 4;
            return;
        }
        // v194: demais formatos guardam offset dos dados no header.
        ctx.r3.u64 = header + guest_module::be32(bytes + offset + 4);
        return;
    }
    ctx.r3.u64 = 0; // The field is absent from the real optional-header table.
}


// ================= v194: implementacoes HLE =================
// ---- File IO (antes: trap noreturn; nenhum arquivo do jogo abria) ----
void __imp__NtCreateFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle_out = ctx.r3.u32;
    const uint32_t access = ctx.r4.u32;
    uint32_t root = 0;
    auto path = object_attributes_path(ctx.r5.u32, root);
    if (!path || !guest_write_u32(handle_out, 0)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    // disposition em r10; create_options (9o arg) fica na stack guest,
    // fora dos registradores — diretorio e detectado pelo stat.
    auto result = vfs_open(*path, access, ctx.r10.u32, false);
    write_io_status(ctx.r6.u32, result.status, result.information);
    if (result.status == kStatusSuccess) {
        const uint32_t handle = guest_file_handle(result.file);
        if (!handle || !guest_write_u32(handle_out, handle)) {
            ctx.r3.u64 = 0xC000009A;
            return;
        }
    }
    ctx.r3.u64 = result.status;
}
void __imp__NtOpenFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t handle_out = ctx.r3.u32;
    uint32_t root = 0;
    auto path = object_attributes_path(ctx.r5.u32, root);
    if (!path || !guest_write_u32(handle_out, 0)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    const bool want_dir = (ctx.r8.u32 & 1u) != 0;  // FILE_DIRECTORY_FILE
    auto result = vfs_open(*path, ctx.r4.u32, 1 /*OPEN*/, want_dir);
    write_io_status(ctx.r6.u32, result.status, result.information);
    if (result.status == kStatusSuccess) {
        const uint32_t handle = guest_file_handle(result.file);
        if (!handle || !guest_write_u32(handle_out, handle)) {
            ctx.r3.u64 = 0xC000009A;
            return;
        }
    }
    ctx.r3.u64 = result.status;
}
static uint32_t guest_file_transfer(PPCContext& ctx, bool is_read) {
    if (r22c_enabled()) r22c_transfers.fetch_add(1, std::memory_order_relaxed);
    // (handle, event, apc_routine, apc_context, iosb, buffer, length,
    //  byte_offset_ptr, key[stack]) — sincrono; evento sinalizado no fim.
    auto file = get_guest_file(ctx.r3.u32);
    if (F1_LOG_DUE("guest_file_transfer", 5, 1000))
    std::fprintf(stderr,
                 "GUEST_FILE_TRANSFER read=%d handle=0x%08x event=0x%08x "
                 "apc=0x%08x apc_ctx=0x%08x iosb=0x%08x buffer=0x%08x "
                 "length=0x%x offset_ptr=0x%08x lr=0x%08llx tid=%u\n",
                 int(is_read), ctx.r3.u32, ctx.r4.u32, ctx.r5.u32,
                 ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, ctx.r9.u32,
                 ctx.r10.u32, static_cast<unsigned long long>(ctx.lr),
                 f1_thread_runtime::GuestThread::current_thread_id());
    const uint32_t iosb = ctx.r7.u32;
    const uint32_t buffer = ctx.r8.u32;
    const uint32_t length = ctx.r9.u32;
    if (!file || file->is_dir) {
        write_io_status(iosb, kStatusInvalidHandle, 0);
        return kStatusInvalidHandle;
    }
    const uint32_t apc_routine = ctx.r5.u32;
    const uint32_t apc_context = ctx.r6.u32;
    if (length && !guest_arena->is_accessible(
            buffer, length, is_read ? PROT_WRITE : PROT_READ)) {
        write_io_status(iosb, kStatusInvalidParameter, 0);
        return kStatusInvalidParameter;
    }
    std::lock_guard lock(file->mutex);
    uint64_t offset = file->position;
    bool append = false;
    if (ctx.r10.u32) {
        uint64_t requested = 0;
        if (!guest_read_u64(ctx.r10.u32, requested)) {
            write_io_status(iosb, kStatusInvalidParameter, 0);
            return kStatusInvalidParameter;
        }
        if (requested == ~uint64_t(0) || requested == 0xFFFFFFFFull)
            append = !is_read;
        else offset = requested;
    }
    if (append) {
        struct stat st{};
        offset = ::fstat(file->fd, &st) == 0 ? uint64_t(st.st_size) : 0;
    }
    std::vector<uint8_t> bounce;
    uint8_t* host_buf = nullptr;
    if (length) {
        bounce.resize(length);
        host_buf = bounce.data();
        if (!is_read &&
            !guest_arena->read_bytes(buffer, host_buf, length)) {
            write_io_status(iosb, kStatusInvalidParameter, 0);
            return kStatusInvalidParameter;
        }
    }
    ssize_t done = 0;
    if (length) {
        done = is_read ? ::pread(file->fd, host_buf, length, off_t(offset))
                       : ::pwrite(file->fd, host_buf, length, off_t(offset));
        while (done < 0 && errno == EINTR)
            done = is_read ? ::pread(file->fd, host_buf, length, off_t(offset))
                           : ::pwrite(file->fd, host_buf, length, off_t(offset));
    }
    uint32_t status = kStatusSuccess;
    if (done < 0) status = 0xC0000185;  // STATUS_IO_DEVICE_ERROR
    else if (is_read && done == 0 && length) status = kStatusEndOfFile;
    if (done > 0) {
        file->position = offset + uint64_t(done);
        if (is_read)
            (void)guest_arena->write_bytes(buffer, host_buf, size_t(done));
    }
    write_io_status(iosb, status, done > 0 ? uint32_t(done) : 0);
    if (apc_routine) {
        queue_guest_apc(
            f1_thread_runtime::GuestThread::current_thread_id(),
            GuestApc{apc_routine, apc_context, iosb});
    }
    if (ctx.r4.u32) {
        if (auto ev = std::dynamic_pointer_cast<f1_thread_runtime::EventObject>(
                get_waitable(ctx.r4.u32))) {
            ev->set();
            wait_multi_notify(ev.get());
        }
    }
    return status;
}
void __imp__NtReadFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = guest_file_transfer(ctx, true);
}
void __imp__NtWriteFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = guest_file_transfer(ctx, false);
}
void __imp__NtReadFileScatter(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NtReadFileScatter");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__NtWriteFileGather(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NtWriteFileGather");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__NtFlushBuffersFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto file = get_guest_file(ctx.r3.u32);
    if (!file) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    const int rc = file->is_dir ? 0 : ::fsync(file->fd);
    write_io_status(ctx.r4.u32, rc == 0 ? 0 : 0xC0000185, 0);
    ctx.r3.u64 = rc == 0 ? 0 : 0xC0000185;
}
void __imp__NtCancelIoFile(PPCContext& ctx, uint8_t*) {
    // IO e sincrono neste runner: nada pendente p/ cancelar.
    write_io_status(ctx.r4.u32, kStatusSuccess, 0);
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__NtDeviceIoControlFile(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NtDeviceIoControlFile");
    write_io_status(ctx.r7.u32, kStatusNotSupported, 0);
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__NtDuplicateObject(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // Forma Xbox: (handle, handle_out). Duplica na mesma tabela.
    const uint32_t id = decode_diagnostic_handle(ctx.r3.u32);
    if (!id || !ctx.r4.u32) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    const uint32_t new_id = diagnostic_handles.duplicate(id);
    const uint32_t handle = encode_diagnostic_handle(new_id);
    if (!handle || !guest_write_u32(ctx.r4.u32, handle)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    ctx.r3.u64 = kStatusSuccess;
}

void __imp__NtQueryInformationFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r4.u32, out = ctx.r5.u32;
    const uint32_t length = ctx.r6.u32, info_class = ctx.r7.u32;
    if (!file) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    struct stat st{};
    if (::fstat(file->fd, &st) != 0) { ctx.r3.u64 = 0xC0000185; return; }
    auto need = [&](uint32_t bytes) {
        if (length < bytes) {
            write_io_status(iosb, kStatusInfoLengthMismatch, 0);
            ctx.r3.u64 = kStatusInfoLengthMismatch;
            return false;
        }
        return true;
    };
    uint32_t written = 0;
    switch (info_class) {
        case 4:  // FileBasicInformation
            if (!need(40)) return;
            write_file_basic(out, st, file->is_dir);
            written = 40;
            break;
        case 5: {  // FileStandardInformation
            if (!need(24)) return;
            const uint64_t eof = file->is_dir ? 0 : uint64_t(st.st_size);
            guest_write_u64(out, (eof + 0xFFF) & ~uint64_t(0xFFF));
            guest_write_u64(out + 8, eof);
            guest_write_u32(out + 16, 1);  // number of links
            const uint8_t tail[4] = {0, uint8_t(file->is_dir ? 1 : 0), 0, 0};
            guest_arena->write_bytes(out + 20, tail, 4);
            written = 24;
            break;
        }
        case 6:  // FileInternalInformation
            if (!need(8)) return;
            guest_write_u64(out, uint64_t(st.st_ino));
            written = 8;
            break;
        case 9: {  // FileNameInformation (nome wide)
            const std::string& name = file->guest_path;
            if (!need(4)) return;
            guest_write_u32(out, uint32_t(name.size() * 2));
            const uint32_t fit = std::min<uint32_t>(
                uint32_t(name.size()), (length - 4) / 2);
            for (uint32_t i = 0; i < fit; ++i)
                guest_write_u16(out + 4 + i * 2, uint8_t(name[i]));
            written = 4 + fit * 2;
            break;
        }
        case 14:  // FilePositionInformation
            if (!need(8)) return;
            guest_write_u64(out, file->position);
            written = 8;
            break;
        case 16:  // FileModeInformation
            if (!need(4)) return;
            guest_write_u32(out, 0);
            written = 4;
            break;
        case 17:  // FileAlignmentInformation
            if (!need(4)) return;
            guest_write_u32(out, 0);
            written = 4;
            break;
        case 34: {  // FileNetworkOpenInformation
            if (!need(56)) return;
            write_file_basic(out, st, file->is_dir);
            const uint64_t eof = file->is_dir ? 0 : uint64_t(st.st_size);
            guest_write_u64(out + 40, (eof + 0xFFF) & ~uint64_t(0xFFF));
            guest_write_u64(out + 48, eof);
            written = 56;
            break;
        }
        case 35:  // FileAttributeTagInformation
            if (!need(8)) return;
            guest_write_u32(out, file->is_dir ? 0x10 : 0x20);
            guest_write_u32(out + 4, 0);
            written = 8;
            break;
        default:
            hle_stub_once("NtQueryInformationFile-class");
            std::fprintf(stderr, "HLE_STUB NtQueryInformationFile class=%u\n",
                         info_class);
            write_io_status(iosb, kStatusNotSupported, 0);
            ctx.r3.u64 = kStatusNotSupported;
            return;
    }
    write_io_status(iosb, kStatusSuccess, written);
    ctx.r3.u64 = kStatusSuccess;
}

void __imp__NtSetInformationFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r4.u32, in = ctx.r5.u32;
    const uint32_t length = ctx.r6.u32, info_class = ctx.r7.u32;
    if (!file) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    uint32_t status = kStatusSuccess;
    std::lock_guard lock(file->mutex);
    switch (info_class) {
        case 4:  // basic (tempos/atributos): aceita, nao aplica
            break;
        case 13: {  // FileDispositionInformation
            uint32_t v = 0;
            if (length >= 1 && guest_arena->is_accessible(in, 1, PROT_READ))
                file->delete_on_close = guest_arena->base()[in] != 0;
            (void)v;
            break;
        }
        case 14: {  // FilePositionInformation
            uint64_t pos = 0;
            if (length < 8 || !guest_read_u64(in, pos))
                status = kStatusInvalidParameter;
            else file->position = pos;
            break;
        }
        case 19: case 20: {  // allocation / end-of-file
            uint64_t size = 0;
            if (length < 8 || !guest_read_u64(in, size) || file->is_dir)
                status = kStatusInvalidParameter;
            else if (::ftruncate(file->fd, off_t(size)) != 0)
                status = 0xC0000185;
            break;
        }
        case 10: {  // FileRenameInformation: u8 replace, pad, u32 root,
                    // u32 name_len, nome wide
            uint32_t name_len = 0;
            if (length < 12 || !guest_read_u32(in + 8, name_len) ||
                name_len > length - 12) {
                status = kStatusInvalidParameter;
                break;
            }
            std::string name;
            for (uint32_t i = 0; i + 1 < name_len; i += 2) {
                uint32_t hi = 0;
                guest_read_u32(in + 12 + (i & ~3u), hi);
                const uint16_t ch = uint16_t(
                    guest_arena->base()[in + 12 + i] << 8 |
                    guest_arena->base()[in + 13 + i]);
                name += ch < 128 ? char(ch) : '?';
            }
            auto rp = guest_hle_pure::resolve_guest_path(
                name, vfs_symbolic_links);
            if (!rp.valid) { status = kStatusObjectPathNotFound; break; }
            const HostPath hp = vfs_resolve_host(rp);
            if (::rename(file->host_path.c_str(), hp.path.c_str()) != 0)
                status = 0xC0000185;
            else {
                file->host_path = hp.path;
                file->guest_path = name;
            }
            break;
        }
        default:
            hle_stub_once("NtSetInformationFile-class");
            std::fprintf(stderr, "HLE_STUB NtSetInformationFile class=%u\n",
                         info_class);
            status = kStatusNotSupported;
            break;
    }
    write_io_status(iosb, status, 0);
    ctx.r3.u64 = status;
}

void __imp__NtQueryVolumeInformationFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r4.u32, out = ctx.r5.u32;
    const uint32_t length = ctx.r6.u32, info_class = ctx.r7.u32;
    if (!file) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    uint32_t written = 0;
    if (info_class == 3) {  // FileFsSizeInformation
        if (length < 24) { ctx.r3.u64 = kStatusInfoLengthMismatch; return; }
        struct statvfs vfs{};
        uint64_t total = 0x100000, avail = 0x80000;
        if (::statvfs(file->host_path.c_str(), &vfs) == 0 && vfs.f_bsize) {
            total = vfs.f_blocks * vfs.f_bsize / 4096;
            avail = vfs.f_bavail * vfs.f_bsize / 4096;
        }
        guest_write_u64(out, total);
        guest_write_u64(out + 8, avail);
        guest_write_u32(out + 16, 8);     // sectors per unit
        guest_write_u32(out + 20, 512);   // bytes per sector
        written = 24;
    } else if (info_class == 1) {  // FileFsVolumeInformation
        if (length < 18) { ctx.r3.u64 = kStatusInfoLengthMismatch; return; }
        guest_write_u64(out, nt_ticks_now());
        guest_write_u32(out + 8, 0x46535431);  // serial "FST1"
        guest_write_u32(out + 12, 0);          // label length
        const uint8_t tail[2] = {0, 0};
        guest_arena->write_bytes(out + 16, tail, 2);
        written = 18;
    } else if (info_class == 5) {  // FileFsAttributeInformation
        if (length < 12) { ctx.r3.u64 = kStatusInfoLengthMismatch; return; }
        guest_write_u32(out, 0x00000003);  // case-sensitive search/preserved
        guest_write_u32(out + 4, 255);     // max component length
        guest_write_u32(out + 8, 0);       // fs name length
        written = 12;
    } else {
        hle_stub_once("NtQueryVolumeInformationFile-class");
        write_io_status(iosb, kStatusNotSupported, 0);
        ctx.r3.u64 = kStatusNotSupported;
        return;
    }
    write_io_status(iosb, kStatusSuccess, written);
    ctx.r3.u64 = kStatusSuccess;
}

void __imp__NtQueryDirectoryFile(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (handle, event, apc, ctx, iosb, info, length, class, [stack...])
    auto file = get_guest_file(ctx.r3.u32);
    const uint32_t iosb = ctx.r7.u32, out = ctx.r8.u32;
    const uint32_t length = ctx.r9.u32, info_class = ctx.r10.u32;
    if (!file || !file->is_dir) {
        write_io_status(iosb, kStatusInvalidHandle, 0);
        ctx.r3.u64 = kStatusInvalidHandle;
        return;
    }
    std::vector<std::pair<std::string, bool>> entries;
    if (DIR* d = ::opendir(file->host_path.c_str())) {
        while (dirent* e = ::readdir(d)) {
            if (!std::strcmp(e->d_name, ".") || !std::strcmp(e->d_name, ".."))
                continue;
            bool is_dir = false;
            host_exists(file->host_path + "/" + e->d_name, &is_dir);
            entries.emplace_back(e->d_name, is_dir);
        }
        ::closedir(d);
    }
    std::sort(entries.begin(), entries.end());
    std::lock_guard lock(file->mutex);
    // header fixo por classe (sem nome): 1=64, 2=68, 3=94, 12=12
    const uint32_t header = info_class == 12 ? 12 : info_class == 2 ? 68 :
                            info_class == 3 ? 94 : 64;
    uint32_t offset = 0;
    uint32_t previous = 0;
    bool any = false;
    while (file->dir_cursor < entries.size()) {
        const auto& [name, is_dir] = entries[file->dir_cursor];
        const uint32_t entry_size = header + uint32_t(name.size()) * 2;
        const uint32_t aligned = (entry_size + 7) & ~7u;
        if (offset + aligned > length) {
            if (!any) {
                write_io_status(iosb, kStatusInfoLengthMismatch, 0);
                ctx.r3.u64 = kStatusInfoLengthMismatch;
                return;
            }
            break;
        }
        const uint32_t at = out + offset;
        struct stat st{};
        ::stat((file->host_path + "/" + name).c_str(), &st);
        guest_write_u32(at, 0);  // next offset (preenchido abaixo)
        guest_write_u32(at + 4, uint32_t(file->dir_cursor));
        if (info_class != 12) {
            for (int i = 0; i < 4; ++i)
                guest_write_u64(at + 8 + i * 8, file_time_ticks(st, i));
            const uint64_t eof = is_dir ? 0 : uint64_t(st.st_size);
            guest_write_u64(at + 40, eof);
            guest_write_u64(at + 48, (eof + 0xFFF) & ~uint64_t(0xFFF));
            guest_write_u32(at + 56, is_dir ? 0x10 : 0x20);
            guest_write_u32(at + 60, uint32_t(name.size() * 2));
        } else {
            guest_write_u32(at + 8, uint32_t(name.size() * 2));
        }
        for (size_t i = 0; i < name.size(); ++i)
            guest_write_u16(at + header + uint32_t(i) * 2, uint8_t(name[i]));
        if (any) guest_write_u32(previous, offset - previous);
        previous = at;
        offset += aligned;
        ++file->dir_cursor;
        any = true;
    }
    if (!any) {
        file->dir_cursor = 0;  // proxima chamada recomeca
        write_io_status(iosb, kStatusNoMoreFiles, 0);
        ctx.r3.u64 = kStatusNoMoreFiles;
        return;
    }
    write_io_status(iosb, kStatusSuccess, offset);
    ctx.r3.u64 = kStatusSuccess;
}

// ---- symbolic links / devices ----
void __imp__ObCreateSymbolicLink(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    auto link = guest_read_ansi_string(ctx.r3.u32);
    auto target = guest_read_ansi_string(ctx.r4.u32);
    if (!link || !target) { ctx.r3.u64 = kStatusInvalidParameter; return; }
    {
        std::lock_guard lock(vfs_mutex);
        vfs_symbolic_links.emplace_back(*link, *target);
    }
    std::fprintf(stderr, "GUEST_SYMLINK %s -> %s\n", link->c_str(),
                 target->c_str());
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__ObDeleteSymbolicLink(PPCContext& ctx, uint8_t*) {
    auto link = guest_read_ansi_string(ctx.r3.u32);
    if (link) {
        std::lock_guard lock(vfs_mutex);
        std::erase_if(vfs_symbolic_links, [&](const auto& p) {
            return guest_hle_pure::lower_ascii(p.first) ==
                   guest_hle_pure::lower_ascii(*link);
        });
    }
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__ObIsTitleObject(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = decode_diagnostic_handle(ctx.r3.u32) ? 1 : 0;
}
void __imp__ObReferenceObject(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__IoDismountVolume(PPCContext& ctx, uint8_t*) {
    hle_stub_once("IoDismountVolume");
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__IoDismountVolumeByFileHandle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("IoDismountVolumeByFileHandle");
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__IoCheckShareAccess(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoSetShareAccess(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoRemoveShareAccess(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoCompleteRequest(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoCreateDevice(PPCContext& ctx, uint8_t*) {
    hle_stub_once("IoCreateDevice");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__IoDeleteDevice(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__IoInvalidDeviceRequest(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__StfsCreateDevice(PPCContext& ctx, uint8_t*) {
    hle_stub_once("StfsCreateDevice");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__StfsControlDevice(PPCContext& ctx, uint8_t*) {
    hle_stub_once("StfsControlDevice");
    ctx.r3.u64 = kStatusNotSupported;
}
void __imp__FscSetCacheElementCount(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }

// ---- timing / sync / threads ----
void __imp__KeQueryPerformanceCounter(PPCContext& ctx, uint8_t*) {
    // Nao importado pelo titulo hoje (frequencia sim); consistente com
    // KeQueryPerformanceFrequency (steady_clock, ns no Android).
    ctx.r3.u64 = monotonic_ns();
}
void __imp__KeDelayExecutionThread(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (wait_mode, alertable, interval_ptr i64 em 100ns; negativo=relativo)
    uint64_t raw = 0;
    if (!guest_read_u64(ctx.r5.u32, raw)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    const int64_t ticks = int64_t(raw);
    uint64_t delay_100ns = 0;
    if (ticks < 0) delay_100ns = uint64_t(-(ticks + 1)) + 1;
    else {
        const uint64_t now = nt_ticks_now();
        delay_100ns = uint64_t(ticks) > now ? uint64_t(ticks) - now : 0;
    }
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT KeDelayExecutionThread mode=%u alertable=%u ticks=%lld delay_100ns=%llu tid=%u lr=0x%08llx\n",
            ctx.r3.u32, ctx.r4.u32, static_cast<long long>(ticks),
            static_cast<unsigned long long>(delay_100ns),
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    {
        const uint32_t delay_label = uint32_t(delay_100ns / 10);
        R24aWaitGuard r24a_wait(4, ctx.lr, &delay_label, 1, false);
        if (!delay_100ns) std::this_thread::yield();
        else std::this_thread::sleep_for(
            std::chrono::nanoseconds(delay_100ns * 100));
    }
    thread_checkpoint();
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__NtYieldExecution(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    std::this_thread::yield();
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__KeLockL2(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__KeUnlockL2(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__KeSetCurrentProcessType(PPCContext& ctx, uint8_t*) {
    hle_stub_once("KeSetCurrentProcessType");
    ctx.r3.u64 = 0;
}
void __imp__KfAcquireSpinLock(PPCContext& ctx, uint8_t*) {
    spinlock_acquire(ctx.r3.u32);
    ctx.r3.u64 = 0;  // IRQL anterior
}
void __imp__KfReleaseSpinLock(PPCContext& ctx, uint8_t*) {
    spinlock_release(ctx.r3.u32);
    ctx.r3.u64 = 0;
}
void __imp__KeAcquireSpinLockAtRaisedIrql(PPCContext& ctx, uint8_t*) {
    spinlock_acquire(ctx.r3.u32);
    ctx.r3.u64 = 0;
}
void __imp__KeReleaseSpinLockFromRaisedIrql(PPCContext& ctx, uint8_t*) {
    spinlock_release(ctx.r3.u32);
    ctx.r3.u64 = 0;
}
void __imp__RtlTryEnterCriticalSection(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    const uint32_t address = ctx.r3.u32;
    auto section = find_critical_section(address);
    if (!section || !valid_critical_section(address)) {
        ctx.r3.u64 = 0;
        return;
    }
    const uint32_t id = f1_thread_runtime::GuestThread::current_thread_id();
    ctx.r3.u64 = section->try_enter(id, sync_cs_fields(address)) ? 1 : 0;
}
void __imp__KeInsertQueueDpc(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // KDPC: routine em +12, contexto em +16 (layout de KeInitializeDpc).
    uint32_t routine = 0, context = 0;
    if (!guest_read_u32(ctx.r3.u32 + 12, routine) ||
        !guest_read_u32(ctx.r3.u32 + 16, context) ||
        !ppc_diagnostic::valid_target(routine) || !thread_services) {
        hle_stub_once("KeInsertQueueDpc-invalid");
        ctx.r3.u64 = 0;
        return;
    }
    if (ctx.r4.u32 || ctx.r5.u32) hle_stub_once("KeInsertQueueDpc-args");
    const uint32_t tid = next_guest_thread_id.fetch_add(1);
    // r3=dpc, r4=contexto (arg1/arg2 nao cabem no dispatch atual).
    auto thread = f1_thread_runtime::GuestThread::create(
        *thread_services, tid, 0x4000, 0, routine, ctx.r3.u32, 1u, context);
    if (!thread) { ctx.r3.u64 = 0; return; }
    {
        std::lock_guard lock(guest_threads_mutex);
        guest_threads.emplace_back(thread);
    }
    uint32_t previous = 0;
    const uint32_t dpc_address = ctx.r3.u32;
    ctx.r3.u64 = thread->resume(previous) ? 1 : 0;
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT KeInsertQueueDpc dpc=0x%08x routine=0x%08x context=0x%08x arg1=0x%08x arg2=0x%08x tid=%u lr=0x%08llx\n",
            dpc_address, routine, context, ctx.r4.u32, ctx.r5.u32,
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
}
static constexpr uint32_t kWaitMultipleApcPending = 0xFFFFFFC0u;
// rodada14: peek sem consumir p/ wait-all. O probe antigo consumia
// mutant/semaforo a cada poll de 1 ms mesmo com wait-all incompleto:
// Storage (tid6) e NeFileStream (tid25) adquiriam parcialmente os
// mutants 77/78 um do outro, recursao vazando ate ~49k, deadlock
// permanente que parava transfers/scheduler. Kernel real adquire
// wait-all atomicamente; aqui: peek de todos, consome so com todos
// prontos, rollback do consumido se corrida roubar um objeto.
static bool peek_waitable(
        const std::shared_ptr<f1_thread_runtime::Waitable>& object,
        uint32_t tid) {
    if (auto ev = std::dynamic_pointer_cast<
            f1_thread_runtime::EventObject>(object))
        return ev->is_set();
    if (auto sem = std::dynamic_pointer_cast<
            f1_thread_runtime::SemaphoreObject>(object))
        return sem->count() != 0;
    if (auto mutant = std::dynamic_pointer_cast<
            f1_thread_runtime::MutantObject>(object)) {
        uint32_t owner = 0, recursion = 0;
        mutant->state(owner, recursion);
        return owner == 0 || owner == tid;
    }
    if (auto listener = std::dynamic_pointer_cast<
            f1_thread_runtime::NotifyListenerObject>(object))
        return !listener->empty();
    if (auto thread = std::dynamic_pointer_cast<
            f1_thread_runtime::GuestThread>(object))
        return thread->completed();
    return false;
}
static void rollback_waitable(
        const std::shared_ptr<f1_thread_runtime::Waitable>& object,
        uint32_t tid) {
    if (auto ev = std::dynamic_pointer_cast<
            f1_thread_runtime::EventObject>(object)) {
        (void)ev->set();
        wait_multi_notify(ev.get());
        return;
    }
    if (auto sem = std::dynamic_pointer_cast<
            f1_thread_runtime::SemaphoreObject>(object)) {
        uint32_t previous = 0;
        (void)sem->release(1, previous);
        wait_multi_notify(sem.get());
        return;
    }
    if (auto mutant = std::dynamic_pointer_cast<
            f1_thread_runtime::MutantObject>(object)) {
        uint32_t previous = 0;
        (void)mutant->release(tid, previous);
        wait_multi_notify(mutant.get());
        return;
    }
    // Notify/thread: wait nao consome, nada a desfazer.
}
static uint32_t wait_multiple_impl(
        const std::vector<std::shared_ptr<f1_thread_runtime::Waitable>>& objects,
        bool wait_all, f1_thread_runtime::Clock::time_point deadline,
        bool alertable = false,
        const std::vector<uint32_t>& labels = {},
        uint64_t caller_lr = 0, uint32_t timeout_ptr = 0,
        uint32_t stack_r1 = 0, int manual_signal_index = -1,
        uint32_t manual_handle = 0) {
    if (objects.empty() || objects.size() > 64) return kStatusInvalidParameter;
    R24aWaitGuard r24a_wait(2, caller_lr,
                            labels.empty() ? nullptr : labels.data(),
                            objects.size(), wait_all);
    const uint32_t tid = f1_thread_runtime::GuestThread::current_thread_id();
    const auto wait_start = f1_thread_runtime::Clock::now();
    auto next_log = wait_start + std::chrono::seconds(5);
    bool stack_dumped = false;
    // rodada31 frente C: waiter CV registrado por objeto (ver
    // wait_multi_notify). Geracao capturada ANTES do peek de cada
    // ciclo: sinal entre captura e sono acorda; sinal antes da
    // captura e visto pelo peek deste ciclo. Sem corrida perdida.
    std::shared_ptr<WaitMultiWaiter> cv_waiter;
    if (wait_multi_cv_enabled()) {
        cv_waiter = std::make_shared<WaitMultiWaiter>();
        for (auto& object : objects)
            wait_multi_register(object.get(), cv_waiter);
    }
    for (;;) {
        uint64_t cv_generation = 0;
        if (cv_waiter) {
            std::lock_guard lock(cv_waiter->mutex);
            cv_generation = cv_waiter->generation;
        }
        thread_checkpoint();
        const auto now = f1_thread_runtime::Clock::now();
        if (now >= next_log) {
            // r58: idem WAIT_SINGLE_LONG (2667 linhas device v237).
            next_log = now + std::chrono::seconds(
                                 f1log::verbose() ? 5 : 60);
            F1_LOG_EMITTED("wait_multi_long");
            // rodada13 diag: labels = handles (Nt) ou enderecos de
            // objeto (Ke); sem isso WAIT_MULTI_LONG nao dizia o que
            // cada pool esperava.
            std::fprintf(stderr,
                         "WAIT_MULTI_LONG tid=%u count=%zu wait_all=%d "
                         "alertable=%d elapsed_s=%lld lr=0x%08llx "
                         "timeout_ptr=0x%08x objects=[",
                         tid, objects.size(), int(wait_all), int(alertable),
                         static_cast<long long>(
                             std::chrono::duration_cast<std::chrono::seconds>(
                                 now - wait_start).count()),
                         static_cast<unsigned long long>(caller_lr),
                         timeout_ptr);
            for (size_t i = 0; i < objects.size(); ++i)
                std::fprintf(stderr, "%s0x%08x:%s", i ? " " : "",
                             i < labels.size() ? labels[i] : 0,
                             describe_waitable(objects[i]).c_str());
            std::fprintf(stderr, "]\n");
            if (!stack_dumped) {
                stack_dumped = true;
                diag_dump_guest_stack("WaitMultiple", stack_r1);
            }
        }
        if (!wait_all) {
            for (size_t i = 0; i < objects.size(); ++i) {
                if (!peek_waitable(objects[i], tid)) continue;
                uint32_t status = 0;
                if (objects[i]->wait_until(now, tid, status) ==
                    runtime_services::WaitResult::ready)
                    return (status == kStatusAbandonedWait0
                                ? kStatusAbandonedWait0
                                : 0) +
                           uint32_t(i);
            }
        } else {
            bool all_ready = true;
            for (auto& object : objects) {
                if (!peek_waitable(object, tid)) {
                    all_ready = false;
                    break;
                }
            }
            if (all_ready) {
                size_t consumed = 0;
                uint32_t abandoned_index = UINT32_MAX;
                for (size_t i = 0; i < objects.size(); ++i) {
                    uint32_t status = 0;
                    if (objects[i]->wait_until(now, tid, status) !=
                        runtime_services::WaitResult::ready)
                        break;
                    if (status == kStatusAbandonedWait0)
                        abandoned_index = uint32_t(i);
                    ++consumed;
                }
                if (consumed == objects.size())
                    return abandoned_index != UINT32_MAX
                               ? kStatusAbandonedWait0
                               : 0;
                // Corrida roubou um objeto entre peek e consume:
                // desfaz o parcial e volta a esperar (sem vazar
                // recursao de mutant nem contagem de semaforo).
                for (size_t i = 0; i < consumed; ++i)
                    rollback_waitable(objects[i], tid);
            }
        }
        // R18D: peek acima ja retornaria se o guest tivesse
        // sinalizado; aqui o objeto segue clear neste ciclo.
        if (manual_signal_index >= 0 &&
            static_cast<size_t>(manual_signal_index) < objects.size()) {
            const int64_t waited_ms = static_cast<int64_t>(
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    now - wait_start)
                    .count());
            const bool latched =
                r18d_latched.load(std::memory_order_relaxed);
            const int64_t threshold =
                latched ? r18d_interval_ms() : r18d_after_ms();
            if (waited_ms >= threshold) {
                if (auto ev = std::dynamic_pointer_cast<
                        f1_thread_runtime::EventObject>(
                        objects[static_cast<size_t>(
                            manual_signal_index)])) {
                    const bool previous = ev->set();
                    wait_multi_notify(ev.get());
                    const uint64_t n = r18d_manual_n.fetch_add(
                                           1, std::memory_order_relaxed) +
                                       1;
                    if (!latched) {
                        r18d_latched.store(true,
                                           std::memory_order_relaxed);
                        std::fprintf(stderr,
                                     "R18D_ARMED handle=0x%08x "
                                     "waited_ms=%lld after_ms=%lld "
                                     "interval_ms=%lld swap=%llu "
                                     "ms=%lld\n",
                                     manual_handle,
                                     static_cast<long long>(waited_ms),
                                     static_cast<long long>(
                                         r18d_after_ms()),
                                     static_cast<long long>(
                                         r18d_interval_ms()),
                                     static_cast<unsigned long long>(
                                         diag_swap_count.load(
                                             std::memory_order_relaxed)),
                                     static_cast<long long>(
                                         diag_now_ms()));
                    }
                    if (n <= 20 || n % 60 == 0) {
                        std::fprintf(stderr,
                                     "R18D_MANUAL_SIGNAL n=%llu "
                                     "handle=0x%08x index=%d "
                                     "previous=%u waited_ms=%lld "
                                     "threshold_ms=%lld swap=%llu "
                                     "ms=%lld\n",
                                     static_cast<unsigned long long>(n),
                                     manual_handle, manual_signal_index,
                                     previous ? 1u : 0u,
                                     static_cast<long long>(waited_ms),
                                     static_cast<long long>(threshold),
                                     static_cast<unsigned long long>(
                                         diag_swap_count.load(
                                             std::memory_order_relaxed)),
                                     static_cast<long long>(
                                         diag_now_ms()));
                        std::fflush(stderr);
                    }
                    // Volta ao topo: peek consome o auto-reset e o
                    // wait retorna o indice sinalizado.
                    continue;
                }
            }
        }
        if (alertable && guest_apc_pending(tid))
            return kWaitMultipleApcPending;
        if (now >= deadline) return kStatusTimeout;
        if (cv_waiter) {
            std::unique_lock lock(cv_waiter->mutex);
            cv_waiter->cv.wait_until(
                lock,
                std::min(deadline,
                         f1_thread_runtime::Clock::now() +
                             std::chrono::milliseconds(25)),
                [&] { return cv_waiter->generation != cv_generation; });
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }
}
void __imp__NtWaitForMultipleObjectsEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (count, handle_array, wait_type 0=all/1=any, mode, alertable, timeout)
    const uint32_t count = ctx.r3.u32;
    {
        static std::atomic<uint64_t> wait_multi_log{0};
        const uint64_t n = wait_multi_log.fetch_add(1, std::memory_order_relaxed);
        if (f1log::verbose() ? (n < 20 || n % 2000 == 0)
                              : (n < 5 || n % 20000 == 0)) {
            uint32_t handles[8]{};
            for (uint32_t i = 0; i < count && i < 8; ++i)
                guest_read_u32(ctx.r4.u32 + i * 4, handles[i]);
            std::fprintf(stderr,
                         "WAIT_MULTI n=%llu count=%u type=%u mode=%u "
                         "alertable=%u timeout_ptr=0x%08x handles=[%08x %08x "
                         "%08x %08x] lr=0x%08llx tid=%u\n",
                         static_cast<unsigned long long>(n), count,
                         ctx.r5.u32, ctx.r6.u32, ctx.r7.u32, ctx.r8.u32,
                         handles[0], handles[1], handles[2], handles[3],
                         static_cast<unsigned long long>(ctx.lr),
                         f1_thread_runtime::GuestThread::current_thread_id());
        }
    }
    if (!count || count > 64 || ctx.r7.u32 > 1) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    if (ctx.r7.u32 && deliver_guest_apc(ctx, guest_arena->base())) {
        ctx.r3.u64 = 0x000000C0;  // STATUS_USER_APC
        return;
    }
    std::vector<std::shared_ptr<f1_thread_runtime::Waitable>> objects;
    std::vector<uint32_t> labels;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t handle = 0;
        if (!guest_read_u32(ctx.r4.u32 + i * 4, handle)) {
            ctx.r3.u64 = kStatusInvalidParameter;
            return;
        }
        auto object = get_waitable(handle);
        if (!object) {
            if (auto timer = get_guest_timer(handle)) object = timer->event;
            else { ctx.r3.u64 = kStatusInvalidHandle; return; }
        }
        objects.push_back(object);
        labels.push_back(handle);
    }
    f1_thread_runtime::Clock::time_point deadline;
    if (!read_nt_timeout(ctx.r8.u32, deadline)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    const auto wait_t0 = f1_thread_runtime::Clock::now();
    const bool r18a_wait =
        (r18a_enabled() || r24a_enabled()) && count == 2 && ctx.r5.u32 == 1 &&
        f1_thread_runtime::GuestThread::current_thread_id() == 3;
    if (r18a_wait) {
        for (uint32_t h : labels) r18a_watch(h);
        // trio {work,ack,quit}: ack = work+1 quando quit = work+2
        if (labels[1] == labels[0] + 2) r18a_watch(labels[0] + 1);
        static std::atomic<uint64_t> enter_n{0};
        const uint64_t n =
            enter_n.fetch_add(1, std::memory_order_relaxed) + 1;
        if (n <= 20 || n % 60 == 0) {
            std::fprintf(stderr,
                         "R18A wait enter n=%llu handles=[%08x %08x] "
                         "wait_type=%u swap=%llu ms=%lld\n",
                         static_cast<unsigned long long>(n), labels[0],
                         labels[1], ctx.r5.u32,
                         static_cast<unsigned long long>(
                             diag_swap_count.load(std::memory_order_relaxed)),
                         static_cast<long long>(diag_now_ms()));
            std::fflush(stderr);
            if (n <= 3) r18a_dump_stack("wait tid3", ctx.r1.u32);
        }
    }
    // R18D: so o trio do Update Task (tid3, count=2, wait-any,
    // quit=work+2). Handle vem do wait registrado, nao hardcode.
    int r18d_index = -1;
    uint32_t r18d_handle = 0;
    if ((r18d_signal195() || r18d_signal197()) && count == 2 &&
        ctx.r5.u32 == 1 &&
        f1_thread_runtime::GuestThread::current_thread_id() == 3) {
        if (labels[1] == labels[0] + 2) {
            r18d_index = r18d_signal197() ? 1 : 0;
            r18d_handle = labels[static_cast<size_t>(r18d_index)];
            static std::atomic<bool> r18d_registered{false};
            if (!r18d_registered.exchange(true,
                                          std::memory_order_relaxed)) {
                std::fprintf(stderr,
                             "R18D_REGISTER work=0x%08x ack=0x%08x "
                             "quit=0x%08x mode=%s after_ms=%lld "
                             "interval_ms=%lld swap=%llu ms=%lld\n",
                             labels[0], labels[0] + 1, labels[1],
                             r18d_signal197() ? "quit197" : "work195",
                             static_cast<long long>(r18d_after_ms()),
                             static_cast<long long>(r18d_interval_ms()),
                             static_cast<unsigned long long>(
                                 diag_swap_count.load(
                                     std::memory_order_relaxed)),
                             static_cast<long long>(diag_now_ms()));
                std::fflush(stderr);
            }
        } else {
            static std::atomic<bool> r18d_skipped{false};
            if (!r18d_skipped.exchange(true,
                                       std::memory_order_relaxed))
                std::fprintf(stderr,
                             "R18D_SKIP handles=[%08x %08x] sem "
                             "padrao trio quit=work+2; nada "
                             "sinalizado\n",
                             labels[0], labels[1]);
        }
    }
    const uint32_t result = wait_multiple_impl(
        objects, ctx.r5.u32 == 0, deadline, ctx.r7.u32 != 0, labels,
        ctx.lr, ctx.r8.u32, ctx.r1.u32, r18d_index, r18d_handle);
    if (r18a_wait) {
        static std::atomic<uint64_t> exit_n{0};
        const uint64_t n =
            exit_n.fetch_add(1, std::memory_order_relaxed) + 1;
        const long long elapsed_ms = static_cast<long long>(
            std::chrono::duration_cast<std::chrono::milliseconds>(
                f1_thread_runtime::Clock::now() - wait_t0)
                .count());
        if (n <= 20 || n % 60 == 0 || elapsed_ms > 1000) {
            std::fprintf(stderr,
                         "R18A wait exit n=%llu result=0x%08x "
                         "elapsed_ms=%lld swap=%llu ms=%lld\n",
                         static_cast<unsigned long long>(n), result,
                         elapsed_ms,
                         static_cast<unsigned long long>(
                             diag_swap_count.load(std::memory_order_relaxed)),
                         static_cast<long long>(diag_now_ms()));
            std::fflush(stderr);
        }
    }
    if (diag_wait_enabled() &&
        f1_thread_runtime::Clock::now() - wait_t0 > std::chrono::seconds(1))
        std::fprintf(stderr, "DIAG_WAIT NtWaitMultiple exit result=0x%08x elapsed_ms=%lld tid=%u lr=0x%08llx\n",
            result, static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(f1_thread_runtime::Clock::now() - wait_t0).count()),
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    if (result == kWaitMultipleApcPending) {
        (void)deliver_guest_apc(ctx, guest_arena->base());
        ctx.r3.u64 = 0x000000C0;  // STATUS_USER_APC
        return;
    }
    ctx.r3.u64 = result;
}
void __imp__KeWaitForMultipleObjects(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (count, object_array, wait_type, reason, mode, alertable, timeout)
    const uint32_t count = ctx.r3.u32;
    if (!count || count > 64 || ctx.r8.u32 > 1) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    if (ctx.r8.u32 && deliver_guest_apc(ctx, guest_arena->base())) {
        ctx.r3.u64 = 0x000000C0;  // STATUS_USER_APC
        return;
    }
    std::vector<std::shared_ptr<f1_thread_runtime::Waitable>> objects;
    std::vector<uint32_t> labels;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t address = 0;
        if (!guest_read_u32(ctx.r4.u32 + i * 4, address)) {
            ctx.r3.u64 = kStatusInvalidParameter;
            return;
        }
        std::shared_ptr<f1_thread_runtime::Waitable> object;
        {
            std::lock_guard lock(guest_object_references_mutex);
            auto it = guest_object_references.find(address);
            if (it != guest_object_references.end()) object = it->second.object;
        }
        if (!object && guest_arena &&
            guest_arena->is_accessible(address, 8, PROT_READ | PROT_WRITE)) {
            std::lock_guard lock(guest_inline_events_mutex);
            auto& slot = guest_inline_events[address];
            if (!slot) {
                uint32_t state = 0;
                guest_arena->read_be32(address + 4, state);
                slot = std::make_shared<f1_thread_runtime::EventObject>(
                    guest_arena->base()[address] != 1, state != 0);
            }
            object = slot;
        }
        if (!object) { ctx.r3.u64 = kStatusInvalidHandle; return; }
        objects.push_back(object);
        labels.push_back(address);
    }
    f1_thread_runtime::Clock::time_point deadline;
    if (!read_nt_timeout(ctx.r9.u32, deadline)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    const auto wait_t0 = f1_thread_runtime::Clock::now();
    const uint32_t result = wait_multiple_impl(
        objects, ctx.r5.u32 == 0, deadline, ctx.r8.u32 != 0, labels,
        ctx.lr, ctx.r9.u32, ctx.r1.u32);
    if (diag_wait_enabled() &&
        f1_thread_runtime::Clock::now() - wait_t0 > std::chrono::seconds(1))
        std::fprintf(stderr, "DIAG_WAIT KeWaitMultiple exit result=0x%08x elapsed_ms=%lld tid=%u lr=0x%08llx\n",
            result, static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(f1_thread_runtime::Clock::now() - wait_t0).count()),
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    if (result == kWaitMultipleApcPending) {
        (void)deliver_guest_apc(ctx, guest_arena->base());
        ctx.r3.u64 = 0x000000C0;  // STATUS_USER_APC
        return;
    }
    ctx.r3.u64 = result;
}
void __imp__NtCreateTimer(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (handle_out, attributes, timer_type 0=notification/1=sync)
    if (!guest_write_u32(ctx.r3.u32, 0)) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    auto timer = std::make_shared<GuestTimer>();
    const uint32_t id = diagnostic_handles.insert(timer);
    const uint32_t handle = encode_diagnostic_handle(id);
    if (!handle || !guest_write_u32(ctx.r3.u32, handle)) {
        ctx.r3.u64 = 0xC000009A;
        return;
    }
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__NtSetTimerEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (handle, due_time_ptr i64 100ns, period_ms, resume?)
    auto timer = get_guest_timer(ctx.r3.u32);
    uint64_t raw = 0;
    if (!timer || !guest_read_u64(ctx.r4.u32, raw)) {
        ctx.r3.u64 = kStatusInvalidHandle;
        return;
    }
    const int64_t ticks = int64_t(raw);
    uint64_t delay = 0;
    if (ticks < 0) delay = uint64_t(-(ticks + 1)) + 1;
    else {
        const uint64_t now = nt_ticks_now();
        delay = uint64_t(ticks) > now ? uint64_t(ticks) - now : 0;
    }
    timer->event->reset();
    if (diag_wait_enabled())
        std::fprintf(stderr, "DIAG_WAIT NtSetTimerEx handle=0x%08x ticks=%lld delay_100ns=%llu period_ms=%u tid=%u lr=0x%08llx\n",
            ctx.r3.u32, static_cast<long long>(ticks),
            static_cast<unsigned long long>(delay), ctx.r5.u32,
            f1_thread_runtime::GuestThread::current_thread_id(),
            static_cast<unsigned long long>(ctx.lr));
    timer->arm(delay, ctx.r5.u32);
    ctx.r3.u64 = kStatusSuccess;
}
void __imp__NtCancelTimer(PPCContext& ctx, uint8_t*) {
    auto timer = get_guest_timer(ctx.r3.u32);
    if (!timer) { ctx.r3.u64 = kStatusInvalidHandle; return; }
    const bool was_set = timer->event->is_set();
    timer->cancel();
    if (ctx.r4.u32) (void)guest_write_u32(ctx.r4.u32, was_set ? 1 : 0);
    ctx.r3.u64 = kStatusSuccess;
}

// ---- memoria ----
void __imp__ExAllocatePoolTypeWithTag(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    ctx.r3.u64 = pool_allocate(ctx.r3.u32);
}
void __imp__ExFreePool(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32 && !pool_free(ctx.r3.u32))
        hle_stub_once("ExFreePool-unknown");
    ctx.r3.u64 = 0;
}
void __imp__XamAlloc(PPCContext& ctx, uint8_t*) {
    // (flags, size, void** out) -> HRESULT. Rodada23: HLE antigo tratava
    // r3 como tamanho e nunca escrevia *out; com flags=0 retornava 0
    // (sucesso) e o guest seguia com buffer NULL ate faultar em
    // sub_82B8C6B0 stw r29,0(r31=0) pos-signin (lr=0x82B8C6B8).
    // Assinatura provada nos 8 sites guest (r3=0/0x10000000/0x18000000,
    // r4=size, r5=&out, cmpwi r3,0/blt no retorno).
    thread_checkpoint();
    const uint32_t size = ctx.r4.u32;
    const uint32_t out = ctx.r5.u32;
    if (!size || !out) {
        if (out) (void)guest_write_u32(out, 0);
        ctx.r3.u64 = 0x80070057u;  // E_INVALIDARG
        return;
    }
    const uint32_t ptr = pool_allocate(size);
    if (!ptr || !guest_write_u32(out, ptr)) {
        if (ptr) (void)pool_free(ptr);
        (void)guest_write_u32(out, 0);
        ctx.r3.u64 = 0x8007000Eu;  // E_OUTOFMEMORY
        return;
    }
    ctx.r3.u64 = 0;
}
void __imp__XamFree(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32 && !pool_free(ctx.r3.u32))
        hle_stub_once("XamFree-unknown");
    ctx.r3.u64 = 0;
}
void __imp__MmQueryAllocationSize(PPCContext& ctx, uint8_t*) {
    std::lock_guard lock(pool_mutex);
    auto it = pool_allocations.find(ctx.r3.u32);
    ctx.r3.u64 = it != pool_allocations.end() ? uint32_t(it->second) : 0;
}
void __imp__MmQueryAddressProtect(PPCContext& ctx, uint8_t*) {
    const bool ok = guest_arena &&
        guest_arena->is_accessible(ctx.r3.u32, 1, PROT_READ);
    ctx.r3.u64 = ok ? 0x04 : 0x01;  // PAGE_READWRITE / PAGE_NOACCESS
}
void __imp__MmQueryStatistics(PPCContext& ctx, uint8_t*) {
    hle_stub_once("MmQueryStatistics");
    // Zera a estrutura (tamanho nao documentado; 0x60 cobre o uso comum).
    if (ctx.r3.u32 && guest_arena->is_accessible(ctx.r3.u32, 0x60, PROT_WRITE))
        std::memset(guest_arena->base() + ctx.r3.u32, 0, 0x60);
    ctx.r3.u64 = 0;
}
void __imp__MmMapIoSpace(PPCContext& ctx, uint8_t*) {
    hle_stub_once("MmMapIoSpace");
    // Alias fisico A0000000 cobre 512 MiB (arena ja mapeia).
    ctx.r3.u64 = ctx.r3.u32 < 0x20000000 ? 0xA0000000u | ctx.r3.u32 : 0;
}
void __imp__MmSetAddressProtect(PPCContext& ctx, uint8_t*) {
    hle_stub_once("MmSetAddressProtect");
    ctx.r3.u64 = 0;
}
void __imp__NtQueryVirtualMemory(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NtQueryVirtualMemory");
    ctx.r3.u64 = kStatusNotSupported;
}

// ---- video / present ----
void __imp__VdSwap(PPCContext& ctx, uint8_t* base) {
    thread_checkpoint();
    // rodada13 experimento, rodada14 default: VdSwap real do kernel
    // guest (sub_82B15F20) enfileira a apresentacao (device+16980,
    // tail +17112), chama callback device+16944 e o vblank
    // (sub_82B15DF0) incrementa concluidas device+16976. O bypass HLE
    // abaixo nunca contabilizava: f16976=0 p/ sempre, pendente
    // (submetidas-concluidas) passava de 15 e o Present girava no
    // poll de fence. So virou default depois do MMIO posted
    // (xenos_device.cpp): o drain escreve o front em 0x7fc86110
    // segurando o spinlock guest e a espera sincrona de 5 s matava
    // o processo. F1_VDSWAP_GUEST=0 volta ao bypass HLE (A/B).
    static const bool guest_swap = [] {
        const char* e = std::getenv("F1_VDSWAP_GUEST");
        return !e || std::strcmp(e, "0") != 0;
    }();
    // Rodada34 integrador (C2): freeze NODUMP = espera circular da fila
    // present guest (WAIT descriptor+4==0 libera so quando o drain
    // conclui, atras do WAIT); dump por latch e o pacing 60Hz do
    // bypass mascaravam. Virar bypass default NAO: f16976 nao
    // contabiliza e o callback present guest some (r13/r14). Pacing
    // 60Hz ANTES do enqueue guest reproduz a cadencia do bypass
    // mantendo fila/callback/contabilidade; no Xbox real o VdSwap
    // bloqueia ate o vblank. Custo no pace atual (~2-4 swap/s):
    // <=16,7ms/swap. F1_VDSWAP_PACE=0 = legado sem pacing (A/B);
    // F1_VDSWAP_PACE_US ajusta o intervalo.
    static const bool vdswap_pace = [] {
        const char* e = std::getenv("F1_VDSWAP_PACE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    if (guest_swap && vdswap_pace) {
        static const int64_t pace_us = [] {
            const char* e = std::getenv("F1_VDSWAP_PACE_US");
            const long v = e ? std::atol(e) : 16667;
            return int64_t(v < 0 ? 0 : v);
        }();
        if (pace_us > 0) {
            static std::mutex pace_mutex;
            static std::chrono::steady_clock::time_point next_swap{};
            std::lock_guard lock(pace_mutex);
            const auto now = std::chrono::steady_clock::now();
            if (next_swap.time_since_epoch().count() && now < next_swap)
                std::this_thread::sleep_until(next_swap);
            const auto after = std::chrono::steady_clock::now();
            next_swap = std::max(after, next_swap) +
                        std::chrono::microseconds(pace_us);
            if (next_swap < after) next_swap = after;
        }
    }
    // Rodada34 integrador: pace 16,7ms sozinho NAO destravou o nodump
    // (run-r34int-nodump180: swap=161 em <5s, f16976=5, freeze no WAIT
    // descriptor+4). O burst inicial enfileira 161 apresentacoes antes
    // do drain concluir; a fila do display real e finita e o proprio
    // guest gira no Present com pendente>15 (r13). Backpressure: antes
    // do enqueue, espera pendentes (f16968-f16976) <= MAX, escape 3s
    // logado p/ nao virar deadlock se o drain morrer.
    // Rodada36: default 12->2. Com 12 o plateau fence pre-menu caiu
    // 3/3 runs VM (fence ~6,6k, mgr~180, IB nunca snapshotado); com 2
    // passou 2/3 e o steady ficou 1,24-1,36 seq/s (produtor menos a
    // frente do parser/worker = menos reuso de segmento/IB em voo).
    // F1_VDSWAP_BP=0 desliga; F1_VDSWAP_BP_MAX ajusta o teto.
    static const bool vdswap_bp = [] {
        const char* e = std::getenv("F1_VDSWAP_BP");
        return !e || std::strcmp(e, "0") != 0;
    }();
    if (guest_swap && vdswap_bp && guest_arena) {
        static const uint32_t bp_max = [] {
            const char* e = std::getenv("F1_VDSWAP_BP_MAX");
            const long v = e ? std::atol(e) : 2;
            return uint32_t(v < 1 ? 1 : v);
        }();
        const uint32_t device =
            graphics_user_data.load(std::memory_order_relaxed);
        // Escape desliga o BP no processo: se o drain esta morto ou os
        // campos nao sao os esperados, repetir 3s/swap viraria crawl.
        static std::atomic<bool> bp_disabled{false};
        if (device && !bp_disabled.load(std::memory_order_relaxed)) {
            const auto deadline = std::chrono::steady_clock::now() +
                                  std::chrono::milliseconds(3000);
            bool waited = false;
            for (;;) {
                uint32_t submitted = 0, completed = 0;
                if (!guest_arena->read_be32(device + 16968, submitted) ||
                    !guest_arena->read_be32(device + 16976, completed))
                    break;
                // f16976 pode passar f16968 (drain conta entradas
                // alem das submetidas via VdSwap): diff assinado,
                // senao underflow espera o escape a cada swap.
                const int64_t diff =
                    int64_t(submitted) - int64_t(completed);
                const uint32_t pending = diff > 0 ? uint32_t(diff) : 0;
                if (pending <= bp_max) break;
                if (std::chrono::steady_clock::now() >= deadline) {
                    bp_disabled.store(true, std::memory_order_relaxed);
                    std::fprintf(stderr,
                                 "VDSWAP_BP escape pending=%u max=%u "
                                 "(drain parado, BP desligado)\n",
                                 pending, bp_max);
                    break;
                }
                waited = true;
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            if (waited) {
                static std::atomic<uint64_t> bp_waits{0};
                const uint64_t n = bp_waits.fetch_add(1) + 1;
                if (n == 1 || n % 600 == 0)
                    std::fprintf(stderr, "VDSWAP_BP wait n=%llu max=%u\n",
                                 static_cast<unsigned long long>(n), bp_max);
            }
        }
    }
    if (guest_swap) {
        const uint32_t front = ctx.r3.u32;
        const uint64_t lr = ctx.lr;
        sub_82B15F20(ctx, base);
        const uint64_t count = diag_note_vd_swap();
        diag_last_swap_ms.store(diag_now_ms(), std::memory_order_relaxed);
        if (count == 1 || count % (f1log::verbose() ? 60 : 600) == 0)
            std::fprintf(stderr,
                         "VD_SWAP count=%llu (guest sub_82B15F20) "
                         "r3=%08x lr=0x%08llx\n",
                         static_cast<unsigned long long>(count), front,
                         static_cast<unsigned long long>(lr));
        ctx.r3.u64 = 0;
        return;
    }
    // Fronteira de apresentacao do guest. Antes era trap noreturn: o
    // titulo morria no 1o present. Pacing ~60 Hz p/ nao girar a 100%
    // nem travar esperando vsync que nunca vem; o frame real sai pelo
    // EVENT_WRITE_SHD/host blit (integration).
    static std::mutex swap_mutex;
    static std::chrono::steady_clock::time_point next_frame{};
    {
        std::lock_guard lock(swap_mutex);
        const auto now = std::chrono::steady_clock::now();
        if (next_frame.time_since_epoch().count() && now < next_frame)
            std::this_thread::sleep_until(next_frame);
        const auto after = std::chrono::steady_clock::now();
        next_frame = std::max(after, next_frame) +
                     std::chrono::microseconds(16667);
        if (next_frame < after) next_frame = after;
    }
    const uint64_t count = diag_note_vd_swap();
    diag_last_swap_ms.store(diag_now_ms(), std::memory_order_relaxed);
    if (count == 1 || count % (f1log::verbose() ? 60 : 600) == 0)
        std::fprintf(stderr,
                     "VD_SWAP count=%llu (pacing 60Hz) r3=%08x r4=%08x "
                     "r5=%08x lr=0x%08llx\n",
                     static_cast<unsigned long long>(count), ctx.r3.u32,
                     ctx.r4.u32, ctx.r5.u32,
                     static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}
void __imp__VdPersistDisplay(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdPersistDisplay");
    ctx.r3.u64 = 0;
}
void __imp__VdSetDisplayMode(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdSetDisplayMode");
    ctx.r3.u64 = 0;
}
void __imp__VdSetDisplayModeOverride(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdSetDisplayModeOverride");
    ctx.r3.u64 = 0;
}
void __imp__VdGetCurrentDisplayInformation(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdGetCurrentDisplayInformation");
    ctx.r3.u64 = 0;
}
void __imp__VdGetSystemCommandBuffer(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdGetSystemCommandBuffer");
    if (ctx.r3.u32) (void)guest_write_u32(ctx.r3.u32, 0);
    ctx.r3.u64 = 0;
}
void __imp__VdInitializeScalerCommandBuffer(PPCContext& ctx, uint8_t*) {
    hle_stub_once("VdInitializeScalerCommandBuffer");
    ctx.r3.u64 = 0;
}
void __imp__VdEnableDisableClockGating(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;
}

// ---- audio v197: pump guest 187,5 Hz + downmix + AAudio (bloco v197) ----
void __imp__XAudioRegisterRenderDriverClient(PPCContext& ctx, uint8_t*) {
    v197::xaudio_register(ctx);
}
void __imp__XAudioUnregisterRenderDriverClient(PPCContext& ctx, uint8_t*) {
    v197::xaudio_unregister(ctx);
}
void __imp__XAudioSubmitRenderDriverFrame(PPCContext& ctx, uint8_t*) {
    v197::xaudio_submit(ctx);
}
void __imp__XAudioGetSpeakerConfig(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XAudioGetSpeakerConfig");
    if (ctx.r3.u32) (void)guest_write_u32(ctx.r3.u32, 0x00010001);
    ctx.r3.u64 = 0;
}
void __imp__XAudioEnableDucker(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
static void xaudio_float_out(PPCContext& ctx, float value) {
    uint32_t bits;
    std::memcpy(&bits, &value, 4);
    if (ctx.r3.u32) (void)guest_write_u32(ctx.r3.u32, bits);
    ctx.r3.u64 = 0;
}
void __imp__XAudioGetDuckerLevel(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, 0.0f);
}
void __imp__XAudioGetDuckerThreshold(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, -30.0f);
}
void __imp__XAudioGetDuckerAttackTime(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, 0.0f);
}
void __imp__XAudioGetDuckerHoldTime(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, 0.0f);
}
void __imp__XAudioGetDuckerReleaseTime(PPCContext& ctx, uint8_t*) {
    xaudio_float_out(ctx, 0.0f);
}
void __imp__XAudioGetVoiceCategoryVolume(PPCContext& ctx, uint8_t*) {
    // (category, float* out)
    uint32_t bits;
    const float one = 1.0f;
    std::memcpy(&bits, &one, 4);
    if (ctx.r4.u32) (void)guest_write_u32(ctx.r4.u32, bits);
    ctx.r3.u64 = 0;
}
void __imp__XMACreateContext(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XMACreateContext");
    ctx.r3.u64 = 0x80004005;  // E_FAIL: sem decoder XMA
}
void __imp__XMAReleaseContext(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamVoiceCreate(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamVoiceCreate");
    ctx.r3.u64 = 0x80004005;
}
void __imp__XamVoiceClose(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamVoiceSubmitPacket(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamVoiceHeadsetPresent(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamVoiceIsActiveProcess(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }

// ---- input / usuario / locale ----
// Perfil local unico (user 0) + controle conectado neutro: sem isso o
// menu tende a parar em "conecte o controle / faca sign-in".
constexpr uint32_t kLocalXuidHi = 0xE0000000;
constexpr uint32_t kLocalXuidLo = 0x00000001;
void __imp__XamInputGetCapabilities(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (user, flags, XINPUT_CAPABILITIES* out) — 20 bytes
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    const uint32_t out = ctx.r5.u32;
    if (!out || !guest_arena->is_accessible(out, 20, PROT_WRITE)) {
        ctx.r3.u64 = 87;  // ERROR_INVALID_PARAMETER
        return;
    }
    std::memset(guest_arena->base() + out, 0, 20);
    guest_arena->base()[out] = 1;      // type: gamepad
    guest_arena->base()[out + 1] = 1;  // subtype: gamepad
    // v197: gamepad caps BE em +4 (buttons/lt/rt/thumbs maximos); flags e
    // vibracao zerados (rumble aceito e ignorado no SetState).
    (void)guest_write_u16(out + 4, 0xFFFF);
    guest_arena->base()[out + 6] = 255;  // lt max
    guest_arena->base()[out + 7] = 255;  // rt max
    for (uint32_t i = 0; i < 4; ++i)
        (void)guest_write_u16(out + 8 + i * 2, 32767);
    ctx.r3.u64 = 0;
}
void __imp__XamInputSetState(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = ctx.r3.u32 == 0 ? 0 : 1167;  // rumble: aceita e ignora
}
void __imp__XamInputGetKeystrokeEx(PPCContext& ctx, uint8_t*) {
    // rodada17 frente C: se o skip do attract le keystroke (e nao
    // GetState), o 1167 fixo nunca pula. Diag F1_DIAG_INPUT conta.
    static const bool diag_input = [] {
        const char* e = std::getenv("F1_DIAG_INPUT");
        return e && std::strcmp(e, "0") != 0;
    }();
    if (diag_input) {
        static std::atomic<uint64_t> calls{0};
        const uint64_t n = calls.fetch_add(1, std::memory_order_relaxed) + 1;
        if (n <= 4 || n % 600 == 0) {
            std::fprintf(stderr,
                         "INPUT_DIAG keystroke=%llu r3=%u r4=0x%x r5=0x%x "
                         "lr=0x%08llx tid=%u\n",
                         static_cast<unsigned long long>(n), ctx.r3.u32,
                         ctx.r4.u32, ctx.r5.u32,
                         static_cast<unsigned long long>(ctx.lr),
                         f1_thread_runtime::GuestThread::current_thread_id());
            std::fflush(stderr);
        }
    }
    ctx.r3.u64 = 1167;  // sem teclado/tecla
}
void __imp__XCustomGetLastActionPressEx(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XCustomGetLastActionPressEx");
    ctx.r3.u64 = 1167;
}
void __imp__XamGetLanguage(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 1;  // English, consistente com ExGetXConfigSetting
}
void __imp__XamUserGetName(PPCContext& ctx, uint8_t*) {
    // (user, buffer, size)
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    static constexpr char name[] = "Player 1";
    const uint32_t size = std::min<uint32_t>(ctx.r5.u32, sizeof(name));
    if (!ctx.r4.u32 || !guest_arena->is_accessible(ctx.r4.u32, size, PROT_WRITE)) {
        ctx.r3.u64 = 87;
        return;
    }
    guest_arena->write_bytes(ctx.r4.u32, name, size);
    if (size) guest_arena->base()[ctx.r4.u32 + size - 1] = 0;
    ctx.r3.u64 = 0;
}
void __imp__XamUserGetXUID(PPCContext& ctx, uint8_t*) {
    // (user, flags, u64* out) — XUID local fixo, nao e conta real.
    hle_stub_once("XamUserGetXUID-local");
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    if (!guest_write_u64(ctx.r5.u32,
                         (uint64_t(kLocalXuidHi) << 32) | kLocalXuidLo)) {
        ctx.r3.u64 = 87;
        return;
    }
    ctx.r3.u64 = 0;
}
void __imp__XamUserGetSigninInfo(PPCContext& ctx, uint8_t*) {
    // (user, flags, XUSER_SIGNIN_INFO* out)
    // Layout 0x28: xuid u64 +0, dwInfoFlags +8, signin_state +12,
    // dwGuestNumber +16, dwSponsorUserIndex +20, szUserName[16] +24.
    // Rodada23: escrever 0x30 (nome em +0x20) estourava o buffer guest
    // de sub_82D9ED58 (frame 0x90, out=r1+0x50, r30 salvo em r1+0x78):
    // o memset zerava o r30 salvo e o caller faultava em lwz r6,0(r30)
    // pos-video (seq353, lr=0x824DFEB8). Nunca passar de 0x28.
    if (ctx.r3.u32 != 0) { ctx.r3.u64 = 1167; return; }
    const uint32_t out = ctx.r5.u32;
    if (!out || !guest_arena->is_accessible(out, 0x28, PROT_WRITE)) {
        ctx.r3.u64 = 87;
        return;
    }
    std::memset(guest_arena->base() + out, 0, 0x28);
    guest_write_u64(out, (uint64_t(kLocalXuidHi) << 32) | kLocalXuidLo);
    guest_write_u32(out + 12, 1);  // signin_state: SignedInLocally
    std::memcpy(guest_arena->base() + out + 0x18, "Player 1", 9);
    ctx.r3.u64 = 0;
}
void __imp__XamUserCheckPrivilege(PPCContext& ctx, uint8_t*) {
    // (user, privilege, BOOL* out)
    if (ctx.r5.u32) (void)guest_write_u32(ctx.r5.u32, ctx.r3.u32 == 0 ? 1 : 0);
    ctx.r3.u64 = ctx.r3.u32 == 0 ? 0 : 1167;
}
void __imp__XamUserGetAgeGroup(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamUserGetAgeGroup");
    if (ctx.r4.u32) (void)guest_write_u32(ctx.r4.u32, 3);  // adulto
    ctx.r3.u64 = ctx.r3.u32 == 0 ? 0 : 1167;
}
void __imp__XamUserAreUsersFriends(PPCContext& ctx, uint8_t*) {
    if (ctx.r5.u32) (void)guest_write_u32(ctx.r5.u32, 0);
    ctx.r3.u64 = 0;
}
void __imp__XamUserGetMembershipTierFromXUID(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;  // sem assinatura
}
void __imp__XamUserGetOnlineCountryFromXUID(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;
}
void __imp__XamUserGetDeviceContext(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamUserGetDeviceContext");
    ctx.r3.u64 = 1167;
}
void __imp__XamUserReadProfileSettings(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamUserReadProfileSettings");
    complete_overlapped_from_args({ctx.r3.u32, ctx.r4.u32, ctx.r5.u32,
        ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, ctx.r9.u32, ctx.r10.u32}, 1167);
    ctx.r3.u64 = 1167;
}
void __imp__XamGetSystemVersion(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamGetSystemVersion");
    ctx.r3.u64 = 0x00020000;
}
void __imp__XamGetExecutionId(PPCContext& ctx, uint8_t*) {
    // Copia o optional header 0x00040006 (execution id) se existir.
    const uint32_t out = ctx.r3.u32;
    if (!out || !guest_arena->is_accessible(out, 24, PROT_WRITE)) {
        ctx.r3.u64 = 87;
        return;
    }
    std::memset(guest_arena->base() + out, 0, 24);
    const uint32_t count = guest_module::be32(header_bytes.data() + 20);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t offset = 24 + 8 * i;
        if (guest_module::be32(header_bytes.data() + offset) != 0x00040006)
            continue;
        const uint32_t field_offset =
            guest_module::be32(header_bytes.data() + offset + 4);
        if (field_offset + 24 <= header_bytes.size())
            guest_arena->write_bytes(out, header_bytes.data() + field_offset, 24);
        break;
    }
    ctx.r3.u64 = 0;
}
void __imp__XNetLogonGetTitleID(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;
}

// ---- conteudo/save, enumerators, UI, overlapped ----
static uint32_t enumerator_or_error(PPCContext& ctx, const char* name) {
    // Enumerator vazio: menu ve "sem saves/itens" e continua, em vez de
    // morrer no trap. Handle gravado no ultimo arg plausivel nao e
    // determinavel p/ todas as assinaturas; devolvemos o handle em r3
    // via convencao XamCreateEnumeratorHandle e erro nas demais.
    hle_stub_once(name);
    (void)ctx;
    return 0;
}
void __imp__XamCreateEnumeratorHandle(PPCContext& ctx, uint8_t*) {
    // (buffer_size, handle_out?) — grava handle se r4 for ponteiro valido.
    const uint32_t handle = make_empty_enumerator();
    if (ctx.r4.u32 && guest_write_u32(ctx.r4.u32, handle)) {
        ctx.r3.u64 = 0;
        return;
    }
    ctx.r3.u64 = handle;
}
void __imp__XamContentCreateEnumerator(PPCContext& ctx, uint8_t*) {
    enumerator_or_error(ctx, "XamContentCreateEnumerator");
    ctx.r3.u64 = 259;  // ERROR_NO_MORE_ITEMS: sem conteudo enumerado
}
void __imp__XamUserCreateAchievementEnumerator(PPCContext& ctx, uint8_t*) {
    enumerator_or_error(ctx, "XamUserCreateAchievementEnumerator");
    ctx.r3.u64 = 259;
}
void __imp__XamUserCreateStatsEnumerator(PPCContext& ctx, uint8_t*) {
    enumerator_or_error(ctx, "XamUserCreateStatsEnumerator");
    ctx.r3.u64 = 259;
}
void __imp__XamEnumerate(PPCContext& ctx, uint8_t*) {
    // (handle, flags, buffer, size, items_returned_out, overlapped)
    if (ctx.r7.u32) (void)guest_write_u32(ctx.r7.u32, 0);
    complete_overlapped(ctx.r8.u32, 259);
    ctx.r3.u64 = is_empty_enumerator(ctx.r3.u32) ? 259 : 6;
}
void __imp__XamGetPrivateEnumStructureFromHandle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamGetPrivateEnumStructureFromHandle");
    ctx.r3.u64 = 0;
}
void __imp__XamContentCreateEx(PPCContext& ctx, uint8_t*) {
    thread_checkpoint();
    // (user, root_name, content_data, flags, disposition, ...) — cria o
    // diretorio do save em save/<root_name>; arquivos vem via VFS.
    hle_stub_once("XamContentCreateEx");
    auto root_name = guest_read_cstr(ctx.r4.u32, 64);
    if (root_name && !root_name->empty()) {
        const std::string clean =
            guest_hle_pure::normalize_relative(*root_name);
        if (!clean.empty())
            host_mkdir_p(vfs_roots.save + "/" + clean);
        std::fprintf(stderr, "GUEST_CONTENT_CREATE root=%s\n",
                     root_name->c_str());
    }
    complete_overlapped_from_args({ctx.r6.u32, ctx.r7.u32, ctx.r8.u32,
                                   ctx.r9.u32, ctx.r10.u32}, 0);
    ctx.r3.u64 = 0;
}
void __imp__XamContentClose(PPCContext& ctx, uint8_t*) {
    complete_overlapped_from_args({ctx.r4.u32, ctx.r5.u32}, 0);
    ctx.r3.u64 = 0;
}
void __imp__XamContentDelete(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentDelete");
    complete_overlapped_from_args({ctx.r5.u32, ctx.r6.u32, ctx.r7.u32}, 0);
    ctx.r3.u64 = 0;
}
void __imp__XamContentGetDeviceData(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentGetDeviceData");
    ctx.r3.u64 = 1167;
}
void __imp__XamContentGetDeviceState(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentGetDeviceState");
    complete_overlapped_from_args({ctx.r5.u32, ctx.r6.u32}, 0);
    ctx.r3.u64 = 0;  // device presente (save local)
}
void __imp__XamContentGetThumbnail(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentGetThumbnail");
    ctx.r3.u64 = 1167;
}
void __imp__XamContentSetThumbnail(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamContentSetThumbnail");
    ctx.r3.u64 = 0;
}
void __imp__XamGetOverlappedResult(PPCContext& ctx, uint8_t*) {
    // (overlapped, result_out, wait) — tudo completa sincrono aqui.
    uint32_t result = 0;
    guest_read_u32(ctx.r3.u32, result);
    if (ctx.r4.u32) (void)guest_write_u32(ctx.r4.u32, result);
    ctx.r3.u64 = 0;
}
static void show_ui_stub(PPCContext& ctx, const char* name) {
    // UI do sistema nao existe; cancela na hora e completa o overlapped
    // p/ o guest nao esperar evento que nunca vem.
    hle_stub_once(name);
    complete_overlapped_from_args({ctx.r3.u32, ctx.r4.u32, ctx.r5.u32,
        ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, ctx.r9.u32, ctx.r10.u32},
        1223);  // ERROR_CANCELLED
    ctx.r3.u64 = 1223;
}
void __imp__XamShowSigninUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowSigninUI"); }
void __imp__XamShowDeviceSelectorUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowDeviceSelectorUI"); }
void __imp__XamShowMessageBoxUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowMessageBoxUI"); }
void __imp__XamShowMessageBoxUIEx(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowMessageBoxUIEx"); }
void __imp__XamShowKeyboardUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowKeyboardUI"); }
void __imp__XamShowAchievementsUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowAchievementsUI"); }
void __imp__XamShowFriendsUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowFriendsUI"); }
void __imp__XamShowGamerCardUIForXUID(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowGamerCardUIForXUID"); }
void __imp__XamShowMarketplaceUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowMarketplaceUI"); }
void __imp__XamShowDirtyDiscErrorUI(PPCContext& ctx, uint8_t*) { show_ui_stub(ctx, "XamShowDirtyDiscErrorUI"); }
void __imp__XNotifyPositionUI(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamWriteGamerTile(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamWriteGamerTile");
    ctx.r3.u64 = 1167;
}
void __imp__XamTaskSchedule(PPCContext& ctx, uint8_t*) {
    if (r16b_enabled()) std::fprintf(stderr, "R16B XamTaskSchedule r3=%08x r4=%08x r5=%08x r6=%08x lr=%08llx tid=%u\n", ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, (unsigned long long)ctx.lr, f1_thread_runtime::GuestThread::current_thread_id());
    hle_stub_once("XamTaskSchedule");
    ctx.r3.u64 = 0;
}
void __imp__XamTaskCloseHandle(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamTaskShouldExit(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamLoaderSetLaunchData(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XamLoaderLaunchTitle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamLoaderLaunchTitle");
    ctx.r3.u64 = 1167;
}
void __imp__XamLoaderTerminateTitle(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr, "HLE_STUB XamLoaderTerminateTitle: guest pediu "
                         "terminar o titulo, encerrando runner\n");
    std::fflush(stderr);
    _Exit(0);
}
void __imp__XamSessionCreateHandle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamSessionCreateHandle");
    ctx.r3.u64 = 1167;
}
void __imp__XamSessionRefObjByHandle(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XamSessionRefObjByHandle");
    ctx.r3.u64 = 1167;
}
void __imp__XMsgStartIORequest(PPCContext& ctx, uint8_t*) {
    if (r16b_enabled()) std::fprintf(stderr, "R16B XMsgStartIORequest r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x lr=%08llx tid=%u\n", ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, (unsigned long long)ctx.lr, f1_thread_runtime::GuestThread::current_thread_id());
    hle_stub_once("XMsgStartIORequest");
    const uint32_t xmsg_result =
        (r16b_xmsg_ok() && ctx.r3.u32 == 0xfau) ? 0u : 1167u;
    complete_overlapped_from_args({ctx.r6.u32, ctx.r7.u32, ctx.r8.u32,
                                   ctx.r9.u32, ctx.r10.u32}, xmsg_result);
    ctx.r3.u64 = xmsg_result;
}
void __imp__XMsgStartIORequestEx(PPCContext& ctx, uint8_t*) {
    if (r16b_enabled()) std::fprintf(stderr, "R16B XMsgStartIORequestEx r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x lr=%08llx tid=%u\n", ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, (unsigned long long)ctx.lr, f1_thread_runtime::GuestThread::current_thread_id());
    hle_stub_once("XMsgStartIORequestEx");
    const uint32_t xmsg_result =
        (r16b_xmsg_ok() && ctx.r3.u32 == 0xfau) ? 0u : 1167u;
    complete_overlapped_from_args({ctx.r6.u32, ctx.r7.u32, ctx.r8.u32,
                                   ctx.r9.u32, ctx.r10.u32}, xmsg_result);
    ctx.r3.u64 = xmsg_result;
}
void __imp__XMsgInProcessCall(PPCContext& ctx, uint8_t*) {
    if (r16b_enabled()) std::fprintf(stderr, "R16B XMsgInProcessCall r3=%08x r4=%08x r5=%08x r6=%08x r7=%08x r8=%08x lr=%08llx tid=%u\n", ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, (unsigned long long)ctx.lr, f1_thread_runtime::GuestThread::current_thread_id());
    hle_stub_once("XMsgInProcessCall");
    ctx.r3.u64 = (r16b_xmsg_ok() && ctx.r3.u32 == 0xfau) ? 0 : 1167;
}
void __imp__XMsgCancelIORequest(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XMsgCompleteIORequest(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__XexLoadImageHeaders(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XexLoadImageHeaders");
    ctx.r3.u64 = kStatusNoSuchFile;
}

// ---- rede: offline gracioso (sem link, sem travar) ----
static std::atomic<uint32_t> net_last_error{10050};  // WSAENETDOWN
void __imp__NetDll_WSAStartup(PPCContext& ctx, uint8_t*) {
    if (ctx.r4.u32 && guest_arena->is_accessible(ctx.r4.u32, 0x190, PROT_WRITE))
        std::memset(guest_arena->base() + ctx.r4.u32, 0, 0x190);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_WSACleanup(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_WSAGetLastError(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = net_last_error.load();
}
static void net_fail(PPCContext& ctx) {
    net_last_error = 10050;
    ctx.r3.u64 = 0xFFFFFFFF;  // SOCKET_ERROR / INVALID_SOCKET
}
void __imp__NetDll_socket(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_bind(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_connect(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_recv(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_recvfrom(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_send(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_sendto(PPCContext& ctx, uint8_t*) { net_fail(ctx); }
void __imp__NetDll_closesocket(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_select(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_ioctlsocket(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_setsockopt(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll___WSAFDIsSet(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetStartup(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetCleanup(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetGetEthernetLinkStatus(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;  // sem link
}
void __imp__NetDll_XnpLogonGetStatus(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;  // nao logado
}
void __imp__NetDll_XNetGetTitleXnAddr(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32 && guest_arena->is_accessible(ctx.r3.u32, 36, PROT_WRITE))
        std::memset(guest_arena->base() + ctx.r3.u32, 0, 36);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_XNetGetDebugXnAddr(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32 && guest_arena->is_accessible(ctx.r3.u32, 36, PROT_WRITE))
        std::memset(guest_arena->base() + ctx.r3.u32, 0, 36);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_XNetConnect(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetGetConnectStatus(PPCContext& ctx, uint8_t*) {
    ctx.r3.u64 = 0;  // XNET_CONNECT_STATUS_IDLE
}
void __imp__NetDll_XNetCreateKey(PPCContext& ctx, uint8_t*) {
    if (ctx.r3.u32) guest_arena->write_bytes(ctx.r3.u32,
        std::array<uint8_t,16>{}.data(), 16);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_XNetRegisterKey(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetUnregisterKey(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetUnregisterInAddr(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetXnAddrToInAddr(PPCContext& ctx, uint8_t*) {
    net_last_error = 10050;
    ctx.r3.u64 = 1;  // erro
}
void __imp__NetDll_XNetInAddrToXnAddr(PPCContext& ctx, uint8_t*) {
    net_last_error = 10050;
    ctx.r3.u64 = 1;
}
void __imp__NetDll_XNetServerToInAddr(PPCContext& ctx, uint8_t*) {
    net_last_error = 10050;
    ctx.r3.u64 = 1;
}
void __imp__NetDll_XNetXnAddrToMachineId(PPCContext& ctx, uint8_t*) {
    if (ctx.r4.u32) (void)guest_write_u64(ctx.r4.u32, 0);
    ctx.r3.u64 = 0;
}
void __imp__NetDll_XNetQosListen(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }
void __imp__NetDll_XNetQosLookup(PPCContext& ctx, uint8_t*) {
    hle_stub_once("NetDll_XNetQosLookup");
    ctx.r3.u64 = 1;
}
void __imp__NetDll_XNetQosRelease(PPCContext& ctx, uint8_t*) { ctx.r3.u64 = 0; }

// ---- RTL / debug / printf ----
void __imp__DbgPrint(PPCContext& ctx, uint8_t*) {
    auto fmt = guest_read_cstr(ctx.r3.u32, 1024);
    if (fmt && F1_LOG_DUE("guest_dbgprint", 20, 100)) {
        GuestVarArgs args{ctx, 1};
        std::fprintf(stderr, "GUEST_DBGPRINT %s\n",
                     guest_format(*fmt, args).c_str());
    }
    ctx.r3.u64 = 0;
}
void __imp__DbgBreakPoint(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr, "HLE_STUB DbgBreakPoint lr=0x%08llx (ignorado)\n",
                 static_cast<unsigned long long>(ctx.lr));
    ctx.r3.u64 = 0;
}
void __imp__sprintf(PPCContext& ctx, uint8_t*) {
    auto fmt = guest_read_cstr(ctx.r4.u32, 4096);
    if (!fmt || !ctx.r3.u32) { ctx.r3.u64 = 0xFFFFFFFF; return; }
    GuestVarArgs args{ctx, 2};
    const std::string out = guest_format(*fmt, args);
    if (!guest_arena->is_accessible(ctx.r3.u32, out.size() + 1, PROT_WRITE)) {
        ctx.r3.u64 = 0xFFFFFFFF;
        return;
    }
    guest_arena->write_bytes(ctx.r3.u32, out.data(), out.size() + 1);
    ctx.r3.u64 = uint32_t(out.size());
}
void __imp___snprintf(PPCContext& ctx, uint8_t*) {
    // (buffer, size, format, ...)
    auto fmt = guest_read_cstr(ctx.r5.u32, 4096);
    const uint32_t size = ctx.r4.u32;
    if (!fmt || !ctx.r3.u32 || !size) { ctx.r3.u64 = 0xFFFFFFFF; return; }
    GuestVarArgs args{ctx, 3};
    const std::string out = guest_format(*fmt, args);
    const uint32_t fit = std::min<uint32_t>(uint32_t(out.size()), size - 1);
    if (!guest_arena->is_accessible(ctx.r3.u32, fit + 1, PROT_WRITE)) {
        ctx.r3.u64 = 0xFFFFFFFF;
        return;
    }
    guest_arena->write_bytes(ctx.r3.u32, out.data(), fit);
    guest_arena->base()[ctx.r3.u32 + fit] = 0;
    ctx.r3.u64 = uint32_t(out.size());
}
void __imp___vsnprintf(PPCContext& ctx, uint8_t*) {
    // va_list guest nao e determinavel aqui; trata como _snprintf sem args.
    hle_stub_once("_vsnprintf-va_list");
    auto fmt = guest_read_cstr(ctx.r5.u32, 4096);
    const uint32_t size = ctx.r4.u32;
    if (!fmt || !ctx.r3.u32 || !size) { ctx.r3.u64 = 0xFFFFFFFF; return; }
    GuestVarArgs args{ctx, 8};  // sem args: conversoes viram 0/(null)
    const std::string out = guest_format(*fmt, args);
    const uint32_t fit = std::min<uint32_t>(uint32_t(out.size()), size - 1);
    if (!guest_arena->is_accessible(ctx.r3.u32, fit + 1, PROT_WRITE)) {
        ctx.r3.u64 = 0xFFFFFFFF;
        return;
    }
    guest_arena->write_bytes(ctx.r3.u32, out.data(), fit);
    guest_arena->base()[ctx.r3.u32 + fit] = 0;
    ctx.r3.u64 = uint32_t(out.size());
}
void __imp__RtlCompareMemoryUlong(PPCContext& ctx, uint8_t*) {
    // (source, length_bytes, pattern) -> bytes iguais no prefixo
    const uint32_t addr = ctx.r3.u32, length = ctx.r4.u32;
    const uint32_t pattern = ctx.r5.u32;
    uint32_t matched = 0;
    while (matched + 4 <= length) {
        uint32_t value = 0;
        if (!guest_read_u32(addr + matched, value) || value != pattern) break;
        matched += 4;
    }
    ctx.r3.u64 = matched;
}
void __imp__RtlFillMemoryUlong(PPCContext& ctx, uint8_t*) {
    const uint32_t addr = ctx.r3.u32, length = ctx.r4.u32;
    for (uint32_t i = 0; i + 4 <= length; i += 4)
        if (!guest_write_u32(addr + i, ctx.r5.u32)) break;
    ctx.r3.u64 = 0;
}
void __imp__RtlCompareStringN(PPCContext& ctx, uint8_t*) {
    auto a = guest_read_cstr(ctx.r3.u32, ctx.r5.u32 + 1);
    auto b = guest_read_cstr(ctx.r4.u32, ctx.r5.u32 + 1);
    if (!a || !b) { ctx.r3.u64 = 0; return; }
    ctx.r3.s64 = std::strncmp(a->c_str(), b->c_str(), ctx.r5.u32);
}
void __imp__RtlMultiByteToUnicodeN(PPCContext& ctx, uint8_t*) {
    // (dest_wide, dest_bytes, bytes_written_out, src, src_bytes)
    const uint32_t count = std::min(ctx.r7.u32, ctx.r4.u32 / 2);
    uint32_t written = 0;
    for (; written < count; ++written) {
        if (!guest_arena->is_accessible(ctx.r6.u32 + written, 1, PROT_READ) ||
            !guest_write_u16(ctx.r3.u32 + written * 2,
                             guest_arena->base()[ctx.r6.u32 + written]))
            break;
    }
    if (ctx.r5.u32) (void)guest_write_u32(ctx.r5.u32, written * 2);
    ctx.r3.u64 = 0;
}
void __imp__RtlUnicodeToMultiByteN(PPCContext& ctx, uint8_t*) {
    // (dest, dest_bytes, bytes_written_out, src_wide, src_bytes)
    const uint32_t count = std::min(ctx.r4.u32, ctx.r7.u32 / 2);
    uint32_t written = 0;
    for (; written < count; ++written) {
        if (!guest_arena->is_accessible(ctx.r6.u32 + written * 2, 2, PROT_READ))
            break;
        const uint16_t ch = uint16_t(
            guest_arena->base()[ctx.r6.u32 + written * 2] << 8 |
            guest_arena->base()[ctx.r6.u32 + written * 2 + 1]);
        if (!guest_arena->is_accessible(ctx.r3.u32 + written, 1, PROT_WRITE))
            break;
        guest_arena->base()[ctx.r3.u32 + written] = ch < 128 ? char(ch) : '?';
    }
    if (ctx.r5.u32) (void)guest_write_u32(ctx.r5.u32, written);
    ctx.r3.u64 = 0;
}
void __imp__RtlUpcaseUnicodeChar(PPCContext& ctx, uint8_t*) {
    const uint32_t ch = ctx.r3.u32 & 0xFFFF;
    ctx.r3.u64 = (ch >= 'a' && ch <= 'z') ? ch - 32 : ch;
}
static bool write_time_fields(uint32_t out, const guest_hle_pure::TimeFields& f) {
    const uint16_t values[8] = {f.year, f.month, f.day, f.hour,
                                f.minute, f.second, f.milliseconds, f.weekday};
    for (int i = 0; i < 8; ++i)
        if (!guest_write_u16(out + i * 2, values[i])) return false;
    return true;
}
void __imp__RtlTimeToTimeFields(PPCContext& ctx, uint8_t*) {
    uint64_t ticks = 0;
    if (!guest_read_u64(ctx.r3.u32, ticks) ||
        !write_time_fields(ctx.r4.u32,
                           guest_hle_pure::nt_ticks_to_fields(ticks))) {
        ctx.r3.u64 = kStatusInvalidParameter;
        return;
    }
    ctx.r3.u64 = 0;
}
void __imp__RtlTimeFieldsToTime(PPCContext& ctx, uint8_t*) {
    guest_hle_pure::TimeFields f{};
    uint16_t* fields[8] = {&f.year, &f.month, &f.day, &f.hour,
                           &f.minute, &f.second, &f.milliseconds, &f.weekday};
    for (int i = 0; i < 8; ++i) {
        if (!guest_arena->is_accessible(ctx.r3.u32 + i * 2, 2, PROT_READ)) {
            ctx.r3.u64 = 0;
            return;
        }
        *fields[i] = uint16_t(guest_arena->base()[ctx.r3.u32 + i * 2] << 8 |
                              guest_arena->base()[ctx.r3.u32 + i * 2 + 1]);
    }
    ctx.r3.u64 = guest_write_u64(ctx.r4.u32,
                                 guest_hle_pure::fields_to_nt_ticks(f)) ? 1 : 0;
}

// ---- XeCrypt SHA (contexto host-side por endereco) ----
void __imp__XeCryptShaInit(PPCContext& ctx, uint8_t*) {
    std::lock_guard lock(sha_mutex);
    sha1_ctx[ctx.r3.u32] = guest_hle_pure::Sha1{};
    ctx.r3.u64 = 0;
}
void __imp__XeCryptShaUpdate(PPCContext& ctx, uint8_t*) {
    std::lock_guard lock(sha_mutex);
    auto it = sha1_ctx.find(ctx.r3.u32);
    if (it != sha1_ctx.end() && guest_span_readable(ctx.r4.u32, ctx.r5.u32))
        it->second.update(guest_arena->base() + ctx.r4.u32, ctx.r5.u32);
    ctx.r3.u64 = 0;
}
void __imp__XeCryptShaFinal(PPCContext& ctx, uint8_t*) {
    std::lock_guard lock(sha_mutex);
    auto it = sha1_ctx.find(ctx.r3.u32);
    if (it != sha1_ctx.end() && ctx.r4.u32 &&
        guest_arena->is_accessible(ctx.r4.u32, 20, PROT_WRITE)) {
        auto digest = it->second.finish();
        guest_arena->write_bytes(ctx.r4.u32, digest.data(), 20);
        sha1_ctx.erase(it);
    }
    ctx.r3.u64 = 0;
}
void __imp__XeCryptSha(PPCContext& ctx, uint8_t*) {
    // (input, input_len, output, output_len)
    guest_hle_pure::Sha1 sha;
    if (guest_span_readable(ctx.r3.u32, ctx.r4.u32))
        sha.update(guest_arena->base() + ctx.r3.u32, ctx.r4.u32);
    auto digest = sha.finish();
    const uint32_t fit = std::min<uint32_t>(ctx.r6.u32 ? ctx.r6.u32 : 20, 20);
    if (ctx.r5.u32 && guest_arena->is_accessible(ctx.r5.u32, fit, PROT_WRITE))
        guest_arena->write_bytes(ctx.r5.u32, digest.data(), fit);
    ctx.r3.u64 = 0;
}
#define F1_SHA_IMPL(name, map, type, digest_len, is384)                        \
void __imp__XeCrypt##name##Init(PPCContext& ctx, uint8_t*) {                   \
    std::lock_guard lock(sha_mutex);                                           \
    map[ctx.r3.u32] = type(is384);                                             \
    ctx.r3.u64 = 0;                                                            \
}                                                                              \
void __imp__XeCrypt##name##Update(PPCContext& ctx, uint8_t*) {                 \
    std::lock_guard lock(sha_mutex);                                           \
    auto it = map.find(ctx.r3.u32);                                            \
    if (it != map.end() && guest_span_readable(ctx.r4.u32, ctx.r5.u32))        \
        it->second.update(guest_arena->base() + ctx.r4.u32, ctx.r5.u32);      \
    ctx.r3.u64 = 0;                                                            \
}                                                                              \
void __imp__XeCrypt##name##Final(PPCContext& ctx, uint8_t*) {                  \
    std::lock_guard lock(sha_mutex);                                           \
    auto it = map.find(ctx.r3.u32);                                            \
    if (it != map.end() && ctx.r4.u32 &&                                       \
        guest_arena->is_accessible(ctx.r4.u32, digest_len, PROT_WRITE)) {     \
        auto digest = it->second.finish();                                     \
        guest_arena->write_bytes(ctx.r4.u32, digest.data(), digest_len);       \
        map.erase(it);                                                         \
    }                                                                          \
    ctx.r3.u64 = 0;                                                            \
}
F1_SHA_IMPL(Sha256, sha256_ctx, guest_hle_pure::Sha256, 32, )
F1_SHA_IMPL(Sha384, sha512_ctx, guest_hle_pure::Sha512, 48, true)
F1_SHA_IMPL(Sha512, sha512_ctx, guest_hle_pure::Sha512, 64, false)
#undef F1_SHA_IMPL
void __imp__XeKeysConsolePrivateKeySign(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XeKeysConsolePrivateKeySign");
    ctx.r3.u64 = 0x80004005;
}
void __imp__XeKeysConsoleSignatureVerification(PPCContext& ctx, uint8_t*) {
    hle_stub_once("XeKeysConsoleSignatureVerification");
    ctx.r3.u64 = 0x80004005;
}

// ---- terminacao / bugcheck (log nomeado, mesmo destino do trap) ----
void __imp__KeBugCheck(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr, "GUEST_BUGCHECK code=0x%08x lr=0x%08llx\n",
                 ctx.r3.u32, static_cast<unsigned long long>(ctx.lr));
    std::fflush(stderr);
    _Exit(78);
}
void __imp__KeBugCheckEx(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr,
        "GUEST_BUGCHECK code=0x%08x p1=0x%08x p2=0x%08x p3=0x%08x p4=0x%08x lr=0x%08llx\n",
        ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, ctx.r7.u32,
        static_cast<unsigned long long>(ctx.lr));
    std::fflush(stderr);
    _Exit(78);
}
void __imp__HalReturnToFirmware(PPCContext& ctx, uint8_t*) {
    std::fprintf(stderr, "GUEST_HAL_RETURN_TO_FIRMWARE mode=%u (runner encerra)\n",
                 ctx.r3.u32);
    std::fflush(stderr);
    _Exit(0);
}

static PPC_FUNC(enter_main_module) {
    using namespace guest_module;
    thread_services->guest_base = base;
    put32(base + variable, module);
    put32(base + module + 88, header);
    std::memcpy(base + header, header_bytes.data(), header_bytes.size());
    if (!active_pages4k || !guest_arena) {
        std::fputs("Kernel data imports require guest virtual memory\n", stderr);
        _Exit(78);
    }
    const auto map_kernel_data = [&](uint32_t slot, uint32_t token,
                                     const char* name,
                                     std::span<const uint8_t> contents) -> uint32_t {
        if (guest_module::be32(base + slot) != token || contents.empty() ||
            contents.size() > 0x1000) {
            std::fprintf(stderr,
                "xboxkrnl data import mismatch: %s slot=0x%08x token=0x%08x\n",
                name, slot, guest_module::be32(base + slot));
            _Exit(78);
        }
        const auto page = active_pages4k->reserve(0x1000, 0x1000, true);
        if (!page || !active_pages4k->commit(*page, 0x1000,
                GuestVirtualMemory::Access::read_write) ||
            !guest_arena->write_bytes(*page, contents.data(), contents.size())) {
            if (page) (void)active_pages4k->release(*page);
            std::fprintf(stderr, "Could not map xboxkrnl data export %s\n", name);
            _Exit(78);
        }
        put32(base + slot, *page);
        std::fprintf(stderr,
            "Resolved xboxkrnl data export %s slot=0x%08x -> guest=0x%08x (%zu bytes)\n",
            name, slot, *page, contents.size());
        return *page;
    };
    const std::array<uint8_t, 4> null_word{};
    const std::array<uint8_t, 0x1C> object_type{};
    const std::array<uint8_t, 0x1C> critical_section{};
    const std::array<uint8_t, 16> hardware_info = {
        0, 0, 0, 0x20, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    const std::array<uint8_t, 8> kernel_version = {
        0, 2, 0xff, 0xff, 0xff, 0xff, 0x80, 0};
    const std::array<uint8_t, 4> gpu_clock = {0, 0, 1, 0xf4};
    const std::array<uint8_t, 4> module_handle = {
        uint8_t(guest_module::module >> 24), uint8_t(guest_module::module >> 16),
        uint8_t(guest_module::module >> 8), uint8_t(guest_module::module)};
    std::array<uint8_t, 0x400> command_line{};
    constexpr char command[] = "\"default.xex\"";
    std::memcpy(command_line.data(), command, sizeof(command));
    const std::array<uint8_t, 24> timestamp_bundle{};

    // Slots and loader tokens below were decoded from the original XEX's
    // xboxkrnl.exe import descriptors. Values/layouts follow Xenia's public
    // variable mappings; exact-token checks prevent patching another build.
    (void)map_kernel_data(0x820007CC, 0xAE010100, "ExLoadedCommandLine", command_line);
    (void)map_kernel_data(0x820007D0, 0x56010100, "XboxHardwareInfo", hardware_info);
    (void)map_kernel_data(0x820007D4, 0xBE010100, "VdGlobalDevice", null_word);
    (void)map_kernel_data(0x820007D8, 0xBF010100, "VdGlobalXamDevice", null_word);
    (void)map_kernel_data(0x820007E8, 0x66020100, "KeCertMonitorData", null_word);
    (void)map_kernel_data(0x82000828, 0xC0010100, "VdGpuClockInMHz", gpu_clock);
    const uint32_t hsio_lock = map_kernel_data(
        0x82000838, 0xC1010100, "VdHSIOCalibrationLock", critical_section);
    guest_arena->base()[hsio_lock] = 1;
    (void)guest_arena->write_be32(hsio_lock + 16, UINT32_MAX);
    {
        std::lock_guard lock(guest_critical_sections_mutex);
        guest_critical_sections[hsio_lock] = std::make_shared<GuestCriticalSection>();
    }
    bump_cs_epoch(); // r55
    (void)map_kernel_data(0x820008EC, 0x58010100, "XboxKrnlVersion", kernel_version);
    (void)map_kernel_data(0x820008FC, 0x59000100, "KeDebugMonitorData", null_word);
    ex_thread_object_type_address = map_kernel_data(
        0x8200090C, 0x1B000100, "ExThreadObjectType", object_type);
    (void)map_kernel_data(0x8200096C, 0x93010100,
        "XexExecutableModuleHandle", module_handle);
    (void)map_kernel_data(0x82000990, 0x0E000100, "ExEventObjectType", object_type);
    const uint32_t timestamp_bundle_addr = map_kernel_data(
        0x820009EC, 0xAD000100, "KeTimeStampBundle", timestamp_bundle);
    // v194: bundle de tempo vivo. Antes era 24 bytes zerados p/ sempre:
    // qualquer espera baseada em tick do guest nunca avancava.
    // rodada16 frente A (causa do Bink parado): tick_count em +16 e u32
    // em ms (semantica timeGetTime; o CRT do guest le lwz bundle+16 em
    // sub_82EB3650, e o BinkWait sub_8317F1D8 compara esse valor com
    // tempo de frame em ms). Escrever u64 BE em ns fazia o guest ler a
    // palavra alta: +1 a cada 2^32 ns = 4,29 s, video a ~1 frame/143 s,
    // voz Bink drenava os 16 buffers iniciais (~104 submits nao-silencio)
    // e nunca reabastecia. interrupt/system seguem u64 BE em 100 ns.
    std::thread([timestamp_bundle_addr] {
        while (guest_runtime_alive.load()) {
            const uint64_t mono = monotonic_ns();
            guest_write_u64(timestamp_bundle_addr, mono / 100);
            guest_write_u64(timestamp_bundle_addr + 8, nt_ticks_now());
            guest_write_u32(timestamp_bundle_addr + 16,
                            uint32_t(mono / 1000000));
            guest_write_u32(timestamp_bundle_addr + 20, 0);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }).detach();
    prepare_title_thread(*active_pages4k, ctx);
    std::fputs("Entering _xstart with original image and module header\n", stderr);
    _xstart(ctx, base);
}

static int run_mapped_guest(int argc, char** argv,
                            const F1RunnerVulkanContext* external_vulkan) {
    // Rodada21 frente B: throttle do spin A4A0 (poll de fence do present,
    // TU228) dorme 2000us em vez de 500us por padrao. VM A/B 45s: polls
    // 511k->200k/s, sink draws +8%, seq igual; latencia extra <=2ms na
    // thread de present e irrelevante vs frame guest. Env explicita vence.
    if (!std::getenv("F1_FENCE_SPIN_SLEEP_US"))
        setenv("F1_FENCE_SPIN_SLEEP_US", "2000", 0);
    Dl_info runner_image_info{};
    if (dladdr(reinterpret_cast<void*>(&fault), &runner_image_info) != 0)
        runner_image_base = reinterpret_cast<uintptr_t>(runner_image_info.dli_fbase);
    if (argc != 3) return 2;
    vfs_init(argv[2]);  // v194: raizes game/save/cache a partir do XEX
    std::ifstream xex(argv[2], std::ios::binary);
    uint8_t prefix[24];
    if (!xex.read(reinterpret_cast<char*>(prefix), sizeof(prefix))) return 2;
    const auto header_length = guest_module::be32(prefix + 8);
    const auto security_offset = guest_module::be32(prefix + 16);
    if (header_length < sizeof(prefix) || header_length > 0x10000 || !security_offset ||
        uint64_t(security_offset) + 0x17c > UINT32_MAX) return 2;
    uint8_t region_bytes[4]{};
    xex.seekg(uint64_t(security_offset) + 0x178);
    if (!xex.read(reinterpret_cast<char*>(region_bytes), sizeof(region_bytes))) return 2;
    xex_region_mask = guest_module::be32(region_bytes);
    header_bytes.resize(header_length);
    xex.seekg(0);
    if (!xex.read(reinterpret_cast<char*>(header_bytes.data()), header_length) ||
        !guest_module::valid_header(header_bytes)) return 2;
    const uint32_t header_count = guest_module::be32(header_bytes.data() + 20);
    for (uint32_t i = 0; i < header_count; ++i) {
        const uint32_t offset = 24 + 8 * i;
        if (guest_module::be32(header_bytes.data() + offset) != 0x00020104) continue;
        const uint32_t tls_info_offset = guest_module::be32(header_bytes.data() + offset + 4);
        xex.clear();
        xex.seekg(tls_info_offset);
        uint8_t tls_info[16];
        if (!xex.read(reinterpret_cast<char*>(tls_info), sizeof(tls_info))) return 2;
        tls_slot_count = guest_module::be32(tls_info);
        tls_raw_address = guest_module::be32(tls_info + 4);
        tls_data_size = guest_module::be32(tls_info + 8);
        tls_raw_size = guest_module::be32(tls_info + 12);
        break;
    }
    if (!tls_slot_count) { std::fputs("XEX TLS header is missing\n", stderr); return 2; }
    std::ifstream input(argv[1], std::ios::binary);
    std::vector<uint8_t> image(PPC_IMAGE_SIZE);
    if (!input.read(reinterpret_cast<char*>(image.data()), image.size()) ||
        input.peek() != std::char_traits<char>::eof() || input.bad()) {
        std::fputs("Invalid mapped image size or read failure\n", stderr);
        return 2;
    }
    struct sigaction action{};
    action.sa_flags = SA_SIGINFO;
    action.sa_sigaction = fault;
    sigemptyset(&action.sa_mask);
    for (int sig : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGTRAP, SIGABRT})
        if (sigaction(sig, &action, nullptr) != 0) return 2;

    std::vector<ppc_diagnostic::Mapping> mappings;
    for (const auto* symbol = PPCFuncMappings; symbol->host; ++symbol) {
        if (symbol->guest > UINT32_MAX) return 2;
        mappings.push_back({uint32_t(symbol->guest), symbol->host});
    }
    mappings.push_back({0x82C5CE38, f1_guest_82c5ce38});
    mappings.push_back({0x82C5CEF0, f1_guest_82c5cef0});
    mappings.push_back({0x82EBDD90, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD84, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD78, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD6C, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD64, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD58, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD4C, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD40, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD34, f1_guest_hash_tail});
    mappings.push_back({0x82EBDD28, f1_guest_hash_tail});
    mappings.push_back({xam_party_get_user_list, f1_xam_party_get_user_list});
    mappings.push_back({xam_party_send_game_invites, f1_xam_party_send_game_invites});
    mappings.push_back({xam_party_set_custom_data, f1_xam_party_set_custom_data});
    mappings.push_back({xam_unimplemented_export, f1_xam_unimplemented_export});
    mappings.push_back({v197::kXAudioPumpEntry, v197::xaudio_pump_entry});
    mappings.push_back({kIrqPumpEntry, irq_pump_entry});
    PPCContext ctx{};
    active_context = &ctx;
    GuestArena arena;
    guest_arena = &arena;
    GuestVirtualMemory pages4k(arena, 0x00010000, 0x40000000, 0x1000);
    GuestVirtualMemory pages64k(arena, 0x40000000, 0x70000000, 0x10000);
    active_pages64k = &pages64k;
    XboxMemoryImports imports(arena, pages4k, pages64k);
    memory_imports = &imports;
    active_pages4k = &pages4k;
    thread_services = std::make_unique<f1_thread_runtime::ThreadServices>(
        f1_thread_runtime::ThreadServices{arena, pages4k, nullptr, tls_slot_count,
            tls_data_size, tls_raw_address, tls_raw_size, dispatch_guest_entry,
            guest_thread_enter, guest_thread_leave});
    // The original image's .rdata contains a kernel-global pointer to
    // 0x56010100. Model the containing 64 KiB page as zero-filled diagnostic
    // kernel state; the exact console contents have not been verified.
    constexpr uint32_t kernel_global_page = 0x56010000;
    constexpr uint32_t kernel_global_page_size = 0x10000;
    // rodada10: NAO reservar em pages64k. A pagina 0x56010000 no meio do
    // pool 64k fragmentava o espaco (352MB + 415MB) e fazia o reserve de
    // 680MB (0x2a800000, MEM_LARGE_PAGES|MEM_RESERVE) do allocator do
    // guest falhar com 0xC0000017; sem arena, o backing do primeiro pool
    // (TEMPORARY/HEAP 5MB) retornava NULL -> erro 88 no registro do mapa
    // STORAGE -> lookup STORAGE_MANAGER NULL -> erro 22 -> CRT exit.
    // O slot XboxHardwareInfo ja e repontado por map_kernel_data para uma
    // pagina pages4k; aqui so mantemos a pagina acessivel (zerada) caso
    // algum caminho hardcoded leia 0x56010100, sem ocupar o pool.
    if (!arena.protect(kernel_global_page, kernel_global_page_size,
                       PROT_READ | PROT_WRITE)) {
        std::fputs("Could not map inferred guest kernel-global page\n", stderr);
        return 2;
    }
    std::memset(arena.base() + kernel_global_page, 0, kernel_global_page_size);
    // rodada10: MMIO de audio 0x7FEAxxxx (lis 32746). Guest le
    // 0x7FEA1800 (lwbrx) ao inicializar XAudio/Wwise; sem mapeamento
    // era guest fault. Pagina zerada RW, como as paginas de kernel.
    constexpr uint32_t audio_mmio_page = 0x7FEA0000;
    constexpr uint32_t audio_mmio_size = 0x10000;
    if (!arena.protect(audio_mmio_page, audio_mmio_size,
                       PROT_READ | PROT_WRITE)) {
        std::fputs("Could not map guest audio MMIO page\n", stderr);
        return 2;
    }
    std::memset(arena.base() + audio_mmio_page, 0, audio_mmio_size);
    // Xenia maps 0xA0000000-0xBFFFFFFF as 64 KiB physical-memory aliases.
    // The XEX has a pointer to 0xAD000100; provide only its referenced
    // 64 KiB page as zero-filled diagnostic physical state. The contents and
    // alias coherence are not verified against a console.
    constexpr uint32_t referenced_physical_page = 0xAD000000;
    constexpr uint32_t physical_page_size = 0x10000;
    if (!arena.protect(referenced_physical_page, physical_page_size,
                       PROT_READ | PROT_WRITE)) {
        std::fputs("Could not map referenced diagnostic physical-memory page\n", stderr);
        return 2;
    }
    std::memset(arena.base() + referenced_physical_page, 0, physical_page_size);
    std::fprintf(stderr, "Mapped inferred zero-filled physical alias page: 0x%08x\n",
        referenced_physical_page);
    physical_memory = std::make_unique<XboxPhysicalMemory>(arena);
    xenos_vk::VulkanDeviceOwner graphics_vulkan_owner;
    xenos_vk::VulkanDeviceView graphics_vulkan_view{};
    // DrawIntegration declarado antes do device: destrói depois dele; o
    // shutdown explícito abaixo roda com o worker já parado.
    f1_integration::DrawIntegration draw_integration;
    xenos_vk::XenosGraphicsDevice graphics_backend;
    graphics_device = &graphics_backend;
    std::string graphics_error;
    if (!initialize_graphics_backend(graphics_vulkan_owner, graphics_vulkan_view,
                                     graphics_backend, draw_integration,
                                     graphics_error, external_vulkan)) {
        std::fprintf(stderr, "Vulkan/Xenos backend initialization failed: %s\n",
                     graphics_error.c_str());
        graphics_device = nullptr;
        return 2;
    }
    std::fprintf(stderr, "Preparing guest entry: host-base=%p dispatch-entries=%zu\n",
        static_cast<void*>(arena.base()), mappings.size());
    if (!arena.protect(0x93010000, 0x20000, PROT_READ | PROT_WRITE) ||
        !ppc_diagnostic::run(arena, image, mappings, enter_main_module, 0x70000000, 0x200000, ctx)) {
        std::fputs("Guest layout rejected\n", stderr);
        graphics_backend.shutdown();
        draw_integration.shutdown();
        graphics_vulkan_owner.shutdown();
        graphics_device = nullptr;
        return 2;
    }
    guest_runtime_alive = false;
    graphics_backend.shutdown();
    draw_integration.shutdown();
    graphics_vulkan_owner.shutdown();
    graphics_device = nullptr;
    std::fprintf(stderr, "Guest entry returned: r3=0x%llx\n",
        static_cast<unsigned long long>(ctx.r3.u64));
    return 0;
}

extern "C" void __real__Z12sub_82F8FA28R10PPCContextPh(PPCContext&, uint8_t*);
extern "C" void __wrap__Z12sub_82F8FA28R10PPCContextPh(PPCContext& ctx, uint8_t* base) {
    const uint32_t c3 = ctx.r3.u32 & 0x0FFFFFFFu;
    const uint32_t c4 = ctx.r4.u32 & 0x0FFFFFFFu;
    const uint32_t caller_lr = static_cast<uint32_t>(ctx.lr);
    const auto relevant = [](uint32_t p) {
        return (p >= 0x0CDFC450u && p <= 0x0CDFC460u) ||
               (p >= 0x0CDFD260u && p <= 0x0CDFD2D0u);
    };
    F1_LOG_COUNT("trace_hook");
    const bool trace = f1log::verbose() &&
        (caller_lr == 0x82FE6DE4u || relevant(c3) || relevant(c4));
    auto word = [](uint32_t address, uint32_t& value) {
        return guest_arena && guest_arena->read_be32(address, value);
    };
    auto dump = [&](const char* stage) {
        if (!trace) return;
        uint32_t f0=0, f4=0, f8=0, f12=0, f16=0;
        const bool node_ok = word(ctx.r4.u32+0,f0) && word(ctx.r4.u32+4,f4) &&
                             word(ctx.r4.u32+8,f8) && word(ctx.r4.u32+12,f12) &&
                             word(ctx.r4.u32+16,f16);
        std::fprintf(stderr,
            "TRACE_V182_MEMBER stage=%s caller_lr=%08x r3=%08x r4=%08x r31=%08x node_readable=%u node=%08x,%08x,%08x,%08x,%08x guest_tid=%u\n",
            stage, caller_lr, ctx.r3.u32, ctx.r4.u32, ctx.r31.u32, node_ok ? 1u : 0u,
            f0,f4,f8,f12,f16,f1_thread_runtime::GuestThread::current_thread_id());
        auto bytes = [&](const char* label, uint32_t address) {
            if (!guest_arena || !guest_arena->is_accessible(address, 24, PROT_READ)) return;
            std::fprintf(stderr, "TRACE_V182_BYTES stage=%s %s ea=%08x bytes=", stage, label, address);
            for (uint32_t i=0; i<24; ++i) std::fprintf(stderr, "%02x", unsigned(base[address+i]));
            std::fputc('\n', stderr);
        };
        if (relevant(c3) || caller_lr == 0x82FE6DE4u) bytes("list", ctx.r3.u32);
        if (relevant(c4) || caller_lr == 0x82FE6DE4u) bytes("item", ctx.r4.u32);
        std::fflush(stderr);
    };
    dump("before");
    __real__Z12sub_82F8FA28R10PPCContextPh(ctx, base);
    dump("after");
}

int main(int argc, char** argv) {
    return run_mapped_guest(argc, argv, nullptr);
}

extern "C" int f1_runner_run_embedded(const char* mapped_image,
                                       const char* xex_path,
                                       const F1RunnerVulkanContext* vulkan) {
    if (!mapped_image || !xex_path || !vulkan) return 2;
    char* argv[] = {const_cast<char*>("f1runner-embedded"),
                    const_cast<char*>(mapped_image),
                    const_cast<char*>(xex_path)};
    return run_mapped_guest(3, argv, vulkan);
}

extern "C" int f1_runner_validate_vulkan_context(
        const F1RunnerVulkanContext* vulkan) {
    if (!vulkan) return 2;
    if (vulkan->bridge_version < 2 || !vulkan->shared_frame ||
        !vulkan->swapchain_extent.width || !vulkan->swapchain_extent.height) {
        std::fprintf(stderr,
            "SHARED_VULKAN_BRIDGE_GATE version=%u shared_frame=%p extent=%ux%u\n",
            vulkan->bridge_version,
            static_cast<const void*>(vulkan->shared_frame),
            vulkan->swapchain_extent.width, vulkan->swapchain_extent.height);
        return 5;
    }
    xenos_vk::VulkanDeviceView view{};
    std::string error;
    if (!xenos_vk::VulkanDeviceView::attach(
            vulkan->physical_device, vulkan->device, vulkan->graphics_queue,
            vulkan->graphics_queue_family, view, error,
            vulkan->graphics_queue_mutex)) {
        std::fprintf(stderr, "SHARED_VULKAN_ATTACH_FAILED=%s\n", error.c_str());
        return 3;
    }
    xenos_vk::VulkanQueueFence fence;
    if (!fence.initialize(view, error) ||
        !fence.wait_for_prior_submissions(error)) {
        std::fprintf(stderr, "SHARED_VULKAN_FENCE_FAILED=%s\n", error.c_str());
        return 4;
    }
    std::fprintf(stderr,
        "SHARED_VULKAN_CONTEXT_PASS device=%s queue_family=%u synchronized=1 "
        "bridge=v%u swapchain=%ux%u format=%d\n",
        view.properties.deviceName, view.graphics_queue_family,
        vulkan->bridge_version, vulkan->swapchain_extent.width,
        vulkan->swapchain_extent.height,
        static_cast<int>(vulkan->swapchain_format));
    fence.reset();
    return 0;
}

extern "C" int f1_segment_restore_full(uint8_t* base, uint32_t seg) {
    static const bool on = [] {
        const char* e = std::getenv("F1_R48C_RESTART");
        return !e || std::strcmp(e, "0") != 0;  // default ON, =0 rollback
    }();
    if (!on) return 0;
    const int rc = f1_segment_restore(base, seg, seg + 4);
    std::fprintf(stderr, "R48C_RESTART seg=0x%08x rc=%d\n", seg, rc);
    return rc;
}
