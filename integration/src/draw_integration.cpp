// Ver f1_draw_integration.h. Correção > performance: um submit+fence por
// draw, uploads por draw (renderer-draw), host MRT serializado por mutex.
#include "f1_draw_integration.h"
#include "xenos_draw/f1_log_gate.h"  // r58 log

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <unordered_map>
#include <utility>

namespace f1_integration {
namespace {

// Rodada13: o sink NÃO lê RB_COPY_*/RB_BLENDCONTROLn/RB_COLORn_INFO do
// register file do CP. O guest escreve esse bloco via SET_CONSTANT tipo 4
// (base 0x2000), que só existe no overlay do DrawBackend; CP ficava 0 e
// todo resolve era dest=0. O snapshot overlay-first vem no PreparedDraw
// (draw.resolve / draw.blends / draw.color_info_raw, ver xenos_draw.h).

// rodada12 throughput diag (F1_DIAG_TIMING=1)
bool diag_timing() {
    static const bool on = std::getenv("F1_DIAG_TIMING") != nullptr;
    return on;
}
// r55 FRAME_TIMING (default ON, rollback F1_FRAME_TIMING=0): o log
// device v235 veio sem nenhuma fase (diag_timing=0 no hub) e o
// ritmo so foi reconstruido por callback de audio. Linha enxuta a
// cada 300 latches no runner.log: ms/seq da janela, draws/seq,
// batches/seq (submits), skipped/seq. Custo: 2 incrementos por
// flush + clock a cada latch. Split prepare/record/fence segue
// F1_DIAG_TIMING (hub diag_timing=1).
bool frame_timing_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_FRAME_TIMING");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
struct FrameTimingState {
    int64_t window_start_ns = 0;
    uint64_t window_seq = 0, window_rendered = 0, window_skipped = 0;
    uint64_t batches_total = 0, batch_draws_total = 0;
    uint64_t window_batches = 0;
    // r57b: submits REAIS (flush+copia resolve+latch+dump) — batches
    // so conta flush_batch e subcontava ~9 copias de resolve/seq.
    uint64_t submits_total = 0, window_submits = 0;
};
FrameTimingState& frame_timing() {
    static FrameTimingState s;
    return s;
}
// r53a frente A: GPU copy direto do buffer adotado no upload de
// textura (default ON; F1_R53_TEX_GPU_COPY=0 = staging legado, A/B
// mesmo binario). ON: buffers do anel de resolve nascem
// TRANSFER_DST|TRANSFER_SRC e a adocao expoe o VkBuffer p/ o
// renderer copiar sem memcpy ext->staging. OFF: anel so DST e
// adopt_vk_buffer=0 (renderer cai no staging; nenhuma copy de
// buffer sem TRANSFER_SRC e gravada).
bool r53_gpu_copy_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R53_TEX_GPU_COPY");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
bool r25_on() {
    static const bool on = std::getenv("F1_R25") != nullptr;
    return on;
}
// Rodada43 frente A (draws auxiliares): censo por superficie/destino/
// tamanho/shader (F1_R43_CENSUS=1, so diag) + corte de draw aux sem
// escrita (F1_R43_SKIP_NOWRITE=0 desliga; default ON r43 (censo 58% aux nowrite, record -12% par dump)). Predicado conservador:
// write_mask=0 em todos os targets exportados (+RT0), depth_write=0,
// stencil_test=0, alpha_to_mask=0. Memexport nao chega aqui (translator
// rejeita alloc export no prepare) e viz condicional (bit 0x100) idem;
// viz query nao-condicional ja nao e implementado guest-visivel.
// O chamador ainda exige aux inicializada e sem clear pendente: com
// clear_next o record faria loadOp CLEAR (escrita real da superficie)
// e virgem faria a transicao inicial que o resolve espera.
bool r43_nowrite(const xenos_draw::PreparedDraw& draw) {
    const auto& ds = draw.state.depth_stencil;
    if (ds.depth_write || ds.stencil_test ||
        draw.state.raster.alpha_to_mask)
        return false;
    const uint32_t export_mask = draw.pixel_shader.color_export_mask;
    if (!draw.mrt_state_valid && export_mask > 1) return false;
    for (uint32_t i = 0; i < 4; ++i) {
        if (i != 0 && !(export_mask & (1u << i))) continue;
        const uint32_t mask = draw.mrt_state_valid
                                  ? draw.blends[i].write_mask
                                  : draw.state.blend.write_mask;
        if (mask != 0) return false;
    }
    return true;
}
bool r43_census_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R43_CENSUS");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
bool r43_skip_nowrite_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R43_SKIP_NOWRITE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}

// Rodada27 diag: fetch constant completa (composite canal/pitch/UV).
std::string tex_desc(const xenos_draw::PreparedTexture& t) {
    const auto& c = t.constant;
    char buf[384];
    std::snprintf(buf, sizeof(buf),
        " tex(base=0x%x mip=0x%x fmt=%u %ux%u tiled=%d pitch=%u endian=%u "
        "swz=0x%x sign=%u%u%u%u clamp=%u%u%u exp=%d mip=%u-%u packed=%d "
        "dim=%u stack=%u)",
        c.base_address, c.mip_address, c.format, c.width, c.height,
        c.tiled ? 1 : 0, c.pitch_pixels, uint32_t(c.endian), c.swizzle,
        c.sign[0], c.sign[1], c.sign[2], c.sign[3], c.clamp[0], c.clamp[1],
        c.clamp[2], c.exp_adjust, c.mip_min, c.mip_max,
        c.packed_mips ? 1 : 0, c.dimension, c.depth_or_stack);
    return buf;
}
int64_t now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}
struct SinkTiming {
    uint64_t record_ns = 0, submit_wait_ns = 0, sink_ns = 0, draws = 0,
             batches = 0;
    // r47b diag split (sem mudanca de comportamento): onde a worker
    // espera fence de batch. reuse = slot cheio (backpressure),
    // drain = drain_async (flush nao-full/scratch/shutdown),
    // reap = destroy dos DrawResources pos-fence na worker.
    uint64_t reuse_wait_ns = 0, reuse_n = 0, drain_wait_ns = 0,
             drain_n = 0, reap_ns = 0, reap_n = 0, reap_res = 0,
             wait_signaled_n = 0, inflight_sum = 0, drain_calls = 0,
             drain_scratch_n = 0, drain_flush_n = 0, scratch_skip_n = 0,
             scratch_bytes_max = 0;
    uint64_t flush_reason_n[8] = {};
    // r48b diag-only: sub-motivos do flush async ("full-*") +
    // histograma de tamanho de batch submetido + flush vazio.
    uint64_t r48_sub_n[6] = {};      // target,resolve,latch,evict,coalesce,other-full
    uint64_t r48_sub_draws[6] = {};
    uint64_t r48_sub_empty[6] = {};
    uint64_t r48_hist[8] = {};       // 1,2-4,5-8,9-16,17-31,32,33-64,65+
    uint64_t r48_submit_ns = 0;      // vkEnd+vkQueueSubmit do flush
    uint64_t evict_retire_n=0, evict_reap_n=0, evict_fallback_n=0, retired_max=0;
    uint64_t graveyard_n=0, graveyard_max=0, graveyard_reap_n=0;  // full,aux,resolve,latch,dump,readback,grow,other
};
// Contexto do wait corrente (worker unica): 0=reuse, 1=drain.
int& r47b_wait_ctx() { static int ctx = 0; return ctx; }
SinkTiming& sink_timing() { static SinkTiming t; return t; }
// Rodada31 frente A: sub-timers do resolve/latch (F1_DIAG_TIMING).
struct ResolveTiming {
    uint64_t flush_ns = 0, submit_ns = 0, pack_ns = 0, latch_ns = 0,
             latch_n = 0, alias_n = 0;
    // Rodada33 frente B: custo do put_rect do stash + packs pulados (modo2).
    uint64_t stash_ns = 0, stash_n = 0, stash_skip_pack_n = 0;
    // Rodada34 frente A: resolves diferidos + espera na completion.
    uint64_t defer_n = 0, defer_wait_ns = 0, defer_complete_n = 0;
    // Rodada45 frente C: resolve coalescido no batch + anel.
    uint64_t coalesce_n = 0, coalesce_ring_max = 0, try_complete_n = 0;
    // Rodada48 frente A lazy-put: pendentes mortos descartados.
    uint64_t lazy_drop_n = 0, lazy_drop_px = 0, lazy_forced_n = 0;
    // Rodada46 frente C: disseccao do latch (complete/flush/record/
    // fence-wait/dump) + contadores do latch async (anel de present).
    uint64_t latch_complete_ns = 0, latch_flush_ns = 0,
             latch_record_ns = 0, latch_wait_ns = 0, latch_dump_ns = 0,
             latch_reuse_wait_ns = 0, latch_async_n = 0,
             latch_skip_complete_n = 0, latch_skip_redundant_n = 0,
             latch_draws_sum = 0, latch_pending_sum = 0,
             latch_inflight_sum = 0;
};
ResolveTiming& resolve_timing() { static ResolveTiming t; return t; }
// Rodada49 frente A (integrador r49, default ON, rollback =0): coalesce
// SELETIVO do resolve no batch aberto + semantica lazy r48 (drop do
// morto, keep em latch/dump/aux-evict, completion so no fetch
// sobreposto/anel cheio/shutdown). So coalesce dest nunca amostrado
// apos resolve (dead>=2, sampled==0; F1_R49_SEL_MODE=0/2 = variantes
// frouxas medidas piores) ou gap resolve->fetch sempre >
// F1_R49_SEL_GAP draws (default 24). Dest amostrado cedo segue lazy r48 (flush+submit
// separado: GPU comeca ja, fence pronta no fetch; coalesce r45 em
// todos movia a espera p/ prepare, defer_wait 28s). Rollback =
// F1_R49_COALESCE_SEL=0 (censo F1_R49_CENSUS=1 mede would-be nos dois
// bracos com o mesmo overhead). Sem thread de completion/mutex no
// stash: put consumido e ~290ms/90s r48 e o decoded e mutado in-place
// enquanto o record copia p/ staging; mutex teria que cobrir
// lookup+copia do record, contencao na worker pelo mesmo custo.
bool r49_sel_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R49_COALESCE_SEL");
        return !e || std::strcmp(e, "0") != 0;  // default ON r49int
    }();
    return on;
}
bool r49_census_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R49_CENSUS");
        return r49_sel_on() || (e && std::strcmp(e, "0") != 0);
    }();
    return on;
}
uint64_t r49_gap_thresh() {
    static const uint64_t v = [] {
        const char* e = std::getenv("F1_R49_SEL_GAP");
        long x = e ? std::atol(e) : 24;
        return uint64_t(x < 0 ? 0 : x);
    }();
    return v;
}
// r57 frente B: coalesce de submits. Censo VM r55: batches
// 13,6/seq (flush res 9,1 + evict 2,2 + tgt 1,3 + latch 1) +
// copia de resolve separada ~9,1/seq + latch 1 = ~24
// vkQueueSubmit/seq p/ 41 draws; no TBDR cada submit re-binna o
// RT. O seletivo r49 so coalescia dest morto/tardio; os demais
// faziam flush do batch (submit 1) + copia em cmd proprio
// (submit 2) e quebravam o batch a cada ~4 draws (hist 1 draw =
// 2571/4861).
// (1) F1_R57_RESOLVE_COALESCE_ALL=1 (OPT-IN, default OFF): copia
// lazy de todos os dests no batch aberto. Medido VM A/B: submits
// 20,5->6,7-12,6/seq mas defer_wait 5,5-19,3s/90 (fetch cedo
// espera o batch inteiro; mesma licao r45) e seq menor — NAO
// promover sem prova device de que submit TBDR paga essa espera.
// (2) F1_R57_SUBMIT_FUSE (default ON, rollback =0): flush do
// batch + copia do resolve lazy num UNICO vkQueueSubmit com 2
// command buffers (batch, copia c/ barreira COLOR_WRITE->
// TRANSFER_READ). Semantica de espera identica ao legado: copia
// submete no mesmo instante, completion pela fence do slot
// (handles slot<->anel trocados; pr.slot/seq + ring_coalesced
// p/ reap/completion reusarem a maquinaria r49). Corta 1 submit
// por resolve writeback com batch aberto (~9/seq) sem mover
// espera nenhuma. Sem batch aberto ja era 1 submit (so copia).
bool r57_coalesce_all_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R57_RESOLVE_COALESCE_ALL");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}
bool r57_submit_fuse_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R57_SUBMIT_FUSE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
struct R57Stats {
    uint64_t coalesced_all = 0, fallback_no_batch = 0, fused = 0;
};
R57Stats& r57() { static R57Stats st; return st; }
struct R49Hist {
    uint64_t resolves = 0, dead = 0, sampled = 0;
    uint64_t min_gap = UINT64_MAX, last_gap = 0;
    bool pending = false, pending_coalesced = false;
    uint64_t pending_draw = 0;
    int32_t px = 0, py = 0;
    uint32_t pw = 0, ph = 0;
};
struct R49State {
    std::unordered_map<uint32_t, R49Hist> hist;
    uint64_t would_coalesce = 0, would_lazy = 0, coalesced = 0;
    uint64_t coalesced_dead = 0, coalesced_sampled = 0;
    uint64_t coalesced_sampled_early = 0, lazy_sampled_early = 0;
    uint64_t fetch_exact = 0, forced_oldest = 0;
    uint64_t resolves_total = 0, wait_coal_ns = 0, wait_lazy_ns = 0;
    // Anel: entrada coalescida descartada so reusa apos a fence do
    // slot do batch (a fence propria da entrada e do uso lazy antigo
    // e pode estar sinalizada com a copia ainda no batch aberto).
    int32_t ring_slot[32];
    uint64_t ring_seq[32] = {};
    bool ring_open[32] = {};
    bool ring_coalesced[32] = {};
    R49State() { for (auto& v : ring_slot) v = -1; }
};
R49State& r49() { static R49State st; return st; }
// Registra o resolve writeback e decide (censo nos dois bracos).
bool r49_decide(uint32_t dest, int32_t x, int32_t y, uint32_t w,
                uint32_t h, uint64_t draw_now) {
    if (!r49_census_on()) return false;
    R49Hist& hh = r49().hist[dest];
    if (hh.pending) {
        const bool overlap = hh.px < x + int32_t(w) &&
                             x < hh.px + int32_t(hh.pw) &&
                             hh.py < y + int32_t(h) &&
                             y < hh.py + int32_t(hh.ph);
        if (overlap) {
            ++hh.dead;
            if (hh.pending_coalesced) ++r49().coalesced_dead;
            hh.pending = false;
        }
    }
    const uint64_t outcomes = hh.dead + hh.sampled;
    static const int mode = [] {
        const char* e = std::getenv("F1_R49_SEL_MODE");
        return e ? std::atoi(e) : 1;
    }();
    // mode1 (default): dest nunca amostrado apos resolve (dead>=2,
    // sampled==0) ou gap sempre tardio. mode0: dead>=sampled (frouxo,
    // medido defer_wait alto). mode2: dead>=4*sampled, outcomes>=8.
    const bool predict =
        mode == 0
            ? (outcomes >= 2 &&
               (hh.dead >= hh.sampled ||
                (hh.sampled > 0 && hh.min_gap > r49_gap_thresh())))
        : mode == 2
            ? (outcomes >= 8 &&
               (hh.dead >= 4 * hh.sampled ||
                (hh.sampled > 0 && hh.min_gap > r49_gap_thresh())))
            : ((hh.dead >= 2 && hh.sampled == 0) ||
               (hh.sampled >= 2 && hh.min_gap > r49_gap_thresh()));
    // Warmup: defer_wait medido todo nos primeiros 600 resolves
    // (boot/shader compile/contencao); coalesce so depois disso.
    static const uint64_t warmup = [] {
        const char* e = std::getenv("F1_R49_SEL_WARMUP");
        long v = e ? std::atol(e) : 600;
        return uint64_t(v < 0 ? 0 : v);
    }();
    const bool predict_warm = predict && r49().resolves_total >= warmup;
    ++r49().resolves_total;
    if (predict_warm) ++r49().would_coalesce; else ++r49().would_lazy;
    ++hh.resolves;
    hh.pending = true;
    hh.pending_coalesced = predict_warm && r49_sel_on();
    hh.pending_draw = draw_now;
    hh.px = x; hh.py = y; hh.pw = w; hh.ph = h;
    return predict_warm;
}
void r49_on_fetch(uint32_t base, uint64_t draw_now) {
    if (!r49_census_on()) return;
    auto it = r49().hist.find(base);
    if (it == r49().hist.end() || !it->second.pending) return;
    R49Hist& hh = it->second;
    ++r49().fetch_exact;
    const uint64_t gap =
        draw_now >= hh.pending_draw ? draw_now - hh.pending_draw : 0;
    ++hh.sampled;
    hh.last_gap = gap;
    if (gap < hh.min_gap) hh.min_gap = gap;
    if (hh.pending_coalesced) {
        ++r49().coalesced_sampled;
        if (gap <= r49_gap_thresh()) ++r49().coalesced_sampled_early;
    } else if (gap <= r49_gap_thresh()) {
        ++r49().lazy_sampled_early;
    }
    hh.pending = false;
}
// Rodada46 frente C: latch async PROMOVIDO default ON no integrador
// r46 (rollback F1_R46_LATCH_ASYNC=0 = legado sincrono). O latch legado submete a
// copia fullscreen RT0->present e ESPERA a fence na worker: a espera
// drena toda a fila (batches async em voo + copia), ~10,8ms/latch no
// nodump90 r45 (5307ms/490), sem copia CPU nem readback (dump/diag
// pink desligados). Async: anel de F1_R46_LATCH_RING imagens de
// present (default 3, 2..4), cada slot com cmd/fence proprios (o
// sync cmd/fence_ sao reusados pelo resolve/dump sem esperar); a
// copia entra na mesma queue depois dos draws e antes dos draws
// seguintes (ordem de submit + dep externa do RP com TRANSFER_READ
// cobre copia->proximo draw; barreira do slot cobre present
// blit/shader -> sobrescrita). Publica sem esperar; a fence do slot
// so e esperada no reuso (ring-1 frames depois) ou antes de dump.
// Host present segura shared.mutex so no record+submit, por isso o
// anel (sobrescrever a imagem publicada com blit em voo seria race).
// F1_R46_LATCH_SKIP_COMPLETE=0 volta a completar o resolve pendente
// no latch (default async pula: completion segue no fetch-hook/
// next-resolve/evict/dump/shutdown, latch nao le o dest do resolve).
bool r46_latch_async_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R46_LATCH_ASYNC");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
uint32_t r46_latch_ring() {
    static const uint32_t ring = [] {
        const char* e = std::getenv("F1_R46_LATCH_RING");
        long v = e ? std::atol(e) : 3;
        if (v < 2) v = 2;
        if (v > 4) v = 4;
        return uint32_t(v);
    }();
    return ring;
}
bool r46_latch_skip_complete_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R46_LATCH_SKIP_COMPLETE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
bool r46_latch_skip_redundant_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R46_LATCH_SKIP_REDUNDANT");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
// Anel de present do latch async, fora do header p/ nao mudar o
// layout de DrawIntegration (dependentes nao recompilam). Chave =
// instancia; shutdown destroi e apaga a entrada (apos queue idle).
struct LatchSlot {
    VkImage image{VK_NULL_HANDLE};
    VkDeviceMemory memory{VK_NULL_HANDLE};
    VkCommandBuffer cmd{VK_NULL_HANDLE};
    VkFence fence{VK_NULL_HANDLE};
    bool in_flight{};
    bool needs_initial{true};
};
struct LatchRing {
    std::array<LatchSlot, 4> slots{};
    uint32_t count{};
    uint32_t cursor{};
    VkExtent2D extent{};
    VkFormat format{VK_FORMAT_UNDEFINED};
    VkDevice device{VK_NULL_HANDLE};
};
std::map<const void*, LatchRing>& latch_rings() {
    static std::map<const void*, LatchRing> rings;
    return rings;
}
// Rodada54 frente E (flicker device v234): 2 latches/swap alternando
// estagios do mesmo frame guest. No video, video-quad (incondicional)
// + ui-resolve publicam ~8,9Hz com swap 4,5/s; o gate do ui-resolve
// (swap_count > last_latched_swap_) usa o contador da thread guest,
// que corre a frente da worker PM4, entao nao garante 1 latch/swap
// na ordem do stream. Correcao: ui-resolve vira candidato diferido —
// o 1o candidato so marca pending; quem publica e o proximo ponto
// completo do stream (video-quad/boundary/swap, que ja latcham e
// limpam o pending) ou o 2o candidato ui-resolve (estagio final,
// quando ha 2 resolves front/frame). Resultado: 1 latch completo
// por swap, sempre no mesmo estagio. Cap de draws evita pending
// eterno se os candidatos param (troca de fase). Rollback
// F1_R54E_LATCH_DEFER=0 = legado (latch imediato no ui-resolve).
bool r54e_latch_defer_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R54E_LATCH_DEFER");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
struct R54eLatchState {
    bool ui_pending{};
    bool cand_seen{};
    uint64_t last_cand_rendered{};
    uint64_t pending_swap{};
    uint64_t pending_rendered{};
    uint64_t cand_n{}, defer_n{}, publish_cand_n{}, publish_cap_n{},
        cleared_by_other_n{}, front_resolve_n{}, front_resolve_ui8_n{},
        suppressed_video_n{};
};
std::map<const void*, R54eLatchState>& r54e_states() {
    static std::map<const void*, R54eLatchState> states;
    return states;
}
bool r31a_alias_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R31A_ALIAS");
        return e && std::strcmp(e, "0") != 0;
    }();
    return on;
}

// r47b: seq de submit no retire do aux-evict (paralelo a
// retired_aux_, fora do header p/ nao mudar layout).
std::map<const void*, std::vector<uint64_t>>& r47b_retired_seq() {
    static std::map<const void*, std::vector<uint64_t>> m;
    return m;
}
// r47b: reap diferido dos DrawResources (graveyard por submit_seq).
std::map<const void*,
         std::vector<std::pair<uint64_t,
                               std::vector<xenos_draw::DrawResources>>>>&
r47b_graveyard() {
    static std::map<
        const void*,
        std::vector<std::pair<uint64_t,
                              std::vector<xenos_draw::DrawResources>>>>
        m;
    return m;
}
// Rodada47 integrador: evict-retire + reap-defer PROMOVIDOS default
// ON (rollback F1_R47B_EVICT_RETIRE=0 / F1_R47B_REAP_DEFER=0 =
// legado drain-all no aux-evict + destroy imediato). A/B limpo
// sequencial flock nodump90 x2/braco (stash fast ON nos dois):
// steady mediano 1,85 vs 1,85 swap/s, submit_wait 13/17 vs
// 6017/6349ms, pkt54 -6,6%, RSS mediano +2,4% (faixas
// sobrepostas), evict_fallback=0, retired_max=5, graveyard_max=17.
// Ganho VM e CPU da worker (-6s/90 de drain); no TBDR o drain-all
// ~15/s fora do caminho e hipotese p/ device, sem prova sem device.
bool r47b_reap_defer_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R47B_REAP_DEFER");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
bool r47b_evict_retire_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R47B_EVICT_RETIRE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}

// Rodada21 frente B: draws por submit. O legado fazia submit+fence wait
// POR DRAW (drena a GPU a cada draw; no Mali TBDR e roundtrip CPU<->GPU
// por draw, ~600 draws/sequence no loading). Batch grava N draws num
// command buffer so e submete/espera 1x. Dados guest ja foram copiados
// CPU-side no prepare/record, entao o guest avancar com batch pendente
// nao invalida nada; leitura do RT (latch/resolve/dump) flush antes.
// F1_BATCH_DRAWS=1 volta ao legado (A/B mesmo binario). Cap 128 = pool
// de descriptors do renderer em batch mode.
uint32_t batch_target() {
    static const uint32_t target = [] {
        const char* e = std::getenv("F1_BATCH_DRAWS");
        long v = e ? std::atol(e) : 32;
        if (v < 1) v = 1;
        if (v > 128) v = 128;
        return uint32_t(v);
    }();
    return target;
}

// Rodada23 frente B: batches em voo sem fence wait (ver header).
// F1_ASYNC_BATCHES=1 volta ao legado sincrono (A/B mesmo binario).
uint32_t async_depth() {
    static const uint32_t depth = [] {
        const char* e = std::getenv("F1_ASYNC_BATCHES");
        long v = e ? std::atol(e) : 4;
        if (v < 1) v = 1;
        if (v > 8) v = 8;
        return uint32_t(v);
    }();
    return depth;
}

std::string hex_opcode(uint8_t opcode) {
    char buffer[8];
    std::snprintf(buffer, sizeof(buffer), "0x%02x", opcode);
    return buffer;
}

std::string hex32(uint32_t value) {
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "0x%08x", value);
    return buffer;
}

void image_barrier(VkCommandBuffer cmd, VkImage image, VkImageLayout old_layout,
                   VkImageLayout new_layout, VkAccessFlags src_access,
                   VkAccessFlags dst_access, VkPipelineStageFlags src_stage,
                   VkPipelineStageFlags dst_stage,
                   VkImageAspectFlags aspect = VK_IMAGE_ASPECT_COLOR_BIT) {
    VkImageMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.oldLayout = old_layout;
    barrier.newLayout = new_layout;
    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.image = image;
    barrier.subresourceRange = {aspect, 0, 1, 0, 1};
    barrier.srcAccessMask = src_access;
    barrier.dstAccessMask = dst_access;
    vkCmdPipelineBarrier(cmd, src_stage, dst_stage, 0, 0, nullptr, 0, nullptr,
                         1, &barrier);
}

}  // namespace

DrawIntegration::~DrawIntegration() { shutdown(); }

bool DrawIntegration::attach(DrawIntegrationConfig config, std::string& error) {
    if (!config.physical || !config.device || !config.queue ||
        !config.read_reg || !config.read_guest) {
        error = "DrawIntegration: physical/device/queue/read_reg/read_guest obrigatorios";
        return false;
    }
    config_ = std::move(config);
    if (!config_.rt_extent.width || !config_.rt_extent.height)
        config_.rt_extent = {1280, 720};
    // Rodada18 frente B (regressao v208 no aparelho): o runner Android
    // passa rt_extent = extent da swapchain (1536x720 no aparelho), mas o RT
    // host e a superficie EDRAM guest (pitch 1280 fmt0), nao a janela.
    // Com rt=1536 o is_front (pitch == largura do RT) classificava o
    // front guest como auxiliar: sequence ficou 0, latch nunca publicou
    // e nem a tela de loading apareceu no device (log v208: PM4_AUX_
    // SURFACE pitch=1280, 0 latch, rendered>=3000). Normaliza p/ o
    // extent guest 1280x720 — identico a VM; o present ja recorta a
    // regiao guest e faz letterbox p/ a swapchain. Extents menores
    // (fixture 64x64) ficam como estao.
    const VkExtent2D requested_rt = config_.rt_extent;
    if (config_.rt_extent.width >= 1280 && config_.rt_extent.height >= 720)
        config_.rt_extent = {1280, 720};
    if (config_.rt_format == VK_FORMAT_UNDEFINED)
        config_.rt_format = VK_FORMAT_R8G8B8A8_UNORM;
    backend_ = std::make_unique<xenos_draw::DrawBackend>(
        config_.read_reg, config_.read_guest,
        [this](const xenos_draw::PreparedDraw& draw, std::string& sink_error) {
            return sink(draw, sink_error);
        });
    backend_->set_bulk_register_reader(config_.read_reg_bulk);  // r53b
    // Rodada33 frente B: stash compartilhado (lookup no prepare do
    // backend, put_rect no sink_resolve). Writer = write_guest p/ sync
    // preguicoso do modo 2 (mismatch/evict/overlap).
    stash_ = std::make_shared<xenos_draw::ResolveStash>();
    r52_pool_ = std::make_shared<R52AdoptPool>();  // r52a
    r52_pool_->device = config_.device;
    if (config_.write_guest) stash_->set_writer(config_.write_guest);
    // Rodada34 frente A: fetch/sync/invalidate sobre o dest do resolve
    // diferido completa o pendente antes de ler stash/guest.
    stash_->set_pending_hook([this](uint32_t base, uint64_t size, int kind) {
        if (kind == 0) r49_on_fetch(base, draws_rendered_);
        if (pending_resolves_.empty() || completing_pending_) return;
        // r48 lazy: completa so os pendentes sobrepostos (puts de
        // dests distintos sao independentes; mesmo dest antigo ja foi
        // descartado no resolve novo). Legado completa ate o
        // sobreposto p/ preservar ordem com readback unico.
        if (lazy_put_on()) {
            auto align32 = [](uint32_t v) {
                return uint64_t((v + 31u) & ~31u);
            };
            completing_pending_ = true;
            for (size_t i = 0; i < pending_resolves_.size();) {
                const auto& pr = pending_resolves_[i];
                const uint64_t b = pr.dest_address;
                const uint64_t en =
                    b + align32(pr.dest_pitch) *
                            align32(pr.copy_height ? pr.copy_height
                                                   : pr.src_h) * 4;
                // kind=1 (invalidate de resolve iminente) no mesmo
                // dest: nao completa; sink_resolve descarta o morto
                // por overlap de rect (ou fetch posterior completa).
                // Sem isso o prepare de todo resolve completava o
                // pendente anterior e o drop nunca disparava (medido).
                if (kind == 1 && pr.dest_address == base) {
                    ++i;
                    continue;
                }
                if (uint64_t(base) < en &&
                    b < uint64_t(base) + size) {
                    const PendingResolve done = pr;
                    pending_resolves_.erase(
                        pending_resolves_.begin() + ptrdiff_t(i));
                    (void)complete_one_pending_resolve(done);
                } else {
                    ++i;
                }
            }
            completing_pending_ = false;
            return;
        }
        auto align32 = [](uint32_t v) { return uint64_t((v + 31u) & ~31u); };
        for (size_t i = 0; i < pending_resolves_.size(); ++i) {
            const auto& pr = pending_resolves_[i];
            const uint64_t b = pr.dest_address;
            const uint64_t en = b + align32(pr.dest_pitch) *
                                        align32(pr.copy_height
                                                    ? pr.copy_height
                                                    : pr.src_h) * 4;
            if (uint64_t(base) < en && b < uint64_t(base) + size) {
                // Completa so ate o sobreposto (ordem do stash
                // preservada); os seguintes seguem diferidos.
                completing_pending_ = true;
                for (size_t k = 0; k <= i && !pending_resolves_.empty();
                     ++k) {
                    const PendingResolve done = pending_resolves_.front();
                    pending_resolves_.erase(pending_resolves_.begin());
                    (void)complete_one_pending_resolve(done);
                }
                completing_pending_ = false;
                return;
            }
        }
    });
    backend_->set_resolve_stash(stash_);
    log_line("R32B_STASH mode=" + std::to_string(stash_->mode()) +
             " (0=legado 1=stash+pack 2=stash-sem-pack-default) alias=" +
             std::string(r31a_alias_on() ? "on" : "off") +
             " defer_resolve=" + (defer_resolve_on() ? "on" : "off"));
    std::string renderer_error;
    renderer_attached_ =
        renderer_.attach(config_.physical, config_.device, renderer_error);
    if (renderer_attached_) {
        renderer_.set_batch_mode(batch_target() > 1);
        // Rodada23 integrador: pool/scratch POR SLOT (reset na
        // reutilizacao apos fence); capacidade = sets de 1 batch.
        // Reader p/ SSBO lazy direto no scratch.
        renderer_.set_batch_capacity(batch_target());
        renderer_.set_ssbo_reader(config_.read_guest);
        renderer_.set_ssbo_borrow(config_.guest_borrow);  // r56b
    }
    if (!renderer_attached_)
        log_line("PM4_DRAW_RENDERER_UNAVAILABLE: " + renderer_error +
                 " (draws serao logados e pulados)");
    else
        log_line("PM4_DRAW_BACKEND_READY rt=" +
                 std::to_string(config_.rt_extent.width) + "x" +
                 std::to_string(config_.rt_extent.height) +
                 " requested_rt=" + std::to_string(requested_rt.width) +
                 "x" + std::to_string(requested_rt.height) +
                 " format=" + std::to_string(config_.rt_format) +
                 " mrt=4 alpha_test=discard rect_list=on resolve=copy" +
                 (config_.write_guest ? "+guest-writeback" : " (sem guest-writeback)") +
                 (config_.shared_frame ? " present=host-rt-blit-ou-shader"
                                       : " present=headless-sem-swapchain"));
    return true;
}

void DrawIntegration::shutdown() {
    if (stash_) stash_->set_pending_hook(nullptr);
    if (!config_.device) return;
    F1SharedFrameState& shared = shared_frame();
    {
        std::lock_guard frame_lock(shared.mutex);
        (void)complete_pending_resolve("shutdown");
        (void)flush_batch("shutdown");
        // r52a: solta owners adotados (buffers voltam ao pool) e
        // destroi o pool com o device ainda vivo.
        if (stash_) stash_->clear_sync();
        if (r52_pool_ && config_.device) {
            for (auto& b : r52_pool_->free_bufs) {
                if (b.buffer) vkDestroyBuffer(config_.device, b.buffer, nullptr);
                if (b.memory) vkFreeMemory(config_.device, b.memory, nullptr);
            }
            r52_pool_->free_bufs.clear();
            r52_pool_->device = VK_NULL_HANDLE;
        }
        r52_pool_.reset();
        // Nenhum blit novo pode referenciar o RT depois daqui; blits já
        // submetidos na mesma queue terminam com o wait idle abaixo.
        shared.image = VK_NULL_HANDLE;
        shared.extent = {};
        shared.format = VK_FORMAT_UNDEFINED;
        shared.guest_width = 0;
        shared.guest_height = 0;
        if (config_.queue) {
            if (config_.queue_mutex) {
                std::lock_guard queue_lock(*config_.queue_mutex);
                (void)vkQueueWaitIdle(config_.queue);
            } else {
                (void)vkQueueWaitIdle(config_.queue);
            }
        }
        if (auto git = r47b_graveyard().find(this);
            git != r47b_graveyard().end()) {
            for (auto& entry : git->second)
                for (auto& r : entry.second) r.destroy(config_.device);
            r47b_graveyard().erase(git);
        }
        if (rt_ready_) {
            renderer_.destroy_host_mrt(mrt_);
            rt_ready_ = false;
        }
        for (auto& [key, aux] : aux_surfaces_)
            renderer_.destroy_host_mrt(aux.mrt);
        aux_surfaces_.clear();
        for (auto& mrt : retired_aux_) renderer_.destroy_host_mrt(mrt);
        retired_aux_.clear();
        r47b_retired_seq().erase(this);
        last_mrt_ = nullptr;
        if (resolve_image_) vkDestroyImage(config_.device, resolve_image_, nullptr);
        if (resolve_memory_) vkFreeMemory(config_.device, resolve_memory_, nullptr);
        resolve_image_ = VK_NULL_HANDLE;
        resolve_memory_ = VK_NULL_HANDLE;
        resolve_extent_ = {};
        if (resolve_readback_) vkDestroyBuffer(config_.device, resolve_readback_, nullptr);
        if (resolve_readback_memory_) vkFreeMemory(config_.device, resolve_readback_memory_, nullptr);
        resolve_readback_ = VK_NULL_HANDLE;
        resolve_readback_memory_ = VK_NULL_HANDLE;
        resolve_readback_size_ = 0;
        for (auto& entry : resolve_ring_) {
            if (entry.buffer) vkDestroyBuffer(config_.device, entry.buffer, nullptr);
            if (entry.memory) vkFreeMemory(config_.device, entry.memory, nullptr);
            if (entry.fence) vkDestroyFence(config_.device, entry.fence, nullptr);
        }
        resolve_ring_.clear();
        // Rodada46: anel do latch async (queue ja idle acima; cmd
        // buffers morrem com o command_pool_ abaixo).
        if (auto rit = latch_rings().find(this);
            rit != latch_rings().end()) {
            for (auto& slot : rit->second.slots) {
                if (slot.image)
                    vkDestroyImage(config_.device, slot.image, nullptr);
                if (slot.memory)
                    vkFreeMemory(config_.device, slot.memory, nullptr);
                if (slot.fence)
                    vkDestroyFence(config_.device, slot.fence, nullptr);
            }
            latch_rings().erase(rit);
        }
        if (present_image_) vkDestroyImage(config_.device, present_image_, nullptr);
        if (present_memory_) vkFreeMemory(config_.device, present_memory_, nullptr);
        present_image_ = VK_NULL_HANDLE;
        present_memory_ = VK_NULL_HANDLE;
        present_extent_ = {};
        present_format_ = VK_FORMAT_UNDEFINED;
        present_needs_initial_transition_ = true;
        draws_since_latch_ = 0;
        ui_draws_since_latch_ = 0;
        last_latched_swap_ = 0;
        if (fence_) vkDestroyFence(config_.device, fence_, nullptr);
        for (auto& slot : async_slots_)
            if (slot.fence) vkDestroyFence(config_.device, slot.fence, nullptr);
        async_slots_.clear();
        if (command_pool_)
            vkDestroyCommandPool(config_.device, command_pool_, nullptr);
        fence_ = VK_NULL_HANDLE;
        command_pool_ = VK_NULL_HANDLE;
        command_buffer_ = VK_NULL_HANDLE;
        sync_command_buffer_ = VK_NULL_HANDLE;
    }
    if (renderer_attached_) {
        renderer_.shutdown();
        renderer_attached_ = false;
    }
    backend_.reset();
    log_line("PM4_DRAW_BACKEND_SHUTDOWN rendered=" +
             std::to_string(draws_rendered_) +
             " skipped=" + std::to_string(draws_skipped_) +
             " packets_skipped=" + std::to_string(packets_skipped_) +
             " frame_boundaries=" + std::to_string(frame_boundaries_) +
             " resolves=" + std::to_string(resolves_done_) + "/" +
             std::to_string(resolves_seen_));
    config_.device = VK_NULL_HANDLE;
}

