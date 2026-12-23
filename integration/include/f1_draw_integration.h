// Integração PM4 -> DrawBackend -> VulkanDrawRenderer -> host RT -> present.
// Este é o MESMO wiring usado pelo APK (runner diag v193 + host Android) e
// pelo teste de integração host (lavapipe). Nada aqui conhece Android/JNI ou
// memória guest concreta: read_reg/read_guest/log são injetados.
//
// Threading: handle_packet() roda na worker thread do GpuCommandWorker, sob
// o processor_mutex_ (recursivo) do worker. read_reg injetado NÃO pode pegar
// mmio_mutex_ nem relock não-recursivo — no runner ele chama
// XenosGraphicsDevice::read_register_from_pm4_handler (caminho unlocked).
// O sink renderiza síncrono (submit + fence wait) e publica no
// F1SharedFrameState sob o mutex do frame; o host blita sob o mesmo mutex.
//
// Gates fechados nesta frente (2026-12-21): MRT até 4 targets (blend/mask
// por target dos registradores), resolve EDRAM copy (host image + writeback
// guest quando write_guest é injetado), present sem TRANSFER_DST via
// fullscreen triangle amostrando o host RT, escala guest->swapchain com
// letterbox (aspect preservado) nos dois caminhos de present.
#pragma once

#include <vulkan/vulkan.h>

#include <algorithm>
#include <array>
#include <cstring>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <vector>

#include "runner_vulkan_bridge.h"
#include "xenos_draw/vulkan_backend.h"
#include "xenos_draw/xenos_draw.h"
#include "xenos_vk/pm4.h"

namespace f1_integration {

struct DrawIntegrationConfig {
    VkPhysicalDevice physical{VK_NULL_HANDLE};
    VkDevice device{VK_NULL_HANDLE};
    VkQueue queue{VK_NULL_HANDLE};
    uint32_t queue_family{};
    // Mutex da queue compartilhada (host). nullptr = submits só da worker
    // thread (headless), sem contenção externa.
    std::mutex* queue_mutex{};
    // Extent/formato do host RT (swapchain no APK). 0/UNDEFINED = fallback
    // 1280x720 RGBA8 (headless; draw executa, nada é apresentado).
    VkExtent2D rt_extent{};
    VkFormat rt_format{VK_FORMAT_UNDEFINED};
    // Estado compartilhado com o host; nullptr = estado local (headless).
    F1SharedFrameState* shared_frame{};
    xenos_draw::ReadRegister read_reg;
    // Rodada53 frente B: bulk reader opcional (state/fetch/const em
    // 1 chamada por grupo em vez de ~52 read_reg/draw).
    xenos_draw::RegisterBulkReader read_reg_bulk;
    xenos_draw::ReadGuestBytes read_guest;
    // Escrita em memória guest física (resolve EDRAM -> textura guest).
    // Opcional: sem ela o resolve copia p/ host image e loga gate nomeado.
    // Runner v194 injeta (físico->guest rastreado + PROT_WRITE). Deve
    // validar o range inteiro antes de copiar.
    std::function<bool(uint32_t guest_address, std::span<const std::byte> data)>
        write_guest;
    std::function<void(const std::string&)> log;
    // Rodada56 frente B: borrow guest opcional p/ SSBO lazy (1
    // passada guest->mapped). Vazio = staging legado.
    xenos_draw::GuestBorrowReader guest_borrow;
};

class DrawIntegration {
public:
    DrawIntegration() = default;
    ~DrawIntegration();
    DrawIntegration(const DrawIntegration&) = delete;
    DrawIntegration& operator=(const DrawIntegration&) = delete;

    // Não falha o boot por draw: se o renderer não anexar (device <1.1 etc.),
    // registra o erro e os draws são logados+pulados. Retorna false só p/
    // config inválida (sem device/queue/read_reg/read_guest).
    bool attach(DrawIntegrationConfig config, std::string& error);
    // Destrói RT/caches e despublica o frame. Chamar depois do worker parar
    // (nenhum handler em voo) e antes de destruir o VkDevice do owner.
    void shutdown();

