// xenos_draw — caminho DRAW_INDX/DRAW_INDX_2 (PM4 0x22/0x36) do renderer
// Xenos->Vulkan do F1 2013 recomp Android. Código próprio deste projeto.
//
// Layouts de registradores, fetch constants e encoding de microcode seguem a
// documentação pública do Xenia (BSD-3-Clause, Copyright (c) Ben Vanik e
// contribuidores — ver LICENSE-THIRD-PARTY.md). Nenhum arquivo do Xenia foi
// copiado; os campos foram reimplementados a partir das definições de
// hardware (xenos.h / registers.h / ucode.h do Xenia como especificação).
//
// Escopo honesto (subconjunto coerente, rejeição explícita do resto):
//  - PM4: SET_CONSTANT(0x2D), SET_CONSTANT2(0x55), SET_SHADER_CONSTANTS(0x56),
//    LOAD_ALU_CONSTANT(0x2F), IM_LOAD(0x27), IM_LOAD_IMMEDIATE(0x2B),
//    DRAW_INDX(0x22), DRAW_INDX_2(0x36). BIN (0x34/0x35) rejeitado.
//  - Shader ucode -> SPIR-V 1.3 (Vulkan 1.1): CF completo (exec/cond_exec
//    bool+predicado/loop/call/return/cond_jmp/alloc/nop/mark_vs_fetch_done)
//    + endereçamento relativo aL/a0; vfetch full/mini; tfetch2D; ALU
//    vetorial+escalar (ver shader.cpp). Memexport, cube/3D/1D tfetch:
//    rejeitados com erro nomeado.
//  - vfetch vira vertex input Vulkan: atributo decodificado na CPU
//    (endian+formato, range-checked) para os vértices referenciados.
//  - tfetch2D: textura 2D linear ou tiled (detile Xenos macro/micro tile)
//    decodificada CPU -> RGBA8, com cadeia de mips (níveis separados e
//    packed mip tail). Formatos: 8/8_A/8_B, 8_8, 1_5_5_5, 5_6_5, 6_5_5,
//    4_4_4_4, 8_8_8_8(_A), 2_10_10_10, 10_11_11, 11_11_10, DXT1/2_3/4_5,
//    DXN, DXT3A, DXT5A, 16/16_16/16_16_16_16, 16/16_16/16_16_16_16_FLOAT,
//    32/32_32/32_32_32/32_32_32_32_FLOAT e aliases *_AS_16_16_16_16.
//    Saída nos canais = componentes de hardware x,y,z,w (x = campo baixo
//    do texel); o swizzle da fetch constant continua aplicado na image
//    view Vulkan. Cube/3D/stacked>1, sign signed/biased, exp_adjust!=0 e
//    num_format inteiro: gate explícito com erro nomeado. Sign gamma é
//    aceito pass-through (host RT UNORM sem encode; ver state.cpp).
//  - Host RT único (cor+depth/stencil), sem MSAA, sem EDRAM/resolve.
//    Present é do owner (interface em vulkan_backend: record_draw grava num
//    command buffer dentro do render pass do chamador).
#pragma once

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace xenos_draw {

// ---------------------------------------------------------------- registradores
// Índices no register file PM4 (mesma numeração do CommandProcessor existente).
namespace reg {
inline constexpr uint32_t kRbSurfaceInfo = 0x2000;
inline constexpr uint32_t kRbColorInfo = 0x2001;      // +1..3 = RT1..3
inline constexpr uint32_t kRbDepthInfo = 0x2002;
// RB_COPY_* (resolve EDRAM, RB_MODECONTROL=6). Rodada26: indices
// corrigidos pela register_table do Xenia — 0x2006..0x2009 sao
// COHER_DEST_BASE_0..3 (guest zera no bloco de estado; era o
// resolve dest=0 sempre das rodadas 12-25).
inline constexpr uint32_t kRbCopyControl = 0x2318;
inline constexpr uint32_t kRbCopyDestBase = 0x2319;
inline constexpr uint32_t kRbCopyDestPitch = 0x231A;
inline constexpr uint32_t kRbCopyDestInfo = 0x231B;
inline constexpr uint32_t kPaScScreenScissorTl = 0x200E;
inline constexpr uint32_t kPaScScreenScissorBr = 0x200F;
inline constexpr uint32_t kPaScWindowOffset = 0x2080;
inline constexpr uint32_t kPaScWindowScissorTl = 0x2081;
inline constexpr uint32_t kPaScWindowScissorBr = 0x2082;
inline constexpr uint32_t kVgtMaxVtxIndx = 0x2100;
inline constexpr uint32_t kVgtMinVtxIndx = 0x2101;
inline constexpr uint32_t kVgtIndxOffset = 0x2102;
inline constexpr uint32_t kVgtMultiPrimIbResetIndx = 0x2103;
inline constexpr uint32_t kRbColorMask = 0x2104;
inline constexpr uint32_t kRbBlendRed = 0x2105;       // +1 G, +2 B, +3 A
inline constexpr uint32_t kRbStencilRefMaskBf = 0x210C;
inline constexpr uint32_t kRbStencilRefMask = 0x210D;
inline constexpr uint32_t kRbAlphaRef = 0x210E;
inline constexpr uint32_t kPaClVportXScale = 0x210F;  // xs,xo,ys,yo,zs,zo
inline constexpr uint32_t kSqProgramCntl = 0x2180;
inline constexpr uint32_t kSqContextMisc = 0x2181;
inline constexpr uint32_t kSqInterpolatorCntl = 0x2182;
inline constexpr uint32_t kVgtDmaBase = 0x21FA;
inline constexpr uint32_t kVgtDmaSize = 0x21FB;
inline constexpr uint32_t kVgtDrawInitiator = 0x21FC;
inline constexpr uint32_t kRbDepthControl = 0x2200;
inline constexpr uint32_t kRbBlendControl0 = 0x2201;  // 1..3 em 0x2209..B
inline constexpr uint32_t kRbBlendControl1 = 0x2209;  // +1..2 = RT2/RT3
inline constexpr uint32_t kRbColorControl = 0x2202;
inline constexpr uint32_t kPaClClipCntl = 0x2204;
inline constexpr uint32_t kPaSuScModeCntl = 0x2205;
inline constexpr uint32_t kPaClVteCntl = 0x2206;
inline constexpr uint32_t kRbModeControl = 0x2208;
inline constexpr uint32_t kVgtOutputPathCntl = 0x2284;
inline constexpr uint32_t kPaScAaConfig = 0x2301;
// Constantes (bases do SET_CONSTANT: ALU/FETCH/BOOL/LOOP).
inline constexpr uint32_t kAluConstantBase = 0x4000;   // 256 vec4 = 1024 dwords
inline constexpr uint32_t kFetchConstantBase = 0x4800; // 32 grupos x 6 dwords
inline constexpr uint32_t kBoolConstantBase = 0x4900;  // 8 dwords (256 bool)
inline constexpr uint32_t kLoopConstantBase = 0x4908;  // 32 dwords
}  // namespace reg

enum class Endian : uint32_t { kNone = 0, k8in16 = 1, k8in32 = 2, k16in32 = 3 };
uint32_t gpu_swap32(uint32_t value, Endian endian) noexcept;
uint16_t gpu_swap16(uint16_t value, Endian endian) noexcept;

// Leitura de memória guest física. Deve validar o range inteiro e devolver
// snapshot estável durante a chamada. Endereços já vêm mascarados p/ físico
// (addr & 0x1FFFFFFF) onde o hardware faz isso; o callback é a última linha.
using ReadGuestBytes =
    std::function<bool(uint32_t guest_address, std::span<std::byte> output)>;

// Rodada56 frente B (record ssbo lazy): borrow opcional da memoria
// guest fisica p/ copia endian em 1 passada (guest -> mapped direto,
// sem staging intermediario). Contrato: borrow valida o range
// INTEIRO (alocacao fisica rastreada + PROT_READ, mesma validacao do
// ReadGuestBytes) e devolve ponteiro + generation da alocacao; o
// chamador copia imediatamente na mesma thread e revalida com
// still_valid(generation) -- mudou (free/realloc concorrente, corrida
// que o snapshot legado tambem tem entre resolve e memcpy) =>
// descarta o resultado e refaz pelo ReadGuestBytes. nullptr =
// fallback legado (fora de range/sem borrow). fn-ptr+ctx sem
// type-erasure, padrao RegisterBulkReader r53.
struct GuestBorrowReader {
  void* ctx = nullptr;
  const uint8_t* (*borrow)(void* ctx, uint32_t guest_address,
                           uint64_t bytes,
                           uint64_t* generation_out) = nullptr;
  bool (*still_valid)(void* ctx, uint64_t generation) = nullptr;
};
using ReadRegister = std::function<uint32_t(uint32_t index)>;

// Rodada53 frente B (state bulk reader ABI): leitura em lote de
// registradores do CP, fn-ptr+ctx sem type-erasure por registrador.
// O backend resolve overlay-first (flat r51) e manda so os misses do
// CP numa chamada; sem bulk injetado cai no loop read_reg legado.
// Contrato identico ao read_reg: chamado na worker thread dentro do
// handler PM4, sem lock novo, indices fora do register file = 0.
struct RegisterBulkReader {
  void* ctx = nullptr;
  void (*read)(void* ctx, std::span<const uint32_t> indices,
               std::span<uint32_t> out) = nullptr;
  explicit operator bool() const noexcept { return read != nullptr; }
};

// ---------------------------------------------------------------- estado de draw
struct Viewport {
  float x = 0, y = 0, width = 0, height = 0;  // height pode ser negativo (flip Y D3D)
  float min_depth = 0, max_depth = 1;
};
struct Scissor { int32_t x = 0, y = 0; uint32_t width = 0, height = 0; };

struct BlendState {
  bool enable = false;
  uint32_t src_color = 1, dst_color = 0, op_color = 0;  // BlendFactor/BlendOp Xenos
  uint32_t src_alpha = 1, dst_alpha = 0, op_alpha = 0;
  uint32_t write_mask = 0xF;
  std::array<float, 4> constant{0, 0, 0, 0};
};
struct DepthStencilState {
  bool depth_test = false, depth_write = false;
  uint32_t depth_func = 7;  // CompareFunction Xenos (7=always)
  bool stencil_test = false, stencil_backface = false;
  uint32_t stencil_func = 7, stencil_fail = 0, stencil_zpass = 0, stencil_zfail = 0;
  uint32_t stencil_func_bf = 7, stencil_fail_bf = 0, stencil_zpass_bf = 0, stencil_zfail_bf = 0;
  uint32_t stencil_ref = 0, stencil_mask = 0xFF, stencil_write_mask = 0xFF;
  uint32_t stencil_ref_bf = 0, stencil_mask_bf = 0xFF, stencil_write_mask_bf = 0xFF;
};
struct RasterState {
  bool cull_front = false, cull_back = false, front_cw = false;
  bool msaa_enable = false;
  bool multi_prim_ib_enable = false;
  bool alpha_test = false;
  uint32_t alpha_func = 7;
  float alpha_ref = 0;
  bool alpha_to_mask = false;
};

struct DrawPacket {
  uint32_t prim_type = 0;        // PrimitiveType Xenos
  uint32_t source_select = 0;    // 0=DMA(indexado) 1=imediato 2=auto-index
  uint32_t major_mode = 0;
  bool index32 = false;
  uint32_t num_indices = 0;
  uint32_t viz_query = 0;        // só DRAW_INDX
  uint32_t index_base = 0;       // VGT_DMA_BASE (DMA)
  uint32_t index_num_words = 0;  // VGT_DMA_SIZE.num_words
  Endian index_endian = Endian::kNone;
};

struct SurfaceState {
  uint32_t pitch_pixels = 0;
  uint32_t msaa_samples_log2 = 0;  // RB_SURFACE_INFO (0=1x,1=2x,2=4x)
  uint32_t color_format = 0;       // ColorRenderTargetFormat
  uint32_t color_base_tiles = 0;
  int32_t color_exp_bias = 0;
  uint32_t depth_format = 0;       // 0=D24S8 1=D24FS8
  uint32_t depth_base_tiles = 0;
  uint32_t edram_mode = 0;         // RB_MODECONTROL low bits
};

// Resolve EDRAM (RB_MODECONTROL edram_mode=6, "copy"): snapshot dos
// RB_COPY_* no momento do DRAW, lido pelo MESMO reader overlay-first do
// estado do draw. Rodada13: o sink lia esses registradores direto do
// register file do CP, mas o guest os escreve via SET_CONSTANT tipo 4
// (base 0x2000), que só existe no overlay do DrawBackend — CP ficava 0 e
// todo resolve era dest=0 (45.600 ocorrências na run longa rodada12),
// sem writeback p/ a textura guest que o passe seguinte amostra.
// Layout de campos (Xenia registers.h como especificação, rodada26):
//  DEST_BASE  = endereço físico byte do destino (máscara 0x1FFFFFFF)
//  DEST_PITCH = dest_pitch[0:14] | dest_height[16:30]
//  DEST_INFO  = dest_endian128[0:3] | array[3] | slice[4:7] |
//               dest_format[7:13] (ColorFormat: 6=8_8_8_8, 14=8_8_8_8_A)
//               | number[13:16] | exp_bias[16:22] | swap[24]
//  CONTROL    = source_select[0:3] (0..3=RT0..3, 4=depth) |
//               sample_select[4:7] | color_clear[8] | depth_clear[9] |
//               copy_command[20:22] (0=raw, 1=convert)
struct ResolveState {
  bool valid = false;  // snapshot preenchido pelo backend
  uint32_t dest_base_raw = 0;
  uint32_t dest_pitch_raw = 0;
  uint32_t dest_info_raw = 0;
  uint32_t control_raw = 0;
  uint32_t source_select = 0;
  uint32_t dest_address = 0;       // dest_base_raw & 0x1FFFFFFF
  uint32_t dest_pitch_pixels = 0;  // 0 = usar largura fonte
  uint32_t copy_height = 0;        // 0 = usar altura fonte
  uint32_t dest_format = 0;  // ColorFormat (6=8_8_8_8)
  Endian dest_endian = Endian::kNone;  // Endian128 0..3 (4/5 = gate)
  uint32_t dest_endian128 = 0;
  uint32_t copy_command = 0;
  uint32_t sample_select = 0;
  bool color_clear_enable = false;
  bool depth_clear_enable = false;
  bool dest_array = false;
  uint32_t dest_slice = 0;
  bool dest_swap = false;
};

struct DrawState {
  Viewport viewport;
  Scissor scissor;
  BlendState blend;
  DepthStencilState depth_stencil;
  RasterState raster;
  SurfaceState surface;
  uint32_t sq_program_cntl = 0;
  uint32_t sq_interpolator_cntl = 0;  // SQ_INTERPOLATOR_CNTL cru
  uint32_t vs_export_count = 0;    // interpoladores exportados (count-1 +1)
  uint32_t vs_export_mode = 0;
  uint32_t ps_export_mode = 0;
  bool param_gen = false;
  // PA_CL_VTE_CNTL vtx_xy_fmt (bit8) / vtx_z_fmt (bit9): oPos já em
  // screen space (bypass do viewport transform no hardware). Evidência
  // rodada11: vte=0x300, pos (0,0)-(640,360), vport xs/xo=640 ys/yo=-360/360.
  // vtx_w0_fmt (bit10, rodada12): oPos.w = 1/w e oPos.xy já dividido
  // (screen space, vértice pré-transformado XYZRHW do sprite D3D):
  // evidência vte=0x400, VS oPos=a0*c0+c1 com c0=(512,128) c1=(640,292)
  // (quad texturizado 512x128 centrado em 1280x720) — sem converter
  // screen->clip o quad era clipado e só sobravam os rects sólidos.
  bool vtx_xy_fmt = false;
  bool vtx_z_fmt = false;
  bool vtx_w0_fmt = false;
  uint32_t vte_cntl = 0;  // PA_CL_VTE_CNTL cru (overlay-first)
  float vport_x_scale = 0, vport_x_offset = 0;
  float vport_y_scale = 0, vport_y_offset = 0;
  // Scissor cru (diag rodada25): window_tl/br, screen_tl/br, offset.
  std::array<uint32_t, 5> scissor_raw{};
  uint32_t indx_offset = 0;        // VGT_INDX_OFFSET (24-bit)
  uint32_t multi_prim_reset_index = 0;
};

// Decodifica o estado relevante ao draw a partir do register file.
// Não rejeita por si só; gates ficam em prepare_draw (com erro nomeado).
DrawState decode_draw_state(const ReadRegister& read_reg);
// Snapshot RB_COPY_* (ver ResolveState). Chamador passa o reader
// overlay-first; ler do CP puro perde escrita SET_CONSTANT tipo 4.
ResolveState decode_resolve_state(const ReadRegister& read_reg);
// Blend+write-mask do target i (0 = rt0 já decodificado). Mesmo motivo:
// RB_BLENDCONTROL1..3/RB_COLOR_MASK podem vir só pelo overlay.
BlendState decode_blend_state(const ReadRegister& read_reg, uint32_t target,
                              const BlendState& rt0);
// Rodada53 frente B: snapshot unico state+resolve+blend MRT+color_info
// (42 registradores) p/ 1 leitura bulk/draw em vez de ~52 read_reg
// std::function. indices()[i] casa com values[i] de
// decode_draw_state_snapshot; unknown_reads>0 = decode pediu reg fora
// da tabela (bug da tabela, valor 0 — censo no backend).
std::span<const uint32_t> draw_state_snapshot_indices();
// Decodifica direto nos campos de saida; retorna unknown_reads.
uint32_t decode_draw_state_snapshot(
    std::span<const uint32_t> values, DrawState& state,
    ResolveState& resolve, std::array<BlendState, 4>& blends,
    std::array<uint32_t, 4>& color_info_raw);
// Parse do payload DRAW_INDX (viz token primeiro) / DRAW_INDX_2 (sem token).
bool parse_draw_packet(uint8_t opcode, std::span<const uint32_t> payload,
                       DrawPacket& out, std::string& error);

// ---------------------------------------------------------------- fetch constants
struct VertexFetchConstant {
  bool valid = false;        // type==3 (kVertex)
  uint32_t type = 0;
  uint32_t address_bytes = 0;  // address(dwords)<<2, físico mascarado
  Endian endian = Endian::kNone;
  uint32_t size_words = 0;     // campo SIZE cru: tamanho em DWORDS (rodada11)
};
struct TextureFetchConstant {
  bool valid = false;        // type==2 (kTexture)
  uint32_t type = 0;
  uint32_t base_address = 0;   // bytes (<<12)
  uint32_t mip_address = 0;
  uint32_t format = 0;         // TextureFormat Xenos
  Endian endian = Endian::kNone;
  bool tiled = false;
  uint32_t pitch_pixels = 0;   // pitch field <<5
  uint32_t dimension = 0;      // DataDimension
  uint32_t width = 0, height = 0, depth_or_stack = 0;  // já +1
  uint32_t swizzle = 0;        // 3 bits/componente
  std::array<uint32_t, 4> sign{0, 0, 0, 0};
  std::array<uint32_t, 3> clamp{0, 0, 0};
  int32_t exp_adjust = 0;
  uint32_t mag_filter = 0, min_filter = 0, mip_filter = 0;
  bool num_format_int = false;
  uint32_t mip_min = 0, mip_max = 0;
  bool packed_mips = false;
  bool stacked = false;        // dword1 bit10 (array 2D; depth_or_stack camadas)
};
// vf index 0..95 (grupo = index/3, slot = index%3, 2 dwords cada)
VertexFetchConstant decode_vertex_fetch_constant(const ReadRegister& read_reg,
                                                 uint32_t vf_index);
// tf index 0..31 (6 dwords)
TextureFetchConstant decode_texture_fetch_constant(const ReadRegister& read_reg,
                                                   uint32_t tf_index);
// Rodada53 frente B: mesmos decodes a partir dos dwords crus ja lidos
// em bulk (vertex 2 dwords, texture 6). Legacy acima delega p/ ca.
VertexFetchConstant decode_vertex_fetch_constant_dwords(uint32_t d0,
                                                        uint32_t d1);
TextureFetchConstant decode_texture_fetch_constant_dwords(
    std::span<const uint32_t, 6> dw);

// ---------------------------------------------------------------- buffers guest
// Índices decodificados (host, 32-bit), com endian aplicado e range-check
// contra index_num_words e num_indices. Restart não é removido aqui.
bool decode_index_buffer(const ReadGuestBytes& read_guest, const DrawPacket& packet,
                         std::vector<uint32_t>& out_indices, std::string& error);

// Um vfetch do shader já resolvido contra a fetch constant.
struct VertexAttributeFetch {
  uint32_t vf_index = 0;
  uint32_t format = 0;       // VertexFormat Xenos
  int32_t exp_adjust = 0;
  bool is_signed = false;
  bool is_normalized = true;
  uint32_t stride_dwords = 0;
  int32_t offset_dwords = 0;
  uint32_t dest_swizzle = 0; // aplicado no shader (não aqui)
};
// Decodifica `vertex_count` vértices (0..vertex_count-1) de um atributo para
// float4 por vértice. Range-check total contra a fetch constant e o guest.
bool decode_vertex_attribute(const ReadGuestBytes& read_guest,
                             const VertexFetchConstant& constant,
                             const VertexAttributeFetch& fetch,
                             uint32_t vertex_count,
                             std::vector<std::array<float, 4>>& out,
                             std::string& error);
// Bytes por vértice do formato (0 = formato não suportado neste subconjunto).
uint32_t vertex_format_bytes(uint32_t format) noexcept;

// ---------------------------------------------------------------- textura ->RGBA8
// Decodifica um bloco BC1 (8B) / BC2 / BC3 (16B) p/ 16 pixels RGBA8 (row-major).
void decode_bc_block(uint32_t format /*18=DXT1,19=DXT2_3,20=DXT4_5*/,
                     const uint8_t* block, uint8_t* rgba_out_64b) noexcept;
// Bytes por elemento (texel, ou bloco 4x4 nos comprimidos) do formato
// suportado; 0 = formato fora do subconjunto (gate).
uint32_t texture_format_block_bytes(uint32_t format) noexcept;
// Offset em bytes de um elemento (bloco) em textura 2D tiled Xenos.
// x/y/pitch em blocos (pitch alinhado a 32 internamente, como o hardware).
uint32_t xenos_tiled_offset_2d(uint32_t x_blocks, uint32_t y_blocks,
                               uint32_t pitch_blocks,
                               uint32_t bytes_per_block) noexcept;

struct TextureLevelRgba8 {
  uint32_t level = 0;
  uint32_t width = 0, height = 0;
  std::vector<uint8_t> rgba;  // width*height*4, canais = componentes x,y,z,w
  // r52a zero-copy put: nivel adotado de buffer externo (readback Vk
  // mapeado do anel de resolve) sem memcpy p/ rgba. ext_owner mantem
  // o buffer vivo (deleter desmapeia/devolve ao pool); rgba fica
  // vazio. Consumidor DEVE usar data()/size(), nao rgba direto.
  const uint8_t* ext_data = nullptr;
  size_t ext_size = 0;
  std::shared_ptr<void> ext_owner;
  // r53a GPU copy direto: VkBuffer (handle como inteiro p/ nao
  // incluir Vulkan aqui) + offset do mesmo buffer adotado, quando
  // criado com TRANSFER_SRC. 0 = sem copy direto (staging CPU).
  // Consumidor Vulkan retem ext_owner ate a fence do batch que
  // gravou o vkCmdCopyBufferToImage (DrawResources::keep_alive).
  uint64_t ext_vk_buffer = 0;
  uint64_t ext_vk_offset = 0;
  const uint8_t* data() const { return ext_data ? ext_data : rgba.data(); }
  size_t size() const { return ext_data ? ext_size : rgba.size(); }
  bool empty() const { return size() == 0; }
};
struct DecodedTextureRgba8 {
  // Níveis presentes em memória guest, em ordem crescente de level.
  // Normalmente 0..mip_max (clampado ao tamanho); sem base separada pode
  // começar em 1 (ou em 0 dentro do packed tail, se base<=16 texels).
  std::vector<TextureLevelRgba8> levels;
  uint32_t packed_level = 0xFFFFFFFFu;  // 1º nível no packed tail, ou ~0u
};

// ---------------------------------------------------------------- stash resolve
// Rodada33 frente B (estrutural seguro, sem alias): stash decoded linear
// por dest+geracao. O resolve continua sincrono (flush+drain+readback,
// invariante que o alias r31a quebrava ao copiar RT->textura no batch sem
// drain: freeze/crash). Do readback sai, alem do pack tiled p/ guest, uma
// copia linear em ordem decodificada (bytes do elemento pre-endian, igual
// a saida de decode_texture_mips_rgba8 p/ fmt 6/14/50). Fetch estrito
// (base==dest, dims==pitch/height, fmt 6/14/50, endian igual, tiled igual
// ao writeback, sem cadeia de mips, sem sign/exp gate) consome o stash e
// pula hash de footprint + decode; o renderer reusa imagem persistente
// por dest e so re-upload quando a geracao muda.
// Modos (F1_R32B_STASH): 0=legado (rollback), 1=stash+pack guest
// (guest byte-identico ao legado; nao elimina o pack, que e 48% dos
// ciclos no profile device v224), 2=stash sem pack (DEFAULT: elimina
// pack/writeback+resize do caminho quente; guest stale ate sync
// preguicoso em fetch mismatch/evict/overlap — censo VM mismatch=0,
// fetch estrito consome o stash; leitura CPU guest do dest veria dado
// velho, risco residual documentado). F1_R31A_ALIAS OFF, precedencia
// se ligado explicitamente.
// Geracao: contador global monotonico, ++ a cada put_rect (banda inclusa).
// Cobertura: intervalos por linha; hit so apos cobertura total 1x (antes
// disso o buffer teria zeros onde o guest tem dado desconhecido). Depois
// de completo, put parcial (banda) mantem equivalencia com o guest.
// Invalidacao: geometria/fmt/endian/swap/tiled mudou no dest -> reset
// (cobertura zera, geracao segue monotonica); resolve em dest sobreposto
// -> entrada apagada (sync antes se dirty); LRU cap entradas/bytes
// (F1_R32B_STASH_ENTRIES=16, F1_R32B_STASH_MB=64) com sync de dirty.
// Threading: prepare (lookup) e sink_resolve (put) rodam sequenciais na
// worker PM4; o record do draw copia o stash p/ staging antes do proximo
// resolve mutar o buffer (resolve flush+drena o batch antes do readback).
class ResolveStash {
 public:
  struct Hit {
    std::shared_ptr<const DecodedTextureRgba8> decoded;
    uint64_t generation = 0;
    // Rodada48 frente A: decoded em ordem do readback (R/B trocado vs
    // ordem decodificada legada); upload deve usar imagem BGRA.
    bool rb_swapped = false;
  };
  struct PutRect {
    uint32_t dest = 0, pitch = 0, height = 0, format = 0;
    Endian endian = Endian::kNone;
    bool swap = false;        // dest_swap efetivo do pack
    bool guest_tiled = true;  // writeback tiled (vs F1_RESOLVE_LINEAR)
    uint32_t x = 0, y = 0, w = 0, h = 0;  // retangulo no destino
    const uint8_t* pixels = nullptr;      // readback host, w*h*4
    bool src_bgra = false;    // ordem dos canais do readback
    bool guest_synced = true; // pack guest deste retangulo vai acontecer
    // r52a: adocao zero-copy (so full-cover x=y=0,w=pitch,h=height):
    // adopt_data == pixels, adopt_owner transfere a posse do buffer
    // mapeado p/ a entrada; sem memcpy. Rollback F1_R52_PUT_ZC=0 no
    // chamador (nao oferece adocao) ou aqui (ignora e copia).
    std::shared_ptr<void> adopt_owner;
    const uint8_t* adopt_data = nullptr;
    size_t adopt_size = 0;
    // r53a: VkBuffer/offset do buffer adotado (0 = staging legado).
    uint64_t adopt_vk_buffer = 0;
    uint64_t adopt_vk_offset = 0;
  };
  struct Stats {
    uint64_t put = 0, put_reject = 0, hit = 0, miss_no_entry = 0,
             miss_incomplete = 0, miss_mismatch = 0, evict = 0,
             invalidate = 0, reset = 0, sync = 0, sync_fail = 0, sync_px = 0;
    // sync por causa: 0 mismatch, 1 fetch overlap, 2 evict/reset/inval.
    uint64_t sync_cause[3]{};
    uint64_t mismatch_reason[10]{};
    // Rodada48 frente A censo put morto: px escritos desde o ultimo
    // consumo (hit/sync/mismatch-decode) por entrada (pending_rects).
    // dead_overwrite = pending sobrescrito por put novo antes de
    // qualquer consumo; dead_drop = pending perdido em evict/
    // invalidate/reset sem sync; consumed_* = pending consumido.
    // Rects pending parciais sobrepostos entre si podem contar 2x no
    // overlap (bandas reais sao disjuntas/identicas; aproximacao
    // declarada). put_full/partial e identity/swap em px.
    uint64_t put_px = 0, put_full_px = 0, put_identity_px = 0,
             dead_overwrite_px = 0, dead_drop_px = 0,
             consumed_hit_px = 0, consumed_sync_px = 0,
             consumed_mismatch_px = 0, dead_put_full = 0,
             pending_overflow = 0;
    // r50a: censo do scan de sync/invalidate (entradas visitadas).
    uint64_t sync_scan_calls = 0, sync_scan_visited = 0;
    // r52a: puts adotados zero-copy + materializacoes (banda parcial
    // ou flip R/B sobre nivel adotado volta p/ rgba com memcpy).
    uint64_t adopt_put = 0, adopt_px = 0, adopt_materialize = 0;
  };
  using WriteGuest =
      std::function<bool(uint32_t, std::span<const std::byte>)>;

  ResolveStash() {
    const char* e = std::getenv("F1_R32B_STASH");
    mode_ = e ? std::atoi(e) : 2;
    if (mode_ < 0) mode_ = 0;
    if (mode_ > 2) mode_ = 2;
    const char* mb = std::getenv("F1_R32B_STASH_MB");
    const long mbv = mb ? std::atol(mb) : 64;
    max_bytes_ = uint64_t(mbv < 4 ? 4 : mbv) << 20;
    const char* en = std::getenv("F1_R32B_STASH_ENTRIES");
    const long env_ = en ? std::atol(en) : 256;
    max_entries_ = size_t(env_ < 1 ? 1 : env_);
  }
  int mode() const { return mode_; }
  void set_mode_for_test(int m) { mode_ = m; }
  void set_writer(WriteGuest w) { writer_ = std::move(w); }
  // Rodada34 frente A: hook de dependencia do resolve diferido da
  // integracao. Chamado no inicio de lookup/sync_*/invalidate_overlap
  // com o range guest acessado; a integracao completa o resolve
  // pendente (fence+put) se sobrepor, antes de qualquer leitura.
  using PendingHook = std::function<void(uint32_t, uint64_t, int)>;
  void set_pending_hook(PendingHook h) { pending_hook_ = std::move(h); }
  const Stats& stats() const { return stats_; }
  size_t entries() const { return map_.size(); }
  uint64_t bytes() const { return bytes_; }
  // r50a: ha entrada dirty (guest stale) p/ sync_overlapping?
  bool has_dirty() const { return dirty_count_ > 0; }
  // r52a: shutdown da integracao (antes de destruir device/pool):
  // sincroniza dirty e solta entradas (owners adotados devolvem os
  // buffers ao pool enquanto o device ainda vive).
  void clear_sync() {
    for (auto& [dest, e] : map_)
      if (e.guest_dirty) (void)sync_entry(e);
    map_.clear();
    bytes_ = 0;
    dirty_count_ = 0;
  }
  static bool r50_stash_fast() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R50_STASH_FAST");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }

  bool put_rect(const PutRect& p) {
    if (mode_ == 0 || !p.dest || !p.pixels || p.w == 0 || p.h == 0 ||
        p.pitch == 0 || p.height == 0 || p.x + p.w > p.pitch ||
        p.y + p.h > p.height || (p.format != 6 && p.format != 14))
      return false;
    const uint64_t need = uint64_t(p.pitch) * p.height * 4 +
                          uint64_t(p.height) * 32;
    if (need > max_bytes_) { ++stats_.put_reject; return false; }
    auto it = map_.find(p.dest);
    if (it != map_.end() &&
        (it->second.pitch != p.pitch || it->second.height != p.height ||
         it->second.format != p.format || it->second.endian != p.endian ||
         it->second.swap != p.swap ||
         it->second.guest_tiled != p.guest_tiled)) {
      if (it->second.guest_dirty) (void)sync_entry(it->second);
      if (it->second.guest_dirty) --dirty_count_;  // r50a sync falhou
      census_drop(it->second);
      bytes_ -= it->second.bytes;
      map_.erase(it);
      ++stats_.reset;
      it = map_.end();
    }
    if (it == map_.end()) {
      if (!make_room(need, p.dest)) { ++stats_.put_reject; return false; }
      Entry e;
      e.dest = p.dest; e.pitch = p.pitch; e.height = p.height;
      e.format = p.format; e.endian = p.endian; e.swap = p.swap;
      e.guest_tiled = p.guest_tiled; e.bytes = need;
      e.decoded = std::make_shared<DecodedTextureRgba8>();
      TextureLevelRgba8 level;
      level.level = 0; level.width = p.pitch; level.height = p.height;
      level.rgba.assign(size_t(p.pitch) * p.height * 4, 0);
      e.decoded->levels.push_back(std::move(level));
      e.rows.assign(p.height, {});
      it = map_.emplace(p.dest, std::move(e)).first;
      bytes_ += need;
      // r50a: teto (so cresce; superestima apos evict = scan maior,
      // nunca menor) p/ janela do sync_overlapping.
      max_extent_ = std::max(max_extent_, extent(it->second));
    }
    Entry& e = it->second;
    // Decoded = [b,g,r,a] sem dest_swap, [r,g,b,a] com swap (ver pack em
    // sink_resolve + decode fmt6). Readback host RGBA/BGRA: identidade
    // (memcpy por linha) ou troca R/B por palavra, sem branch por pixel.
    // Rodada47 frente A (default ON; F1_R47_STASH_FAST=0 = legado p/ A/B
    // mesmo binario): pkt34=12,5s/90s r46, stash_ms=4,1s/6062 puts
    // (672us/put). O legado chamava cover_row por linha mesmo com a
    // entrada ja completa: alocacao de vector + sort por linha/put
    // (720 allocs num put 1280x720) so p/ descobrir added=0. Fast:
    // entrada completa pula cobertura (covered_px ja >= total, banda
    // parcial nao descompleta); incompleta usa merge in-place sem
    // alocacao; troca R/B em SWAR 2px/palavra de 64 bits. Copy e
    // cobertura em passes separados nos dois modos (sem dependencia;
    // rollback nao e byte-identico no escalonamento de cache, so na
    // semantica). Sub-timers copy/cover sob F1_DIAG_TIMING.
    static const bool fast = [] {
      const char* e2 = std::getenv("F1_R47_STASH_FAST");
      return !e2 || std::strcmp(e2, "0") != 0;
    }();
    static const bool diag = std::getenv("F1_DIAG_TIMING") != nullptr;
    // Rodada48 frente A (default ON; F1_R48_STASH_RBFLAG=0 = legado
    // r47 p/ A/B mesmo binario): put sem troca R/B. O copy legado
    // trocava R/B em 78% dos puts (2,45MB/put, banda read+write com
    // SWAR); aqui o decoded guarda os bytes na ordem do readback e
    // marca rb_swapped quando essa ordem difere da decodificada
    // legada. Consumidores compensam sem custo por pixel: upload
    // Vulkan usa imagem BGRA (componente R = byte2) e sync_entry
    // troca byte0/byte2 da palavra. Identity (22%) ja era memcpy.
    static const bool rbflag = [] {
      const char* e2 = std::getenv("F1_R48_STASH_RBFLAG");
      return !e2 || std::strcmp(e2, "0") != 0;
    }();
    const auto t0 = diag ? std::chrono::steady_clock::now()
                         : std::chrono::steady_clock::time_point{};
    const bool identity = (p.src_bgra != p.swap);
    const bool want_rb = rbflag && !identity;
    // r52a zero-copy: adocao so full-cover com buffer >= nivel; os
    // bytes adotados estao na ordem do readback, mesma semantica do
    // memcpy rbflag (want_rb marca a ordem). Sem rbflag a ordem
    // legada exige troca R/B = nao adota (copia com SWAR).
    static const bool put_zc = [] {
      const char* e2 = std::getenv("F1_R52_PUT_ZC");
      return !e2 || std::strcmp(e2, "0") != 0;
    }();
    const bool adopt = put_zc && rbflag && p.adopt_owner &&
                       p.adopt_data == p.pixels && p.x == 0 && p.y == 0 &&
                       p.w == p.pitch && p.h == p.height &&
                       p.adopt_size >= size_t(p.pitch) * p.height * 4;
    auto& level0 = e.decoded->levels[0];
    if (!adopt && level0.ext_data) {
      // Banda parcial/flip sobre nivel adotado: materializa p/ rgba
      // (memcpy 1x) e solta o owner. Full-cover sem adocao tambem
      // cai aqui (sobrescreve tudo: so precisa do buffer, sem copia
      // do conteudo velho).
      const size_t need_bytes = size_t(p.pitch) * p.height * 4;
      const bool full = p.x == 0 && p.y == 0 && p.w == p.pitch &&
                        p.h == p.height;
      level0.rgba.assign(need_bytes, 0);
      if (!full && e.covered_px > 0)
        std::memcpy(level0.rgba.data(), level0.ext_data,
                    std::min(level0.ext_size, need_bytes));
      level0.ext_data = nullptr;
      level0.ext_size = 0;
      level0.ext_vk_buffer = 0;  // r53a
      level0.ext_vk_offset = 0;
      level0.ext_owner.reset();
      ++stats_.adopt_materialize;
    }
    uint8_t* dst_base = level0.rgba.data();
    if (!e.rb_set) {
      e.rb_swapped = want_rb;
      e.rb_set = true;
    } else if (e.rb_swapped != want_rb) {
      // Ordem mudou sem reset (src_bgra novo; swap muda reseta a
      // entrada acima): materializa o buffer existente trocando R/B
      // in-place (zeros nao cobertos seguem zero). Raro/never no
      // caminho quente (formato RT fixo por device). Nivel adotado
      // ja foi materializado acima (adopt=false neste put) ou sera
      // substituido inteiro (adopt=true: conteudo velho descartado,
      // sem flip).
      if (!adopt && e.covered_px > 0) {
        uint8_t* b = dst_base;
        const size_t n = size_t(p.pitch) * p.height;
        for (size_t i = 0; i < n; ++i) std::swap(b[i * 4], b[i * 4 + 2]);
      }
      e.rb_swapped = want_rb;
    }
    // Censo r48: pending sobrescrito antes de consumo = put morto.
    {
      const uint64_t area = uint64_t(p.w) * p.h;
      stats_.put_px += area;
      if (p.x == 0 && p.y == 0 && p.w == p.pitch && p.h == p.height)
        stats_.put_full_px += area;
      if (identity) stats_.put_identity_px += area;
      bool identical_dead = false;
      for (auto pit = e.pending_rects.begin();
           pit != e.pending_rects.end();) {
        const auto& r = *pit;
        const uint32_t ox0 = std::max(r[0], p.x), oy0 = std::max(r[1], p.y);
        const uint32_t ox1 = std::min(r[0] + r[2], p.x + p.w);
        const uint32_t oy1 = std::min(r[1] + r[3], p.y + p.h);
        if (ox1 > ox0 && oy1 > oy0) {
          stats_.dead_overwrite_px += uint64_t(ox1 - ox0) * (oy1 - oy0);
          if (r[0] == p.x && r[1] == p.y && r[2] == p.w && r[3] == p.h) {
            identical_dead = true;
            pit = e.pending_rects.erase(pit);
            continue;
          }
        }
        ++pit;
      }
      if (identical_dead) ++stats_.dead_put_full;
      if (e.pending_rects.size() >= 64) {
        ++stats_.pending_overflow;
        e.pending_rects.clear();  // censo subconta a partir daqui
      }
      e.pending_rects.push_back({p.x, p.y, p.w, p.h});
    }
    if (adopt) {
      // Zero-copy: troca o nivel pelo buffer do readback; rgba velho
      // libera a capacidade (owner anterior, se havia, volta ao pool
      // no reset). Cobertura/censo/dirty seguem o caminho comum.
      level0.rgba.clear();
      level0.rgba.shrink_to_fit();
      level0.ext_data = p.adopt_data;
      level0.ext_size = size_t(p.pitch) * p.height * 4;
      level0.ext_owner = p.adopt_owner;
      level0.ext_vk_buffer = p.adopt_vk_buffer;  // r53a
      level0.ext_vk_offset = p.adopt_vk_offset;
      ++stats_.adopt_put;
      stats_.adopt_px += uint64_t(p.w) * p.h;
    }
    for (uint32_t row = 0; !adopt && row < p.h; ++row) {
      const uint8_t* src = p.pixels + size_t(row) * p.w * 4;
      uint8_t* dst = dst_base + (size_t(p.y + row) * p.pitch + p.x) * 4;
      if (identity || rbflag) {
        std::memcpy(dst, src, size_t(p.w) * 4);
      } else if (fast) {
        uint32_t col = 0;
        for (; col + 2 <= p.w; col += 2) {
          uint64_t v;
          std::memcpy(&v, src + size_t(col) * 4, 8);
          v = (v & 0xFF00FF00FF00FF00ull) |
              ((v & 0x000000FF000000FFull) << 16) |
              ((v >> 16) & 0x000000FF000000FFull);
          std::memcpy(dst + size_t(col) * 4, &v, 8);
        }
        if (col < p.w) {
          uint32_t v;
          std::memcpy(&v, src + size_t(col) * 4, 4);
          v = (v & 0xFF00FF00u) | ((v & 0xFFu) << 16) | ((v >> 16) & 0xFFu);
          std::memcpy(dst + size_t(col) * 4, &v, 4);
        }
      } else {
        for (uint32_t col = 0; col < p.w; ++col) {
          uint32_t v;
          std::memcpy(&v, src + size_t(col) * 4, 4);
          v = (v & 0xFF00FF00u) | ((v & 0xFFu) << 16) | ((v >> 16) & 0xFFu);
          std::memcpy(dst + size_t(col) * 4, &v, 4);
        }
      }
    }
    const auto t1 = diag ? std::chrono::steady_clock::now()
                         : std::chrono::steady_clock::time_point{};
    uint64_t cover_skip_rows = 0;
    if (fast && e.complete) {
      cover_skip_rows = p.h;  // cobertura ja total; banda nao descompleta
    } else {
      for (uint32_t row = 0; row < p.h; ++row)
        e.covered_px += fast
            ? cover_row_fast(e.rows[p.y + row], p.x, p.x + p.w)
            : cover_row(e.rows[p.y + row], p.x, p.x + p.w);
    }
    if (diag) {
      const auto t2 = std::chrono::steady_clock::now();
      static uint64_t d_put = 0, d_px = 0, d_copy_ns = 0, d_cover_ns = 0,
                      d_identity = 0, d_skip_rows = 0, d_rows = 0;
      ++d_put;
      d_px += uint64_t(p.w) * p.h;
      d_copy_ns += uint64_t(
          std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0)
              .count());
      d_cover_ns += uint64_t(
          std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1)
              .count());
      if (identity) ++d_identity;
      d_skip_rows += cover_skip_rows;
      d_rows += p.h;
      if (d_put % 2000 == 0)
        std::fprintf(stderr,
            "R47_STASH_PUT fast=%d put=%llu px=%llu copy_ms=%llu "
            "cover_ms=%llu identity_put=%llu rows=%llu skip_rows=%llu\n",
            fast ? 1 : 0, (unsigned long long)d_put,
            (unsigned long long)d_px,
            (unsigned long long)(d_copy_ns / 1000000),
            (unsigned long long)(d_cover_ns / 1000000),
            (unsigned long long)d_identity, (unsigned long long)d_rows,
            (unsigned long long)d_skip_rows);
      if (d_put % 2000 == 0)
        std::fprintf(stderr,
            "R48_STASH_CENSUS rbflag=%d put=%llu put_px=%llu "
            "full_px=%llu identity_px=%llu dead_overwrite_px=%llu "
            "dead_drop_px=%llu dead_put_full=%llu consumed_hit_px=%llu "
            "consumed_sync_px=%llu consumed_mismatch_px=%llu "
            "pending_overflow=%llu adopt=%llu/%llu materialize=%llu\n",
            rbflag ? 1 : 0, (unsigned long long)(stats_.put + 1),
            (unsigned long long)stats_.put_px,
            (unsigned long long)stats_.put_full_px,
            (unsigned long long)stats_.put_identity_px,
            (unsigned long long)stats_.dead_overwrite_px,
            (unsigned long long)stats_.dead_drop_px,
            (unsigned long long)stats_.dead_put_full,
            (unsigned long long)stats_.consumed_hit_px,
            (unsigned long long)stats_.consumed_sync_px,
            (unsigned long long)stats_.consumed_mismatch_px,
            (unsigned long long)stats_.pending_overflow,
            (unsigned long long)stats_.adopt_put,
            (unsigned long long)stats_.adopt_px,
            (unsigned long long)stats_.adopt_materialize);
    }
    e.complete = e.covered_px >= uint64_t(p.pitch) * p.height;
    e.generation = ++generation_counter_;
    e.last_used = ++clock_;
    if (!p.guest_synced) {
      if (!e.guest_dirty) ++dirty_count_;  // r50a
      e.guest_dirty = true;
      // Dedup: banda repetida por frame nao acumula retangulo (o sync
      // le o buffer atual, entao 1 copia do retangulo basta).
      const std::array<uint32_t, 4> rect{p.x, p.y, p.w, p.h};
      if (std::find(e.dirty_rects.begin(), e.dirty_rects.end(), rect) ==
          e.dirty_rects.end())
        e.dirty_rects.push_back(rect);
    }
    ++stats_.put;
    return true;
  }

  // reason: 0 hit, 1 sem entrada, 2 cobertura incompleta, 3 dims,
  // 4 formato, 5 endian, 6 tiled/pitch, 7 mips, 8 sign/exp, 9 dim/stack.
  bool lookup(const TextureFetchConstant& c, Hit& hit, int& reason) {
    reason = 1;
    if (pending_hook_ && c.valid && c.base_address)
      pending_hook_(c.base_address,
                    uint64_t(c.width) * c.height * 4 + (64ull << 10), 0);
    if (mode_ == 0 || !c.valid) return false;
    auto it = map_.find(c.base_address);
    if (it == map_.end()) { ++stats_.miss_no_entry; return false; }
    Entry& e = it->second;
    auto mismatch = [&](int r) {
      reason = r;
      ++stats_.miss_mismatch;
      if (r >= 0 && r < 10) ++stats_.mismatch_reason[r];
      // Censo r48: fetch mismatch consome via sync+decode guest.
      census_consume(e, 2);
      return false;
    };
    if (!e.complete) {
      reason = 2; ++stats_.miss_incomplete; ++stats_.mismatch_reason[2];
      return false;
    }
    if (c.width != e.pitch || c.height != e.height) return mismatch(3);
    if (c.format != 6 && c.format != 14 && c.format != 50)
      return mismatch(4);
    if (c.endian != e.endian) return mismatch(5);
    if (c.tiled != e.guest_tiled ||
        (c.pitch_pixels != 0 && c.pitch_pixels != c.width))
      return mismatch(6);
    if (c.mip_address != 0 && c.mip_max >= 1) return mismatch(7);
    // Rodada35 gamma par: sign3 precisa linearizar no decode; stash
    // guarda bytes encoded do RT, entao mismatch forca sync+decode.
    {
      static const int gamma_mode = [] {
        const char* e = std::getenv("F1_R35_GAMMA");
        return e ? std::atoi(e) : 0;
      }();
      if ((gamma_mode == 1 || gamma_mode == 3 || gamma_mode == 4) &&
          (c.sign[0] == 3 || c.sign[1] == 3 || c.sign[2] == 3))
        return mismatch(8);
    }
    if (c.exp_adjust != 0 || c.sign[0] == 1 || c.sign[0] == 2 ||
        c.sign[1] == 1 || c.sign[1] == 2 || c.sign[2] == 1 ||
        c.sign[2] == 2 || c.sign[3] == 1 || c.sign[3] == 2)
      return mismatch(8);
    if (c.dimension != 1 || (c.stacked && c.depth_or_stack > 1) ||
        (c.packed_mips && std::min(c.width, c.height) <= 16))
      return mismatch(9);
    e.last_used = ++clock_;
    census_consume(e, 0);
    hit.decoded = e.decoded;
    hit.generation = e.generation;
    hit.rb_swapped = e.rb_swapped;
    reason = 0;
    ++stats_.hit;
    return true;
  }

  bool has_entry(uint32_t dest) const { return map_.count(dest) != 0; }

  // Sync preguicoso (modo 2): pack dos retangulos dirty p/ o guest.
  bool sync_dest(uint32_t dest) {
    if (pending_hook_ && dest) pending_hook_(dest, 4, 0);
    auto it = map_.find(dest);
    if (it == map_.end() || !it->second.guest_dirty) return true;
    return sync_entry(it->second, 0);
  }
  // Fetch cuja base cai dentro de uma entrada (mismatch de endereco):
  // sincroniza p/ o decode legado ler o dado do resolve, nao o stale.
  // r54a: skip_hook=true quando o lookup do mesmo fetch ja chamou o
  // pending_hook cobrindo [base, base+size) (hook = r49 census find +
  // scan de pendentes por chamada; lookup+sync eram 2 hooks/tex).
  // O sync de dirty continua identico.
  void sync_overlapping(uint32_t base, uint64_t size,
                        bool skip_hook = false) {
    if (!skip_hook && pending_hook_ && base && size)
      pending_hook_(base, size, 0);
    if (mode_ != 2) return;
    // r50a (F1_R50_STASH_FAST=0 = scan legado de map_ inteiro):
    // miss_no_entry era 67k/90s com 75 entradas e sync overlap=0;
    // varrer tudo por fetch custava a maior parte do tex_stash do
    // prepare. map_ e ordenado por dest: candidato precisa
    // dest < base+size e dest+extent > base; extent <= max_extent_
    // (teto monotono) => dest > base-max_extent_. Janela exata,
    // mesmo conjunto sincronizado. Sem dirty, nada a sincronizar
    // (hook acima ja rodou: complete de pendente nao depende disso).
    if (r50_stash_fast() && dirty_count_ == 0) return;
    auto scan_begin = map_.begin();
    auto scan_end = map_.end();
    if (r50_stash_fast()) {
      const uint64_t lo =
          uint64_t(base) > max_extent_ ? uint64_t(base) - max_extent_ + 1 : 0;
      scan_begin = map_.lower_bound(uint32_t(std::min<uint64_t>(lo, 0xFFFFFFFFull)));
      scan_end = map_.lower_bound(
          uint32_t(std::min<uint64_t>(uint64_t(base) + size, 0xFFFFFFFFull)));
      ++stats_.sync_scan_calls;
    }
    for (auto scan_it = scan_begin; scan_it != scan_end; ++scan_it) {
      auto& [dest, e] = *scan_it;
      if (r50_stash_fast()) ++stats_.sync_scan_visited;
      if (!e.guest_dirty) continue;
      const uint64_t b = dest, en = b + extent(e);
      if (uint64_t(base) < en && b < uint64_t(base) + size) {
        static uint64_t logged = 0;
        if (logged < 20 && std::getenv("F1_DIAG_TIMING")) {
          ++logged;
          std::fprintf(stderr,
              "R32B_STASH_SYNC_OVERLAP fetch_base=0x%x fetch_bytes=%llu "
              "entry_dest=0x%x entry=%ux%u fmt=%u dirty_rects=%zu\n",
              base, (unsigned long long)size, dest, e.pitch, e.height,
              e.format, e.dirty_rects.size());
        }
        (void)sync_entry(e, 1);
      }
    }
  }
  // Resolve em outro dest sobreposto invalida a entrada (guest da regiao
  // passa a ser de outro dono). Mesmo dest = banda, mantem.
  void invalidate_overlap(uint32_t addr, uint64_t size, uint32_t except) {
    if (pending_hook_ && addr && size) pending_hook_(addr, size, 1);
    if (mode_ == 0 || !addr || size == 0) return;
    // r50a: mesma janela ordenada do sync_overlapping (legado = tudo).
    auto scan_begin = map_.begin();
    if (r50_stash_fast()) {
      const uint64_t lo =
          uint64_t(addr) > max_extent_ ? uint64_t(addr) - max_extent_ + 1 : 0;
      scan_begin = map_.lower_bound(uint32_t(std::min<uint64_t>(lo, 0xFFFFFFFFull)));
      ++stats_.sync_scan_calls;
    }
    for (auto it = scan_begin; it != map_.end();) {
      if (r50_stash_fast()) {
        ++stats_.sync_scan_visited;
        if (uint64_t(it->first) >= uint64_t(addr) + size) break;
      }
      if (it->first == except) { ++it; continue; }
      const uint64_t b = it->first, en = b + extent(it->second);
      if (uint64_t(addr) < en && b < uint64_t(addr) + size) {
        if (it->second.guest_dirty) (void)sync_entry(it->second);
        if (it->second.guest_dirty) --dirty_count_;  // r50a
        census_drop(it->second);
        bytes_ -= it->second.bytes;
        it = map_.erase(it);
        ++stats_.invalidate;
      } else {
        ++it;
      }
    }
  }

 private:
  struct Entry {
    uint32_t dest = 0, pitch = 0, height = 0, format = 0;
    Endian endian = Endian::kNone;
    bool swap = false, guest_tiled = true;
    std::shared_ptr<DecodedTextureRgba8> decoded;
    std::vector<std::vector<std::pair<uint32_t, uint32_t>>> rows;
    uint64_t covered_px = 0;
    bool complete = false;
    uint64_t generation = 0, last_used = 0, bytes = 0;
    bool guest_dirty = false;
    std::vector<std::array<uint32_t, 4>> dirty_rects;
    // Rodada48: ordem dos canais do decoded (ver put_rect) + rects
    // escritos desde o ultimo consumo (censo put morto).
    bool rb_swapped = false, rb_set = false;
    std::vector<std::array<uint32_t, 4>> pending_rects;
  };
  uint64_t pending_area(const Entry& e) const {
    uint64_t n = 0;
    for (const auto& r : e.pending_rects) n += uint64_t(r[2]) * r[3];
    return n;
  }
  // kind: 0 hit, 1 sync, 2 mismatch-decode.
  void census_consume(Entry& e, int kind) {
    if (e.pending_rects.empty()) return;
    const uint64_t n = pending_area(e);
    if (kind == 0) stats_.consumed_hit_px += n;
    else if (kind == 1) stats_.consumed_sync_px += n;
    else stats_.consumed_mismatch_px += n;
    e.pending_rects.clear();
  }
  void census_drop(Entry& e) {
    stats_.dead_drop_px += pending_area(e);
    e.pending_rects.clear();
  }
  static uint64_t extent(const Entry& e) {
    if (!e.guest_tiled) return uint64_t(e.pitch) * e.height * 4;
    auto align32 = [](uint32_t v) { return (v + 31u) & ~31u; };
    return uint64_t(align32(e.pitch)) * align32(e.height) * 4;
  }
  // Rodada47: mesma semantica de cover_row (intervalos ordenados,
  // disjuntos, adjacentes fundem), merge in-place sem alocacao/sort.
  static uint32_t cover_row_fast(
      std::vector<std::pair<uint32_t, uint32_t>>& intervals, uint32_t x0,
      uint32_t x1) {
    uint32_t added = x1 - x0;
    size_t first = intervals.size(), last = intervals.size();
    uint32_t nx0 = x0, nx1 = x1;
    for (size_t i = 0; i < intervals.size(); ++i) {
      const auto& iv = intervals[i];
      if (iv.second < nx0 || iv.first > nx1) continue;
      const uint32_t ox0 = std::max(iv.first, x0);
      const uint32_t ox1 = std::min(iv.second, x1);
      if (ox1 > ox0) added -= ox1 - ox0;
      nx0 = std::min(nx0, iv.first);
      nx1 = std::max(nx1, iv.second);
      if (first == intervals.size()) first = i;
      last = i + 1;
    }
    if (first == intervals.size()) {
      size_t pos = 0;
      while (pos < intervals.size() && intervals[pos].first < nx0) ++pos;
      intervals.insert(intervals.begin() + ptrdiff_t(pos), {nx0, nx1});
    } else {
      intervals[first] = {nx0, nx1};
      intervals.erase(intervals.begin() + ptrdiff_t(first + 1),
                      intervals.begin() + ptrdiff_t(last));
    }
    return added;
  }
  static uint32_t cover_row(
      std::vector<std::pair<uint32_t, uint32_t>>& intervals, uint32_t x0,
      uint32_t x1) {
    uint32_t added = x1 - x0;
    std::vector<std::pair<uint32_t, uint32_t>> out;
    out.reserve(intervals.size() + 1);
    uint32_t nx0 = x0, nx1 = x1;
    for (const auto& iv : intervals) {
      if (iv.second < nx0 || iv.first > nx1) {
        out.push_back(iv);
      } else {
        const uint32_t ox0 = std::max(iv.first, x0);
        const uint32_t ox1 = std::min(iv.second, x1);
        if (ox1 > ox0) added -= ox1 - ox0;
        nx0 = std::min(nx0, iv.first);
        nx1 = std::max(nx1, iv.second);
      }
    }
    out.emplace_back(nx0, nx1);
    std::sort(out.begin(), out.end());
    intervals = std::move(out);
    return added;
  }
  bool make_room(uint64_t incoming, uint32_t keep_dest) {
    while (map_.size() >= max_entries_ || bytes_ + incoming > max_bytes_) {
      auto lru = map_.end();
      for (auto it = map_.begin(); it != map_.end(); ++it) {
        if (it->first == keep_dest) continue;
        if (lru == map_.end() || it->second.last_used < lru->second.last_used)
          lru = it;
      }
      if (lru == map_.end()) return false;
      if (lru->second.guest_dirty && !sync_entry(lru->second))
        return false;  // sem sync nao evicta dirty (perderia o resolve)
      if (lru->second.guest_dirty) --dirty_count_;  // r50a (defensivo)
      census_drop(lru->second);
      bytes_ -= lru->second.bytes;
      map_.erase(lru);
      ++stats_.evict;
    }
    return true;
  }
  bool sync_entry(Entry& e, int cause = 2) {
    if (!e.guest_dirty) return true;
    if (!writer_) { ++stats_.sync_fail; return false; }
    const uint8_t* base = e.decoded->levels[0].data();  // r52a ext ou rgba
    for (const auto& r : e.dirty_rects) {
      const uint32_t x = r[0], y = r[1], w = r[2], h = r[3];
      auto word_at = [&](uint32_t px, uint32_t py) {
        uint32_t v;
        std::memcpy(&v, base + (size_t(py) * e.pitch + px) * 4, 4);
        // Rodada48: decoded em ordem do readback; volta p/ ordem
        // decodificada legada antes do endian do guest.
        if (e.rb_swapped)
          v = (v & 0xFF00FF00u) | ((v & 0xFFu) << 16) | ((v >> 16) & 0xFFu);
        return gpu_swap32(v, e.endian);
      };
      if (!e.guest_tiled) {
        std::vector<std::byte> row(size_t(w) * 4);
        for (uint32_t py = y; py < y + h; ++py) {
          for (uint32_t px = x; px < x + w; ++px) {
            const uint32_t v = word_at(px, py);
            std::memcpy(row.data() + size_t(px - x) * 4, &v, 4);
          }
          const uint64_t addr =
              uint64_t(e.dest) + (uint64_t(py) * e.pitch + x) * 4;
          if (addr > 0xFFFFFFFFull ||
              !writer_(uint32_t(addr), row)) {
            ++stats_.sync_fail;
            return false;
          }
        }
        continue;
      }
      // Tiled: permutacao cacheada por geometria (src_idx em ordem de
      // offset destino + runs contiguos, igual ao pack_fast r32).
      // Ordenar celulas a cada sync custava ~36ms/resolve VM no evict
      // dirty (medido r33b mode2 cap16); com cache o sync ~= pack_fast.
      struct FastPerm {
        std::vector<uint32_t> src_idx;
        std::vector<std::pair<uint32_t, uint32_t>> runs;
      };
      static thread_local std::map<std::array<uint32_t, 5>, FastPerm>
          perm_cache;
      if (perm_cache.size() > 8) perm_cache.clear();
      const std::array<uint32_t, 5> pkey{e.pitch, w, h, x, y};
      auto pit = perm_cache.find(pkey);
      if (pit == perm_cache.end()) {
        std::vector<std::pair<uint32_t, uint32_t>> tmp;
        tmp.reserve(size_t(w) * h);
        for (uint32_t py = 0; py < h; ++py)
          for (uint32_t px = 0; px < w; ++px)
            tmp.emplace_back(
                xenos_tiled_offset_2d(x + px, y + py, e.pitch, 4),
                py * w + px);
        std::sort(tmp.begin(), tmp.end(),
                  [](const auto& a, const auto& b) { return a.first < b.first; });
        FastPerm fp;
        fp.src_idx.reserve(tmp.size());
        for (const auto& [offset, idx] : tmp) {
          fp.src_idx.push_back(idx);
          if (!fp.runs.empty() &&
              offset == fp.runs.back().first + fp.runs.back().second * 4)
            ++fp.runs.back().second;
          else
            fp.runs.emplace_back(offset, 1);
        }
        pit = perm_cache.emplace(pkey, std::move(fp)).first;
      }
      const FastPerm& fp = pit->second;
      thread_local std::vector<std::byte> segment;
      size_t cursor = 0;
      for (const auto& [offset, count] : fp.runs) {
        segment.resize(size_t(count) * 4);
        uint32_t* out = reinterpret_cast<uint32_t*>(segment.data());
        for (uint32_t i = 0; i < count; ++i) {
          const uint32_t idx = fp.src_idx[cursor++];
          out[i] = word_at(x + idx % w, y + idx / w);
        }
        const uint64_t addr = uint64_t(e.dest) + offset;
        if (addr > 0xFFFFFFFFull ||
            !writer_(uint32_t(addr),
                     std::span<const std::byte>(segment.data(),
                                                size_t(count) * 4))) {
          ++stats_.sync_fail;
          return false;
        }
      }
    }
    for (const auto& r : e.dirty_rects)
      stats_.sync_px += uint64_t(r[2]) * r[3];
    e.dirty_rects.clear();
    if (e.guest_dirty) --dirty_count_;  // r50a
    e.guest_dirty = false;
    census_consume(e, 1);
    ++stats_.sync;
    if (cause >= 0 && cause < 3) ++stats_.sync_cause[cause];
    return true;
  }

  int mode_ = 1;
  size_t max_entries_ = 16;
  uint64_t max_bytes_ = 64ull << 20;
  std::map<uint32_t, Entry> map_;
  uint64_t bytes_ = 0, clock_ = 0, generation_counter_ = 0;
  uint64_t dirty_count_ = 0;   // r50a entradas guest_dirty
  uint64_t max_extent_ = 0;    // r50a teto monotono de extent()
  WriteGuest writer_;
  PendingHook pending_hook_;
  Stats stats_;
};

