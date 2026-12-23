#include "xenos_vk/xenos_device.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <utility>

namespace xenos_vk {

struct XenosGraphicsDevice::WorkerGpuState {
    std::mutex dispatcher_mutex;
    std::function<void(uint32_t, uint32_t, uint32_t)> interrupt_dispatcher;
    uint32_t interrupt_user_data{};
    std::atomic<bool> software_engines_ready{false};
    uint32_t pfp_microcode_address{};
    uint32_t me_microcode_address{};
    std::vector<uint32_t> pending_interrupt_masks;
    std::vector<uint32_t> me_microcode;
};

XenosGraphicsDevice::~XenosGraphicsDevice() { shutdown(); }

bool XenosGraphicsDevice::initialize(const VulkanDeviceView& vulkan,
                                     XenosGuestBridge bridge,
                                     CommandProcessor::PacketHandler type3_handler,
                                     std::string& error) {
    std::lock_guard lock(mmio_mutex_);
    if (initialized_) {
        error = "Xenos virtual device is already initialized";
        return false;
    }
    if (!bridge.read_dwords || !bridge.write_be32) {
        error = "guest read and big-endian writeback bridges are required";
        return false;
    }
    auto fence = std::make_unique<VulkanQueueFence>();
    if (!fence->initialize(vulkan, error)) return false;
    auto* fence_ptr = fence.get();
    auto gpu_state = std::make_shared<WorkerGpuState>();
    auto caller_type3_handler = std::move(type3_handler);
    auto worker = std::make_unique<GpuCommandWorker>(
        [gpu_state, caller_type3_handler = std::move(caller_type3_handler)](
            const PacketView& packet, std::string& packet_error) mutable {
            if (packet.opcode == 0x48) { // PM4_ME_INIT
                if (!gpu_state->software_engines_ready.load(std::memory_order_acquire) ||
                    packet.payload.empty()) {
                    packet_error = "PM4_ME_INIT needs active software engines and a nonempty binary";
                    return false;
                }
                // Xenia retains this binary but executes the PM4 stream in its
                // software command processor; it does not interpret ME firmware.
                gpu_state->me_microcode.assign(packet.payload.begin(),
                                               packet.payload.end());
                return true;
            }
            if (packet.opcode == 0x54) { // rodada10: interrupt do system
                // command buffer (handshake D3D: WAIT_REG_MEM +0==4,
                // +16 callback, +20 contexto, opcode 0x54 mask, WAIT +0==0;
                // o handler guest limpa +0). O interrupt tem que disparar
                // DURANTE o batch: enfileirar p/ depois do batch deadlocka
                // no WAIT +0==0 seguinte.
                if (!packet.payload.empty()) {
                    std::function<void(uint32_t, uint32_t, uint32_t)>
                        dispatcher;
                    uint32_t user_data = 0;
                    {
                        std::lock_guard lock(gpu_state->dispatcher_mutex);
                        dispatcher = gpu_state->interrupt_dispatcher;
                        user_data = gpu_state->interrupt_user_data;
                    }
                    const uint32_t cpu_mask = packet.payload[0];
                    // Rodada19: log por interrupt no worker (14k/300s
                    // VM) com lock de stderr; throttle 20 + cada 1000,
                    // F1_DIAG_HOTLOG=1 restaura completo.
                    static std::atomic<uint64_t> interrupt_log_n{0};
                    static const bool hotlog =
                        std::getenv("F1_DIAG_HOTLOG") != nullptr;
                    const uint64_t log_n = interrupt_log_n.fetch_add(
                        1, std::memory_order_relaxed);
                    if (hotlog || log_n < 20 || log_n % 1000 == 0)
                        std::fprintf(stderr,
                            "PM4_SYSTEM_INTERRUPT mask=0x%08x dispatcher=%u\n",
                            cpu_mask, dispatcher ? 1u : 0u);
                    if (dispatcher) {
                        for (uint32_t cpu = 0; cpu < 6; ++cpu)
                            if (cpu_mask & (1u << cpu))
                                dispatcher(1u, user_data, cpu);
                    }
                }
                return true;
            }
            if (packet.opcode == 0x40) { // PM4_INTERRUPT
                if (!gpu_state->software_engines_ready.load(std::memory_order_acquire)) {
                    packet_error = "PM4_INTERRUPT arrived before engine initialization";
                    return false;
                }
                if (packet.payload.size() != 1) {
                    packet_error = "PM4_INTERRUPT requires one CPU mask dword";
                    return false;
                }
                gpu_state->pending_interrupt_masks.push_back(packet.payload[0]);
                return true;
            }
            if (caller_type3_handler)
                return caller_type3_handler(packet, packet_error);
            packet_error = "unimplemented PM4 type-3 opcode";
            return false;
        }, 128, 1u << 20,
        [fence_ptr](std::string& fence_error) {
            // Rodada33 frente C: drain de fence vazia apos TODO batch
            // PM4 (submit vazio + vkWaitForFences drenando submits
            // async de draw/resolve/latch) serializa worker<->GPU a
            // cada batch (~23k/120s VM, completion_ms~2,2s direto +
            // espera embutida nos flush seguintes). O after_fence
            // (rptr/interrupt/mirror de fence) so cai depois dele.
            // F1_BATCH_FENCE_DRAIN=0 pula o drain p/ A/B: mirror
            // publica apos execucao PM4 no worker, sem esperar GPU;
            // protecoes restantes = gate do parser de segmento +
            // fence monotonico (runner) e flush+fence sincronos nos
            // caminhos que leem RT (resolve/latch/dump). Default
            // legado (drena) ate A/B VM seq/frozen/pink provar.
            static const bool drain = [] {
                const char* e = std::getenv("F1_BATCH_FENCE_DRAIN");
                return !e || std::strcmp(e, "0") != 0;
            }();
            if (!drain) return true;
            return fence_ptr->wait_for_prior_submissions(fence_error);
        }, bridge.read_gpu_dword, bridge.write_gpu_dword);
    bridge_ = std::move(bridge);
    fence_ = std::move(fence);
    worker_ptr_.store(worker.get(), std::memory_order_release);
    worker_ = std::move(worker);
    gpu_state_ = std::move(gpu_state);
    initialized_ = true;
    return true;
}

bool XenosGraphicsDevice::initialize_software_engines(
    uint32_t pfp_microcode_address, uint32_t me_microcode_address,
    std::string& error) {
    std::lock_guard lock(mmio_mutex_);
    if (!initialized_ || !worker_ || !gpu_state_) {
        error = "Xenos command processor is not initialized";
        return false;
    }
    if (!pfp_microcode_address || !me_microcode_address ||
        (pfp_microcode_address & 3u) || (me_microcode_address & 3u)) {
        error = "PFP/ME microcode guest addresses must be nonzero and dword aligned";
        return false;
    }
    gpu_state_->pfp_microcode_address = pfp_microcode_address;
    gpu_state_->me_microcode_address = me_microcode_address;
    gpu_state_->me_microcode.clear();
    gpu_state_->software_engines_ready.store(true, std::memory_order_release);
    return true;
}

bool XenosGraphicsDevice::software_engines_ready() const noexcept {
    std::lock_guard lock(mmio_mutex_);
    return initialized_ && gpu_state_ &&
        gpu_state_->software_engines_ready.load(std::memory_order_acquire);
}

bool XenosGraphicsDevice::initialize_ring(uint32_t guest_ring_address,
                                          uint32_t size_log2,
                                          std::string& error) {
    std::lock_guard lock(mmio_mutex_);
    if (!initialized_ || !worker_) {
        error = "Xenos virtual device is not initialized";
        return false;
    }
    if (size_log2 > 23) {
        error = "Xenos ring size exponent exceeds the 64 MiB safety limit";
        return false;
    }
    const uint32_t ring_bytes = uint32_t{1} << (size_log2 + 3);
    auto candidate = std::make_unique<GuestRingBuffer>(guest_ring_address,
                                                       ring_bytes);
    if (!candidate->valid()) {
        error = "guest ring address or size is invalid";
        return false;
    }
    ring_ = std::move(candidate);
    return true;
}

bool XenosGraphicsDevice::enable_rptr_writeback(uint32_t guest_address,
                                                uint32_t block_size_log2,
                                                std::string& error) {
    std::lock_guard lock(mmio_mutex_);
    if (!initialized_ || !bridge_.write_be32) {
        error = "Xenos virtual device is not initialized";
        return false;
    }
    if ((guest_address & 3u) || block_size_log2 > 30) {
        error = "read-pointer writeback address or block exponent is invalid";
        return false;
    }
    rptr_writeback_address_ = guest_address;
    rptr_block_size_log2_ = block_size_log2;
    rptr_writeback_enabled_ = true;
    return true;
}

XenosMmioResult XenosGraphicsDevice::write_mmio(uint32_t register_index,
                                                uint32_t value) {
    std::unique_lock lock(mmio_mutex_);
    XenosMmioResult result{};
    if (!initialized_ || !worker_) {
        result.status = XenosDeviceStatus::uninitialized;
        result.error = "Xenos virtual device is not initialized";
        return result;
    }
    if (register_index >= CommandProcessor::kRegisterCount) {
        result.status = XenosDeviceStatus::invalid_argument;
        result.error = "MMIO register index is out of range";
        return result;
    }
    if (register_index != kCpWptr) {
        // rodada14 (spin de fence no present): escrita MMIO e posted
        // no hardware real; esperar a conclusao aqui segurando o
        // mmio_mutex_ deadlockava o present. O drain de vblank guest
        // (sub_82B15DF0) escreve o front buffer em 0x7fc86110
        // (reg 0x1844) segurando o spinlock do device guest; a espera
        // sincrona de 5 s enfileirava atras dos batches do worker,
        // bloqueava o doorbell WPTR (mmio_mutex_) e os vblanks
        // seguintes empilhavam threads no spinlock guest (302 vivas,
        // concluidas f16976 paradas em 6/80) ate o timeout matar o
        // processo (_Exit 78 no store). Posted com auto_collect:
        // a ordem em relacao aos batches e a da fila unica do worker,
        // igual ao doorbell assincrono da rodada12. Backpressure fora
        // do mmio_mutex_ se a fila encher. F1_MMIO_SYNC=1 restaura a
        // espera sincrona p/ A/B, mas sem segurar o mmio_mutex_ e com
        // timeout renovavel (mesmo padrao do WPTR sincrono).
        static const bool sync_mmio = std::getenv("F1_MMIO_SYNC") != nullptr;
        for (;;) {
            uint64_t ticket = 0;
            if (worker_->submit_register_write(register_index, value, ticket,
                                               result.error, !sync_mmio)) {
                if (!sync_mmio) {
                    result.status = XenosDeviceStatus::ready;
                    return result;
                }
                ++inflight_wptr_waits_;
                GpuCommandWorker* const worker = worker_.get();
                lock.unlock();
                WorkerCompletion completion;
                for (;;) {
                    completion = worker->wait(ticket,
                                              std::chrono::seconds(5));
                    if (completion.status != WorkerStatus::timed_out)
                        break;
                }
                lock.lock();
                --inflight_wptr_waits_;
                inflight_cv_.notify_all();
                if (completion.status != WorkerStatus::completed) {
                    result.status = XenosDeviceStatus::failed;
                    result.error = completion.error;
                    return result;
                }
                result.status = XenosDeviceStatus::ready;
                return result;
            }
            if (!worker_->outstanding_batches()) {
                result.status = XenosDeviceStatus::unavailable;
                return result;
            }
            // Fila cheia: espera espaco fora do mmio_mutex_ (inflight
            // protege contra shutdown mover o worker) e tenta de novo.
            ++inflight_wptr_waits_;
            GpuCommandWorker* const worker = worker_.get();
            lock.unlock();
            const bool space = worker->wait_for_space(32);
            lock.lock();
            --inflight_wptr_waits_;
            inflight_cv_.notify_all();
            if (!initialized_ || !worker_ || !space) {
                result.status = XenosDeviceStatus::unavailable;
                if (result.error.empty())
                    result.error =
                        "GPU command worker faulted or stopped";
                return result;
            }
        }
    }
    // rodada12: doorbell WPTR assincrono (GPU real nao bloqueia o CPU
    // no doorbell; sincronizacao e pelo fence/identifier, cujo mirror
    // so cai no after_fence apos execucao real). Antes o submitter
    // (parser de segmento guest) esperava o batch inteiro
    // (parse+draws+lavapipe): entrada do parser levava segundos, o
    // produtor limpava/reusava o segmento com copias enfileiradas e o
    // parser drenava em zero-end/callback nulo sem submeter os IBs do
    // fence. Snapshot ring+IB ja e feito sincrono na submissao
    // (submit_available expande IBs), entao reusar ring/IB depois do
    // doorbell e seguro. Backpressure: espera espaco fora do
    // mmio_mutex (inflight protege contra shutdown mover o worker).
    // F1_WPTR_SYNC=1 restaura o comportamento sincrono p/ A/B.
    static const bool async_wptr = std::getenv("F1_WPTR_SYNC") == nullptr;
    if (async_wptr && ring_) {
        ++inflight_wptr_waits_;
        GpuCommandWorker* const worker = worker_.get();
        lock.unlock();
        const bool space = worker->wait_for_space(32);
        lock.lock();
        --inflight_wptr_waits_;
        inflight_cv_.notify_all();
        if (!initialized_ || !worker_) {
            result.status = XenosDeviceStatus::unavailable;
            result.error = "Xenos virtual device is shutting down";
            return result;
        }
        if (!space) {
            result.status = XenosDeviceStatus::unavailable;
            result.error = "GPU command worker faulted or stopped";
            return result;
        }
    }
    uint64_t register_ticket = 0;
    if (!worker_->submit_register_write(kCpWptr, value, register_ticket,
                                         result.error, async_wptr)) {
        result.status = XenosDeviceStatus::unavailable;
        return result;
    }
    if (!async_wptr) {
        const WorkerCompletion register_completion =
            worker_->wait(register_ticket, std::chrono::seconds(5));
        if (register_completion.status != WorkerStatus::completed) {
            result.status = XenosDeviceStatus::failed;
            result.error = register_completion.error;
            return result;
        }
    }
    if (!ring_) {
        result.status = XenosDeviceStatus::ready;
        return result;
    }
    if (!gpu_state_ ||
        !gpu_state_->software_engines_ready.load(std::memory_order_acquire)) {
        result.status = XenosDeviceStatus::unavailable;
        result.error = "WPTR doorbell arrived before software engine initialization";
        return result;
    }
    const uint32_t guest_wptr = value & (ring_->size_dwords() - 1);
    const uint32_t writeback_address = rptr_writeback_address_;
    const uint32_t block_log2 = rptr_block_size_log2_;
    const bool writeback_enabled = rptr_writeback_enabled_;
    const auto writeback = bridge_.write_be32;
    const auto completion_observer = bridge_.notify_fence_completion;
    const auto gpu_state = gpu_state_;
    static const bool diag_timing = std::getenv("F1_DIAG_TIMING") != nullptr;
    static std::atomic<uint64_t> t_expand_ns{0}, t_wait_ns{0}, wptr_n{0};
    const auto t_expand0 = std::chrono::steady_clock::now();
    result.ring = ring_->submit_available(guest_wptr, bridge_.read_dwords,
        *worker_, static_cast<size_t>(-1),
        [writeback, completion_observer, writeback_address, block_log2,
         writeback_enabled, gpu_state](uint32_t completed_rptr,
                                       std::string& callback_error) {
            if (writeback_enabled) {
                const uint64_t block_bytes = uint64_t{1} << block_log2;
                const uint32_t update_words = static_cast<uint32_t>(
                    std::max<uint64_t>(1, block_bytes / sizeof(uint32_t)));
                if ((completed_rptr % update_words) == 0 &&
                    !writeback(writeback_address, completed_rptr)) {
                    callback_error = "guest read-pointer writeback failed";
                    return false;
                }
            }
            for (const uint32_t cpu_mask : gpu_state->pending_interrupt_masks) {
                std::function<void(uint32_t, uint32_t, uint32_t)> dispatcher;
                uint32_t user_data = 0;
                {
                    std::lock_guard lock(gpu_state->dispatcher_mutex);
                    dispatcher = gpu_state->interrupt_dispatcher;
                    user_data = gpu_state->interrupt_user_data;
                }
                if (dispatcher) {
                    for (uint32_t cpu = 0; cpu < 6; ++cpu) {
                        if (cpu_mask & (1u << cpu))
                            dispatcher(1u, user_data, cpu);
                    }
                }
            }
            gpu_state->pending_interrupt_masks.clear();
            if (completion_observer) completion_observer();
            return true;
        }, bridge_.read_indirect_buffer, async_wptr);
    if (diag_timing)
        t_expand_ns.fetch_add(uint64_t(std::chrono::duration_cast<
            std::chrono::nanoseconds>(std::chrono::steady_clock::now() -
                                      t_expand0).count()),
            std::memory_order_relaxed);
    const auto t_wait0 = std::chrono::steady_clock::now();
    if (!async_wptr && result.ring.status == RingStatus::queued) {
        // Surface PM4 and Vulkan failures to the guest MMIO store. Drop the
        // device lock while waiting because the post-fence callback may enter
        // the guest interrupt dispatcher and re-enter this device.
        ++inflight_wptr_waits_;
        GpuCommandWorker* const worker = worker_.get();
        const uint64_t ticket = result.ring.worker_ticket;
        lock.unlock();
        // v194: espera RENOVAVEL em fatias de 5 s (antes: 35 s -> failed
        // -> runner _Exit(78) no store MMIO). Batch longo legitimo
        // (WAIT_REG_MEM esperando fence do CPU, uploads) nao mata o
        // guest; log nomeado a cada 30 s de espera.
        {
            const auto wait_start = std::chrono::steady_clock::now();
            auto next_log = wait_start + std::chrono::seconds(30);
            for (;;) {
                result.worker_completion =
                    worker->wait(ticket, std::chrono::seconds(5));
                if (result.worker_completion.status !=
                    WorkerStatus::timed_out)
                    break;
                const auto now = std::chrono::steady_clock::now();
                if (now >= next_log) {
                    std::fprintf(stderr,
                        "PM4_WPTR_WAIT_PENDING ticket=%llu elapsed_s=%lld "
                        "(timeout renovavel, guest continua)\n",
                        static_cast<unsigned long long>(ticket),
                        static_cast<long long>(
                            std::chrono::duration_cast<std::chrono::seconds>(
                                now - wait_start).count()));
                    std::fflush(stderr);
                    next_log = now + std::chrono::seconds(30);
                }
            }
        }
        if (diag_timing) {
            t_wait_ns.fetch_add(uint64_t(std::chrono::duration_cast<
                std::chrono::nanoseconds>(std::chrono::steady_clock::now() -
                                          t_wait0).count()),
                std::memory_order_relaxed);
            const uint64_t n = wptr_n.fetch_add(1, std::memory_order_relaxed) + 1;
            if (n % 1000 == 0)
                std::fprintf(stderr,
                    "DIAG_TIMING_WPTR n=%llu expand_ms=%llu wait_ms=%llu\n",
                    (unsigned long long)n,
                    (unsigned long long)(t_expand_ns.load(
                        std::memory_order_relaxed) / 1000000),
                    (unsigned long long)(t_wait_ns.load(
                        std::memory_order_relaxed) / 1000000));
        }
        lock.lock();
        --inflight_wptr_waits_;
        inflight_cv_.notify_all();
        if (result.worker_completion.status != WorkerStatus::completed) {
            result.status = XenosDeviceStatus::failed;
            result.error = result.worker_completion.error.empty()
                ? "PM4 worker did not complete the published write pointer"
                : result.worker_completion.error;
            return result;
        }
    }
    if (result.ring.status == RingStatus::queued ||
        result.ring.status == RingStatus::empty ||
        result.ring.status == RingStatus::incomplete_packet) {
        result.status = XenosDeviceStatus::ready;
    } else {
        result.status = XenosDeviceStatus::failed;
        result.error = result.ring.error.empty()
            ? "guest ring rejected the published write pointer"
            : result.ring.error;
    }
    return result;
}

bool XenosGraphicsDevice::read_register(uint32_t register_index,
                                        uint32_t& value) {
    std::lock_guard lock(mmio_mutex_);
    return initialized_ && worker_ && worker_->read_register(register_index, value);
}

uint32_t XenosGraphicsDevice::read_register_from_pm4_handler(
    uint32_t register_index) const noexcept {
    GpuCommandWorker* worker = worker_ptr_.load(std::memory_order_acquire);
    return worker ? worker->read_register_from_handler(register_index) : 0;
}

void XenosGraphicsDevice::read_registers_bulk_from_pm4_handler(
    std::span<const uint32_t> indices, std::span<uint32_t> out) const noexcept {
    GpuCommandWorker* worker = worker_ptr_.load(std::memory_order_acquire);
    if (worker) {
        worker->read_registers_bulk_from_handler(indices, out);
    } else {
        for (uint32_t& v : out) v = 0;
    }
}

void XenosGraphicsDevice::set_system_command_buffer_page(
    uint32_t physical) noexcept {
    if (auto* worker = worker_ptr_.load(std::memory_order_acquire))
        worker->set_system_command_buffer_page(physical);
}

void XenosGraphicsDevice::set_graphics_interrupt_dispatcher(
    std::function<void(uint32_t, uint32_t, uint32_t)> dispatcher,
    uint32_t user_data) {
    std::lock_guard lock(mmio_mutex_);
    if (!gpu_state_) return;
    std::lock_guard state_lock(gpu_state_->dispatcher_mutex);
    gpu_state_->interrupt_dispatcher = std::move(dispatcher);
    gpu_state_->interrupt_user_data = user_data;
}

WorkerCompletion XenosGraphicsDevice::wait_ticket(
    uint64_t ticket, std::chrono::milliseconds timeout) {
    std::lock_guard lock(mmio_mutex_);
    if (!initialized_ || !worker_)
        return {WorkerStatus::stopped, ticket, {}, "Xenos virtual device is stopped"};
    return worker_->wait(ticket, timeout);
}

void XenosGraphicsDevice::shutdown() noexcept {
    std::unique_ptr<GpuCommandWorker> worker;
    std::unique_ptr<GuestRingBuffer> ring;
    std::unique_ptr<VulkanQueueFence> fence;
    {
        std::unique_lock lock(mmio_mutex_);
        if (!initialized_ && !worker_) return;
        initialized_ = false;
        inflight_cv_.wait(lock, [this] { return inflight_wptr_waits_ == 0; });
        ring = std::move(ring_);
        worker = std::move(worker_);
        fence = std::move(fence_);
        bridge_ = {};
        gpu_state_.reset();
        rptr_writeback_enabled_ = false;
    }
    if (worker) worker->shutdown();
    // Só depois do join: nenhum handler pode estar lendo worker_ptr_.
    worker_ptr_.store(nullptr, std::memory_order_release);
    ring.reset();
    fence.reset();
}

std::mutex& XenosGraphicsDevice::vulkan_queue_mutex() {
    if (!fence_) throw std::logic_error("Xenos Vulkan device is not initialized");
    return fence_->queue_mutex();
}

bool XenosGraphicsDevice::ready() const noexcept {
    std::lock_guard lock(mmio_mutex_);
    return initialized_ && worker_ && fence_;
}

}  // namespace xenos_vk