    // PacketHandler type-3 p/ XenosGraphicsDevice/GpuCommandWorker.
    // Degradação deliberada nesta fase: draw/shader/opcode não suportado é
    // logado com nome e PULADO (retorna true), em vez de faultar o worker e
    // matar o processo guest. Assim o título avança e o log revela o próximo
    // gate. Nada aqui finge que desenhou: contadores distinguem
    // rendered/skipped e o clear diagnóstico continua até o 1º draw real.
    bool handle_packet(const xenos_vk::PacketView& packet, std::string& error);

    uint64_t draws_rendered() const noexcept { return draws_rendered_; }
    uint64_t draws_skipped() const noexcept { return draws_skipped_; }
    uint64_t packets_skipped() const noexcept { return packets_skipped_; }
    uint64_t frame_boundaries() const noexcept { return frame_boundaries_; }
    uint64_t resolves_done() const noexcept { return resolves_done_; }
    uint64_t resolves_seen() const noexcept { return resolves_seen_; }
    F1SharedFrameState& shared_frame() noexcept {
        return config_.shared_frame ? *config_.shared_frame : local_frame_;
    }
    // Imagem do color target i do host MRT (TRANSFER_SRC após draw) ou
    // VK_NULL_HANDLE. Diagnóstico/teste; dono continua sendo a integração.
    // Flush do batch antes de expor p/ readback (batch rodada21).
    VkImage color_target_image(uint32_t index);
    VkExtent2D rt_extent() const noexcept { return mrt_.extent; }

private:
    bool sink(const xenos_draw::PreparedDraw& draw, std::string& error);
    bool sink_resolve(const xenos_draw::PreparedDraw& draw);
    // Rodada21 frente B: submete o batch aberto (draws gravados num unico
    // command buffer) + espera a fence + destroi os DrawResources +
    // flush_scratch do renderer. Pontos de flush obrigatorios: batch
    // cheio, latch_frame, sink_resolve, evict de aux, dump/readback,
    // shutdown — tudo que le o RT ou destroi recurso referenciado.
    // Rodada23 frente B: reason="full" submete SEM esperar (ring de
    // F1_ASYNC_BATCHES batches em voo, default 4; =1 legado sincrono)
    // p/ CPU preparar/gravar o proximo batch enquanto a GPU executa —
    // antes cada batch de 32 drenava a GPU (submit_wait 390us/draw
    // lavapipe; no Mali TBDR e roundtrip + GPU ociosa durante o
    // prepare). Qualquer outro reason DRENA: submete o aberto, espera
    // todas as fences em voo, destroi recursos e flush_scratch.
    // Scratch/descriptor pool so resetam no drain (sets/buffers dos
    // batches em voo continuam validos); pool dimensionado p/
    // (depth+1)*batch_target sets.
    bool flush_batch(const char* reason);
    // Rodada34 frente A: resolve diferido 1-deep (F1_R34_DEFER_RESOLVE=0
    // legado sincrono). A copia RT->readback e submetida sem fence wait
    // nem drain_async; completion (fence+stash put+pack/write_guest)
    // roda no proximo resolve/latch/dump/evict/shutdown ou antes de
    // qualquer fetch que sobreponha o dest (hook do ResolveStash).
    struct PendingResolve {
        bool valid{};
        uint32_t dest_address{}, dest_pitch{}, copy_height{};
        uint32_t dest_format{}, source{};
        xenos_draw::Endian dest_endian{xenos_draw::Endian::kNone};
        int32_t dest_x{}, dest_y{};
        uint32_t src_w{}, src_h{};
        uint32_t raw_base{}, raw_pitch{}, raw_info{}, raw_control{};
        bool dest_swap{};
        // Rodada45 frente C (F1_R45_RESOLVE_COALESCE=1): copia gravada
        // no batch aberto (sem flush/submit separado por resolve) p/
        // um readback do anel; completion espera a fence do slot do
        // batch. ring_idx<0 = legado (fence_/resolve_readback_).
        int32_t ring_idx{-1};
        int32_t slot{-1};
        // Rodada48 frente A (lazy-put default ON, =0 rollback): copia submetida p/
        // readback proprio do anel com fence propria; put so na
        // completion sob demanda (fetch/latch/ring cheio). Pendente
        // sobrescrito por resolve novo no mesmo dest/rect e descartado
        // sem fence-wait nem put (censo r48: 84,8% do put_px morto).
        bool lazy{};
        bool in_open_batch{};
        uint64_t submit_seq{};  // seq do batch que contem a copia
    };
    bool defer_resolve_on() const;
    bool coalesce_resolve_on() const;
    bool lazy_put_on() const;  // r48
    void drop_dead_pending(uint32_t dest, int32_t x, int32_t y,
                           uint32_t w, uint32_t h);
    void reap_dropped_ring();
    // Completa TODOS os pendentes, oldest-first (legado = 1).
    bool complete_pending_resolve(const char* reason);
    bool complete_oldest_pending_resolve();
    // Completion oportunista sem espera: so os cuja fence ja sinalizou.
    void try_complete_pending_resolve();
    bool complete_one_pending_resolve(const PendingResolve& pr);
    std::vector<PendingResolve> pending_resolves_;
    bool completing_pending_{};
    // Anel de readbacks do resolve coalescido (cresce por entrada).
    struct ResolveRingEntry {
        VkBuffer buffer{VK_NULL_HANDLE};
        VkDeviceMemory memory{VK_NULL_HANDLE};
        VkDeviceSize size{};
        bool in_use{};
        VkFence fence{VK_NULL_HANDLE};  // r48 lazy: fence da copia
        bool dropped{};  // r48: pendente morto, espera fence p/ reusar
        // r52c: cmd proprio da copia lazy. O legado reusava o
        // sync_command_buffer_ unico e fazia vkResetCommandBuffer
        // nele com a copia anterior ainda pending na queue
        // (invalid usage; lavapipe libera a lista de cmds que a
        // thread de execute ainda percorre = fault 0x68/0x0 em
        // lvp_execute_cmds). Entrada livre => fence sinalizada =>
        // reset do cmd proprio e seguro. Morre com o command_pool_.
        VkCommandBuffer cmd{VK_NULL_HANDLE};
    };
    std::vector<ResolveRingEntry> resolve_ring_;
    uint32_t resolve_ring_cursor_{};
    // r52a zero-copy put: pool de buffers readback adotados pelo
    // stash (owner deleter desmapeia e devolve aqui; alocacao do
    // anel reusa antes de vkAllocateMemory). Shutdown limpa o stash
    // e destroi o pool com o device vivo.
    struct R52AdoptPool {
        VkDevice device{VK_NULL_HANDLE};
        struct Buf {
            VkBuffer buffer{VK_NULL_HANDLE};
            VkDeviceMemory memory{VK_NULL_HANDLE};
            VkDeviceSize size{};
        };
        std::vector<Buf> free_bufs;
        uint64_t adopted = 0, reused = 0, returned = 0, destroyed = 0;
        ~R52AdoptPool() {
            if (!device) return;
            for (auto& b : free_bufs) {
                if (b.buffer) vkDestroyBuffer(device, b.buffer, nullptr);
                if (b.memory) vkFreeMemory(device, b.memory, nullptr);
            }
        }
    };
    std::shared_ptr<R52AdoptPool> r52_pool_;
    bool ensure_async_slots(std::string& error);
    bool wait_async_slot(uint32_t index);
    bool drain_async();
    bool ensure_rt(std::string& error);
    // Rodada14 frente D: snapshot RT0 -> imagem de present + publicação no
    // shared_frame. Pré-condição: segurar shared.mutex, rt_ready_ e RT já
    // transicionado. reason só p/ log (boundary/swap/fallback).
    bool latch_frame(const char* reason);
    bool ensure_present_image(std::string& error);
    // Diag VM: dump PPM de imagem TRANSFER_SRC (F1_DUMP_FRAME/F1_DUMP_LATCH).
    void dump_image_ppm(VkImage image, VkExtent2D extent,
                        const std::string& path);
    void log_line(const std::string& line);
    void log_skip_once(const std::string& key, const std::string& line);