// Textura 2D (linear ou tiled) + cadeia de mips -> RGBA8 por nível.
// Layout guest conforme Xenia texture_util (GetGuestTextureLayout /
// GetPackedMipOffset como especificação): base no base_address com o pitch
// da fetch constant; mips a partir do mip_address, cada nível com padding
// p/ next_pow2(base)>>level (mínimo tile 32x32 blocos no tiled), stride
// alinhado a 4 KiB, linhas lineares alinhadas a 256 B; com packed_mips os
// níveis de lado <=16 texels compartilham um tail com offsets próprios.
// Sem mip_address, só o nível base (mip_max é ignorado, como no hardware).
bool decode_texture_mips_rgba8(const ReadGuestBytes& read_guest,
                               const TextureFetchConstant& constant,
                               DecodedTextureRgba8& out, std::string& error);
// Só o nível base -> RGBA8 tightly packed (compat: caminho atual do
// backend/Vulkan, imagem de 1 nível). Erro nomeado se o base não estiver
// presente (base_address 0/=mip_address sem packed tail de base).
bool decode_texture_rgba8(const ReadGuestBytes& read_guest,
                          const TextureFetchConstant& constant,
                          std::vector<uint8_t>& out_rgba, std::string& error);

// ---------------------------------------------------------------- shader ucode
enum class ShaderStage : uint32_t { kVertex = 0, kPixel = 1 };

