// Decodificação de estado PM4 / fetch constants / buffers guest / BC->RGBA8.
// Layouts conforme definições públicas do Xenia (BSD-3, ver
// LICENSE-THIRD-PARTY.md); implementação própria.
#include "xenos_draw/xenos_draw.h"

#include <algorithm>
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <set>

namespace xenos_draw {
namespace {

uint32_t bits(uint32_t v, uint32_t shift, uint32_t count) noexcept {
  return (v >> shift) & ((count >= 32) ? 0xFFFFFFFFu : ((1u << count) - 1u));
}
int32_t sign_extend(uint32_t v, uint32_t count) noexcept {
  // Rodada25: formula anterior descartava o bit de sinal
  // (-512 em 15 bits virava -16896; scissor de banda zerava).
  return static_cast<int32_t>(v << (32 - count)) >> (32 - count);
}
template <typename R>
float reg_float(const R& r, uint32_t i) noexcept {
  const uint32_t v = r(i);
  float f;
  std::memcpy(&f, &v, 4);
  return f;
}
constexpr uint32_t kPhysicalMask = 0x1FFFFFFFu;
// Rodada51 frente A (prepare attr/tex_post/state restantes, r50:
// prepare 3290ms/156k; attr_decode 445 + copy 121 + fp 59,
// tex_post 915 one-off decode, state 252). Rollbacks =0 legados.
bool r51_env_on(const char* name) {
  const char* e = std::getenv(name);
  return !e || std::strcmp(e, "0") != 0;
}
bool r51_state_fast() {
  static const bool on = r51_env_on("F1_R51_STATE_FAST");
  return on;
}
bool r51_attr_fast() {
  static const bool on = r51_env_on("F1_R51_ATTR_FAST");
  return on;
}
bool r51_tex_fast() {
  static const bool on = r51_env_on("F1_R51_TEX_FAST");
  return on;
}
// Rodada55 frente B (tex_post one-off ~915ms flat = decode inicial):
// caminho rapido byte-identico p/ BC 4x4 / 8_8_8_8 / 8-bit com storage
// bulk (offset tiled com pitch/log2 hoisted, endian SWAR em registrador,
// decode direto nas linhas de saida sem block_rgba+scatter, storage TLS
// sem re-zero a cada resize). Rollback F1_R55_TEX_DECODE_FAST=0.
bool r55_tex_decode_fast() {
  static const bool on = r51_env_on("F1_R55_TEX_DECODE_FAST");
  return on;
}

}  // namespace

uint32_t gpu_swap32(uint32_t value, Endian endian) noexcept {
  switch (endian) {
    case Endian::k8in16:
      return ((value & 0x00FF00FFu) << 8) | ((value & 0xFF00FF00u) >> 8);
    case Endian::k8in32:
      return __builtin_bswap32(value);
    case Endian::k16in32:
      return (value << 16) | (value >> 16);
    default:
      return value;
  }
}
uint16_t gpu_swap16(uint16_t value, Endian endian) noexcept {
  // Para índices 16-bit: 8in16 troca os bytes; 8in32/16in32 atuam no dword
  // (tratado no decode de índices lendo dwords). Aqui só o caso 16-bit puro.
  if (endian == Endian::k8in16) return static_cast<uint16_t>((value << 8) | (value >> 8));
  return value;
}

template <typename R>
DrawState decode_draw_state_impl(const R& r) {
  DrawState s;
  // Viewport: screen = ndc*scale + offset (X) ; Vulkan: fb = vp + (ndc+1)/2*size.
  const float xs = reg_float(r, reg::kPaClVportXScale + 0);
  const float xo = reg_float(r, reg::kPaClVportXScale + 1);
  const float ys = reg_float(r, reg::kPaClVportXScale + 2);
  const float yo = reg_float(r, reg::kPaClVportXScale + 3);
  const float zs = reg_float(r, reg::kPaClVportXScale + 4);
  const float zo = reg_float(r, reg::kPaClVportXScale + 5);
  const uint32_t vte = r(reg::kPaClVteCntl);
  // PA_CL_VTE_CNTL enables: sem scale/offset o hardware usa identidade
  // (vtx já em screen space quando vtx_xy_fmt=1 — gate no prepare).
  s.vte_cntl = vte;
  s.vtx_xy_fmt = (vte & 0x100) != 0;
  s.vtx_z_fmt = (vte & 0x200) != 0;
  s.vtx_w0_fmt = (vte & 0x400) != 0;
  s.vport_x_scale = xs; s.vport_x_offset = xo;
  s.vport_y_scale = ys; s.vport_y_offset = yo;
  // Com vtx_xy_fmt/vtx_w0_fmt os enables de scale/offset vêm desligados,
  // mas os registradores ainda definem o retângulo guest (1280x720 no
  // F1): o tradutor inverte pos->clip com eles e o viewport Vulkan é o
  // mesmo retângulo, resultando fb == screen space do guest.
  const bool use_vport = (s.vtx_xy_fmt || s.vtx_w0_fmt) && xs != 0.0f &&
                         ys != 0.0f;
  s.viewport.x = (use_vport || (vte & 0x2)) ? (xo - xs) : 0.0f;
  s.viewport.width = (use_vport || (vte & 0x1)) ? (2.0f * xs) : 0.0f;
  s.viewport.y = (use_vport || (vte & 0x8)) ? (yo - ys) : 0.0f;
  s.viewport.height = (use_vport || (vte & 0x4)) ? (2.0f * ys) : 0.0f;
  s.viewport.min_depth = std::clamp((vte & 0x20) ? zo : 0.0f, 0.0f, 1.0f);
  s.viewport.max_depth = std::clamp(((vte & 0x20) ? zo : 0.0f) +
                                        ((vte & 0x10) ? zs : 1.0f),
                                    0.0f, 1.0f);

  // Scissor: window ∩ screen, com window offset opcional.
  // r51: legados reliam os 4 regs de scissor + offset ate 3x/draw.
  const uint32_t wtl = r(reg::kPaScWindowScissorTl);
  const uint32_t wbr = r(reg::kPaScWindowScissorBr);
  const uint32_t stl = r(reg::kPaScScreenScissorTl);
  const uint32_t sbr = r(reg::kPaScScreenScissorBr);
  const uint32_t woff = r(reg::kPaScWindowOffset);
  s.scissor_raw = {wtl, wbr, stl, sbr, woff};
  int32_t tl_x = static_cast<int32_t>(bits(wtl, 0, 14));
  int32_t tl_y = static_cast<int32_t>(bits(wtl, 16, 14));
  int32_t br_x = static_cast<int32_t>(bits(wbr, 0, 14));
  int32_t br_y = static_cast<int32_t>(bits(wbr, 16, 14));
  if (!(wtl & (1u << 31))) {
    const uint32_t off = woff;
    tl_x += sign_extend(bits(off, 0, 15), 15);
    br_x += sign_extend(bits(off, 0, 15), 15);
    tl_y += sign_extend(bits(off, 16, 15), 15);
    br_y += sign_extend(bits(off, 16, 15), 15);
  }
  tl_x = std::max(tl_x, sign_extend(bits(stl, 0, 15), 15));
  tl_y = std::max(tl_y, sign_extend(bits(stl, 16, 15), 15));
  // BR do screen scissor: 0 = sem limite prático em vários títulos; só aplica
  // se positivo (o Xenia trata como coordenada absoluta; aqui 0 desligaria
  // tudo num estado zerado — preferimos não cortar draw por reg não setado).
  const int32_t sbr_x = sign_extend(bits(sbr, 0, 15), 15);
  const int32_t sbr_y = sign_extend(bits(sbr, 16, 15), 15);
  if (sbr_x > 0) br_x = std::min(br_x, sbr_x);
  if (sbr_y > 0) br_y = std::min(br_y, sbr_y);
  // Rodada27: PA_SC_WINDOW_OFFSET desloca as coordenadas de janela
  // (predicated tiling: banda 256-512 com offset -256 rasteriza nas
  // linhas 0-256 do tile EDRAM; scissor ja incluia o offset, viewport
  // nao — geometria das bandas 1/2 era clipada pelo scissor 0-256).
  // A/B: F1_WINDOW_OFFSET_VP=1 liga (viewport + dest do resolve).
  {
    static const bool wo_vp = [] {
      const char* e = std::getenv("F1_WINDOW_OFFSET_VP");
      return !e || std::strcmp(e, "0") != 0; // r27 default on, =0 rollback
    }();
    if (wo_vp && !(wtl & (1u << 31))) {
      const uint32_t off = woff;
      s.viewport.x += float(sign_extend(bits(off, 0, 15), 15));
      s.viewport.y += float(sign_extend(bits(off, 16, 15), 15));
    }
  }
  s.scissor.x = std::max(tl_x, 0);
  s.scissor.y = std::max(tl_y, 0);
  s.scissor.width = static_cast<uint32_t>(std::max(br_x - s.scissor.x, 0));
  s.scissor.height = static_cast<uint32_t>(std::max(br_y - s.scissor.y, 0));

  // Blend (RT0) + máscara + constante.
  const uint32_t bc = r(reg::kRbBlendControl0);
  s.blend.src_color = bits(bc, 0, 5);
  s.blend.op_color = bits(bc, 5, 3);
  s.blend.dst_color = bits(bc, 8, 5);
  s.blend.src_alpha = bits(bc, 16, 5);
  s.blend.op_alpha = bits(bc, 21, 3);
  s.blend.dst_alpha = bits(bc, 24, 5);
  // Blend ligado quando não é (ONE, ADD, ZERO) nos dois canais — convenção
  // D3D9/Xenos: não há bit enable separado no RB_BLENDCONTROL.
  s.blend.enable = !(s.blend.src_color == 1 && s.blend.dst_color == 0 &&
                     s.blend.op_color == 0 && s.blend.src_alpha == 1 &&
                     s.blend.dst_alpha == 0 && s.blend.op_alpha == 0);
  s.blend.write_mask = bits(r(reg::kRbColorMask), 0, 4);
  for (uint32_t i = 0; i < 4; ++i)
    s.blend.constant[i] = reg_float(r, reg::kRbBlendRed + i);

  const uint32_t dc = r(reg::kRbDepthControl);
  auto& d = s.depth_stencil;
  d.stencil_test = dc & 1u;
  d.depth_test = dc & 2u;
  d.depth_write = dc & 4u;
  d.depth_func = bits(dc, 4, 3);
  d.stencil_backface = dc & (1u << 7);
  d.stencil_func = bits(dc, 8, 3);
  d.stencil_fail = bits(dc, 11, 3);
  d.stencil_zpass = bits(dc, 14, 3);
  d.stencil_zfail = bits(dc, 17, 3);
  d.stencil_func_bf = bits(dc, 20, 3);
  d.stencil_fail_bf = bits(dc, 23, 3);
  d.stencil_zpass_bf = bits(dc, 26, 3);
  d.stencil_zfail_bf = bits(dc, 29, 3);
  const uint32_t srm = r(reg::kRbStencilRefMask);
  d.stencil_ref = bits(srm, 0, 8);
  d.stencil_mask = bits(srm, 8, 8);
  d.stencil_write_mask = bits(srm, 16, 8);
  const uint32_t srm_bf = r(reg::kRbStencilRefMaskBf);
  d.stencil_ref_bf = bits(srm_bf, 0, 8);
  d.stencil_mask_bf = bits(srm_bf, 8, 8);
  d.stencil_write_mask_bf = bits(srm_bf, 16, 8);

  const uint32_t mode = r(reg::kPaSuScModeCntl);
  s.raster.cull_front = mode & 1u;
  s.raster.cull_back = mode & 2u;
  s.raster.front_cw = mode & 4u;
  s.raster.msaa_enable = mode & (1u << 15);
  s.raster.multi_prim_ib_enable = mode & (1u << 21);
  const uint32_t cc = r(reg::kRbColorControl);
  s.raster.alpha_func = bits(cc, 0, 3);
  s.raster.alpha_test = cc & (1u << 3);
  s.raster.alpha_to_mask = cc & (1u << 4);
  s.raster.alpha_ref = reg_float(r, reg::kRbAlphaRef);

  const uint32_t surf = r(reg::kRbSurfaceInfo);
  s.surface.pitch_pixels = bits(surf, 0, 14);
  s.surface.msaa_samples_log2 = bits(surf, 16, 2);
  const uint32_t ci = r(reg::kRbColorInfo);
  s.surface.color_base_tiles = bits(ci, 0, 12);
  s.surface.color_format = bits(ci, 16, 4);
  s.surface.color_exp_bias = sign_extend(bits(ci, 20, 6), 6);
  const uint32_t di = r(reg::kRbDepthInfo);
  s.surface.depth_base_tiles = bits(di, 0, 12);
  s.surface.depth_format = bits(di, 16, 1);
  s.surface.edram_mode = bits(r(reg::kRbModeControl), 0, 3);

  s.sq_program_cntl = r(reg::kSqProgramCntl);
  s.sq_interpolator_cntl = r(reg::kSqInterpolatorCntl);
  s.vs_export_count = bits(s.sq_program_cntl, 20, 4) + 1;
  s.vs_export_mode = bits(s.sq_program_cntl, 24, 3);
  s.ps_export_mode = bits(s.sq_program_cntl, 27, 4);
  s.param_gen = s.sq_program_cntl & (1u << 18);
  s.indx_offset = r(reg::kVgtIndxOffset) & 0xFFFFFFu;
  s.multi_prim_reset_index = r(reg::kVgtMultiPrimIbResetIndx) & 0xFFFFFFu;
  return s;
}

template <typename R>
ResolveState decode_resolve_state_impl(const R& r) {
  ResolveState s;
  // r51: getenv era por draw (todo prepare); static no fast.
  static const bool no_r26 = std::getenv("F1_NO_R26_RESOLVE") != nullptr;
  if (r51_state_fast() ? no_r26 : std::getenv("F1_NO_R26_RESOLVE") != nullptr) {
    s.valid = true; return s;
  }
  s.valid = true;
  s.dest_base_raw = r(reg::kRbCopyDestBase);
  s.dest_pitch_raw = r(reg::kRbCopyDestPitch);
  s.dest_info_raw = r(reg::kRbCopyDestInfo);
  s.control_raw = r(reg::kRbCopyControl);
  s.source_select = bits(s.control_raw, 0, 3);
  s.sample_select = bits(s.control_raw, 4, 3);
  s.color_clear_enable = bits(s.control_raw, 8, 1) != 0;
  s.depth_clear_enable = bits(s.control_raw, 9, 1) != 0;
  s.copy_command = bits(s.control_raw, 20, 2);
  s.dest_address = s.dest_base_raw & kPhysicalMask;
  s.dest_pitch_pixels = bits(s.dest_pitch_raw, 0, 14);
  s.copy_height = bits(s.dest_pitch_raw, 16, 14);
  s.dest_endian128 = bits(s.dest_info_raw, 0, 3);
  s.dest_endian = static_cast<Endian>(s.dest_endian128 & 3u);
  s.dest_array = bits(s.dest_info_raw, 3, 1) != 0;
  s.dest_slice = bits(s.dest_info_raw, 4, 3);
  s.dest_format = bits(s.dest_info_raw, 7, 6);
  s.dest_swap = bits(s.dest_info_raw, 24, 1) != 0;
  return s;
}

template <typename R>
BlendState decode_blend_state_impl(const R& r, uint32_t target,
                                   const BlendState& rt0) {
  if (target == 0) return rt0;
  BlendState blend;
  const uint32_t bc = r(reg::kRbBlendControl1 + (target - 1));
  blend.src_color = bits(bc, 0, 5);
  blend.op_color = bits(bc, 5, 3);
  blend.dst_color = bits(bc, 8, 5);
  blend.src_alpha = bits(bc, 16, 5);
  blend.op_alpha = bits(bc, 21, 3);
  blend.dst_alpha = bits(bc, 24, 5);
  blend.enable = !(blend.src_color == 1 && blend.dst_color == 0 &&
                   blend.op_color == 0 && blend.src_alpha == 1 &&
                   blend.dst_alpha == 0 && blend.op_alpha == 0);
  blend.write_mask = bits(r(reg::kRbColorMask), 4 * target, 4);
  blend.constant = rt0.constant;
  return blend;
}

DrawState decode_draw_state(const ReadRegister& r) {
  return decode_draw_state_impl(r);
}
ResolveState decode_resolve_state(const ReadRegister& r) {
  return decode_resolve_state_impl(r);
}
BlendState decode_blend_state(const ReadRegister& r, uint32_t target,
                              const BlendState& rt0) {
  return decode_blend_state_impl(r, target, rt0);
}

bool parse_draw_packet(uint8_t opcode, std::span<const uint32_t> payload,
                       DrawPacket& out, std::string& error) {
  size_t i = 0;
  if (opcode == 0x22) {  // DRAW_INDX: viz query token primeiro
    if (payload.empty()) { error = "DRAW_INDX sem viz token"; return false; }
    out.viz_query = payload[i++];
  } else if (opcode != 0x36) {
    error = "opcode nao e DRAW_INDX/DRAW_INDX_2";
    return false;
  }
  if (i >= payload.size()) { error = "draw sem VGT_DRAW_INITIATOR"; return false; }
  const uint32_t init = payload[i++];
  out.prim_type = bits(init, 0, 6);
  out.source_select = bits(init, 6, 2);
  out.major_mode = bits(init, 8, 2);
  out.index32 = init & (1u << 11);
  out.num_indices = bits(init, 16, 16);
  if (out.source_select == 0) {  // DMA
    if (payload.size() - i < 2) { error = "draw DMA sem VGT_DMA_BASE/SIZE"; return false; }
    out.index_base = payload[i++];
    const uint32_t size = payload[i++];
    out.index_num_words = bits(size, 0, 24);
    out.index_endian = static_cast<Endian>(bits(size, 30, 2));
  } else if (out.source_select == 1) {
    error = "draw com indices imediatos (source_select=1) nao suportado";
    return false;
  } else if (out.source_select != 2) {
    error = "source_select invalido no draw";
    return false;
  }
  return true;
}

VertexFetchConstant decode_vertex_fetch_constant_dwords(uint32_t d0,
                                                        uint32_t d1) {
  VertexFetchConstant c;
  c.type = bits(d0, 0, 2);
  c.valid = c.type == 3;
  c.address_bytes = (bits(d0, 2, 30) << 2) & kPhysicalMask;
  c.endian = static_cast<Endian>(bits(d1, 0, 2));
  c.size_words = bits(d1, 2, 24);
  return c;
}
VertexFetchConstant decode_vertex_fetch_constant(const ReadRegister& r,
                                                 uint32_t vf_index) {
  VertexFetchConstant c;
  if (vf_index >= 96) return c;
  const uint32_t base = reg::kFetchConstantBase + (vf_index / 3) * 6 + (vf_index % 3) * 2;
  return decode_vertex_fetch_constant_dwords(r(base), r(base + 1));
}

TextureFetchConstant decode_texture_fetch_constant_dwords(
    std::span<const uint32_t, 6> dw) {
  TextureFetchConstant c;
  const uint32_t d0 = dw[0], d1 = dw[1], d2 = dw[2];
  const uint32_t d3 = dw[3], d4 = dw[4], d5 = dw[5];
  c.type = bits(d0, 0, 2);
  c.valid = c.type == 2;
  for (uint32_t i = 0; i < 4; ++i) c.sign[i] = bits(d0, 2 + 2 * i, 2);
  for (uint32_t i = 0; i < 3; ++i) c.clamp[i] = bits(d0, 10 + 3 * i, 3);
  c.pitch_pixels = bits(d0, 22, 9) << 5;
  c.tiled = d0 & (1u << 31);
  c.format = bits(d1, 0, 6);
  c.endian = static_cast<Endian>(bits(d1, 6, 2));
  c.stacked = d1 & (1u << 10);
  c.base_address = (bits(d1, 12, 20) << 12) & kPhysicalMask;
  c.dimension = bits(d5, 9, 2);
  if (c.dimension == 0) {
    c.width = bits(d2, 0, 24) + 1;
    c.height = 1;
  } else if (c.dimension == 2) {
    c.width = bits(d2, 0, 11) + 1;
    c.height = bits(d2, 11, 11) + 1;
    c.depth_or_stack = bits(d2, 22, 10) + 1;
  } else {
    c.width = bits(d2, 0, 13) + 1;
    c.height = bits(d2, 13, 13) + 1;
    c.depth_or_stack = bits(d2, 26, 6) + 1;
  }
  c.num_format_int = d3 & 1u;
  c.swizzle = bits(d3, 1, 12);
  c.exp_adjust = sign_extend(bits(d3, 13, 6), 6);
  c.mag_filter = bits(d3, 19, 2);
  c.min_filter = bits(d3, 21, 2);
  c.mip_filter = bits(d3, 23, 2);
  c.mip_min = bits(d4, 2, 4);
  c.mip_max = bits(d4, 6, 4);
  c.packed_mips = d5 & (1u << 11);
  c.mip_address = (bits(d5, 12, 20) << 12) & kPhysicalMask;
  return c;
}
TextureFetchConstant decode_texture_fetch_constant(const ReadRegister& r,
                                                   uint32_t tf_index) {
  TextureFetchConstant c;
  if (tf_index >= 32) return c;
  const uint32_t base = reg::kFetchConstantBase + tf_index * 6;
  const uint32_t dw[6] = {r(base),     r(base + 1), r(base + 2),
                          r(base + 3), r(base + 4), r(base + 5)};
  return decode_texture_fetch_constant_dwords(dw);
}
// Rodada53 frente B: snapshot bulk do estado (ver header). Tabela e
// switch gerados da mesma lista (instrument.py); slot duplicado
// 0x2002 = kRbColorInfo+1 e kRbDepthInfo sao o MESMO registrador no
// legado (header), bulk le nos dois slots e o switch serve um deles.
std::span<const uint32_t> draw_state_snapshot_indices() {
  static constexpr uint32_t kIndices[] = {
      reg::kPaClVportXScale + 0,
      reg::kPaClVportXScale + 1,
      reg::kPaClVportXScale + 2,
      reg::kPaClVportXScale + 3,
      reg::kPaClVportXScale + 4,
      reg::kPaClVportXScale + 5,
      reg::kPaClVteCntl,
      reg::kPaScWindowScissorTl,
      reg::kPaScWindowScissorBr,
      reg::kPaScScreenScissorTl,
      reg::kPaScScreenScissorBr,
      reg::kPaScWindowOffset,
      reg::kRbBlendControl0,
      reg::kRbColorMask,
      reg::kRbBlendRed + 0,
      reg::kRbBlendRed + 1,
      reg::kRbBlendRed + 2,
      reg::kRbBlendRed + 3,
      reg::kRbDepthControl,
      reg::kRbStencilRefMask,
      reg::kRbStencilRefMaskBf,
      reg::kPaSuScModeCntl,
      reg::kRbColorControl,
      reg::kRbAlphaRef,
      reg::kRbSurfaceInfo,
      reg::kRbColorInfo + 0,
      reg::kRbColorInfo + 1,
      reg::kRbColorInfo + 2,
      reg::kRbColorInfo + 3,
      reg::kRbDepthInfo,
      reg::kRbModeControl,
      reg::kSqProgramCntl,
      reg::kSqInterpolatorCntl,
      reg::kVgtIndxOffset,
      reg::kVgtMultiPrimIbResetIndx,
      reg::kRbCopyDestBase,
      reg::kRbCopyDestPitch,
      reg::kRbCopyDestInfo,
      reg::kRbCopyControl,
      reg::kRbBlendControl1 + 0,
      reg::kRbBlendControl1 + 1,
      reg::kRbBlendControl1 + 2};
  static_assert(sizeof(kIndices) / sizeof(kIndices[0]) == 42);
  return kIndices;
}
uint32_t decode_draw_state_snapshot(
    std::span<const uint32_t> values, DrawState& state,
    ResolveState& resolve, std::array<BlendState, 4>& blends,
    std::array<uint32_t, 4>& color_info_raw) {
  uint32_t unknown_reads = 0;
  if (values.size() < 42) return 42;
  const auto reader = [&unknown_reads, values](uint32_t index) -> uint32_t {
    switch (index) {
      case 0x210Fu: return values[0];  // reg::kPaClVportXScale + 0
      case 0x2110u: return values[1];  // reg::kPaClVportXScale + 1
      case 0x2111u: return values[2];  // reg::kPaClVportXScale + 2
      case 0x2112u: return values[3];  // reg::kPaClVportXScale + 3
      case 0x2113u: return values[4];  // reg::kPaClVportXScale + 4
      case 0x2114u: return values[5];  // reg::kPaClVportXScale + 5
      case 0x2206u: return values[6];  // reg::kPaClVteCntl
      case 0x2081u: return values[7];  // reg::kPaScWindowScissorTl
      case 0x2082u: return values[8];  // reg::kPaScWindowScissorBr
      case 0x200Eu: return values[9];  // reg::kPaScScreenScissorTl
      case 0x200Fu: return values[10];  // reg::kPaScScreenScissorBr
      case 0x2080u: return values[11];  // reg::kPaScWindowOffset
      case 0x2201u: return values[12];  // reg::kRbBlendControl0
      case 0x2104u: return values[13];  // reg::kRbColorMask
      case 0x2105u: return values[14];  // reg::kRbBlendRed + 0
      case 0x2106u: return values[15];  // reg::kRbBlendRed + 1
      case 0x2107u: return values[16];  // reg::kRbBlendRed + 2
      case 0x2108u: return values[17];  // reg::kRbBlendRed + 3
      case 0x2200u: return values[18];  // reg::kRbDepthControl
      case 0x210Du: return values[19];  // reg::kRbStencilRefMask
      case 0x210Cu: return values[20];  // reg::kRbStencilRefMaskBf
      case 0x2205u: return values[21];  // reg::kPaSuScModeCntl
      case 0x2202u: return values[22];  // reg::kRbColorControl
      case 0x210Eu: return values[23];  // reg::kRbAlphaRef
      case 0x2000u: return values[24];  // reg::kRbSurfaceInfo
      case 0x2001u: return values[25];  // reg::kRbColorInfo + 0
      case 0x2002u: return values[26];  // reg::kRbColorInfo + 1
      case 0x2003u: return values[27];  // reg::kRbColorInfo + 2
      case 0x2004u: return values[28];  // reg::kRbColorInfo + 3
      case 0x2208u: return values[30];  // reg::kRbModeControl
      case 0x2180u: return values[31];  // reg::kSqProgramCntl
      case 0x2182u: return values[32];  // reg::kSqInterpolatorCntl
      case 0x2102u: return values[33];  // reg::kVgtIndxOffset
      case 0x2103u: return values[34];  // reg::kVgtMultiPrimIbResetIndx
      case 0x2319u: return values[35];  // reg::kRbCopyDestBase
      case 0x231Au: return values[36];  // reg::kRbCopyDestPitch
      case 0x231Bu: return values[37];  // reg::kRbCopyDestInfo
      case 0x2318u: return values[38];  // reg::kRbCopyControl
      case 0x2209u: return values[39];  // reg::kRbBlendControl1 + 0
      case 0x220Au: return values[40];  // reg::kRbBlendControl1 + 1
      case 0x220Bu: return values[41];  // reg::kRbBlendControl1 + 2
      default: ++unknown_reads; return 0;
    }
  };
  state = decode_draw_state_impl(reader);
  resolve = decode_resolve_state_impl(reader);
  for (uint32_t i = 0; i < 4; ++i) {
    blends[i] = decode_blend_state_impl(reader, i, state.blend);
    color_info_raw[i] = values[25 + i];
  }
  return unknown_reads;
}


bool decode_index_buffer(const ReadGuestBytes& read_guest, const DrawPacket& p,
                         std::vector<uint32_t>& out, std::string& error) {
  out.clear();
  if (p.source_select != 0) { error = "decode_index_buffer: draw nao-DMA"; return false; }
  const uint32_t elem = p.index32 ? 4 : 2;
  const uint64_t needed_words = (uint64_t(p.num_indices) * elem + 1) / 2;
  if (needed_words > p.index_num_words) {
    error = "index buffer: num_indices excede VGT_DMA_SIZE.num_words";
    return false;
  }
  const uint32_t base = p.index_base & ~(elem - 1) & kPhysicalMask;
  const size_t bytes = size_t(p.num_indices) * elem;
  // Rodada39: scratch thread_local reusado (alloc por draw no
  // prepare; worker e unico, mas thread_local nao assume isso).
  thread_local std::vector<std::byte> raw_tls;
  raw_tls.resize(bytes);
  std::vector<std::byte>& raw = raw_tls;
  if (bytes && !read_guest(base, raw)) {
    error = "index buffer: leitura guest fora de range";
    return false;
  }
  out.resize(p.num_indices);
  for (uint32_t i = 0; i < p.num_indices; ++i) {
    if (p.index32) {
      uint32_t v;
      std::memcpy(&v, raw.data() + size_t(i) * 4, 4);
      out[i] = gpu_swap32(v, p.index_endian) & 0xFFFFFFu;
    } else {
      // Endian atua no dword: 8in32 troca a ordem dos dois índices 16-bit
      // dentro do dword além dos bytes; 16in32 troca os halfwords.
      const uint32_t dword_index = i / 2;
      uint32_t dw = 0;
      const size_t off = size_t(dword_index) * 4;
      if (off + 4 <= raw.size()) std::memcpy(&dw, raw.data() + off, 4);
      else std::memcpy(&dw, raw.data() + off, raw.size() - off);
      dw = gpu_swap32(dw, p.index_endian);
      out[i] = (i & 1) ? (dw >> 16) : (dw & 0xFFFFu);
    }
  }
  return true;
}

uint32_t vertex_format_bytes(uint32_t format) noexcept {
  switch (format) {
    case 6: case 7: case 16: case 17: return 4;    // 8_8_8_8, 2_10_10_10, 10_11_11, 11_11_10
    case 25: case 31: return 4;                    // 16_16, 16_16_FLOAT
    case 26: case 32: return 8;                    // 16_16_16_16(_FLOAT)
    case 33: case 36: return 4;                    // 32, 32_FLOAT
    case 34: case 37: return 8;                    // 32_32(_FLOAT)
    case 57: return 12;                            // 32_32_32_FLOAT
    case 35: case 38: return 16;                   // 32_32_32_32(_FLOAT)
    default: return 0;
  }
}

namespace {
// Rodada21 frente B: half->float por bits (exato, sem ldexp/divisao por
// componente; ldexp era chamada de libm por vertice nos formatos 31/32).
float half_to_float(uint16_t h) noexcept {
  const uint32_t sign = uint32_t(h & 0x8000u) << 16;
  const uint32_t exp = (h >> 10) & 0x1F;
  uint32_t frac = h & 0x3FF;
  uint32_t bits_out;
  if (exp == 31) {
    bits_out = sign | 0x7F800000u | (frac << 13);
  } else if (exp == 0) {
    if (frac == 0) {
      bits_out = sign;
    } else {
      int e = -14;
      while (!(frac & 0x400u)) { frac <<= 1; --e; }
      bits_out = sign | (uint32_t(e + 127) << 23) | ((frac & 0x3FFu) << 13);
    }
  } else {
    bits_out = sign | ((exp - 15 + 127) << 23) | (frac << 13);
  }
  float f;
  std::memcpy(&f, &bits_out, 4);
  return f;
}
// Reciprocas precomputadas em vez de divisao por componente (diferenca
// <=1 ulp vs divisao; irrelevante p/ atributo de vertice).
float norm_u(uint32_t v, uint32_t bits_n, bool is_signed, bool normalized) noexcept {
  if (!normalized) return static_cast<float>(is_signed ? sign_extend(v, bits_n)
                                                        : static_cast<int32_t>(v));
  if (is_signed) {
    const float inv = bits_n == 8 ? (1.0f / 127.0f)
                      : bits_n == 10 ? (1.0f / 511.0f)
                      : bits_n == 11 ? (1.0f / 1023.0f)
                      : bits_n == 16 ? (1.0f / 32767.0f) : 1.0f;
    return std::max(sign_extend(v, bits_n) * inv, -1.0f);
  }
  const float inv = bits_n == 8 ? (1.0f / 255.0f)
                    : bits_n == 10 ? (1.0f / 1023.0f)
                    : bits_n == 11 ? (1.0f / 2047.0f)
                    : bits_n == 16 ? (1.0f / 65535.0f)
                    : bits_n == 2 ? (1.0f / 3.0f) : 1.0f;
  return static_cast<float>(v) * inv;
}
}  // namespace

bool decode_vertex_attribute(const ReadGuestBytes& read_guest,
                             const VertexFetchConstant& c,
                             const VertexAttributeFetch& f, uint32_t vertex_count,
                             std::vector<std::array<float, 4>>& out,
                             std::string& error) {
  out.clear();
  if (!c.valid) { error = "vfetch: fetch constant invalida (type!=vertex)"; return false; }
  const uint32_t fmt_bytes = vertex_format_bytes(f.format);
  if (!fmt_bytes) {
    error = "vfetch: VertexFormat " + std::to_string(f.format) + " nao suportado";
    return false;
  }
  if (f.stride_dwords == 0 && vertex_count > 1) {
    // stride 0 = mesmo vértice p/ todos (válido em hardware); mantém.
  }
  const int64_t first_dword = f.offset_dwords;
  const int64_t last_dword = vertex_count == 0 ? first_dword
      : first_dword + int64_t(vertex_count - 1) * f.stride_dwords +
            (fmt_bytes + 3) / 4;
  // Rodada11 (evidência VM): draw 3 vértices stride 7dw fmt57 precisa
  // last_dw=17 e size_words=21 — buffer exato de 3*7=21 dwords. O campo
  // SIZE da vertex fetch constant é em dwords, não words de 16-bit.
  const int64_t size_dwords = int64_t(c.size_words);
  if (first_dword < 0 || last_dword > size_dwords) {
    char buf[256];
    std::snprintf(buf, sizeof(buf),
        "vfetch: atributo excede size da fetch constant "
        "(vf=%u fmt=%u stride_dw=%u offset_dw=%lld vertex_count=%u "
        "size_words=%u size_dw=%lld last_dw=%lld addr=0x%08x endian=%u)",
        f.vf_index, f.format, f.stride_dwords, (long long)first_dword,
        vertex_count, c.size_words, (long long)size_dwords,
        (long long)last_dword, c.address_bytes, uint32_t(c.endian));
    error = buf;
    return false;
  }
  const float exp_scale = std::ldexp(1.0f, f.exp_adjust);
  // Rodada21 frente B: leitura bulk do footprint inteiro num unico
  // read_guest. O caminho legado chamava read_guest POR VERTICE, e cada
  // chamada no runner paga 3 mutex + varredura linear das alocacoes
  // fisicas (guest_address_from_physical + is_accessible x2) — vertex_ms
  // era 177us/draw na VM r21 base. Fallback legado se o bulk falhar
  // (footprint cruzando alocacoes, onde por-vertice ainda resolve) ou
  // F1_VERTEX_BULK=0 (A/B mesmo binario).
  static const bool bulk_on = [] {
    const char* e = std::getenv("F1_VERTEX_BULK");
    return !e || std::strcmp(e, "0") != 0;
  }();
  // Rodada39: bulk thread_local reusado entre atributos/draws
  // (alloc+free por atributo no prepare).
  thread_local std::vector<std::byte> bulk_tls;
  std::span<const std::byte> bulk;
  const int64_t bulk_dwords = last_dword - first_dword;
  if (bulk_on && vertex_count > 1 && bulk_dwords > 0 &&
      bulk_dwords <= (16 << 20) / 4) {
    bulk_tls.resize(size_t(bulk_dwords) * 4);
    std::span<std::byte> bulk_rw(bulk_tls.data(),
                                 size_t(bulk_dwords) * 4);
    const uint32_t bulk_addr =
        c.address_bytes + static_cast<uint32_t>(first_dword * 4);
    if (read_guest(bulk_addr & kPhysicalMask, bulk_rw)) bulk = bulk_rw;
  }
  // Rodada40: fast path bulk p/ float/half (attr_ms era o maior
  // sub-custo do vertex_ms: copia raw+switch+lambdas por vertice e
  // assign zerando float4 antes de sobrescrever).
  if (!bulk.empty() &&
      (f.format == 36 || f.format == 37 || f.format == 57 ||
       f.format == 38 || f.format == 31 || f.format == 32)) {
    out.resize(vertex_count);
    const uint32_t comps = (f.format == 31 || f.format == 32)
                               ? fmt_bytes / 2 : fmt_bytes / 4;
    // r51: float contiguo endian-none sem exp = memcpy do bulk
    // (w/comp ausente corrigido depois; 38 e exato inteiro).
    if (r51_attr_fast() && f.format != 31 && f.format != 32 &&
        c.endian == Endian::kNone && f.exp_adjust == 0 &&
        uint32_t(f.stride_dwords) * 4 == fmt_bytes) {
      std::memcpy(out.data(), bulk.data(),
                  size_t(vertex_count) * fmt_bytes);
      if (comps < 4)
        for (auto& dst : out) {
          for (uint32_t i = comps; i < 3; ++i) dst[i] = 0.0f;
          dst[3] = 1.0f;
        }
      return true;
    }
    for (uint32_t v = 0; v < vertex_count; ++v) {
      const std::byte* src =
          bulk.data() + size_t(int64_t(v) * f.stride_dwords) * 4;
      auto& dst = out[v];
      dst = {0.0f, 0.0f, 0.0f, 1.0f};
      if (f.format == 31 || f.format == 32) {
        // Endian por dword antes de ler halfs (igual ao generico).
        uint32_t dw[2] = {0, 0};
        std::memcpy(dw, src, fmt_bytes);
        for (uint32_t d = 0; d * 4 < fmt_bytes; ++d)
          dw[d] = gpu_swap32(dw[d], c.endian);
        const uint16_t* halfs = reinterpret_cast<const uint16_t*>(dw);
        for (uint32_t i = 0; i < comps; ++i)
          dst[i] = half_to_float(halfs[i]);
      } else {
        for (uint32_t i = 0; i < comps; ++i) {
          uint32_t w;
          std::memcpy(&w, src + i * 4, 4);
          w = gpu_swap32(w, c.endian);
          std::memcpy(&dst[i], &w, 4);
        }
      }
      if (f.exp_adjust != 0)
        for (float& x : dst) x *= exp_scale;
    }
    return true;
  }
  // r51: formatos que caiam no generico por vertice (memcpy raw +
  // loop endian + lambdas + switch): bulk direto, semantica
  // identica ao generico (swap por dword, norm_u, exp em tudo).
  if (!bulk.empty() && r51_attr_fast() &&
      (f.format == 6 || f.format == 7 || f.format == 16 ||
       f.format == 17 || f.format == 25 || f.format == 26 ||
       f.format == 33 || f.format == 34 || f.format == 35)) {
    out.resize(vertex_count);
    static const bool no_fmt16_norm =
        std::getenv("F1_NO_FMT16_NORM") != nullptr;
    for (uint32_t v = 0; v < vertex_count; ++v) {
      const std::byte* src =
          bulk.data() + size_t(int64_t(v) * f.stride_dwords) * 4;
      auto& dst = out[v];
      dst = {0.0f, 0.0f, 0.0f, 1.0f};
      uint32_t dw[4] = {0, 0, 0, 0};
      std::memcpy(dw, src, fmt_bytes);
      for (uint32_t d = 0; d * 4 < fmt_bytes; ++d)
        dw[d] = gpu_swap32(dw[d], c.endian);
      const uint32_t w = dw[0];
      switch (f.format) {
        case 6:
          for (int i = 0; i < 4; ++i)
            dst[i] = norm_u((w >> (8 * i)) & 0xFFu, 8, f.is_signed,
                            f.is_normalized);
          break;
        case 7:
          dst[0] = norm_u(bits(w, 0, 10), 10, f.is_signed, f.is_normalized);
          dst[1] = norm_u(bits(w, 10, 10), 10, f.is_signed, f.is_normalized);
          dst[2] = norm_u(bits(w, 20, 10), 10, f.is_signed, f.is_normalized);
          dst[3] = norm_u(bits(w, 30, 2), 2, f.is_signed, f.is_normalized);
          break;
        case 16: case 17: {
          if (!no_fmt16_norm && f.is_normalized) {
            if (f.format == 16) {
              dst[0] = norm_u(bits(w, 0, 10), 10, f.is_signed, true);
              dst[1] = norm_u(bits(w, 10, 11), 11, f.is_signed, true);
              dst[2] = norm_u(bits(w, 21, 11), 11, f.is_signed, true);
            } else {
              dst[0] = norm_u(bits(w, 0, 11), 11, f.is_signed, true);
              dst[1] = norm_u(bits(w, 11, 11), 11, f.is_signed, true);
              dst[2] = norm_u(bits(w, 22, 10), 10, f.is_signed, true);
            }
          } else {
            auto ufloat = [](uint32_t val, uint32_t mant_bits) {
              const uint32_t exp = val >> mant_bits,
                             frac = val & ((1u << mant_bits) - 1);
              if (exp == 0)
                return std::ldexp(float(frac) / float(1u << mant_bits), -14);
              if (exp == 31) return frac ? NAN : INFINITY;
              return std::ldexp(1.0f + float(frac) / float(1u << mant_bits),
                                int(exp) - 15);
            };
            if (f.format == 16) {
              dst[0] = ufloat(bits(w, 0, 10), 5);
              dst[1] = ufloat(bits(w, 10, 11), 6);
              dst[2] = ufloat(bits(w, 21, 11), 6);
            } else {
              dst[0] = ufloat(bits(w, 0, 11), 6);
              dst[1] = ufloat(bits(w, 11, 11), 6);
              dst[2] = ufloat(bits(w, 22, 10), 5);
            }
          }
          dst[3] = 1.0f;
          break;
        }
        case 25: case 26: {
          const uint16_t* halfs = reinterpret_cast<const uint16_t*>(dw);
          for (uint32_t i = 0; i < fmt_bytes / 2; ++i)
            dst[i] = norm_u(halfs[i], 16, f.is_signed, f.is_normalized);
          break;
        }
        case 33: case 34: case 35:
          for (uint32_t i = 0; i < fmt_bytes / 4; ++i)
            dst[i] = static_cast<float>(static_cast<int32_t>(dw[i]));
          break;
        default:
          break;
      }
      if (f.exp_adjust != 0)
        for (float& x : dst) x *= exp_scale;
    }
    return true;
  }
  out.assign(vertex_count, {0.0f, 0.0f, 0.0f, 1.0f});
  std::byte raw_storage[16];
  std::span<std::byte> raw(raw_storage, fmt_bytes);
  for (uint32_t v = 0; v < vertex_count; ++v) {
    if (!bulk.empty()) {
      const size_t off = size_t(int64_t(v) * f.stride_dwords) * 4;
      std::memcpy(raw_storage, bulk.data() + off, fmt_bytes);
    } else {
      const int64_t byte_off = (first_dword + int64_t(v) * f.stride_dwords) * 4;
      const uint32_t addr = c.address_bytes + static_cast<uint32_t>(byte_off);
      if (!read_guest(addr & kPhysicalMask, raw)) {
        error = "vfetch: leitura guest fora de range";
        return false;
      }
    }
    // Endian por dword, depois interpreta little-endian host.
    for (uint32_t d = 0; d * 4 < fmt_bytes; ++d) {
      uint32_t w = 0;
      std::memcpy(&w, raw.data() + d * 4, std::min(4u, fmt_bytes - d * 4));
      w = gpu_swap32(w, c.endian);
      std::memcpy(raw.data() + d * 4, &w, std::min(4u, fmt_bytes - d * 4));
    }
    auto u32 = [&](uint32_t o) { uint32_t x; std::memcpy(&x, raw.data() + o, 4); return x; };
    auto u16 = [&](uint32_t o) { uint16_t x; std::memcpy(&x, raw.data() + o, 2); return x; };
    auto f32 = [&](uint32_t o) { float x; std::memcpy(&x, raw.data() + o, 4); return x; };
    auto& dst = out[v];
    switch (f.format) {
      case 6:  // 8_8_8_8
        for (int i = 0; i < 4; ++i)
          dst[i] = norm_u(raw[i] == std::byte{} ? 0 : uint8_t(raw[i]), 8,
                          f.is_signed, f.is_normalized);
        break;
      case 7: {  // 2_10_10_10 (w nos bits altos)
        const uint32_t w = u32(0);
        dst[0] = norm_u(bits(w, 0, 10), 10, f.is_signed, f.is_normalized);
        dst[1] = norm_u(bits(w, 10, 10), 10, f.is_signed, f.is_normalized);
        dst[2] = norm_u(bits(w, 20, 10), 10, f.is_signed, f.is_normalized);
        dst[3] = norm_u(bits(w, 30, 2), 2, f.is_signed, f.is_normalized);
        break;
      }
      case 16: case 17: {  // 10_11_11 / 11_11_10 float (unsigned float)
        auto ufloat = [](uint32_t v, uint32_t mant_bits) {
          const uint32_t exp = v >> mant_bits, frac = v & ((1u << mant_bits) - 1);
          if (exp == 0) return std::ldexp(float(frac) / float(1u << mant_bits), -14);
          if (exp == 31) return frac ? NAN : INFINITY;
          return std::ldexp(1.0f + float(frac) / float(1u << mant_bits), int(exp) - 15);
        };
        const uint32_t w = u32(0);
        // Rodada28: fmt16/17 com sign+normalized no fetch e normal
        // packed (10/11/11 signed norm), nao ufloat: decodificar como
        // float dava 50176/inf nos atributos de cena e PS preto.
        // F1_NO_FMT16_NORM=1 = legado ufloat.
        static const bool no_fmt16_norm =
            std::getenv("F1_NO_FMT16_NORM") != nullptr;
        if (!no_fmt16_norm && f.is_normalized) {
          if (f.format == 16) {
            dst[0] = norm_u(bits(w, 0, 10), 10, f.is_signed, true);
            dst[1] = norm_u(bits(w, 10, 11), 11, f.is_signed, true);
            dst[2] = norm_u(bits(w, 21, 11), 11, f.is_signed, true);
          } else {
            dst[0] = norm_u(bits(w, 0, 11), 11, f.is_signed, true);
            dst[1] = norm_u(bits(w, 11, 11), 11, f.is_signed, true);
            dst[2] = norm_u(bits(w, 22, 10), 10, f.is_signed, true);
          }
        } else if (f.format == 16) {
          dst[0] = ufloat(bits(w, 0, 10), 5);
          dst[1] = ufloat(bits(w, 10, 11), 6);
          dst[2] = ufloat(bits(w, 21, 11), 6);
        } else {
          dst[0] = ufloat(bits(w, 0, 11), 6);
          dst[1] = ufloat(bits(w, 11, 11), 6);
          dst[2] = ufloat(bits(w, 22, 10), 5);
        }
        dst[3] = 1.0f;
        break;
      }
      case 25: case 26:
        for (uint32_t i = 0; i < fmt_bytes / 2; ++i)
          dst[i] = norm_u(u16(i * 2), 16, f.is_signed, f.is_normalized);
        break;
      case 31: case 32:
        for (uint32_t i = 0; i < fmt_bytes / 2; ++i) dst[i] = half_to_float(u16(i * 2));
        break;
      case 33: dst[0] = static_cast<float>(static_cast<int32_t>(u32(0))); break;
      case 34:
        dst[0] = static_cast<float>(static_cast<int32_t>(u32(0)));
        dst[1] = static_cast<float>(static_cast<int32_t>(u32(4)));
        break;
      case 35:
        for (int i = 0; i < 4; ++i)
          dst[i] = static_cast<float>(static_cast<int32_t>(u32(i * 4)));
        break;
      case 36: case 37: case 57: case 38:
        for (uint32_t i = 0; i < fmt_bytes / 4; ++i) dst[i] = f32(i * 4);
        break;
      default:
        error = "vfetch: formato nao suportado";
        return false;
    }
    if (f.exp_adjust != 0)
      for (float& x : dst) x *= exp_scale;
  }
  return true;
}

bool read_vertex_buffer_dwords(const ReadGuestBytes& read_guest,
                               const VertexFetchConstant& c,
                               std::vector<uint32_t>& out_dwords,
                               std::string& error) {
  out_dwords.clear();
  if (!c.valid) {
    error = "vfetch SSBO: fetch constant invalida (type!=vertex)";
    return false;
  }
  // size_words = tamanho em dwords (rodada11). Teto: buffer de vertice
  // legitimo nao passa de 16 MiB neste titulo; acima e constante lixo.
  if (c.size_words == 0 || c.size_words > (1u << 22)) {
    error = "vfetch SSBO: size_words implausivel (" +
            std::to_string(c.size_words) + ")";
    return false;
  }
  // Rodada21 frente B: le direto no destino e troca endian in-place
  // (era raw + copia dword a dword; buffer do loading tem ~90k dwords).
  out_dwords.resize(c.size_words);
  std::span<std::byte> raw(
      reinterpret_cast<std::byte*>(out_dwords.data()),
      size_t(c.size_words) * 4);
  if (!read_guest(c.address_bytes & kPhysicalMask, raw)) {
    error = "vfetch SSBO: leitura guest fora de range (addr=0x" +
            std::to_string(c.address_bytes) + ")";
    out_dwords.clear();
    return false;
  }
  if (c.endian != Endian::kNone) {
    // r56a: swap 2 dwords por uint64 (SWAR exato p/ 8in16/8in32/
    // 16in32; era gpu_swap32 escalar por dword no buffer SSBO).
    // Rollback F1_R56A_SSBO_SWAP=0 = escalar legado.
    static const bool swar = [] {
      const char* e = std::getenv("F1_R56A_SSBO_SWAP");
      return !e || std::strcmp(e, "0") != 0;
    }();
    uint32_t i = 0;
    if (swar) {
      for (; i + 2 <= c.size_words; i += 2) {
        uint64_t w;
        std::memcpy(&w, &out_dwords[i], 8);
        switch (c.endian) {
          case Endian::k8in16:
            w = ((w & 0x00FF00FF00FF00FFull) << 8) |
                ((w & 0xFF00FF00FF00FF00ull) >> 8);
            break;
          case Endian::k8in32:
            w = ((w & 0x000000FF000000FFull) << 24) |
                ((w & 0x0000FF000000FF00ull) << 8) |
                ((w & 0x00FF000000FF0000ull) >> 8) |
                ((w & 0xFF000000FF000000ull) >> 24);
            break;
          case Endian::k16in32:
            w = ((w & 0x0000FFFF0000FFFFull) << 16) |
                ((w & 0xFFFF0000FFFF0000ull) >> 16);
            break;
          default:
            break;
        }
        std::memcpy(&out_dwords[i], &w, 8);
      }
    }
    for (; i < c.size_words; ++i)
      out_dwords[i] = gpu_swap32(out_dwords[i], c.endian);
  }
  return true;
}

// ---------------------------------------------------------------- BC decode
namespace {
void bc_color_endpoints(uint16_t c0, uint16_t c1, bool four_color,
                        uint8_t colors[4][4]) noexcept {
  auto expand = [](uint16_t c, uint8_t* rgba) {
    const uint32_t r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    rgba[0] = uint8_t((r << 3) | (r >> 2));
    rgba[1] = uint8_t((g << 2) | (g >> 4));
    rgba[2] = uint8_t((b << 3) | (b >> 2));
    rgba[3] = 255;
  };
  expand(c0, colors[0]);
  expand(c1, colors[1]);
  if (four_color) {
    for (int i = 0; i < 3; ++i) {
      colors[2][i] = uint8_t((2 * colors[0][i] + colors[1][i] + 1) / 3);
      colors[3][i] = uint8_t((colors[0][i] + 2 * colors[1][i] + 1) / 3);
    }
    colors[2][3] = colors[3][3] = 255;
  } else {
    for (int i = 0; i < 3; ++i)
      colors[2][i] = uint8_t((colors[0][i] + colors[1][i] + 1) / 2);
    colors[2][3] = 255;
    colors[3][0] = colors[3][1] = colors[3][2] = colors[3][3] = 0;
  }
}
}  // namespace

void decode_bc_block(uint32_t format, const uint8_t* block,
                     uint8_t* rgba) noexcept {
  const uint8_t* color_block = block + (format == 18 ? 0 : 8);
  uint16_t c0, c1;
  std::memcpy(&c0, color_block, 2);
  std::memcpy(&c1, color_block + 2, 2);
  uint32_t indices;
  std::memcpy(&indices, color_block + 4, 4);
  uint8_t colors[4][4];
  // BC2/BC3 sempre 4 cores; BC1 4 cores se c0>c1, senão 3+transparente.
  bc_color_endpoints(c0, c1, format != 18 || c0 > c1, colors);
  uint8_t alphas[16];
  if (format == 19) {  // BC2: alpha 4-bit explícito
    for (int i = 0; i < 16; ++i) {
      const uint8_t nib = (block[i / 2] >> ((i & 1) * 4)) & 0xF;
      alphas[i] = uint8_t((nib << 4) | nib);
    }
  } else if (format == 20) {  // BC3: alpha interpolado
    const uint32_t a0 = block[0], a1 = block[1];
    uint8_t table[8];
    table[0] = uint8_t(a0);
    table[1] = uint8_t(a1);
    if (a0 > a1) {
      for (int i = 1; i <= 6; ++i)
        table[1 + i] = uint8_t(((7 - i) * a0 + i * a1 + 3) / 7);
    } else {
      for (int i = 1; i <= 4; ++i)
        table[1 + i] = uint8_t(((5 - i) * a0 + i * a1 + 2) / 5);
      table[6] = 0;
      table[7] = 255;
    }
    uint64_t abits = 0;
    std::memcpy(&abits, block + 2, 6);
    for (int i = 0; i < 16; ++i) alphas[i] = table[(abits >> (3 * i)) & 7];
  } else {
    std::memset(alphas, 255, 16);
  }
  for (int i = 0; i < 16; ++i) {
    const uint32_t idx = (indices >> (2 * i)) & 3;
    uint8_t* px = rgba + i * 4;
    std::memcpy(px, colors[idx], 4);
    if (format != 18) px[3] = alphas[i];
    else if (c0 <= c1 && idx == 3) px[3] = 0;
  }
}

// ------------------------------------------------------------ textura 2D
// Detile + mips + formatos. Endereçamento tiled, layout de mips e offsets do
// packed tail seguem as definições públicas do Xenia (BSD-3, ver
// LICENSE-THIRD-PARTY.md) como especificação de hardware:
//  - GetTiledOffset2D (texture_util.cc): macro tile 32x32 blocos + micro
//    tile, pitch em blocos alinhado a 32. A fórmula abaixo é a transcrição
//    aritmética desse endereçamento (fato de hardware), não código copiado
//    de outro arquivo.
//  - GetGuestTextureLayout: mips com padding p/ next_pow2(base)>>level,
//    stride de nível alinhado a 4 KiB, linha linear alinhada a 256 B.
//  - GetPackedMipLevel/GetPackedMipOffset: níveis com lado menor <=16
//    texels compartilham um tail; offsets em texels convertidos p/ blocos.
// Componentes: x = campo baixo do texel (ex.: 8_8_8_8 x=bits0-7, 5_6_5
// x=bits0-4). A saída RGBA8 guarda x,y,z,w nessa ordem; o swizzle da fetch
// constant (ex.: .zyxw do A8R8G8B8) é aplicado depois, na image view.
// Preenchimento de componentes ausentes (como o mapeamento host do Xenia):
// 1 componente replica p/ os 4; 2 componentes -> (x,y,0,1); 3 -> (x,y,z,1).
// Sign gamma: aceito pass-through. O hardware lineariza na amostragem e o
// RT gamma re-encoda na escrita; nosso host RT é UNORM sem encode, então
// linearizar aqui só escureceria o menu. Revisitar se o RT virar sRGB/gamma.
// Sign signed/biased, exp_adjust!=0, num_format inteiro: gate (não cabem
// fielmente em RGBA8 UNORM). Float/16-bit: clamp [0,1] + quantiza (lossy).
namespace {

struct TextureFormatInfo {
  uint32_t base_format;  // alias *_AS_* resolvido
  uint32_t block_width, block_height;
  uint32_t bytes_per_block;
  uint32_t components;   // componentes reais (antes do preenchimento)
};

bool texture_format_info(uint32_t format, TextureFormatInfo& info) noexcept {
  uint32_t base = format;
  switch (format) {  // aliases de resampling: mesmo storage do formato base
    case 50: case 62: base = 6; break;    // 8_8_8_8_AS_16.. / _GAMMA_EDRAM
    case 51: base = 18; break;            // DXT1_AS_16_16_16_16
    case 52: base = 19; break;
    case 53: base = 20; break;
    case 54: base = 7; break;             // 2_10_10_10_AS_16_16_16_16
    case 55: base = 16; break;
    case 56: base = 17; break;
    case 61: base = 58; break;            // DXT3A_AS_1_1_1_1
    default: break;
  }
  info = {base, 1, 1, 0, 4};
  switch (base) {
    case 2: case 8: case 9:   // 8, 8_A, 8_B
      info.bytes_per_block = 1; info.components = 1; return true;
    case 3: case 15:          // 1_5_5_5, 4_4_4_4
      info.bytes_per_block = 2; info.components = 4; return true;
    case 4: case 5:           // 5_6_5, 6_5_5
      info.bytes_per_block = 2; info.components = 3; return true;
    case 6: case 14: case 7:  // 8_8_8_8(_A), 2_10_10_10
      info.bytes_per_block = 4; info.components = 4; return true;
    case 10:                  // 8_8
      info.bytes_per_block = 2; info.components = 2; return true;
    case 16: case 17:         // 10_11_11, 11_11_10 (float)
      info.bytes_per_block = 4; info.components = 3; return true;
    case 18:                  // DXT1
      info.block_width = info.block_height = 4;
      info.bytes_per_block = 8; info.components = 4; return true;
    case 19: case 20:         // DXT2_3, DXT4_5
      info.block_width = info.block_height = 4;
      info.bytes_per_block = 16; info.components = 4; return true;
    case 23:                  // 32 (unorm 32-bit, 1 componente)
      info.bytes_per_block = 4; info.components = 1; return true;
    case 24:                  // 16
      info.bytes_per_block = 2; info.components = 1; return true;
    case 25:                  // 16_16
      info.bytes_per_block = 4; info.components = 2; return true;
    case 26:                  // 16_16_16_16
      info.bytes_per_block = 8; info.components = 4; return true;
    case 30:                  // 16_FLOAT
      info.bytes_per_block = 2; info.components = 1; return true;
    case 31:                  // 16_16_FLOAT
      info.bytes_per_block = 4; info.components = 2; return true;
    case 32:                  // 16_16_16_16_FLOAT
      info.bytes_per_block = 8; info.components = 4; return true;
    case 36:                  // 32_FLOAT
      info.bytes_per_block = 4; info.components = 1; return true;
    case 37:                  // 32_32_FLOAT
      info.bytes_per_block = 8; info.components = 2; return true;
    case 57:                  // 32_32_32_FLOAT
      info.bytes_per_block = 12; info.components = 3; return true;
    case 38:                  // 32_32_32_32_FLOAT
      info.bytes_per_block = 16; info.components = 4; return true;
    case 49:                  // DXN (2 blocos BC4: x,y)
      info.block_width = info.block_height = 4;
      info.bytes_per_block = 16; info.components = 2; return true;
    case 58: case 59:         // DXT3A (alpha 4-bit), DXT5A (BC4)
      info.block_width = info.block_height = 4;
      info.bytes_per_block = 8; info.components = 1; return true;
    default:
      return false;
  }
}

uint32_t align_up(uint32_t v, uint32_t alignment) noexcept {
  return (v + alignment - 1) / alignment * alignment;
}
uint32_t ceil_div(uint32_t v, uint32_t d) noexcept { return (v + d - 1) / d; }
uint32_t next_pow2_u32(uint32_t v) noexcept {
  uint32_t p = 1;
  while (p < v) p <<= 1;
  return p;
}
uint32_t log2_ceil_u32(uint32_t v) noexcept {
  uint32_t l = 0;
  while ((1u << l) < v) ++l;
  return l;
}
uint32_t log2_floor_u32(uint32_t v) noexcept {
  uint32_t l = 0;
  while ((v >> (l + 1)) != 0) ++l;
  return l;
}
uint8_t quantize_clamp(float f) noexcept {
  if (!(f > 0.0f)) return 0;  // NaN/negativo -> 0
  if (f >= 1.0f) return 255;
  return static_cast<uint8_t>(f * 255.0f + 0.5f);
}
uint8_t expand_bits(uint32_t v, uint32_t bits_n) noexcept {
  const uint32_t maxv = (1u << bits_n) - 1;
  return static_cast<uint8_t>((v * 255 + maxv / 2) / maxv);
}

// Bloco BC4 (alpha interpolado, igual ao bloco alpha do BC3) -> 16 valores.
void decode_bc4_block(const uint8_t* block, uint8_t out[16]) noexcept {
  const uint32_t a0 = block[0], a1 = block[1];
  uint8_t table[8];
  table[0] = uint8_t(a0);
  table[1] = uint8_t(a1);
  if (a0 > a1) {
    for (int i = 1; i <= 6; ++i) table[1 + i] = uint8_t(((7 - i) * a0 + i * a1 + 3) / 7);
  } else {
    for (int i = 1; i <= 4; ++i) table[1 + i] = uint8_t(((5 - i) * a0 + i * a1 + 2) / 5);
    table[6] = 0;
    table[7] = 255;
  }
  uint64_t abits = 0;
  std::memcpy(&abits, block + 2, 6);
  for (int i = 0; i < 16; ++i) out[i] = table[(abits >> (3 * i)) & 7];
}

// Um elemento (texel ou bloco 4x4) já com endian aplicado -> pixels RGBA8
// row-major dentro do bloco (block_width*block_height pixels).
void decode_texture_element(const TextureFormatInfo& info, const uint8_t* el,
                            uint8_t* rgba) noexcept {
  auto u16 = [&](uint32_t o) {
    uint16_t v; std::memcpy(&v, el + o, 2); return uint32_t(v);
  };
  auto u32 = [&](uint32_t o) {
    uint32_t v; std::memcpy(&v, el + o, 4); return v;
  };
  auto f32 = [&](uint32_t o) {
    float v; std::memcpy(&v, el + o, 4); return v;
  };
  switch (info.base_format) {
    case 18: case 19: case 20:
      decode_bc_block(info.base_format, el, rgba);
      return;
    case 49: {  // DXN
      uint8_t xs[16], ys[16];
      decode_bc4_block(el, xs);
      decode_bc4_block(el + 8, ys);
      for (int i = 0; i < 16; ++i) {
        rgba[i * 4 + 0] = xs[i];
        rgba[i * 4 + 1] = ys[i];
        rgba[i * 4 + 2] = 0;
        rgba[i * 4 + 3] = 255;
      }
      return;
    }
    case 58:  // DXT3A: 16 valores 4-bit
      for (int i = 0; i < 16; ++i) {
        const uint8_t nib = (el[i / 2] >> ((i & 1) * 4)) & 0xF;
        rgba[i * 4] = uint8_t((nib << 4) | nib);
        rgba[i * 4 + 1] = rgba[i * 4 + 2] = 0;
        rgba[i * 4 + 3] = 255;
      }
      return;
    case 59: {  // DXT5A: BC4
      uint8_t vs[16];
      decode_bc4_block(el, vs);
      for (int i = 0; i < 16; ++i) {
        rgba[i * 4] = vs[i];
        rgba[i * 4 + 1] = rgba[i * 4 + 2] = 0;
        rgba[i * 4 + 3] = 255;
      }
      return;
    }
    default:
      break;
  }
  uint8_t px[4] = {0, 0, 0, 255};
  switch (info.base_format) {
    case 2: case 8: case 9:
      px[0] = el[0];
      break;
    case 3: {  // 1_5_5_5: x5 y5 z5 w1 (baixo->alto)
      const uint32_t v = u16(0);
      px[0] = expand_bits(bits(v, 0, 5), 5);
      px[1] = expand_bits(bits(v, 5, 5), 5);
      px[2] = expand_bits(bits(v, 10, 5), 5);
      px[3] = bits(v, 15, 1) ? 255 : 0;
      break;
    }
    case 4: {  // 5_6_5: x5 y6 z5
      const uint32_t v = u16(0);
      px[0] = expand_bits(bits(v, 0, 5), 5);
      px[1] = expand_bits(bits(v, 5, 6), 6);
      px[2] = expand_bits(bits(v, 11, 5), 5);
      break;
    }
    case 5: {  // 6_5_5: x5 y5 z6
      const uint32_t v = u16(0);
      px[0] = expand_bits(bits(v, 0, 5), 5);
      px[1] = expand_bits(bits(v, 5, 5), 5);
      px[2] = expand_bits(bits(v, 10, 6), 6);
      break;
    }
    case 6: case 14:  // 8_8_8_8: x=byte baixo
      px[0] = el[0]; px[1] = el[1]; px[2] = el[2]; px[3] = el[3];
      break;
    case 7: {  // 2_10_10_10: x10 y10 z10 w2
      const uint32_t v = u32(0);
      px[0] = expand_bits(bits(v, 0, 10), 10);
      px[1] = expand_bits(bits(v, 10, 10), 10);
      px[2] = expand_bits(bits(v, 20, 10), 10);
      px[3] = expand_bits(bits(v, 30, 2), 2);
      break;
    }
    case 10:  // 8_8
      px[0] = el[0]; px[1] = el[1];
      break;
    case 15: {  // 4_4_4_4: nibbles baixo->alto
      const uint32_t v = u16(0);
      for (int i = 0; i < 4; ++i) px[i] = expand_bits(bits(v, 4 * i, 4), 4);
      break;
    }
    case 16: case 17: {  // 10_11_11 / 11_11_10 float sem sinal
      auto ufloat = [](uint32_t v, uint32_t mant_bits) {
        const uint32_t exp = v >> mant_bits, frac = v & ((1u << mant_bits) - 1);
        if (exp == 0) return std::ldexp(float(frac) / float(1u << mant_bits), -14);
        if (exp == 31) return frac ? NAN : INFINITY;
        return std::ldexp(1.0f + float(frac) / float(1u << mant_bits), int(exp) - 15);
      };
      const uint32_t v = u32(0);
      if (info.base_format == 16) {
        px[0] = quantize_clamp(ufloat(bits(v, 0, 10), 5));
        px[1] = quantize_clamp(ufloat(bits(v, 10, 11), 6));
        px[2] = quantize_clamp(ufloat(bits(v, 21, 11), 6));
      } else {
        px[0] = quantize_clamp(ufloat(bits(v, 0, 11), 6));
        px[1] = quantize_clamp(ufloat(bits(v, 11, 11), 6));
        px[2] = quantize_clamp(ufloat(bits(v, 22, 10), 5));
      }
      break;
    }
    case 23:  // 32 unorm
      px[0] = uint8_t(u32(0) >> 24);
      break;
    case 24: case 25: case 26:  // 16 / 16_16 / 16_16_16_16 unorm
      for (uint32_t i = 0; i < info.components; ++i)
        px[i] = expand_bits(u16(i * 2), 16);
      break;
    case 30: case 31: case 32:  // float16
      for (uint32_t i = 0; i < info.components; ++i)
        px[i] = quantize_clamp(half_to_float(uint16_t(u16(i * 2))));
      break;
    case 36: case 37: case 57: case 38:  // float32
      for (uint32_t i = 0; i < info.components; ++i)
        px[i] = quantize_clamp(f32(i * 4));
      break;
    default:
      break;
  }
  std::memcpy(rgba, px, 4);
}

// Endian atua em grupos de 2 (8in16) ou 4 (8in32/16in32) bytes do endereço
// guest, inclusive permutando elementos vizinhos menores que o grupo.
uint32_t endian_group_bytes(Endian endian) noexcept {
  switch (endian) {
    case Endian::k8in16: return 2;
    case Endian::k8in32: case Endian::k16in32: return 4;
    default: return 1;
  }
}
void endian_transform_group(uint8_t* group, Endian endian) noexcept {
  switch (endian) {
    case Endian::k8in16:
      std::swap(group[0], group[1]);
      break;
    case Endian::k8in32:
      std::swap(group[0], group[3]);
      std::swap(group[1], group[2]);
      break;
    case Endian::k16in32:
      std::swap(group[0], group[2]);
      std::swap(group[1], group[3]);
      break;
    default:
      break;
  }
}

// Leitura de um nível: bulk do storage quando couber (1 leitura guest),
// senão elemento a elemento. `storage` vazio = caminho por elemento.
struct LevelReader {
  const ReadGuestBytes& read_guest;
  uint32_t base_address;
  Endian endian;
  uint32_t bytes_per_block;
  std::vector<std::byte> storage;
  // r55: view sobre o storage TLS (sem move; extent exato, nunca le
  // alem do que foi lido do guest nesta face).
  std::span<const std::byte> storage_span{};
  bool has_storage() const {
    return !storage.empty() || !storage_span.empty();
  }
  const std::byte* storage_data() const {
    return storage.empty() ? storage_span.data() : storage.data();
  }
  size_t storage_size() const {
    return storage.empty() ? storage_span.size() : storage.size();
  }