    DrawIntegrationConfig config_{};
    F1SharedFrameState local_frame_{};
    std::unique_ptr<xenos_draw::DrawBackend> backend_;
    // Rodada33 frente B: stash decoded linear por dest+geracao,
    // compartilhado backend (lookup no prepare) x integracao (put_rect
    // no sink_resolve). F1_R32B_STASH=0 legado, 1 stash+pack (default),
    // 2 stash sem pack (experimental, sync preguicoso).
    std::shared_ptr<xenos_draw::ResolveStash> stash_;
    xenos_draw::VulkanDrawRenderer renderer_;
    bool renderer_attached_{};
    xenos_draw::HostMultiRenderTarget mrt_{};
    bool rt_ready_{};
    bool rt_needs_initial_transition_{};
    // Rodada17 frente B: superfícies EDRAM auxiliares (identidade =
    // pitch/fmt/depth_tiles/msaa/base_tiles diferente da front) têm host
    // MRT próprio. Antes TODOS os passes caíam no RT0 front: o clear
    // rosa/oliva 640x360 (pitch=640) e o clear preto 1280x256
    // (fmt=1/depth_tiles=1024/msaa=2) sobrescreviam o loading (logo
    // cortado) e o latch no aparelho publicava o quadrante rosa.
    // mrt_ continua sendo só a superfície front (present/latch/dump).
    struct AuxSurface {
        xenos_draw::HostMultiRenderTarget mrt{};
        bool needs_transition{true};
        bool clear_next{true};
        // Rodada30: valor de depth do proximo clear host. Fronteira de
        // frame usa 1.0 (legado r17); clear pos-resolve de banda usa
        // 0.0 (far no espaco de depth guest reversed-Z: viewport
        // z 1..0, func GE, clear D3D=0).
        float clear_depth{1.0f};
        // Rodada18 frente B: LRU p/ evict quando o cap enche. Identidades
        // EDRAM sao reuso temporal (boot cria pitch 0/80/160...), nao 12
        // superficies simultaneas; sem evict, a 13a identidade (skip
        // dominante 8400+ na r17) era pulada p/ sempre.
        uint64_t last_used{};
    };
    std::map<uint64_t, AuxSurface> aux_surfaces_;
    // Rodada31 integrador: aux evictado cuja imagem ainda e fonte de
    // alias pendente (copia so grava no 1o sample). Destruir na hora
    // = vkCmdCopyImage de imagem destruida. Retem ate nao haver
    // pendente (reap no proximo evict/shutdown).
    std::vector<xenos_draw::HostMultiRenderTarget> retired_aux_;
    // Última superfície desenhada (front ou aux): fonte do resolve.
    xenos_draw::HostMultiRenderTarget* last_mrt_{nullptr};
    bool last_mrt_needs_transition_{true};
    // Rodada27: ultima superficie por pitch+color_base (identidade
    // EDRAM; fmt/msaa sao reinterpretacao dos mesmos tiles no
    // resolve: cena f1/m2 resolve como f0/m2, draw f1 resolve como
    // f0). Valor = chave aux ou UINT64_MAX (front).
    std::map<uint64_t, uint64_t> last_surf_by_pitch_base_;
    // Rodada27: banda predicated tiling do ultimo draw de banda
    // (scissor largura=pitch, altura<=256, window offset -y).
    struct BandInfo {
        uint32_t pitch{};
        uint32_t base{};
        int32_t y{};
        uint32_t h{};
        bool valid{};
    };
    BandInfo last_band_{};
    // Host image do último resolve (destino EDRAM copy), reusada entre
    // resolves de mesmo extent/formato.
    VkImage resolve_image_{VK_NULL_HANDLE};
    VkDeviceMemory resolve_memory_{VK_NULL_HANDLE};
    VkExtent2D resolve_extent_{};
    // Rodada30: readback do writeback cacheado (cresce, nunca encolhe;
    // antes vkCreateBuffer+vkAllocateMemory+free por resolve).
    VkBuffer resolve_readback_{VK_NULL_HANDLE};
    VkDeviceMemory resolve_readback_memory_{VK_NULL_HANDLE};
    VkDeviceSize resolve_readback_size_{};
    // Imagem de present latched (snapshot do RT0 em fronteira de frame);
    // é ela que o host blita, nunca o RT de trabalho com passes parciais.
    VkImage present_image_{VK_NULL_HANDLE};
    VkDeviceMemory present_memory_{VK_NULL_HANDLE};
    VkExtent2D present_extent_{};
    VkFormat present_format_{VK_FORMAT_UNDEFINED};
    bool present_needs_initial_transition_{true};
    uint64_t draws_since_latch_{};
    uint64_t last_latched_swap_{};
    // Rodada18 frente B: conteudo front desde o ultimo clear fullscreen
    // (swap-pre nao publica RT limpo/preto) + ultimo quad de video
    // multi-textura (logo intermediario nao publica durante o video).
    bool front_content_since_clear_{};
    bool video_quad_seen_{};
    uint64_t last_video_quad_rendered_{};
    // Rodada28: draws de UI front (mask7) desde o ultimo latch; o
    // latch do menu e no resolve front apos a UI, nao no composite
    // HDR multi-textura (que nao e quad de video YUV).
    uint64_t ui_draws_since_latch_{};
    VkCommandPool command_pool_{VK_NULL_HANDLE};
    VkCommandBuffer command_buffer_{VK_NULL_HANDLE};
    VkFence fence_{VK_NULL_HANDLE};
    // Rodada21 frente B: batch aberto no command_buffer_ (ver flush_batch).
    bool batch_open_{};
    uint32_t batch_draws_{};
    std::vector<xenos_draw::DrawResources> batch_resources_;
    // Rodada23 frente B: ring async. command_buffer_ aponta p/ o cmd
    // do slot em gravacao (ou o cmd sincrono legado apos drain).
    struct AsyncSlot {
        VkCommandBuffer cmd{VK_NULL_HANDLE};
        VkFence fence{VK_NULL_HANDLE};
        std::vector<xenos_draw::DrawResources> resources;
        bool in_flight{};
        uint64_t submit_seq{};
    };
    std::vector<AsyncSlot> async_slots_;
    uint32_t async_current_{};
    uint64_t async_submit_counter_{};
    VkCommandBuffer sync_command_buffer_{VK_NULL_HANDLE};
    bool clear_next_draw_{true};
    float clear_depth_draw_{1.0f};
    // União dos viewports guest do frame corrente (pixels do RT).
    bool guest_rect_valid_{};
    int32_t guest_rect_x0_{}, guest_rect_y0_{}, guest_rect_x1_{}, guest_rect_y1_{};
    uint64_t draws_rendered_{};
    uint64_t draws_skipped_{};
    uint64_t packets_skipped_{};
    uint64_t frame_boundaries_{};
    uint64_t resolves_done_{};
    uint64_t resolves_seen_{};
    std::map<std::string, uint64_t> skip_log_counts_;
    // Rodada25 discriminador (F1_R25=1, so diag): janela de draws
    // front vs aux / fullscreen / prim / tex / resolve / skip por
    // motivo + dump das aux (F1_R25_DUMP=prefixo). Sem semantica.
    struct R25 {
        uint64_t front{}, aux{}, front_fs0{}, front_fs1{}, front_fs2{},
            aux_fs{}, clear_front{}, clear_aux{}, idx_front{}, idx_aux{},
            resolve_dest0{}, resolve_dest{}, resolve_gate{};
        uint64_t prim_front[16]{}, prim_aux[16]{};
        std::map<std::string, uint64_t> skip_win;
        uint64_t win_start_rendered{}, win_start_skipped{};
    } r25_;
    void r25_maybe_window();
};

// ---------------------------------------------------------------- present
// Escolha do preTransform da swapchain Android (rodada13, bug real no
// Mali-G57: LOADING rotacionado/espremido no centro, VM lavapipe correta).
// Activity landscape num painel natural portrait: currentExtent é o
// tamanho da janela em landscape (ex. 2400x1080) e currentTransform é
// ROTATE_90/270. Declarar preTransform=currentTransform é prometer
// pré-rotação: exige extent identity (1080x2400, w/h trocados) E conteúdo
// já rotacionado — o código fazia só a promessa, com extent landscape e
// conteúdo sem rotação, e o compositor encaixava o buffer deitado/
// comprimido. Sem pré-rotação de verdade, o correto é IDENTITY (se
// suportado): extent=currentExtent, conteúdo landscape, compositor
// rotaciona. Só cai p/ currentTransform se IDENTITY não for suportado
// (aí o chamador loga; conteúdo sai rotacionado, mas é o único válido).
inline VkSurfaceTransformFlagBitsKHR choose_present_pre_transform(
    VkSurfaceTransformFlagsKHR supported_transforms,
    VkSurfaceTransformFlagBitsKHR current_transform) {
    if (supported_transforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR)
        return VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    return current_transform;
}

// Escolha do present mode (r54e + guardrail v238): MAILBOX so faz
// sentido com present-on-latch (present apenas em frame novo). Com
// re-blit legado (present_on_latch=0) MAILBOX nao tem vsync: o loop
// reapresenta o mesmo RT a ~134/s (device v238: presented=8590 p/
// game_total=421, clear=704), saturando GPU/compositor, piscando
// legal/loading e roubando FPS do guest. Legado sem modo explicito
// cai p/ FIFO (re-blit limitado ao vsync, comportamento v234).
// Modo explicito (env) continua respeitado.
inline VkPresentModeKHR choose_present_mode(
    const std::vector<VkPresentModeKHR>& supported,
    const char* env_mode, bool present_on_latch) {
    const VkPresentModeKHR wanted[] = {
        VK_PRESENT_MODE_MAILBOX_KHR,
        VK_PRESENT_MODE_FIFO_RELAXED_KHR,
        VK_PRESENT_MODE_FIFO_KHR};
    for (VkPresentModeKHR candidate : wanted) {
        if (env_mode && std::strcmp(env_mode, "fifo") == 0 &&
            candidate != VK_PRESENT_MODE_FIFO_KHR)
            continue;
        if (env_mode && std::strcmp(env_mode, "fifo_relaxed") == 0 &&
            candidate == VK_PRESENT_MODE_MAILBOX_KHR)
            continue;
        if (!present_on_latch && !env_mode &&
            candidate != VK_PRESENT_MODE_FIFO_KHR)
            continue;
        if (std::find(supported.begin(), supported.end(), candidate) !=
            supported.end())
            return candidate;
    }
    return VK_PRESENT_MODE_FIFO_KHR;
}

// Plano de present: recorte guest dentro do RT + retângulo destino com
// aspect preservado (letterbox) + caminho escolhido por capability.
// use_shader=true quando o destino não suporta TRANSFER_DST ou o formato
// difere do RT (blit exigiria conversão nem sempre suportada; sampling
// converte sempre).
struct PresentPlan {
    bool use_shader{};
    VkRect2D src_rect{};  // região guest dentro do RT
    VkRect2D dst_rect{};  // letterbox dentro do destino
};
PresentPlan compute_present_plan(const F1SharedFrameState& shared,
                                 VkExtent2D dst_extent, VkFormat dst_format,
                                 bool dst_transfer_dst_supported);

// Grava o blit RT->destino (swapchain no host, imagem offscreen no teste)
// com letterbox: limpa o destino (barras pretas) e blita src_rect->dst_rect.
// Pré-condições do chamador: segurar shared.mutex, shared.image != null em
// TRANSFER_SRC, destino com TRANSFER_DST e layout inicial UNDEFINED (ou
// PRESENT_SRC p/ swapchain adquirida — tratado como UNDEFINED, conteúdo
// descartado). Deixa o destino em PRESENT_SRC_KHR se `present_layout`,
// senão em TRANSFER_DST_OPTIMAL; o RT permanece em TRANSFER_SRC.
void record_present_blit(VkCommandBuffer cmd, const F1SharedFrameState& shared,
                         const PresentPlan& plan, VkImage dst_image,
                         VkExtent2D dst_extent, bool present_layout);
// Compat: plano calculado sem letterbox de guest (RT inteiro -> destino
// inteiro), como antes desta frente.
void record_present_blit(VkCommandBuffer cmd, const F1SharedFrameState& shared,
                         VkImage dst_image, VkExtent2D dst_extent,
                         bool present_layout);

// Present sem TRANSFER_DST: fullscreen triangle amostrando o host RT num
// render pass do chamador (swapchain), viewport/scissor = dst_rect do plano
// (letterbox), clear preto das barras pelo loadOp CLEAR do render pass.
// Recursos próprios (pipeline por render pass, anel de descriptor sets);
// record() transiciona o RT TRANSFER_SRC->SHADER_READ e de volta, então o
// contrato de layout publicado não muda. Contrato de uso: no máximo
// kRingSize submits pendentes usando esta instância (host tem 2 frames).
class PresentFallback {
public:
    static constexpr uint32_t kRingSize = 8;
    PresentFallback() = default;
    ~PresentFallback();
    PresentFallback(const PresentFallback&) = delete;
    PresentFallback& operator=(const PresentFallback&) = delete;