struct VertexFetchUse {
  VertexAttributeFetch fetch;
  uint32_t location = 0;  // location Vulkan do atributo (ordem de aparição)
};
struct TextureFetchUse {
  uint32_t tf_index = 0;
  uint32_t binding = 0;   // binding Vulkan (set 0; 0=UBO constantes, 1..=texturas)
};
// vfetch com indice calculado (rodada16): o indice vem de um temp
// (ex.: instancing div/mod sobre r0.x=gl_VertexIndex), nao do vertex
// input. O buffer guest cru (dwords ja com endian aplicado) sobe como
// SSBO readonly e o shader decodifica o formato. Bindings 33+slot
// (0=UBO, 1..32=texturas tf0..31). Formatos SSBO: 31/32 (half),
// 33/34/35 (int32), 36/37/57/38 (float32); demais calculados seguem
// rejeitados explicitamente.
struct SsboFetchUse {
  VertexAttributeFetch fetch;
  uint32_t binding = 0;   // 33 + slot (ordem de aparicao, dedup por fetch)
};
inline constexpr uint32_t kSsboFetchBindingBase = 33;
// Le o buffer da fetch constant como dwords host (endian aplicado),
// limitado a size_words dwords. Erro nomeado se constante invalida,
// tamanho implausivel ou leitura guest fora de range.
bool read_vertex_buffer_dwords(const ReadGuestBytes& read_guest,
                               const VertexFetchConstant& constant,
                               std::vector<uint32_t>& out_dwords,
                               std::string& error);