bool DrawIntegration::handle_packet(const xenos_vk::PacketView& packet,
                                    std::string& /*error*/) {
    if (!backend_) {
        ++packets_skipped_;
        log_skip_once("no-backend", "PM4_TYPE3_SKIPPED sem backend opcode=" +
                                        hex_opcode(packet.opcode));
        return true;
    }
    // EVENT_WRITE_SHD com presentation counter chega aqui via pm4.cpp
    // (integração): é a fronteira de frame conhecida — próximo draw limpa
    // o RT. O writeback do contador é do CommandProcessor.
    if (packet.opcode == 0x58 && !packet.payload.empty() &&
        (packet.payload[0] & 0x80000000u)) {
        ++frame_boundaries_;
        clear_next_draw_ = true;
        clear_depth_draw_ = 1.0f;
        for (auto& [key, aux] : aux_surfaces_) {
            aux.clear_next = true;
            aux.clear_depth = 1.0f;
        }
        // Rodada14 frente D (flicker rosa): fronteira vs draws/pink.
        if (std::getenv("F1_DIAG_PINK"))
            log_line("DIAG_PINK_BOUNDARY boundaries=" +
                     std::to_string(frame_boundaries_) + " rendered=" +
                     std::to_string(draws_rendered_) + " skipped=" +
                     std::to_string(draws_skipped_));
        // Latch na ordem do PM4: todos os draws do frame já passaram pelo
        // sink, o RT contém o frame completo. No loading esse evento para
        // após 6 ocorrências (medido VM rodada14); o latch por VdSwap no
        // sink cobre o regime permanente.
        if (rt_ready_ && !rt_needs_initial_transition_ &&
            draws_since_latch_ > 0) {
            F1SharedFrameState& shared = shared_frame();
            std::lock_guard frame_lock(shared.mutex);
            (void)latch_frame("boundary");
        }
        log_skip_once("present-counter",
                      "PM4_PRESENT_COUNTER fronteira de frame; proximo draw limpa o host RT");
        return true;
    }
    bool handled = false;
    std::string backend_error;
    const bool ok = backend_->handle_type3(packet.opcode, packet.predicate,
                                           packet.payload, handled,
                                           backend_error);
    if (ok && handled) return true;
    if (ok && !handled) {
        // INVALIDATE_STATE (overlay já limpo pelo backend) ou opcode que não
        // é do draw. Unknowns são pulados com log (1x por opcode) em vez de
        // faultar o worker — ver justificativa no header.
        if (packet.opcode == 0x3B) return true;
        ++packets_skipped_;
        if (std::getenv("F1_DIAG_UNKNOWN")) {
            std::string line = "DIAG_UNKNOWN opcode=" + hex_opcode(packet.opcode) + " payload:";
            for (uint32_t v : packet.payload) line += " " + hex32(v);
            log_skip_once("diag-unknown-" + hex_opcode(packet.opcode) + line, line);
        }
        log_skip_once("unknown-" + hex_opcode(packet.opcode),
                      "PM4_TYPE3_SKIPPED_UNKNOWN opcode=" +
                          hex_opcode(packet.opcode) + " payload_dwords=" +
                          std::to_string(packet.payload.size()) +
                          " (semantica nao implementada; pacote ignorado)");
        return true;
    }
    // Erro nomeado do backend (gate de shader/textura/estado, predicado,
    // BIN, leitura guest fora de range...): log + skip, guest continua.
    const bool is_draw = packet.opcode == 0x22 || packet.opcode == 0x36 ||
                         packet.opcode == 0x34 || packet.opcode == 0x35;
    if (is_draw) ++draws_skipped_; else ++packets_skipped_;
    if (r25_on() && is_draw) ++r25_.skip_win[backend_error.substr(0, 110)];
    log_skip_once("err-" + hex_opcode(packet.opcode) + "-" + backend_error,
                  std::string(is_draw ? "PM4_DRAW_SKIPPED" : "PM4_PACKET_SKIPPED") +
                      " opcode=" + hex_opcode(packet.opcode) + ": " +
                      backend_error);
    return true;
}

bool DrawIntegration::ensure_rt(std::string& error) {
    if (rt_ready_) return true;
    if (!renderer_.create_host_mrt(config_.rt_extent.width,
                                   config_.rt_extent.height, config_.rt_format,
                                   VK_FORMAT_D24_UNORM_S8_UINT, 4, mrt_, error))
        return false;
    rt_ready_ = true;
    rt_needs_initial_transition_ = true;
    if (!command_pool_) {
        VkCommandPoolCreateInfo pool{};
        pool.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        pool.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        pool.queueFamilyIndex = config_.queue_family;
        if (vkCreateCommandPool(config_.device, &pool, nullptr,
                                &command_pool_) != VK_SUCCESS) {
            error = "vkCreateCommandPool do draw falhou";
            return false;
        }
        VkCommandBufferAllocateInfo alloc{};
        alloc.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        alloc.commandPool = command_pool_;
        alloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        alloc.commandBufferCount = 1;
        if (vkAllocateCommandBuffers(config_.device, &alloc,
                                     &command_buffer_) != VK_SUCCESS) {
            error = "vkAllocateCommandBuffers do draw falhou";
            return false;
        }
        VkFenceCreateInfo fence_info{};
        fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        if (vkCreateFence(config_.device, &fence_info, nullptr, &fence_) !=
            VK_SUCCESS) {
            error = "vkCreateFence do draw falhou";
            return false;
        }
        sync_command_buffer_ = command_buffer_;
    }
    return true;
}

bool DrawIntegration::ensure_async_slots(std::string& error) {
    if (async_depth() <= 1 || !async_slots_.empty()) return true;
    async_slots_.resize(async_depth());
    for (auto& slot : async_slots_) {
        VkCommandBufferAllocateInfo alloc{};
        alloc.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        alloc.commandPool = command_pool_;
        alloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        alloc.commandBufferCount = 1;
        if (vkAllocateCommandBuffers(config_.device, &alloc, &slot.cmd) !=
            VK_SUCCESS) {
            error = "vkAllocateCommandBuffers async falhou";
            return false;
        }
        VkFenceCreateInfo fence_info{};
        fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        if (vkCreateFence(config_.device, &fence_info, nullptr,
                          &slot.fence) != VK_SUCCESS) {
            error = "vkCreateFence async falhou";
            return false;
        }
    }
    async_current_ = 0;
    return true;
}

