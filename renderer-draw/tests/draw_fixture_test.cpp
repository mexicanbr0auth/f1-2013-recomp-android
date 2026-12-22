// Fixture sintética própria: IB PM4 completo (regs + SET_CONSTANT +
// IM_LOAD_IMMEDIATE VS/PS + DRAW_INDX indexado) exercitando
// parse -> estado -> tradução SPIR-V -> PreparedDraw, via CommandProcessor
// existente. Escreve VS/PS .spv no diretório argv[1] p/ spirv-val externo.
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "xenos_draw/vulkan_backend.h"
#include "xenos_vk/pm4.h"

using namespace xenos_draw;

namespace {
// --- mini-assembler ucode (encoding conforme ucode.h público do Xenia)
std::array<uint32_t, 3> cf_pair(uint32_t op_a, uint32_t a0, uint32_t a1,
                                uint32_t op_b, uint32_t b0, uint32_t b1) {
  // CF: dword0, dword1[15:0]=a1 com opcode em [15:12]; segundo CF empacotado
  const uint32_t d0 = a0;
  const uint32_t d1 = (a1 & 0xFFF) | (op_a << 12) | ((b0 & 0xFFFF) << 16);
  const uint32_t d2 = (b0 >> 16) | ((b1 & 0xFFF) << 16) | (op_b << 28);
  return {d0, d1, d2};
}
uint32_t cf_exec_word0(uint32_t addr, uint32_t count, uint32_t sequence) {
  return addr | (count << 12) | (sequence << 16);
}
uint32_t cf_alloc_word1(uint32_t alloc_type) { return alloc_type << 9; }

std::array<uint32_t, 3> vfetch(uint32_t dst, uint32_t vf, uint32_t format,
                               uint32_t stride_dwords, int32_t offset_dwords,
                               uint32_t endian_signed_norm /*unused*/) {
  (void)endian_signed_norm;
  const uint32_t dst_swiz = 0 | (1 << 3) | (2 << 6) | (3 << 9);
  std::array<uint32_t, 3> w{};
  w[0] = 0 /*opcode*/ | (0 << 5) /*src r0*/ | (dst << 12) | (1 << 19) |
         ((vf / 3) << 20) | ((vf % 3) << 25) | (0 << 30) /*src_swiz x*/;
  const bool normalized = (format == 6 || format == 7 || format == 25 ||
                           format == 26);
  w[1] = dst_swiz | (normalized ? 0 : (1 << 13)) | (format << 16);
  w[2] = stride_dwords | ((uint32_t(offset_dwords) & 0x7FFFFF) << 8);
  return w;
}
std::array<uint32_t, 3> tfetch(uint32_t dst, uint32_t tf, uint32_t src) {
  const uint32_t dst_swiz = 0 | (1 << 3) | (2 << 6) | (3 << 9);
  std::array<uint32_t, 3> w{};
  w[0] = 1 | (src << 5) | (dst << 12) | (tf << 20) | ((0 | (1 << 2)) << 26);
  w[1] = dst_swiz | (3 << 12) /*mag use-const*/ | (3 << 14) | (3 << 16) |
         (7 << 18) /*aniso use-const*/ | (3 << 23) | (3 << 25);
  w[2] = (1 << 14);  // dimension 2D (w2 bits14-15, ucode real rodada12)
  return w;
}
// ALU: vector opc, dest (temp ou export), src1 temp, src2 temp/const
std::array<uint32_t, 3> alu(uint32_t vector_opc, uint32_t dest, bool is_export,
                            uint32_t src1_reg, bool src1_temp, uint32_t src2_reg,
                            bool src2_temp) {
  std::array<uint32_t, 3> w{};
  w[0] = dest | (0 << 8) /*scalar dest*/ | (is_export ? (1 << 15) : 0) |
         (0xF << 16) /*vector mask*/ | (0 << 20) /*scalar mask*/ |
         (50 << 26) /*scalar retain_prev*/;
  w[1] = 0;  // swizzles identidade, sem neg/pred
  w[2] = (0 /*src3 c0*/) | (src2_reg << 8) | (src1_reg << 16) |
         (vector_opc << 24) | (src1_temp ? (1u << 31) : 0) |
         (src2_temp ? (1u << 30) : 0);
  return w;
}

void append(std::vector<uint32_t>& v, std::array<uint32_t, 3> a) {
  v.insert(v.end(), a.begin(), a.end());
}
uint32_t type3(uint8_t opcode, uint32_t payload_dwords) {
  return 0xC0000000u | ((payload_dwords - 1) << 16) | (uint32_t(opcode) << 8);
}
uint32_t type0(uint32_t reg, uint32_t count) {
  return ((count - 1) << 16) | reg;
}
uint32_t fbits(float f) { uint32_t v; std::memcpy(&v, &f, 4); return v; }

std::vector<uint32_t> make_vs() {
  std::vector<uint32_t> u;
  // CF: exec(fetch x2) + alloc pos | exec(alu x2) + alloc interp | exec_end + cnop
  append(u, cf_pair(1, cf_exec_word0(3, 2, 0b0101), 0,
                    12, 0, cf_alloc_word1(1)));
  append(u, cf_pair(1, cf_exec_word0(5, 2, 0), 0,
                    12, 0, cf_alloc_word1(2)));
  append(u, cf_pair(2, cf_exec_word0(7, 0, 0), 0, 0, 0, 0));
  append(u, vfetch(1, 0, 57 /*32_32_32_FLOAT*/, 3, 0, 0));   // r1 = pos
  append(u, vfetch(2, 3, 6 /*8_8_8_8*/, 1, 0, 0));            // r2 = cor
  append(u, alu(0 /*add*/, 0, true, 1, true, 0, false));      // o0 = r1 + c0 (pos como interp p/ teste? nao: ver abaixo)
  append(u, alu(0, 62, true, 1, true, 0, false));             // oPos = r1
  // Corrige o0 p/ cor: reescreve instrução 5 (unit5)
  auto fix = alu(0, 0, true, 2, true, 0, false);              // o0 = r2
  std::copy(fix.begin(), fix.end(), u.begin() + 5 * 3);
  return u;
}
std::vector<uint32_t> make_ps() {
  std::vector<uint32_t> u;
  append(u, cf_pair(12, 0, cf_alloc_word1(2), 2, cf_exec_word0(1, 2, 0b0001), 0));
  append(u, tfetch(1, 2, 0));                                  // r1 = tex(tf2, r0.xy)
  append(u, alu(1 /*mul*/, 0, true, 1, true, 0, true));        // oC0 = r1 * r0
  return u;
}

struct Guest {
  std::vector<std::byte> mem = std::vector<std::byte>(1 << 20);
  void put32be(uint32_t addr, uint32_t v) {
    v = __builtin_bswap32(v);
    std::memcpy(mem.data() + addr, &v, 4);
  }
  void put16be(uint32_t addr, uint16_t v) {
    v = __builtin_bswap16(v);
    std::memcpy(mem.data() + addr, &v, 2);
  }
  ReadGuestBytes reader() {
    return [this](uint32_t addr, std::span<std::byte> out) {
      if (uint64_t(addr) + out.size() > mem.size()) return false;
      std::memcpy(out.data(), mem.data() + addr, out.size());
      return true;
    };
  }
};
}  // namespace