struct TranslatedShader {
  ShaderStage stage = ShaderStage::kVertex;
  // Rodada40: shared_ptr — PreparedDraw copia o TranslatedShader por
  // draw (2-4x); vector copiava o SPIR-V inteiro a cada copia.
  std::shared_ptr<const std::vector<uint32_t>> spirv;  // SPIR-V 1.3
  std::vector<VertexFetchUse> vertex_fetches;  // só VS (indice implicito)
  std::vector<SsboFetchUse> ssbo_fetches;      // só VS (indice calculado)
  std::vector<TextureFetchUse> texture_fetches;
  uint32_t interpolator_mask = 0;  // VS: exportados; PS: lidos (r0..15)
  bool writes_position = false;
  uint32_t color_export_mask = 0;  // PS oC0..3
  bool writes_depth = false;
  uint64_t ucode_hash = 0;
  // Shader usa bool (b#) / loop (i#) constants: o UBO (binding 0) tem um
  // segundo membro ivec4 bool_loop[10] no offset 8192 (40 int32:
  // [0..7] = 256 bool
  // constants (bit N = bN), [8..39] = loop constants i0..31 (count bits
  // 0..7, start 8..15, step int8 16..23). Sem uso, UBO = só c[256].
  bool uses_bool_loop_constants = false;
  // Rodada44 frente C: vec4 ALU c0..255 (banco do stage) que o
  // SPIR-V emitido le estaticamente; alu_const_dynamic = leitura
  // c[base+aL/a0] (banco inteiro pode ser lido). Backend materializa
  // so os slots usados (fill legado era 2048 read_reg/draw).
  std::array<uint64_t, 4> alu_const_used{};
  bool alu_const_dynamic = false;
};

