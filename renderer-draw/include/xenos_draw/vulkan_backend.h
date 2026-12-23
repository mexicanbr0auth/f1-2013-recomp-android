// Backend Vulkan 1.1 do draw Xenos: pipeline + host RT + record de draw.
// Present/swapchain continuam do owner: record_draw grava uploads + render
// pass + draw num command buffer fora de render pass; o owner submete e
// apresenta (serializado por ele), mantendo DrawResources vivos até a fence.
//
// Gates fechados nesta frente (2026-12-21):
//  - alpha test fixo via discard (OpKill) injetado no PS (apply_alpha_test);
//  - rectangle list (prim 8): 4o vertice gerado na CPU (d = b + c - a por
//    atributo, expansao afim correta p/ posicao/UV/cor de quad de UI);
//  - MRT ate 4 color targets (record_draw_mrt + HostMultiRenderTarget),
//    blend/write-mask por target vindos do chamador (registradores
//    RB_BLENDCONTROLn/RB_COLOR_MASK lidos no sink de integracao).
#pragma once

#include <vulkan/vulkan.h>

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "xenos_draw/xenos_draw.h"

namespace xenos_draw {

// Expande primitivas sem equivalente Vulkan (quad/polygon) p/ triângulos
// e devolve a topologia. Índices de entrada já decodificados (ou vazios p/
// auto-index, expandidos a partir de num_indices). Restart multi-prim vira
// 0xFFFFFFFF quando `restart_enabled`.
// Rectangle list (prim 8) NÃO é expandível só por índices (o 4o canto não
// existe no buffer): use expand_rectangle_list, que gera o vértice.
bool expand_primitives(const DrawPacket& packet, const DrawState& state,
                       const std::vector<uint32_t>& indices,
                       std::vector<uint32_t>& out_indices,
                       VkPrimitiveTopology& out_topology, bool& out_restart,
                       std::string& error);

// Rectangle list Xenos: 3 vértices por rect (a = canto, b/c = cantos
// adjacentes); o 4o canto d = b + c - a é gerado por atributo (posição e
// interpoladores afins). Devolve vertex_data expandido (original + 1 vértice
// sintético por rect, no fim) e índices de triângulos (a,b,c)+(b,d,c).
// Índices de entrada já decodificados (ou vazios p/ auto-index). Restart
// multi-prim dentro de rect list é rejeitado com erro nomeado.
bool expand_rectangle_list(const PreparedDraw& draw,
                           std::vector<std::vector<std::array<float, 4>>>& out_vertex_data,
                           std::vector<uint32_t>& out_indices,
                           std::string& error);

// Injeta alpha test fixo no SPIR-V do pixel shader: antes de cada OpReturn,
// carrega oC0 (Location 0), compara alpha com o ref de push constant
// (offset 0, float, fragment) usando `func`
// (CompareFunction Xenos 0..7: never/less/equal/less_equal/greater/
// not_equal/greater_equal/always) e OpKill se o teste falhar. func=always
// devolve o módulo intacto. Requer PS com export oC0; sem ele, erro nomeado.
bool apply_alpha_test_spirv(const std::vector<uint32_t>& spirv, uint32_t func,
                            std::vector<uint32_t>& out, std::string& error);

struct HostRenderTarget {
  VkImage color_image = VK_NULL_HANDLE;
  VkDeviceMemory color_memory = VK_NULL_HANDLE;
  VkImageView color_view = VK_NULL_HANDLE;
  VkImage depth_image = VK_NULL_HANDLE;
  VkDeviceMemory depth_memory = VK_NULL_HANDLE;
  VkImageView depth_view = VK_NULL_HANDLE;
  VkRenderPass render_pass = VK_NULL_HANDLE;
  VkFramebuffer framebuffer = VK_NULL_HANDLE;
  VkExtent2D extent{};
  VkFormat color_format = VK_FORMAT_R8G8B8A8_UNORM;
  VkFormat depth_format = VK_FORMAT_D24_UNORM_S8_UINT;
};

// MRT: até 4 color targets host + depth compartilhado. Imagens criadas uma
// vez; render pass/framebuffer por contagem de attachments (1..4) p/ draw
// single-target não pagar load/store dos targets auxiliares em TBDR.
// Layouts como no HostRenderTarget: cor TRANSFER_SRC, depth attachment,
// loadOp LOAD (clear explícito via record_draw_mrt quando pedido).
struct HostMultiRenderTarget {
  static constexpr uint32_t kMaxColorTargets = 4;
  std::array<VkImage, kMaxColorTargets> color_images{};
  std::array<VkDeviceMemory, kMaxColorTargets> color_memories{};
  std::array<VkImageView, kMaxColorTargets> color_views{};
  VkImage depth_image = VK_NULL_HANDLE;
  VkDeviceMemory depth_memory = VK_NULL_HANDLE;
  VkImageView depth_view = VK_NULL_HANDLE;
  // render_passes[n-1]/framebuffers[n-1] = n color attachments + depth.
  std::array<VkRenderPass, kMaxColorTargets> render_passes{};
  std::array<VkFramebuffer, kMaxColorTargets> framebuffers{};
  VkExtent2D extent{};
  VkFormat color_format = VK_FORMAT_R8G8B8A8_UNORM;
  VkFormat depth_format = VK_FORMAT_D24_UNORM_S8_UINT;
  uint32_t color_target_count = 0;  // imagens criadas (1..4)
};

// Recursos de um draw gravado; destruir só depois da fence do submit.
struct DrawResources {
  // r53a: owners externos retidos ate destroy() pos-fence (buffer
  // adotado fonte de vkCmdCopyBufferToImage direto; soltar antes da
  // fence devolveria o buffer ao pool p/ reuso com copy em voo).
  std::vector<std::shared_ptr<void>> keep_alive;
  std::vector<VkBuffer> buffers;
  std::vector<VkDeviceMemory> memories;
  std::vector<VkImage> images;
  std::vector<VkImageView> image_views;
  std::vector<VkSampler> samplers;
  VkDescriptorPool descriptor_pool = VK_NULL_HANDLE;
  void destroy(VkDevice device);
};

class VulkanDrawRenderer {
 public:
  VulkanDrawRenderer();
  ~VulkanDrawRenderer();
  VulkanDrawRenderer(const VulkanDrawRenderer&) = delete;
  VulkanDrawRenderer& operator=(const VulkanDrawRenderer&) = delete;