int main(int argc, char** argv) {
  const std::string out_dir = argc > 1 ? argv[1] : ".";
  Guest guest;
  // vértices: triângulo NDC, pos float3 BE (endian 8in32)
  const float pos[3][3] = {{-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.0f, 0.5f, 0.5f}};
  for (int i = 0; i < 3; ++i)
    for (int c = 0; c < 3; ++c)
      guest.put32be(0x10000 + i * 12 + c * 4, fbits(pos[i][c]));
  // cores RGBA8
  const uint8_t colors[3][4] = {{255, 0, 0, 255}, {0, 255, 0, 255}, {0, 0, 255, 255}};
  std::memcpy(guest.mem.data() + 0x11000, colors, 12);
  // índices 16-bit BE (endian 8in16)
  guest.put16be(0x12000, 0);
  guest.put16be(0x12002, 1);
  guest.put16be(0x12004, 2);
  // textura BC1 4x4 vermelha linear
  uint8_t block[8] = {0x00, 0xF8, 0x1F, 0x00, 0, 0, 0, 0};
  std::memcpy(guest.mem.data() + 0x13000, block, 8);

  xenos_vk::CommandProcessor cp;
  PreparedDraw captured;
  bool have_draw = false;
  DrawBackend backend(
      [&](uint32_t i) { return cp.read_register(i); }, guest.reader(),
      [&](const PreparedDraw& d, std::string&) {
        captured = d;
        have_draw = true;
        return true;
      });

  std::vector<uint32_t> stream;
  auto push = [&](std::initializer_list<uint32_t> v) {
    stream.insert(stream.end(), v.begin(), v.end());
  };
  // registradores de estado (type-0)
  push({type0(reg::kPaClVportXScale, 6), fbits(32), fbits(32), fbits(-32),
        fbits(32), fbits(1), fbits(0)});
  push({type0(reg::kPaClVteCntl, 1), 0x3F});
  push({type0(reg::kPaScWindowScissorTl, 2), 0, 64 | (64 << 16)});
  push({type0(reg::kPaScScreenScissorTl, 2), 0, 64 | (64 << 16)});
  push({type0(reg::kRbSurfaceInfo, 1), 64});
  push({type0(reg::kRbColorMask, 1), 0xF});
  push({type0(reg::kRbDepthControl, 1), 2 | 4 | (1 << 4)});  // z test/write, less
  push({type0(reg::kRbBlendControl0, 1), 1 | (0 << 8) | (1 << 16)});  // ONE/ZERO
  push({type0(reg::kSqProgramCntl, 1), 0});
  // SET_CONSTANT ALU c0 = 0
  push({type3(0x2D, 5), 0, 0, 0, 0, 0});
  // SET_CONSTANT FETCH grupo0: vf0 pos
  push({type3(0x2D, 3), (1 << 16) | 0,
        3 | ((0x10000 / 4) << 2), 2 /*endian 8in32*/ | (18 << 2)});
  // grupo1: vf3 cor
  push({type3(0x2D, 3), (1 << 16) | 6,
        3 | ((0x11000 / 4) << 2), 0 | (6 << 2)});
  // grupo2: tf2 BC1
  push({type3(0x2D, 7), (1 << 16) | 12,
        2 /*type texture*/, 18 /*DXT1*/ | ((0x13000 >> 12) << 12),
        3 | (3 << 13), (0 | (1 << 3) | (2 << 6) | (3 << 9)) << 1, 0,
        1 << 9 /*dimension 2D*/});
  // IM_LOAD_IMMEDIATE VS + PS
  const auto vs = make_vs();
  const auto ps = make_ps();
  push({type3(0x2B, uint32_t(2 + vs.size())), 0, uint32_t(vs.size())});
  stream.insert(stream.end(), vs.begin(), vs.end());
  push({type3(0x2B, uint32_t(2 + ps.size())), 1, uint32_t(ps.size())});
  stream.insert(stream.end(), ps.begin(), ps.end());
  // DRAW_INDX: viz=0, initiator tri list DMA idx16 3 indices, base, size
  const uint32_t initiator = 4 /*tri list*/ | (0 << 6) | (3 << 16);
  push({type3(0x22, 4), 0, initiator, 0x12000,
        3 /*num_words*/ | (1u << 30) /*endian 8in16*/});

  auto result = cp.process(stream, [&](const xenos_vk::PacketView& pkt,
                                       std::string& error) {
    bool handled = false;
    const bool ok = backend.handle_type3(pkt.opcode, pkt.predicate, pkt.payload,
                                         handled, error);
    if (!handled && error.empty())
      error = "opcode nao tratado no fixture: " + std::to_string(pkt.opcode);
    return ok && handled;
  });
  if (result.code != xenos_vk::ParseCode::complete) {
    std::fprintf(stderr, "FAIL stream: %s\n", result.error.c_str());
    return 1;
  }
  assert(have_draw);
  assert(backend.draws_prepared() == 1 && backend.draws_rejected() == 0);
  assert(captured.indices == std::vector<uint32_t>({0, 1, 2}));
  assert(captured.vertex_count == 3);
  assert(captured.vertex_data.size() == 2);
  assert(std::fabs(captured.vertex_data[0][0][0] - -0.5f) < 1e-6);
  assert(std::fabs(captured.vertex_data[0][2][1] - 0.5f) < 1e-6);
  assert(std::fabs(captured.vertex_data[1][0][0] - 1.0f) < 1e-6);  // vermelho
  assert(std::fabs(captured.vertex_data[1][1][1] - 1.0f) < 1e-6);  // verde
  assert(captured.textures.size() == 1);
  assert(captured.textures[0].rgba[0] == 255 && captured.textures[0].rgba[1] == 0);
  assert(captured.state.viewport.width == 64 && captured.state.viewport.height == -64);
  assert(captured.state.scissor.width == 64 && captured.state.scissor.height == 64);
  assert(captured.vertex_shader.writes_position);
  assert(captured.vertex_shader.interpolator_mask == 1);
  assert(captured.pixel_shader.interpolator_mask == 1);
  assert(captured.pixel_shader.color_export_mask == 1);
  assert((*captured.vertex_shader.spirv)[0] == 0x07230203);
  assert((*captured.vertex_shader.spirv)[1] == 0x00010300);  // SPIR-V 1.3

  for (const auto* sh : {&captured.vertex_shader, &captured.pixel_shader}) {
    const std::string path = out_dir + (sh->stage == ShaderStage::kVertex
                                            ? "/fixture_vs.spv"
                                            : "/fixture_ps.spv");
    FILE* f = std::fopen(path.c_str(), "wb");
    assert(f);
    std::fwrite(sh->spirv->data(), 4, sh->spirv->size(), f);
    std::fclose(f);
  }

  // --- rejeições explícitas
  {
    bool handled;
    std::string error;
    // draw predicado: predicação default true executa (rodada10); após
    // SET_PREDICATION op0 sobre dword guest 0 -> false, draw é pulado
    // sem erro e sem preparar.
    const uint32_t payload[4] = {0, initiator, 0x12000, 2 | (1u << 30)};
    const uint32_t set_pred[2] = {0x14000, 0};  // addr, op=0 (dword!=0)
    assert(backend.handle_type3(0x20, false, set_pred, handled, error));
    const uint64_t before = backend.draws_prepared();
    assert(backend.handle_type3(0x22, true, payload, handled, error));
    assert(handled && error.empty());
    assert(backend.draws_prepared() == before);
    // BIN
    assert(!backend.handle_type3(0x34, false, payload, handled, error));
  }
  {
    // cond_exec é suportado; sem exec_end -> erro nomeado
    std::vector<uint32_t> bad;
    append(bad, cf_pair(3, cf_exec_word0(1, 1, 0), 0, 0, 0, 0));
    append(bad, alu(0, 62, true, 0, true, 0, false));
    TranslatedShader sh;
    std::string error;
    assert(!translate_shader(ShaderStage::kVertex, bad, sh, error));
    assert(error.find("exec_end") != std::string::npos);
  }
  {
    // BC3 alpha + BC1 transparente
    uint8_t bc3[16] = {255, 0, 0, 0, 0, 0, 0, 0,
                       0x00, 0xF8, 0x1F, 0x00, 0, 0, 0, 0};
    uint8_t rgba[64];
    decode_bc_block(20, bc3, rgba);
    assert(rgba[0] == 255 && rgba[3] == 255);
    uint8_t bc1[8] = {0x1F, 0x00, 0x00, 0xF8, 0xFF, 0xFF, 0xFF, 0xFF};
    decode_bc_block(18, bc1, rgba);  // c0<c1, idx3 = transparente
    assert(rgba[3] == 0);
  }
  {
    // expansão quad list
    DrawPacket pkt;
    pkt.prim_type = 13;
    pkt.source_select = 0;
    pkt.num_indices = 4;
    DrawState st;
    std::vector<uint32_t> out;
    VkPrimitiveTopology topo;
    bool restart;
    std::string error;
    assert(expand_primitives(pkt, st, {0, 1, 2, 3}, out, topo, restart, error));
    assert(out.size() == 6 && topo == VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
  }

  {
    // DRAW_INDX_2 auto-index (sem viz token, source_select=2)
    bool handled;
    std::string error;
    const uint32_t payload[1] = {4 /*tri*/ | (2 << 6) | (3 << 16)};
    assert(backend.handle_type3(0x36, false, payload, handled, error));
    assert(have_draw && captured.indices.empty() && captured.vertex_count == 3);
  }
  {
    // ALU escalar + predicado + dp4 + kill: traduz e escreve p/ spirv-val
    auto alu_full = [](uint32_t vector_opc, uint32_t dest, bool is_export,
                       uint32_t vector_mask, uint32_t scalar_opc,
                       uint32_t scalar_dest, uint32_t scalar_mask,
                       uint32_t src1, bool src1_temp, uint32_t src2,
                       bool src2_temp, bool predicated, bool pred_cond) {
      std::array<uint32_t, 3> w{};
      w[0] = dest | (scalar_dest << 8) | (is_export ? (1 << 15) : 0) |
             (vector_mask << 16) | (scalar_mask << 20) | (scalar_opc << 26);
      w[1] = (pred_cond ? (1u << 27) : 0) | (predicated ? (1u << 28) : 0);
      w[2] = (src2 << 8) | (src1 << 16) | (vector_opc << 24) |
             (src1_temp ? (1u << 31) : 0) | (src2_temp ? (1u << 30) : 0);
      return w;
    };
    std::vector<uint32_t> ps2;
    // CF: alloc cores + exec_end 4 ALU
    append(ps2, cf_pair(12, 0, cf_alloc_word1(2), 2,
                        cf_exec_word0(1, 4, 0), 0));
    // dp4 r1, r0, r0  (scalar: adds r2.x, c0.w + c0.x)
    append(ps2, alu_full(15, 1, false, 0xF, 0, 2, 0x1, 0, true, 0, true,
                         false, false));
    // setp_gt escalar (opc 29) dest r3 mask x, src3=c0; vetor add r1,r1,c0
    append(ps2, alu_full(0, 1, false, 0xF, 29, 3, 0x1, 1, true, 0, false,
                         false, false));
    // (p0) mul oC0, r1, r0
    append(ps2, alu_full(1, 0, true, 0xF, 50, 0, 0, 1, true, 0, true,
                         true, true));
    // kills_eq escalar (35) src3=c0 -> kill se c0.w==0 (só p/ exercitar)
    append(ps2, alu_full(0, 1, false, 0, 35, 4, 0x1, 1, true, 0, false,
                         false, false));
    TranslatedShader sh;
    std::string error;
    if (!translate_shader(ShaderStage::kPixel, ps2, sh, error)) {
      std::fprintf(stderr, "PS2: %s\n", error.c_str());
      return 1;
    }
    FILE* f = std::fopen((out_dir + "/fixture_ps2.spv").c_str(), "wb");
    assert(f);
    std::fwrite(sh.spirv->data(), 4, sh.spirv->size(), f);
    std::fclose(f);
  }
  std::printf("draw_fixture_test PASS (vs %zu spirv dwords, ps %zu)\n",
              captured.vertex_shader.spirv->size(),
              captured.pixel_shader.spirv->size());
  return 0;
}