// Traduz microcode Xenos (dwords host, já sem endian do guest: o IM_LOAD lê
// BE e entrega dwords). Rejeição explícita p/ qualquer coisa fora do
// subconjunto — nunca emite placeholder.
struct ShaderTranslateOptions {
  // VS com vtx_xy_fmt: oPos.xy em screen space; converte p/ clip no fim
  // do main: clip_xy = (pos_xy - offset) / scale (inverso do viewport
  // transform screen = ndc*scale + offset). z/w intactos.
  // screen_space_w0 (vtx_w0_fmt): idem, mas oPos.w = 1/w: gl_Position =
  // (ndc_xy/w0, z/w0, 1/w0) p/ NDC e interpolação perspectiva corretos.
  bool screen_space_xy = false;
  bool screen_space_w0 = false;
  float xy_scale[2] = {1.0f, 1.0f};
  float xy_offset[2] = {0.0f, 0.0f};
  // PS: interpoladores rN que o VS nao exporta leem 0 (rodada25:
  // ps_mask superaproxima por branching/relativo; rejeitar o draw
  // inteiro perdia a cena do frontend). Backend preenche com
  // ps_mask & ~vs_mask apos traduzir os dois.
  uint32_t ps_zero_interpolators = 0;
  // PS param_gen (SQ_PROGRAM_CNTL bit18): r0 = vPos (FragCoord.xy,0,1)
  // em vez de interpolador 0.
  bool ps_param_gen = false;
  // RB_COLOR_INFO color_exp_bias: saida oC* *= 2^bias (HDR EDRAM).
  float ps_color_scale = 1.0f;
  // Rodada35: RT fmt1 gamma EDRAM: oC.rgb = pow(clamp(oC.rgb),1/2.2).
  bool ps_gamma_encode = false;
  // Rodada39: par inverso (F1_R35_GAMMA=3): encode pow(2.2) na
  // escrita fmt1 + decode pow(1/2.2) no sign3. Par r35 (encode
  // 1/2.2 + decode 2.2) escureceu o frame (mean 3,8->0,9 r38).
  bool ps_gamma_inverse = false;
  // Diag rodada25: oC0=(1,0,1,1) forcado (cobertura geometrica).
  bool ps_force_magenta = false;
  // Diag: oC0=(1,1,1,alpha original).
  bool ps_force_white = false;
  // Diag rodada28: oC0 = interpolador rN (temp inicial), -1 = off.
  int ps_force_interp = -1;
};
bool translate_shader(ShaderStage stage, std::span<const uint32_t> ucode_dwords,
                      TranslatedShader& out, std::string& error,
                      const ShaderTranslateOptions& options = {});

