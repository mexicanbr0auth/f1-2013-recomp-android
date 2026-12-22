// Rodada 22 integrador: vcmpbfp128 (VMX128), emitido como
// __builtin_debugtrap() pelo XenonRecomp local. Era o proximo fault
// pos-vupkd3d128: exit133 seq266 em sub_824B4408 (TU83).
//
// Spec provada (AltiVec PEM Rev.3, ALTIVECPEM, secao vcmpbfp;
// VMX128 usa a mesma semantica de elemento, so muda o banco de
// registradores): por elemento float32 a (vA) e bound b (vB), o
// resultado e um valor de 2 bits nos bits altos da palavra:
//   bit31 = 1 se NAO (a <= b)    [a > b, ou NaN em a/b]
//   bit30 = 1 se NAO (a >= -b)   [a < -b, ou NaN em a/b]
//   bits29..0 = 0
// Dentro dos bounds [-b,b] -> 0x00000000; a > b -> 0x80000000;
// a < -b -> 0x40000000; NaN (ou b negativo com a fora dos dois
// lados) -> 0xC0000000. Nota do manual: b negativo => fora de
// bounds; NaN => os dois bits altos = 1 (segue das comparacoes
// ordenadas falsas, sem caso especial).
// Denormal: o manual trunca p/ 0 se VSCR[NJ]=1 (flush). Aqui a
// comparacao e float32 comum, como os demais compares gerados
// (vcmpeqfp128 via simde); flush de denormal depende do modo FP
// do host/runner, nao forcado aqui.
// Rc (CR6) nao existe nos 7 sites (mnemonico sem '.').
//
// Conferencia nos chamadores: TU83/150/169 usa o resultado como
// mascara de vsel (so bits de sinal/segundo bit selecionam);
// TU205 (frustum clip) permuta os bytes altos e faz AND entre
// cantos: 0 = dentro dos bounds, sai do loop. Ambos fecham so
// com esta codificacao.
#pragma once
#include <cstdint>

inline uint32_t f1_r22_vcmpbfp_elem(float a, float b) noexcept {
  uint32_t r = 0;
  if (!(a <= b)) r |= 0x80000000u;
  if (!(a >= -b)) r |= 0x40000000u;
  return r;
}

// vcmpbfp128 dst,a,b. Le a/b inteiros antes de escrever dst
// (site TU205: dst == b, v63).
template <typename V>
inline void f1_r22_vcmpbfp128(V& dst, const V& a, const V& b) noexcept {
  const float av[4] = {a.f32[0], a.f32[1], a.f32[2], a.f32[3]};
  const float bv[4] = {b.f32[0], b.f32[1], b.f32[2], b.f32[3]};
  for (int i = 0; i < 4; ++i) dst.u32[i] = f1_r22_vcmpbfp_elem(av[i], bv[i]);
}