  bool read_element(uint32_t offset, uint8_t* out) const {
    const uint32_t group = endian_group_bytes(endian);
    if (bytes_per_block >= group) {
      if (!read_raw(offset, out, bytes_per_block)) return false;
      for (uint32_t g = 0; g + group <= bytes_per_block; g += group)
        endian_transform_group(out + g, endian);
      return true;
    }
    const uint32_t chunk_start = offset & ~(group - 1);
    uint8_t chunk[4] = {0, 0, 0, 0};
    if (!read_raw(chunk_start, chunk, group)) {
      // Chunk cruza o fim da memória guest: lê só o elemento (vizinhos fora
      // do range viram 0; só afeta elemento no último grupo da RAM).
      if (!read_raw(offset, chunk + (offset - chunk_start), bytes_per_block))
        return false;
    }
    endian_transform_group(chunk, endian);
    std::memcpy(out, chunk + (offset - chunk_start), bytes_per_block);
    return true;
  }
  bool read_raw(uint32_t offset, uint8_t* out, uint32_t size) const {
    if (has_storage()) {
      if (uint64_t(offset) + size > storage_size()) return false;
      std::memcpy(out, storage_data() + offset, size);
      return true;
    }
    return read_guest((base_address + offset) & kPhysicalMask,
                      std::span<std::byte>(reinterpret_cast<std::byte*>(out), size));
  }
};

uint32_t packed_mip_level(uint32_t width, uint32_t height) noexcept {
  const uint32_t log2_size = log2_ceil_u32(std::min(width, height));
  return log2_size > 4 ? log2_size - 4 : 0;
}

// Offset (em blocos) de um nível dentro do packed tail; false se não packed.
bool packed_mip_offset(uint32_t width, uint32_t height,
                       const TextureFormatInfo& info, uint32_t level,
                       uint32_t& x_blocks, uint32_t& y_blocks) noexcept {
  x_blocks = y_blocks = 0;
  const uint32_t log2_w = log2_ceil_u32(width);
  const uint32_t log2_h = log2_ceil_u32(height);
  const uint32_t log2_size = std::min(log2_w, log2_h);
  if (log2_size > 4 + level) return false;
  const uint32_t packed_base = log2_size > 4 ? log2_size - 4 : 0;
  const uint32_t packed_mip = level - packed_base;
  uint32_t x_texels = 0, y_texels = 0;
  if (packed_mip < 3) {
    if (log2_w > log2_h) y_texels = 16u >> packed_mip;
    else x_texels = 16u >> packed_mip;
  } else if (log2_w > log2_h) {
    x_texels = (1u << (log2_w - packed_base)) >> (packed_mip - 2);
  } else {
    y_texels = (1u << (log2_h - packed_base)) >> (packed_mip - 2);
  }
  x_blocks = x_texels / info.block_width;
  y_blocks = y_texels / info.block_height;
  return true;
}

struct LevelLayout {
  uint32_t level = 0, width = 0, height = 0;
  uint32_t address = 0;         // base guest do storage do nível/tail
  uint32_t pitch_blocks = 0;    // pitch de linha em blocos
  uint32_t offset_x_blocks = 0, offset_y_blocks = 0;  // packed tail
};

}  // namespace

uint32_t texture_format_block_bytes(uint32_t format) noexcept {
  TextureFormatInfo info;
  return texture_format_info(format, info) ? info.bytes_per_block : 0;
}

uint32_t xenos_tiled_offset_2d(uint32_t x_blocks, uint32_t y_blocks,
                               uint32_t pitch_blocks,
                               uint32_t bytes_per_block) noexcept {
  if (bytes_per_block == 0) return 0;
  const uint32_t bpb_log2 = log2_floor_u32(bytes_per_block);
  const int64_t x = x_blocks, y = y_blocks;
  const int64_t pitch = align_up(pitch_blocks, 32);
  const int64_t macro = ((x >> 5) + (y >> 5) * (pitch >> 5)) << (bpb_log2 + 7);
  const int64_t micro = ((x & 7) + ((y & 0xE) << 2)) << bpb_log2;
  const int64_t offset =
      macro + ((micro & ~int64_t(0xF)) << 1) + (micro & 0xF) + ((y & 1) << 4);
  const int64_t result = ((offset & ~int64_t(0x1FF)) << 3) + ((y & 16) << 7) +
                         ((offset & 0x1C0) << 2) +
                         (((((y & 8) >> 2) + (x >> 3)) & 3) << 6) +
                         (offset & 0x3F);
  return static_cast<uint32_t>(result);
}


namespace {
// r55: endian em registrador (mesma permutacao de grupos do
// endian_transform_group, aplicada a 4/8 bytes de uma vez).
inline uint32_t r55_endian32(uint32_t v, Endian e) noexcept {
  switch (e) {
    case Endian::k8in16:
      return ((v & 0x00FF00FFu) << 8) | ((v >> 8) & 0x00FF00FFu);
    case Endian::k8in32:
      return __builtin_bswap32(v);
    case Endian::k16in32:
      return (v << 16) | (v >> 16);
    default:
      return v;
  }
}
inline uint64_t r55_endian64(uint64_t v, Endian e) noexcept {
  switch (e) {
    case Endian::k8in16:
      return ((v & 0x00FF00FF00FF00FFull) << 8) |
             ((v >> 8) & 0x00FF00FF00FF00FFull);
    case Endian::k8in32:
      return (uint64_t(__builtin_bswap32(uint32_t(v))) |
              (uint64_t(__builtin_bswap32(uint32_t(v >> 32))) << 32));
    case Endian::k16in32:
      return ((v & 0x0000FFFF0000FFFFull) << 16) |
             ((v >> 16) & 0x0000FFFF0000FFFFull);
    default:
      return v;
  }
}
// r55: offset tiled com pitch alinhado e bpb_log2 hoisted (aritmetica
// identica a xenos_tiled_offset_2d; teste detile ancora as duas).
inline uint32_t r55_tiled_offset(uint32_t x, uint32_t y, int64_t pitch32,
                                 uint32_t bpb_log2) noexcept {
  const int64_t macro =
      ((int64_t(x) >> 5) + (int64_t(y) >> 5) * (pitch32 >> 5))
      << (bpb_log2 + 7);
  const int64_t micro = ((x & 7) + ((y & 0xE) << 2)) << bpb_log2;
  const int64_t offset =
      macro + ((micro & ~int64_t(0xF)) << 1) + (micro & 0xF) + ((y & 1) << 4);
  return uint32_t(((offset & ~int64_t(0x1FF)) << 3) + ((y & 16) << 7) +
                  ((offset & 0x1C0) << 2) +
                  (((((y & 8) >> 2) + (x >> 3)) & 3) << 6) +
                  (offset & 0x3F));
}
// r55: endpoints BC identicos a bc_color_endpoints (saida uint32 LE
// = bytes R,G,B,A em memoria, como o memcpy do caminho legado).
inline void r55_bc_colors(uint16_t c0, uint16_t c1, bool four,
                          uint32_t colors[4]) noexcept {
  auto expand = [](uint16_t c) -> uint32_t {
    const uint32_t r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    return ((r << 3) | (r >> 2)) | (((g << 2) | (g >> 4)) << 8) |
           (((b << 3) | (b >> 2)) << 16) | (255u << 24);
  };
  colors[0] = expand(c0);
  colors[1] = expand(c1);
  auto ch = [](uint32_t v, int i) { return (v >> (8 * i)) & 0xFF; };
  if (four) {
    uint32_t c2 = 255u << 24, c3 = 255u << 24;
    for (int i = 0; i < 3; ++i) {
      c2 |= ((2 * ch(colors[0], i) + ch(colors[1], i) + 1) / 3) << (8 * i);
      c3 |= ((ch(colors[0], i) + 2 * ch(colors[1], i) + 1) / 3) << (8 * i);
    }
    colors[2] = c2;
    colors[3] = c3;
  } else {
    uint32_t c2 = 255u << 24;
    for (int i = 0; i < 3; ++i)
      c2 |= ((ch(colors[0], i) + ch(colors[1], i) + 1) / 2) << (8 * i);
    colors[2] = c2;
    colors[3] = 0;
  }
}
inline void r55_bc4_table(const uint8_t* block, uint8_t table[8]) noexcept {
  const uint32_t a0 = block[0], a1 = block[1];
  table[0] = uint8_t(a0);
  table[1] = uint8_t(a1);
  if (a0 > a1) {
    for (int i = 1; i <= 6; ++i)
      table[1 + i] = uint8_t(((7 - i) * a0 + i * a1 + 3) / 7);
  } else {
    for (int i = 1; i <= 4; ++i)
      table[1 + i] = uint8_t(((5 - i) * a0 + i * a1 + 2) / 5);
    table[6] = 0;
    table[7] = 255;
  }
}
// r55: bloco 4x4 (BC/DXN/DXT3A/DXT5A) direto nas linhas de saida.
// dst = primeiro pixel do bloco; stride_px = largura da imagem;
// cols/rows = pixels validos do bloco (borda parcial). Semantica =
// decode_texture_element + replicacao components==1 do legado.
inline void r55_decode_block4x4(uint32_t base_format, const uint8_t* el,
                                uint32_t* dst, uint32_t stride_px,
                                uint32_t cols, uint32_t rows) noexcept {
  if (base_format == 58) {  // DXT3A, components==1 -> replica
    for (uint32_t y = 0; y < rows; ++y)
      for (uint32_t x = 0; x < cols; ++x) {
        const uint32_t i = y * 4 + x;
        const uint32_t nib = (el[i / 2] >> ((i & 1) * 4)) & 0xF;
        const uint32_t v = (nib << 4) | nib;
        dst[y * stride_px + x] = v * 0x01010101u;
      }
    return;
  }
  if (base_format == 59 || base_format == 49) {  // BC4 / DXN(2xBC4)
    uint8_t tx[8], ty[8];
    r55_bc4_table(el, tx);
    if (base_format == 49) r55_bc4_table(el + 8, ty);
    uint64_t bx = 0, by = 0;
    std::memcpy(&bx, el + 2, 6);
    if (base_format == 49) std::memcpy(&by, el + 10, 6);
    for (uint32_t y = 0; y < rows; ++y)
      for (uint32_t x = 0; x < cols; ++x) {
        const uint32_t i = y * 4 + x;
        const uint32_t vx = tx[(bx >> (3 * i)) & 7];
        dst[y * stride_px + x] =
            base_format == 59
                ? vx * 0x01010101u
                : (vx | (uint32_t(ty[(by >> (3 * i)) & 7]) << 8) |
                   (255u << 24));
      }
    return;
  }
  // BC1/2/3 (18/19/20)
  const uint8_t* cb = el + (base_format == 18 ? 0 : 8);
  uint16_t c0, c1;
  std::memcpy(&c0, cb, 2);
  std::memcpy(&c1, cb + 2, 2);
  uint32_t indices;
  std::memcpy(&indices, cb + 4, 4);
  uint32_t colors[4];
  r55_bc_colors(c0, c1, base_format != 18 || c0 > c1, colors);
  uint8_t alphas[16];
  if (base_format == 19) {
    for (int i = 0; i < 16; ++i) {
      const uint32_t nib = (el[i / 2] >> ((i & 1) * 4)) & 0xF;
      alphas[i] = uint8_t((nib << 4) | nib);
    }
  } else if (base_format == 20) {
    uint8_t table[8];
    r55_bc4_table(el, table);
    uint64_t abits = 0;
    std::memcpy(&abits, el + 2, 6);
    for (int i = 0; i < 16; ++i) alphas[i] = table[(abits >> (3 * i)) & 7];
  }
  for (uint32_t y = 0; y < rows; ++y) {
    uint32_t* row = dst + y * stride_px;
    const uint32_t base_i = y * 4;
    if (base_format == 18) {
      for (uint32_t x = 0; x < cols; ++x)
        row[x] = colors[(indices >> (2 * (base_i + x))) & 3];
    } else {
      for (uint32_t x = 0; x < cols; ++x) {
        const uint32_t i = base_i + x;
        row[x] = (colors[(indices >> (2 * i)) & 3] & 0x00FFFFFFu) |
                 (uint32_t(alphas[i]) << 24);
      }
    }
  }
}
}  // namespace

bool decode_texture_mips_rgba8(const ReadGuestBytes& read_guest,
                               const TextureFetchConstant& c,
                               DecodedTextureRgba8& out, std::string& error) {
  out = DecodedTextureRgba8{};
  // r51: um unico storage reusado (declaracoes thread_local
  // distintas seriam variaveis distintas, sem reuso).
  thread_local std::vector<std::byte> storage_tls;
  if (!c.valid) { error = "tfetch: fetch constant invalida (type!=texture)"; return false; }
  if (c.dimension == 2) {
    error = "tfetch: dimensao 2 (3D) nao suportada (gate)";
    return false;
  }
  // Rodada25: cube = stacked de 6 faces; sobe como atlas vertical
  // (width x 6*height), so nivel base (mips do cube fora por ora).
  const bool is_cube = c.dimension == 3;
  if (c.dimension == 0 && c.tiled) {
    error = "tfetch: textura 1D tiled nao suportada (gate)";
    return false;
  }
  if (!is_cube && c.stacked && c.depth_or_stack > 1) {
    error = "tfetch: textura stacked/array com " +
            std::to_string(c.depth_or_stack) + " camadas nao suportada (gate)";
    return false;
  }
  if (c.width == 0 || c.height == 0 || c.width > 8192 || c.height > 8192) {
    error = "tfetch: dimensoes invalidas";
    return false;
  }
  TextureFormatInfo info;
  if (!texture_format_info(c.format, info)) {
    error = "tfetch: TextureFormat " + std::to_string(c.format) +
            " nao suportado (gate)";
    return false;
  }
  for (uint32_t i = 0; i < info.components; ++i) {
    if (c.sign[i] == 1 || c.sign[i] == 2) {
      error = "tfetch: TextureSign signed/biased no componente " +
              std::to_string(i) + " nao suportado (gate: RGBA8 UNORM)";
      return false;
    }
    // sign 3 (gamma): pass-through, ver comentário no topo da seção.
  }
  if (c.exp_adjust != 0) {
    error = "tfetch: exp_adjust != 0 nao suportado (gate)";
    return false;
  }
  // num_format_int: decode unorm aproxima (valores inteiros pequenos
  // viram ~0; melhor que pular o draw — rodada25).

  const uint32_t bpb = info.bytes_per_block;
  if (uint64_t(c.width) * c.height * bpb > (256ull << 20)) {
    error = "tfetch: textura implausivelmente grande";
    return false;
  }
  const bool has_base_addr = c.base_address != 0;
  const bool has_mip_addr = c.mip_address != 0;
  if (!has_base_addr && !has_mip_addr) {
    error = "tfetch: base_address e mip_address zerados";
    return false;
  }
  const uint32_t packed_level =
      c.packed_mips ? packed_mip_level(c.width, c.height) : 0xFFFFFFFFu;
  out.packed_level = packed_level;
  uint32_t max_level = 0;
  if (has_mip_addr && !is_cube) {
    max_level = std::min(c.mip_max, log2_floor_u32(std::max(c.width, c.height)));
  }
  const bool base_in_mip_tail = c.packed_mips && packed_level == 0 &&
                                has_mip_addr &&
                                (!has_base_addr || c.base_address == c.mip_address);
  const bool base_present =
      base_in_mip_tail || (has_base_addr && c.base_address != c.mip_address);

  auto level_size = [&](uint32_t level, uint32_t& w, uint32_t& h) {
    w = std::max(c.width >> level, 1u);
    h = std::max(c.height >> level, 1u);
  };
  // Pitch/stride de um nível mip separado (não packed, level>=1).
  auto mip_storage = [&](uint32_t level, uint32_t& pitch_blocks,
                         uint32_t& stride_bytes) {
    const uint32_t storage_w =
        std::max(next_pow2_u32(c.width) >> level, 1u);
    const uint32_t storage_h =
        std::max(next_pow2_u32(c.height) >> level, 1u);
    const uint32_t storage_w_blocks = ceil_div(storage_w, info.block_width);
    const uint32_t storage_h_blocks = ceil_div(storage_h, info.block_height);
    if (c.tiled) {
      pitch_blocks = align_up(storage_w_blocks, 32);
      stride_bytes = align_up(
          pitch_blocks * align_up(storage_h_blocks, 32) * bpb, 4096);
    } else {
      const uint32_t row_pitch = align_up(storage_w_blocks * bpb, 256);
      pitch_blocks = row_pitch / bpb;
      stride_bytes = align_up(row_pitch * storage_h_blocks, 4096);
    }
  };
  // Pitch do packed tail: cobre a extensão de todos os níveis do tail
  // (até 1x1, mesmo se mip_max parar antes: a geometria da alocação é a
  // mesma) e o storage do primeiro nível packed.
  auto tail_pitch_blocks = [&]() {
    uint32_t extent_x = 0;
    const uint32_t full_max = log2_floor_u32(std::max(c.width, c.height));
    for (uint32_t level = packed_level; level <= full_max; ++level) {
      uint32_t w, h, ox, oy;
      level_size(level, w, h);
      packed_mip_offset(c.width, c.height, info, level, ox, oy);
      extent_x = std::max(extent_x, ox + ceil_div(w, info.block_width));
    }
    const uint32_t storage_w =
        std::max(next_pow2_u32(c.width) >> packed_level, 1u);
    extent_x = std::max(extent_x, ceil_div(storage_w, info.block_width));
    if (c.tiled) return align_up(extent_x, 32);
    return align_up(extent_x * bpb, 256) / bpb;
  };

  std::vector<LevelLayout> layouts;
  if (base_present) {
    LevelLayout base;
    base.level = 0;
    base.width = c.width;
    base.height = c.height;
    if (c.packed_mips && packed_level == 0) {
      // Base pequeno dentro do próprio tail (no base_address, ou no
      // mip_address quando não há base separado).
      base.address = base_in_mip_tail ? c.mip_address : c.base_address;
      base.pitch_blocks = tail_pitch_blocks();
      packed_mip_offset(c.width, c.height, info, 0, base.offset_x_blocks,
                        base.offset_y_blocks);
    } else {
      base.address = c.base_address;
      if (c.pitch_pixels != 0) {
        if (c.pitch_pixels < c.width) {
          error = "tfetch: pitch da fetch constant menor que a largura";
          return false;
        }
        base.pitch_blocks = c.pitch_pixels / info.block_width;
        if (!c.tiled) {
          // Pitch linear em bytes pode não ser múltiplo do bloco se o
          // campo vier em texels de formato comprimido; normaliza p/ blocos
          // inteiros (pitch_pixels é múltiplo de 32 texels no hardware).
          base.pitch_blocks = std::max(base.pitch_blocks, 1u);
        }
      } else if (c.tiled) {
        base.pitch_blocks = align_up(ceil_div(c.width, info.block_width), 32);
      } else {
        base.pitch_blocks =
            align_up(ceil_div(c.width, info.block_width) * bpb, 256) / bpb;
      }
    }
    layouts.push_back(base);
  }
  if (has_mip_addr && max_level >= 1) {
    uint32_t mip_offset = 0;
    for (uint32_t level = 1; level <= max_level; ++level) {
      LevelLayout layout;
      layout.level = level;
      level_size(level, layout.width, layout.height);
      if (c.packed_mips && level >= packed_level) {
        layout.address = c.mip_address + mip_offset;  // tail compartilhado
        layout.pitch_blocks = tail_pitch_blocks();
        packed_mip_offset(c.width, c.height, info, level,
                          layout.offset_x_blocks, layout.offset_y_blocks);
        // Níveis seguintes continuam no mesmo tail: offset não avança.
      } else {
        uint32_t stride = 0;
        mip_storage(level, layout.pitch_blocks, stride);
        layout.address = c.mip_address + mip_offset;
        mip_offset += stride;
      }
      layouts.push_back(layout);
    }
  }
  if (layouts.empty()) {
    error = "tfetch: nenhum nivel presente (base ausente, mip_max=0)";
    return false;
  }

  for (const LevelLayout& layout : layouts) {
    TextureLevelRgba8 decoded;
    decoded.level = layout.level;
    decoded.width = layout.width;
    decoded.height = is_cube ? layout.height * 6 : layout.height;
    decoded.rgba.assign(size_t(decoded.width) * decoded.height * 4, 0);
    const uint32_t blocks_x = ceil_div(layout.width, info.block_width);
    const uint32_t blocks_y = ceil_div(layout.height, info.block_height);
    // Stride entre faces do cube (stacked): extent do storage da face
    // alinhado a 4 KiB.
    uint64_t face_extent = 0;
    if (c.tiled) {
      face_extent = uint64_t(align_up(layout.pitch_blocks, 32)) *
                    align_up(blocks_y + layout.offset_y_blocks, 32) * bpb;
    } else {
      face_extent = uint64_t(layout.pitch_blocks) * bpb *
                    (blocks_y + layout.offset_y_blocks);
    }
    const uint32_t face_stride =
        is_cube ? align_up(uint32_t(face_extent), 4096) : 0;
    if (is_cube) {
      static std::set<uint32_t> cube_logged;
      if (cube_logged.insert(c.base_address).second)
        std::fprintf(stderr,
                     "R25_CUBE base=0x%x mip=0x%x %ux%u pitch=%u fmt=%u "
                     "tiled=%d stacked=%d depth=%u packed=%d mip_max=%u "
                     "face_stride=%u\n",
                     c.base_address, c.mip_address, c.width, c.height,
                     c.pitch_pixels, c.format, int(c.tiled), int(c.stacked),
                     c.depth_or_stack, int(c.packed_mips), c.mip_max,
                     face_stride);
    }
    const uint32_t face_count = is_cube ? 6 : 1;
    for (uint32_t face = 0; face < face_count; ++face) {
    const uint32_t face_address =
        (layout.address + face * face_stride) & kPhysicalMask;
    LevelReader reader{read_guest, face_address, c.endian, bpb, {}};
    // Bulk: extent do storage (com padding) numa leitura só, se razoável.
    uint64_t extent = face_extent;
    if (extent > 0 && extent <= (128ull << 20)) {
      // r51: storage reusado entre decodes (alloc+zero do extent
      // inteiro por textura/mip/face; tex_post one-off 915ms).
      if (r55_tex_decode_fast() && r51_tex_fast()) {
        // r55: TLS so cresce (resize p/ baixo+para cima re-zeroava o
        // extent inteiro a cada textura/mip); span com extent exato.
        if (storage_tls.size() < extent)
          storage_tls.resize(static_cast<size_t>(extent));
        std::span<std::byte> view(storage_tls.data(),
                                  static_cast<size_t>(extent));
        if (read_guest(face_address, view)) reader.storage_span = view;
      } else if (r51_tex_fast()) {
        storage_tls.resize(static_cast<size_t>(extent));
        if (read_guest(face_address, storage_tls))
          reader.storage = std::move(storage_tls);
      } else {
        std::vector<std::byte> storage(static_cast<size_t>(extent));
        if (read_guest(face_address, storage))
          reader.storage = std::move(storage);
      }
    }

    std::vector<uint8_t> element(bpb);
    uint8_t block_rgba[64];
    // r51: 8_8_8_8 linear endian-none com storage bulk = memcpy
    // por linha (era read_element+decode+memcpy 4B por texel).
    if (r51_tex_fast() && !c.tiled && c.endian == Endian::kNone &&
        (info.base_format == 6 || info.base_format == 14) &&
        info.components == 4 && reader.has_storage() &&
        layout.offset_x_blocks == 0) {
      bool row_ok = true;
      for (uint32_t y = 0; y < layout.height; ++y) {
        const uint64_t off =
            uint64_t(y + layout.offset_y_blocks) * layout.pitch_blocks * 4;
        if (off + uint64_t(layout.width) * 4 > reader.storage_size()) {
          row_ok = false;
          break;
        }
        std::memcpy(&decoded.rgba[(size_t(y + face * layout.height) *
                                       layout.width) *
                                  4],
                    reader.storage_data() + off, size_t(layout.width) * 4);
      }
      if (row_ok) {
        if (!reader.storage.empty())
          storage_tls = std::move(reader.storage);
        continue;
      }
      // fora do storage: cai no caminho por elemento (erro nomeado).
    }
    // r55: decode rapido com storage bulk (BC 4x4, 8_8_8_8, 8-bit
    // endian-none). Fora dessas condicoes cai no loop legado abaixo,
    // identico. Offset fora do storage = mesmo erro nomeado do legado
    // (read_element falharia no mesmo bloco, em ordem).
    const bool r55_fast =
        r55_tex_decode_fast() && reader.has_storage() &&
        ((info.block_width == 4 && info.block_height == 4 &&
          (info.base_format == 18 || info.base_format == 19 ||
           info.base_format == 20 || info.base_format == 49 ||
           info.base_format == 58 || info.base_format == 59)) ||
         ((info.base_format == 6 || info.base_format == 14) &&
          info.components == 4) ||
         ((info.base_format == 2 || info.base_format == 8 ||
           info.base_format == 9) &&
          c.endian == Endian::kNone));
    if (r55_fast) {
      const uint8_t* src =
          reinterpret_cast<const uint8_t*>(reader.storage_data());
      const size_t src_size = reader.storage_size();
      const int64_t pitch32 = align_up(layout.pitch_blocks, 32);
      const uint32_t bpb_log2 = log2_floor_u32(bpb);
      uint32_t* dst_base = reinterpret_cast<uint32_t*>(decoded.rgba.data()) +
                           size_t(face) * layout.height * layout.width;
      bool r55_ok = true;
      for (uint32_t by = 0; by < blocks_y && r55_ok; ++by) {
        for (uint32_t bx = 0; bx < blocks_x; ++bx) {
          const uint32_t ex = bx + layout.offset_x_blocks;
          const uint32_t ey = by + layout.offset_y_blocks;
          const uint32_t offset =
              c.tiled ? r55_tiled_offset(ex, ey, pitch32, bpb_log2)
                      : (ey * layout.pitch_blocks + ex) * bpb;
          if (uint64_t(offset) + bpb > src_size) {
            error = "tfetch: leitura guest fora de range (nivel " +
                    std::to_string(layout.level) + ", formato " +
                    std::to_string(c.format) +
                    (c.tiled ? ", tiled)" : ", linear)");
            return false;
          }
          const uint8_t* el = src + offset;
          if (info.block_width == 4) {
            uint8_t buf[16] = {};
            // endian por grupo de 2/4B dentro do bloco (bpb 8/16).
            uint64_t w0, w1;
            std::memcpy(&w0, el, 8);
            w0 = r55_endian64(w0, c.endian);
            std::memcpy(buf, &w0, 8);
            if (bpb == 16) {
              std::memcpy(&w1, el + 8, 8);
              w1 = r55_endian64(w1, c.endian);
              std::memcpy(buf + 8, &w1, 8);
            }
            const uint32_t cols =
                std::min(4u, layout.width - bx * 4);
            const uint32_t rows =
                std::min(4u, layout.height - by * 4);
            r55_decode_block4x4(info.base_format, buf,
                                dst_base + size_t(by * 4) * layout.width +
                                    bx * 4,
                                layout.width, cols, rows);
          } else if (bpb == 4) {  // 8_8_8_8
            uint32_t v;
            std::memcpy(&v, el, 4);
            dst_base[size_t(by) * layout.width + bx] =
                r55_endian32(v, c.endian);
          } else {  // 8-bit, endian none, components==1 replica
            dst_base[size_t(by) * layout.width + bx] =
                uint32_t(el[0]) * 0x01010101u;
          }
        }
      }
      if (!reader.storage.empty())
        storage_tls = std::move(reader.storage);
      continue;  // proxima face
    }
    for (uint32_t by = 0; by < blocks_y; ++by) {
      for (uint32_t bx = 0; bx < blocks_x; ++bx) {
        const uint32_t ex = bx + layout.offset_x_blocks;
        const uint32_t ey = by + layout.offset_y_blocks;
        const uint32_t offset =
            c.tiled ? xenos_tiled_offset_2d(ex, ey, layout.pitch_blocks, bpb)
                    : (ey * layout.pitch_blocks + ex) * bpb;
        if (!reader.read_element(offset, element.data())) {
          error = "tfetch: leitura guest fora de range (nivel " +
                  std::to_string(layout.level) + ", formato " +
                  std::to_string(c.format) + (c.tiled ? ", tiled)" : ", linear)");
          return false;
        }
        decode_texture_element(info, element.data(), block_rgba);
        if (info.components == 1) {
          // Replica o único componente p/ os 4 canais (antes do swizzle).
          for (uint32_t i = 0; i < info.block_width * info.block_height; ++i) {
            block_rgba[i * 4 + 1] = block_rgba[i * 4 + 0];
            block_rgba[i * 4 + 2] = block_rgba[i * 4 + 0];
            block_rgba[i * 4 + 3] = block_rgba[i * 4 + 0];
          }
        }
        // r51: bloco 4x4 inteiro dentro da largura = 4 memcpy de
        // 16B (era 16 memcpy de 4B com bounds por pixel).
        if (r51_tex_fast() && info.block_width == 4 &&
            info.block_height == 4 && info.components != 1 &&
            bx * 4 + 4 <= layout.width) {
          for (uint32_t y = 0; y < 4; ++y) {
            const uint32_t py = by * 4 + y;
            if (py >= layout.height) break;
            std::memcpy(&decoded.rgba[(size_t(py + face * layout.height) *
                                           layout.width +
                                       bx * 4) *
                                      4],
                        &block_rgba[y * 16], 16);
          }
          continue;
        }
        for (uint32_t y = 0; y < info.block_height; ++y) {
          const uint32_t py = by * info.block_height + y;
          if (py >= layout.height) break;
          for (uint32_t x = 0; x < info.block_width; ++x) {
            const uint32_t px = bx * info.block_width + x;
            if (px >= layout.width) break;
            std::memcpy(
                &decoded.rgba[(size_t(py + face * layout.height) *
                                   layout.width +
                               px) *
                              4],
                &block_rgba[(y * info.block_width + x) * 4], 4);
          }
        }
      }
    }
    if (r51_tex_fast() && !reader.storage.empty())
      storage_tls = std::move(reader.storage);
    }  // face
    // Rodada35 gamma par (F1_R35_GAMMA=1): sign3 lineariza na
    // amostragem (HW); LUT pow(c,2.2) so nos canais sign3.
    {
      static const int gamma_mode = [] {
        const char* e = std::getenv("F1_R35_GAMMA");
        return e ? std::atoi(e) : 0;
      }();
      if ((gamma_mode == 1 || gamma_mode == 3 || gamma_mode == 4) &&
          (c.sign[0] == 3 || c.sign[1] == 3 || c.sign[2] == 3)) {
        // Rodada39 mode3 = direcao inversa: decode pow(1/2.2).
        static const std::array<uint8_t, 256> lut = [] {
          std::array<uint8_t, 256> t{};
          for (int i = 0; i < 256; ++i)
            t[i] = uint8_t(std::pow(i / 255.0, 2.2) * 255.0 + 0.5);
          return t;
        }();
        static const std::array<uint8_t, 256> lut_inv = [] {
          std::array<uint8_t, 256> t{};
          for (int i = 0; i < 256; ++i)
            t[i] = uint8_t(std::pow(i / 255.0, 1.0 / 2.2) * 255.0 + 0.5);
          return t;
        }();
        const auto& use_lut = gamma_mode == 1 ? lut : lut_inv;
        for (size_t i = 0; i + 3 < decoded.rgba.size(); i += 4)
          for (int ch = 0; ch < 3; ++ch)
            if (c.sign[ch] == 3) decoded.rgba[i + ch] = use_lut[decoded.rgba[i + ch]];
      }
    }
    out.levels.push_back(std::move(decoded));
  }
  return true;
}

bool decode_texture_rgba8(const ReadGuestBytes& read_guest,
                          const TextureFetchConstant& constant,
                          std::vector<uint8_t>& out, std::string& error) {
  out.clear();
  const bool base_absent =
      constant.base_address == 0 ||
      constant.base_address == constant.mip_address;
  const bool base_in_packed_tail =
      constant.packed_mips &&
      std::min(constant.width, constant.height) <= 16;
  if (base_absent && !base_in_packed_tail) {
    error = "tfetch: nivel base ausente (base_address 0 ou = mip_address "
            "sem packed tail); use decode_texture_mips_rgba8";
    return false;
  }
  DecodedTextureRgba8 decoded;
  // Caminho de 1 nível: não lê a cadeia de mips (mip pode nem estar
  // mapeado quando só o base é amostrado com mip_filter=base map).
  TextureFetchConstant base_only = constant;
  base_only.mip_max = 0;
  if (!decode_texture_mips_rgba8(read_guest, base_only, decoded, error))
    return false;
  if (decoded.levels.empty() || decoded.levels[0].level != 0) {
    error = "tfetch: nivel base ausente (base_address 0 ou = mip_address "
            "sem packed tail); use decode_texture_mips_rgba8";
    return false;
  }
  out = std::move(decoded.levels[0].rgba);
  return true;
}

}  // namespace xenos_draw