// Rodada56: versao do tradutor Xenos->SPIR-V (shader.cpp). O cache
// persistente de traducao (r50) grava esta versao no header do arquivo
// (formato v2); load com versao diferente INVALIDA o arquivo inteiro
// (trunca e recomeca) em vez de servir SPIR-V de tradutor velho.
// REGRA: bump manual (+1) em qualquer mudanca de shader.cpp que altere
// o SPIR-V emitido ou os metadados de TranslatedShader p/ o mesmo ucode.
inline constexpr uint32_t kShaderTranslatorVersion = 1;

// Rodada56 warmup (pre-tradutor): F1_R56_SHADER_WARMUP=1 liga (host le
// hub.cfg shader_warmup e seta a env antes do runner). Com warmup ON o
// DrawBackend carrega o cache persistente de traducao JA no construtor
// (antes do guest, nao no 1o draw) e publica o snapshot abaixo; o
// VulkanDrawRenderer::attach cria os VkShaderModule de todos os
// shaders conhecidos e pre-compila os pipelines gravados em sessoes
// anteriores (F1_R56_PIPE_SPEC_PATH). OFF (default sem env) = legado
// exato: load lazy no 1o lookup, pipeline so no 1o draw que usa.
bool shader_warmup_enabled();
std::vector<TranslatedShader> warmup_shader_snapshot();