  // Device/queue do owner (não-dono). Requer Vulkan 1.1 (SPIR-V 1.3,
  // viewport com altura negativa). Com F1_R56_SHADER_WARMUP=1 o attach
  // roda o warmup abaixo (sincrono, antes do guest; a UI e outro
  // processo no Android, nao trava).
  bool attach(VkPhysicalDevice physical, VkDevice device, std::string& error);

  // Rodada56 warmup/pre-compilacao: cria VkShaderModule p/ todo shader
  // do snapshot do cache persistente de traducao e pre-compila os
  // pipelines conhecidos (specs gravadas em sessoes anteriores em
  // F1_R56_PIPE_SPEC_PATH: VS/PS+estado+layout+formatos, replay com o
  // mesmo pipe_key do record, entao o 1o draw real acerta o cache em
  // memoria e o VkPipelineCache persistente do driver). Progresso via
  // callback (phase=modules|pipelines, done/total) e log R56_WARMUP.
  // Teto de tempo F1_R56_WARMUP_MAX_MS (default 10000; 0=sem teto):
  // estourar para o warmup, o resto compila no 1o uso como legado.
  // Idempotente por attach; sem warmup ON retorna stats zeradas.
  struct ShaderWarmupStats {
    uint64_t modules_total = 0, modules_created = 0;
    uint64_t pipelines_total = 0, pipelines_created = 0,
             pipelines_skipped = 0;
    uint64_t ms = 0;
    bool capped = false;
  };
  using WarmupProgress =
      std::function<void(const char* phase, uint64_t done, uint64_t total)>;
  ShaderWarmupStats warmup_shaders(const WarmupProgress& progress = {});
  // Destrói caches (pipeline/layout/módulos) e desanexa. Chamar antes de
  // destruir o VkDevice do owner.
  void shutdown();