    bool attach(VkPhysicalDevice physical, VkDevice device, std::string& error);
    void shutdown();
    // Pré-condições: segurar shared.mutex; shared.image em TRANSFER_SRC;
    // render_pass com 1 color attachment loadOp CLEAR finalLayout
    // PRESENT_SRC_KHR (ou compatível) e framebuffer do destino.
    bool record(VkCommandBuffer cmd, VkRenderPass render_pass,
                VkFramebuffer framebuffer, VkExtent2D dst_extent,
                const F1SharedFrameState& shared, const PresentPlan& plan,
                std::string& error);

private:
    struct Slot {
        VkDescriptorPool pool{VK_NULL_HANDLE};
        VkDescriptorSet set{VK_NULL_HANDLE};
        VkImageView view{VK_NULL_HANDLE};
        VkSampler sampler{VK_NULL_HANDLE};
    };
    VkPhysicalDevice physical_{VK_NULL_HANDLE};
    VkDevice device_{VK_NULL_HANDLE};
    VkDescriptorSetLayout set_layout_{VK_NULL_HANDLE};
    VkPipelineLayout pipeline_layout_{VK_NULL_HANDLE};
    VkShaderModule vertex_module_{VK_NULL_HANDLE};
    VkShaderModule fragment_module_{VK_NULL_HANDLE};
    std::map<VkRenderPass, VkPipeline> pipelines_;
    std::array<Slot, kRingSize> slots_{};
    uint32_t next_slot_{};
};

// SPIR-V 1.3 dos shaders de present (expostos p/ spirv-val no teste).
std::span<const uint32_t> present_vertex_spirv();
std::span<const uint32_t> present_fragment_spirv();

}  // namespace f1_integration
