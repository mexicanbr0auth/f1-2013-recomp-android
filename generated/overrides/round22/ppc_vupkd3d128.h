// Rodada 22 frente A: vupkd3d128 FLOAT16_2/FLOAT16_4 + vpkd3d128
// FLOAT16_2, que o XenonRecomp local emite como __builtin_debugtrap()
// (recompiler.cpp: VUPKD3D128 so implementa type 0 D3DCOLOR e type 1
// SHORT2; VPKD3D128 so type 0 e type 5 FLOAT16_4). O fault pc=0
// pos-video (exit 133, SIGTRAP) era esse debugtrap em sub_8287E318,
// nao callback/descriptor nulo.
//
// Lane order (vetor guest revertido inteiro no host, convencao do
// recomp): a fonte empacotada do unpack fica no chunk baixo guest.
// FLOAT16_4: halfs guest bytes 8..15 = host u16[3,2,1,0] nas
// componentes guest x,y,z,w = host f32[3,2,1,0], ou seja
// dst.u32[i] = conv(src.u16[i]). Prova no chamador sub_8287E318:
// upk(v58), upk(vsldoi8(v58)), upk(vsldoi8(v59)) montam as linhas
// 0,1,2 sequenciais de 12 halfs + linha de floats em +24/+28/+32;
// com fonte no chunk alto as linhas sairiam trocadas. FLOAT16_2
// segue o padrao do SHORT2 ja implementado: fonte host u16[1],u16[0]
// -> guest (x,y,0,1) = host f32[3],f32[2],f32[1]=0,f32[0]=1.
//
// Half Xenon: 1-5-10, sem infinito (pack satura em 0x7FFF, ver
// codigo FLOAT16_4 ja gerado). Unpack: normal exato; subnormal
// (exp=0) flush p/ zero com sinal (VMX flush); exp=31 satura p/
// +-65504 (formato sem infinito; encoding nunca sai do pack).
// Pack: truncamento + saturacao, identico ao FLOAT16_4 existente.
#pragma once
#include <cstdint>

inline uint32_t f1_r22_half_to_float_bits(uint16_t h) noexcept {
  const uint32_t sign = uint32_t(h & 0x8000u) << 16;
  const uint32_t exp = (uint32_t(h) >> 10) & 0x1Fu;
  const uint32_t frac = uint32_t(h) & 0x3FFu;
  if (exp == 0) return sign;                       // subnormal -> +-0
  if (exp == 31) return sign | 0x477FE000u;        // satura +-65504
  return sign | ((exp + 112u) << 23) | (frac << 13);
}

inline uint16_t f1_r22_float_bits_to_half(uint32_t bits) noexcept {
  const uint32_t sign = (bits >> 16) & 0x8000u;
  const uint32_t abs_bits = bits & 0x7FFFFFFFu;
  // NaN/inf e |x| > 65504 saturam (bits de 65504 = 0x477FE000;
  // comparacao de bits == comparacao de float p/ valores >= 0).
  if (abs_bits > 0x477FE000u) return uint16_t(sign | 0x7FFFu);
  const uint32_t exp8 = (bits >> 23) & 0xFFu;
  const uint32_t mant10 = (bits & 0x7FE000u) >> 13;
  uint32_t mag;
  if (exp8 > 0x70u) {
    mag = ((exp8 - 0x70u) << 10) + mant10;
  } else {
    const uint32_t shift = 0x71u - exp8;
    mag = shift > 31u ? 0u : ((0x400u + mant10) >> shift);
  }
  return uint16_t(sign | mag);
}

// vupkd3d128 dst,src,20 (type 5 FLOAT16_4)
template <typename V>
inline void f1_r22_vupkd3d128_float16_4(V& dst, const V& src) noexcept {
  const uint16_t h[4] = {src.u16[0], src.u16[1], src.u16[2], src.u16[3]};
  for (int i = 0; i < 4; ++i) dst.u32[i] = f1_r22_half_to_float_bits(h[i]);
}

// vupkd3d128 dst,src,12 (type 3 FLOAT16_2) -> guest (x,y,0,1)
template <typename V>
inline void f1_r22_vupkd3d128_float16_2(V& dst, const V& src) noexcept {
  const uint16_t hx = src.u16[1];
  const uint16_t hy = src.u16[0];
  dst.u32[3] = f1_r22_half_to_float_bits(hx);
  dst.u32[2] = f1_r22_half_to_float_bits(hy);
  dst.u32[1] = 0u;           // guest z = 0
  dst.u32[0] = 0x3F800000u;  // guest w = 1
}

// vpkd3d128 dst,src,3,1,3 (type 3 FLOAT16_2, chunk host u32[3]):
// guest x=host f32[3] -> host u16[7], guest y=host f32[2] -> u16[6];
// demais lanes do dst preservadas (insercao em chunk, como o
// FLOAT16_4 existente so escreve as lanes do chunk).
template <typename V>
inline void f1_r22_vpkd3d128_float16_2_chunk3(V& dst, const V& src) noexcept {
  const uint32_t x = src.u32[3];
  const uint32_t y = src.u32[2];
  dst.u16[7] = f1_r22_float_bits_to_half(x);
  dst.u16[6] = f1_r22_float_bits_to_half(y);
}