// ---------------------------------------------------------------- draw preparado
struct PreparedTexture {
  TextureFetchConstant constant;
  uint32_t binding = 0;
  std::vector<uint8_t> rgba;  // nível base, width*height*4
  // Cadeia completa (inclui o nível base quando presente), preenchida pelo
  // backend via decode_texture_mips_rgba8 (v194); o upload Vulkan sobe
  // todos os níveis e clampa o sampler LOD a [mip_min, mip_max] ∩ níveis.
  // Vazio só em PreparedDraw montado à mão (upload usa só `rgba`).
  std::vector<TextureLevelRgba8> mip_levels;
  // Rodada19: cache de textura decodificada (backend) + VkImage
  // (vulkan_backend). content_key != 0 identifica fetch constant crua +
  // hash do conteúdo guest (base+mips) no momento do prepare; decoded
  // compartilha a cadeia decodificada sem cópia por draw (rgba/mip_levels
  // ficam vazios nesse caminho). content_key == 0 = sem cache (manual ou
  // footprint guest ilegível): upload usa rgba/mip_levels como antes.
  uint64_t content_key = 0;
  std::shared_ptr<const DecodedTextureRgba8> decoded;
  // Rodada31 frente A (F1_R31A_ALIAS=1): textura = destino de resolve
  // EDRAM recente; o renderer copia o RT fonte p/ imagem alias no
  // proprio batch e amostra ela, sem readback/writeback guest nem
  // hash/decode/upload CPU. host_alias_key = dest_address guest.
  // decoded_bgra: canais decodificados seriam [B,G,R,A] (pack do
  // writeback sem dest_swap); o view alias compoe o swizzle.
  uint32_t host_alias_key = 0;
  bool host_alias_decoded_bgra = false;
  // Rodada33 frente B: textura veio do ResolveStash (decoded = buffer
  // linear do stash, content_key=0). stash_key = dest guest;
  // stash_generation = geracao do stash no prepare. O renderer mantem
  // imagem persistente por stash_key e re-upload so se a geracao mudou
  // desde o ultimo upload daquela imagem.
  uint32_t stash_key = 0;
  uint64_t stash_generation = 0;
  // Rodada48 frente A: decoded do stash em ordem do readback (R/B
  // trocado vs legado); renderer sobe p/ imagem BGRA.
  bool stash_rb_swapped = false;
};
struct PreparedDraw {
  DrawPacket packet;
  DrawState state;
  // Snapshot overlay-first no prepare (rodada13): resolve RB_COPY_* e
  // blend/cor por target MRT. O sink NÃO deve reler esses registradores
  // do CP (SET_CONSTANT tipo 4 só existe no overlay — dest=0 eterno).
  ResolveState resolve;
  std::array<BlendState, 4> blends{};
  std::array<uint32_t, 4> color_info_raw{};
  bool mrt_state_valid = false;
  TranslatedShader vertex_shader;
  TranslatedShader pixel_shader;
  std::vector<uint32_t> indices;  // vazio = auto-index (draw não-indexado)
  uint32_t vertex_count = 0;      // vértices decodificados por atributo
  // Atributos interleaved por location: vertex_data[loc][v] = float4.
  std::vector<std::vector<std::array<float, 4>>> vertex_data;
  // Rodada53 frente B (attr copy): paralelo a vertex_data; quando
  // vertex_shared[loc] != nullptr ele e a fonte autoritativa e
  // vertex_data[loc] fica VAZIO (hit de cache/memo do backend nao
  // copia mais float4[vc] p/ a ABI; record le do shared, upload so
  // no miss do VkBuffer persistente r51b). Consumidor deve usar
  // vertex_attribute_data() abaixo, nao vertex_data direto.
  // Rollback F1_R53_ATTR_SHARED=0 volta a copia (shared sempre null).
  std::vector<std::shared_ptr<const std::vector<std::array<float, 4>>>>
      vertex_shared;
  // Buffers crus dos ssbo_fetches do VS (paralelo a
  // vertex_shader.ssbo_fetches): dwords host com endian aplicado,
  // tamanho = size_words da fetch constant. Upload como SSBO readonly.
  // Rodada21 frente B: shared_ptr — slots que apontam p/ o mesmo buffer
  // guest (mesmo addr/size/endian, ex. vf93 offset 0 e 4 do loading,
  // 89874 dwords cada) compartilham a copia e o upload; antes cada slot
  // copiava+subia o buffer inteiro de novo por draw.
  std::vector<std::shared_ptr<const std::vector<uint32_t>>> ssbo_data;
  // Rodada23 frente B: fonte lazy do SSBO (paralelo a ssbo_data).
  // valid=true e ssbo_data[i]==nullptr => o record le o guest direto
  // p/ o scratch mapeado e aplica endian in-place (1 copia em vez de
  // read+swap no prepare + memcpy no record; vf93 do loading sao
  // ~90k dwords/draw). Exige reader injetado no renderer
  // (set_ssbo_reader); sem reader o record falha nomeado. Snapshot
  // passa a ser no record (microssegundos apos o prepare, mesma
  // thread; guest ja escrevia concorrente durante o prepare).
  struct SsboSource {
    uint32_t guest_address = 0;  // fisico (mascarado no record)
    uint32_t size_dwords = 0;
    Endian endian = Endian::kNone;
    bool valid = false;
  };
  std::vector<SsboSource> ssbo_sources;
  // Rodada36: chave de conteudo do SSBO (paralelo a ssbo_data; 0 = sem
  // cache). Backend valida por fingerprint amostrado + revalidacao
  // periodica; renderer mantem VkBuffer persistente por chave e pula
  // o upload (memcpy 360KB/draw no vf93) nos hits.
  std::vector<uint64_t> ssbo_keys;
  // Rodada51 frente B: chave de conteudo do atributo decodificado
  // (paralelo a vertex_data; 0 = sem cache) e dos indices
  // decodificados (0 = sem cache). Mesma identidade dos caches
  // attr/index do backend (shape+fingerprint amostrado+revalidacao
  // periodica): o renderer mantem VkBuffer persistente por chave e
  // pula o upload scratch nos hits. Working set medido r50:
  // attr 92 entradas/2MB, index 30/~0MB, mas upload record
  // vtx 1071MB + idx 272MB /36k draws. Chave so e emitida quando o
  // backend serve/admite do cache (hit/memo/admissao); bypass,
  // placeholder 1a ocorrencia e volatil = 0 (upload legado).
  // Validade no record: vertex_keys so vale fora de rectangle list
  // (prim 8 expande vertex_data); index_key so vale se os indices
  // expandidos forem identicos aos decodificados (sem quad list,
  // sem reescrita de restart).
  std::vector<uint64_t> vertex_keys;
  uint64_t index_key = 0;
  std::array<float, 4> alu_constants[512]{};  // VS c0..255 + PS c0..255 (slots 256..511)
  // Snapshot bool/loop constants p/ o membro bool_loop[40] do UBO (ver
  // TranslatedShader::uses_bool_loop_constants). Backend preenche dos
  // registradores kBoolConstantBase (8 dwords) + kLoopConstantBase (32)
  // a cada draw; o upload Vulkan anexa após alu_constants quando algum
  // shader do draw usa b#/i# (v194).
  std::array<uint32_t, 40> bool_loop_constants{};
  std::vector<PreparedTexture> textures;
  uint64_t sequence = 0;
};
// Fonte efetiva do atributo loc (shared r53b ou vertex_data legado).
inline std::span<const std::array<float, 4>> vertex_attribute_data(
    const PreparedDraw& draw, size_t loc) noexcept {
  if (loc < draw.vertex_shared.size() && draw.vertex_shared[loc])
    return *draw.vertex_shared[loc];
  if (loc < draw.vertex_data.size()) return draw.vertex_data[loc];
  return {};
}