  // Host RT cor+depth (1x, sem MSAA) p/ render offline/readback e p/ o
  // owner copiar/blitar p/ swapchain se preferir não renderizar direto nela.
  // Render pass declara initialLayout=finalLayout (TRANSFER_SRC /
  // DEPTH_STENCIL_ATTACHMENT) p/ draws do mesmo frame acumularem com
  // loadOp LOAD; na primeira utilização o chamador grava barrier
  // UNDEFINED->esses layouts antes do primeiro record_draw.
  bool create_host_rt(uint32_t width, uint32_t height, VkFormat color_format,
                      VkFormat depth_format, HostRenderTarget& out,
                      std::string& error);
  void destroy_host_rt(HostRenderTarget& rt);

  // Host MRT: `color_target_count` imagens (1..4, mesmo extent/formato) +
  // depth + render pass/framebuffer por contagem. Primeira utilização exige
  // barrier UNDEFINED->TRANSFER_SRC (cor) / DEPTH_STENCIL_ATTACHMENT (depth)
  // do chamador, como no host RT simples.
  bool create_host_mrt(uint32_t width, uint32_t height, VkFormat color_format,
                       VkFormat depth_format, uint32_t color_target_count,
                       HostMultiRenderTarget& out, std::string& error);
  void destroy_host_mrt(HostMultiRenderTarget& mrt);

  // Grava o draw: uploads (staging host-visible), barriers, begin render
  // pass (clear ou load), pipeline/descritores/buffers, vkCmdDraw[Indexed],
  // end render pass. `cmd` deve estar fora de render pass.
  // PS exportando oC1..3 aqui é erro nomeado (use record_draw_mrt): pipeline
  // de 1 attachment com saída Location>0 seria inválido.
  bool record_draw(VkCommandBuffer cmd, VkRenderPass render_pass,
                   VkFramebuffer framebuffer, VkExtent2D extent,
                   VkFormat color_format, VkFormat depth_format,
                   const PreparedDraw& draw, bool clear,
                   const std::array<float, 4>& clear_color, float clear_depth,
                   DrawResources& resources, std::string& error);