bool DrawIntegration::wait_async_slot(uint32_t index) {
    AsyncSlot& slot = async_slots_[index];
    if (!slot.in_flight) return true;
    const int64_t t0 = diag_timing() ? now_ns() : 0;
    if (t0 && vkGetFenceStatus(config_.device, slot.fence) == VK_SUCCESS)
        ++sink_timing().wait_signaled_n;
    const VkResult result = vkWaitForFences(
        config_.device, 1, &slot.fence, VK_TRUE, 30'000'000'000ull);
    if (t0) {
        const uint64_t waited = uint64_t(now_ns() - t0);
        auto& st = sink_timing();
        st.submit_wait_ns += waited;
        if (r47b_wait_ctx() == 1) { st.drain_wait_ns += waited; ++st.drain_n; }
        else { st.reuse_wait_ns += waited; ++st.reuse_n; }
    }
    slot.in_flight = false;
    const int64_t tr0 = diag_timing() ? now_ns() : 0;
    const size_t nres = slot.resources.size();
    if (r47b_reap_defer_on()) {
        // Destroi so entradas bem mais velhas que o slot recem
        // esperado (GPU ja passou delas); as recentes vao p/ o
        // graveyard em vez de vkDestroy com a queue ocupada.
        auto& grave = r47b_graveyard()[this];
        const uint64_t cur_seq = slot.submit_seq;
        for (size_t gi = 0; gi < grave.size();) {
            if (grave[gi].first + 16 < cur_seq || grave.size() > 128) {
                for (auto& r : grave[gi].second) r.destroy(config_.device);
                grave.erase(grave.begin() + gi);
                if (diag_timing()) ++sink_timing().graveyard_reap_n;
            } else {
                ++gi;
            }
        }
        grave.emplace_back(cur_seq, std::move(slot.resources));
        slot.resources.clear();
        if (diag_timing()) {
            auto& st = sink_timing();
            ++st.graveyard_n;
            if (grave.size() > st.graveyard_max)
                st.graveyard_max = grave.size();
        }
    } else {
        for (auto& r : slot.resources) r.destroy(config_.device);
        slot.resources.clear();
    }
    if (tr0) {
        auto& st = sink_timing();
        st.reap_ns += uint64_t(now_ns() - tr0);
        ++st.reap_n; st.reap_res += nres;
    }
    if (result != VK_SUCCESS) {
        log_skip_once("async-fence",
                      "PM4_DRAW_SKIPPED async fence VkResult=" +
                          std::to_string(result));
        return false;
    }
    return true;
}

// Espera todos os batches em voo (ordem de submit) e reseta o
// scratch/pool — unico ponto onde resetar e seguro com async.
bool DrawIntegration::drain_async() {
    if (diag_timing()) ++sink_timing().drain_calls;
    const int saved_ctx = r47b_wait_ctx();
    r47b_wait_ctx() = 1;
    bool ok = true;
    for (;;) {
        uint32_t oldest = UINT32_MAX;
        uint64_t oldest_seq = UINT64_MAX;
        for (uint32_t i = 0; i < async_slots_.size(); ++i)
            if (async_slots_[i].in_flight &&
                async_slots_[i].submit_seq < oldest_seq) {
                oldest_seq = async_slots_[i].submit_seq;
                oldest = i;
            }
        if (oldest == UINT32_MAX) break;
        ok = wait_async_slot(oldest) && ok;
    }
    renderer_.flush_scratch();
    r47b_wait_ctx() = saved_ctx;
    return ok;
}

bool DrawIntegration::sink(const xenos_draw::PreparedDraw& draw,
                           std::string& /*error*/) {
    // r45: completa resolves coalescidos cuja fence ja sinalizou,
    // antes que um fetch dependente force a espera no prepare.
    if (coalesce_resolve_on()) try_complete_pending_resolve();
    if (!renderer_attached_) {
        ++draws_skipped_;
        log_skip_once("renderer-unavailable",
                      "PM4_DRAW_SKIPPED renderer Vulkan indisponivel");
        return true;
    }
    if (draw.state.surface.edram_mode == 6) {
        if (!diag_timing()) return sink_resolve(draw);
        const int64_t tr0 = now_ns();
        const bool ok = sink_resolve(draw);
        static uint64_t t_resolve_ns = 0, resolve_n = 0;
        t_resolve_ns += uint64_t(now_ns() - tr0);
        if (++resolve_n % 600 == 0) {
            const auto& rt = resolve_timing();
            std::fprintf(stderr,
                "DIAG_TIMING_RESOLVE n=%llu resolve_ms=%llu flush_ms=%llu "
                "submit_ms=%llu pack_ms=%llu latch_ms=%llu latch_n=%llu "
                "alias_n=%llu stash_ms=%llu stash_n=%llu "
                "stash_skip_pack=%llu defer_n=%llu defer_wait_ms=%llu defer_complete=%llu "
                "coalesce_n=%llu ring_max=%llu try_complete=%llu "
                "latch_complete_ms=%llu latch_flush_ms=%llu "
                "latch_record_ms=%llu latch_wait_ms=%llu "
                "latch_dump_ms=%llu latch_reuse_wait_ms=%llu "
                "latch_async=%llu latch_skip_complete=%llu "
                "latch_skip_redundant=%llu latch_draws=%llu "
                "latch_pending=%llu latch_inflight=%llu "
                "lazy_drop=%llu lazy_drop_px=%llu lazy_forced=%llu "
                "r57_coal_all=%llu r57_fallback=%llu r57_fused=%llu submits=%llu\n",
                (unsigned long long)resolve_n,
                (unsigned long long)(t_resolve_ns / 1000000),
                (unsigned long long)(rt.flush_ns / 1000000),
                (unsigned long long)(rt.submit_ns / 1000000),
                (unsigned long long)(rt.pack_ns / 1000000),
                (unsigned long long)(rt.latch_ns / 1000000),
                (unsigned long long)rt.latch_n,
                (unsigned long long)rt.alias_n,
                (unsigned long long)(rt.stash_ns / 1000000),
                (unsigned long long)rt.stash_n,
                (unsigned long long)rt.stash_skip_pack_n,
                (unsigned long long)rt.defer_n,
                (unsigned long long)(rt.defer_wait_ns / 1000000),
                (unsigned long long)rt.defer_complete_n,
                (unsigned long long)rt.coalesce_n,
                (unsigned long long)rt.coalesce_ring_max,
                (unsigned long long)rt.try_complete_n,
                (unsigned long long)(rt.latch_complete_ns / 1000000),
                (unsigned long long)(rt.latch_flush_ns / 1000000),
                (unsigned long long)(rt.latch_record_ns / 1000000),
                (unsigned long long)(rt.latch_wait_ns / 1000000),
                (unsigned long long)(rt.latch_dump_ns / 1000000),
                (unsigned long long)(rt.latch_reuse_wait_ns / 1000000),
                (unsigned long long)rt.latch_async_n,
                (unsigned long long)rt.latch_skip_complete_n,
                (unsigned long long)rt.latch_skip_redundant_n,
                (unsigned long long)rt.latch_draws_sum,
                (unsigned long long)rt.latch_pending_sum,
                (unsigned long long)rt.latch_inflight_sum,
                (unsigned long long)rt.lazy_drop_n,
                (unsigned long long)rt.lazy_drop_px,
                (unsigned long long)rt.lazy_forced_n,
                (unsigned long long)r57().coalesced_all,
                (unsigned long long)r57().fallback_no_batch,
                (unsigned long long)r57().fused,
                (unsigned long long)frame_timing().submits_total);
            {
                const auto& q = r54e_states()[this];
                std::fprintf(stderr,
                    "R54E_STATS defer=%d cand=%llu defer_n=%llu "
                    "publish_cand=%llu publish_cap=%llu cleared_other=%llu "
                    "suppressed_video=%llu "
                    "front_resolve=%llu front_resolve_ui8=%llu pending=%d\n",
                    r54e_latch_defer_on() ? 1 : 0,
                    (unsigned long long)q.cand_n,
                    (unsigned long long)q.defer_n,
                    (unsigned long long)q.publish_cand_n,
                    (unsigned long long)q.publish_cap_n,
                    (unsigned long long)q.cleared_by_other_n,
                    (unsigned long long)q.suppressed_video_n,
                    (unsigned long long)q.front_resolve_n,
                    (unsigned long long)q.front_resolve_ui8_n,
                    q.ui_pending ? 1 : 0);
            }
            if (r49_census_on()) {
                const auto& q = r49();
                std::fprintf(stderr,
                    "R49_SEL sel=%d would_coalesce=%llu would_lazy=%llu "
                    "coalesced=%llu coal_dead=%llu coal_sampled=%llu "
                    "coal_sampled_early=%llu lazy_sampled_early=%llu "
                    "fetch_exact=%llu forced_oldest=%llu dests=%zu "
                    "wait_coal_ms=%llu wait_lazy_ms=%llu\n",
                    r49_sel_on() ? 1 : 0,
                    (unsigned long long)q.would_coalesce,
                    (unsigned long long)q.would_lazy,
                    (unsigned long long)q.coalesced,
                    (unsigned long long)q.coalesced_dead,
                    (unsigned long long)q.coalesced_sampled,
                    (unsigned long long)q.coalesced_sampled_early,
                    (unsigned long long)q.lazy_sampled_early,
                    (unsigned long long)q.fetch_exact,
                    (unsigned long long)q.forced_oldest,
                    q.hist.size(),
                    (unsigned long long)(q.wait_coal_ns / 1000000),
                    (unsigned long long)(q.wait_lazy_ns / 1000000));
            }
        }
        return ok;
    }
    if (draw.state.surface.msaa_samples_log2 != 0 ||
        draw.state.raster.msaa_enable)
        log_skip_once("msaa-1x",
                      "PM4_MSAA_1X_FALLBACK guest_msaa_log2=" +
                          std::to_string(draw.state.surface.msaa_samples_log2) +
                          " renderizando 1x sem resolve multisample");
    if (draw.state.raster.alpha_to_mask)
        log_skip_once("a2c-1x",
                      "PM4_ALPHA_TO_MASK_IGNORED_1X host RT 1x sem mascara MSAA");
    F1SharedFrameState& shared = shared_frame();
    std::lock_guard frame_lock(shared.mutex);
    std::string error;
    if (!ensure_rt(error)) {
        ++draws_skipped_;
        log_skip_once("rt-" + error, "PM4_DRAW_SKIPPED host RT: " + error);
        return true;
    }
    // Rodada18 frente B: NAO latchar no VdSwap antes do 1o draw do
    // ciclo seguinte (tentativa swap-pre): o guest apaga o front
    // (clear/fade preto) no fim do ciclo e redesenha o logo no
    // inicio do proximo, entao o RT nesse ponto e preto na maioria
    // dos ciclos (VM r18b: latch preto 91/140, front dump nonzero=1
    // na maioria das amostras). O ponto certo e apos o draw front
    // fullscreen texturizado (logo/spinner) e, durante video, logo
    // apos o quad YUV (video-quad abaixo) — ver bloco de latch
    // pos-draw. Aux isolado garante sem rosa/oliva.
    // Rodada17 frente B: alvo por identidade de superfície EDRAM. Front =
    // pitch da largura do RT, fmt=0, sem MSAA (loading/menu medidos VM:
    // pitch=1280 fmt=0 msaa=0 depth_tiles=736). Qualquer outra identidade
    // (clear rosa/oliva pitch=640, clear preto fmt=1/depth=1024/msaa=2,
    // sprites pitch=160/320...) renderiza num host MRT auxiliar próprio e
    // NUNCA toca o RT front — era isso que cortava o logo (preto
    // 1280x256 + rosa/oliva 640x360 por cima) e o latch do aparelho
    // publicava o quadrante rosa quando o fallback disparava mid-ciclo.
    const auto& surf = draw.state.surface;
    // Front guest = pitch 1280 (framebuffer 720p do titulo) fmt0 sem
    // MSAA; pitch == largura do RT cobre o fixture/headless menor.
    // Nao depender so do RT: foi o que quebrou no device (rt=1536).
    const bool is_front = (surf.pitch_pixels == 1280 ||
                           surf.pitch_pixels == mrt_.extent.width) &&
                          surf.color_format == 0 &&
                          surf.msaa_samples_log2 == 0;
    xenos_draw::HostMultiRenderTarget* target = &mrt_;
    bool* needs_transition = &rt_needs_initial_transition_;
    bool* clear_next = &clear_next_draw_;
    float* clear_depth_ptr = &clear_depth_draw_;
    if (!is_front) {
        // Identidade EDRAM do color: pitch/fmt/msaa/base (depth base é
        // superfície separada, não fragmenta o color aux).
        const uint64_t key =
            uint64_t(surf.pitch_pixels) |
            (uint64_t(surf.color_format) << 16) |
            (uint64_t(surf.msaa_samples_log2) << 24) |
            (uint64_t(surf.color_base_tiles) << 28);
        auto it = aux_surfaces_.find(key);
        if (it == aux_surfaces_.end()) {
            if (aux_surfaces_.size() >= 12 &&
                std::getenv("F1_NO_AUX_EVICT")) {
                ++draws_skipped_;
                return true;
            }
            if (aux_surfaces_.size() >= 12) {
                // Cap cheio: evict LRU em vez de pular p/ sempre. As
                // identidades de boot (pitch 0/80/160...) nao podem
                // bloquear a superficie que aparece depois (video/
                // spinner) — skip dominante de 8400+ na r17 era isso.
                auto lru = aux_surfaces_.begin();
                for (auto i = aux_surfaces_.begin();
                     i != aux_surfaces_.end(); ++i)
                    if (i->second.last_used < lru->second.last_used)
                        lru = i;
                log_skip_once(
                    "aux-evict-" + std::to_string(lru->first) + "-" +
                        std::to_string(key),
                    "PM4_AUX_EVICT lru_key=0x" +
                        std::to_string(lru->first) +
                        " p/ pitch=" + std::to_string(surf.pitch_pixels) +
                        " fmt=" + std::to_string(surf.color_format) +
                        " depth_tiles=" +
                        std::to_string(surf.depth_base_tiles) +
                        " msaa_log2=" +
                        std::to_string(surf.msaa_samples_log2) +
                        " base_tiles=" +
                        std::to_string(surf.color_base_tiles) + " vp=" +
                        std::to_string(int(draw.state.viewport.width)) +
                        "x" +
                        std::to_string(int(draw.state.viewport.height)) +
                        " tex=" + std::to_string(draw.textures.size()));
                if (last_mrt_ == &lru->second.mrt) last_mrt_ = nullptr;
                // r47b (default ON, rollback =0): evict sem drain. flush full submete
                // o batch aberto async; o MRT evictado e retido e so
                // destruido quando nenhum slot em voo tem
                // submit_seq <= seq do retire (tudo que podia
                // referenciar o MRT ja executou) e sem alias
                // pendente. Cap 8 retidos -> legado (drain) como
                // backpressure de memoria. complete_pending_resolve
                // tambem sai: dest do resolve nao e o MRT evictado e
                // a copia ja foi submetida (ordem da queue); a
                // completion segue no fetch/next-resolve/latch/dump.
                const bool evict_retire = r47b_evict_retire_on() &&
                    async_depth() > 1 && retired_aux_.size() < 8;
                if (r47b_evict_retire_on() && !evict_retire &&
                    diag_timing())
                    ++sink_timing().evict_fallback_n;
                if (evict_retire) {
                    (void)flush_batch("full-evict"); // r48b diag
                    auto& seqs = r47b_retired_seq()[this];
                    while (seqs.size() < retired_aux_.size())
                        seqs.push_back(0);
                    uint64_t oldest_inflight = UINT64_MAX;
                    for (const auto& sl : async_slots_)
                        if (sl.in_flight &&
                            sl.submit_seq < oldest_inflight)
                            oldest_inflight = sl.submit_seq;
                    for (size_t ri = 0; ri < retired_aux_.size();) {
                        bool pending = false;
                        for (uint32_t i = 0;
                             i < retired_aux_[ri].color_target_count; ++i)
                            pending = pending ||
                                renderer_.host_alias_pending_src(
                                    retired_aux_[ri].color_images[i]);
                        if (!pending && seqs[ri] < oldest_inflight) {
                            renderer_.destroy_host_mrt(retired_aux_[ri]);
                            retired_aux_.erase(retired_aux_.begin() + ri);
                            seqs.erase(seqs.begin() + ri);
                            if (diag_timing())
                                ++sink_timing().evict_reap_n;
                        } else {
                            ++ri;
                        }
                    }
                    // Alias pendente: a copia ainda vai ser gravada
                    // num batch futuro (seq > retire); so o drain
                    // legado pode destruir este MRT.
                    bool alias_pending = false;
                    for (uint32_t i = 0;
                         i < lru->second.mrt.color_target_count; ++i)
                        alias_pending = alias_pending ||
                            renderer_.host_alias_pending_src(
                                lru->second.mrt.color_images[i]);
                    retired_aux_.push_back(lru->second.mrt);
                    seqs.push_back(alias_pending ? UINT64_MAX
                                                 : async_submit_counter_);
                    if (diag_timing()) {
                        auto& st = sink_timing();
                        ++st.evict_retire_n;
                        if (retired_aux_.size() > st.retired_max)
                            st.retired_max = retired_aux_.size();
                    }
                    aux_surfaces_.erase(lru);
                } else {
                (void)complete_pending_resolve("aux-evict");
                (void)flush_batch("aux-evict");
                // Rodada31 integrador: reap de retidos sem alias
                // pendente; evictado com fonte de alias pendente e
                // retido (copia grava no 1o sample, depois do evict).
                {
                    auto& seqs = r47b_retired_seq()[this];
                    while (seqs.size() < retired_aux_.size())
                        seqs.push_back(0);
                    for (size_t ri = 0; ri < retired_aux_.size();) {
                        bool pending = false;
                        for (uint32_t i = 0;
                             i < retired_aux_[ri].color_target_count; ++i)
                            pending = pending ||
                                renderer_.host_alias_pending_src(
                                    retired_aux_[ri].color_images[i]);
                        if (pending) { ++ri; continue; }
                        renderer_.destroy_host_mrt(retired_aux_[ri]);
                        retired_aux_.erase(retired_aux_.begin() + ri);
                        seqs.erase(seqs.begin() + ri);
                    }
                }
                bool alias_pending = false;
                for (uint32_t i = 0;
                     i < lru->second.mrt.color_target_count; ++i)
                    alias_pending = alias_pending ||
                        renderer_.host_alias_pending_src(
                            lru->second.mrt.color_images[i]);
                if (alias_pending) {
                    log_line("R31A_ALIAS_RETAIN aux evictado retido "
                             "(fonte de alias pendente) retired=" +
                             std::to_string(retired_aux_.size() + 1));
                    retired_aux_.push_back(lru->second.mrt);
                } else {
                    renderer_.destroy_host_mrt(lru->second.mrt);
                }
                aux_surfaces_.erase(lru);
                }  // r47b evict legado
            }
            AuxSurface aux;
            if (!renderer_.create_host_mrt(
                    mrt_.extent.width, mrt_.extent.height, mrt_.color_format,
                    VK_FORMAT_D24_UNORM_S8_UINT, 4, aux.mrt, error)) {
                ++draws_skipped_;
                log_skip_once("aux-rt-" + error,
                              "PM4_DRAW_SKIPPED host RT auxiliar: " + error);
                return true;
            }
            it = aux_surfaces_.emplace(key, std::move(aux)).first;
            log_skip_once("aux-surface", "PM4_AUX_SURFACE pitch=" +
                     std::to_string(surf.pitch_pixels) + " fmt=" +
                     std::to_string(surf.color_format) + " depth_tiles=" +
                     std::to_string(surf.depth_base_tiles) + " msaa_log2=" +
                     std::to_string(surf.msaa_samples_log2) +
                     " base_tiles=" + std::to_string(surf.color_base_tiles) +
                     " (host MRT proprio; fora do present)");
        }
        it->second.last_used = draws_rendered_ + draws_skipped_ + 1;
        target = &it->second.mrt;
        needs_transition = &it->second.needs_transition;
        clear_next = &it->second.clear_next;
        clear_depth_ptr = &it->second.clear_depth;
    }
    // Rodada43 frente A: censo (diag) + corte aux sem escrita (flag OFF).
    {
        const bool nowrite = r43_nowrite(draw);
        if (r43_census_on()) {
            static std::map<std::string, std::array<uint64_t, 2>> census;
            static uint64_t census_n = 0;
            char key[512];
            const uint32_t idx = draw.packet.num_indices;
            const uint32_t idx_bucket =
                idx <= 64 ? idx : (32u - uint32_t(__builtin_clz(idx)));
            std::snprintf(
                key, sizeof(key),
                "%s pitch=%u fmt=%u msaa=%u base=%u dt=%u prim=%u idx%s%u "
                "vp=%dx%d sc=%ux%u mask=%u export=%u depth=%d/%d sten=%d "
                "tex=%zu tex0=%s ps=%08llx vs=%08llx viz=%u nowrite=%d "
                "clear_next=%d virgin=%d",
                is_front ? "FRONT" : "aux", surf.pitch_pixels,
                surf.color_format, surf.msaa_samples_log2,
                surf.color_base_tiles, surf.depth_base_tiles,
                draw.packet.prim_type, idx <= 64 ? "=" : "~2^", idx_bucket,
                int(draw.state.viewport.width),
                int(draw.state.viewport.height), draw.state.scissor.width,
                draw.state.scissor.height, draw.state.blend.write_mask,
                draw.pixel_shader.color_export_mask,
                draw.state.depth_stencil.depth_test ? 1 : 0,
                draw.state.depth_stencil.depth_write ? 1 : 0,
                draw.state.depth_stencil.stencil_test ? 1 : 0,
                draw.textures.size(),
                draw.textures.empty()
                    ? "-"
                    : (std::to_string(draw.textures[0].constant.base_address) +
                       "/f" + std::to_string(draw.textures[0].constant.format) +
                       "/" + std::to_string(draw.textures[0].constant.width) +
                       "x" + std::to_string(draw.textures[0].constant.height))
                          .c_str(),
                (unsigned long long)(draw.pixel_shader.ucode_hash & 0xffffffffu),
                (unsigned long long)(draw.vertex_shader.ucode_hash & 0xffffffffu),
                draw.packet.viz_query, nowrite ? 1 : 0,
                *clear_next ? 1 : 0, *needs_transition ? 1 : 0);
            auto& cell = census[key];
            ++cell[0];
            cell[1] += idx;
            if (++census_n >= 6000) {
                std::vector<std::pair<uint64_t, std::string>> rows;
                for (const auto& [k, v] : census)
                    rows.emplace_back(v[0], k + " n=" + std::to_string(v[0]) +
                                                " idx_sum=" +
                                                std::to_string(v[1]));
                std::sort(rows.begin(), rows.end(),
                          [](const auto& a, const auto& b) {
                              return a.first > b.first;
                          });
                log_line("R43_CENSUS_WIN seq=" +
                         std::to_string(shared.sequence) + " swap=" +
                         std::to_string(shared.swap_count.load(
                             std::memory_order_acquire)) +
                         " rendered=" + std::to_string(draws_rendered_) +
                         " kinds=" + std::to_string(census.size()));
                for (size_t i = 0; i < rows.size() && i < 24; ++i)
                    log_line("R43_CENSUS " + rows[i].second);
                census.clear();
                census_n = 0;
            }
        }
        // Corte r43: aux sem escrita, ja inicializada, sem clear
        // pendente. Corte r44: stub do prepare (vertex_count=0,
        // p1 nowrite aux OU front, ver backend.cpp) — o prepare ja
        // economizou translate/const/atributo/textura, aqui fica so
        // a bookkeeping que o record alimentaria: last_mrt/last_surf
        // (fonte do resolve por pitch+base), last_band, cadencia de
        // draws_since_latch e, no front, guest_rect/
        // front_content_since_clear_/latch fallback (o dummy front
        // e fullscreen tex=0: no legado ele zerava
        // front_content_since_clear_ e expandia o guest_rect).
        // Clear/virgin do stub sao DIFERIDOS, nao consumidos: o
        // proximo draw real da superficie faz transicao+loadOp
        // CLEAR, entao o frame final e o mesmo; resolve antes
        // disso ve needs_transition=1 e gateia como no legado
        // virgem, e latch fallback com clear pendente e adiado p/
        // o proximo front real (publicaria RT ainda nao limpo).
        // draws_rendered_ nao sobe (contador honesto; corte logado).
        const bool prep_stub = draw.vertex_count == 0 &&
                               draw.packet.prim_type == 1 &&
                               draw.packet.num_indices == 1;
        if ((prep_stub ||
             (!is_front && nowrite && !*needs_transition &&
              !*clear_next)) &&
            r43_skip_nowrite_on()) {
            static uint64_t cut_n = 0;
            static uint64_t cut_front_n = 0, cut_deferred_n = 0;
            ++cut_n;
            if (is_front) ++cut_front_n;
            if (*needs_transition || *clear_next) ++cut_deferred_n;
            ++draws_since_latch_;
            last_mrt_ = target;
            last_mrt_needs_transition_ = *needs_transition;
            const uint64_t pb = uint64_t(surf.pitch_pixels) |
                                (uint64_t(surf.color_base_tiles) << 16);
            last_surf_by_pitch_base_[pb] =
                is_front ? UINT64_MAX
                         : uint64_t(surf.pitch_pixels) |
                               (uint64_t(surf.color_format) << 16) |
                               (uint64_t(surf.msaa_samples_log2) << 24) |
                               (uint64_t(surf.color_base_tiles) << 28);
            if (is_front) {
                // Mesma geometria do bloco de latch pos-record.
                const auto& vp = draw.state.viewport;
                if (*clear_next) guest_rect_valid_ = false;
                if (vp.width != 0 && vp.height != 0) {
                    const int32_t x0 = std::clamp(
                        int32_t(std::floor(std::min(vp.x, vp.x + vp.width))),
                        0, int32_t(mrt_.extent.width));
                    const int32_t x1 = std::clamp(
                        int32_t(std::ceil(std::max(vp.x, vp.x + vp.width))),
                        0, int32_t(mrt_.extent.width));
                    const int32_t y0 = std::clamp(
                        int32_t(std::floor(std::min(vp.y, vp.y + vp.height))),
                        0, int32_t(mrt_.extent.height));
                    const int32_t y1 = std::clamp(
                        int32_t(std::ceil(std::max(vp.y, vp.y + vp.height))),
                        0, int32_t(mrt_.extent.height));
                    if (x1 > x0 && y1 > y0) {
                        if (!guest_rect_valid_) {
                            guest_rect_x0_ = x0; guest_rect_y0_ = y0;
                            guest_rect_x1_ = x1; guest_rect_y1_ = y1;
                            guest_rect_valid_ = true;
                        } else {
                            guest_rect_x0_ = std::min(guest_rect_x0_, x0);
                            guest_rect_y0_ = std::min(guest_rect_y0_, y0);
                            guest_rect_x1_ = std::max(guest_rect_x1_, x1);
                            guest_rect_y1_ = std::max(guest_rect_y1_, y1);
                        }
                    }
                }
                const float guest_w = float(std::min<uint32_t>(
                    surf.pitch_pixels ? surf.pitch_pixels
                                      : mrt_.extent.width,
                    mrt_.extent.width));
                const float guest_h =
                    float(std::min<uint32_t>(720, mrt_.extent.height));
                const bool fullscreen = std::abs(vp.width) >= guest_w &&
                                        std::abs(vp.height) >= guest_h;
                // Stub tem tex=0: front_content=0 sempre; fullscreen
                // tex=0 zerava front_content_since_clear_ no legado.
                if (fullscreen) front_content_since_clear_ = false;
                const bool front_clear =
                    fullscreen &&
                    draw.state.surface.depth_base_tiles == 0;
                const bool video_active =
                    video_quad_seen_ &&
                    draws_rendered_ - last_video_quad_rendered_ <= 1000;
                const uint64_t swaps =
                    shared.swap_count.load(std::memory_order_acquire);
                if (!*needs_transition && !*clear_next &&
                    swaps > last_latched_swap_) {
                    if (draws_since_latch_ > 2000 && front_clear &&
                        !video_active) {
                        if (latch_frame("swap-fallback-clear"))
                            last_latched_swap_ = swaps;
                    } else if (draws_since_latch_ > 6000) {
                        if (latch_frame("swap-fallback"))
                            last_latched_swap_ = swaps;
                    }
                }
            }
            const auto& sc = draw.state.scissor;
            if (draw.packet.prim_type != 1 && surf.pitch_pixels &&
                sc.width >= surf.pitch_pixels && sc.height >= 64 &&
                sc.height <= 256) {
                int32_t off_y = 0;
                if (!(draw.state.scissor_raw[0] & (1u << 31))) {
                    const uint32_t off = draw.state.scissor_raw[4];
                    off_y = int32_t(((off >> 16) & 0x7FFFu) << 17) >> 17;
                }
                const int32_t band_y = -off_y;
                if (band_y >= 0 && band_y + int32_t(sc.height) <= 1024)
                    last_band_ = BandInfo{surf.pitch_pixels,
                                          surf.color_base_tiles, band_y,
                                          sc.height, true};
            }
            if (cut_n == 1 ||
                cut_n % (f1log::verbose() ? 6000 : 60000) == 0)
                log_line("R43_CUT_NOWRITE_AUX n=" + std::to_string(cut_n) +
                         " front=" + std::to_string(cut_front_n) +
                         " deferred_clear_virgin=" +
                         std::to_string(cut_deferred_n) +
                         " stub=" + std::to_string(prep_stub ? 1 : 0) +
                         " pitch=" + std::to_string(surf.pitch_pixels) +
                         " fmt=" + std::to_string(surf.color_format) +
                         " prim=" + std::to_string(draw.packet.prim_type));
            return true;
        }
    }
    // Rodada25 diag: dump do front ANTES do draw fullscreen tex>=2
    // (composite que dispara o latch video-quad) — o menu pode estar
    // desenhado e ser coberto de preto por esse draw.
    if (r25_on() && is_front && draw.textures.size() >= 2 &&
        std::abs(draw.state.viewport.width) >= 1000 &&
        std::abs(draw.state.viewport.height) >= 500) {
        if (const char* prefix = std::getenv("F1_R25_PRECOMPOSITE")) {
            static uint64_t last_pre_seq = UINT64_MAX;
            const uint64_t seq_now = shared.sequence;
            const char* from_env = std::getenv("F1_R25_NZ_FROM");
            const uint64_t from =
                from_env ? std::strtoull(from_env, nullptr, 10) : 0;
            if (seq_now != last_pre_seq && draws_rendered_ >= from &&
                seq_now % 10 == 0) {
                last_pre_seq = seq_now;
                dump_image_ppm(mrt_.color_images[0], mrt_.extent,
                               std::string(prefix) + "." +
                                   std::to_string(seq_now) + ".ppm");
                // Rodada25: aux no fim do ciclo (antes do composite).
                for (auto& [key, aux] : aux_surfaces_)
                    dump_image_ppm(aux.mrt.color_images[0], mrt_.extent,
                                   std::string(prefix) + "." +
                                       std::to_string(seq_now) + ".aux" +
                                       std::to_string(key) + ".ppm");
            }
        }
    }
    // MRT: attachments = maior oC exportado + 1; blend/mask por target dos
    // registradores (RT0 já decodificado no estado).
    const uint32_t export_mask = draw.pixel_shader.color_export_mask;
    uint32_t attachment_count = 1;
    while (attachment_count < 4 && (export_mask >> attachment_count))
        ++attachment_count;
    std::array<xenos_draw::BlendState, 4> blends{};
    for (uint32_t i = 0; i < attachment_count; ++i) {
        // Snapshot overlay-first do backend; fallback CP só p/ PreparedDraw
        // montado à mão (teste) sem snapshot.
        blends[i] = draw.mrt_state_valid
                        ? draw.blends[i]
                        : xenos_draw::decode_blend_state(config_.read_reg, i,
                                                         draw.state.blend);
        if (i > 0) {
            const uint32_t info = draw.mrt_state_valid
                                      ? draw.color_info_raw[i]
                                      : config_.read_reg(
                                            xenos_draw::reg::kRbColorInfo + i);
            log_skip_once("mrt-info-" + std::to_string(i),
                          "PM4_MRT_TARGET rt=" + std::to_string(i) +
                              " rb_color_info=0x" +
                              std::to_string(info) +
                              " (formato guest ignorado; host usa formato do RT0)");
        }
    }
    if (!batch_open_) {
        // Rodada23: guarda do scratch — sem latch/drain por muito
        // tempo o cursor cresceria sem limite (SSBO 360KB/draw).
        // Drenar aqui custa uma fence wait rara, nao por batch.
        if (async_depth() > 1) {
            const uint64_t scratch_bytes = renderer_.scratch_used_bytes();
            if (diag_timing() && scratch_bytes > sink_timing().scratch_bytes_max)
                sink_timing().scratch_bytes_max = scratch_bytes;
            if (scratch_bytes > (96ull << 20)) {
                // r47b: cursor e por slot e reset_scratch_slot(pick)
                // pos-fence ja limita; drenar TODOS espera o batch
                // mais novo (drain_wait). Env OFF = legado.
                static const bool no_scratch_drain = [] {
                    const char* e = std::getenv("F1_R47B_NO_SCRATCH_DRAIN");
                    return e && std::strcmp(e, "0") != 0;
                }();
                if (no_scratch_drain) {
                    if (diag_timing()) ++sink_timing().scratch_skip_n;
                } else {
                    if (diag_timing()) ++sink_timing().drain_scratch_n;
                    (void)drain_async();
                }
            }
        }
        if (!ensure_async_slots(error)) {
            ++draws_skipped_;
            log_skip_once("async-slots", "PM4_DRAW_SKIPPED " + error);
            return true;
        }
        if (!async_slots_.empty()) {
            // Slot livre p/ gravar; se todos em voo, espera o mais
            // antigo (pipeline cheio = backpressure, nao drain total).
            uint32_t pick = UINT32_MAX;
            for (uint32_t k = 0; k < async_slots_.size(); ++k) {
                const uint32_t i =
                    (async_current_ + k) % uint32_t(async_slots_.size());
                if (!async_slots_[i].in_flight) { pick = i; break; }
            }
            if (pick == UINT32_MAX) {
                uint64_t oldest_seq = UINT64_MAX;
                for (uint32_t i = 0; i < async_slots_.size(); ++i)
                    if (async_slots_[i].submit_seq < oldest_seq) {
                        oldest_seq = async_slots_[i].submit_seq;
                        pick = i;
                    }
                if (diag_timing())
                    for (const auto& sl : async_slots_)
                        if (sl.in_flight) ++sink_timing().inflight_sum;
                (void)wait_async_slot(pick);
            }
            async_current_ = pick;
            command_buffer_ = async_slots_[pick].cmd;
            // Slot livre ou fence esperada acima: seguro resetar
            // scratch/pool dele antes de gravar o novo batch.
            renderer_.reset_scratch_slot(pick);
            renderer_.set_active_scratch_slot(pick);
        } else {
            command_buffer_ = sync_command_buffer_;
            renderer_.reset_scratch_slot(0);
            renderer_.set_active_scratch_slot(0);
        }
        if (vkResetCommandBuffer(command_buffer_, 0) != VK_SUCCESS) {
            ++draws_skipped_;
            log_skip_once("reset-cmd", "PM4_DRAW_SKIPPED vkResetCommandBuffer");
            return true;
        }
        VkCommandBufferBeginInfo begin{};
        begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        if (vkBeginCommandBuffer(command_buffer_, &begin) != VK_SUCCESS) {
            ++draws_skipped_;
            log_skip_once("begin-cmd", "PM4_DRAW_SKIPPED vkBeginCommandBuffer");
            return true;
        }
        batch_open_ = true;
        batch_draws_ = 0;
    }
    if (*needs_transition) {
        for (uint32_t i = 0; i < target->color_target_count; ++i)
            image_barrier(command_buffer_, target->color_images[i],
                          VK_IMAGE_LAYOUT_UNDEFINED,
                          VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, 0,
                          VK_ACCESS_TRANSFER_READ_BIT,
                          VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                          VK_PIPELINE_STAGE_TRANSFER_BIT);
        image_barrier(command_buffer_, target->depth_image,
                      VK_IMAGE_LAYOUT_UNDEFINED,
                      VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL, 0,
                      VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
                      VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                      VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT,
                      VK_IMAGE_ASPECT_DEPTH_BIT | VK_IMAGE_ASPECT_STENCIL_BIT);
        *needs_transition = false;
    }
    xenos_draw::DrawResources resources;
    const int64_t t_record0 = diag_timing() ? now_ns() : 0;
    const bool clear = *clear_next;
    // Clear só dos targets exportados (+RT0): aux de outro passe não é
    // apagado por frame boundary alheio.
    const uint32_t clear_mask = export_mask | 0x1u;
    const bool recorded = renderer_.record_draw_mrt(
        command_buffer_, *target, attachment_count, draw, blends, clear,
        clear_mask, std::array<float, 4>{0.0f, 0.0f, 0.0f, 1.0f},
        // Clear depth fixo 1.0 (baseline r17, logo visivel): clear p/
        // far reversed-Z (max_depth=0) foi testado na r18b e o fade
        // preto do guest (depth test GE, fragmento 0) passou a pintar
        // por cima do logo — latch preto 177 vs logo 30 no loading.
        // O quad de video (depth 0, GE) passa porque o passe front
        // prim13 anterior escreve depth 0 fullscreen (write=1).
        // Rodada25: F1_CLEAR_DEPTH sobrescreve p/ A/B (cena aux GE).
        // Rodada30: valor por superficie (fronteira=1.0 legado;
        // clear pos-resolve de banda=0.0 far reversed-Z).
        // F1_CLEAR_DEPTH sobrescreve todos (A/B).
        [clear_depth_ptr] {
            static const float override_v = [] {
                const char* e = std::getenv("F1_CLEAR_DEPTH");
                return e ? float(std::atof(e)) : -1.0f;
            }();
            return override_v >= 0.0f ? override_v : *clear_depth_ptr;
        }(),
        resources, error);
    if (t_record0)
        sink_timing().record_ns += uint64_t(now_ns() - t_record0);
    // Recursos vivem ate o flush (fence do batch); move p/ a lista.
    batch_resources_.push_back(std::move(resources));
    if (!recorded) {
        ++draws_skipped_;
        log_skip_once("record-" + error,
                      "PM4_DRAW_SKIPPED record_draw: " + error);
        if (batch_draws_ == 0) {
            // Nada valido gravado: descarta o cmd (uploads parciais do
            // record que falhou) sem submeter, como o legado fazia.
            renderer_.end_open_render_pass(command_buffer_);
            (void)vkResetCommandBuffer(command_buffer_, 0);
            batch_open_ = false;
            // Barrier de transicao inicial foi descartada junto:
            // proximo draw precisa gravar de novo.
            *needs_transition = true;
            for (auto& r : batch_resources_) r.destroy(config_.device);
            batch_resources_.clear();
            // Rodada23: com batches async em voo o scratch/pool
            // ainda e referenciado — nao resetar; o espaco do
            // record falho fica vazado ate o proximo drain.
            bool any_in_flight = false;
            for (const auto& s : async_slots_)
                any_in_flight = any_in_flight || s.in_flight;
            if (!any_in_flight) renderer_.flush_scratch();
        }
        // Com draws validos no batch, os comandos parciais (uploads/
        // barriers, nunca render pass aberto: record so falha antes do
        // vkCmdBeginRenderPass) viajam no submit e sao inofensivos.
        return true;
    }
    ++batch_draws_;
    // Região guest do frame: união dos viewports desde o clear. Viewport
    // guest é cru no RT (sem escala); present recorta+letterbox a partir
    // daqui. Altura negativa = flip Y D3D (topo = y+height).
    if (is_front && clear) guest_rect_valid_ = false;
    if (is_front) {
        const auto& vp = draw.state.viewport;
        int32_t x0, y0, x1, y1;
        if (vp.width != 0 && vp.height != 0) {
            x0 = int32_t(std::floor(std::min(vp.x, vp.x + vp.width)));
            x1 = int32_t(std::ceil(std::max(vp.x, vp.x + vp.width)));
            y0 = int32_t(std::floor(std::min(vp.y, vp.y + vp.height)));
            y1 = int32_t(std::ceil(std::max(vp.y, vp.y + vp.height)));
        } else {
            x0 = 0; y0 = 0;
            x1 = int32_t(mrt_.extent.width);
            y1 = int32_t(mrt_.extent.height);
        }
        x0 = std::clamp(x0, 0, int32_t(mrt_.extent.width));
        x1 = std::clamp(x1, 0, int32_t(mrt_.extent.width));
        y0 = std::clamp(y0, 0, int32_t(mrt_.extent.height));
        y1 = std::clamp(y1, 0, int32_t(mrt_.extent.height));
        if (x1 > x0 && y1 > y0) {
            if (!guest_rect_valid_) {
                guest_rect_x0_ = x0; guest_rect_y0_ = y0;
                guest_rect_x1_ = x1; guest_rect_y1_ = y1;
                guest_rect_valid_ = true;
            } else {
                guest_rect_x0_ = std::min(guest_rect_x0_, x0);
                guest_rect_y0_ = std::min(guest_rect_y0_, y0);
                guest_rect_x1_ = std::max(guest_rect_x1_, x1);
                guest_rect_y1_ = std::max(guest_rect_y1_, y1);
            }
        }
    }
    *clear_next = false;
    last_mrt_ = target;
    last_mrt_needs_transition_ = *needs_transition;
    ++draws_rendered_;
    ++draws_since_latch_;
    {
        const uint64_t pb = uint64_t(surf.pitch_pixels) |
                            (uint64_t(surf.color_base_tiles) << 16);
        uint64_t auxkey = UINT64_MAX;
        if (!is_front)
            auxkey = uint64_t(surf.pitch_pixels) |
                     (uint64_t(surf.color_format) << 16) |
                     (uint64_t(surf.msaa_samples_log2) << 24) |
                     (uint64_t(surf.color_base_tiles) << 28);
        last_surf_by_pitch_base_[pb] = auxkey;
        const auto& sc27 = draw.state.scissor;
        if (draw.packet.prim_type != 1 && surf.pitch_pixels &&
            sc27.width >= surf.pitch_pixels && sc27.height >= 64 &&
            sc27.height <= 256) {
            int32_t off_y = 0;
            if (!(draw.state.scissor_raw[0] & (1u << 31))) {
                const uint32_t off = draw.state.scissor_raw[4];
                off_y = int32_t(((off >> 16) & 0x7FFFu) << 17) >> 17;
            }
            const int32_t band_y = -off_y;
            if (band_y >= 0 && band_y + int32_t(sc27.height) <= 1024)
                last_band_ = BandInfo{surf.pitch_pixels,
                                      surf.color_base_tiles, band_y,
                                      sc27.height, true};
        }
    }
    // Rodada27 trace: ordem draw/resolve num ciclo (janela rendered).
    {
        static const uint64_t tr_from = [] {
            const char* e = std::getenv("F1_R27_TRACE_FROM");
            return e ? std::strtoull(e, nullptr, 10) : UINT64_MAX;
        }();
        if (draws_rendered_ >= tr_from && draws_rendered_ < tr_from + 6000) {
            std::string texs;
            if (is_front && !draw.vertex_data.empty() &&
                !xenos_draw::vertex_attribute_data(draw, 0).empty()) {
                float mnx = 1e9f, mxx = -1e9f, mny = 1e9f, mxy = -1e9f;
                for (const auto& v :
                     xenos_draw::vertex_attribute_data(draw, 0)) {
                    mnx = std::min(mnx, v[0]); mxx = std::max(mxx, v[0]);
                    mny = std::min(mny, v[1]); mxy = std::max(mxy, v[1]);
                }
                texs += " bbox=" + std::to_string(int(mnx)) + "," +
                        std::to_string(int(mny)) + "-" +
                        std::to_string(int(mxx)) + "," +
                        std::to_string(int(mxy));
            }
            for (size_t i = 0; i < draw.textures.size() && i < 4; ++i)
                texs += " 0x" + hex32(draw.textures[i].constant.base_address).substr(2);
            log_line("R27_DRAW r=" + std::to_string(draws_rendered_) +
                     (is_front ? " FRONT" : " aux") +
                     " pitch=" + std::to_string(surf.pitch_pixels) +
                     " f" + std::to_string(surf.color_format) +
                     " m" + std::to_string(surf.msaa_samples_log2) +
                     " bt" + std::to_string(surf.color_base_tiles) +
                     " dt" + std::to_string(surf.depth_base_tiles) +
                     " prim=" + std::to_string(draw.packet.prim_type) +
                     " idx=" + std::to_string(draw.packet.num_indices) +
                     " sc=" + std::to_string(draw.state.scissor.x) + "," +
                     std::to_string(draw.state.scissor.y) + " " +
                     std::to_string(draw.state.scissor.width) + "x" +
                     std::to_string(draw.state.scissor.height) +
                     " vp=" + std::to_string(int(draw.state.viewport.x)) +
                     "," + std::to_string(int(draw.state.viewport.y)) +
                     " " + std::to_string(int(draw.state.viewport.width)) +
                     "x" + std::to_string(int(draw.state.viewport.height)) +
                     " mask=" + std::to_string(draw.state.blend.write_mask) +
                     " tex=" + std::to_string(draw.textures.size()) + texs +
                     " ps=" + std::to_string(draw.pixel_shader.ucode_hash));
        }
    }
    // Rodada28 trace: estado completo cena f1/m2 + UI front mask7 +
    // composite/tonemap front (stencil/alpha/export/depth/cull/exp/
    // blend/scissor_raw/window offset/bbox). F1_R28_TRACE_FROM.
    {
        static const uint64_t tr_from = [] {
            const char* e = std::getenv("F1_R28_TRACE_FROM");
            return e ? std::strtoull(e, nullptr, 10) : UINT64_MAX;
        }();
        const bool scene = !is_front && surf.pitch_pixels == 1280 &&
                           surf.color_format == 1 &&
                           surf.msaa_samples_log2 == 2 &&
                           draw.packet.prim_type == 4 &&
                           draw.packet.num_indices > 100;
        const bool ui = is_front && draw.state.blend.write_mask == 7 &&
                        draw.packet.prim_type == 4;
        const bool front_fs = is_front && draw.textures.size() >= 2;
        if (draws_rendered_ >= tr_from && draws_rendered_ < tr_from + 6000 &&
            (scene || ui || front_fs)) {
            const auto& ds = draw.state.depth_stencil;
            const auto& rs = draw.state.raster;
            const auto& bl = draw.state.blend;
            char buf[2048];
            std::string texs;
            for (const auto& t : draw.textures) {
                texs += tex_desc(t);
                const std::vector<xenos_draw::TextureLevelRgba8>* levels =
                    t.decoded ? &t.decoded->levels : &t.mip_levels;
                const uint8_t* rgba = nullptr;
                size_t rgba_n = 0;
                if (!levels->empty()) {
                    rgba = (*levels)[0].data();  // r52a ext/rgba
                    rgba_n = (*levels)[0].size();
                } else if (!t.rgba.empty()) {
                    rgba = t.rgba.data(); rgba_n = t.rgba.size();
                }
                uint64_t nz = 0, sum = 0, cnt = 0;
                if (rgba)
                    for (size_t i = 0; i + 3 < rgba_n; i += 64) {
                        nz += (rgba[i] | rgba[i + 1] | rgba[i + 2]) != 0;
                        sum += rgba[i] + rgba[i + 1] + rgba[i + 2];
                        ++cnt;
                    }
                char tb[96];
                std::snprintf(tb, sizeof(tb), " texstat(nz=%llu/%llu mean=%llu)",
                              (unsigned long long)nz,
                              (unsigned long long)cnt,
                              (unsigned long long)(cnt ? sum / (cnt * 3) : 0));
                texs += tb;
            }
            std::string bbox;
            for (size_t loc = 0; loc < draw.vertex_data.size(); ++loc) {
                const auto vd =
                    xenos_draw::vertex_attribute_data(draw, loc);
                if (vd.empty()) continue;
                float mn[4] = {1e30f,1e30f,1e30f,1e30f};
                float mx[4] = {-1e30f,-1e30f,-1e30f,-1e30f};
                uint64_t nz = 0;
                for (const auto& v : vd) {
                    nz += (v[0] != 0 || v[1] != 0 || v[2] != 0);
                    for (int k = 0; k < 4; ++k) {
                        mn[k] = std::min(mn[k], v[k]);
                        mx[k] = std::max(mx[k], v[k]);
                    }
                }
                char bb[256];
                std::snprintf(bb, sizeof(bb),
                    " a%zu(nz=%llu/%zu (%.3f,%.3f,%.3f,%.3f)-(%.3f,%.3f,%.3f,%.3f))",
                    loc, (unsigned long long)nz, vd.size(),
                    mn[0], mn[1], mn[2], mn[3], mx[0], mx[1], mx[2], mx[3]);
                bbox += bb;
            }
            if (!draw.vertex_data.empty() &&
                !xenos_draw::vertex_attribute_data(draw, 0).empty()) {
                float mn[4] = {1e30f,1e30f,1e30f,1e30f};
                float mx[4] = {-1e30f,-1e30f,-1e30f,-1e30f};
                for (const auto& v :
                     xenos_draw::vertex_attribute_data(draw, 0))
                    for (int k = 0; k < 4; ++k) {
                        mn[k] = std::min(mn[k], v[k]);
                        mx[k] = std::max(mx[k], v[k]);
                    }
                char bb[256];
                std::snprintf(bb, sizeof(bb),
                    " a0bbox=(%.2f,%.2f,%.3f,%.3f)-(%.2f,%.2f,%.3f,%.3f) nv=%zu",
                    mn[0], mn[1], mn[2], mn[3], mx[0], mx[1], mx[2], mx[3],
                    xenos_draw::vertex_attribute_data(draw, 0).size());
                bbox += bb;
            }
            std::snprintf(buf, sizeof(buf),
                "R28_DRAW r=%llu %s pitch=%u f%u m%u bt%u dt%u prim=%u idx=%u "
                "clear=%d export=%u psdepth=%d sc=%d,%d %ux%u scraw=%08x/%08x/%08x/%08x/%08x "
                "vp=%.0f,%.0f %.0fx%.0f z=%.3f..%.3f vte=%x "
                "depth(t=%d w=%d f=%u) stencil(t=%d bf=%d f=%u fail=%u zp=%u zf=%u "
                "ref=%u mask=%u wmask=%u fbf=%u refbf=%u maskbf=%u wmaskbf=%u) "
                "alpha(t=%d f=%u ref=%.3f a2m=%d) blend(en=%d %u/%u/%u %u/%u/%u mask=%u "
                "const=%.2f,%.2f,%.2f,%.2f) cull(f=%d b=%d cw=%d) exp=%d "
                "vs=%llu ps=%llu tex=%zu",
                (unsigned long long)draws_rendered_,
                scene ? "SCENE" : ui ? "UI" : "FRONTFS",
                surf.pitch_pixels, surf.color_format, surf.msaa_samples_log2,
                surf.color_base_tiles, surf.depth_base_tiles,
                draw.packet.prim_type, draw.packet.num_indices,
                clear ? 1 : 0, draw.pixel_shader.color_export_mask,
                draw.pixel_shader.writes_depth ? 1 : 0,
                draw.state.scissor.x, draw.state.scissor.y,
                draw.state.scissor.width, draw.state.scissor.height,
                draw.state.scissor_raw[0], draw.state.scissor_raw[1],
                draw.state.scissor_raw[2], draw.state.scissor_raw[3],
                draw.state.scissor_raw[4],
                draw.state.viewport.x, draw.state.viewport.y,
                draw.state.viewport.width, draw.state.viewport.height,
                draw.state.viewport.min_depth, draw.state.viewport.max_depth,
                draw.state.vte_cntl,
                ds.depth_test ? 1 : 0, ds.depth_write ? 1 : 0, ds.depth_func,
                ds.stencil_test ? 1 : 0, ds.stencil_backface ? 1 : 0,
                ds.stencil_func, ds.stencil_fail, ds.stencil_zpass,
                ds.stencil_zfail, ds.stencil_ref, ds.stencil_mask,
                ds.stencil_write_mask, ds.stencil_func_bf, ds.stencil_ref_bf,
                ds.stencil_mask_bf, ds.stencil_write_mask_bf,
                rs.alpha_test ? 1 : 0, rs.alpha_func, rs.alpha_ref,
                rs.alpha_to_mask ? 1 : 0,
                bl.enable ? 1 : 0, bl.src_color, bl.op_color, bl.dst_color,
                bl.src_alpha, bl.op_alpha, bl.dst_alpha, bl.write_mask,
                bl.constant[0], bl.constant[1], bl.constant[2], bl.constant[3],
                rs.cull_front ? 1 : 0, rs.cull_back ? 1 : 0,
                rs.front_cw ? 1 : 0, surf.color_exp_bias,
                (unsigned long long)draw.vertex_shader.ucode_hash,
                (unsigned long long)draw.pixel_shader.ucode_hash,
                draw.textures.size());
            int vs_const_nz = 0, ps_const_nz = 0;
            for (int i = 0; i < 256; ++i) {
                bool v = false, q = false;
                for (int k = 0; k < 4; ++k) {
                    v |= draw.alu_constants[i][k] != 0.0f;
                    q |= draw.alu_constants[256 + i][k] != 0.0f;
                }
                vs_const_nz += v; ps_const_nz += q;
            }
            char extra[384];
            std::snprintf(extra, sizeof(extra),
                " interp(vs=%x ps=%x) vfetch=%zu ssbo=%zu tfetch=%zu "
                "const_nz(vs=%d ps=%d) param_gen=%d seq=%llu "
                "sqprog=%08x sqinterp=%08x vsexp=%u",
                draw.vertex_shader.interpolator_mask,
                draw.pixel_shader.interpolator_mask,
                draw.vertex_shader.vertex_fetches.size(),
                draw.vertex_shader.ssbo_fetches.size(),
                draw.pixel_shader.texture_fetches.size(),
                vs_const_nz, ps_const_nz,
                draw.state.param_gen ? 1 : 0,
                (unsigned long long)draw.sequence,
                draw.state.sq_program_cntl,
                draw.state.sq_interpolator_cntl,
                draw.state.vs_export_count);
            std::string fetches;
            for (const auto& use : draw.vertex_shader.vertex_fetches) {
                char fb[192];
                std::snprintf(fb, sizeof(fb),
                    " vf%u(loc%u fmt%u stride%u off%d exp%d sign%d norm%d swz%03x)",
                    use.fetch.vf_index, use.location, use.fetch.format,
                    use.fetch.stride_dwords, use.fetch.offset_dwords,
                    use.fetch.exp_adjust, use.fetch.is_signed ? 1 : 0,
                    use.fetch.is_normalized ? 1 : 0,
                    use.fetch.dest_swizzle);
                fetches += fb;
            }
            std::string consts;
            if (scene) {
                for (int i = 0; i < 96; ++i) {
                    const auto& c = draw.alu_constants[i];
                    if (c[0] == 0 && c[1] == 0 && c[2] == 0 && c[3] == 0)
                        continue;
                    char cb[128];
                    std::snprintf(cb, sizeof(cb),
                        " c%d=(%.3g,%.3g,%.3g,%.3g)", i, c[0], c[1], c[2],
                        c[3]);
                    consts += cb;
                }
            }
            log_line(std::string(buf) + extra + fetches + bbox + consts +
                     texs);
        }
    }
    if (r25_on()) {
        const auto& vp25 = draw.state.viewport;
        const bool fs25 = std::abs(vp25.width) >= 1000 &&
                          std::abs(vp25.height) >= 500;
        const uint32_t prim25 = draw.packet.prim_type < 16
                                    ? draw.packet.prim_type : 15;
        if (is_front) {
            ++r25_.front; r25_.idx_front += draw.packet.num_indices;
            ++r25_.prim_front[prim25];
            if (clear) ++r25_.clear_front;
            if (fs25 || (draw.packet.prim_type == 4 &&
                         draw.packet.num_indices > 100)) {
                if (fs25) {
                    if (draw.textures.empty()) ++r25_.front_fs0;
                    else if (draw.textures.size() == 1) ++r25_.front_fs1;
                    else ++r25_.front_fs2;
                }
                std::string tex25;
                for (const auto& t : draw.textures) tex25 += tex_desc(t);
                log_skip_once(
                    "r25-front-fs-" +
                        std::to_string(draw.pixel_shader.ucode_hash) + "-" +
                        std::to_string(draw.textures.size()),
                    "R25_FRONT_FS prim=" +
                        std::to_string(draw.packet.prim_type) + " indices=" +
                        std::to_string(draw.packet.num_indices) + " vp=" +
                        std::to_string(int(vp25.x)) + "," +
                        std::to_string(int(vp25.y)) + " " +
                        std::to_string(int(vp25.width)) + "x" +
                        std::to_string(int(vp25.height)) + " scissor=" +
                        std::to_string(draw.state.scissor.x) + "," +
                        std::to_string(draw.state.scissor.y) + " " +
                        std::to_string(draw.state.scissor.width) + "x" +
                        std::to_string(draw.state.scissor.height) +
                        " blend(en=" +
                        std::to_string(draw.state.blend.enable ? 1 : 0) +
                        " src=" + std::to_string(draw.state.blend.src_color) +
                        " dst=" + std::to_string(draw.state.blend.dst_color) +
                        " mask=" + std::to_string(draw.state.blend.write_mask) +
                        ") depth(test=" +
                        std::to_string(draw.state.depth_stencil.depth_test ? 1 : 0) +
                        " write=" +
                        std::to_string(draw.state.depth_stencil.depth_write ? 1 : 0) +
                        " func=" +
                        std::to_string(draw.state.depth_stencil.depth_func) +
                        ") alpha_test=" +
                        std::to_string(draw.state.raster.alpha_test ? 1 : 0) +
                        " ps_hash=" +
                        std::to_string(draw.pixel_shader.ucode_hash) +
                        " vs_hash=" +
                        std::to_string(draw.vertex_shader.ucode_hash) + tex25);
            }
        } else {
            ++r25_.aux; r25_.idx_aux += draw.packet.num_indices;
            ++r25_.prim_aux[prim25];
            if (clear) ++r25_.clear_aux;
            if (fs25) ++r25_.aux_fs;
            if ((std::abs(vp25.width) >= 500 && std::abs(vp25.height) >= 250) ||
                (draw.packet.prim_type == 4 &&
                 draw.packet.num_indices > 500)) {
                std::string tex25;
                for (const auto& t : draw.textures) tex25 += tex_desc(t);
                log_skip_once(
                    "r25-aux-big-" + std::to_string(surf.pitch_pixels) + "-" +
                        std::to_string(surf.color_format) + "-" +
                        std::to_string(draw.pixel_shader.ucode_hash),
                    "R25_AUX_BIG pitch=" + std::to_string(surf.pitch_pixels) +
                        " fmt=" + std::to_string(surf.color_format) +
                        " msaa=" + std::to_string(surf.msaa_samples_log2) +
                        " base_tiles=" +
                        std::to_string(surf.color_base_tiles) + " prim=" +
                        std::to_string(draw.packet.prim_type) + " indices=" +
                        std::to_string(draw.packet.num_indices) + " vp=" +
                        std::to_string(int(vp25.x)) + "," +
                        std::to_string(int(vp25.y)) + " " +
                        std::to_string(int(vp25.width)) + "x" +
                        std::to_string(int(vp25.height)) +
                        " scissor=" +
                        std::to_string(draw.state.scissor.x) + "," +
                        std::to_string(draw.state.scissor.y) + " " +
                        std::to_string(draw.state.scissor.width) + "x" +
                        std::to_string(draw.state.scissor.height) +
                        " scraw=" +
                        std::to_string(draw.state.scissor_raw[0]) + "/" +
                        std::to_string(draw.state.scissor_raw[1]) + "/" +
                        std::to_string(draw.state.scissor_raw[2]) + "/" +
                        std::to_string(draw.state.scissor_raw[3]) + "/" +
                        std::to_string(draw.state.scissor_raw[4]) +
                        " depth(test=" +
                        std::to_string(draw.state.depth_stencil.depth_test ? 1 : 0) +
                        " write=" +
                        std::to_string(draw.state.depth_stencil.depth_write ? 1 : 0) +
                        " func=" +
                        std::to_string(draw.state.depth_stencil.depth_func) +
                        ") blend(en=" +
                        std::to_string(draw.state.blend.enable ? 1 : 0) +
                        " src=" + std::to_string(draw.state.blend.src_color) +
                        " dst=" + std::to_string(draw.state.blend.dst_color) +
                        " mask=" + std::to_string(draw.state.blend.write_mask) +
                        ") alpha_test=" +
                        std::to_string(draw.state.raster.alpha_test ? 1 : 0) +
                        " exp_bias=" +
                        std::to_string(surf.color_exp_bias) +
                        " cull(f=" +
                        std::to_string(draw.state.raster.cull_front ? 1 : 0) +
                        " b=" +
                        std::to_string(draw.state.raster.cull_back ? 1 : 0) +
                        " cw=" +
                        std::to_string(draw.state.raster.front_cw ? 1 : 0) +
                        ") ps_hash=" +
                        std::to_string(draw.pixel_shader.ucode_hash) + tex25);
            }
        }
        r25_maybe_window();
        // Readback front periodico (nonzero ao longo do ciclo):
        // F1_R25_NZ_EVERY=N F1_R25_NZ_FROM=rendered_min
        static const uint64_t nz_every = [] {
            const char* e = std::getenv("F1_R25_NZ_EVERY");
            return e ? std::strtoull(e, nullptr, 10) : 0;
        }();
        static const uint64_t nz_from = [] {
            const char* e = std::getenv("F1_R25_NZ_FROM");
            return e ? std::strtoull(e, nullptr, 10) : 0;
        }();
        static const uint64_t nz_until = [] {
            const char* e = std::getenv("F1_R25_NZ_UNTIL");
            return e ? std::strtoull(e, nullptr, 10) : 0;
        }();
        if (nz_every && draws_rendered_ >= nz_from &&
            (!nz_until || draws_rendered_ <= nz_until) &&
            draws_rendered_ % nz_every == 0)
            dump_image_ppm(mrt_.color_images[0], mrt_.extent, "/dev/null");
    }
    // Rodada14 frente D: NÃO publicar o RT por draw. O host apresenta a
    // ~60Hz contínuo e caía em passes intermediários do ciclo guest
    // (clear rosa (255,128,128) 640x360 de RT auxiliar, medido na VM:
    // janela rosa de ~18 draws vs ~14 limpos por ciclo de ~32). A
    // publicação é só o snapshot latched em fronteira (latch_frame).
    // Rodada14 frente D: F1_DIAG_PINK=1 readback do RT0 apos cada draw e
    // loga so transicoes de rosa (255,128,128 exato = quadrante 640x360
    // visto nos dumps r13) — localiza o passe que cria/apaga o rosa em
    // relacao a fronteira de frame. Diag VM; custo alto, nunca no APK.
    if (is_front && std::getenv("F1_DIAG_PINK")) {
        (void)flush_batch("diag-pink");
        static VkBuffer pink_buf = VK_NULL_HANDLE;
        static VkDeviceMemory pink_mem = VK_NULL_HANDLE;
        static uint64_t pink_prev = 0;
        const VkDeviceSize bytes = VkDeviceSize(mrt_.extent.width) *
                                   mrt_.extent.height * 4;
        if (!pink_buf) {
            VkBufferCreateInfo bci{};
            bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
            bci.size = bytes;
            bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
            if (vkCreateBuffer(config_.device, &bci, nullptr, &pink_buf) ==
                VK_SUCCESS) {
                VkMemoryRequirements req{};
                vkGetBufferMemoryRequirements(config_.device, pink_buf, &req);
                VkPhysicalDeviceMemoryProperties mp{};
                vkGetPhysicalDeviceMemoryProperties(config_.physical, &mp);
                for (uint32_t t = 0; t < mp.memoryTypeCount; ++t) {
                    if (!(req.memoryTypeBits & (1u << t))) continue;
                    if ((mp.memoryTypes[t].propertyFlags &
                         (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                          VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) !=
                        (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                         VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
                        continue;
                    VkMemoryAllocateInfo mai{};
                    mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
                    mai.allocationSize = req.size;
                    mai.memoryTypeIndex = t;
                    if (vkAllocateMemory(config_.device, &mai, nullptr,
                                         &pink_mem) == VK_SUCCESS)
                        break;
                }
                if (pink_mem)
                    (void)vkBindBufferMemory(config_.device, pink_buf,
                                             pink_mem, 0);
            }
        }
        if (pink_buf && pink_mem) {
            (void)vkResetCommandBuffer(command_buffer_, 0);
            VkCommandBufferBeginInfo bi{};
            bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
            VkResult vr = vkBeginCommandBuffer(command_buffer_, &bi);
            VkBufferImageCopy region{};
            region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
            region.imageExtent = {mrt_.extent.width, mrt_.extent.height, 1};
            if (vr == VK_SUCCESS)
                vkCmdCopyImageToBuffer(command_buffer_,
                                       mrt_.color_images[0],
                                       VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                                       pink_buf, 1, &region);
            if (vr == VK_SUCCESS) vr = vkEndCommandBuffer(command_buffer_);
            VkSubmitInfo si{};
            si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            si.commandBufferCount = 1;
            si.pCommandBuffers = &command_buffer_;
            (void)vkResetFences(config_.device, 1, &fence_);
            if (vr == VK_SUCCESS) {
                if (config_.queue_mutex) {
                    std::lock_guard ql(*config_.queue_mutex);
                    vr = vkQueueSubmit(config_.queue, 1, &si, fence_); ++frame_timing().submits_total; // r57b censo
                } else {
                    vr = vkQueueSubmit(config_.queue, 1, &si, fence_); ++frame_timing().submits_total; // r57b censo
                }
            }
            if (vr == VK_SUCCESS)
                vr = vkWaitForFences(config_.device, 1, &fence_, VK_TRUE,
                                     30'000'000'000ull);
            void* mapped = nullptr;
            if (vr == VK_SUCCESS &&
                vkMapMemory(config_.device, pink_mem, 0, bytes, 0,
                            &mapped) == VK_SUCCESS) {
                const uint8_t* px = static_cast<const uint8_t*>(mapped);
                uint64_t pink = 0;
                const bool bgra =
                    mrt_.color_format == VK_FORMAT_B8G8R8A8_UNORM;
                for (VkDeviceSize i = 0; i < bytes; i += 4) {
                    const uint8_t r = bgra ? px[i + 2] : px[i];
                    const uint8_t g = px[i + 1];
                    const uint8_t b = bgra ? px[i] : px[i + 2];
                    if (r == 255 && g == 128 && b == 128) ++pink;
                }
                vkUnmapMemory(config_.device, pink_mem);
                if (pink != pink_prev) {
                    const auto& sf = draw.state.surface;
                    const auto& vp = draw.state.viewport;
                    char buf[512];
                    std::snprintf(
                        buf, sizeof(buf),
                        "DIAG_PINK rendered=%llu boundaries=%llu clear=%d "
                        "pink=%llu->%llu prim=%u indices=%u "
                        "vp=(%.0f,%.0f,%.0f,%.0f) scissor=(%d,%d,%u,%u) "
                        "surf(base_tiles=%u fmt=%u pitch=%u depth_tiles=%u) "
                        "ps_hash=%016llx vs_hash=%016llx tex=%zu "
                        "export_mask=0x%x",
                        (unsigned long long)draws_rendered_,
                        (unsigned long long)frame_boundaries_,
                        clear ? 1 : 0, (unsigned long long)pink_prev,
                        (unsigned long long)pink, draw.packet.prim_type,
                        draw.packet.num_indices, vp.x, vp.y, vp.width,
                        vp.height, draw.state.scissor.x,
                        draw.state.scissor.y, draw.state.scissor.width,
                        draw.state.scissor.height, sf.color_base_tiles,
                        sf.color_format, sf.pitch_pixels,
                        sf.depth_base_tiles,
                        (unsigned long long)draw.pixel_shader.ucode_hash,
                        (unsigned long long)draw.vertex_shader.ucode_hash,
                        draw.textures.size(), export_mask);
                    log_line(buf);
                    pink_prev = pink;
                }
            }
        }
    }
    // Latch por VdSwap: o guest chamou VdSwap (swap_count avançou) e este
    // draw é conteúdo fullscreen texturizado — no loading, logo/spinner/
    // LOADING sobre o clear preto, depois que o passe rosa (tex=0) e os
    // passes auxiliares já foram sobrescritos. Sem exigir depth_tiles=0:
    // o logo alterna depth_tiles 0/192 entre ciclos (medido VM rodada14;
    // exigir 0 fez o fallback latchar rosa 2/35 frames). Latched aqui, o
    // snapshot é o frame completo; passes do próximo ciclo não vazam.
    // Fallbacks anti-congelamento (identidade de superfície mudou, ex.
    // menu): >240 draws sem conteúdo front, latcha no clear fullscreen da
    // superfície front (tex=0, depth_tiles=0 — ponto sem rosa, frame pode
    // vir sem logo); >2000 draws, latcha em qualquer draw. Nunca congela.
    {
        const uint64_t swaps =
            shared.swap_count.load(std::memory_order_acquire);
        if (is_front) {
            const auto& vp = draw.state.viewport;
            // Fullscreen guest (1280x720), nao o RT/janela: no device
            // vp=1280 nunca alcancava rt=1536 e o latch so cairia no
            // fallback de 2000 draws (rodada18 frente B).
            const float guest_w =
                float(std::min<uint32_t>(surf.pitch_pixels ? surf.pitch_pixels
                                                           : mrt_.extent.width,
                                         mrt_.extent.width));
            const float guest_h =
                float(std::min<uint32_t>(720, mrt_.extent.height));
            const bool fullscreen = std::abs(vp.width) >= guest_w &&
                                    std::abs(vp.height) >= guest_h;
            // Conteudo p/ latch: exclui o quad de fundo prim13 com
            // textura fullscreen 1280x720 fmt50 (pinta preto antes do
            // logo; latch nele = frame preto, VM r18b 177 preto vs
            // 30 logo). UI (logo 512, spinner 32, fonte 1024) tem
            // textura menor que a tela; video tex>=2.
            const bool front_content =
                fullscreen && !draw.textures.empty() &&
                (draw.textures.size() >= 2 ||
                 draw.textures[0].constant.width < 1280);
            const bool front_clear =
                fullscreen && draw.textures.empty() &&
                draw.state.surface.depth_base_tiles == 0;
            if (fullscreen && draw.textures.empty()) {
                front_content_since_clear_ = false;
                if (std::getenv("F1_DIAG_CLEAR"))
                    log_skip_once(
                        "front-clear-" +
                            std::to_string(draw.pixel_shader.ucode_hash) +
                            "-" +
                            std::to_string(draw.state.blend.write_mask),
                        "PM4_FRONT_CLEAR prim=" +
                            std::to_string(draw.packet.prim_type) +
                            " indices=" +
                            std::to_string(draw.packet.num_indices) +
                            " ps_hash=" +
                            std::to_string(draw.pixel_shader.ucode_hash) +
                            " vs_hash=" +
                            std::to_string(draw.vertex_shader.ucode_hash) +
                            " blend(en=" +
                            std::to_string(draw.state.blend.enable ? 1 : 0) +
                            " src=" +
                            std::to_string(draw.state.blend.src_color) +
                            " dst=" +
                            std::to_string(draw.state.blend.dst_color) +
                            " mask=" +
                            std::to_string(draw.state.blend.write_mask) +
                            ") depth(test=" +
                            std::to_string(
                                draw.state.depth_stencil.depth_test ? 1 : 0) +
                            " write=" +
                            std::to_string(
                                draw.state.depth_stencil.depth_write ? 1 : 0) +
                            " func=" +
                            std::to_string(draw.state.depth_stencil.depth_func) +
                            ") alpha_test=" +
                            std::to_string(draw.state.raster.alpha_test ? 1
                                                                         : 0) +
                            " clear_flag=" + std::to_string(clear ? 1 : 0));
            }
            if (front_content) {
                front_content_since_clear_ = true;
                if (std::getenv("F1_DIAG_FRONT"))
                    log_skip_once(
                        "front-content-" +
                            std::to_string(draw.pixel_shader.ucode_hash) +
                            "-" + std::to_string(draw.textures.size()),
                        "PM4_FRONT_CONTENT prim=" +
                            std::to_string(draw.packet.prim_type) +
                            " indices=" +
                            std::to_string(draw.packet.num_indices) +
                            " tex=" + std::to_string(draw.textures.size()) +
                            " ps_hash=" +
                            std::to_string(draw.pixel_shader.ucode_hash) +
                            " vs_hash=" +
                            std::to_string(draw.vertex_shader.ucode_hash) +
                            " blend(en=" +
                            std::to_string(draw.state.blend.enable ? 1 : 0) +
                            " mask=" +
                            std::to_string(draw.state.blend.write_mask) +
                            ") depth(test=" +
                            std::to_string(
                                draw.state.depth_stencil.depth_test ? 1 : 0) +
                            " write=" +
                            std::to_string(
                                draw.state.depth_stencil.depth_write ? 1 : 0) +
                            " func=" +
                            std::to_string(draw.state.depth_stencil.depth_func) +
                            ")");
            }
            // Clear de boundary consumido por este draw apaga o RT
            // inteiro mesmo se o draw e pequeno: sem conteudo
            // fullscreen texturizado neste draw, RT esta limpo.
            if (clear && !front_content)
                front_content_since_clear_ = false;
            if (draw.state.blend.write_mask == 7 &&
                draw.packet.prim_type == 4)
                ++ui_draws_since_latch_;
            const bool video_active =
                video_quad_seen_ &&
                draws_rendered_ - last_video_quad_rendered_ <= 1000;
            // Rodada28: quad de video YUV tem planos fmt=2; composite
            // HDR do menu (prim4 idx24, 5 tex fmt50/6) tambem e
            // multi-textura fullscreen e latchava antes do tonemap+UI
            // (vignette sem UI). So fmt2 conta como video.
            bool yuv_planes = false;
            for (const auto& t : draw.textures)
                yuv_planes |= t.constant.format == 2;
            if (front_content && draw.textures.size() >= 2 && yuv_planes) {
                video_quad_seen_ = true;
                last_video_quad_rendered_ = draws_rendered_;
                // Quad multi-textura fullscreen front = video YUV
                // (planos fmt=2 1280x768+640x384 medidos VM r18b).
                log_skip_once(
                    "front-fs-multi-" +
                        std::to_string(draw.pixel_shader.ucode_hash),
                    "PM4_FRONT_FS_MULTI tex=" +
                        std::to_string(draw.textures.size()) +
                        " ps_hash=" +
                        std::to_string(draw.pixel_shader.ucode_hash) +
                        " blend(en=" +
                        std::to_string(draw.state.blend.enable ? 1 : 0) +
                        " src=" + std::to_string(draw.state.blend.src_color) +
                        " dst=" + std::to_string(draw.state.blend.dst_color) +
                        " mask=0x" +
                        std::to_string(draw.state.blend.write_mask) +
                        ") alpha_test=" +
                        std::to_string(draw.state.raster.alpha_test ? 1 : 0) +
                        " alpha_func=" +
                        std::to_string(draw.state.raster.alpha_func) +
                        " alpha_ref=" +
                        std::to_string(draw.state.raster.alpha_ref) +
                        " prim=" + std::to_string(draw.packet.prim_type) +
                        " indices=" +
                        std::to_string(draw.packet.num_indices) +
                        " export_mask=" +
                        std::to_string(draw.pixel_shader.color_export_mask) +
                        " cull_f=" +
                        std::to_string(draw.state.raster.cull_front ? 1 : 0) +
                        " cull_b=" +
                        std::to_string(draw.state.raster.cull_back ? 1 : 0) +
                        " front_cw=" +
                        std::to_string(draw.state.raster.front_cw ? 1 : 0) +
                        " depth(test=" +
                        std::to_string(draw.state.depth_stencil.depth_test
                                           ? 1
                                           : 0) +
                        " write=" +
                        std::to_string(draw.state.depth_stencil.depth_write
                                           ? 1
                                           : 0) +
                        " func=" +
                        std::to_string(draw.state.depth_stencil.depth_func) +
                        ") scissor=" +
                        std::to_string(draw.state.scissor.x) + "," +
                        std::to_string(draw.state.scissor.y) + " " +
                        std::to_string(draw.state.scissor.width) + "x" +
                        std::to_string(draw.state.scissor.height) +
                        " vp_depth=" +
                        std::to_string(draw.state.viewport.min_depth) +
                        ".." +
                        std::to_string(draw.state.viewport.max_depth));
                if (const char* spv = std::getenv("F1_DUMP_VIDEO_SPV")) {
                    static bool spv_done = false;
                    if (!spv_done) {
                        spv_done = true;
                        for (int s = 0; s < 2; ++s) {
                            const auto& words =
                                s ? *draw.pixel_shader.spirv
                                  : *draw.vertex_shader.spirv;
                            const std::string path =
                                std::string(spv) + (s ? ".ps.spv" : ".vs.spv");
                            if (FILE* f = std::fopen(path.c_str(), "wb")) {
                                std::fwrite(words.data(), 4, words.size(), f);
                                std::fclose(f);
                                log_line("PM4_VIDEO_SPV path=" + path +
                                         " dwords=" +
                                         std::to_string(words.size()));
                            }
                        }
                    }
                }
                if (const char* vp = std::getenv("F1_DUMP_VIDEO")) {
                    static uint64_t video_dumps = 0;
                    if (video_dumps < 20)
                        dump_image_ppm(mrt_.color_images[0], mrt_.extent,
                                       std::string(vp) + "." +
                                           std::to_string(++video_dumps) +
                                           ".ppm");
                }
            }
            // Rodada54e: cap do candidato diferido — se os candidatos
            // ui-resolve param (troca de fase) e nenhum latch completo
            // veio, publica apos 2000 draws em vez de segurar frame
            // velho. No regime normal quem publica e video-quad/
            // boundary/2o candidato, bem antes do cap.
            auto& r54e = r54e_states()[this];
            if (r54e_latch_defer_on() && r54e.ui_pending &&
                draws_rendered_ - r54e.pending_rendered > 2000) {
                if (latch_frame("ui-defer-cap")) {
                    ++r54e.publish_cap_n;
                    last_latched_swap_ = swaps;
                }
            } else if (front_content && draw.textures.size() >= 2 &&
                       yuv_planes) {
                // Quad de video e o composite final do ciclo: publica
                // ja. Esperar o swap e corrida com o clear do ciclo
                // seguinte (latch alternava preto/video na VM r18b).
                if (latch_frame("video-quad")) {
                    last_latched_swap_ = swaps;
                    front_content_since_clear_ = false;
                }
            } else if (swaps > last_latched_swap_ &&
                       !(r54e_latch_defer_on() &&
                         (r54e.ui_pending ||
                          (r54e.cand_seen &&
                           draws_rendered_ - r54e.last_cand_rendered <=
                               2000)))) {
                // Rodada54e: um unico ponto de latch por fase. Com
                // candidatos ui ativos, o latch "swap" (1o
                // front_content apos VdSwap, estagio inicial)
                // alternava com o ui-resolve (estagio final) entre
                // frames — 1 latch/swap mas estagio alternando =
                // flicker. Swap so volta se candidatos param por
                // >2000 draws (troca de fase; cap cobre o pending).
                if (front_content && !video_active) {
                    if (latch_frame("swap")) last_latched_swap_ = swaps;
                } else if (draws_since_latch_ > 2000 && front_clear &&
                           !video_active) {
                    if (latch_frame("swap-fallback-clear"))
                        last_latched_swap_ = swaps;
                } else if (draws_since_latch_ > 6000) {
                    if (latch_frame("swap-fallback"))
                        last_latched_swap_ = swaps;
                }
            }
            // Sem latch stall por draws: testado r18b (600 draws) e
            // publicava RT preto do fade na maioria dos ciclos,
            // roubando o latch swap do logo (preto 177 vs logo 30).
            // Present segurando ultimo frame bom > flicker preto.
        }
    }
    // Diagnóstico rodada11 (VM): F1_DUMP_FRAME=/path.ppm grava o host RT0
    // (layout final TRANSFER_SRC) a cada F1_DUMP_EVERY draws renderizados
    // entre F1_DUMP_FROM e F1_DUMP_UNTIL — evidência visual do frame real
    // do guest (passes intermediários inclusive), sem swapchain.
    if (const char* dump_path = std::getenv("F1_DUMP_FRAME")) {
        const char* every_env = std::getenv("F1_DUMP_EVERY");
        const uint64_t every = every_env ? std::strtoull(every_env, nullptr, 10) : 300;
        const char* from_env = std::getenv("F1_DUMP_FROM");
        const uint64_t from = from_env ? std::strtoull(from_env, nullptr, 10) : 0;
        const char* until_env = std::getenv("F1_DUMP_UNTIL");
        const uint64_t until = until_env ? std::strtoull(until_env, nullptr, 10) : 0;
        if (every && draws_rendered_ % every == 0 &&
            draws_rendered_ >= from &&
            (!until || draws_rendered_ <= until))
            dump_image_ppm(mrt_.color_images[0], mrt_.extent,
                           std::string(dump_path) + "." +
                               std::to_string(draws_rendered_) + ".ppm");
    }
    const uint64_t diag_every = [] {
        const char* e = std::getenv("F1_DIAG_DRAW_EVERY");
        const uint64_t v = e ? std::strtoull(e, nullptr, 10) : 600;
        return v ? v : 600;
    }();
    if (std::getenv("F1_DIAG_DRAW") &&
        (draws_rendered_ <= 3 || draws_rendered_ % diag_every == 0)) {
        char buf[4096];
        const auto& vp = draw.state.viewport;
        const auto& sc = draw.state.scissor;
        int n = std::snprintf(buf, sizeof(buf),
            "DIAG_DRAW rendered=%llu prim=%u indices=%u vcount=%u "
            "vp=(%.1f,%.1f,%.1f,%.1f) scissor=(%d,%d,%u,%u) attrs=%zu "
            "pitch=%u edram=%u sq_cntl=0x%08x vs_exp=%u/%u vte=0x%08x vtxfmt(xy=%d z=%d w0=%d) vport_regs=%.1f,%.1f,%.1f,%.1f",
            (unsigned long long)draws_rendered_, draw.packet.prim_type,
            draw.packet.num_indices, draw.vertex_count, vp.x, vp.y,
            vp.width, vp.height, sc.x, sc.y, sc.width, sc.height,
            draw.vertex_data.size(), draw.state.surface.pitch_pixels,
            draw.state.surface.edram_mode, draw.state.sq_program_cntl,
            draw.state.vs_export_count, draw.state.vs_export_mode,
            draw.state.vte_cntl, draw.state.vtx_xy_fmt ? 1 : 0,
            draw.state.vtx_z_fmt ? 1 : 0, draw.state.vtx_w0_fmt ? 1 : 0,
            // PA_CL_VPORT xs,xo,ys,yo crus (float via bits)
            [&]{ uint32_t u=config_.read_reg(0x210F); float f; std::memcpy(&f,&u,4); return f; }(),
            [&]{ uint32_t u=config_.read_reg(0x2110); float f; std::memcpy(&f,&u,4); return f; }(),
            [&]{ uint32_t u=config_.read_reg(0x2111); float f; std::memcpy(&f,&u,4); return f; }(),
            [&]{ uint32_t u=config_.read_reg(0x2112); float f; std::memcpy(&f,&u,4); return f; }());
        for (size_t a = 0; a < draw.vertex_data.size() && a < 2; ++a)
            for (size_t v = 0;
                 v < xenos_draw::vertex_attribute_data(draw, a).size() &&
                 v < 3;
                 ++v) {
                const auto& f =
                    xenos_draw::vertex_attribute_data(draw, a)[v];
                n += std::snprintf(buf + n, sizeof(buf) - n,
                    " a%zu[%zu]=(%.3f,%.3f,%.3f,%.3f)", a, v, f[0], f[1], f[2], f[3]);
            }
        for (int c = 0; c < 4; ++c) {
            const auto& f = draw.alu_constants[c];
            n += std::snprintf(buf + n, sizeof(buf) - n,
                " c%d=(%.3f,%.3f,%.3f,%.3f)", c, f[0], f[1], f[2], f[3]);
        }
        // rodada12 diag: superfície/blend/depth/texturas do draw — distingue
        // passes p/ RTs diferentes (todos caem no host RT0) e prova se a
        // textura amostrada existe/tem conteúdo.
        const auto& sf = draw.state.surface;
        const auto& bl = draw.state.blend;
        const auto& ds = draw.state.depth_stencil;
        n += std::snprintf(buf + n, sizeof(buf) - n,
            " surf(base_tiles=%u fmt=%u depth_tiles=%u msaa_log2=%u) "
            "blend(en=%d src=%u dst=%u op=%u mask=0x%x) "
            "depth(test=%d write=%d func=%u) alpha_test=%d "
            "vs_hash=%016llx ps_hash=%016llx tex=%zu",
            sf.color_base_tiles, sf.color_format, sf.depth_base_tiles,
            sf.msaa_samples_log2, bl.enable ? 1 : 0, bl.src_color,
            bl.dst_color, bl.op_color, bl.write_mask,
            ds.depth_test ? 1 : 0, ds.depth_write ? 1 : 0, ds.depth_func,
            draw.state.raster.alpha_test ? 1 : 0,
            (unsigned long long)draw.vertex_shader.ucode_hash,
            (unsigned long long)draw.pixel_shader.ucode_hash,
            draw.textures.size());
        for (const auto& tex : draw.textures) {
            const auto& tc = tex.constant;
            // Rodada19: caminho com cache entrega cadeia compartilhada
            // (tex.decoded), rgba vazio; diag lê o nível frontal dela.
            static const std::vector<uint8_t> kEmpty;
            const uint8_t* rgba_ptr = kEmpty.data();
            size_t rgba_n = 0;
            if (tex.decoded && !tex.decoded->levels.empty()) {
                rgba_ptr = tex.decoded->levels.front().data();
                rgba_n = tex.decoded->levels.front().size();
            } else if (!tex.rgba.empty()) {
                rgba_ptr = tex.rgba.data();
                rgba_n = tex.rgba.size();
            }
            uint64_t nonzero = 0, sum = 0, alpha_nz = 0, alpha_sum = 0;
            for (size_t i = 0; i < rgba_n; ++i) {
                nonzero += rgba_ptr[i] != 0; sum += rgba_ptr[i];
                if (i % 4 == 3) { alpha_nz += rgba_ptr[i] != 0; alpha_sum += rgba_ptr[i]; }
            }
            n += std::snprintf(buf + n, sizeof(buf) - n,
                " tex%u(base=0x%08x fmt=%u %ux%u pitch=%u tiled=%d "
                "endian=%u swz=0x%x rgba_nz=%llu/%zu mean=%.1f "
                "alpha_nz=%llu alpha_mean=%.1f)",
                tex.binding, tc.base_address, tc.format, tc.width,
                tc.height, tc.pitch_pixels, tc.tiled ? 1 : 0,
                uint32_t(tc.endian), tc.swizzle,
                (unsigned long long)nonzero, rgba_n,
                rgba_n == 0 ? 0.0 : double(sum) / double(rgba_n),
                (unsigned long long)alpha_nz,
                rgba_n < 4 ? 0.0
                                : double(alpha_sum) / double(rgba_n / 4));
            if (n >= int(sizeof(buf)) - 256) break;
        }
        log_line(buf);
    }
    if (batch_draws_ >= batch_target()) (void)flush_batch("full");
    if (draws_rendered_ == 1 ||
        draws_rendered_ % (f1log::verbose() ? 600 : 6000) == 0)
        log_line("PM4_DRAW_RENDERED sequence=" +
                 std::to_string(shared.sequence) + " rendered=" +
                 std::to_string(draws_rendered_) + " skipped=" +
                 std::to_string(draws_skipped_) + " indices=" +
                 std::to_string(draw.packet.num_indices) +
                 " prim=" + std::to_string(draw.packet.prim_type) +
                 " mrt_targets=" + std::to_string(attachment_count) +
                 (draw.state.raster.alpha_test ? " alpha_test=on" : ""));
    return true;
}

VkImage DrawIntegration::color_target_image(uint32_t index) {
    (void)complete_pending_resolve("readback");
    (void)flush_batch("readback");
    return index < mrt_.color_target_count ? mrt_.color_images[index]
                                           : VK_NULL_HANDLE;
}

bool DrawIntegration::flush_batch(const char* reason) {
    // Rodada23: "full" = submit async sem wait; qualquer outro
    // reason = drain (leitura do RT / destruicao de recurso /
    // shutdown). Depth 1 = legado sincrono identico.
    const bool async_submit =
        async_depth() > 1 && reason &&
        (std::strcmp(reason, "full") == 0 ||
         std::strncmp(reason, "full-", 5) == 0); // r48b: sub-motivos, mesmo async sem drain
    if (diag_timing() && reason) {
        const char* names[7] = {"full","aux-evict","resolve","latch",
                                "dump","readback","resolve-readback-grow"};
        int idx = 7;
        for (int i = 0; i < 7; ++i)
            if (std::strcmp(reason, names[i]) == 0) idx = i;
        ++sink_timing().flush_reason_n[idx];
    }
    int r48_sub = -1; // r48b diag
    if (diag_timing() && reason && std::strncmp(reason, "full", 4) == 0) {
        r48_sub = std::strcmp(reason, "full") == 0 ? 0 :
                  std::strcmp(reason, "full-resolve") == 0 ? 1 :
                  std::strcmp(reason, "full-latch") == 0 ? 2 :
                  std::strcmp(reason, "full-evict") == 0 ? 3 :
                  std::strcmp(reason, "full-coalesce") == 0 ? 4 : 5;
        auto& st48 = sink_timing();
        ++st48.r48_sub_n[r48_sub];
        if (batch_open_) st48.r48_sub_draws[r48_sub] += batch_draws_;
        else ++st48.r48_sub_empty[r48_sub];
    }
    if (!batch_open_) {
        if (async_submit) return true;
        if (diag_timing()) ++sink_timing().drain_flush_n;
        const bool ok = drain_async();
        command_buffer_ = sync_command_buffer_;
        return ok;
    }
    batch_open_ = false;
    const uint32_t draws = batch_draws_;
    batch_draws_ = 0;
    const bool use_slot = async_depth() > 1 && !async_slots_.empty();
    AsyncSlot* slot = use_slot ? &async_slots_[async_current_] : nullptr;
    VkFence submit_fence = slot ? slot->fence : fence_;
    renderer_.end_open_render_pass(command_buffer_);  // rodada35 RP merge
    const int64_t r48_tsub0 = diag_timing() ? now_ns() : 0; // r48b diag
    VkResult result = vkEndCommandBuffer(command_buffer_);
    if (result == VK_SUCCESS) {
        VkSubmitInfo submit{};
        submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &command_buffer_;
        (void)vkResetFences(config_.device, 1, &submit_fence);
        if (config_.queue_mutex) {
            std::lock_guard queue_lock(*config_.queue_mutex);
            result = vkQueueSubmit(config_.queue, 1, &submit, submit_fence); ++frame_timing().submits_total; // r57b censo
        } else {
            result = vkQueueSubmit(config_.queue, 1, &submit, submit_fence); ++frame_timing().submits_total; // r57b censo
        }
    }
    if (diag_timing()) {
        auto& t = sink_timing();
        if (r48_tsub0) t.r48_submit_ns += uint64_t(now_ns() - r48_tsub0);
        { const uint32_t d = draws; // r48b histograma
          const int b = d<=1?0:d<=4?1:d<=8?2:d<=16?3:d<32?4:d==32?5:d<=64?6:7;
          ++t.r48_hist[b]; }
        const uint64_t before = t.draws / 600;
        t.draws += draws;
        ++t.batches;
        if (t.draws / 600 != before)
            std::fprintf(stderr,
                "DIAG_TIMING_SINK draws=%llu batches=%llu record_ms=%llu "
                "submit_wait_ms=%llu reuse_wait_ms=%llu reuse_n=%llu "
                "drain_wait_ms=%llu drain_n=%llu drain_calls=%llu "
                "reap_ms=%llu reap_n=%llu reap_res=%llu "
                "wait_signaled=%llu inflight_sum=%llu drain_scratch=%llu "
                "drain_flush=%llu scratch_skip=%llu scratch_max_mb=%llu "
                "flush[full=%llu aux=%llu resolve=%llu latch=%llu dump=%llu readback=%llu grow=%llu other=%llu] "
                "evict_retire=%llu evict_reap=%llu evict_fallback=%llu retired_max=%llu "
                "graveyard=%llu graveyard_max=%llu graveyard_reap=%llu\n",
                (unsigned long long)t.draws,
                (unsigned long long)t.batches,
                (unsigned long long)(t.record_ns / 1000000),
                (unsigned long long)(t.submit_wait_ns / 1000000),
                (unsigned long long)(t.reuse_wait_ns / 1000000),
                (unsigned long long)t.reuse_n,
                (unsigned long long)(t.drain_wait_ns / 1000000),
                (unsigned long long)t.drain_n,
                (unsigned long long)t.drain_calls,
                (unsigned long long)(t.reap_ns / 1000000),
                (unsigned long long)t.reap_n,
                (unsigned long long)t.reap_res,
                (unsigned long long)t.wait_signaled_n,
                (unsigned long long)t.inflight_sum,
                (unsigned long long)t.drain_scratch_n,
                (unsigned long long)t.drain_flush_n,
                (unsigned long long)t.scratch_skip_n,
                (unsigned long long)(t.scratch_bytes_max >> 20),
                (unsigned long long)t.flush_reason_n[0],
                (unsigned long long)t.flush_reason_n[1],
                (unsigned long long)t.flush_reason_n[2],
                (unsigned long long)t.flush_reason_n[3],
                (unsigned long long)t.flush_reason_n[4],
                (unsigned long long)t.flush_reason_n[5],
                (unsigned long long)t.flush_reason_n[6],
                (unsigned long long)t.flush_reason_n[7],
                (unsigned long long)t.evict_retire_n,
                (unsigned long long)t.evict_reap_n,
                (unsigned long long)t.evict_fallback_n,
                (unsigned long long)t.retired_max,
                (unsigned long long)t.graveyard_n,
                (unsigned long long)t.graveyard_max,
                (unsigned long long)t.graveyard_reap_n);
        if (t.draws / 600 != before)
            std::fprintf(stderr,
                "DIAG_TIMING_BATCH target=%u sub_n[tgt=%llu res=%llu latch=%llu evict=%llu coal=%llu other=%llu] "
                "sub_draws[tgt=%llu res=%llu latch=%llu evict=%llu coal=%llu] "
                "sub_empty[tgt=%llu res=%llu latch=%llu evict=%llu coal=%llu] "
                "hist[1=%llu 2-4=%llu 5-8=%llu 9-16=%llu 17-31=%llu 32=%llu 33-64=%llu 65+=%llu] submit_ms=%llu\n",
                batch_target(),
                (unsigned long long)t.r48_sub_n[0],(unsigned long long)t.r48_sub_n[1],
                (unsigned long long)t.r48_sub_n[2],(unsigned long long)t.r48_sub_n[3],
                (unsigned long long)t.r48_sub_n[4],(unsigned long long)t.r48_sub_n[5],
                (unsigned long long)t.r48_sub_draws[0],(unsigned long long)t.r48_sub_draws[1],
                (unsigned long long)t.r48_sub_draws[2],(unsigned long long)t.r48_sub_draws[3],
                (unsigned long long)t.r48_sub_draws[4],
                (unsigned long long)t.r48_sub_empty[0],(unsigned long long)t.r48_sub_empty[1],
                (unsigned long long)t.r48_sub_empty[2],(unsigned long long)t.r48_sub_empty[3],
                (unsigned long long)t.r48_sub_empty[4],
                (unsigned long long)t.r48_hist[0],(unsigned long long)t.r48_hist[1],
                (unsigned long long)t.r48_hist[2],(unsigned long long)t.r48_hist[3],
                (unsigned long long)t.r48_hist[4],(unsigned long long)t.r48_hist[5],
                (unsigned long long)t.r48_hist[6],(unsigned long long)t.r48_hist[7],
                (unsigned long long)(t.r48_submit_ns/1000000));
    }
    if (result != VK_SUCCESS) {
        log_skip_once("submit", "PM4_DRAW_SKIPPED submit/fence VkResult=" +
                                    std::to_string(result));
        for (auto& r : batch_resources_) r.destroy(config_.device);
        batch_resources_.clear();
        (void)drain_async();
        command_buffer_ = sync_command_buffer_;
        return false;
    }
    if (frame_timing_on()) { // r55: submits/draws p/ FRAME_TIMING
        ++frame_timing().batches_total;
        frame_timing().batch_draws_total += draws;
    }
    if (slot) {
        slot->resources = std::move(batch_resources_);
        batch_resources_.clear();
        slot->in_flight = true;
        slot->submit_seq = ++async_submit_counter_;
        // r45: copias de resolve coalescidas neste batch agora tem
        // fence/seq p/ completion diferida.
        for (auto& pr : pending_resolves_)
            if (pr.in_open_batch &&
                pr.slot == int32_t(async_current_)) {
                pr.in_open_batch = false;
                pr.submit_seq = slot->submit_seq;
            }
        for (int i = 0; i < 32; ++i)
            if (r49().ring_open[i] &&
                r49().ring_slot[i] == int32_t(async_current_)) {
                r49().ring_open[i] = false;
                r49().ring_seq[i] = slot->submit_seq;
            }
        async_current_ =
            (async_current_ + 1) % uint32_t(async_slots_.size());
        if (async_submit) {
            try_complete_pending_resolve();
            return true;  // GPU executa; CPU segue
        }
        if (diag_timing()) ++sink_timing().drain_flush_n;
        const bool ok = drain_async();
        command_buffer_ = sync_command_buffer_;
        return ok;
    }
    // Legado sincrono (depth 1).
    const int64_t t0 = diag_timing() ? now_ns() : 0;
    result = vkWaitForFences(config_.device, 1, &fence_, VK_TRUE,
                             30'000'000'000ull);
    if (t0) sink_timing().submit_wait_ns += uint64_t(now_ns() - t0);
    for (auto& r : batch_resources_) r.destroy(config_.device);
    batch_resources_.clear();
    renderer_.flush_scratch();
    if (result != VK_SUCCESS) {
        log_skip_once("submit", "PM4_DRAW_SKIPPED submit/fence VkResult=" +
                                    std::to_string(result));
        return false;
    }
    return true;
}


bool DrawIntegration::defer_resolve_on() const {
    // Rodada34 frente A (default ON; F1_R34_DEFER_RESOLVE=0 = legado
    // sincrono p/ A/B mesmo binario). So com async>1 (sync cmd livre
    // enquanto batches gravam nos slots) e stash ligado (hook de
    // dependencia cobre o fetch; modo0 decodifica guest direto sem
    // hook). F1_RESOLVE_FLUSH_ALWAYS=1 forca legado.
    static const bool env_on = [] {
        const char* e = std::getenv("F1_R34_DEFER_RESOLVE");
        return !e || std::strcmp(e, "0") != 0;
    }();
    static const bool flush_always = [] {
        const char* e = std::getenv("F1_RESOLVE_FLUSH_ALWAYS");
        return e && std::strcmp(e, "0") != 0;
    }();
    return env_on && !flush_always && async_depth() > 1 && stash_ &&
           stash_->mode() != 0;
}

// Rodada45 frente C (F1_R45_RESOLVE_COALESCE=1, default OFF =
// rollback p/ flush+submit separado por resolve): a copia do resolve
// com writeback e gravada no batch aberto (record_resolve_copy, job
// FIFO com o pipe) p/ um readback de anel, sem flush_batch a cada
// resolve (~5 draws: batch medio 5,5/32, drain do pipe a cada
// resolve). Completion (fence do slot + stash put + pack) continua
// diferida: oportunista quando a fence sinaliza, no wrap do anel
// (oldest), ou forcada em latch/dump/evict/fetch-dependente/shutdown.
// Exige defer (async>1 + stash) p/ fence de slot existir.
bool DrawIntegration::coalesce_resolve_on() const {
    static const bool env_on = [] {
        const char* e = std::getenv("F1_R45_RESOLVE_COALESCE");
        return e && std::strcmp(e, "0") != 0;
    }();
    return env_on && defer_resolve_on();
}

// Rodada48 frente A (default ON r48int; F1_R48_LAZY_PUT=0
// rollback): put preguiçoso. Censo r48 (put=2000, mesma fase):
// 84,8% do put_px e sobrescrito por resolve novo no mesmo dest/rect
// antes de qualquer hit/sync/mismatch; 100% full-rect. Com readback
// unico o put era forcado no resolve seguinte. Lazy: cada resolve
// diferido copia p/ um readback do anel (fence propria) e o put so
// acontece sob demanda (hook de fetch/sync/invalidate, latch/dump/
// evict/shutdown via complete_pending, ou anel cheio = oldest).
// Resolve novo no mesmo dest com rect sobreposto descarta o
// pendente antigo sem fence-wait/put/map; a entrada do anel so
// reusa apos a fence dela sinalizar (reap oportunista). Exige defer
// (async>1+stash) e exclui coalesce (anel compartilhado).
bool DrawIntegration::lazy_put_on() const {
    static const bool env_on = [] {
        const char* e = std::getenv("F1_R48_LAZY_PUT");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return env_on && defer_resolve_on() && !coalesce_resolve_on();
}

// r52c frente C: fix do reset-pending do sync cmd no resolve lazy
// (default ON no candidato; F1_R52C_SYNC_CMD_FIX=0 = legado sync
// unico, p/ A/B mesmo binario) + diag fatal-free: conta resets do
// cmd de resolve com copia lazy anterior ainda pending (fence nao
// sinalizada) no momento do vkResetCommandBuffer.
static bool r52c_sync_cmd_fix_on() {
    static const bool on = [] {
        const char* e = std::getenv("F1_R52C_SYNC_CMD_FIX");
        return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
}
// Integrador r52: contador so sob F1_DIAG_TIMING (vkGetFenceStatus
// por entrada in_use a cada resolve lazy nao paga no device).
static bool r52c_diag_on() {
    static const bool on = std::getenv("F1_DIAG_TIMING") != nullptr;
    return on;
}
static uint64_t& r52c_reset_pending_n() { static uint64_t n = 0; return n; }
static uint64_t& r52c_reset_total_n() { static uint64_t n = 0; return n; }

void DrawIntegration::reap_dropped_ring() {
    for (size_t i = 0; i < resolve_ring_.size(); ++i) {
        auto& entry = resolve_ring_[i];
        if (!entry.in_use || !entry.dropped) continue;
        bool ready = false;
        if (i < 32 && r49().ring_coalesced[i]) {
            // Copia no batch do slot: reusa so apos submit+fence dele
            // (slot reusado/drenado tambem prova execucao).
            const int32_t sl = r49().ring_slot[i];
            if (!r49().ring_open[i] && sl >= 0 &&
                sl < int32_t(async_slots_.size())) {
                const AsyncSlot& slot = async_slots_[uint32_t(sl)];
                ready = slot.submit_seq != r49().ring_seq[i] ||
                        !slot.in_flight ||
                        vkGetFenceStatus(config_.device, slot.fence) ==
                            VK_SUCCESS;
            }
        } else if (entry.fence) {
            ready = vkGetFenceStatus(config_.device, entry.fence) ==
                    VK_SUCCESS;
        }
        if (ready) {
            entry.in_use = false;
            entry.dropped = false;
            if (i < 32) r49().ring_coalesced[i] = false;
        }
    }
}

void DrawIntegration::drop_dead_pending(uint32_t dest, int32_t x,
                                        int32_t y, uint32_t w,
                                        uint32_t h) {
    reap_dropped_ring();
    for (size_t i = 0; i < pending_resolves_.size();) {
        const auto& pr = pending_resolves_[i];
        const bool overlap =
            pr.lazy && pr.dest_address == dest &&
            pr.dest_x < x + int32_t(w) && x < pr.dest_x + int32_t(pr.src_w) &&
            pr.dest_y < y + int32_t(h) && y < pr.dest_y + int32_t(pr.src_h);
        if (!overlap) { ++i; continue; }
        if (pr.ring_idx >= 0 &&
            pr.ring_idx < int32_t(resolve_ring_.size()))
            resolve_ring_[uint32_t(pr.ring_idx)].dropped = true;
        ++resolve_timing().lazy_drop_n;
        resolve_timing().lazy_drop_px += uint64_t(pr.src_w) * pr.src_h;
        pending_resolves_.erase(pending_resolves_.begin() + ptrdiff_t(i));
    }
}

bool DrawIntegration::sink_resolve(const xenos_draw::PreparedDraw& draw) {
    // Rodada22 frente B: NAO flushar na entrada. Medido VM 60s: 9000+
    // resolves dest=0 (skip sem writeback) e resolve_ms=13,0s — era o
    // flush_batch+fence aqui, drenando o batch a cada ~7 draws (batch
    // medio 11/32, submit_wait 279us/draw). Resolve sem writeback nao
    // le o RT nem muda estado guest-visivel: os draws do batch executam
    // na ordem na mesma queue e o latch/resolve-real flusham antes de
    // ler. O flush fica so no caminho que copia p/ guest (antes de
    // reusar command_buffer_). F1_RESOLVE_FLUSH_ALWAYS=1 = legado (A/B
    // mesmo binario).
    // Rodada30: default OFF de novo (comportamento r22). O default-on
    // da r27 drenava async+fence em TODO resolve — inclusive os sem
    // writeback, que retornam sem ler o RT (device v221: sink_resolve
    // 20,27% do simpleperf). Invariante preservada: resolve com
    // writeback flush+drena antes de reusar command_buffer_ e espera
    // a propria fence antes do write_guest sincrono; latch/dump
    // flusham antes de ler. F1_RESOLVE_FLUSH_ALWAYS=1 = legado r27.
    static const bool flush_always = [] {
        const char* e = std::getenv("F1_RESOLVE_FLUSH_ALWAYS");
        return e && std::strcmp(e, "0") != 0;
    }();
    if (flush_always) (void)flush_batch("resolve");
    // Resolve EDRAM (RB_MODECONTROL=copy): copia o color target fonte p/
    // host image e, se write_guest injetado, escreve a textura guest
    // 8_8_8_8 linear no destino RB_COPY_* (decode em ResolveState).
    // Rodada13: valores vêm do snapshot overlay-first do backend
    // (draw.resolve); ler do CP aqui dava dest=0 sempre, porque o guest
    // escreve RB_COPY_* via SET_CONSTANT tipo 4 (só overlay). Fallback
    // CP só p/ PreparedDraw montado à mão sem snapshot.
    ++resolves_seen_;
    {
        static const uint64_t tr_from = [] {
            const char* e = std::getenv("F1_R27_TRACE_FROM");
            return e ? std::strtoull(e, nullptr, 10) : UINT64_MAX;
        }();
        if (draws_rendered_ >= tr_from && draws_rendered_ < tr_from + 6000) {
            const auto& sf = draw.state.surface;
            log_line("R27_RESOLVE r=" + std::to_string(draws_rendered_) +
                     " dest=" + hex32(draw.resolve.dest_address) +
                     " " + std::to_string(draw.resolve.dest_pitch_pixels) +
                     "x" + std::to_string(draw.resolve.copy_height) +
                     " dfmt=" + std::to_string(draw.resolve.dest_format) +
                     " surf pitch=" + std::to_string(sf.pitch_pixels) +
                     " f" + std::to_string(sf.color_format) +
                     " m" + std::to_string(sf.msaa_samples_log2) +
                     " bt" + std::to_string(sf.color_base_tiles) +
                     " dt" + std::to_string(sf.depth_base_tiles) +
                     " sc=" + std::to_string(draw.state.scissor.x) + "," +
                     std::to_string(draw.state.scissor.y) + " " +
                     std::to_string(draw.state.scissor.width) + "x" +
                     std::to_string(draw.state.scissor.height) +
                     " src_sel=" + std::to_string(draw.resolve.source_select) +
                     " sample=" + std::to_string(draw.resolve.sample_select) +
                     " clear=" +
                     std::to_string(draw.resolve.color_clear_enable ? 1 : 0));
        }
    }
    const xenos_draw::ResolveState resolve =
        draw.resolve.valid ? draw.resolve
                           : xenos_draw::decode_resolve_state(config_.read_reg);
    const uint32_t dest_base_raw = resolve.dest_base_raw;
    const uint32_t dest_pitch_raw = resolve.dest_pitch_raw;
    const uint32_t dest_info_raw = resolve.dest_info_raw;
    const uint32_t control_raw = resolve.control_raw;
    const uint32_t source = resolve.source_select;
    const uint32_t dest_address = resolve.dest_address;
    uint32_t dest_pitch = resolve.dest_pitch_pixels;
    const uint32_t copy_height = resolve.copy_height;
    const uint32_t dest_format = resolve.dest_format;
    const auto dest_endian = resolve.dest_endian;
    if (r25_on()) {
        if (dest_address == 0) ++r25_.resolve_dest0;
        else ++r25_.resolve_dest;
    }
    // Diag rodada13 (F1_DIAG_RESOLVE=1): todo destino distinto, p/ mapear
    // frontbuffer vs textura intermediária e a geometria de cada passe.
    if (std::getenv("F1_DIAG_RESOLVE")) {
        log_skip_once("diag-resolve-" + hex32(dest_address) + "-" +
                          std::to_string(dest_pitch) + "x" +
                          std::to_string(copy_height) + "-" +
                          std::to_string(dest_format) + "-" +
                          std::to_string(source) + "-" +
                          std::to_string(draw.packet.prim_type) + "-" +
                          std::to_string(draw.packet.num_indices) + "-" +
                          std::to_string(draw.state.surface.pitch_pixels) +
                          "-" +
                          std::to_string(draw.state.surface.depth_base_tiles) +
                          "-" + std::to_string(draw.state.scissor.width) +
                          "x" + std::to_string(draw.state.scissor.height),
                      "DIAG_RESOLVE dest=" + hex32(dest_address) +
                          " pitch=" + std::to_string(dest_pitch) +
                          " height=" + std::to_string(copy_height) +
                          " format=" + std::to_string(dest_format) +
                          " endian=" + std::to_string(uint32_t(dest_endian)) +
                          " source=" + std::to_string(source) +
                          " prim=" + std::to_string(draw.packet.prim_type) +
                          " indices=" +
                          std::to_string(draw.packet.num_indices) +
                          " src_sel=" +
                          std::to_string(draw.packet.source_select) +
                          " vp=" + std::to_string(int(draw.state.viewport.x)) +
                          "," + std::to_string(int(draw.state.viewport.y)) +
                          " " + std::to_string(int(draw.state.viewport.width)) +
                          "x" +
                          std::to_string(int(draw.state.viewport.height)) +
                          " scissor=" + std::to_string(draw.state.scissor.x) +
                          "," + std::to_string(draw.state.scissor.y) + " " +
                          std::to_string(draw.state.scissor.width) + "x" +
                          std::to_string(draw.state.scissor.height) +
                          " surf_pitch=" +
                          std::to_string(draw.state.surface.pitch_pixels) +
                          " surf_fmt=" +
                          std::to_string(draw.state.surface.color_format) +
                          " surf_msaa=" +
                          std::to_string(draw.state.surface.msaa_samples_log2) +
                          " edram_mode=" +
                          std::to_string(draw.state.surface.edram_mode) +
                          " scraw=" +
                          std::to_string(draw.state.scissor_raw[0]) + "/" +
                          std::to_string(draw.state.scissor_raw[1]) + "/" +
                          std::to_string(draw.state.scissor_raw[2]) + "/" +
                          std::to_string(draw.state.scissor_raw[3]) + "/" +
                          std::to_string(draw.state.scissor_raw[4]) +
                          " color_base_tiles=" +
                          std::to_string(draw.state.surface.color_base_tiles) +
                          " depth_base_tiles=" +
                          std::to_string(draw.state.surface.depth_base_tiles) +
                          " cmd=" + std::to_string(resolve.copy_command) +
                          " sample_sel=" +
                          std::to_string(resolve.sample_select) +
                          " endian128=" +
                          std::to_string(resolve.dest_endian128) +
                          " array=" + std::to_string(resolve.dest_array ? 1 : 0) +
                          " slice=" + std::to_string(resolve.dest_slice) +
                          " swap=" + std::to_string(resolve.dest_swap ? 1 : 0) +
                          " clear(c/d)=" +
                          std::to_string(resolve.color_clear_enable ? 1 : 0) +
                          "/" +
                          std::to_string(resolve.depth_clear_enable ? 1 : 0) +
                          " raw(base/pitch/info/control)=" +
                          hex32(dest_base_raw) + "/" + hex32(dest_pitch_raw) +
                          "/" + hex32(dest_info_raw) + "/" +
                          hex32(control_raw));
    }
    auto gate = [&](const std::string& why) {
        ++draws_skipped_;
        log_skip_once("resolve-gate-" + why,
                      "PM4_RESOLVE_GATE " + why + " dest_base=" +
                          hex32(dest_base_raw) + " dest_pitch=" +
                          hex32(dest_pitch_raw) + " dest_info=" +
                          hex32(dest_info_raw) + " control=" +
                          hex32(control_raw));
        return true;
    };
    if (source > 3)
        return gate("source_select=" + std::to_string(source) +
                    " (depth/stencil resolve nao suportado)");
    F1SharedFrameState& shared = shared_frame();
    std::lock_guard frame_lock(shared.mutex);
    std::string error;
    if (!ensure_rt(error)) return gate("host RT: " + error);
    // Rodada26: fonte = superfície EDRAM do próprio draw de resolve
    // (identidade pitch/fmt/msaa/base, mesma chave do sink de draw),
    // não a última desenhada — o composite front entre o passe aux e
    // o resolve fazia o resolve copiar o front. Fallback: última.
    const auto& rsurf = draw.state.surface;
    const bool resolve_is_front =
        (rsurf.pitch_pixels == 1280 ||
         rsurf.pitch_pixels == mrt_.extent.width) &&
        rsurf.color_format == 0 && rsurf.msaa_samples_log2 == 0;
    xenos_draw::HostMultiRenderTarget* src_ptr = nullptr;
    bool src_needs_transition = true;
    // Rodada27: fonte = ultima superficie desenhada com mesmo
    // pitch+color_base (tiles EDRAM), ignorando fmt/msaa do estado
    // de resolve. F1_NO_RESOLVE_LASTSURF=1 = legado r26.
    static const bool no_lastsurf =
        std::getenv("F1_NO_RESOLVE_LASTSURF") != nullptr;
    if (!no_lastsurf) {
        const uint64_t pb = uint64_t(rsurf.pitch_pixels) |
                            (uint64_t(rsurf.color_base_tiles) << 16);
        auto lit = last_surf_by_pitch_base_.find(pb);
        if (lit != last_surf_by_pitch_base_.end()) {
            if (lit->second == UINT64_MAX) {
                src_ptr = &mrt_;
                src_needs_transition = rt_needs_initial_transition_;
            } else {
                auto ait = aux_surfaces_.find(lit->second);
                if (ait != aux_surfaces_.end()) {
                    src_ptr = &ait->second.mrt;
                    src_needs_transition = ait->second.needs_transition;
                }
            }
        }
    }
    if (src_ptr) {
        // fonte pela identidade EDRAM acima
    } else if (resolve_is_front) {
        src_ptr = &mrt_;
        src_needs_transition = rt_needs_initial_transition_;
    } else {
        const uint64_t key =
            uint64_t(rsurf.pitch_pixels) |
            (uint64_t(rsurf.color_format) << 16) |
            (uint64_t(rsurf.msaa_samples_log2) << 24) |
            (uint64_t(rsurf.color_base_tiles) << 28);
        auto it = aux_surfaces_.find(key);
        if (it != aux_surfaces_.end()) {
            src_ptr = &it->second.mrt;
            src_needs_transition = it->second.needs_transition;
        }
    }
    if (!src_ptr) {
        src_ptr = last_mrt_ ? last_mrt_ : &mrt_;
        src_needs_transition = last_mrt_needs_transition_;
    }
    xenos_draw::HostMultiRenderTarget& src_mrt = *src_ptr;
    if (src_needs_transition)
        return gate("resolve antes de qualquer draw (EDRAM vazio)");
    // Rodada30: RB_COPY_CONTROL color/depth_clear_enable — apos o
    // resolve o tile EDRAM e limpo p/ a proxima banda do predicated
    // tiling. Decodificado desde a r26 mas nunca aplicado: banda1/2
    // da cena pos-menu desenhavam sobre cor+depth da banda anterior
    // (depth GE reversed-Z rejeitava a fatia nova; banda2 mudava
    // 0 px no dump VM r30t1). Marca clear no proximo draw da mesma
    // superficie, depth=0 (far guest; F1_RESOLVE_CLEAR_DEPTH muda,
    // F1_NO_RESOLVE_CLEAR=1 = legado sem clear).
    auto mark_resolve_clear = [&]() {
        static const bool no_clear =
            std::getenv("F1_NO_RESOLVE_CLEAR") != nullptr;
        if (no_clear || (!resolve.color_clear_enable &&
                         !resolve.depth_clear_enable))
            return;
        static const float clear_depth = [] {
            const char* e = std::getenv("F1_RESOLVE_CLEAR_DEPTH");
            return e ? float(std::atof(e)) : 0.0f;
        }();
        if (src_ptr == &mrt_) {
            clear_next_draw_ = true;
            clear_depth_draw_ = clear_depth;
            return;
        }
        for (auto& [key, aux] : aux_surfaces_) {
            if (&aux.mrt == src_ptr) {
                aux.clear_next = true;
                aux.clear_depth = clear_depth;
                return;
            }
        }
    };
    // Rodada28: resolve front apos a UI (mask7, >=8 draws) e o ponto
    // de frame completo do menu (tonemap+UI ja desenhados, antes da
    // reutilizacao do front pelos draws prim4 tex0 do ciclo seguinte).
    // Rodada54e: candidato diferido (ver r54e_latch_defer_on). O 1o
    // candidato marca pending sem publicar nem resetar ui_draws; o
    // 2o candidato (ou video-quad/boundary/swap) publica o frame
    // completo e limpa o pending. 1 latch/swap, mesmo estagio.
    {
        auto& r54e = r54e_states()[this];
        if (src_ptr == &mrt_) {
            ++r54e.front_resolve_n;
            if (ui_draws_since_latch_ >= 8) ++r54e.front_resolve_ui8_n;
        }
        if (src_ptr == &mrt_ && ui_draws_since_latch_ >= 8 &&
            shared.swap_count.load(std::memory_order_acquire) >
                last_latched_swap_) {
            ++r54e.cand_n;
            r54e.cand_seen = true;
            r54e.last_cand_rendered = draws_rendered_;
            // Com video ativo quem publica e o video-quad (frame
            // completo); candidato ui no mesmo swap e o 2o latch
            // que alternava com o video a ~8,9Hz no device v234.
            const bool video_active =
                video_quad_seen_ &&
                draws_rendered_ - last_video_quad_rendered_ <= 1000;
            if (r54e_latch_defer_on() && video_active) {
                ++r54e.suppressed_video_n;
            } else if (!r54e_latch_defer_on()) {
                if (latch_frame("ui-resolve"))
                    last_latched_swap_ =
                        shared.swap_count.load(std::memory_order_acquire);
            } else if (!r54e.ui_pending) {
                r54e.ui_pending = true;
                r54e.pending_swap =
                    shared.swap_count.load(std::memory_order_acquire);
                r54e.pending_rendered = draws_rendered_;
                ++r54e.defer_n;
            } else if (latch_frame("ui-resolve")) {
                ++r54e.publish_cand_n;
                last_latched_swap_ =
                    shared.swap_count.load(std::memory_order_acquire);
            }
        }
    }
    // Rodada28 diag: dump fonte do resolve (RT0..3) p/ destinos da
    // cadeia menu, readback correto (flush+drain via dump_image_ppm,
    // imagem em TRANSFER_SRC pos-renderpass). F1_R28_DUMP=prefixo,
    // F1_R28_DUMP_FROM=rendered_min; max 4 ocorrencias por destino.
    if (const char* prefix = std::getenv("F1_R28_DUMP")) {
        static const uint64_t from = [] {
            const char* e = std::getenv("F1_R28_DUMP_FROM");
            return e ? std::strtoull(e, nullptr, 10) : 60000;
        }();
        static std::map<uint32_t, uint32_t> seen;
        if (draws_rendered_ >= from &&
            (dest_address == 0x19c4b000u || dest_address == 0x1c758000u ||
             dest_address == 0x19339000u || dest_address == 0x0d1c8000u ||
             dest_address == 0x1c3c0000u) &&
            seen[dest_address] < 4) {
            const uint32_t n = seen[dest_address]++;
            for (uint32_t i = 0; i < src_mrt.color_target_count; ++i) {
                if (!src_mrt.color_images[i]) continue;
                dump_image_ppm(src_mrt.color_images[i], src_mrt.extent,
                               std::string(prefix) + "." + hex32(dest_address) +
                                   "." + std::to_string(n) + ".rt" +
                                   std::to_string(i) + ".ppm");
            }
            log_line("R28_DUMP_RESOLVE dest=" + hex32(dest_address) +
                     " n=" + std::to_string(n) + " r=" +
                     std::to_string(draws_rendered_) + " src_sel=" +
                     std::to_string(source) + " sample=" +
                     std::to_string(resolve.sample_select));
        }
    }
    // Rodada26: região fonte = scissor do draw de resolve (medido VM:
    // scissor == tamanho do destino: 512x128, 256x256, 1280x720...).
    // Antes era a união guest_rect do front (1280 de largura), que
    // gateava todo resolve parcial/aux. Destino recebe no offset do
    // retângulo (banda), clampado a pitch/height do destino.
    int32_t src_x = draw.state.scissor.x;
    int32_t src_y = draw.state.scissor.y;
    uint32_t src_w = draw.state.scissor.width;
    uint32_t src_h = draw.state.scissor.height;
    if (src_w == 0 || src_h == 0) {
        src_x = guest_rect_valid_ ? guest_rect_x0_ : 0;
        src_y = guest_rect_valid_ ? guest_rect_y0_ : 0;
        src_w = guest_rect_valid_
                    ? uint32_t(guest_rect_x1_ - guest_rect_x0_)
                    : src_mrt.extent.width;
        src_h = guest_rect_valid_
                    ? uint32_t(guest_rect_y1_ - guest_rect_y0_)
                    : src_mrt.extent.height;
    }
    src_x = std::max<int32_t>(src_x, 0);
    src_y = std::max<int32_t>(src_y, 0);
    // Rodada27: destino do resolve = src - window_offset (banda tile
    // 0-256 com offset -256 escreve nas linhas 256-512 da textura).
    // Sem o env, dest == src (legado r26).
    int32_t dest_x = src_x, dest_y = src_y;
    {
        static const bool wo_vp = [] {
            const char* e = std::getenv("F1_WINDOW_OFFSET_VP");
            return !e || std::strcmp(e, "0") != 0; // r27 default on, =0 rollback
        }();
        if (wo_vp && !(draw.state.scissor_raw[0] & (1u << 31))) {
            const uint32_t off = draw.state.scissor_raw[4];
            auto sext15 = [](uint32_t v) {
                return int32_t(v << 17) >> 17;
            };
            dest_x = src_x - sext15(off & 0x7FFFu);
            dest_y = src_y - sext15((off >> 16) & 0x7FFFu);
            dest_x = std::max<int32_t>(dest_x, 0);
            dest_y = std::max<int32_t>(dest_y, 0);
        }
    }
    // Rodada27: resolve de banda (sample_sel=6, scissor dummy
    // 16x16/8192): copia o tile (pitch x banda) p/ dest nas linhas
    // da banda. Sem isso copiava 16x16 ou o RT inteiro por banda,
    // sobrescrevendo o destino (oval/feedback). F1_NO_BAND_RESOLVE=1
    // = legado.
    static const bool no_band_resolve =
        std::getenv("F1_NO_BAND_RESOLVE") != nullptr;
    if (!no_band_resolve && resolve.sample_select == 6 &&
        last_band_.valid && last_band_.pitch == rsurf.pitch_pixels &&
        last_band_.base == rsurf.color_base_tiles &&
        dest_pitch >= last_band_.pitch) {
        src_x = 0;
        src_y = 0;
        src_w = dest_pitch;
        src_h = last_band_.h;
        dest_x = 0;
        dest_y = last_band_.y;
        if (const char* bp = std::getenv("F1_R27_DUMP_BAND");
            bp && draws_rendered_ > 60000) {
            static std::set<std::string> dumped;
            const std::string key = hex32(dest_address) + "-" +
                                    std::to_string(dest_y);
            if (dumped.insert(key).second) {
                (void)flush_batch("dump-band");
                dump_image_ppm(src_mrt.color_images[source],
                               src_mrt.extent,
                               std::string(bp) + "." + key + ".ppm");
            }
        }
        log_skip_once("band-resolve-" + hex32(dest_address) + "-" +
                          std::to_string(dest_y),
                      "R27_BAND_RESOLVE dest=" + hex32(dest_address) +
                          " band_y=" + std::to_string(dest_y) +
                          " band_h=" + std::to_string(src_h) +
                          " pitch=" + std::to_string(dest_pitch));
    }
    if (uint32_t(src_x) >= src_mrt.extent.width ||
        uint32_t(src_y) >= src_mrt.extent.height)
        return gate("scissor de resolve fora do RT fonte");
    src_w = std::min(src_w, src_mrt.extent.width - uint32_t(src_x));
    src_h = std::min(src_h, src_mrt.extent.height - uint32_t(src_y));
    if (dest_pitch == 0) dest_pitch = src_w;
    if (uint32_t(dest_x) >= dest_pitch)
        return gate("scissor de resolve fora do pitch destino");
    src_w = std::min(src_w, dest_pitch - uint32_t(dest_x));
    if (copy_height != 0) {
        if (uint32_t(dest_y) >= copy_height)
            return gate("scissor de resolve fora da altura destino");
        src_h = std::min(src_h, copy_height - uint32_t(dest_y));
    }
    if (src_w == 0 || src_h == 0)
        return gate("geometria de copia invalida src=" + std::to_string(src_w) +
                    "x" + std::to_string(src_h) +
                    " dest_pitch=" + std::to_string(dest_pitch));
    // rodada12 throughput: sem writeback guest possivel (destino zero/
    // formato nao suportado/sem write_guest), a copia RT->resolve_image
    // e trabalho morto: resolve_image nunca e lida depois (present/dump
    // usam o RT0) e custava ~3,5ms/resolve no lavapipe (20,8s de 38,4s
    // de worker em 45s, 6000 resolves dest=0). Pula a copia; o estado
    // guest-visivel nao muda (writeback ja era gateado no fim).
    static const bool no_resolve_wb =
        std::getenv("F1_NO_RESOLVE_WRITEBACK") != nullptr;
    const bool want_writeback = !no_resolve_wb && config_.write_guest &&
                                (dest_format == 6 || dest_format == 14) &&
                                resolve.dest_endian128 <= 3 &&
                                dest_address != 0 &&
                                (mrt_.color_format == VK_FORMAT_R8G8B8A8_UNORM ||
                                 mrt_.color_format == VK_FORMAT_B8G8R8A8_UNORM);
    if (!want_writeback) {
        log_skip_once("resolve-no-writeback-skip",
                      "PM4_RESOLVE_SKIP sem writeback guest (copia host "
                      "omitida) dest=" + hex32(dest_address) +
                      " dest_format=" + std::to_string(dest_format) +
                      " raw(base/pitch/info/control)=" +
                      hex32(dest_base_raw) + "/" + hex32(dest_pitch_raw) +
                      "/" + hex32(dest_info_raw) + "/" + hex32(control_raw));
        mark_resolve_clear();
        return true;
    }
    // Rodada31 frente A (F1_R31A_ALIAS=1): resolve vira textura host
    // alias. Sem flush/drain, sem readback, sem pack/writeback guest;
    // a copia RT->alias e gravada no batch do 1o draw que amostrar o
    // destino (backend pula hash/decode desse fetch). Condicoes
    // espelham o match do backend (dest 0,0, rect == pitch x height,
    // fmt 6/14). Memoria guest do destino fica stale: fetch com
    // geometria diferente ou leitura CPU guest veriam dado velho
    // (censo R31A_ALIAS fetch_mismatch mede o risco).
    if (r31a_alias_on() && dest_x == 0 && dest_y == 0 &&
        src_w == dest_pitch && copy_height != 0 &&
        src_h == copy_height &&
        (dest_format == 6 || dest_format == 14)) {
        renderer_.set_host_alias(dest_address,
                                 src_mrt.color_images[source], src_x,
                                 src_y, src_w, src_h, mrt_.color_format);
        ++resolve_timing().alias_n;
        ++resolves_done_;
        log_skip_once("r31a-alias",
                      "R31A_ALIAS dest=" + hex32(dest_address) + " " +
                          std::to_string(src_w) + "x" +
                          std::to_string(src_h) +
                          " (sem readback/writeback guest)");
        mark_resolve_clear();
        return true;
    }
    // Rodada30: writeback direto RT->buffer de readback cacheado.
    // Antes: vkCreateImage+vkAllocateMemory da resolve_image a cada
    // mudanca de extent (banda 1280x256 / front 1280x720 / bloom
    // 320x180 alternando = alloc por resolve), copia RT->image,
    // copia image->buffer, vkCreateBuffer+alloc+free do readback por
    // resolve. A resolve_image nunca era amostrada (rodada12).
    // Invariante: flush+drain antes de reusar command_buffer_, submit
    // + fence propria, write_guest sincrono antes de retornar (o
    // proximo draw que amostra o destino decodifica da memoria
    // guest no prepare, em ordem PM4).
    // Rodada34: completion do pendente antes de reusar readback/fence_/
    // sync cmd (1-deep; a espera aqui ja teve os draws intermediarios
    // de prepare p/ a GPU executar os batches+copia anteriores).
    // Rodada45 frente C: resolve coalescido no batch aberto. Sem
    // flush_batch/submit separado: a copia entra na ordem do batch
    // (job FIFO com pipe; inline sem pipe) p/ readback do anel e a
    // completion espera a fence do slot. Batch so fecha em
    // full(32)/latch/dump/evict — nao mais a cada resolve.
    const bool r49_predict = r49_decide(dest_address, dest_x, dest_y,
                                        src_w, src_h, draws_rendered_);
    const bool r49_sel = r49_sel_on() && r49_predict && lazy_put_on();
    const bool r57_all = r57_coalesce_all_on() && lazy_put_on();
    if (r57_all && !batch_open_) ++r57().fallback_no_batch;
    if (r49_sel || r57_all)
        drop_dead_pending(dest_address, dest_x, dest_y, src_w, src_h);
    if ((coalesce_resolve_on() || r49_sel || r57_all) && batch_open_ &&
        !async_slots_.empty()) {
        if (!r49_sel && !r57_all) try_complete_pending_resolve();
        reap_dropped_ring();
        static const uint32_t ring_depth = [] {
            const char* e = std::getenv("F1_R45_RESOLVE_RING");
            long v = e ? std::atol(e) : 12;
            if (v < 2) v = 2;
            if (v > 32) v = 32;
            return uint32_t(v);
        }();
        // Seletivo compartilha o anel do lazy r48 (cap 16 default).
        const uint32_t eff_ring =
            (r49_sel || r57_all) ? std::max(ring_depth, uint32_t(16))
                                 : ring_depth;
        if (resolve_ring_.size() < eff_ring)
            resolve_ring_.resize(eff_ring);
        const VkDeviceSize need = VkDeviceSize(src_w) * src_h * 4;
        int32_t pick = -1;
        for (uint32_t k = 0; k < eff_ring; ++k) {
            const uint32_t i = (resolve_ring_cursor_ + k) % eff_ring;
            if (!resolve_ring_[i].in_use) { pick = int32_t(i); break; }
        }
        while (pick < 0 && !pending_resolves_.empty()) {
            // Anel cheio: completa o mais antigo (espera a fence dele;
            // com async depth 4 ela ja sinalizou no regime normal).
            ++r49().forced_oldest;
            if (!complete_oldest_pending_resolve()) break;
            reap_dropped_ring();
            for (uint32_t i = 0; i < eff_ring; ++i)
                if (!resolve_ring_[i].in_use) { pick = int32_t(i); break; }
        }
        if (pick >= 0) {
            ResolveRingEntry& entry = resolve_ring_[uint32_t(pick)];
            bool entry_ok = true;
            if (!entry.buffer || entry.size < need) {
                // Entrada livre = completion ja esperou a fence dela;
                // destruir/crescer nao toca trabalho em voo.
                if (entry.buffer)
                    vkDestroyBuffer(config_.device, entry.buffer, nullptr);
                if (entry.memory)
                    vkFreeMemory(config_.device, entry.memory, nullptr);
                // r52c: preservar o cmd proprio da entrada (morre
                // com o command_pool_ no shutdown; resetar o handle
                // vazaria 1 cmd buffer por grow).
                VkCommandBuffer keep_cmd = entry.cmd;
                entry = ResolveRingEntry{};
                entry.cmd = keep_cmd;
                // r52a: reusa buffer devolvido pelo stash adotado.
                if (r52_pool_)
                    for (size_t i = 0; i < r52_pool_->free_bufs.size(); ++i)
                        if (r52_pool_->free_bufs[i].size >= need) {
                            entry.buffer = r52_pool_->free_bufs[i].buffer;
                            entry.memory = r52_pool_->free_bufs[i].memory;
                            entry.size = r52_pool_->free_bufs[i].size;
                            r52_pool_->free_bufs.erase(
                                r52_pool_->free_bufs.begin() + ptrdiff_t(i));
                            ++r52_pool_->reused;
                            break;
                        }
                VkBufferCreateInfo bci{};
                bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
                bci.size = need;
                bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                            (r53_gpu_copy_on()
                                 ? VK_BUFFER_USAGE_TRANSFER_SRC_BIT
                                 : 0);  // r53a
                entry_ok = entry.buffer != VK_NULL_HANDLE ||
                    vkCreateBuffer(config_.device, &bci, nullptr,
                                   &entry.buffer) == VK_SUCCESS;
                VkMemoryRequirements req{};
                if (entry_ok)
                    vkGetBufferMemoryRequirements(config_.device,
                                                  entry.buffer, &req);
                uint32_t mem_type = UINT32_MAX;
                if (entry_ok) {
                    VkPhysicalDeviceMemoryProperties mp{};
                    vkGetPhysicalDeviceMemoryProperties(config_.physical,
                                                        &mp);
                    for (uint32_t i = 0; i < mp.memoryTypeCount; ++i)
                        if ((req.memoryTypeBits & (1u << i)) &&
                            (mp.memoryTypes[i].propertyFlags &
                             (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                              VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) ==
                                (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                 VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
                            mem_type = i;
                    entry_ok = mem_type != UINT32_MAX;
                }
                if (entry_ok && !entry.memory) {
                    VkMemoryAllocateInfo mai{};
                    mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
                    mai.allocationSize = req.size;
                    mai.memoryTypeIndex = mem_type;
                    entry_ok =
                        vkAllocateMemory(config_.device, &mai, nullptr,
                                         &entry.memory) == VK_SUCCESS &&
                        vkBindBufferMemory(config_.device, entry.buffer,
                                           entry.memory, 0) == VK_SUCCESS;
                }
                if (entry_ok && entry.size < need) entry.size = need;
            }
            if (entry_ok &&
                renderer_.record_resolve_copy(
                    command_buffer_, src_mrt.color_images[source], src_x,
                    src_y, src_w, src_h, entry.buffer)) {
                entry.in_use = true;
                resolve_ring_cursor_ =
                    (uint32_t(pick) + 1) % eff_ring;
                PendingResolve pr{};
                pr.valid = true;
                pr.dest_address = dest_address;
                pr.dest_pitch = dest_pitch;
                pr.copy_height = copy_height;
                pr.dest_format = dest_format;
                pr.source = source;
                pr.dest_endian = dest_endian;
                pr.dest_x = dest_x;
                pr.dest_y = dest_y;
                pr.src_w = src_w;
                pr.src_h = src_h;
                pr.raw_base = dest_base_raw;
                pr.raw_pitch = dest_pitch_raw;
                pr.raw_info = dest_info_raw;
                pr.raw_control = control_raw;
                pr.dest_swap = resolve.dest_swap;
                pr.ring_idx = pick;
                pr.slot = int32_t(async_current_);
                pr.in_open_batch = true;
                pr.lazy = r49_sel || r57_all;  // semantica lazy r48
                if (pick < 32) {
                    r49().ring_coalesced[pick] = true;
                    r49().ring_open[pick] = true;
                    r49().ring_slot[pick] = pr.slot;
                    r49().ring_seq[pick] = 0;
                }
                if (r49_sel) ++r49().coalesced;
                if (r57_all && !r49_sel) ++r57().coalesced_all;
                pending_resolves_.push_back(pr);
                mark_resolve_clear();
                ++resolve_timing().defer_n;
                ++resolve_timing().coalesce_n;
                if (pending_resolves_.size() >
                    resolve_timing().coalesce_ring_max)
                    resolve_timing().coalesce_ring_max =
                        pending_resolves_.size();
                log_skip_once(
                    "r45-coalesce-resolve",
                    "R45_COALESCE_RESOLVE dest=" + hex32(dest_address) +
                        " " + std::to_string(src_w) + "x" +
                        std::to_string(src_h) + " ring=" +
                        std::to_string(eff_ring) +
                        " (copia no batch, completion diferida)");
                return true;
            }
            // Falha de alloc/record: cai no caminho legado abaixo.
        }
    }
    const bool lazy = lazy_put_on();
    if (lazy) {
        drop_dead_pending(dest_address, dest_x, dest_y, src_w, src_h);
    } else {
        (void)complete_pending_resolve("next-resolve");
    }
    const VkDeviceSize readback_bytes = VkDeviceSize(src_w) * src_h * 4;
    // r48 lazy: escolhe entrada livre do anel (cresce ate o cap);
    // anel cheio completa o pendente mais antigo (put forcado) ou
    // espera a fence de um descartado.
    int32_t lazy_idx = -1;
    if (lazy) {
        static const uint32_t ring_cap = [] {
            const char* e = std::getenv("F1_R48_LAZY_RING");
            long v = e ? std::atol(e) : 16;
            if (v < 2) v = 2;
            if (v > 32) v = 32;
            return uint32_t(v);
        }();
        if (resolve_ring_.size() < ring_cap)
            resolve_ring_.resize(ring_cap);
        for (int attempt = 0; attempt < 4 && lazy_idx < 0; ++attempt) {
            reap_dropped_ring();
            for (uint32_t k = 0; k < ring_cap; ++k) {
                const uint32_t i = (resolve_ring_cursor_ + k) % ring_cap;
                if (!resolve_ring_[i].in_use) {
                    lazy_idx = int32_t(i);
                    break;
                }
            }
            if (lazy_idx >= 0) break;
            if (!pending_resolves_.empty()) {
                ++resolve_timing().lazy_forced_n;
                if (!complete_oldest_pending_resolve()) break;
            } else {
                bool waited = false;
                for (auto& entry : resolve_ring_) {
                    if (entry.in_use && entry.dropped && entry.fence) {
                        (void)vkWaitForFences(config_.device, 1,
                                              &entry.fence, VK_TRUE,
                                              30'000'000'000ull);
                        entry.in_use = false;
                        entry.dropped = false;
                        waited = true;
                        break;
                    }
                }
                if (!waited) break;
            }
        }
        if (lazy_idx < 0)
            return gate("r48 lazy: anel de readback cheio");
        ResolveRingEntry& entry = resolve_ring_[uint32_t(lazy_idx)];
        if (!entry.buffer || entry.size < readback_bytes) {
            if (entry.buffer)
                vkDestroyBuffer(config_.device, entry.buffer, nullptr);
            if (entry.memory)
                vkFreeMemory(config_.device, entry.memory, nullptr);
            entry.buffer = VK_NULL_HANDLE;
            entry.memory = VK_NULL_HANDLE;
            entry.size = 0;
            // r52a: reusa buffer devolvido pelo stash adotado.
            if (r52_pool_)
                for (size_t i = 0; i < r52_pool_->free_bufs.size(); ++i)
                    if (r52_pool_->free_bufs[i].size >= readback_bytes) {
                        entry.buffer = r52_pool_->free_bufs[i].buffer;
                        entry.memory = r52_pool_->free_bufs[i].memory;
                        entry.size = r52_pool_->free_bufs[i].size;
                        r52_pool_->free_bufs.erase(
                            r52_pool_->free_bufs.begin() + ptrdiff_t(i));
                        ++r52_pool_->reused;
                        break;
                    }
            VkBufferCreateInfo bci{};
            bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
            bci.size = readback_bytes;
            bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                        (r53_gpu_copy_on()
                             ? VK_BUFFER_USAGE_TRANSFER_SRC_BIT
                             : 0);  // r53a
            if (!entry.buffer &&
                vkCreateBuffer(config_.device, &bci, nullptr,
                               &entry.buffer) != VK_SUCCESS)
                return gate("r48 lazy vkCreateBuffer(readback)");
            VkMemoryRequirements req;
            vkGetBufferMemoryRequirements(config_.device, entry.buffer,
                                          &req);
            VkPhysicalDeviceMemoryProperties mp;
            vkGetPhysicalDeviceMemoryProperties(config_.physical, &mp);
            uint32_t mem_type = UINT32_MAX;
            for (uint32_t i = 0; i < mp.memoryTypeCount; ++i)
                if ((req.memoryTypeBits & (1u << i)) &&
                    (mp.memoryTypes[i].propertyFlags &
                     (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                      VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) ==
                        (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                         VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
                    mem_type = i;
            if (mem_type == UINT32_MAX)
                return gate("r48 lazy sem memoria host p/ readback");
            VkMemoryAllocateInfo mai{};
            mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
            mai.allocationSize = req.size;
            mai.memoryTypeIndex = mem_type;
            if (!entry.memory &&
                (vkAllocateMemory(config_.device, &mai, nullptr,
                                  &entry.memory) != VK_SUCCESS ||
                 vkBindBufferMemory(config_.device, entry.buffer,
                                    entry.memory, 0) != VK_SUCCESS))
                return gate("r48 lazy vkAllocateMemory(readback)");
            if (entry.size < readback_bytes) entry.size = readback_bytes;
        }
        if (!entry.fence) {
            VkFenceCreateInfo fci{};
            fci.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
            fci.flags = VK_FENCE_CREATE_SIGNALED_BIT;
            if (vkCreateFence(config_.device, &fci, nullptr,
                              &entry.fence) != VK_SUCCESS)
                return gate("r48 lazy vkCreateFence");
        }
        if (r52c_sync_cmd_fix_on() && !entry.cmd) {
            VkCommandBufferAllocateInfo cai{};
            cai.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
            cai.commandPool = command_pool_;
            cai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
            cai.commandBufferCount = 1;
            if (vkAllocateCommandBuffers(config_.device, &cai,
                                         &entry.cmd) != VK_SUCCESS)
                return gate("r52c vkAllocateCommandBuffers(resolve)");
        }
        entry.in_use = true;
        entry.dropped = false;
        if (lazy_idx < 32) r49().ring_coalesced[lazy_idx] = false;
        resolve_ring_cursor_ = (uint32_t(lazy_idx) + 1) % ring_cap;
    }
    if (!lazy &&
        (!resolve_readback_ || resolve_readback_size_ < readback_bytes)) {
        (void)flush_batch("resolve-readback-grow");
        if (resolve_readback_) vkDestroyBuffer(config_.device, resolve_readback_, nullptr);
        if (resolve_readback_memory_) vkFreeMemory(config_.device, resolve_readback_memory_, nullptr);
        resolve_readback_ = VK_NULL_HANDLE;
        resolve_readback_memory_ = VK_NULL_HANDLE;
        resolve_readback_size_ = 0;
        VkBufferCreateInfo bci{};
        bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bci.size = readback_bytes;
        bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
        if (vkCreateBuffer(config_.device, &bci, nullptr, &resolve_readback_) != VK_SUCCESS)
            return gate("vkCreateBuffer(resolve readback)");
        VkMemoryRequirements req;
        vkGetBufferMemoryRequirements(config_.device, resolve_readback_, &req);
        VkPhysicalDeviceMemoryProperties mem_props;
        vkGetPhysicalDeviceMemoryProperties(config_.physical, &mem_props);
        uint32_t mem_type = UINT32_MAX;
        for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
            if ((req.memoryTypeBits & (1u << i)) &&
                (mem_props.memoryTypes[i].propertyFlags &
                 (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                  VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) ==
                    (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                     VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
                mem_type = i;
        if (mem_type == UINT32_MAX)
            return gate("sem memoria host p/ resolve readback");
        VkMemoryAllocateInfo alloc{};
        alloc.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        alloc.allocationSize = req.size;
        alloc.memoryTypeIndex = mem_type;
        if (vkAllocateMemory(config_.device, &alloc, nullptr,
                             &resolve_readback_memory_) != VK_SUCCESS ||
            vkBindBufferMemory(config_.device, resolve_readback_,
                               resolve_readback_memory_, 0) != VK_SUCCESS)
            return gate("vkAllocateMemory(resolve readback)");
        resolve_readback_size_ = readback_bytes;
    }
    // Writeback real: resolve le o RT e reusa command_buffer_ — batch
    // pendente precisa executar antes (flush so aqui, rodada22).
    // Rodada34 frente A: com defer ligado o batch aberto submete async
    // ("full", sem drain_async de todos os slots/flush_scratch) e a
    // copia entra na mesma queue apos os draws (ordem de submit
    // garante a leitura do RT); a fence da copia so e esperada na
    // completion diferida. Legado: flush_batch("resolve") drena tudo.
    const bool defer = defer_resolve_on();
    // r57b fusao: batch aberto nao submete aqui; fecha (end RP +
    // vkEnd) e viaja no mesmo vkQueueSubmit da copia abaixo.
    bool r57_fused = false;
    VkCommandBuffer r57_batch_cmd = VK_NULL_HANDLE;
    int32_t r57_fused_slot = -1;
    uint32_t r57_fused_draws = 0;
    {
        const int64_t tf0 = diag_timing() ? now_ns() : 0;
        if (defer && lazy && r57_submit_fuse_on() && batch_open_ &&
            !async_slots_.empty() &&
            resolve_ring_[uint32_t(lazy_idx)].cmd &&
            resolve_ring_[uint32_t(lazy_idx)].fence) {
            renderer_.end_open_render_pass(command_buffer_);
            if (vkEndCommandBuffer(command_buffer_) == VK_SUCCESS) {
                r57_fused = true;
                r57_batch_cmd = command_buffer_;
                r57_fused_slot = int32_t(async_current_);
                r57_fused_draws = batch_draws_;
                batch_open_ = false;
                batch_draws_ = 0;
            } else {
                // vkEnd falhou: cmd invalido, descarta como flush
                // com erro (resources destruidos, drain).
                batch_open_ = false;
                batch_draws_ = 0;
                for (auto& r : batch_resources_)
                    r.destroy(config_.device);
                batch_resources_.clear();
                (void)drain_async();
            }
            command_buffer_ = sync_command_buffer_;
        } else if (defer) {
            (void)flush_batch("full-resolve"); // r48b diag
            command_buffer_ = sync_command_buffer_;
        } else {
            (void)flush_batch("resolve");
        }
        if (tf0) resolve_timing().flush_ns += uint64_t(now_ns() - tf0);
    }
    // r52c: copia lazy grava no cmd da propria entrada do anel
    // (fix ON); legado/fallback usa o sync unico.
    VkCommandBuffer resolve_cmd = command_buffer_;
    if (lazy && r52c_sync_cmd_fix_on() &&
        resolve_ring_[uint32_t(lazy_idx)].cmd)
        resolve_cmd = resolve_ring_[uint32_t(lazy_idx)].cmd;
    if (lazy && r52c_diag_on()) {
        // Diag: alguma copia lazy anterior ainda pending neste
        // reset? No legado isso e reset de cmd em pending state.
        uint32_t pending = 0;
        for (size_t i = 0; i < resolve_ring_.size(); ++i) {
            const auto& e = resolve_ring_[i];
            if (int32_t(i) == lazy_idx || !e.in_use || !e.fence)
                continue;
            if (i < 32 && r49().ring_coalesced[i]) continue;
            if (vkGetFenceStatus(config_.device, e.fence) != VK_SUCCESS)
                ++pending;
        }
        ++r52c_reset_total_n();
        if (pending && resolve_cmd == sync_command_buffer_) {
            ++r52c_reset_pending_n();
            if (r52c_reset_pending_n() <= 5 ||
                r52c_reset_pending_n() % 100 == 0)
                std::fprintf(stderr,
                    "R52C_SYNC_RESET_PENDING n=%llu total=%llu "
                    "pending=%u rendered=%llu\n",
                    (unsigned long long)r52c_reset_pending_n(),
                    (unsigned long long)r52c_reset_total_n(), pending,
                    (unsigned long long)draws_rendered_);
        } else if (r52c_reset_total_n() % 1000 == 0) {
            std::fprintf(stderr,
                "R52C_SYNC_RESET_OK total=%llu pending_n=%llu "
                "fix=%d rendered=%llu\n",
                (unsigned long long)r52c_reset_total_n(),
                (unsigned long long)r52c_reset_pending_n(),
                int(resolve_cmd != sync_command_buffer_),
                (unsigned long long)draws_rendered_);
        }
    }
    if (vkResetCommandBuffer(resolve_cmd, 0) != VK_SUCCESS)
        return gate("vkResetCommandBuffer(resolve)");
    VkCommandBufferBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    if (vkBeginCommandBuffer(resolve_cmd, &begin) != VK_SUCCESS)
        return gate("vkBeginCommandBuffer(resolve)");
    if (r57_fused) {
        // Dependencia explicita batch->copia dentro do submit
        // (legado dependia so da ordem de submit na queue).
        image_barrier(resolve_cmd, src_mrt.color_images[source],
                      VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                      VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                      VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT |
                          VK_ACCESS_TRANSFER_READ_BIT,
                      VK_ACCESS_TRANSFER_READ_BIT,
                      VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                          VK_PIPELINE_STAGE_TRANSFER_BIT,
                      VK_PIPELINE_STAGE_TRANSFER_BIT);
    }
    VkBufferImageCopy buffer_copy{};
    buffer_copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    buffer_copy.imageOffset = {src_x, src_y, 0};
    buffer_copy.imageExtent = {src_w, src_h, 1};
    vkCmdCopyImageToBuffer(
        resolve_cmd, src_mrt.color_images[source],
        VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
        lazy ? resolve_ring_[uint32_t(lazy_idx)].buffer
             : resolve_readback_,
        1, &buffer_copy);
    VkResult result = vkEndCommandBuffer(resolve_cmd);
    uint64_t r57_fused_seq = 0;
    if (result == VK_SUCCESS && r57_fused) {
        // Troca handles: submit sinaliza a fence que era do anel,
        // agora no slot; anel fica com a fence antiga do slot
        // (resetada no proximo uso lazy). Completion/reap leem a
        // fence do slot via pr.slot/ring_coalesced (r49).
        auto& slot = async_slots_[uint32_t(r57_fused_slot)];
        auto& entry = resolve_ring_[uint32_t(lazy_idx)];
        std::swap(slot.fence, entry.fence);
        VkCommandBuffer cmds[2] = {r57_batch_cmd, resolve_cmd};
        VkSubmitInfo submit{};
        submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit.commandBufferCount = 2;
        submit.pCommandBuffers = cmds;
        (void)vkResetFences(config_.device, 1, &slot.fence);
        if (config_.queue_mutex) {
            std::lock_guard queue_lock(*config_.queue_mutex);
            result = vkQueueSubmit(config_.queue, 1, &submit, slot.fence); ++frame_timing().submits_total; // r57b censo
        } else {
            result = vkQueueSubmit(config_.queue, 1, &submit, slot.fence); ++frame_timing().submits_total; // r57b censo
        }
        if (result == VK_SUCCESS) {
            ++r57().fused;
            slot.resources = std::move(batch_resources_);
            batch_resources_.clear();
            slot.in_flight = true;
            slot.submit_seq = ++async_submit_counter_;
            r57_fused_seq = slot.submit_seq;
            for (auto& pr0 : pending_resolves_)
                if (pr0.in_open_batch && pr0.slot == r57_fused_slot) {
                    pr0.in_open_batch = false;
                    pr0.submit_seq = slot.submit_seq;
                }
            for (int i = 0; i < 32; ++i)
                if (r49().ring_open[i] &&
                    r49().ring_slot[i] == r57_fused_slot) {
                    r49().ring_open[i] = false;
                    r49().ring_seq[i] = slot.submit_seq;
                }
            async_current_ =
                (async_current_ + 1) % uint32_t(async_slots_.size());
            if (frame_timing_on()) {
                ++frame_timing().batches_total;
                frame_timing().batch_draws_total += r57_fused_draws;
            }
            if (diag_timing()) {
                auto& t = sink_timing();
                t.draws += r57_fused_draws;
                ++t.batches;
                ++t.r48_sub_n[1];  // flush res (fundido)
                t.r48_sub_draws[1] += r57_fused_draws;
                const uint32_t d = r57_fused_draws;
                const int b = d<=1?0:d<=4?1:d<=8?2:d<=16?3:d<32?4:d==32?5:d<=64?6:7;
                ++t.r48_hist[b];
            }
        } else {
            for (auto& r : batch_resources_) r.destroy(config_.device);
            batch_resources_.clear();
            (void)drain_async();
            command_buffer_ = sync_command_buffer_;
        }
    } else if (result == VK_SUCCESS) {
        VkSubmitInfo submit{};
        submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &resolve_cmd;
        VkFence submit_fence =
            lazy ? resolve_ring_[uint32_t(lazy_idx)].fence : fence_;
        (void)vkResetFences(config_.device, 1, &submit_fence);
        if (config_.queue_mutex) {
            std::lock_guard queue_lock(*config_.queue_mutex);
            result = vkQueueSubmit(config_.queue, 1, &submit, submit_fence); ++frame_timing().submits_total; // r57b censo
        } else {
            result = vkQueueSubmit(config_.queue, 1, &submit, submit_fence); ++frame_timing().submits_total; // r57b censo
        }
    } else if (r57_fused) {
        // vkEnd da copia falhou com batch ja fechado: submete o
        // batch sozinho p/ nao perder os draws (legado flush).
        auto& slot = async_slots_[uint32_t(r57_fused_slot)];
        VkSubmitInfo submit{};
        submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &r57_batch_cmd;
        (void)vkResetFences(config_.device, 1, &slot.fence);
        VkResult vr;
        if (config_.queue_mutex) {
            std::lock_guard queue_lock(*config_.queue_mutex);
            vr = vkQueueSubmit(config_.queue, 1, &submit, slot.fence); ++frame_timing().submits_total; // r57b censo
        } else {
            vr = vkQueueSubmit(config_.queue, 1, &submit, slot.fence); ++frame_timing().submits_total; // r57b censo
        }
        if (vr == VK_SUCCESS) {
            slot.resources = std::move(batch_resources_);
            batch_resources_.clear();
            slot.in_flight = true;
            slot.submit_seq = ++async_submit_counter_;
            async_current_ =
                (async_current_ + 1) % uint32_t(async_slots_.size());
        } else {
            for (auto& r : batch_resources_) r.destroy(config_.device);
            batch_resources_.clear();
            (void)drain_async();
            command_buffer_ = sync_command_buffer_;
        }
    }
    if (result != VK_SUCCESS) {
        if (lazy)
            resolve_ring_[uint32_t(lazy_idx)].in_use = false;
        return gate("submit resolve VkResult=" + std::to_string(result));
    }
    // Rodada34: registra o pendente (completion = fence+stash+pack em
    // complete_pending_resolve). Clear pos-resolve marca ja: afeta o
    // proximo draw, nao depende dos pixels.
    {
        PendingResolve pr{};
        pr.valid = true;
        pr.dest_address = dest_address;
        pr.dest_pitch = dest_pitch;
        pr.copy_height = copy_height;
        pr.dest_format = dest_format;
        pr.source = source;
        pr.dest_endian = dest_endian;
        pr.dest_x = dest_x;
        pr.dest_y = dest_y;
        pr.src_w = src_w;
        pr.src_h = src_h;
        pr.raw_base = dest_base_raw;
        pr.raw_pitch = dest_pitch_raw;
        pr.raw_info = dest_info_raw;
        pr.raw_control = control_raw;
        pr.dest_swap = resolve.dest_swap;
        if (lazy) {
            pr.ring_idx = lazy_idx;
            pr.lazy = true;
        }
        if (r57_fused) {
            pr.slot = r57_fused_slot;
            pr.submit_seq = r57_fused_seq;
            if (lazy_idx >= 0 && lazy_idx < 32) {
                r49().ring_coalesced[lazy_idx] = true;
                r49().ring_open[lazy_idx] = false;
                r49().ring_slot[lazy_idx] = r57_fused_slot;
                r49().ring_seq[lazy_idx] = r57_fused_seq;
            }
        }
        pending_resolves_.push_back(pr);
    }
    mark_resolve_clear();
    if (defer) {
        ++resolve_timing().defer_n;
        log_skip_once("r34-defer-resolve",
                      "R34_DEFER_RESOLVE dest=" + hex32(dest_address) + " " +
                          std::to_string(src_w) + "x" + std::to_string(src_h) +
                          " (completion diferida 1-deep)");
        return true;
    }
    return complete_pending_resolve("sync");
}

bool DrawIntegration::complete_pending_resolve(const char* reason) {
    if (pending_resolves_.empty() || completing_pending_) return true;
    // r48 lazy: latch/dump/aux-evict nao leem o stash nem o
    // readback do resolve (copia ja submetida p/ anel proprio); forcar
    // o put aqui matava o lazy (drop=0 medido: pendente sempre
    // completado antes do resolve seguinte no mesmo dest). Put lazy
    // so sob demanda real: hook fetch/sync/invalidate, anel cheio,
    // shutdown. "readback" (color_target_image, flush point explicito
    // r34 sem chamador de producao) completa: guest_writeback tem que
    // estar visivel p/ quem pede o flush (suites wiring/gates).
    // Pendentes nao-lazy completam como antes.
    const bool keep_lazy =
        lazy_put_on() &&
        (std::strcmp(reason, "latch") == 0 ||
         std::strcmp(reason, "dump") == 0 ||
         std::strcmp(reason, "aux-evict") == 0);
    completing_pending_ = true;
    bool ok = true;
    for (size_t i = 0; i < pending_resolves_.size();) {
        if (keep_lazy && pending_resolves_[i].lazy) { ++i; continue; }
        const PendingResolve pr = pending_resolves_[i];
        pending_resolves_.erase(pending_resolves_.begin() +
                                ptrdiff_t(i));
        ok = complete_one_pending_resolve(pr) && ok;
    }
    completing_pending_ = false;
    return ok;
}

bool DrawIntegration::complete_oldest_pending_resolve() {
    if (pending_resolves_.empty() || completing_pending_) return true;
    completing_pending_ = true;
    const PendingResolve pr = pending_resolves_.front();
    pending_resolves_.erase(pending_resolves_.begin());
    const bool ok = complete_one_pending_resolve(pr);
    completing_pending_ = false;
    return ok;
}

// r45: completion oportunista — so pendentes cuja copia ja executou
// (fence do slot sinalizada, slot reusado apos wait, ou drain). Nao
// espera: espalha o custo do stash put sem travar a worker.
void DrawIntegration::try_complete_pending_resolve() {
    if (pending_resolves_.empty() || completing_pending_) return;
    completing_pending_ = true;
    while (!pending_resolves_.empty()) {
        const PendingResolve& pr = pending_resolves_.front();
        bool ready = false;
        if (pr.ring_idx < 0) {
            break;  // legado: completion nos pontos de sempre
        } else if (!pr.in_open_batch && pr.submit_seq != 0 &&
                   pr.slot >= 0 &&
                   pr.slot < int32_t(async_slots_.size())) {
            const AsyncSlot& slot = async_slots_[uint32_t(pr.slot)];
            ready = slot.submit_seq != pr.submit_seq || !slot.in_flight ||
                    vkGetFenceStatus(config_.device, slot.fence) ==
                        VK_SUCCESS;
        }
        if (!ready) break;
        const PendingResolve done = pr;
        pending_resolves_.erase(pending_resolves_.begin());
        ++resolve_timing().try_complete_n;
        (void)complete_one_pending_resolve(done);
    }
    completing_pending_ = false;
}

bool DrawIntegration::complete_one_pending_resolve(
    const PendingResolve& pr_in) {
    PendingResolve pr = pr_in;
    ++resolve_timing().defer_complete_n;
    const uint32_t dest_address = pr.dest_address;
    const uint32_t dest_pitch = pr.dest_pitch;
    const uint32_t copy_height = pr.copy_height;
    const uint32_t dest_format = pr.dest_format;
    const uint32_t source = pr.source;
    const auto dest_endian = pr.dest_endian;
    const int32_t dest_x = pr.dest_x, dest_y = pr.dest_y;
    const uint32_t src_w = pr.src_w, src_h = pr.src_h;
    const uint32_t dest_base_raw = pr.raw_base;
    const uint32_t dest_pitch_raw = pr.raw_pitch;
    const uint32_t dest_info_raw = pr.raw_info;
    const uint32_t control_raw = pr.raw_control;
    const bool dest_swap = pr.dest_swap;
    auto gate = [&](const std::string& why) {
        ++draws_skipped_;
        log_skip_once("resolve-gate-" + why,
                      "PM4_RESOLVE_GATE " + why + " dest_base=" +
                          hex32(dest_base_raw) + " dest_pitch=" +
                          hex32(dest_pitch_raw) + " dest_info=" +
                          hex32(dest_info_raw) + " control=" +
                          hex32(control_raw));
        if (pr.ring_idx >= 0 &&
            pr.ring_idx < int32_t(resolve_ring_.size()))
            resolve_ring_[uint32_t(pr.ring_idx)].in_use = false;
        return true;
    };
    // Unica espera de fence do resolve: a copia (e tudo antes dela na
    // queue) terminou; pixels do readback sao seguros p/ CPU.
    // r45 coalescido: copia esta no batch do slot; se o batch ainda
    // esta aberto, submete (full) antes de esperar a fence do slot.
    // Slot reusado (submit_seq maior) ou drenado = copia ja executou
    // (a reutilizacao espera a fence), nao espera de novo.
    VkFence wait_fence = fence_;
    VkDeviceMemory readback_memory = resolve_readback_memory_;
    bool need_wait = true;
    if (pr.ring_idx >= 0) {
        if (pr.ring_idx < int32_t(resolve_ring_.size()))
            readback_memory =
                resolve_ring_[uint32_t(pr.ring_idx)].memory;
        if (pr.in_open_batch) {
            (void)flush_batch("full-coalesce"); // r48b diag
            // flush marca os pendentes da fila; este pr e copia local.
            pr.in_open_batch = false;
            if (pr.slot >= 0 &&
                pr.slot < int32_t(async_slots_.size()))
                pr.submit_seq =
                    async_slots_[uint32_t(pr.slot)].submit_seq;
        }
        if (pr.lazy && pr.slot < 0) {
            // r48: fence propria da copia; espera aqui (sob demanda).
            if (pr.ring_idx < int32_t(resolve_ring_.size()))
                wait_fence = resolve_ring_[uint32_t(pr.ring_idx)].fence;
            need_wait = wait_fence != VK_NULL_HANDLE;
        } else if (pr.slot >= 0 &&
                   pr.slot < int32_t(async_slots_.size())) {
            const AsyncSlot& slot = async_slots_[uint32_t(pr.slot)];
            wait_fence = slot.fence;
            need_wait = pr.submit_seq != 0 &&
                        slot.submit_seq == pr.submit_seq &&
                        slot.in_flight;
            if (pr.submit_seq == 0) need_wait = false;  // submit falhou
        } else {
            need_wait = false;
        }
    }
    const int64_t ts0 = diag_timing() ? now_ns() : 0;
    VkResult result =
        need_wait ? vkWaitForFences(config_.device, 1, &wait_fence,
                                    VK_TRUE, 30'000'000'000ull)
                  : VK_SUCCESS;
    if (ts0) {
        const uint64_t waited = uint64_t(now_ns() - ts0);
        resolve_timing().submit_ns += waited;
        resolve_timing().defer_wait_ns += waited;
        if (pr.lazy && pr.slot >= 0) r49().wait_coal_ns += waited;
        else if (pr.lazy) r49().wait_lazy_ns += waited;
    }
    bool wrote_guest = false;
    const int64_t tpack0 = diag_timing() ? now_ns() : 0;
    const uint64_t stash_ns_before = resolve_timing().stash_ns;
    if (result == VK_SUCCESS) {  // pendente so existe no writeback
        uint8_t* pixels = nullptr;
        if (vkMapMemory(config_.device, readback_memory, 0,
                        VkDeviceSize(src_w) * src_h * 4, 0,
                        reinterpret_cast<void**>(&pixels)) == VK_SUCCESS) {
            const bool bgra = mrt_.color_format == VK_FORMAT_B8G8R8A8_UNORM;
            // Rodada26: destino do resolve e textura TILED (Xenia
            // GetResolveInfo); writeback linear amostrado tiled virava
            // ruido (latch b6). dest_swap troca R/B. Rollbacks:
            // F1_RESOLVE_LINEAR=1, F1_RESOLVE_NOSWAP=1.
            static const bool linear_wb =
                std::getenv("F1_RESOLVE_LINEAR") != nullptr;
            static const bool no_swap =
                std::getenv("F1_RESOLVE_NOSWAP") != nullptr;
            const bool swap_rb = dest_swap && !no_swap;
            // Rodada33 frente B: stash decoded linear do readback (antes
            // do pack; mesma fonte sincrona pos-fence). Modo 1 mantem o
            // pack guest (byte-identico); modo 2 pula o pack se o put
            // couber (guest sincroniza preguicoso em mismatch/evict).
            bool stash_skip_pack = false;
            bool r52_adopted = false;  // r52a: buffer do anel adotado
            std::shared_ptr<void> r52_owner_keep;  // vive ate pos-pack
            if (stash_ && stash_->mode() != 0 && copy_height != 0) {
                const int64_t tst0 = diag_timing() ? now_ns() : 0;
                xenos_draw::ResolveStash::PutRect put;
                put.dest = dest_address;
                put.pitch = dest_pitch;
                put.height = copy_height;
                put.format = dest_format;
                put.endian = dest_endian;
                put.swap = swap_rb;
                put.guest_tiled = !linear_wb;
                put.x = uint32_t(dest_x);
                put.y = uint32_t(dest_y);
                put.w = src_w;
                put.h = src_h;
                put.pixels = pixels;
                put.src_bgra = bgra;
                put.guest_synced = stash_->mode() == 1;
                // r52a zero-copy put consumido: full-cover do anel
                // transfere o buffer mapeado p/ o stash (sem memcpy
                // readback->decoded; upload le do mapeado). Owner
                // deleter desmapeia e devolve ao pool p/ reuso no
                // anel. Rollback F1_R52_PUT_ZC=0 (copia legada).
                // Modo1 (pack depois) tambem adota: pack le pixels
                // do mesmo mapeado antes do fim da completion.
                static const bool r52_put_zc = [] {
                    const char* e = std::getenv("F1_R52_PUT_ZC");
                    return !e || std::strcmp(e, "0") != 0;
                }();
                if (r52_put_zc && r52_pool_ && pr.ring_idx >= 0 &&
                    pr.ring_idx < int32_t(resolve_ring_.size()) &&
                    dest_x == 0 && dest_y == 0 && src_w == dest_pitch &&
                    src_h == copy_height) {
                    auto& ring = resolve_ring_[uint32_t(pr.ring_idx)];
                    if (ring.buffer && ring.memory == readback_memory &&
                        ring.size >= VkDeviceSize(src_w) * src_h * 4) {
                        auto pool = r52_pool_;
                        VkBuffer buf = ring.buffer;
                        VkDeviceMemory mem = ring.memory;
                        VkDeviceSize buf_size = ring.size;
                        VkDevice dev = config_.device;
                        r52_owner_keep = std::shared_ptr<void>(
                            reinterpret_cast<void*>(uintptr_t(1)),
                            [pool, buf, mem, buf_size, dev](void*) {
                                vkUnmapMemory(dev, mem);
                                if (pool->device == dev &&
                                    pool->free_bufs.size() < 8) {
                                    pool->free_bufs.push_back(
                                        {buf, mem, buf_size});
                                    ++pool->returned;
                                } else {
                                    vkDestroyBuffer(dev, buf, nullptr);
                                    vkFreeMemory(dev, mem, nullptr);
                                    ++pool->destroyed;
                                }
                            });
                        put.adopt_owner = r52_owner_keep;
                        put.adopt_data = pixels;
                        put.adopt_size = size_t(src_w) * src_h * 4;
                        // r53a: handle p/ GPU copy direto no upload
                        // (buffer do anel com TRANSFER_SRC; offset 0,
                        // readback comeca no inicio do buffer).
                        if (r53_gpu_copy_on()) {
                            put.adopt_vk_buffer =
                                uint64_t(uintptr_t(buf));
                            put.adopt_vk_offset = 0;
                        }
                        ring.buffer = VK_NULL_HANDLE;
                        ring.memory = VK_NULL_HANDLE;
                        ring.size = 0;
                        r52_adopted = true;
                        ++r52_pool_->adopted;
                    }
                }
                const bool put_ok = stash_->put_rect(put);
                // Put recusado: r52_owner_keep segura o mapeado ate
                // depois do pack (modo1 le pixels); solta no unmap
                // abaixo e o deleter devolve o buffer ao pool.
                if (tst0) {
                    resolve_timing().stash_ns +=
                        uint64_t(now_ns() - tst0);
                    ++resolve_timing().stash_n;
                }
                if (put_ok && stash_->mode() == 2) {
                    stash_skip_pack = true;
                    ++resolve_timing().stash_skip_pack_n;
                    log_skip_once(
                        "r32b-stash-skip-pack",
                        "R32B_STASH_SKIP_PACK dest=" + hex32(dest_address) +
                            " " + std::to_string(src_w) + "x" +
                            std::to_string(src_h) +
                            " (modo2: guest stale ate sync)");
                }
            }
            auto pack = [&](uint32_t x, uint32_t y) {
                const uint8_t* px = pixels + (size_t(y) * src_w + x) * 4;
                uint8_t r = bgra ? px[2] : px[0];
                const uint8_t g = px[1];
                uint8_t b = bgra ? px[0] : px[2];
                const uint8_t a = px[3];
                if (swap_rb) std::swap(r, b);
                uint32_t word = (uint32_t(a) << 24) | (uint32_t(r) << 16) |
                                (uint32_t(g) << 8) | b;
                return xenos_draw::gpu_swap32(word, dest_endian);
            };
            wrote_guest = true;
            if (std::getenv("F1_R27_RESOLVE_STATS") &&
                draws_rendered_ > 60000) {
                uint64_t nz = 0, sr = 0, sg = 0, sb = 0;
                uint32_t mx = 0;
                for (uint32_t y = 0; y < src_h; ++y)
                    for (uint32_t x = 0; x < src_w; ++x) {
                        const uint8_t* px =
                            pixels + (size_t(y) * src_w + x) * 4;
                        const uint32_t r = bgra ? px[2] : px[0];
                        const uint32_t b = bgra ? px[0] : px[2];
                        nz += (r | px[1] | b) != 0;
                        sr += r; sg += px[1]; sb += b;
                        mx = std::max(mx, std::max(r, std::max<uint32_t>(px[1], b)));
                    }
                const uint64_t n = uint64_t(src_w) * src_h;
                log_skip_once(
                    "r27-stats-" + hex32(dest_address) + "-" +
                        std::to_string(dest_y) + "-" + std::to_string(src_w) +
                        "x" + std::to_string(src_h),
                    "R27_RESOLVE_STATS dest=" + hex32(dest_address) +
                        " dest_xy=" + std::to_string(dest_x) + "," +
                        std::to_string(dest_y) + " src=" +
                        std::to_string(src_w) + "x" + std::to_string(src_h) +
                        " nz=" + std::to_string(nz) + "/" +
                        std::to_string(n) + " mean_rgb=" +
                        std::to_string(n ? sr / n : 0) + "," +
                        std::to_string(n ? sg / n : 0) + "," +
                        std::to_string(n ? sb / n : 0) +
                        " max=" + std::to_string(mx));
            }
            if (stash_skip_pack) {
                // Modo 2: sem pack tiled; stash e a fonte do fetch
                // estrito e o sync preguicoso cobre mismatch/evict.
            } else if (linear_wb) {
                std::vector<std::byte> row(size_t(src_w) * 4);
                for (uint32_t y = 0; y < src_h && wrote_guest; ++y) {
                    for (uint32_t x = 0; x < src_w; ++x) {
                        const uint32_t word = pack(x, y);
                        std::memcpy(row.data() + size_t(x) * 4, &word, 4);
                    }
                    const uint64_t addr =
                        uint64_t(dest_address) +
                        (uint64_t(uint32_t(dest_y) + y) * dest_pitch +
                         uint32_t(dest_x)) * 4;
                    if (addr > 0xFFFFFFFFull ||
                        !config_.write_guest(uint32_t(addr), row))
                        wrote_guest = false;
                }
            } else if (!std::getenv("F1_PACK_FAST") ||
                       std::strcmp(std::getenv("F1_PACK_FAST"), "0") != 0) {
                // Rodada32 (default fast v224; F1_PACK_FAST=0 legado p/ A/B mesmo
                // binario): pack tiled era o maior custo evitavel do
                // resolve (VM r31a off120: pack_ms=32698 de 120s,
                // flush=16286; device v221 sink_resolve 20,27% topo do
                // simpleperf). Legado: perm 12B/px (offset,x,y)
                // streamada por resolve + pack() com branches +
                // gpu_swap32 (call externa) + segment.resize/memcpy
                // 4B por pixel. Fast: perm 4B/px (src_idx em ordem de
                // offset destino) + runs contiguos precomputados
                // (1280x720 = 40 runs) + transformacao = permutacao de
                // bytes despachada 1x (rb_swap x endian, 8 modos) +
                // escrita direta em buffer reusado. Saida byte-identica
                // ao legado (F1_PACK_FAST_VERIFY=1 confere palavra a
                // palavra contra pack()).
                struct FastPerm {
                    std::vector<uint32_t> src_idx;
                    // (offset destino, qtd pixels) contiguos
                    std::vector<std::pair<uint32_t, uint32_t>> runs;
                };
                static std::map<std::array<uint32_t, 5>, FastPerm>
                    fast_perm_cache;
                const std::array<uint32_t, 5> pkey = {
                    dest_pitch, src_w, src_h, uint32_t(dest_x),
                    uint32_t(dest_y)};
                auto pit = fast_perm_cache.find(pkey);
                if (pit == fast_perm_cache.end()) {
                    std::vector<std::pair<uint32_t, uint32_t>> tmp;
                    tmp.reserve(size_t(src_w) * src_h);
                    for (uint32_t y = 0; y < src_h; ++y)
                        for (uint32_t x = 0; x < src_w; ++x)
                            tmp.emplace_back(
                                xenos_draw::xenos_tiled_offset_2d(
                                    uint32_t(dest_x) + x,
                                    uint32_t(dest_y) + y, dest_pitch, 4),
                                y * src_w + x);
                    std::sort(tmp.begin(), tmp.end(),
                              [](const auto& a, const auto& b) {
                                  return a.first < b.first;
                              });
                    FastPerm fp;
                    fp.src_idx.reserve(tmp.size());
                    for (const auto& [offset, idx] : tmp) {
                        fp.src_idx.push_back(idx);
                        if (!fp.runs.empty() &&
                            offset == fp.runs.back().first +
                                          fp.runs.back().second * 4)
                            ++fp.runs.back().second;
                        else
                            fp.runs.emplace_back(offset, 1);
                    }
                    pit = fast_perm_cache.emplace(pkey, std::move(fp)).first;
                }
                const FastPerm& fp = pit->second;
                // pack(): word=(a<<24)|(r<<16)|(g<<8)|b; em memoria LE
                // isso e identidade ou troca R/B do load32 da fonte,
                // conforme bgra/swap_rb; depois o endian permuta bytes.
                const bool rb_swap = (bgra == swap_rb);
                const int mode = (rb_swap ? 4 : 0) + int(dest_endian);
                static const bool verify =
                    std::getenv("F1_PACK_FAST_VERIFY") != nullptr;
                static uint64_t verify_resolves = 0, verify_bad = 0;
                thread_local std::vector<std::byte> segment;
                size_t cursor = 0;
                auto run_all = [&]<int MODE>() {
                    for (const auto& [offset, count] : fp.runs) {
                        segment.resize(size_t(count) * 4);
                        uint32_t* out =
                            reinterpret_cast<uint32_t*>(segment.data());
                        for (uint32_t i = 0; i < count; ++i) {
                            const uint32_t idx = fp.src_idx[cursor++];
                            uint32_t v;
                            std::memcpy(&v, pixels + size_t(idx) * 4, 4);
                            if constexpr (MODE >= 4)
                                v = (v & 0xFF00FF00u) |
                                    ((v & 0xFFu) << 16) |
                                    ((v >> 16) & 0xFFu);
                            if constexpr ((MODE & 3) == 1)
                                v = ((v & 0x00FF00FFu) << 8) |
                                    ((v & 0xFF00FF00u) >> 8);
                            else if constexpr ((MODE & 3) == 2)
                                v = __builtin_bswap32(v);
                            else if constexpr ((MODE & 3) == 3)
                                v = (v << 16) | (v >> 16);
                            if (verify &&
                                v != pack(idx % src_w, idx / src_w))
                                ++verify_bad;
                            out[i] = v;
                        }
                        const uint64_t addr =
                            uint64_t(dest_address) + offset;
                        if (addr > 0xFFFFFFFFull ||
                            !config_.write_guest(
                                uint32_t(addr),
                                std::span<const std::byte>(
                                    segment.data(), size_t(count) * 4))) {
                            wrote_guest = false;
                            return;
                        }
                    }
                };
                switch (mode) {
                    case 0: run_all.template operator()<0>(); break;
                    case 1: run_all.template operator()<1>(); break;
                    case 2: run_all.template operator()<2>(); break;
                    case 3: run_all.template operator()<3>(); break;
                    case 4: run_all.template operator()<4>(); break;
                    case 5: run_all.template operator()<5>(); break;
                    case 6: run_all.template operator()<6>(); break;
                    default: run_all.template operator()<7>(); break;
                }
                if (verify && (++verify_resolves % 600 == 0 ||
                               verify_bad != 0))
                    std::fprintf(stderr,
                                 "PACK_FAST_VERIFY resolves=%llu bad=%llu\n",
                                 (unsigned long long)verify_resolves,
                                 (unsigned long long)verify_bad);
            } else {
                // Permutacao tiled cacheada por geometria; escreve em
                // segmentos contiguos (sem zerar fora do retangulo).
                // Rodada30: x/y na permutacao (sem div/mod por pixel
                // no loop quente do writeback).
                struct PermEntry { uint32_t offset, x, y; };
                using Perm = std::vector<PermEntry>;
                // Rodada27: chave com dest_x/dest_y inteiros — so os
                // bits baixos reusava a permutacao da banda y=0 p/
                // y=256 (offsets absolutos errados).
                static std::map<std::array<uint32_t, 5>, Perm> perm_cache;
                const std::array<uint32_t, 5> pkey = {
                    dest_pitch, src_w, src_h, uint32_t(dest_x),
                    uint32_t(dest_y)};
                auto pit = perm_cache.find(pkey);
                if (pit == perm_cache.end()) {
                    Perm perm;
                    perm.reserve(size_t(src_w) * src_h);
                    for (uint32_t y = 0; y < src_h; ++y)
                        for (uint32_t x = 0; x < src_w; ++x)
                            perm.push_back(
                                {xenos_draw::xenos_tiled_offset_2d(
                                     uint32_t(dest_x) + x,
                                     uint32_t(dest_y) + y, dest_pitch, 4),
                                 x, y});
                    std::sort(perm.begin(), perm.end(),
                              [](const PermEntry& a, const PermEntry& b) {
                                  return a.offset < b.offset;
                              });
                    pit = perm_cache.emplace(pkey, std::move(perm)).first;
                }
                const Perm& perm = pit->second;
                std::vector<std::byte> segment;
                segment.reserve(1u << 16);
                uint32_t seg_start = 0, seg_next = 0;
                auto flush_segment = [&]() {
                    if (segment.empty() || !wrote_guest) return;
                    const uint64_t addr =
                        uint64_t(dest_address) + seg_start;
                    if (addr > 0xFFFFFFFFull ||
                        !config_.write_guest(uint32_t(addr), segment))
                        wrote_guest = false;
                    segment.clear();
                };
                for (const auto& entry : perm) {
                    const uint32_t offset = entry.offset;
                    if (!segment.empty() && offset != seg_next)
                        flush_segment();
                    if (segment.empty()) seg_start = offset;
                    const uint32_t word = pack(entry.x, entry.y);
                    const size_t at = segment.size();
                    segment.resize(at + 4);
                    std::memcpy(segment.data() + at, &word, 4);
                    seg_next = offset + 4;
                }
                flush_segment();
            }
            if (!r52_adopted)
                vkUnmapMemory(config_.device, readback_memory);
            r52_owner_keep.reset();  // adotado: stash segura; recusado: deleter
        }
    }
    if (tpack0)
        resolve_timing().pack_ns +=
            uint64_t(now_ns() - tpack0) -
            (resolve_timing().stash_ns - stash_ns_before);
    if (result != VK_SUCCESS)
        return gate("submit/fence resolve VkResult=" + std::to_string(result));
    ++resolves_done_;
    log_skip_once("resolve-done",
                  "PM4_RESOLVE_DONE src_rt=" + std::to_string(source) + " " +
                      std::to_string(src_w) + "x" + std::to_string(src_h) +
                      " dest=" + hex32(dest_address) +
                      " dest_pitch=" + std::to_string(dest_pitch) +
                      " dest_format=" + std::to_string(dest_format) +
                      " guest_writeback=" + (wrote_guest ? "sim" : "nao") +
                      " raw(base/pitch/info/control)=" +
                      hex32(dest_base_raw) + "/" + hex32(dest_pitch_raw) +
                      "/" + hex32(dest_info_raw) + "/" + hex32(control_raw));
    if (!wrote_guest) {
        if (!config_.write_guest)
            log_skip_once("resolve-no-write-guest",
                          "PM4_RESOLVE_GUEST_WRITE_GATE write_guest nao "
                          "injetado pelo runner; resolve ficou na host image "
                          "(textura guest nao atualizada)");
        else if (dest_format != 6 && dest_format != 14)
            log_skip_once("resolve-dest-format",
                          "PM4_RESOLVE_GUEST_WRITE_GATE dest_format=" +
                              std::to_string(dest_format) +
                              " != 8_8_8_8(6/14); writeback guest nao suportado");
        else
            log_skip_once("resolve-write-failed",
                          "PM4_RESOLVE_GUEST_WRITE_GATE write_guest falhou "
                          "(destino fora de range?)");
    }
    if (pr.ring_idx >= 0 &&
        pr.ring_idx < int32_t(resolve_ring_.size()))
        resolve_ring_[uint32_t(pr.ring_idx)].in_use = false;
    return true;
}

void DrawIntegration::log_line(const std::string& line) {
    if (config_.log) config_.log(line);
}

void DrawIntegration::r25_maybe_window() {
    // Janela a cada 6000 rendered; dump aux/front se F1_R25_DUMP.
    if (draws_rendered_ - r25_.win_start_rendered < 6000) return;
    F1SharedFrameState& shared = shared_frame();
    std::string prim_f, prim_a, skips, auxlist;
    for (int i = 0; i < 16; ++i) {
        if (r25_.prim_front[i])
            prim_f += " p" + std::to_string(i) + "=" +
                      std::to_string(r25_.prim_front[i]);
        if (r25_.prim_aux[i])
            prim_a += " p" + std::to_string(i) + "=" +
                      std::to_string(r25_.prim_aux[i]);
    }
    for (const auto& [k, v] : r25_.skip_win)
        skips += " | " + std::to_string(v) + "x " + k;
    for (const auto& [key, aux] : aux_surfaces_)
        auxlist += " key=" + std::to_string(key) +
                   (aux.needs_transition ? "(virgem)" : "");
    log_line("R25_WIN seq=" + std::to_string(shared.sequence) + " swap=" +
             std::to_string(shared.swap_count.load(std::memory_order_acquire)) +
             " rendered=" + std::to_string(draws_rendered_) + " skipped=" +
             std::to_string(draws_skipped_) + " front=" +
             std::to_string(r25_.front) + " aux=" + std::to_string(r25_.aux) +
             " front_fs(tex0/1/2+)=" + std::to_string(r25_.front_fs0) + "/" +
             std::to_string(r25_.front_fs1) + "/" +
             std::to_string(r25_.front_fs2) + " aux_fs=" +
             std::to_string(r25_.aux_fs) + " clear(f/a)=" +
             std::to_string(r25_.clear_front) + "/" +
             std::to_string(r25_.clear_aux) + " idx(f/a)=" +
             std::to_string(r25_.idx_front) + "/" +
             std::to_string(r25_.idx_aux) + " resolve(dest0/dest)=" +
             std::to_string(r25_.resolve_dest0) + "/" +
             std::to_string(r25_.resolve_dest) + " prim_front:" + prim_f +
             " prim_aux:" + prim_a + " aux_surfaces:" + auxlist +
             " skip_win:" + skips);
    const char* dump_from_env = std::getenv("F1_R25_DUMP_FROM");
    const uint64_t dump_from =
        dump_from_env ? std::strtoull(dump_from_env, nullptr, 10) : 90000;
    if (const char* prefix = std::getenv("F1_R25_DUMP");
        prefix && draws_rendered_ >= dump_from &&
        (draws_rendered_ / 6000) % 4 == 0) {
        const std::string base = std::string(prefix) + "." +
                                 std::to_string(draws_rendered_);
        dump_image_ppm(mrt_.color_images[0], mrt_.extent, base + ".front.ppm");
        for (const auto& [key, aux] : aux_surfaces_) {
            if (aux.needs_transition || !aux.mrt.color_images[0]) continue;
            dump_image_ppm(aux.mrt.color_images[0], aux.mrt.extent,
                           base + ".aux" + std::to_string(key) + ".ppm");
        }
    }
    r25_ = R25{};
    r25_.win_start_rendered = draws_rendered_;
    r25_.win_start_skipped = draws_skipped_;
}

void DrawIntegration::log_skip_once(const std::string& key,
                                    const std::string& line) {
    const uint64_t count = ++skip_log_counts_[key];
    // r58: era %600 (PM4_MSAA_1X_FALLBACK 620 device v237); default
    // %60000, F1_DIAG_VERBOSE restaura %600. 1a ocorrencia sempre.
    if (count == 1 ||
        count % (f1log::verbose() ? 600 : 60000) == 0)
        log_line(line + " [ocorrencias=" + std::to_string(count) + "]");
}

// ------------------------------------------------- latch de present (r14D)
bool DrawIntegration::ensure_present_image(std::string& error) {
    if (present_image_ && present_extent_.width == mrt_.extent.width &&
        present_extent_.height == mrt_.extent.height &&
        present_format_ == mrt_.color_format)
        return true;
    // Extent/formato mudou (não esperado após o 1º RT): recria do zero.
    if (present_image_) vkDestroyImage(config_.device, present_image_, nullptr);
    if (present_memory_) vkFreeMemory(config_.device, present_memory_, nullptr);
    present_image_ = VK_NULL_HANDLE;
    present_memory_ = VK_NULL_HANDLE;
    VkImageCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    info.imageType = VK_IMAGE_TYPE_2D;
    info.format = mrt_.color_format;
    info.extent = {mrt_.extent.width, mrt_.extent.height, 1};
    info.mipLevels = 1;
    info.arrayLayers = 1;
    info.samples = VK_SAMPLE_COUNT_1_BIT;
    info.tiling = VK_IMAGE_TILING_OPTIMAL;
    // DST p/ o snapshot, SRC p/ o blit do host, SAMPLED p/ o fallback shader.
    info.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                 VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                 VK_IMAGE_USAGE_SAMPLED_BIT;
    info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    if (vkCreateImage(config_.device, &info, nullptr, &present_image_) !=
        VK_SUCCESS) {
        error = "vkCreateImage(present latched)";
        return false;
    }
    VkMemoryRequirements req{};
    vkGetImageMemoryRequirements(config_.device, present_image_, &req);
    VkPhysicalDeviceMemoryProperties mem_props{};
    vkGetPhysicalDeviceMemoryProperties(config_.physical, &mem_props);
    uint32_t mem_type = UINT32_MAX;
    for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
        if ((req.memoryTypeBits & (1u << i)) &&
            (mem_props.memoryTypes[i].propertyFlags &
             VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT))
            mem_type = i;
    if (mem_type == UINT32_MAX)
        for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
            if (req.memoryTypeBits & (1u << i)) mem_type = i;
    if (mem_type == UINT32_MAX) {
        error = "sem memoria p/ present latched";
        return false;
    }
    VkMemoryAllocateInfo alloc{};
    alloc.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    alloc.allocationSize = req.size;
    alloc.memoryTypeIndex = mem_type;
    if (vkAllocateMemory(config_.device, &alloc, nullptr, &present_memory_) !=
            VK_SUCCESS ||
        vkBindImageMemory(config_.device, present_image_, present_memory_, 0) !=
            VK_SUCCESS) {
        error = "vkAllocateMemory(present latched)";
        return false;
    }
    present_extent_ = mrt_.extent;
    present_format_ = mrt_.color_format;
    present_needs_initial_transition_ = true;
    return true;
}

bool DrawIntegration::latch_frame(const char* reason) {
    // Rodada46: latch redundante (nenhum draw desde o ultimo latch e
    // ja ha frame publicado) copia o mesmo RT de novo. So no caminho
    // async (legado bit-identico p/ A/B); chamadores atuais ja
    // gateiam, o contador prova se acontece.
    const bool async = r46_latch_async_on();
    if (async && r46_latch_skip_redundant_on() &&
        draws_since_latch_ == 0 && ui_draws_since_latch_ == 0 &&
        shared_frame().sequence > 0) {
        ++resolve_timing().latch_skip_redundant_n;
        return true;
    }
    struct LatchTimer {
        int64_t t0 = diag_timing() ? now_ns() : 0;
        ~LatchTimer() {
            if (t0) {
                resolve_timing().latch_ns += uint64_t(now_ns() - t0);
                ++resolve_timing().latch_n;
            }
        }
    } latch_timer;
    auto& rt = resolve_timing();
    const bool timing = diag_timing();
    if (timing) {
        rt.latch_draws_sum += draws_since_latch_;
        rt.latch_pending_sum += pending_resolves_.size();
        for (const auto& slot : async_slots_)
            if (slot.in_flight) ++rt.latch_inflight_sum;
    }
    const bool want_dump = std::getenv("F1_DUMP_LATCH") != nullptr ||
                           std::getenv("F1_DIAG_PINK") != nullptr;
    // Pré-condição: shared.mutex segurado pelo chamador (sink/boundary).
    // Latch copia o RT: draws do batch precisam ter executado.
    // Rodada34: completa o resolve pendente (reusa fence_/sync cmd) e,
    // com defer ligado, submete o batch aberto async em vez de drenar
    // todos os slots — a fence da copia do latch (mesma queue, ordem
    // de submit) e a unica espera, sem drain_async/flush_scratch.
    // Rodada46 async: nem essa espera (anel abaixo) e, por default,
    // nem o complete do resolve (dest nao e lido pelo latch;
    // completion no fetch-hook/next-resolve/evict/dump/shutdown).
    // Com dump/diag ligado completa e espera antes de ler pixels.
    {
        const int64_t t0 = timing ? now_ns() : 0;
        if (async && r46_latch_skip_complete_on() && !want_dump)
            ++rt.latch_skip_complete_n;
        else
            (void)complete_pending_resolve("latch");
        if (t0) rt.latch_complete_ns += uint64_t(now_ns() - t0);
    }
    {
        const int64_t t0 = timing ? now_ns() : 0;
        bool flushed;
        if (defer_resolve_on()) {
            flushed = flush_batch("full-latch"); // r48b diag
            if (flushed) command_buffer_ = sync_command_buffer_;
        } else {
            flushed = flush_batch("latch");
        }
        if (t0) rt.latch_flush_ns += uint64_t(now_ns() - t0);
        if (!flushed) return false;
    }
    std::string error;
    // Destino da copia: legado = present_image_ unico; async = slot
    // do anel com cmd/fence proprios (sync cmd/fence_ ficam livres
    // p/ resolve/dump reusarem sem esperar a copia do latch).
    VkImage publish_image = present_image_;
    VkCommandBuffer latch_cmd = command_buffer_;
    VkFence latch_fence = fence_;
    bool needs_initial = present_needs_initial_transition_;
    LatchSlot* slot = nullptr;
    const int64_t t_record0 = timing ? now_ns() : 0;
    if (async) {
        LatchRing& ring = latch_rings()[this];
        if (ring.device != config_.device ||
            ring.extent.width != mrt_.extent.width ||
            ring.extent.height != mrt_.extent.height ||
            ring.format != mrt_.color_format ||
            ring.count != r46_latch_ring()) {
            // Extent/formato/device mudou (nao esperado apos o 1o
            // RT): drena a queue e recria o anel do zero.
            if (config_.queue) {
                if (config_.queue_mutex) {
                    std::lock_guard queue_lock(*config_.queue_mutex);
                    (void)vkQueueWaitIdle(config_.queue);
                } else {
                    (void)vkQueueWaitIdle(config_.queue);
                }
            }
            for (auto& old : ring.slots) {
                if (old.image)
                    vkDestroyImage(config_.device, old.image, nullptr);
                if (old.memory)
                    vkFreeMemory(config_.device, old.memory, nullptr);
                if (old.fence)
                    vkDestroyFence(config_.device, old.fence, nullptr);
                old = LatchSlot{};
            }
            ring = LatchRing{};
            ring.count = r46_latch_ring();
            ring.extent = mrt_.extent;
            ring.format = mrt_.color_format;
            ring.device = config_.device;
        }
        slot = &ring.slots[ring.cursor];
        ring.cursor = (ring.cursor + 1) % ring.count;
        if (!slot->image) {
            VkImageCreateInfo info{};
            info.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
            info.imageType = VK_IMAGE_TYPE_2D;
            info.format = mrt_.color_format;
            info.extent = {mrt_.extent.width, mrt_.extent.height, 1};
            info.mipLevels = 1;
            info.arrayLayers = 1;
            info.samples = VK_SAMPLE_COUNT_1_BIT;
            info.tiling = VK_IMAGE_TILING_OPTIMAL;
            info.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                         VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                         VK_IMAGE_USAGE_SAMPLED_BIT;
            info.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
            VkMemoryRequirements req{};
            bool ok = vkCreateImage(config_.device, &info, nullptr,
                                    &slot->image) == VK_SUCCESS;
            if (ok) vkGetImageMemoryRequirements(config_.device,
                                                 slot->image, &req);
            uint32_t mem_type = UINT32_MAX;
            if (ok) {
                VkPhysicalDeviceMemoryProperties mem_props{};
                vkGetPhysicalDeviceMemoryProperties(config_.physical,
                                                    &mem_props);
                for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
                    if ((req.memoryTypeBits & (1u << i)) &&
                        (mem_props.memoryTypes[i].propertyFlags &
                         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT))
                        mem_type = i;
                if (mem_type == UINT32_MAX)
                    for (uint32_t i = 0; i < mem_props.memoryTypeCount; ++i)
                        if (req.memoryTypeBits & (1u << i)) mem_type = i;
            }
            VkMemoryAllocateInfo alloc{};
            alloc.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
            alloc.allocationSize = req.size;
            alloc.memoryTypeIndex = mem_type;
            ok = ok && mem_type != UINT32_MAX &&
                 vkAllocateMemory(config_.device, &alloc, nullptr,
                                  &slot->memory) == VK_SUCCESS &&
                 vkBindImageMemory(config_.device, slot->image,
                                   slot->memory, 0) == VK_SUCCESS;
            VkCommandBufferAllocateInfo cmd_alloc{};
            cmd_alloc.sType =
                VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
            cmd_alloc.commandPool = command_pool_;
            cmd_alloc.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
            cmd_alloc.commandBufferCount = 1;
            ok = ok && vkAllocateCommandBuffers(config_.device,
                                                &cmd_alloc,
                                                &slot->cmd) == VK_SUCCESS;
            VkFenceCreateInfo fence_info{};
            fence_info.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
            ok = ok && vkCreateFence(config_.device, &fence_info, nullptr,
                                     &slot->fence) == VK_SUCCESS;
            if (!ok) {
                log_skip_once("latch-async-alloc",
                              "PM4_FRAME_LATCH_GATE alloc anel present "
                              "(present mantem frame anterior)");
                if (slot->image)
                    vkDestroyImage(config_.device, slot->image, nullptr);
                if (slot->memory)
                    vkFreeMemory(config_.device, slot->memory, nullptr);
                if (slot->fence)
                    vkDestroyFence(config_.device, slot->fence, nullptr);
                *slot = LatchSlot{};
                if (t_record0)
                    rt.latch_record_ns += uint64_t(now_ns() - t_record0);
                return false;
            }
            slot->needs_initial = true;
        }
        if (slot->in_flight) {
            // Reuso do slot: unica espera do caminho async, ring-1
            // frames depois do submit (fence normalmente sinalizada).
            const int64_t t_wait0 = timing ? now_ns() : 0;
            const VkResult wait_result = vkWaitForFences(
                config_.device, 1, &slot->fence, VK_TRUE,
                30'000'000'000ull);
            if (t_wait0)
                rt.latch_reuse_wait_ns += uint64_t(now_ns() - t_wait0);
            slot->in_flight = false;
            if (wait_result != VK_SUCCESS) {
                log_skip_once("latch-async-reuse",
                              "PM4_FRAME_LATCH_GATE reuse fence "
                              "VkResult=" +
                                  std::to_string(wait_result));
                if (t_record0)
                    rt.latch_record_ns += uint64_t(now_ns() - t_record0);
                return false;
            }
        }
        publish_image = slot->image;
        latch_cmd = slot->cmd;
        latch_fence = slot->fence;
        needs_initial = slot->needs_initial;
    } else if (!ensure_present_image(error)) {
        log_skip_once("latch-" + error,
                      "PM4_FRAME_LATCH_GATE " + error +
                          " (present mantem frame anterior)");
        if (t_record0)
            rt.latch_record_ns += uint64_t(now_ns() - t_record0);
        return false;
    } else {
        // ensure pode ter criado/recriado a imagem: recaptura.
        publish_image = present_image_;
        needs_initial = present_needs_initial_transition_;
    }
    if (vkResetCommandBuffer(latch_cmd, 0) != VK_SUCCESS) {
        if (t_record0)
            rt.latch_record_ns += uint64_t(now_ns() - t_record0);
        return false;
    }
    VkCommandBufferBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    if (vkBeginCommandBuffer(latch_cmd, &begin) != VK_SUCCESS) {
        if (t_record0)
            rt.latch_record_ns += uint64_t(now_ns() - t_record0);
        return false;
    }
    // present: (UNDEFINED|TRANSFER_SRC) -> TRANSFER_DST -> cópia ->
    // TRANSFER_SRC (layout publicado). RT0 já está em TRANSFER_SRC após
    // cada draw (contrato do renderer) e permanece. Async: a leitura
    // anterior do slot pode ser blit (TRANSFER) ou shader present
    // (FRAGMENT/SHADER_READ) ainda em voo — barreira cobre os dois.
    image_barrier(latch_cmd, publish_image,
                  needs_initial ? VK_IMAGE_LAYOUT_UNDEFINED
                                : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                  needs_initial
                      ? 0
                      : (async ? (VK_ACCESS_TRANSFER_READ_BIT |
                                  VK_ACCESS_SHADER_READ_BIT)
                               : VK_ACCESS_TRANSFER_READ_BIT),
                  VK_ACCESS_TRANSFER_WRITE_BIT,
                  needs_initial
                      ? VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT
                      : (async ? (VK_PIPELINE_STAGE_TRANSFER_BIT |
                                  VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT)
                               : VK_PIPELINE_STAGE_TRANSFER_BIT),
                  VK_PIPELINE_STAGE_TRANSFER_BIT);
    VkImageCopy copy{};
    copy.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    copy.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    copy.extent = {mrt_.extent.width, mrt_.extent.height, 1};
    vkCmdCopyImage(latch_cmd, mrt_.color_images[0],
                   VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, publish_image,
                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
    image_barrier(latch_cmd, publish_image,
                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                  VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                  VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT);
    VkResult result = vkEndCommandBuffer(latch_cmd);
    if (result == VK_SUCCESS) {
        VkSubmitInfo submit{};
        submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submit.commandBufferCount = 1;
        submit.pCommandBuffers = &latch_cmd;
        (void)vkResetFences(config_.device, 1, &latch_fence);
        if (config_.queue_mutex) {
            std::lock_guard queue_lock(*config_.queue_mutex);
            result = vkQueueSubmit(config_.queue, 1, &submit, latch_fence); ++frame_timing().submits_total; // r57b censo
        } else {
            result = vkQueueSubmit(config_.queue, 1, &submit, latch_fence); ++frame_timing().submits_total; // r57b censo
        }
        if (result == VK_SUCCESS && async) {
            // Sem espera: copia ordenada na queue apos os draws do
            // frame e antes dos seguintes; present submetido depois
            // (mutex) le depois da copia. Fence esperada no reuso.
            slot->in_flight = true;
            ++rt.latch_async_n;
        } else if (result == VK_SUCCESS) {
            if (t_record0)
                rt.latch_record_ns += uint64_t(now_ns() - t_record0);
            const int64_t t_wait0 = timing ? now_ns() : 0;
            result = vkWaitForFences(config_.device, 1, &latch_fence,
                                     VK_TRUE, 30'000'000'000ull);
            if (t_wait0) rt.latch_wait_ns += uint64_t(now_ns() - t_wait0);
        }
    }
    if (async && t_record0)
        rt.latch_record_ns += uint64_t(now_ns() - t_record0);
    if (result != VK_SUCCESS) {
        log_skip_once("latch-submit",
                      "PM4_FRAME_LATCH_GATE submit/fence VkResult=" +
                          std::to_string(result));
        return false;
    }
    if (async)
        slot->needs_initial = false;
    else
        present_needs_initial_transition_ = false;
    F1SharedFrameState& shared = shared_frame();
    shared.image = publish_image;
    shared.extent = async ? mrt_.extent : present_extent_;
    shared.format = async ? mrt_.color_format : present_format_;
    if (guest_rect_valid_) {
        shared.guest_x = guest_rect_x0_;
        shared.guest_y = guest_rect_y0_;
        shared.guest_width = uint32_t(guest_rect_x1_ - guest_rect_x0_);
        shared.guest_height = uint32_t(guest_rect_y1_ - guest_rect_y0_);
    } else {
        shared.guest_x = 0;
        shared.guest_y = 0;
        shared.guest_width = 0;
        shared.guest_height = 0;
    }
    ++shared.sequence;
    if (frame_timing_on()) { // r55 FRAME_TIMING a cada 300 latches
        auto& ft = frame_timing();
        const int64_t now = now_ns();
        if (!ft.window_start_ns) {
            ft.window_start_ns = now;
            ft.window_seq = shared.sequence;
            ft.window_rendered = draws_rendered_;
            ft.window_skipped = draws_skipped_;
            ft.window_batches = ft.batches_total;
            ft.window_submits = ft.submits_total;
        } else if (shared.sequence - ft.window_seq >= 300) {
            const uint64_t dseq = shared.sequence - ft.window_seq;
            const double ms_seq =
                double(now - ft.window_start_ns) / 1e6 / double(dseq);
            std::fprintf(stderr,
                "FRAME_TIMING seq=%llu ms_per_seq=%.2f seq_per_s=%.2f "
                "draws_per_seq=%.1f batches_per_seq=%.2f submits_per_seq=%.2f "
                "batch_draws=%.1f skipped_per_seq=%.2f swap=%llu\n",
                (unsigned long long)shared.sequence, ms_seq,
                ms_seq > 0 ? 1000.0 / ms_seq : 0.0,
                double(draws_rendered_ - ft.window_rendered) /
                    double(dseq),
                double(ft.batches_total - ft.window_batches) /
                    double(dseq),
                double(ft.submits_total - ft.window_submits) /
                    double(dseq),
                ft.batches_total > ft.window_batches
                    ? double(ft.batch_draws_total) /
                          double(ft.batches_total)
                    : 0.0,
                double(draws_skipped_ - ft.window_skipped) /
                    double(dseq),
                (unsigned long long)shared.swap_count.load(
                    std::memory_order_acquire));
            ft.window_start_ns = now;
            ft.window_seq = shared.sequence;
            ft.window_rendered = draws_rendered_;
            ft.window_skipped = draws_skipped_;
            ft.window_batches = ft.batches_total;
            ft.window_submits = ft.submits_total;
        }
    }
    draws_since_latch_ = 0;
    ui_draws_since_latch_ = 0;
    // Rodada54e: qualquer latch publicado resolve o candidato
    // diferido (video-quad/boundary/swap publicam o frame completo;
    // ui-resolve e o 2o candidato). Sem isso o pending vazaria p/
    // fase seguinte e suprimiria o 1o latch dela.
    {
        auto& r54e = r54e_states()[this];
        if (r54e.ui_pending) {
            r54e.ui_pending = false;
            if (std::strcmp(reason, "ui-resolve") != 0)
                ++r54e.cleared_by_other_n;
        }
    }
    // r58: era %10 seq (560 linhas device v237); default %300
    // (mesma cadencia do FRAME_TIMING), verbose restaura %10.
    if (shared.sequence == 1 ||
        shared.sequence % (f1log::verbose() ? 10 : 300) == 0 ||
        std::getenv("F1_DIAG_PINK"))
        log_line("PM4_FRAME_LATCHED sequence=" +
                 std::to_string(shared.sequence) + " reason=" + reason +
                 " rendered=" + std::to_string(draws_rendered_) +
                 " swap=" +
                 std::to_string(
                     shared.swap_count.load(std::memory_order_acquire)) +
                 " guest=" + std::to_string(shared.guest_width) + "x" +
                 std::to_string(shared.guest_height) + "@" +
                 std::to_string(shared.guest_x) + "," +
                 std::to_string(shared.guest_y));
    // Rodada20 device: conteudo do latch preto ou present preto?
    // Readback 1/10 latches loga nonzero_px (dump p/ /dev/null).
    // Rodada33 frente C: readback diag (flush+fence+copy 1280x720+
    // scan CPU+alloc por chamada) era incondicional no caminho de
    // producao; a 60 seq/s seriam 6 readbacks/s no worker. Default
    // desligado; F1_DIAG_PINK=1 restaura (rollback/diag pink).
    // Rodada46: dump/diag le pixels na CPU — espera a fence do slot
    // antes (so nesses modos; producao nodump nao espera).
    const int64_t t_dump0 = timing ? now_ns() : 0;
    if (async && want_dump && slot->in_flight) {
        (void)vkWaitForFences(config_.device, 1, &slot->fence, VK_TRUE,
                              30'000'000'000ull);
        slot->in_flight = false;
    }
    static const bool diag_pink = std::getenv("F1_DIAG_PINK") != nullptr;
    if (diag_pink && shared.sequence % 10 == 0)
        dump_image_ppm(publish_image, shared.extent, "/dev/null");
    // Diag VM rodada14: F1_DUMP_LATCH=/path grava cada frame latched
    // (o que o host apresentaria) até F1_DUMP_LATCH_UNTIL (default 300).
    if (const char* dump_path = std::getenv("F1_DUMP_LATCH")) {
        const char* until_env = std::getenv("F1_DUMP_LATCH_UNTIL");
        const uint64_t until =
            until_env ? std::strtoull(until_env, nullptr, 10) : 300;
        if (!until || shared.sequence <= until)
            dump_image_ppm(publish_image, shared.extent,
                           std::string(dump_path) + "." +
                               std::to_string(shared.sequence) + ".ppm");
    }
    if (t_dump0) rt.latch_dump_ns += uint64_t(now_ns() - t_dump0);
    return true;
}

void DrawIntegration::dump_image_ppm(VkImage image, VkExtent2D extent,
                                     const std::string& path) {
    // Pré-condição: shared.mutex segurado, imagem em TRANSFER_SRC.
    (void)complete_pending_resolve("dump");
    (void)flush_batch("dump");
    const VkDeviceSize bytes = VkDeviceSize(extent.width) * extent.height * 4;
    VkBuffer buf = VK_NULL_HANDLE;
    VkDeviceMemory mem = VK_NULL_HANDLE;
    VkBufferCreateInfo bci{};
    bci.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bci.size = bytes;
    bci.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    bool ok = vkCreateBuffer(config_.device, &bci, nullptr, &buf) == VK_SUCCESS;
    VkMemoryRequirements req{};
    if (ok) vkGetBufferMemoryRequirements(config_.device, buf, &req);
    if (ok) {
        VkPhysicalDeviceMemoryProperties mp{};
        vkGetPhysicalDeviceMemoryProperties(config_.physical, &mp);
        bool allocated = false;
        for (uint32_t t = 0; t < mp.memoryTypeCount && !allocated; ++t) {
            if (!(req.memoryTypeBits & (1u << t))) continue;
            if ((mp.memoryTypes[t].propertyFlags &
                 (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                  VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) !=
                (VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                 VK_MEMORY_PROPERTY_HOST_COHERENT_BIT))
                continue;
            VkMemoryAllocateInfo mai{};
            mai.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
            mai.allocationSize = req.size;
            mai.memoryTypeIndex = t;
            if (vkAllocateMemory(config_.device, &mai, nullptr, &mem) ==
                VK_SUCCESS)
                allocated = true;
        }
        ok = allocated &&
             vkBindBufferMemory(config_.device, buf, mem, 0) == VK_SUCCESS;
    }
    if (ok) {
        (void)vkResetCommandBuffer(command_buffer_, 0);
        VkCommandBufferBeginInfo bi{};
        bi.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        bi.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        ok = vkBeginCommandBuffer(command_buffer_, &bi) == VK_SUCCESS;
        VkBufferImageCopy region{};
        region.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        region.imageExtent = {extent.width, extent.height, 1};
        if (ok)
            vkCmdCopyImageToBuffer(command_buffer_, image,
                                   VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, buf,
                                   1, &region);
        ok = ok && vkEndCommandBuffer(command_buffer_) == VK_SUCCESS;
        VkSubmitInfo si{};
        si.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        si.commandBufferCount = 1;
        si.pCommandBuffers = &command_buffer_;
        (void)vkResetFences(config_.device, 1, &fence_);
        VkResult vr = VK_ERROR_UNKNOWN;
        if (ok) {
            if (config_.queue_mutex) {
                std::lock_guard ql(*config_.queue_mutex);
                vr = vkQueueSubmit(config_.queue, 1, &si, fence_); ++frame_timing().submits_total; // r57b censo
            } else {
                vr = vkQueueSubmit(config_.queue, 1, &si, fence_); ++frame_timing().submits_total; // r57b censo
            }
        }
        if (vr == VK_SUCCESS)
            vr = vkWaitForFences(config_.device, 1, &fence_, VK_TRUE,
                                 30'000'000'000ull);
        void* mapped = nullptr;
        if (vr == VK_SUCCESS &&
            vkMapMemory(config_.device, mem, 0, bytes, 0, &mapped) ==
                VK_SUCCESS) {
            if (FILE* f = std::fopen(path.c_str(), "wb")) {
                std::fprintf(f, "P6\n%u %u\n255\n", extent.width,
                             extent.height);
                const uint8_t* px = static_cast<const uint8_t*>(mapped);
                uint64_t nonzero = 0, pink = 0, sr = 0, sg = 0, sb = 0,
                         sa = 0, anz = 0;
                const bool bgra = mrt_.color_format == VK_FORMAT_B8G8R8A8_UNORM;
                for (VkDeviceSize i = 0; i < bytes; i += 4) {
                    const uint8_t r = bgra ? px[i + 2] : px[i];
                    const uint8_t g = px[i + 1];
                    const uint8_t b = bgra ? px[i] : px[i + 2];
                    const uint8_t rgb[3] = {r, g, b};
                    std::fwrite(rgb, 1, 3, f);
                    if (r | g | b) ++nonzero;
                    if (r == 255 && g == 128 && b == 128) ++pink;
                    sr += r; sg += g; sb += b; sa += px[i + 3];
                    anz += px[i + 3] != 0;
                }
                std::fclose(f);
                const uint64_t npix = bytes / 4;
                log_line("PM4_FRAME_DUMP path=" + path + " rendered=" +
                         std::to_string(draws_rendered_) + " nonzero_px=" +
                         std::to_string(nonzero) + "/" +
                         std::to_string(npix) + " pink_px=" +
                         std::to_string(pink) + " mean_rgb=" +
                         std::to_string(npix ? sr / npix : 0) + "," +
                         std::to_string(npix ? sg / npix : 0) + "," +
                         std::to_string(npix ? sb / npix : 0) +
                         " alpha_nz=" + std::to_string(anz) +
                         " alpha_mean=" +
                         std::to_string(npix ? sa / npix : 0));
            }
            vkUnmapMemory(config_.device, mem);
        }
    }
    if (buf) vkDestroyBuffer(config_.device, buf, nullptr);
    if (mem) vkFreeMemory(config_.device, mem, nullptr);
}

// ---------------------------------------------------------------- present
PresentPlan compute_present_plan(const F1SharedFrameState& shared,
                                 VkExtent2D dst_extent, VkFormat dst_format,
                                 bool dst_transfer_dst_supported) {
    PresentPlan plan;
    // rodada15: sempre shader. O blit copia o alpha do RT guest e o
    // composite PRE_MULTIPLIED do Android compoe RGB*alpha sobre preto:
    // loading muito escuro no aparelho (dump VM ignora alpha e sai
    // claro). O shader amostra com swizzle A=ONE (alpha opaco).
    (void)dst_transfer_dst_supported;
    (void)dst_format;
    plan.use_shader = true;
    // Recorte guest clampado ao RT; sem guest_rect, RT inteiro.
    int32_t x0 = 0, y0 = 0;
    uint32_t w = shared.extent.width, h = shared.extent.height;
    if (shared.guest_width && shared.guest_height) {
        x0 = std::clamp(shared.guest_x, 0, int32_t(shared.extent.width));
        y0 = std::clamp(shared.guest_y, 0, int32_t(shared.extent.height));
        w = std::min(shared.guest_width, shared.extent.width - uint32_t(x0));
        h = std::min(shared.guest_height, shared.extent.height - uint32_t(y0));
    }
    if (w == 0 || h == 0) { w = shared.extent.width; h = shared.extent.height; x0 = y0 = 0; }
    plan.src_rect = {{x0, y0}, {w, h}};
    // Letterbox: maior retângulo com aspect do guest dentro do destino.
    const double scale = std::min(double(dst_extent.width) / w,
                                  double(dst_extent.height) / h);
    const uint32_t dst_w =
        std::max(1u, uint32_t(std::lround(w * scale)));
    const uint32_t dst_h =
        std::max(1u, uint32_t(std::lround(h * scale)));
    plan.dst_rect = {{int32_t((dst_extent.width - dst_w) / 2),
                      int32_t((dst_extent.height - dst_h) / 2)},
                     {std::min(dst_w, dst_extent.width),
                      std::min(dst_h, dst_extent.height)}};
    return plan;
}

void record_present_blit(VkCommandBuffer cmd, const F1SharedFrameState& shared,
                         const PresentPlan& plan, VkImage dst_image,
                         VkExtent2D dst_extent, bool present_layout) {
    image_barrier(cmd, dst_image, VK_IMAGE_LAYOUT_UNDEFINED,
                  VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0,
                  VK_ACCESS_TRANSFER_WRITE_BIT,
                  VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT);
    // Barras do letterbox pretas (clear exige TRANSFER_DST, garantido pelo
    // plano quando este caminho é escolhido).
    VkClearColorValue black{{0.0f, 0.0f, 0.0f, 1.0f}};
    VkImageSubresourceRange range{VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    vkCmdClearColorImage(cmd, dst_image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                         &black, 1, &range);
    VkImageBlit blit{};
    blit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    blit.srcOffsets[0] = {plan.src_rect.offset.x, plan.src_rect.offset.y, 0};
    blit.srcOffsets[1] = {plan.src_rect.offset.x +
                              int32_t(plan.src_rect.extent.width),
                          plan.src_rect.offset.y +
                              int32_t(plan.src_rect.extent.height), 1};
    blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    blit.dstOffsets[0] = {plan.dst_rect.offset.x, plan.dst_rect.offset.y, 0};
    blit.dstOffsets[1] = {plan.dst_rect.offset.x +
                              int32_t(plan.dst_rect.extent.width),
                          plan.dst_rect.offset.y +
                              int32_t(plan.dst_rect.extent.height), 1};
    (void)dst_extent;
    vkCmdBlitImage(cmd, shared.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                   dst_image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit,
                   VK_FILTER_LINEAR);
    if (present_layout)
        image_barrier(cmd, dst_image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                      VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                      VK_ACCESS_TRANSFER_WRITE_BIT, 0,
                      VK_PIPELINE_STAGE_TRANSFER_BIT,
                      VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT);
}

void record_present_blit(VkCommandBuffer cmd, const F1SharedFrameState& shared,
                         VkImage dst_image, VkExtent2D dst_extent,
                         bool present_layout) {
    PresentPlan plan;
    plan.use_shader = false;
    plan.src_rect = {{0, 0}, shared.extent};
    plan.dst_rect = {{0, 0}, dst_extent};
    record_present_blit(cmd, shared, plan, dst_image, dst_extent,
                        present_layout);
}

// SPIR-V 1.3 mínimo dos shaders de present, montado à mão (sem glslang em
// runtime). VS: fullscreen triangle via gl_VertexIndex, uv = offset +
// uv_triangulo * scale (push constants). FS: amostra o host RT.
namespace {
struct SpirvBuilder {
    std::vector<uint32_t> caps, ext, memory, entry, modes, decorations, types,
        function;
    uint32_t next_id = 1;
    uint32_t id() { return next_id++; }
    static void put(std::vector<uint32_t>& dst, uint16_t opcode,
                    std::initializer_list<uint32_t> ops) {
        dst.push_back((uint32_t(ops.size() + 1) << 16) | opcode);
        dst.insert(dst.end(), ops.begin(), ops.end());
    }
    static void put_string(std::vector<uint32_t>& dst, const char* text) {
        uint32_t cur = 0;
        int shift = 0;
        for (const char* p = text;; ++p) {
            cur |= uint32_t(uint8_t(*p)) << shift;
            shift += 8;
            if (shift == 32 || *p == 0) {
                dst.push_back(cur);
                cur = 0;
                shift = 0;
                if (*p == 0) break;
            }
        }
    }
    std::vector<uint32_t> assemble() {
        std::vector<uint32_t> out = {0x07230203u, 0x00010300u, 0, next_id, 0};
        for (const auto* section :
             {&caps, &ext, &memory, &entry, &modes, &decorations, &types,
              &function})
            out.insert(out.end(), section->begin(), section->end());
        return out;
    }
};
uint32_t fbits(float f) {
    uint32_t v;
    std::memcpy(&v, &f, 4);
    return v;
}
// Opcodes usados abaixo.
constexpr uint16_t kOpExtInstImport = 11, kOpMemoryModel = 14,
                   kOpEntryPoint = 15, kOpExecutionMode = 16,
                   kOpCapability = 17, kOpTypeVoid = 19, kOpTypeBool = 20,
                   kOpTypeInt = 21, kOpTypeFloat = 22, kOpTypeVector = 23,
                   kOpTypeImage = 25, kOpTypeSampledImage = 27,
                   kOpTypePointer = 32, kOpTypeFunction = 33,
                   kOpTypeStruct = 30, kOpConstant = 43,
                   kOpConstantComposite = 44, kOpFunction = 54,
                   kOpFunctionEnd = 56, kOpVariable = 59, kOpLoad = 61,
                   kOpStore = 62, kOpAccessChain = 65, kOpDecorate = 71,
                   kOpMemberDecorate = 72,
                   kOpCompositeConstruct = 80,
                   kOpImageSampleImplicitLod = 87, kOpConvertSToF = 111,
                   kOpFNegate = 127, kOpFAdd = 129, kOpFMul = 133,
                   kOpBitwiseAnd = 199, kOpShiftLeftLogical = 196,
                   kOpLabel = 248, kOpReturn = 253;
std::vector<uint32_t> build_present_vertex_spirv() {
    SpirvBuilder b;
    SpirvBuilder::put(b.caps, kOpCapability, {1});  // Shader
    const uint32_t glsl = b.id();
    {
        std::vector<uint32_t> ops;
        ops.push_back((5u << 16) | kOpExtInstImport);
        ops.push_back(glsl);
        SpirvBuilder::put_string(ops, "GLSL.std.450");
        ops[0] = (uint32_t(ops.size()) << 16) | kOpExtInstImport;
        b.ext.insert(b.ext.end(), ops.begin(), ops.end());
    }
    SpirvBuilder::put(b.memory, kOpMemoryModel, {0, 1});
    auto& t = b.types;
    const uint32_t t_void = b.id();
    SpirvBuilder::put(t, kOpTypeVoid, {t_void});
    const uint32_t t_bool = b.id();
    SpirvBuilder::put(t, kOpTypeBool, {t_bool});
    (void)t_bool;
    const uint32_t t_float = b.id();
    SpirvBuilder::put(t, kOpTypeFloat, {t_float, 32});
    const uint32_t t_int = b.id();
    SpirvBuilder::put(t, kOpTypeInt, {t_int, 32, 1});
    const uint32_t t_vec2 = b.id();
    SpirvBuilder::put(t, kOpTypeVector, {t_vec2, t_float, 2});
    const uint32_t t_vec4 = b.id();
    SpirvBuilder::put(t, kOpTypeVector, {t_vec4, t_float, 4});
    const uint32_t t_ptr_in_int = b.id();
    SpirvBuilder::put(t, kOpTypePointer, {t_ptr_in_int, 1, t_int});
    const uint32_t t_ptr_out_vec4 = b.id();
    SpirvBuilder::put(t, kOpTypePointer, {t_ptr_out_vec4, 3, t_vec4});
    const uint32_t t_ptr_out_vec2 = b.id();
    SpirvBuilder::put(t, kOpTypePointer, {t_ptr_out_vec2, 3, t_vec2});
    // Push constants: struct { vec2 uv_offset; vec2 uv_scale; }
    const uint32_t t_push = b.id();
    SpirvBuilder::put(t, kOpTypeStruct, {t_push, t_vec2, t_vec2});
    SpirvBuilder::put(b.decorations, kOpDecorate, {t_push, 2});  // Block
    SpirvBuilder::put(b.decorations, kOpMemberDecorate, {t_push, 0, 35, 0});
    SpirvBuilder::put(b.decorations, kOpMemberDecorate, {t_push, 1, 35, 8});
    const uint32_t t_ptr_push_struct = b.id();
    SpirvBuilder::put(t, kOpTypePointer, {t_ptr_push_struct, 9, t_push});
    const uint32_t t_ptr_push_vec2 = b.id();
    SpirvBuilder::put(t, kOpTypePointer, {t_ptr_push_vec2, 9, t_vec2});
    auto iconst = [&](int32_t v) {
        const uint32_t c = b.id();
        SpirvBuilder::put(t, kOpConstant, {t_int, c, uint32_t(v)});
        return c;
    };
    auto fconst = [&](float v) {
        const uint32_t c = b.id();
        SpirvBuilder::put(t, kOpConstant, {t_float, c, fbits(v)});
        return c;
    };
    const uint32_t c_int_0 = iconst(0), c_int_1 = iconst(1), c_int_2 = iconst(2);
    const uint32_t c_f_0 = fconst(0.0f), c_f_1 = fconst(1.0f), c_f_2 = fconst(2.0f);
    const uint32_t c_vec2_1 = b.id();
    SpirvBuilder::put(t, kOpConstantComposite, {t_vec2, c_vec2_1, c_f_1, c_f_1});
    const uint32_t c_vec2_2 = b.id();
    SpirvBuilder::put(t, kOpConstantComposite, {t_vec2, c_vec2_2, c_f_2, c_f_2});
    const uint32_t var_vertex_index = b.id();
    SpirvBuilder::put(t, kOpVariable, {t_ptr_in_int, var_vertex_index, 1});
    SpirvBuilder::put(b.decorations, kOpDecorate, {var_vertex_index, 11, 42});
    const uint32_t var_position = b.id();
    SpirvBuilder::put(t, kOpVariable, {t_ptr_out_vec4, var_position, 3});
    SpirvBuilder::put(b.decorations, kOpDecorate, {var_position, 11, 0});
    const uint32_t var_uv = b.id();
    SpirvBuilder::put(t, kOpVariable, {t_ptr_out_vec2, var_uv, 3});
    SpirvBuilder::put(b.decorations, kOpDecorate, {var_uv, 30, 0});
    const uint32_t var_push = b.id();
    SpirvBuilder::put(t, kOpVariable, {t_ptr_push_struct, var_push, 9});
    const uint32_t t_fn = b.id();
    SpirvBuilder::put(t, kOpTypeFunction, {t_fn, t_void});
    const uint32_t main_fn = b.id();
    {
        std::vector<uint32_t> ops;
        ops.push_back(0);
        ops.push_back(0);  // Vertex
        ops.push_back(main_fn);
        SpirvBuilder::put_string(ops, "main");
        ops.push_back(var_vertex_index);
        ops.push_back(var_position);
        ops.push_back(var_uv);
        ops[0] = (uint32_t(ops.size()) << 16) | kOpEntryPoint;
        b.entry.insert(b.entry.end(), ops.begin(), ops.end());
    }
    auto& f = b.function;
    SpirvBuilder::put(f, kOpFunction, {t_void, main_fn, 0, t_fn});
    SpirvBuilder::put(f, kOpLabel, {b.id()});
    const uint32_t idx = b.id();
    SpirvBuilder::put(f, kOpLoad, {t_int, idx, var_vertex_index});
    // uv_tri = vec2((idx << 1) & 2, idx & 2)  -> (0,0) (2,0) (0,2)
    const uint32_t shifted = b.id();
    SpirvBuilder::put(f, kOpShiftLeftLogical, {t_int, shifted, idx, c_int_1});
    const uint32_t x_bits = b.id();
    SpirvBuilder::put(f, kOpBitwiseAnd, {t_int, x_bits, shifted, c_int_2});
    const uint32_t y_bits = b.id();
    SpirvBuilder::put(f, kOpBitwiseAnd, {t_int, y_bits, idx, c_int_2});
    const uint32_t x_f = b.id();
    SpirvBuilder::put(f, kOpConvertSToF, {t_float, x_f, x_bits});
    const uint32_t y_f = b.id();
    SpirvBuilder::put(f, kOpConvertSToF, {t_float, y_f, y_bits});
    const uint32_t uv_tri = b.id();
    SpirvBuilder::put(f, kOpCompositeConstruct, {t_vec2, uv_tri, x_f, y_f});
    // pos_xy = uv_tri * 2 - 1 -> (-1,-1) (3,-1) (-1,3): triângulo que
    // cobre o viewport inteiro (letterbox via viewport/scissor dinâmicos).
    const uint32_t pos_scaled = b.id();
    SpirvBuilder::put(f, kOpFMul, {t_vec2, pos_scaled, uv_tri, c_vec2_2});
    const uint32_t neg_one = b.id();
    SpirvBuilder::put(f, kOpFNegate, {t_vec2, neg_one, c_vec2_1});
    const uint32_t pos_xy = b.id();
    SpirvBuilder::put(f, kOpFAdd, {t_vec2, pos_xy, pos_scaled, neg_one});
    const uint32_t pos = b.id();
    SpirvBuilder::put(f, kOpCompositeConstruct,
                      {t_vec4, pos, pos_xy, c_f_0, c_f_1});
    SpirvBuilder::put(f, kOpStore, {var_position, pos});
    // uv = uv_offset + uv_tri * uv_scale; uv_tri vale 0..1 dentro do
    // viewport (vértices 0/2 fora dele), então uv_scale = src/rt direto.
    const uint32_t ptr_offset = b.id();
    SpirvBuilder::put(f, kOpAccessChain,
                      {t_ptr_push_vec2, ptr_offset, var_push, c_int_0});
    const uint32_t uv_offset = b.id();
    SpirvBuilder::put(f, kOpLoad, {t_vec2, uv_offset, ptr_offset});
    const uint32_t ptr_scale = b.id();
    SpirvBuilder::put(f, kOpAccessChain,
                      {t_ptr_push_vec2, ptr_scale, var_push, c_int_1});
    const uint32_t uv_scale = b.id();
    SpirvBuilder::put(f, kOpLoad, {t_vec2, uv_scale, ptr_scale});
    const uint32_t uv_scaled = b.id();
    SpirvBuilder::put(f, kOpFMul, {t_vec2, uv_scaled, uv_tri, uv_scale});
    const uint32_t uv = b.id();
    SpirvBuilder::put(f, kOpFAdd, {t_vec2, uv, uv_offset, uv_scaled});
    SpirvBuilder::put(f, kOpStore, {var_uv, uv});
    SpirvBuilder::put(f, kOpReturn, {});
    SpirvBuilder::put(f, kOpFunctionEnd, {});
    return b.assemble();
}
std::vector<uint32_t> build_present_fragment_spirv() {
    SpirvBuilder b;
    SpirvBuilder::put(b.caps, kOpCapability, {1});
    const uint32_t glsl = b.id();
    {
        std::vector<uint32_t> ops;
        ops.push_back(0);
        ops.push_back(glsl);
        SpirvBuilder::put_string(ops, "GLSL.std.450");
        ops[0] = (uint32_t(ops.size()) << 16) | kOpExtInstImport;
        b.ext.insert(b.ext.end(), ops.begin(), ops.end());
    }
    SpirvBuilder::put(b.memory, kOpMemoryModel, {0, 1});
    auto& t = b.types;
    const uint32_t t_void = b.id();
    SpirvBuilder::put(t, kOpTypeVoid, {t_void});
    const uint32_t t_float = b.id();
    SpirvBuilder::put(t, kOpTypeFloat, {t_float, 32});
    const uint32_t t_vec2 = b.id();
    SpirvBuilder::put(t, kOpTypeVector, {t_vec2, t_float, 2});
    const uint32_t t_vec4 = b.id();
    SpirvBuilder::put(t, kOpTypeVector, {t_vec4, t_float, 4});
    const uint32_t t_image = b.id();
    SpirvBuilder::put(t, kOpTypeImage, {t_image, t_float, 1, 0, 0, 0, 1, 0});
    const uint32_t t_sampled = b.id();
    SpirvBuilder::put(t, kOpTypeSampledImage, {t_sampled, t_image});
    const uint32_t t_ptr_uniform_sampled = b.id();
    SpirvBuilder::put(t, kOpTypePointer, {t_ptr_uniform_sampled, 0, t_sampled});
    const uint32_t t_ptr_in_vec2 = b.id();
    SpirvBuilder::put(t, kOpTypePointer, {t_ptr_in_vec2, 1, t_vec2});
    const uint32_t t_ptr_out_vec4 = b.id();
    SpirvBuilder::put(t, kOpTypePointer, {t_ptr_out_vec4, 3, t_vec4});
    const uint32_t var_tex = b.id();
    SpirvBuilder::put(t, kOpVariable, {t_ptr_uniform_sampled, var_tex, 0});
    SpirvBuilder::put(b.decorations, kOpDecorate, {var_tex, 34, 0});
    SpirvBuilder::put(b.decorations, kOpDecorate, {var_tex, 33, 0});
    const uint32_t var_uv = b.id();
    SpirvBuilder::put(t, kOpVariable, {t_ptr_in_vec2, var_uv, 1});
    SpirvBuilder::put(b.decorations, kOpDecorate, {var_uv, 30, 0});
    const uint32_t var_color = b.id();
    SpirvBuilder::put(t, kOpVariable, {t_ptr_out_vec4, var_color, 3});
    SpirvBuilder::put(b.decorations, kOpDecorate, {var_color, 30, 0});
    const uint32_t t_fn = b.id();
    SpirvBuilder::put(t, kOpTypeFunction, {t_fn, t_void});
    const uint32_t main_fn = b.id();
    {
        std::vector<uint32_t> ops;
        ops.push_back(0);
        ops.push_back(4);  // Fragment
        ops.push_back(main_fn);
        SpirvBuilder::put_string(ops, "main");
        ops.push_back(var_uv);
        ops.push_back(var_color);
        ops[0] = (uint32_t(ops.size()) << 16) | kOpEntryPoint;
        b.entry.insert(b.entry.end(), ops.begin(), ops.end());
    }
    SpirvBuilder::put(b.modes, kOpExecutionMode, {main_fn, 7});
    auto& f = b.function;
    SpirvBuilder::put(f, kOpFunction, {t_void, main_fn, 0, t_fn});
    SpirvBuilder::put(f, kOpLabel, {b.id()});
    const uint32_t tex = b.id();
    SpirvBuilder::put(f, kOpLoad, {t_sampled, tex, var_tex});
    const uint32_t uv = b.id();
    SpirvBuilder::put(f, kOpLoad, {t_vec2, uv, var_uv});
    const uint32_t color = b.id();
    SpirvBuilder::put(f, kOpImageSampleImplicitLod, {t_vec4, color, tex, uv});
    SpirvBuilder::put(f, kOpStore, {var_color, color});
    SpirvBuilder::put(f, kOpReturn, {});
    SpirvBuilder::put(f, kOpFunctionEnd, {});
    return b.assemble();
}
}  // namespace

std::span<const uint32_t> present_vertex_spirv() {
    static const std::vector<uint32_t> spirv = build_present_vertex_spirv();
    return spirv;
}
std::span<const uint32_t> present_fragment_spirv() {
    static const std::vector<uint32_t> spirv = build_present_fragment_spirv();
    return spirv;
}

PresentFallback::~PresentFallback() { shutdown(); }

bool PresentFallback::attach(VkPhysicalDevice physical, VkDevice device,
                             std::string& error) {
    if (!physical || !device) {
        error = "PresentFallback: physical/device obrigatorios";
        return false;
    }
    physical_ = physical;
    device_ = device;
    VkDescriptorSetLayoutBinding binding{};
    binding.binding = 0;
    binding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    binding.descriptorCount = 1;
    binding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    VkDescriptorSetLayoutCreateInfo layout_info{};
    layout_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout_info.bindingCount = 1;
    layout_info.pBindings = &binding;
    if (vkCreateDescriptorSetLayout(device_, &layout_info, nullptr,
                                    &set_layout_) != VK_SUCCESS) {
        error = "PresentFallback: vkCreateDescriptorSetLayout falhou";
        return false;
    }
    VkPushConstantRange push{};
    push.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    push.offset = 0;
    push.size = 16;  // vec2 uv_offset + vec2 uv_scale
    VkPipelineLayoutCreateInfo pipeline_layout_info{};
    pipeline_layout_info.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipeline_layout_info.setLayoutCount = 1;
    pipeline_layout_info.pSetLayouts = &set_layout_;
    pipeline_layout_info.pushConstantRangeCount = 1;
    pipeline_layout_info.pPushConstantRanges = &push;
    if (vkCreatePipelineLayout(device_, &pipeline_layout_info, nullptr,
                               &pipeline_layout_) != VK_SUCCESS) {
        error = "PresentFallback: vkCreatePipelineLayout falhou";
        return false;
    }
    auto make_module = [&](std::span<const uint32_t> spirv, VkShaderModule& mod) {
        VkShaderModuleCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        info.codeSize = spirv.size() * 4;
        info.pCode = spirv.data();
        return vkCreateShaderModule(device_, &info, nullptr, &mod) == VK_SUCCESS;
    };
    if (!make_module(present_vertex_spirv(), vertex_module_) ||
        !make_module(present_fragment_spirv(), fragment_module_)) {
        error = "PresentFallback: vkCreateShaderModule falhou";
        return false;
    }
    return true;
}

void PresentFallback::shutdown() {
    if (!device_) return;
    vkDeviceWaitIdle(device_);
    for (auto& [rp, pipeline] : pipelines_) vkDestroyPipeline(device_, pipeline, nullptr);
    pipelines_.clear();
    for (Slot& slot : slots_) {
        if (slot.pool) vkDestroyDescriptorPool(device_, slot.pool, nullptr);
        if (slot.view) vkDestroyImageView(device_, slot.view, nullptr);
        if (slot.sampler) vkDestroySampler(device_, slot.sampler, nullptr);
        slot = Slot{};
    }
    if (vertex_module_) vkDestroyShaderModule(device_, vertex_module_, nullptr);
    if (fragment_module_) vkDestroyShaderModule(device_, fragment_module_, nullptr);
    if (pipeline_layout_) vkDestroyPipelineLayout(device_, pipeline_layout_, nullptr);
    if (set_layout_) vkDestroyDescriptorSetLayout(device_, set_layout_, nullptr);
    vertex_module_ = fragment_module_ = VK_NULL_HANDLE;
    pipeline_layout_ = VK_NULL_HANDLE;
    set_layout_ = VK_NULL_HANDLE;
    device_ = VK_NULL_HANDLE;
    physical_ = VK_NULL_HANDLE;
}

bool PresentFallback::record(VkCommandBuffer cmd, VkRenderPass render_pass,
                             VkFramebuffer framebuffer, VkExtent2D dst_extent,
                             const F1SharedFrameState& shared,
                             const PresentPlan& plan, std::string& error) {
    if (!device_) {
        error = "PresentFallback sem attach";
        return false;
    }
    if (!shared.image || shared.extent.width == 0 || shared.extent.height == 0) {
        error = "PresentFallback: host RT nao publicado";
        return false;
    }
    VkPipeline pipeline = VK_NULL_HANDLE;
    auto pit = pipelines_.find(render_pass);
    if (pit != pipelines_.end()) {
        pipeline = pit->second;
    } else {
        VkPipelineShaderStageCreateInfo stages[2]{};
        stages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
        stages[0].module = vertex_module_;
        stages[0].pName = "main";
        stages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        stages[1].module = fragment_module_;
        stages[1].pName = "main";
        VkPipelineVertexInputStateCreateInfo vi{};
        vi.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        VkPipelineInputAssemblyStateCreateInfo ia{};
        ia.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkPipelineViewportStateCreateInfo vp{};
        vp.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        vp.viewportCount = 1;
        vp.scissorCount = 1;
        VkPipelineRasterizationStateCreateInfo rs{};
        rs.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        rs.polygonMode = VK_POLYGON_MODE_FILL;
        rs.cullMode = VK_CULL_MODE_NONE;
        rs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
        rs.lineWidth = 1.0f;
        VkPipelineMultisampleStateCreateInfo ms{};
        ms.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        ms.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineDepthStencilStateCreateInfo ds{};
        ds.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
        VkPipelineColorBlendAttachmentState blend{};
        blend.colorWriteMask = VK_COLOR_COMPONENT_R_BIT |
                               VK_COLOR_COMPONENT_G_BIT |
                               VK_COLOR_COMPONENT_B_BIT |
                               VK_COLOR_COMPONENT_A_BIT;
        VkPipelineColorBlendStateCreateInfo cb{};
        cb.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        cb.attachmentCount = 1;
        cb.pAttachments = &blend;
        VkDynamicState dyn[2] = {VK_DYNAMIC_STATE_VIEWPORT,
                                 VK_DYNAMIC_STATE_SCISSOR};
        VkPipelineDynamicStateCreateInfo dyn_info{};
        dyn_info.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        dyn_info.dynamicStateCount = 2;
        dyn_info.pDynamicStates = dyn;
        VkGraphicsPipelineCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        info.stageCount = 2;
        info.pStages = stages;
        info.pVertexInputState = &vi;
        info.pInputAssemblyState = &ia;
        info.pViewportState = &vp;
        info.pRasterizationState = &rs;
        info.pMultisampleState = &ms;
        info.pDepthStencilState = &ds;
        info.pColorBlendState = &cb;
        info.pDynamicState = &dyn_info;
        info.layout = pipeline_layout_;
        info.renderPass = render_pass;
        info.subpass = 0;
        if (vkCreateGraphicsPipelines(device_, VK_NULL_HANDLE, 1, &info, nullptr,
                                      &pipeline) != VK_SUCCESS) {
            error = "PresentFallback: vkCreateGraphicsPipelines falhou";
            return false;
        }
        pipelines_[render_pass] = pipeline;
    }
    // Slot do anel: destrói recursos do uso anterior deste slot (submit dele
    // já terminou pelo contrato de no máximo kRingSize pendentes).
    Slot& slot = slots_[next_slot_];
    next_slot_ = (next_slot_ + 1) % kRingSize;
    if (slot.pool) vkDestroyDescriptorPool(device_, slot.pool, nullptr);
    if (slot.view) vkDestroyImageView(device_, slot.view, nullptr);
    if (slot.sampler) vkDestroySampler(device_, slot.sampler, nullptr);
    slot = Slot{};
    VkImageViewCreateInfo view_info{};
    view_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view_info.image = shared.image;
    view_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view_info.format = shared.format;
    // rodada15: alpha do RT guest nao e alpha de janela; forca opaco.
    view_info.components = {VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_G,
                            VK_COMPONENT_SWIZZLE_B, VK_COMPONENT_SWIZZLE_ONE};
    view_info.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    if (vkCreateImageView(device_, &view_info, nullptr, &slot.view) != VK_SUCCESS) {
        error = "PresentFallback: vkCreateImageView falhou";
        return false;
    }
    VkSamplerCreateInfo sampler_info{};
    sampler_info.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sampler_info.magFilter = VK_FILTER_LINEAR;
    sampler_info.minFilter = VK_FILTER_LINEAR;
    sampler_info.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sampler_info.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    sampler_info.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (vkCreateSampler(device_, &sampler_info, nullptr, &slot.sampler) !=
        VK_SUCCESS) {
        error = "PresentFallback: vkCreateSampler falhou";
        return false;
    }
    VkDescriptorPoolSize pool_size{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1};
    VkDescriptorPoolCreateInfo pool_info{};
    pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool_info.maxSets = 1;
    pool_info.poolSizeCount = 1;
    pool_info.pPoolSizes = &pool_size;
    if (vkCreateDescriptorPool(device_, &pool_info, nullptr, &slot.pool) !=
        VK_SUCCESS) {
        error = "PresentFallback: vkCreateDescriptorPool falhou";
        return false;
    }
    VkDescriptorSetAllocateInfo alloc{};
    alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    alloc.descriptorPool = slot.pool;
    alloc.descriptorSetCount = 1;
    alloc.pSetLayouts = &set_layout_;
    if (vkAllocateDescriptorSets(device_, &alloc, &slot.set) != VK_SUCCESS) {
        error = "PresentFallback: vkAllocateDescriptorSets falhou";
        return false;
    }
    VkDescriptorImageInfo image_info{slot.sampler, slot.view,
                                     VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
    VkWriteDescriptorSet write{};
    write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    write.dstSet = slot.set;
    write.dstBinding = 0;
    write.descriptorCount = 1;
    write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    write.pImageInfo = &image_info;
    vkUpdateDescriptorSets(device_, 1, &write, 0, nullptr);

    image_barrier(cmd, shared.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                  VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                  VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_SHADER_READ_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT,
                  VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
    VkClearValue clear{};
    clear.color = {{0.0f, 0.0f, 0.0f, 1.0f}};
    VkRenderPassBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    begin.renderPass = render_pass;
    begin.framebuffer = framebuffer;
    begin.renderArea = {{0, 0}, dst_extent};
    begin.clearValueCount = 1;
    begin.pClearValues = &clear;
    vkCmdBeginRenderPass(cmd, &begin, VK_SUBPASS_CONTENTS_INLINE);
    VkViewport viewport{float(plan.dst_rect.offset.x),
                        float(plan.dst_rect.offset.y),
                        float(plan.dst_rect.extent.width),
                        float(plan.dst_rect.extent.height), 0.0f, 1.0f};
    vkCmdSetViewport(cmd, 0, 1, &viewport);
    vkCmdSetScissor(cmd, 0, 1, &plan.dst_rect);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS,
                            pipeline_layout_, 0, 1, &slot.set, 0, nullptr);
    // uv = offset + uv_tri * scale (uv_tri 0..1 dentro do viewport).
    const float push[4] = {
        float(plan.src_rect.offset.x) / float(shared.extent.width),
        float(plan.src_rect.offset.y) / float(shared.extent.height),
        float(plan.src_rect.extent.width) / float(shared.extent.width),
        float(plan.src_rect.extent.height) / float(shared.extent.height)};
    vkCmdPushConstants(cmd, pipeline_layout_, VK_SHADER_STAGE_VERTEX_BIT, 0,
                       sizeof(push), push);
    vkCmdDraw(cmd, 3, 1, 0, 0);
    vkCmdEndRenderPass(cmd);
    image_barrier(cmd, shared.image, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                  VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                  VK_ACCESS_SHADER_READ_BIT, VK_ACCESS_TRANSFER_READ_BIT,
                  VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT,
                  VK_PIPELINE_STAGE_TRANSFER_BIT);
    return true;
}

}  // namespace f1_integration
