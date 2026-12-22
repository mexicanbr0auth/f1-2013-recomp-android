// Fixture sintética compartilhada (ucode próprio + guest + stream PM4).
#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include "xenos_draw/xenos_draw.h"
#include "xenos_vk/pm4.h"
namespace fixture {
using namespace xenos_draw;

// --- mini-assembler ucode (encoding conforme ucode.h público do Xenia)
inline std::array<uint32_t, 3> cf_pair(uint32_t op_a, uint32_t a0, uint32_t a1,
                                uint32_t op_b, uint32_t b0, uint32_t b1) {
  // CF: dword0, dword1[15:0]=a1 com opcode em [15:12]; segundo CF empacotado
  const uint32_t d0 = a0;
  const uint32_t d1 = (a1 & 0xFFF) | (op_a << 12) | ((b0 & 0xFFFF) << 16);
  const uint32_t d2 = (b0 >> 16) | ((b1 & 0xFFF) << 16) | (op_b << 28);
  return {d0, d1, d2};
}
inline uint32_t cf_exec_word0(uint32_t addr, uint32_t count, uint32_t sequence) {
  return addr | (count << 12) | (sequence << 16);
}
inline uint32_t cf_alloc_word1(uint32_t alloc_type) { return alloc_type << 9; }

inline std::array<uint32_t, 3> vfetch(uint32_t dst, uint32_t vf, uint32_t format,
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
inline std::array<uint32_t, 3> tfetch(uint32_t dst, uint32_t tf, uint32_t src) {
  const uint32_t dst_swiz = 0 | (1 << 3) | (2 << 6) | (3 << 9);
  std::array<uint32_t, 3> w{};
  w[0] = 1 | (src << 5) | (dst << 12) | (tf << 20) | ((0 | (1 << 2)) << 26);
  w[1] = dst_swiz | (3 << 12) /*mag use-const*/ | (3 << 14) | (3 << 16) |
         (7 << 18) /*aniso use-const*/ | (3 << 23) | (3 << 25);
  w[2] = (1 << 14);  // dimension 2D (w2 bits14-15, ucode real rodada12)
  return w;
}
// ALU: vector opc, dest (temp ou export), src1 temp, src2 temp/const
inline std::array<uint32_t, 3> alu(uint32_t vector_opc, uint32_t dest, bool is_export,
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

inline void append(std::vector<uint32_t>& v, std::array<uint32_t, 3> a) {
  v.insert(v.end(), a.begin(), a.end());
}
inline uint32_t type3(uint8_t opcode, uint32_t payload_dwords) {
  return 0xC0000000u | ((payload_dwords - 1) << 16) | (uint32_t(opcode) << 8);
}
inline uint32_t type0(uint32_t reg, uint32_t count) {
  return ((count - 1) << 16) | reg;
}
inline uint32_t fbits(float f) { uint32_t v; std::memcpy(&v, &f, 4); return v; }

inline std::vector<uint32_t> make_vs() {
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
inline std::vector<uint32_t> make_ps() {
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

inline bool build_prepared_draw(PreparedDraw& captured, std::string& error) {
  Guest guest;
  const float pos[3][3] = {{-0.5f,-0.5f,0.5f},{0.5f,-0.5f,0.5f},{0.0f,0.5f,0.5f}};
  for (int i=0;i<3;++i) for(int c=0;c<3;++c)
    guest.put32be(0x10000+i*12+c*4, fbits(pos[i][c]));
  const uint8_t colors[3][4] = {{255,0,0,255},{0,255,0,255},{0,0,255,255}};
  std::memcpy(guest.mem.data()+0x11000, colors, 12);
  guest.put16be(0x12000,0); guest.put16be(0x12002,1); guest.put16be(0x12004,2);
  uint8_t block[8]={0x00,0xF8,0x1F,0x00,0,0,0,0};
  std::memcpy(guest.mem.data()+0x13000, block, 8);
  xenos_vk::CommandProcessor cp;
  bool have=false;
  DrawBackend backend([&](uint32_t i){return cp.read_register(i);}, guest.reader(),
    [&](const PreparedDraw& d, std::string&){captured=d;have=true;return true;});
  std::vector<uint32_t> stream;
  auto push=[&](std::initializer_list<uint32_t> v){stream.insert(stream.end(),v.begin(),v.end());};
  push({type0(reg::kPaClVportXScale,6),fbits(32),fbits(32),fbits(-32),fbits(32),fbits(1),fbits(0)});
  push({type0(reg::kPaClVteCntl,1),0x3F});
  push({type0(reg::kPaScWindowScissorTl,2),0,64|(64<<16)});
  push({type0(reg::kPaScScreenScissorTl,2),0,64|(64<<16)});
  push({type0(reg::kRbSurfaceInfo,1),64});
  push({type0(reg::kRbColorMask,1),0xF});
  push({type0(reg::kRbDepthControl,1),2|4|(1<<4)});
  push({type0(reg::kRbBlendControl0,1),1|(1<<16)});
  push({type0(reg::kSqProgramCntl,1),0});
  push({type3(0x2D,5),0,0,0,0,0});
  push({type3(0x2D,3),(1<<16)|0,3|((0x10000/4)<<2),2|(18<<2)});
  push({type3(0x2D,3),(1<<16)|6,3|((0x11000/4)<<2),0|(6<<2)});
  push({type3(0x2D,7),(1<<16)|12,2,18|((0x13000>>12)<<12),3|(3<<13),
        (0|(1<<3)|(2<<6)|(3<<9))<<1,0,1<<9});
  const auto vs=make_vs(); const auto ps=make_ps();
  push({type3(0x2B,uint32_t(2+vs.size())),0,uint32_t(vs.size())});
  stream.insert(stream.end(),vs.begin(),vs.end());
  push({type3(0x2B,uint32_t(2+ps.size())),1,uint32_t(ps.size())});
  stream.insert(stream.end(),ps.begin(),ps.end());
  const uint32_t initiator=4|(3<<16);
  push({type3(0x22,4),0,initiator,0x12000,3|(1u<<30)});
  auto result=cp.process(stream,[&](const xenos_vk::PacketView& pkt,std::string& err){
    bool handled=false;
    const bool ok=backend.handle_type3(pkt.opcode,pkt.predicate,pkt.payload,handled,err);
    return ok&&handled;});
  if(result.code!=xenos_vk::ParseCode::complete){error=result.error;return false;}
  if(!have){error="sem draw";return false;}
  return true;
}
}  // namespace fixture