  // MRT: grava no HostMultiRenderTarget com `attachment_count` color
  // attachments (1..mrt.color_target_count; deve cobrir o maior oC exportado
  // pelo PS). `blends[i]` = blend+write-mask do target i (o chamador lê
  // RB_BLENDCONTROLi/RB_COLOR_MASK; blends[0] pode vir de draw.state.blend).
  // `clear_mask` bit i = limpar target i (só quando `clear`); depth sempre
  // limpo junto. Alpha test/rectangle list valem igual ao record_draw.
  // Rodada21 frente B: batch de draws num unico command buffer. Em batch
  // mode o record NAO reseta scratch/descriptor pool por draw (subaloca
  // em sequencia); o chamador submete N draws, espera a fence e chama
  // flush_scratch() antes de gravar o proximo batch. Fora de batch mode
  // o comportamento e o legado (reset por record, submit+wait por draw).
  void set_batch_mode(bool on);
  // Rodada35: render pass aberto entre draws do mesmo alvo no mesmo
  // cmd (merge; F1_R35_RP_MERGE=0 legado fecha por draw). Chamador
  // fecha antes de vkEndCommandBuffer/submit e antes de gravar
  // transfer/barrier no mesmo cmd fora do record.
  // Rodada43 frente B (F1_R43_RECORD_PIPE=1, default OFF): record_draw_mrt
  // em batch mode enfileira snapshot do PreparedDraw p/ thread de
  // record dedicada (fila limitada, secundarios por segmento);
  // end_open_render_pass e a barreira que drena a fila e executa os
  // secundarios no cmd antes do submit. DrawResources async ficam
  // retidos no renderer por slot (res volta vazio) e sao destruidos
  // em reset_scratch_slot/flush_scratch pos-fence; erro de record
  // async e contado/logado, nao retornado. SSBO lazy e snapshot
  // grande gravam inline apos drenar. Demais metodos sao barreira.
  void end_open_render_pass(VkCommandBuffer cmd);
  // Rodada45 frente C: copia RT (TRANSFER_SRC) -> buffer host gravada
  // NA ORDEM do batch aberto, sem flush/drain do chamador: com o pipe
  // de record ligado vira job FIFO (a thread de record grava a copia
  // no segmento, apos os draws enfileirados); sem pipe grava inline no
  // cmd (fecha RP aberto, barriers TRANSFER<->attachment). O chamador
  // so le o buffer apos a fence do submit deste cmd. E o que permite
  // coalescer o resolve no batch (F1_R45_RESOLVE_COALESCE) em vez de
  // flush+submit separado a cada resolve (~5 draws).
  bool record_resolve_copy(VkCommandBuffer cmd, VkImage src,
                           int32_t src_x, int32_t src_y, uint32_t width,
                           uint32_t height, VkBuffer dst);
  void flush_scratch();
  // Rodada23 frente B (async batches): o chamador pode manter varios
  // batches submetidos sem fence wait; scratch/descriptor pool NAO
  // sao resetados entre eles, entao o pool precisa caber os sets de
  // todos os batches em voo + o em gravacao. Chamar antes do 1o
  // record (ou apos flush_scratch com GPU drenada).
  void set_batch_capacity(uint32_t max_sets_hint);
  // Rodada23 integrador (fix pool/scratch async): scratch+descriptor
  // pool POR SLOT de batch em voo. O chamador seleciona o slot antes
  // de gravar o batch e reseta o slot ao reutiliza-lo apos a fence
  // dele (nunca com batch do slot em voo). Sem isso sets/cursor
  // acumulavam entre drains totais: pool esgotava no Mali
  // (vkAllocateDescriptorSets -1000069000, device v214) e o scratch
  // crescia sem limite (RSS host ~20MB/s pos-video na VM).
  void set_active_scratch_slot(uint32_t slot);
  void reset_scratch_slot(uint32_t slot);
  // Bytes subalocados no scratch desde o ultimo flush_scratch
  // (guarda do chamador p/ drenar antes de crescer sem limite).
  uint64_t scratch_used_bytes() const;
  // Reader guest p/ SSBO lazy (PreparedDraw::ssbo_sources). Sem ele,
  // draw com fonte lazy falha nomeado no record.
  void set_ssbo_reader(ReadGuestBytes reader);
  // Rodada56 frente B: borrow guest opcional p/ SSBO lazy em 1
  // passada (ver GuestBorrowReader). Sem ele, staging legado.
  void set_ssbo_borrow(GuestBorrowReader borrow);
  // Rodada31 frente A: registra destino de resolve como textura host
  // alias. A copia src_rect->imagem alias (w x h, formato do RT) e
  // gravada no record do 1o draw que amostrar host_alias_key==dest,
  // na ordem do batch (sem fence/readback). Re-registro = nova
  // geracao (copia de novo). src em TRANSFER_SRC_OPTIMAL.
  void set_host_alias(uint32_t dest, VkImage src, int32_t src_x,
                      int32_t src_y, uint32_t width, uint32_t height,
                      VkFormat format);
  // Rodada31 integrador: true se algum alias ainda nao copiado tem
  // `src` como fonte. Quem destroi a imagem fonte (evict de aux MRT)
  // tem que reter o MRT ate a copia ser gravada+ drenada, senao o
  // vkCmdCopyImage do 1o sample le imagem destruida (crash seq~288
  // alias ON, guest_tid=1 no lavapipe/Mali).
  bool host_alias_pending_src(VkImage src) const;

  bool record_draw_mrt(VkCommandBuffer cmd, const HostMultiRenderTarget& mrt,
                       uint32_t attachment_count, const PreparedDraw& draw,
                       const std::array<BlendState, 4>& blends, bool clear,
                       uint32_t clear_mask,
                       const std::array<float, 4>& clear_color,
                       float clear_depth, DrawResources& resources,
                       std::string& error);

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
  bool record_draw_impl(VkCommandBuffer cmd, VkRenderPass render_pass,
                        uint64_t rp_signature, VkFramebuffer framebuffer,
                        VkExtent2D extent,
                        uint32_t attachment_count,
                        const std::array<BlendState, 4>& blends,
                        const PreparedDraw& draw, bool clear,
                        uint32_t clear_mask,
                        const std::array<float, 4>& clear_color,
                        float clear_depth, DrawResources& resources,
                        std::string& error);
};

}  // namespace xenos_draw