// ---------------------------------------------------------------- backend PM4
// Dono do estado de shader/constantes do lado do draw. Plugável no
// CommandProcessor existente como PacketHandler (type-3): o CP continua dono
// do register file (type-0/1, REG_RMW etc.); este backend lê registradores
// via callback e trata SET_CONSTANT*/LOAD_ALU_CONSTANT/IM_LOAD*/DRAW_*.
// Retorna false p/ opcode que não é dele (o chamador decide), true se tratou;
// erro de draw/shader => false com `error` preenchido e `handled`=true.
class DrawBackend {
 public:
  using DrawSink = std::function<bool(const PreparedDraw&, std::string& error)>;

  DrawBackend(ReadRegister read_reg, ReadGuestBytes read_guest, DrawSink sink);
  ~DrawBackend();
  DrawBackend(const DrawBackend&) = delete;
  DrawBackend& operator=(const DrawBackend&) = delete;

  // PacketHandler compatível: packet = {opcode, predicate, payload}.
  bool handle_type3(uint8_t opcode, bool predicate,
                    std::span<const uint32_t> payload, bool& handled,
                    std::string& error);

  void set_sink(DrawSink sink);
  // Rodada53 frente B: bulk reader do CP (opcional; sem ele o bulk
  // interno loopa read_reg). Rollback F1_R53_STATE_BULK=0.
  void set_bulk_register_reader(RegisterBulkReader reader);
  // Rodada33 frente B: stash compartilhado com a integracao (que faz
  // put_rect no sink_resolve). Sem stash, prepare segue legado.
  void set_resolve_stash(std::shared_ptr<ResolveStash> stash);
  // Limpa overlay de SET_CONSTANT* (chamar em INVALIDATE_STATE; o CP trata
  // 0x3B internamente e não chama o handler).
  void invalidate_overlay();
  // Rodada56: carrega o cache persistente de traducao agora (idempotente)
  // e publica o snapshot p/ o warmup do renderer. Retorna entradas
  // carregadas do disco. Chamado no construtor com warmup ON.
  uint64_t warmup_translate_cache();
  std::vector<TranslatedShader> cached_shaders() const;
  uint64_t draws_prepared() const noexcept;
  uint64_t draws_rejected() const noexcept;
  bool has_vertex_shader() const noexcept;
  bool has_pixel_shader() const noexcept;

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

}  // namespace xenos_draw
