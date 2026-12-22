// Tradutor Xenos ucode -> SPIR-V 1.3 (subconjunto coerente, rejeição
// explícita). Encoding de instruções conforme documentação pública do Xenia
// (ucode.h, BSD-3 — ver LICENSE-THIRD-PARTY.md); emissor SPIR-V próprio,
// sem dependência de glslang/SPIRV-Tools em runtime.
//
// Suportado:
//  CF: nop, exec/exec_end, cond_exec(_end) por bool const b0..255,
//      cond_exec_pred(_end) por p0 (condição invertida inclusa),
//      cond_exec_pred_clean(_end) (bool const; predicate-clean é hint),
//      loop_start/loop_end (i0..31: count/start/step, repeat, break
//      predicado, aninhamento até 4, aL salvo/restaurado por nível),
//      cond_call (incondicional/bool/predicado, pilha até 4), return
//      (sem call = nop), cond_jmp (incondicional/bool/predicado), alloc
//      (exceto memexport), mark_vs_fetch_done.
//      Estratégia SPIR-V: CF só linear (nop/exec/alloc/mark) emite blocos
//      sequenciais como antes; CF com branch vira máquina de estados —
//      um bloco por instrução CF dentro de um loop estruturado único
//      (OpLoopMerge + OpSwitch por PC, pilhas de call/loop em variáveis).
//      CF arbitrário (jmp p/ dentro de loop, call/return, loop com break
//      predicado) não é estruturável em geral sem análise de CFG; a
//      máquina de estados é correta p/ qualquer grafo e o custo é um
//      dispatch por instrução CF (não por ALU). Teto de segurança de
//      1M passos CF: acima disso o shader termina (ucode malformado não
//      pendura a GPU; shader de menu legítimo não chega perto).
//  Fetch: vfetch full/mini (índice implícito r0.x -> vertex input),
//         tfetch2D (sampler binding 1+tf, sem offset/lod manual),
//         getGradients (opcode 18, rodada17: PS real do F1
//         50082012 1f1ff688 00000000 = getGradients r2, r0.xy, tf0;
//         NÃO é getCompTexLOD — o uso posterior prova: quadrado +
//         soma (a²+c², b²+d²) + sqrt = |grad u|, |grad v|).
//         Resultado (ddx a, ddy a, ddx b, ddy b) dos dois componentes
//         nomeados do src (XZ=ddx, YW=ddy; encoding ucode.h/Xenia
//         como especificação), via OpDPdx/OpDPdy no PS, 0 no VS.
//         Sem escala por tamanho de textura: derivada crua do
//         registrador; const_index/filtros/dimension ignorados.
//         vfetch calculado (temp/div-mod instancing) -> SSBO readonly
//         binding 33+slot, formatos 31/32/33/34/35/36/37/38/57, clamp
//         por OpArrayLength. VS: r0.x inicial = gl_VertexIndex.
//         Dest/src relativos (+aL, ou +a0 se o exec está em modo a0).
//  ALU vetorial: add mul max min seq sgt sge sne frc trunc floor mad
//      cnd_eq/ge/gt dp4 dp3 dp2add max4 dst kill_eq/gt/ge/ne (PS) maxa.
//  ALU escalar: adds(+prev) muls(+prev/+prev2) maxs mins seqs sgts sges
//      snes frcs truncs floors exp log(c) rcp(c/f) rsq(c/f) subs(+prev)
//      mulsc/addsc/subsc (42-47: c[src3].Wcomp OP r[temp].Xcomp, índice
//      do temp repartido entre opcode/src3_sel/src3_swiz) setp_*
//      kills_* sqrt sin cos retain_prev maxas/maxasf (escrevem a0).
//      Efeitos colaterais escalares (ps/p0/a0/kill) executam mesmo com
//      write mask 0, como no hardware.
//  Exports: VS oPos + interpoladores o0..15; PS oC0..3 + oDepth.
//  Constantes c0..255 via UBO (binding 0). Predicado p0 suportado.
//  Endereçamento relativo: temp src/dest +aL (índice & 63), constante
//      c[base+aL] / c[base+a0] (fora de 0..255 lê 0), fetch dest/src
//      relativo. a0 escrito por maxa/maxas/maxasf; aL pelos loops.
//  Bool/loop constants: quando o shader usa b#/i#, o UBO ganha um segundo
//      membro ivec4 bool_loop[10] no offset 8192 (40 int32: [0..7] bool,
//      [8..39] = loop constants i0..31) e TranslatedShader marca
//      uses_bool_loop_constants. Sem uso, o UBO é idêntico ao anterior
//      (só vec4 c[512]). Quem preenche/sobe esse membro é o backend
//      (snapshot dos registradores bool/loop + upload) — ver xenos_draw.h.
// Não suportado (erro explícito): memexport, cube/3D tfetch,
//  demais fetch opcodes (getCompTexLOD/getWeights/setGradients*/...),
//  setp_*_push vetorial, cube, escalar 41/51-63
//  (inválidos), exports oPts/eA/eM, vfetch calculado fora dos formatos SSBO.
//  F1_DUMP_UCODE=1: dump completo (dedup por hash) de cada ucode que
//  entra em translate_shader, p/ fixture offline sem depender do guest.
#include "xenos_draw/xenos_draw.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <set>

namespace xenos_draw {
namespace {

// ------------------------------------------------------------- SPIR-V opcodes
enum Spv : uint32_t {
  OpNop = 0, OpUndef = 1, OpSource = 3, OpName = 5, OpExtension = 10,
  OpExtInstImport = 11, OpExtInst = 12, OpMemoryModel = 14,
  OpEntryPoint = 15, OpExecutionMode = 16, OpCapability = 17,
  OpTypeVoid = 19, OpTypeBool = 20, OpTypeInt = 21, OpTypeFloat = 22,
  OpTypeVector = 23, OpTypeArray = 28, OpTypeStruct = 30,
  OpTypePointer = 32, OpTypeFunction = 33, OpTypeImage = 25,
  OpTypeSampledImage = 27, OpConstantTrue = 41, OpConstantFalse = 42,
  OpConstant = 43, OpConstantComposite = 44, OpFunction = 54,
  OpFunctionEnd = 56, OpVariable = 59, OpImageSampleImplicitLod = 87,
  OpImageSampleExplicitLod = 88, OpLoad = 61, OpStore = 62,
  OpAccessChain = 65, OpDecorate = 71, OpMemberDecorate = 72,
  OpVectorExtractDynamic = 77, OpVectorInsertDynamic = 78,
  OpVectorShuffle = 79, OpCompositeConstruct = 80, OpCompositeExtract = 81,
  OpCompositeInsert = 82, OpCopyObject = 83, OpFNegate = 127,
  OpFAdd = 129, OpFSub = 131, OpFMul = 133, OpFDiv = 136,
  OpDot = 148, OpFOrdEqual = 180, OpFUnordNotEqual = 183,
  OpFOrdLessThan = 184, OpFOrdGreaterThan = 186,
  OpFOrdLessThanEqual = 188, OpFOrdGreaterThanEqual = 190,
  OpSelect = 169, OpLogicalOr = 166, OpLogicalAnd = 167, OpLogicalNot = 168,
  OpBitcast = 124, OpConvertFToS = 110, OpConvertSToF = 111,
  OpIAdd = 128, OpISub = 130, OpIMul = 132,
  OpIEqual = 170, OpINotEqual = 171, OpSGreaterThan = 173,
  OpSGreaterThanEqual = 175, OpSLessThan = 177, OpSLessThanEqual = 179,
  OpShiftRightLogical = 194, OpShiftRightArithmetic = 195,
  OpShiftLeftLogical = 196, OpBitwiseAnd = 199,
  OpDPdx = 207, OpDPdy = 208,
  OpLoopMerge = 246, OpSelectionMerge = 247, OpLabel = 248, OpBranch = 249,
  OpTypeRuntimeArray = 29, OpArrayLength = 68,
  OpBranchConditional = 250, OpSwitch = 251, OpKill = 252, OpReturn = 253,
};
// GLSL.std.450
enum Glsl : uint32_t {
  GlslFAbs = 4, GlslFloor = 8, GlslTrunc = 3, GlslFract = 10,
  GlslUnpackHalf2x16 = 62,
  GlslSqrt = 31, GlslExp2 = 29, GlslLog2 = 30, GlslSin = 13, GlslCos = 14,
  GlslFClamp = 43, GlslSClamp = 45, GlslFMax = 40, GlslFMin = 37,
  GlslPow = 26,
};
enum Storage : uint32_t {
  StorageUniformConstant = 0, StorageInput = 1, StorageUniform = 2,
  StorageOutput = 3, StorageFunction = 7, StorageStorageBuffer = 12,
};
enum Decor : uint32_t {
  DecorBlock = 2, DecorArrayStride = 6, DecorBuiltIn = 11,
  DecorFlat = 14, DecorNoPerspective = 13, DecorLocation = 30,
  DecorBinding = 33, DecorDescriptorSet = 34, DecorOffset = 35,
  DecorNonWritable = 24,
};
enum BuiltIn : uint32_t {
  BuiltInPosition = 0, BuiltInFragCoord = 15, BuiltInFragDepth = 22,
  BuiltInVertexIndex = 42,
};

struct Block {
  uint32_t label = 0;
  std::vector<uint32_t> words;
  bool terminated = false;
};

struct Builder {
  uint32_t next_id = 1;
  std::vector<uint32_t> caps, ext_import, memory_model, entry, exec_modes;
  std::vector<uint32_t> decorations, types_consts_globals;
  std::vector<Block> blocks;
  size_t current = 0;
  uint32_t glsl_ext = 0;

  uint32_t id() { return next_id++; }
  static void put(std::vector<uint32_t>& sec, uint32_t op,
                  std::initializer_list<uint32_t> ops) {
    sec.push_back((uint32_t(ops.size() + 1) << 16) | op);
    sec.insert(sec.end(), ops.begin(), ops.end());
  }
  static void putv(std::vector<uint32_t>& sec, uint32_t op,
                   const std::vector<uint32_t>& ops) {
    sec.push_back((uint32_t(ops.size() + 1) << 16) | op);
    sec.insert(sec.end(), ops.begin(), ops.end());
  }
  void emit(uint32_t op, std::initializer_list<uint32_t> ops) {
    put(blocks[current].words, op, ops);
  }
  void emitv(uint32_t op, const std::vector<uint32_t>& ops) {
    putv(blocks[current].words, op, ops);
  }
  uint32_t new_block() {
    Block b;
    b.label = id();
    blocks.push_back(std::move(b));
    return blocks.back().label;
  }
  // Reserva label p/ bloco criado depois (ordem textual = ordem de
  // criação; merge/continue do loop CF vão por último).
  uint32_t reserve_label() { return id(); }
  void new_block_with_label(uint32_t label) {
    Block b;
    b.label = label;
    blocks.push_back(std::move(b));
  }
  void switch_to(uint32_t label) {
    for (size_t i = 0; i < blocks.size(); ++i)
      if (blocks[i].label == label) { current = i; return; }
  }
  std::vector<uint32_t> assemble(uint32_t main_fn,
                                 const std::vector<uint32_t>& interface_vars) {
    std::vector<uint32_t> out = {0x07230203u, 0x00010300u, 0u, 0u, 0u};
    auto append = [&](const std::vector<uint32_t>& s) {
      out.insert(out.end(), s.begin(), s.end());
    };
    append(caps);
    append(ext_import);
    append(memory_model);
    append(entry);
    append(exec_modes);
    append(decorations);
    append(types_consts_globals);
    // function main
    // (OpFunction etc. emitidos pelo tradutor em fn_header/fn_footer)
    append(fn_header);
    for (const Block& b : blocks) {
      put(out, OpLabel, {b.label});
      append(b.words);
    }
    append(fn_footer);
    (void)main_fn;
    (void)interface_vars;
    out[3] = next_id;
    return out;
  }
  std::vector<uint32_t> fn_header, fn_footer;
};

uint32_t bits(uint32_t v, uint32_t shift, uint32_t count) noexcept {
  return (v >> shift) & ((1u << count) - 1u);
}
int32_t sign_extend(uint32_t v, uint32_t count) noexcept {
  // Rodada25: formula anterior descartava o bit de sinal
  // (-512 em 15 bits virava -16896; scissor de banda zerava).
  return static_cast<int32_t>(v << (32 - count)) >> (32 - count);
}

struct Translator {
  ShaderStage stage;
  ShaderTranslateOptions options;
  std::span<const uint32_t> ucode;
  TranslatedShader out;
  std::string error;
  Builder b;

  // tipos
  uint32_t t_void, t_bool, t_float, t_int, t_uint, t_vec4, t_bvec4;
  uint32_t t_ptr_fn_vec4, t_ptr_fn_float, t_ptr_fn_bool, t_ptr_fn_int;
  uint32_t t_ptr_in_vec4, t_ptr_out_vec4, t_ptr_out_float;
  uint32_t t_ptr_uniform_vec4, t_ptr_uniform_ivec4, t_ivec4,
      t_ubo_struct,
      t_ptr_uniform_struct;
  uint32_t t_image, t_sampled_image, t_ptr_uniform_constant_sampled;
  uint32_t ubo_var = 0;
  std::map<uint32_t, uint32_t> float_consts, int_consts;
  uint32_t const_vec4_zero = 0, const_vec4_one = 0;
  uint32_t bool_true = 0, bool_false = 0;

  std::array<uint32_t, 64> temp_vars{};
  uint32_t pred_var = 0, ps_var = 0;
  uint32_t diag_interp_var = 0;  // rodada28 force_interp snapshot
  uint32_t a0_var = 0, aL_var = 0;
  // máquina de estados CF (só quando branching)
  bool branching = false;
  bool uses_bool_loop = false;
  uint32_t clause_addr_mode = 0;  // exec atual: 0 = relativo aL, 1 = a0
  uint32_t pc_var = 0, call_sp_var = 0, loop_depth_var = 0, cf_step_var = 0;
  std::array<uint32_t, 4> call_stack_vars{};
  std::array<uint32_t, 4> loop_count_vars{}, loop_iter_vars{},
      loop_step_vars{}, loop_saved_aL_vars{}, loop_repeat_vars{};
  std::map<uint32_t, uint32_t> input_vars;    // location -> var
  std::map<uint32_t, uint32_t> output_vars;   // export index -> var
  std::map<uint32_t, uint32_t> texture_vars;  // tf index -> var
  std::map<uint32_t, uint32_t> ssbo_vars;     // slot -> var (binding 33+slot)
  uint32_t vertex_index_var = 0;              // VS: BuiltIn VertexIndex
  uint32_t frag_coord_var = 0;                // PS param_gen: FragCoord
  uint32_t t_ptr_in_int = 0, t_ptr_ssbo_uint = 0;
  // Classificacao pre-scan de cada vfetch (ordem CF = ordem de traducao):
  // true = indice calculado (SSBO), false = implicito (vertex input).
  std::vector<char> fetch_is_ssbo;
  size_t fetch_cursor = 0;
  uint64_t written_temps = 0;
  bool ended = false;

  // vfetch anterior (mini)
  bool have_prev_vfetch = false;
  VertexAttributeFetch prev_vfetch;

  bool fail(const std::string& msg) { error = msg; return false; }

  uint32_t fconst(float f) {
    uint32_t bitsv;
    std::memcpy(&bitsv, &f, 4);
    auto it = float_consts.find(bitsv);
    if (it != float_consts.end()) return it->second;
    const uint32_t id = b.id();
    Builder::put(b.types_consts_globals, OpConstant, {t_float, id, bitsv});
    float_consts[bitsv] = id;
    return id;
  }
  uint32_t iconst(int32_t v) {
    auto it = int_consts.find(uint32_t(v));
    if (it != int_consts.end()) return it->second;
    const uint32_t id = b.id();
    Builder::put(b.types_consts_globals, OpConstant, {t_int, id, uint32_t(v)});
    int_consts[uint32_t(v)] = id;
    return id;
  }
  uint32_t vec4_const(float x, float y, float z, float w) {
    const uint32_t id = b.id();
    Builder::put(b.types_consts_globals, OpConstantComposite,
                 {t_vec4, id, fconst(x), fconst(y), fconst(z), fconst(w)});
    return id;
  }

  // --- helpers de emissão no bloco atual
  uint32_t load(uint32_t ptr_type, uint32_t var, uint32_t result_type) {
    const uint32_t id = b.id();
    (void)ptr_type;
    b.emit(OpLoad, {result_type, id, var});
    return id;
  }
  uint32_t load_vec4(uint32_t var) { return load(t_ptr_fn_vec4, var, t_vec4); }
  void store(uint32_t var, uint32_t value) { b.emit(OpStore, {var, value}); }
  uint32_t binop(uint32_t op, uint32_t type, uint32_t a, uint32_t c) {
    const uint32_t id = b.id();
    b.emit(op, {type, id, a, c});
    return id;
  }
  uint32_t glsl1(uint32_t inst, uint32_t type, uint32_t a) {
    const uint32_t id = b.id();
    b.emit(OpExtInst, {type, id, b.glsl_ext, inst, a});
    return id;
  }
  uint32_t glsl2(uint32_t inst, uint32_t type, uint32_t a, uint32_t c) {
    const uint32_t id = b.id();
    b.emit(OpExtInst, {type, id, b.glsl_ext, inst, a, c});
    return id;
  }
  uint32_t glsl3(uint32_t inst, uint32_t type, uint32_t a, uint32_t c, uint32_t d) {
    const uint32_t id = b.id();
    b.emit(OpExtInst, {type, id, b.glsl_ext, inst, a, c, d});
    return id;
  }
  uint32_t extract(uint32_t vec, uint32_t comp) {
    const uint32_t id = b.id();
    b.emit(OpCompositeExtract, {t_float, id, vec, comp});
    return id;
  }
  uint32_t splat(uint32_t scalar) {
    const uint32_t id = b.id();
    b.emit(OpCompositeConstruct, {t_vec4, id, scalar, scalar, scalar, scalar});
    return id;
  }
  // merge masked: result = old com componentes de mask vindas de value
  uint32_t merge_mask(uint32_t old_v, uint32_t value, uint32_t mask) {
    if (mask == 0xF) return value;
    uint32_t result = old_v;
    for (uint32_t i = 0; i < 4; ++i) {
      if (!(mask & (1u << i))) continue;
      const uint32_t comp = extract(value, i);
      const uint32_t id = b.id();
      b.emit(OpCompositeInsert, {t_vec4, id, comp, result, i});
      result = id;
    }
    return result;
  }
  // mul legada D3D9: 0 * inf/nan = +0
  uint32_t legacy_mul(uint32_t a, uint32_t c) {
    const uint32_t prod = binop(OpFMul, t_vec4, a, c);
    const uint32_t zero = const_vec4_zero;
    const uint32_t a_zero = binop(OpFOrdEqual, t_bvec4, a, zero);
    const uint32_t c_zero = binop(OpFOrdEqual, t_bvec4, c, zero);
    const uint32_t either = binop(OpLogicalOr, t_bvec4, a_zero, c_zero);
    const uint32_t id = b.id();
    b.emit(OpSelect, {t_vec4, id, either, zero, prod});
    return id;
  }
  uint32_t legacy_mul_scalar(uint32_t a, uint32_t c) {
    const uint32_t prod = binop(OpFMul, t_float, a, c);
    const uint32_t z = fconst(0.0f);
    const uint32_t az = binop(OpFOrdEqual, t_bool, a, z);
    const uint32_t cz = binop(OpFOrdEqual, t_bool, c, z);
    const uint32_t either = binop(OpLogicalOr, t_bool, az, cz);
    const uint32_t id = b.id();
    b.emit(OpSelect, {t_float, id, either, z, prod});
    return id;
  }

  // --- helpers inteiros / endereçamento dinâmico
  uint32_t load_int(uint32_t var) { return load(t_ptr_fn_int, var, t_int); }
  uint32_t ibinop(uint32_t op, uint32_t a, uint32_t c) {
    return binop(op, t_int, a, c);
  }
  uint32_t icmp(uint32_t op, uint32_t a, uint32_t c) {
    return binop(op, t_bool, a, c);
  }
  uint32_t select_bool(uint32_t cond, uint32_t a, uint32_t c) {
    const uint32_t id = b.id();
    b.emit(OpSelect, {t_bool, id, cond, a, c});
    return id;
  }
  uint32_t select_int(uint32_t cond, uint32_t a, uint32_t c) {
    const uint32_t id = b.id();
    b.emit(OpSelect, {t_int, id, cond, a, c});
    return id;
  }
  // OpSelect vec4 exige condição bvec4 (não bool escalar)
  uint32_t select_vec4(uint32_t cond, uint32_t a, uint32_t c) {
    const uint32_t cond4 = b.id();
    b.emit(OpCompositeConstruct, {t_bvec4, cond4, cond, cond, cond, cond});
    const uint32_t id = b.id();
    b.emit(OpSelect, {t_vec4, id, cond4, a, c});
    return id;
  }
  uint32_t logical_not(uint32_t v) {
    const uint32_t id = b.id();
    b.emit(OpLogicalNot, {t_bool, id, v});
    return id;
  }
  // índice temp dinâmico: (base + aL/a0) & 63 (wrap do hardware)
  uint32_t temp_index(uint32_t base, bool use_a0) {
    const uint32_t addr = load_int(use_a0 ? a0_var : aL_var);
    const uint32_t sum = ibinop(OpIAdd, iconst(int32_t(base)), addr);
    return ibinop(OpBitwiseAnd, sum, iconst(63));
  }
  uint32_t load_temp_dynamic(uint32_t idx) {
    uint32_t result = const_vec4_zero;
    for (uint32_t i = 0; i < 64; ++i) {
      const uint32_t eq = icmp(OpIEqual, idx, iconst(int32_t(i)));
      result = select_vec4(eq, load_vec4(temp_vars[i]), result);
    }
    return result;
  }
  void store_temp_dynamic(uint32_t idx, uint32_t value, uint32_t mask) {
    if (mask == 0) return;
    for (uint32_t i = 0; i < 64; ++i) {
      const uint32_t old = load_vec4(temp_vars[i]);
      const uint32_t merged = merge_mask(old, value, mask);
      const uint32_t eq = icmp(OpIEqual, idx, iconst(int32_t(i)));
      store(temp_vars[i], select_vec4(eq, merged, old));
    }
    written_temps = ~0ull;  // pode ter escrito qualquer temp (incl. r0)
  }
  // Bancos ALU separados: VS c0..255 = slots UBO 0..255, PS c0..255 =
  // slots 256..511 (evidência rodada12: VS c0=(512,128,0,1) tamanho do
  // sprite, PS c0=(1,1,1,fade) em slot 256; snapshot único fazia o PS
  // multiplicar a textura por (512,128,0,1) -> amarelo/verde).
  uint32_t const_bank_base() const {
    return stage == ShaderStage::kPixel ? 256 : 0;
  }
  // c[base + aL/a0]; fora de 0..255 lê 0 (definido, sem OOB no UBO)
  uint32_t load_const_dynamic(uint32_t base, bool use_a0) {
    const uint32_t addr = load_int(use_a0 ? a0_var : aL_var);
    const uint32_t idx = ibinop(OpIAdd, iconst(int32_t(base)), addr);
    const uint32_t clamped = glsl3(
        GlslSClamp, t_int,
        ibinop(OpIAdd, idx, iconst(int32_t(const_bank_base()))),
        iconst(int32_t(const_bank_base())),
        iconst(int32_t(const_bank_base() + 255)));
    const uint32_t ptr = b.id();
    b.emit(OpAccessChain, {t_ptr_uniform_vec4, ptr, ubo_var, iconst(0),
                           clamped});
    const uint32_t value = load(t_ptr_uniform_vec4, ptr, t_vec4);
    const uint32_t ge0 = icmp(OpSGreaterThanEqual, idx, iconst(0));
    const uint32_t lt256 = icmp(OpSLessThan, idx, iconst(256));
    const uint32_t in_range = binop(OpLogicalAnd, t_bool, ge0, lt256);
    return select_vec4(in_range, value, const_vec4_zero);
  }
  // membro bool_loop do UBO (só existe se uses_bool_loop)
  uint32_t load_bool_loop_word(uint32_t index) {
    const uint32_t ptr = b.id();
    b.emit(OpAccessChain, {t_ptr_uniform_ivec4, ptr, ubo_var, iconst(1),
                           iconst(int32_t(index / 4))});
    const uint32_t vec = load(t_ptr_uniform_ivec4, ptr, t_ivec4);
    const uint32_t id = b.id();
    b.emit(OpCompositeExtract, {t_int, id, vec, index % 4});
    return id;
  }
  // condição bool const: (bN == condition)
  uint32_t bool_const_condition(uint32_t bool_addr, bool condition) {
    const uint32_t word = load_bool_loop_word(bool_addr / 32);
    const uint32_t mask = iconst(int32_t(1u << (bool_addr % 32)));
    const uint32_t bit = ibinop(OpBitwiseAnd, word, mask);
    const uint32_t is_true = icmp(OpINotEqual, bit, iconst(0));
    return condition ? is_true : logical_not(is_true);
  }
  // condição predicado: (p0 == condition)
  uint32_t pred_condition(bool condition) {
    const uint32_t p = load(t_ptr_fn_bool, pred_var, t_bool);
    return condition ? p : logical_not(p);
  }
  // pilhas CF de 4 slots (call/loop): select-chain, sem índice dinâmico
  // em array local (driver Mali não precisa suportar isso).
  uint32_t load_stack(const std::array<uint32_t, 4>& vars, uint32_t idx) {
    uint32_t result = iconst(0);
    for (uint32_t i = 0; i < 4; ++i) {
      const uint32_t eq = icmp(OpIEqual, idx, iconst(int32_t(i)));
      result = select_int(eq, load_int(vars[i]), result);
    }
    return result;
  }
  void store_stack(const std::array<uint32_t, 4>& vars, uint32_t idx,
                   uint32_t value) {
    for (uint32_t i = 0; i < 4; ++i) {
      const uint32_t eq = icmp(OpIEqual, idx, iconst(int32_t(i)));
      store(vars[i], select_int(eq, value, load_int(vars[i])));
    }
  }
  // a0 = (int)clamp(floor(x [+ 0.5]), -256, 255)  (maxa/maxas/maxasf)
  void write_a0(uint32_t x, bool round_half) {
    uint32_t v = x;
    if (round_half) v = binop(OpFAdd, t_float, v, fconst(0.5f));
    v = glsl1(GlslFloor, t_float, v);
    v = glsl3(GlslFClamp, t_float, v, fconst(-256.0f), fconst(255.0f));
    const uint32_t id = b.id();
    b.emit(OpConvertFToS, {t_int, id, v});
    store(a0_var, id);
  }

  // Executa `body` condicionalmente ao predicado (se predicated).
  template <typename F>
  bool predicated(bool is_pred, bool condition, F&& body) {
    if (!is_pred) return body();
    uint32_t pred = load(t_ptr_fn_bool, pred_var, t_bool);
    if (!condition) {
      const uint32_t id = b.id();
      b.emit(OpLogicalNot, {t_bool, id, pred});
      pred = id;
    }
    const uint32_t then_label = b.new_block();
    const uint32_t merge_label = b.new_block();
    b.emit(OpSelectionMerge, {merge_label, 0});
    b.emit(OpBranchConditional, {pred, then_label, merge_label});
    b.blocks[b.current].terminated = true;
    b.switch_to(then_label);
    if (!body()) return false;
    if (!b.blocks[b.current].terminated) {
      b.emit(OpBranch, {merge_label});
      b.blocks[b.current].terminated = true;
    }
    b.switch_to(merge_label);
    return true;
  }
  // kill condicional (PS)
  void kill_if(uint32_t cond_bool) {
    const uint32_t then_label = b.new_block();
    const uint32_t merge_label = b.new_block();
    b.emit(OpSelectionMerge, {merge_label, 0});
    b.emit(OpBranchConditional, {cond_bool, then_label, merge_label});
    b.blocks[b.current].terminated = true;
    b.switch_to(then_label);
    b.emit(OpKill, {});
    b.blocks[b.current].terminated = true;
    b.switch_to(merge_label);
  }

  uint32_t load_operand(bool is_temp, uint32_t reg_field, bool negate,
                        bool abs_constants, uint32_t swizzle, bool& ok,
                        bool const_addressed = false,
                        bool const_use_a0 = false) {
    uint32_t value;
    if (is_temp) {
      if (reg_field & 0x40) {  // r[base+aL] (temp só endereça por aL)
        value = load_temp_dynamic(temp_index(reg_field & 0x3F, false));
      } else {
        value = load_vec4(temp_vars[reg_field & 0x3F]);
      }
      if (reg_field & 0x80) value = glsl1(GlslFAbs, t_vec4, value);
    } else if (const_addressed) {  // c[base+aL] ou c[base+a0]
      value = load_const_dynamic(reg_field, const_use_a0);
      if (abs_constants) value = glsl1(GlslFAbs, t_vec4, value);
    } else {
      if (reg_field >= 256) {
        fail("ALU: constante c" + std::to_string(reg_field) + " fora de range");
        ok = false;
        return 0;
      }
      const uint32_t ptr = b.id();
      b.emit(OpAccessChain, {t_ptr_uniform_vec4, ptr, ubo_var, iconst(0),
                             iconst(int32_t(const_bank_base() + reg_field))});
      value = load(t_ptr_uniform_vec4, ptr, t_vec4);
      if (abs_constants) value = glsl1(GlslFAbs, t_vec4, value);
    }
    // swizzle relativo: comp_i = ((swiz >> 2i) + i) & 3
    uint32_t comps[4];
    bool identity = true;
    for (uint32_t i = 0; i < 4; ++i) {
      comps[i] = (((swizzle >> (2 * i)) & 3) + i) & 3;
      if (comps[i] != i) identity = false;
    }
    if (!identity) {
      const uint32_t id = b.id();
      b.emit(OpVectorShuffle,
             {t_vec4, id, value, value, comps[0], comps[1], comps[2], comps[3]});
      value = id;
    }
    if (negate) {
      const uint32_t id = b.id();
      b.emit(OpFNegate, {t_vec4, id, value});
      value = id;
    }
    return value;
  }

  bool setup_types_and_globals(const std::set<uint32_t>& vs_input_locations,
                               const std::set<uint32_t>& ps_input_locations,
                               const std::set<uint32_t>& output_exports,
                               const std::set<uint32_t>& texture_indices,
                               uint32_t ssbo_count) {
    Builder::put(b.caps, OpCapability, {1});  // Shader
    b.glsl_ext = b.id();
    {
      std::vector<uint32_t> ops = {b.glsl_ext};
      const char* name = "GLSL.std.450";
      std::vector<uint32_t> packed;
      uint32_t cur = 0;
      int shift = 0;
      for (const char* p = name;; ++p) {
        cur |= uint32_t(uint8_t(*p)) << shift;
        shift += 8;
        if (shift == 32 || *p == 0) {
          packed.push_back(cur);
          cur = 0;
          shift = 0;
          if (*p == 0) break;
        }
      }
      ops.insert(ops.end(), packed.begin(), packed.end());
      Builder::putv(b.ext_import, OpExtInstImport, ops);
    }
    Builder::put(b.memory_model, OpMemoryModel, {0, 1});  // Logical GLSL450

    auto& tc = b.types_consts_globals;
    t_void = b.id(); Builder::put(tc, OpTypeVoid, {t_void});
    t_bool = b.id(); Builder::put(tc, OpTypeBool, {t_bool});
    t_float = b.id(); Builder::put(tc, OpTypeFloat, {t_float, 32});
    t_int = b.id(); Builder::put(tc, OpTypeInt, {t_int, 32, 1});
    t_uint = b.id(); Builder::put(tc, OpTypeInt, {t_uint, 32, 0});
    t_vec4 = b.id(); Builder::put(tc, OpTypeVector, {t_vec4, t_float, 4});
    t_bvec4 = b.id(); Builder::put(tc, OpTypeVector, {t_bvec4, t_bool, 4});
    t_ptr_fn_vec4 = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_fn_vec4, StorageFunction, t_vec4});
    t_ptr_fn_float = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_fn_float, StorageFunction, t_float});
    t_ptr_fn_bool = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_fn_bool, StorageFunction, t_bool});
    t_ptr_fn_int = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_fn_int, StorageFunction, t_int});
    t_ptr_in_vec4 = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_in_vec4, StorageInput, t_vec4});
    t_ptr_out_vec4 = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_out_vec4, StorageOutput, t_vec4});
    t_ptr_out_float = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_out_float, StorageOutput, t_float});
    t_ptr_uniform_vec4 = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_uniform_vec4, StorageUniform, t_vec4});
    t_ivec4 = b.id();
    Builder::put(tc, OpTypeVector, {t_ivec4, t_int, 4});
    t_ptr_uniform_ivec4 = b.id();
    Builder::put(tc, OpTypePointer,
                 {t_ptr_uniform_ivec4, StorageUniform, t_ivec4});
    // UBO: struct { vec4 c[512]; [ivec4 bool_loop[10];] } (VS 0..255, PS 256..511)
    // bool_loop só entra se o shader usa b#/i# (layout antigo intacto
    // p/ os demais): 40 int32 = [0..7] bool constants, [8..39] loop
    // constants. ivec4 porque array de escalar em UBO exige stride 16
    // nas regras de layout relaxado do Vulkan.
    const uint32_t len_id = b.id();
    Builder::put(tc, OpConstant, {t_uint, len_id, 512});
    const uint32_t t_array = b.id();
    Builder::put(tc, OpTypeArray, {t_array, t_vec4, len_id});
    Builder::put(b.decorations, OpDecorate, {t_array, DecorArrayStride, 16});
    t_ubo_struct = b.id();
    if (uses_bool_loop) {
      const uint32_t len10_id = b.id();
      Builder::put(tc, OpConstant, {t_uint, len10_id, 10});
      const uint32_t t_array40 = b.id();
      Builder::put(tc, OpTypeArray, {t_array40, t_ivec4, len10_id});
      Builder::put(b.decorations, OpDecorate, {t_array40, DecorArrayStride, 16});
      Builder::put(tc, OpTypeStruct, {t_ubo_struct, t_array, t_array40});
      Builder::put(b.decorations, OpMemberDecorate,
                   {t_ubo_struct, 1, DecorOffset, 8192});
    } else {
      Builder::put(tc, OpTypeStruct, {t_ubo_struct, t_array});
    }
    Builder::put(b.decorations, OpDecorate, {t_ubo_struct, DecorBlock});
    Builder::put(b.decorations, OpMemberDecorate, {t_ubo_struct, 0, DecorOffset, 0});
    t_ptr_uniform_struct = b.id();
    Builder::put(tc, OpTypePointer,
                 {t_ptr_uniform_struct, StorageUniform, t_ubo_struct});
    ubo_var = b.id();
    Builder::put(tc, OpVariable, {t_ptr_uniform_struct, ubo_var, StorageUniform});
    Builder::put(b.decorations, OpDecorate, {ubo_var, DecorDescriptorSet, 0});
    Builder::put(b.decorations, OpDecorate, {ubo_var, DecorBinding, 0});

    t_image = b.id();
    // Dim=1 (2D), Depth=0, Arrayed=0, MS=0, Sampled=1, Format=0 (Unknown)
    Builder::put(tc, OpTypeImage, {t_image, t_float, 1, 0, 0, 0, 1, 0});
    t_sampled_image = b.id();
    Builder::put(tc, OpTypeSampledImage, {t_sampled_image, t_image});
    t_ptr_uniform_constant_sampled = b.id();
    Builder::put(tc, OpTypePointer, {t_ptr_uniform_constant_sampled,
                                     StorageUniformConstant, t_sampled_image});

    bool_true = b.id(); Builder::put(tc, OpConstantTrue, {t_bool, bool_true});
    bool_false = b.id(); Builder::put(tc, OpConstantFalse, {t_bool, bool_false});
    const_vec4_zero = vec4_const(0, 0, 0, 0);
    const_vec4_one = vec4_const(1, 1, 1, 1);

    std::vector<uint32_t> interface;  // só Input/Output (SPIR-V 1.3)
    const auto& in_locs = stage == ShaderStage::kVertex ? vs_input_locations
                                                        : ps_input_locations;
    for (uint32_t loc : in_locs) {
      const uint32_t var = b.id();
      Builder::put(tc, OpVariable, {t_ptr_in_vec4, var, StorageInput});
      Builder::put(b.decorations, OpDecorate, {var, DecorLocation, loc});
      input_vars[loc] = var;
      interface.push_back(var);
    }
    for (uint32_t tf : texture_indices) {
      const uint32_t var = b.id();
      Builder::put(tc, OpVariable,
                   {t_ptr_uniform_constant_sampled, var, StorageUniformConstant});
      Builder::put(b.decorations, OpDecorate, {var, DecorDescriptorSet, 0});
      Builder::put(b.decorations, OpDecorate, {var, DecorBinding, 1 + tf});
      texture_vars[tf] = var;
    }
    if (stage == ShaderStage::kVertex) {
      // r0.x = gl_VertexIndex (indice guest, incl. vertexOffset).
      t_ptr_in_int = b.id();
      Builder::put(tc, OpTypePointer, {t_ptr_in_int, StorageInput, t_int});
      vertex_index_var = b.id();
      Builder::put(tc, OpVariable,
                   {t_ptr_in_int, vertex_index_var, StorageInput});
      Builder::put(b.decorations, OpDecorate,
                   {vertex_index_var, DecorBuiltIn, BuiltInVertexIndex});
      interface.push_back(vertex_index_var);
    }
    if (stage == ShaderStage::kPixel && options.ps_param_gen) {
      frag_coord_var = b.id();
      Builder::put(tc, OpVariable, {t_ptr_in_vec4, frag_coord_var, StorageInput});
      Builder::put(b.decorations, OpDecorate,
                   {frag_coord_var, DecorBuiltIn, BuiltInFragCoord});
      interface.push_back(frag_coord_var);
    }
    if (ssbo_count) {
      // struct { uint data[]; } readonly, binding 33+slot.
      const uint32_t t_runtime = b.id();
      Builder::put(tc, OpTypeRuntimeArray, {t_runtime, t_uint});
      Builder::put(b.decorations, OpDecorate,
                   {t_runtime, DecorArrayStride, 4});
      const uint32_t t_ssbo_struct = b.id();
      Builder::put(tc, OpTypeStruct, {t_ssbo_struct, t_runtime});
      Builder::put(b.decorations, OpDecorate, {t_ssbo_struct, DecorBlock});
      Builder::put(b.decorations, OpMemberDecorate,
                   {t_ssbo_struct, 0, DecorOffset, 0});
      Builder::put(b.decorations, OpMemberDecorate,
                   {t_ssbo_struct, 0, DecorNonWritable});
      const uint32_t t_ptr_ssbo_struct = b.id();
      Builder::put(tc, OpTypePointer,
                   {t_ptr_ssbo_struct, StorageStorageBuffer, t_ssbo_struct});
      t_ptr_ssbo_uint = b.id();
      Builder::put(tc, OpTypePointer,
                   {t_ptr_ssbo_uint, StorageStorageBuffer, t_uint});
      for (uint32_t slot = 0; slot < ssbo_count; ++slot) {
        const uint32_t var = b.id();
        Builder::put(tc, OpVariable,
                     {t_ptr_ssbo_struct, var, StorageStorageBuffer});
        Builder::put(b.decorations, OpDecorate, {var, DecorDescriptorSet, 0});
        Builder::put(b.decorations, OpDecorate,
                     {var, DecorBinding, kSsboFetchBindingBase + slot});
        ssbo_vars[slot] = var;
      }
    }
    for (uint32_t exp : output_exports) {
      const uint32_t var = b.id();
      if (stage == ShaderStage::kVertex && exp == 62) {
        Builder::put(tc, OpVariable, {t_ptr_out_vec4, var, StorageOutput});
        Builder::put(b.decorations, OpDecorate, {var, DecorBuiltIn, BuiltInPosition});
      } else if (stage == ShaderStage::kPixel && exp == 61) {
        Builder::put(tc, OpVariable, {t_ptr_out_float, var, StorageOutput});
        Builder::put(b.decorations, OpDecorate, {var, DecorBuiltIn, BuiltInFragDepth});
      } else {
        Builder::put(tc, OpVariable, {t_ptr_out_vec4, var, StorageOutput});
        Builder::put(b.decorations, OpDecorate, {var, DecorLocation, exp});
      }
      output_vars[exp] = var;
      interface.push_back(var);
    }

    const uint32_t main_fn = b.id();
    {
      std::vector<uint32_t> ops;
      ops.push_back(stage == ShaderStage::kVertex ? 0 : 4);  // Vertex/Fragment
      ops.push_back(main_fn);
      const char* name = "main";
      uint32_t cur = 0;
      int shift = 0;
      for (const char* p = name;; ++p) {
        cur |= uint32_t(uint8_t(*p)) << shift;
        shift += 8;
        if (shift == 32 || *p == 0) {
          ops.push_back(cur);
          cur = 0;
          shift = 0;
          if (*p == 0) break;
        }
      }
      ops.insert(ops.end(), interface.begin(), interface.end());
      Builder::putv(b.entry, OpEntryPoint, ops);
    }
    if (stage == ShaderStage::kPixel)
      Builder::put(b.exec_modes, OpExecutionMode, {main_fn, 7});  // OriginUpperLeft

    const uint32_t t_fn = b.id();
    Builder::put(tc, OpTypeFunction, {t_fn, t_void});
    Builder::put(b.fn_header, OpFunction, {t_void, main_fn, 0, t_fn});
    Builder::put(b.fn_footer, OpFunctionEnd, {});
    return true;
  }

  // ---------------------------------------------------------- fetch
  bool translate_fetch(const uint32_t* w) {
    const uint32_t opcode = bits(w[0], 0, 5);
    const bool is_pred = bits(w[1], 31, 1);
    const bool pred_cond = bits(w[2], 31, 1);
    return predicated(is_pred, pred_cond, [&]() -> bool {
      if (opcode == 0) return translate_vfetch(w);
      if (opcode == 1) return translate_tfetch(w);
      if (opcode == 18) return translate_get_gradients(w);
      return fail("fetch opcode " + std::to_string(opcode) +
                  " nao suportado (getCompTexLOD/weights/setGradients/...)");
    });
  }

  static bool ssbo_format_supported(uint32_t format) {
    switch (format) {
      case 6: case 7:     // 8_8_8_8, 2_10_10_10 (rodada25)
      case 16: case 17:   // 10_11_11 / 11_11_10 ufloat (rodada25)
      case 25: case 26:   // 16_16(_16_16) norm/int (rodada25)
      case 31: case 32:   // 16_16(_16_16)_FLOAT
      case 33: case 34: case 35:  // 32(_32(_32_32)) int
      case 36: case 37: case 57: case 38:  // 32.. FLOAT
        return true;
      default:
        return false;
    }
  }
  static bool same_fetch(const VertexAttributeFetch& a,
                         const VertexAttributeFetch& b) {
    return a.vf_index == b.vf_index && a.format == b.format &&
           a.stride_dwords == b.stride_dwords &&
           a.offset_dwords == b.offset_dwords &&
           a.exp_adjust == b.exp_adjust && a.is_signed == b.is_signed &&
           a.is_normalized == b.is_normalized;
  }

  // Decode SSBO: indice calculado (float no temp) -> dword clampado ->
  // float4 com a mesma semantica do decode CPU (state.cpp): componente
  // ausente = 0, w ausente = 1, exp_adjust escala o vec4 inteiro.
  // Clamp contra OpArrayLength: indice guest fora do buffer nao pode
  // virar OOB no host (robustBufferAccess nao e garantido no Mali).
  uint32_t emit_ssbo_decode(uint32_t slot, const VertexAttributeFetch& fetch,
                            uint32_t index_float) {
    const uint32_t var = ssbo_vars[slot];
    auto unary = [&](uint32_t op, uint32_t type, uint32_t a) {
      const uint32_t id = b.id();
      b.emit(op, {type, id, a});
      return id;
    };
    const uint32_t index = unary(OpConvertFToS, t_int, index_float);
    const uint32_t base = ibinop(
        OpIAdd,
        ibinop(OpIMul, index, iconst(int32_t(fetch.stride_dwords))),
        iconst(fetch.offset_dwords));
    const uint32_t len_id = b.id();
    b.emit(OpArrayLength, {t_uint, len_id, var, 0});
    const uint32_t max_off =
        ibinop(OpISub, unary(OpBitcast, t_int, len_id), iconst(1));
    auto load_dw = [&](int32_t i) {
      const uint32_t off = glsl3(GlslSClamp, t_int,
                                 ibinop(OpIAdd, base, iconst(i)),
                                 iconst(0), max_off);
      const uint32_t ptr = b.id();
      b.emit(OpAccessChain, {t_ptr_ssbo_uint, ptr, var, iconst(0), off});
      return load(t_ptr_ssbo_uint, ptr, t_uint);
    };
    uint32_t comps[4] = {fconst(0.0f), fconst(0.0f), fconst(0.0f),
                         fconst(1.0f)};
    const uint32_t fmt = fetch.format;
    if (fmt == 6 || fmt == 7 || fmt == 16 || fmt == 17 || fmt == 25 ||
        fmt == 26) {
      // Rodada25: formatos packed, mesma semantica do decode CPU
      // (state.cpp norm_u/ufloat). Dwords do SSBO ja endian-swapped.
      auto field = [&](uint32_t word, uint32_t shift, uint32_t bits_n) {
        uint32_t v = word;
        if (shift) v = ibinop(OpShiftRightLogical, v, iconst(int32_t(shift)));
        return ibinop(OpBitwiseAnd, v, iconst(int32_t((1u << bits_n) - 1)));
      };
      auto norm = [&](uint32_t v, uint32_t bits_n) {
        uint32_t iv = v;
        if (fetch.is_signed) {
          iv = ibinop(OpShiftLeftLogical, v, iconst(int32_t(32 - bits_n)));
          iv = ibinop(OpShiftRightArithmetic, iv,
                      iconst(int32_t(32 - bits_n)));
        }
        const uint32_t f = unary(OpConvertSToF, t_float, iv);
        if (!fetch.is_normalized) return f;
        const float inv = fetch.is_signed
            ? (bits_n == 8 ? 1.0f / 127.0f
               : bits_n == 10 ? 1.0f / 511.0f
               : bits_n == 11 ? 1.0f / 1023.0f
               : bits_n == 16 ? 1.0f / 32767.0f : 1.0f)
            : (bits_n == 8 ? 1.0f / 255.0f
               : bits_n == 10 ? 1.0f / 1023.0f
               : bits_n == 11 ? 1.0f / 2047.0f
               : bits_n == 16 ? 1.0f / 65535.0f
               : bits_n == 2 ? 1.0f / 3.0f : 1.0f);
        // signed+normalized nao passa aqui (norm2 trata com clamp).
        return binop(OpFMul, t_float, f, fconst(inv));
      };
      auto norm2 = [&](uint32_t v, uint32_t bits_n) {
        if (!fetch.is_signed || !fetch.is_normalized) return norm(v, bits_n);
        uint32_t iv = ibinop(OpShiftLeftLogical, v,
                             iconst(int32_t(32 - bits_n)));
        iv = ibinop(OpShiftRightArithmetic, iv, iconst(int32_t(32 - bits_n)));
        const uint32_t f = unary(OpConvertSToF, t_float, iv);
        const float inv = bits_n == 8 ? 1.0f / 127.0f
                          : bits_n == 10 ? 1.0f / 511.0f
                          : bits_n == 11 ? 1.0f / 1023.0f
                          : bits_n == 16 ? 1.0f / 32767.0f : 1.0f;
        const uint32_t scaled = binop(OpFMul, t_float, f, fconst(inv));
        const uint32_t cond = binop(OpFOrdLessThan, t_bool, scaled,
                                    fconst(-1.0f));
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, fconst(-1.0f), scaled});
        return id;
      };
      auto ufloat = [&](uint32_t v, uint32_t mant_bits) {
        const uint32_t exp_i = field(v, mant_bits, 5);
        const uint32_t frac_i = field(v, 0, mant_bits);
        const uint32_t exp_f = unary(OpConvertSToF, t_float, exp_i);
        const uint32_t frac_f = binop(
            OpFMul, t_float, unary(OpConvertSToF, t_float, frac_i),
            fconst(1.0f / float(1u << mant_bits)));
        const uint32_t normal = binop(
            OpFMul, t_float,
            binop(OpFAdd, t_float, fconst(1.0f), frac_f),
            glsl1(GlslExp2, t_float,
                  binop(OpFSub, t_float, exp_f, fconst(15.0f))));
        const uint32_t denorm = binop(
            OpFMul, t_float, frac_f,
            glsl1(GlslExp2, t_float, fconst(-14.0f)));
        const uint32_t is0 = icmp(OpIEqual, exp_i, iconst(0));
        const uint32_t id0 = b.id();
        b.emit(OpSelect, {t_float, id0, is0, denorm, normal});
        const uint32_t is31 = icmp(OpIEqual, exp_i, iconst(31));
        const uint32_t frac_nz = icmp(OpINotEqual, frac_i, iconst(0));
        const uint32_t id1 = b.id();
        b.emit(OpSelect, {t_float, id1, frac_nz,
                          fconst(std::numeric_limits<float>::quiet_NaN()),
                          fconst(std::numeric_limits<float>::infinity())});
        const uint32_t id2 = b.id();
        b.emit(OpSelect, {t_float, id2, is31, id1, id0});
        return id2;
      };
      const uint32_t w0 = unary(OpBitcast, t_int, load_dw(0));
      if (fmt == 6) {
        for (uint32_t i = 0; i < 4; ++i)
          comps[i] = norm2(field(w0, i * 8, 8), 8);
      } else if (fmt == 7) {
        comps[0] = norm2(field(w0, 0, 10), 10);
        comps[1] = norm2(field(w0, 10, 10), 10);
        comps[2] = norm2(field(w0, 20, 10), 10);
        comps[3] = norm2(field(w0, 30, 2), 2);
      } else if (fmt == 16 && fetch.is_normalized &&
                 !std::getenv("F1_NO_FMT16_NORM")) {
        // Rodada28: normal packed signed norm (ver state.cpp).
        comps[0] = norm2(field(w0, 0, 10), 10);
        comps[1] = norm2(field(w0, 10, 11), 11);
        comps[2] = norm2(field(w0, 21, 11), 11);
      } else if (fmt == 17 && fetch.is_normalized &&
                 !std::getenv("F1_NO_FMT16_NORM")) {
        comps[0] = norm2(field(w0, 0, 11), 11);
        comps[1] = norm2(field(w0, 11, 11), 11);
        comps[2] = norm2(field(w0, 22, 10), 10);
      } else if (fmt == 16) {
        comps[0] = ufloat(field(w0, 0, 10), 5);
        comps[1] = ufloat(field(w0, 10, 11), 6);
        comps[2] = ufloat(field(w0, 21, 11), 6);
      } else if (fmt == 17) {
        comps[0] = ufloat(field(w0, 0, 11), 6);
        comps[1] = ufloat(field(w0, 11, 11), 6);
        comps[2] = ufloat(field(w0, 22, 10), 5);
      } else {  // 25/26: 16_16(_16_16)
        comps[0] = norm2(field(w0, 0, 16), 16);
        comps[1] = norm2(field(w0, 16, 16), 16);
        if (fmt == 26) {
          const uint32_t w1 = unary(OpBitcast, t_int, load_dw(1));
          comps[2] = norm2(field(w1, 0, 16), 16);
          comps[3] = norm2(field(w1, 16, 16), 16);
        }
      }
    } else if (fmt == 31 || fmt == 32) {
      const uint32_t lo = glsl1(GlslUnpackHalf2x16, t_vec2_global, load_dw(0));
      comps[0] = extract(lo, 0);
      comps[1] = extract(lo, 1);
      if (fmt == 32) {
        const uint32_t hi =
            glsl1(GlslUnpackHalf2x16, t_vec2_global, load_dw(1));
        comps[2] = extract(hi, 0);
        comps[3] = extract(hi, 1);
      }
    } else {
      const uint32_t ncomp = (fmt == 33 || fmt == 36)   ? 1
                             : (fmt == 34 || fmt == 37) ? 2
                             : (fmt == 57)              ? 3
                                                        : 4;
      const bool is_int = fmt == 33 || fmt == 34 || fmt == 35;
      for (uint32_t i = 0; i < ncomp; ++i) {
        const uint32_t dw = load_dw(int32_t(i));
        comps[i] = is_int ? unary(OpConvertSToF, t_float,
                                  unary(OpBitcast, t_int, dw))
                          : unary(OpBitcast, t_float, dw);
      }
    }
    const uint32_t value = b.id();
    b.emit(OpCompositeConstruct,
           {t_vec4, value, comps[0], comps[1], comps[2], comps[3]});
    if (fetch.exp_adjust == 0) return value;
    const float scale = std::ldexp(1.0f, fetch.exp_adjust);
    return binop(OpFMul, t_vec4, value, splat(fconst(scale)));
  }

  bool translate_vfetch(const uint32_t* w) {
    if (stage != ShaderStage::kVertex)
      return fail("vfetch em pixel shader nao suportado");
    const uint32_t src_reg = bits(w[0], 5, 6);
    const bool src_rel = bits(w[0], 11, 1);
    const uint32_t dst_reg = bits(w[0], 12, 6);
    const bool dst_rel = bits(w[0], 18, 1);
    const uint32_t const_index = bits(w[0], 20, 5);
    const uint32_t const_sel = bits(w[0], 25, 2);
    const uint32_t src_swiz = bits(w[0], 30, 2);
    const uint32_t dst_swiz = bits(w[1], 0, 12);
    const bool is_signed = bits(w[1], 12, 1);
    const bool num_format_int = bits(w[1], 13, 1);
    const bool is_rounded = bits(w[1], 15, 1);
    const uint32_t format = bits(w[1], 16, 6);
    const int32_t exp_adjust = sign_extend(bits(w[1], 24, 6), 6);
    const bool is_mini = bits(w[1], 30, 1);
    const uint32_t stride = bits(w[2], 0, 8);
    const int32_t offset = sign_extend(bits(w[2], 8, 23), 23);
    (void)is_rounded;
    if (fetch_cursor >= fetch_is_ssbo.size())
      return fail("interno: vfetch fora da pre-analise");
    const bool computed = fetch_is_ssbo[fetch_cursor++] != 0;
    VertexAttributeFetch fetch;
    fetch.format = format;
    fetch.exp_adjust = exp_adjust;
    fetch.is_signed = is_signed;
    fetch.is_normalized = !num_format_int;
    fetch.offset_dwords = offset;
    fetch.dest_swizzle = dst_swiz;
    if (is_mini) {
      if (!have_prev_vfetch) return fail("vfetch_mini sem vfetch_full anterior");
      fetch.vf_index = prev_vfetch.vf_index;
      fetch.stride_dwords = prev_vfetch.stride_dwords;
    } else {
      if (const_sel >= 3) return fail("vfetch const_index_sel invalido");
      fetch.vf_index = const_index * 3 + const_sel;
      fetch.stride_dwords = stride;
      prev_vfetch = fetch;
      have_prev_vfetch = true;
    }
    if (!vertex_format_bytes(format))
      return fail("vfetch VertexFormat " + std::to_string(format) +
                  " nao suportado");
    if (!computed) {
      // Indice implicito: vertex input decodificado na CPU.
      uint32_t location = UINT32_MAX;
      for (const auto& use : out.vertex_fetches)
        if (same_fetch(use.fetch, fetch)) { location = use.location; break; }
      if (location == UINT32_MAX) {
        location = uint32_t(out.vertex_fetches.size());
        if (location >= 16) return fail("vfetch: mais de 16 atributos");
        out.vertex_fetches.push_back({fetch, location});
      }
      auto it = input_vars.find(location);
      if (it == input_vars.end()) return fail("interno: input location ausente");
      const uint32_t value = load(t_ptr_in_vec4, it->second, t_vec4);
      return store_fetch_result(dst_reg, dst_rel, dst_swiz, value);
    }
    // Indice calculado: SSBO.
    if (!ssbo_format_supported(format))
      return fail("vfetch com indice calculado src=r" +
                  std::to_string(src_reg) + " swiz=" +
                  std::to_string(src_swiz) +
                  " const=" + std::to_string(fetch.vf_index) +
                  " fmt=" + std::to_string(format) +
                  " stride=" + std::to_string(fetch.stride_dwords) +
                  " offset=" + std::to_string(offset) +
                  " fora dos formatos SSBO (31/32/33/34/35/36/37/38/57)");
    uint32_t slot = UINT32_MAX;
    for (size_t i = 0; i < out.ssbo_fetches.size(); ++i)
      if (same_fetch(out.ssbo_fetches[i].fetch, fetch)) {
        slot = uint32_t(i);
        break;
      }
    if (slot == UINT32_MAX) {
      slot = uint32_t(out.ssbo_fetches.size());
      if (slot >= 16) return fail("vfetch SSBO: mais de 16 buffers");
      out.ssbo_fetches.push_back(
          {fetch, kSsboFetchBindingBase + slot});
    }
    if (!ssbo_vars.count(slot))
      return fail("interno: SSBO slot ausente na pre-analise");
    const uint32_t src_vec =
        src_rel ? load_temp_dynamic(temp_index(src_reg, clause_addr_mode == 1))
                : load_vec4(temp_vars[src_reg]);
    const uint32_t index_float = extract(src_vec, src_swiz);
    const uint32_t value = emit_ssbo_decode(slot, fetch, index_float);
    return store_fetch_result(dst_reg, dst_rel, dst_swiz, value);
  }

  bool store_fetch_result(uint32_t dst_reg, bool dst_rel, uint32_t dst_swiz,
                          uint32_t value) {
    // dst_swiz: 3 bits/comp: 0..3 comp, 4=0, 5=1, 7=keep
    uint32_t mask = 0;
    uint32_t comps[4];
    for (uint32_t i = 0; i < 4; ++i) {
      const uint32_t s = (dst_swiz >> (3 * i)) & 7;
      if (s == 7) { comps[i] = i; continue; }
      if (s == 6) return fail("fetch dst_swizzle invalido (6)");
      mask |= 1u << i;
      comps[i] = s;
    }
    uint32_t result = value;
    bool need_shuffle = false;
    for (uint32_t i = 0; i < 4; ++i)
      if (comps[i] != i) need_shuffle = true;
    if (need_shuffle) {
      // componentes 4/5 viram shuffle de const 0/1 via construct manual
      uint32_t parts[4];
      for (uint32_t i = 0; i < 4; ++i) {
        if (comps[i] < 4) parts[i] = extract(value, comps[i]);
        else parts[i] = fconst(comps[i] == 4 ? 0.0f : 1.0f);
      }
      const uint32_t id = b.id();
      b.emit(OpCompositeConstruct, {t_vec4, id, parts[0], parts[1], parts[2], parts[3]});
      result = id;
    }
    if (dst_rel) {
      // modo do exec decide aL vs a0 p/ fetch (fetch não tem bit próprio)
      store_temp_dynamic(temp_index(dst_reg, clause_addr_mode == 1), result,
                         mask);
    } else {
      const uint32_t old = load_vec4(temp_vars[dst_reg]);
      store(temp_vars[dst_reg], merge_mask(old, result, mask));
      written_temps |= 1ull << dst_reg;
    }
    return true;
  }

  bool translate_tfetch(const uint32_t* w) {
    const uint32_t src_reg = bits(w[0], 5, 6);
    const bool src_rel = bits(w[0], 11, 1);
    const uint32_t dst_reg = bits(w[0], 12, 6);
    const bool dst_rel = bits(w[0], 18, 1);
    const uint32_t const_index = bits(w[0], 20, 5);
    const bool denorm = bits(w[0], 25, 1);
    const uint32_t src_swiz = bits(w[0], 26, 6);
    const uint32_t dst_swiz = bits(w[1], 0, 12);
    // Rodada12, evidência de ucode real: tfetch 2D do sprite D3D é
    // 10080001 1f1ff688 00004000 (textura 1024x256, coord r0.xy).
    // dimension fica em w2 bits14-15 (1=2D), offsets x/y/z em
    // bits0-4/5-9/10-13. O decode anterior (dimension bits16-17,
    // use_reg_lod w1 bit28, lod_bias w2 bits2-8) lia esse tfetch como
    // 1D + LOD explícito = coord.x, amostrando y=0.5 (faixa amarela/
    // verde no frame). Os bits altos de w1 (filtros use-const/lod)
    // não são decodificados: amostragem implícita no PS.
    const uint32_t dimension = bits(w[2], 14, 2);
    const int32_t off_x = sign_extend(bits(w[2], 0, 5), 5);
    const int32_t off_y = sign_extend(bits(w[2], 5, 5), 5);
    const int32_t off_z = sign_extend(bits(w[2], 10, 4), 4);
    (void)off_z;
    // dimension: 0=1D, 1=2D, 3=cube. 1D samples the bound 2D image
    // at y=0.5. Cube (rodada25): coord vem da instrucao cube
    // (T,S,2*ma,FaceID); textura sobe como atlas vertical de 6 faces
    // (decode_texture_mips_rgba8), uv=(S,(Face+T)/6).
    if (dimension == 2)
      return fail("tfetch dimensao 2 (3D) nao suportada");
    if (denorm) return fail("tfetch com coordenadas desnormalizadas nao suportado");
    if (off_x != 0 || off_y != 0)
      return fail("tfetch com offset de texel nao suportado");
    auto it = texture_vars.find(const_index);
    if (it == texture_vars.end()) return fail("interno: textura ausente");
    const uint32_t src =
        src_rel ? load_temp_dynamic(temp_index(src_reg, clause_addr_mode == 1))
                : load_vec4(temp_vars[src_reg]);
    // coords: componentes absolutas src_swiz (2 bits cada, x/y)
    const uint32_t cx = bits(src_swiz, 0, 2), cy = bits(src_swiz, 2, 2);
    uint32_t coord;
    if (dimension == 3) {
      const uint32_t cz = bits(src_swiz, 4, 2);
      (void)cz;
      const uint32_t cw = bits(src_swiz, 6, 2);
      const uint32_t t = extract(src, cx);     // cube dst.x = T
      const uint32_t s = extract(src, cy);     // cube dst.y = S
      const uint32_t face = extract(src, cw);  // cube dst.w = FaceID
      const uint32_t v = binop(
          OpFMul, t_float,
          binop(OpFAdd, t_float, face, t), fconst(1.0f / 6.0f));
      coord = make_vec2(s, v);
    } else {
      coord = dimension == 0
          ? make_vec2(extract(src, cx), fconst(0.5f))
          : make_vec2(extract(src, cx), extract(src, cy));
    }
    const uint32_t sampled = load(t_ptr_uniform_constant_sampled, it->second,
                                  t_sampled_image);
    const uint32_t result = b.id();
    if (stage == ShaderStage::kPixel) {
      b.emit(OpImageSampleImplicitLod, {t_vec4, result, sampled, coord});
    } else {
      b.emit(OpImageSampleExplicitLod,
             {t_vec4, result, sampled, coord, 0x2u, fconst(0.0f)});  // Lod
    }
    bool seen = false;
    for (const auto& u : out.texture_fetches)
      if (u.tf_index == const_index) seen = true;
    if (!seen) out.texture_fetches.push_back({const_index, 1 + const_index});
    return store_fetch_result(dst_reg, dst_rel, dst_swiz, result);
  }

  // getGradients (fetch opcode 18): derivadas de tela dos dois
  // componentes nomeados do src (src_swiz bits0-1 = a, bits2-3 = b,
  // mesmo campo de coordenadas do tfetch). Resultado na ordem do
  // hardware: (ddx a, ddy a, ddx b, ddy b) — XZ = ddx(src.xy),
  // YW = ddy(src.xy). NÃO é LOD nem amostragem: const_index (tf#),
  // filtros (w1 altos) e dimension/offsets (w2) não participam e
  // nenhuma textura é registrada p/ binding. VS não tem vizinhos:
  // resposta 0. PS predicado: OpDPdx/OpDPdy dentro do branch do
  // predicado — derivada em controle não-uniforme é indefinida no
  // Vulkan (o shader real do F1 não é predicado); mesmo risco de
  // qualquer derivada implícita de tfetch predicado.
  bool translate_get_gradients(const uint32_t* w) {
    const uint32_t src_reg = bits(w[0], 5, 6);
    const bool src_rel = bits(w[0], 11, 1);
    const uint32_t dst_reg = bits(w[0], 12, 6);
    const bool dst_rel = bits(w[0], 18, 1);
    const uint32_t src_swiz = bits(w[0], 26, 6);
    const uint32_t dst_swiz = bits(w[1], 0, 12);
    if (stage != ShaderStage::kPixel)
      return store_fetch_result(dst_reg, dst_rel, dst_swiz,
                                const_vec4_zero);
    const uint32_t src =
        src_rel ? load_temp_dynamic(temp_index(src_reg, clause_addr_mode == 1))
                : load_vec4(temp_vars[src_reg]);
    const uint32_t a = extract(src, bits(src_swiz, 0, 2));
    const uint32_t bcomp = extract(src, bits(src_swiz, 2, 2));
    auto deriv = [&](uint32_t op, uint32_t v) {
      const uint32_t id = b.id();
      b.emit(op, {t_float, id, v});
      return id;
    };
    const uint32_t result = b.id();
    b.emit(OpCompositeConstruct,
           {t_vec4, result, deriv(OpDPdx, a), deriv(OpDPdy, a),
            deriv(OpDPdx, bcomp), deriv(OpDPdy, bcomp)});
    return store_fetch_result(dst_reg, dst_rel, dst_swiz, result);
  }
  uint32_t t_vec2_global = 0;
  uint32_t make_vec2(uint32_t x, uint32_t y) {
    const uint32_t id = b.id();
    b.emit(OpCompositeConstruct, {t_vec2_global, id, x, y});
    return id;
  }

  // ---------------------------------------------------------- ALU
  bool translate_alu(const uint32_t* w) {
    const uint32_t vector_dest = bits(w[0], 0, 6);
    const bool vector_dest_rel = bits(w[0], 6, 1);
    const bool abs_constants = bits(w[0], 7, 1);
    const uint32_t scalar_dest = bits(w[0], 8, 6);
    const bool scalar_dest_rel = bits(w[0], 14, 1);
    const bool is_export = bits(w[0], 15, 1);
    const uint32_t vector_mask = bits(w[0], 16, 4);
    const uint32_t scalar_mask = bits(w[0], 20, 4);
    const bool vector_clamp = bits(w[0], 24, 1);
    const bool scalar_clamp = bits(w[0], 25, 1);
    const uint32_t scalar_opc = bits(w[0], 26, 6);
    const uint32_t src_swiz[3] = {bits(w[1], 16, 8), bits(w[1], 8, 8),
                                  bits(w[1], 0, 8)};
    const bool src_neg[3] = {bool(bits(w[1], 26, 1)), bool(bits(w[1], 25, 1)),
                             bool(bits(w[1], 24, 1))};
    const bool pred_cond = bits(w[1], 27, 1);
    const bool is_pred = bits(w[1], 28, 1);
    // bit29 escolhe o registrador de endereçamento da constante (a0 vs
    // aL); quem diz SE a constante é endereçada são const_0/1_rel_abs.
    const bool const_use_a0 = bits(w[1], 29, 1);
    const bool const_1_rel = bits(w[1], 30, 1);
    const bool const_0_rel = bits(w[1], 31, 1);
    const uint32_t src_reg[3] = {bits(w[2], 16, 8), bits(w[2], 8, 8),
                                 bits(w[2], 0, 8)};
    const uint32_t vector_opc = bits(w[2], 24, 5);
    const bool src_is_temp[3] = {bool(bits(w[2], 31, 1)), bool(bits(w[2], 30, 1)),
                                 bool(bits(w[2], 29, 1))};
    // src1 = índice 0 aqui (operandos 1..3 do encoding).
    // Constante endereçada: 1ª constante usa const_0_rel_abs, as demais
    // const_1_rel_abs (regra do encoding, src_const_is_addressed).
    const bool const_addressed[3] = {
        const_0_rel,
        src_is_temp[0] ? const_0_rel : const_1_rel,
        (src_is_temp[0] && src_is_temp[1]) ? const_0_rel : const_1_rel};
    return predicated(is_pred, pred_cond, [&]() -> bool {
      bool ok = true;
      uint32_t src[3];
      for (int i = 0; i < 3; ++i) {
        src[i] = load_operand(src_is_temp[i], src_reg[i], src_neg[i],
                              abs_constants, src_swiz[i], ok,
                              const_addressed[i], const_use_a0);
        if (!ok) return false;
      }
      // --- vetorial
      uint32_t vec_result = 0;
      const uint32_t vec_write_mask =
          is_export ? (vector_mask & ~scalar_mask) : vector_mask;
      bool vec_is_kill = false;
      // kill/maxa/setp_push têm efeito mesmo com mask 0.
      const bool vec_side_effect = (vector_opc >= 20 && vector_opc <= 27) ||
                                   vector_opc == 29;
      if (vector_mask != 0 || is_export || vec_side_effect) {
        if (!eval_vector(vector_opc, src, vec_result, vec_is_kill))
          return false;
        if (vector_clamp && vec_result)
          vec_result = glsl3(GlslFClamp, t_vec4, vec_result, const_vec4_zero,
                             const_vec4_one);
      }
      // --- escalar (usa operando 3: a = comp W-rel, b = comp X-rel)
      // Escalar sempre executa (ps/p0/a0/kill são efeito mesmo mask 0);
      // retain_prev (50) escreve ps no dest sem atualizar ps.
      uint32_t scalar_result = 0;  // float
      const uint32_t sca_write_mask =
          is_export ? (scalar_mask & ~vector_mask) : scalar_mask;
      {
        uint32_t a, bb;
        if (scalar_opc >= 42 && scalar_opc <= 47) {
          // mulsc/addsc/subsc (42-47; bit0 do opcode é bit0 do índice do
          // temp, não "c0/c1"): a = c[src3_reg] no componente W do
          // swizzle relativo, b = r[temp] no componente X, com
          // temp = (opc&1) | (src3_sel<<1) | (src3_swiz & 0x3C).
          // src3_sel/src3_swiz são repartidos p/ o índice: NÃO ler a/b
          // de src[2] (que segue a decodificação vetorial normal).
          // Negate (src3) e abs_constants valem p/ os dois operandos;
          // endereçamento da constante = regra do 3o operando.
          bool ok_c = true;
          const uint32_t const_vec = load_operand(
              false, src_reg[2], src_neg[2], abs_constants, 0, ok_c,
              const_addressed[2], const_use_a0);
          if (!ok_c) return false;
          a = extract(const_vec, ((src_swiz[2] >> 6) + 3) & 3);
          const uint32_t temp_reg = (scalar_opc & 1) |
                                    (src_is_temp[2] ? 2u : 0u) |
                                    (src_swiz[2] & 0x3Cu);
          bb = extract(load_vec4(temp_vars[temp_reg]), src_swiz[2] & 3);
          if (abs_constants) bb = glsl1(GlslFAbs, t_float, bb);
          if (src_neg[2]) {
            const uint32_t id = b.id();
            b.emit(OpFNegate, {t_float, id, bb});
            bb = id;
          }
        } else {
          // a/b a partir do src3 já com swizzle aplicado: a = .w, b = .x
          // (o swizzle relativo já colocou os componentes certos em w/x)
          a = extract(src[2], 3);
          bb = extract(src[2], 0);
        }
        if (!eval_scalar(scalar_opc, a, bb, scalar_result)) return false;
        if (scalar_clamp && scalar_result)
          scalar_result = glsl3(GlslFClamp, t_float, scalar_result,
                                fconst(0.0f), fconst(1.0f));
      }
      if (vec_is_kill) return true;  // kill já emitido; sem write
      // --- escrita
      if (is_export) {
        return write_export(vector_dest, vec_result, vec_write_mask,
                            scalar_result, sca_write_mask, vector_mask,
                            scalar_mask, scalar_dest_rel);
      }
      if (vec_write_mask && vec_result) {
        if (vector_dest_rel) {  // r[dest+aL]
          store_temp_dynamic(temp_index(vector_dest, false), vec_result,
                             vec_write_mask);
        } else {
          const uint32_t old = load_vec4(temp_vars[vector_dest]);
          store(temp_vars[vector_dest],
                merge_mask(old, vec_result, vec_write_mask));
          written_temps |= 1ull << vector_dest;
        }
      }
      if (sca_write_mask && scalar_result) {
        const uint32_t splat_v = splat(scalar_result);
        if (scalar_dest_rel) {  // r[dest+aL] (export usa este bit p/ const 0)
          store_temp_dynamic(temp_index(scalar_dest, false), splat_v,
                             sca_write_mask);
        } else {
          const uint32_t old = load_vec4(temp_vars[scalar_dest]);
          store(temp_vars[scalar_dest],
                merge_mask(old, splat_v, sca_write_mask));
          written_temps |= 1ull << scalar_dest;
        }
      }
      return true;
    });
  }

  bool write_export(uint32_t dest, uint32_t vec_result, uint32_t vec_mask,
                    uint32_t scalar_result, uint32_t sca_mask,
                    uint32_t raw_vec_mask, uint32_t raw_sca_mask,
                    bool scalar_dest_rel) {
    if (stage == ShaderStage::kVertex) {
      if (dest >= 16 && dest != 62)
        return fail("VS export o" + std::to_string(dest) +
                    " nao suportado (so o0..15/oPos)");
    } else {
      if (dest >= 4 && dest != 61)
        return fail("PS export o" + std::to_string(dest) +
                    " nao suportado (so oC0..3/oDepth)");
    }
    auto it = output_vars.find(dest);
    if (it == output_vars.end()) return fail("interno: export var ausente");
    const uint32_t const0_mask =
        scalar_dest_rel ? (0xFu & ~(raw_vec_mask | raw_sca_mask)) : 0;
    const uint32_t const1_mask = raw_vec_mask & raw_sca_mask;
    if (stage == ShaderStage::kPixel && dest == 61) {
      // oDepth.x
      uint32_t value = 0;
      if (vec_mask & 1) value = extract(vec_result, 0);
      else if (sca_mask & 1) value = scalar_result;
      else if (const1_mask & 1) value = fconst(1.0f);
      else if (const0_mask & 1) value = fconst(0.0f);
      else return true;
      store(it->second, value);
      out.writes_depth = true;
      return true;
    }
    uint32_t result = load(t_ptr_out_vec4, it->second, t_vec4);
    if (vec_mask && vec_result) result = merge_mask(result, vec_result, vec_mask);
    if (sca_mask && scalar_result)
      result = merge_mask(result, splat(scalar_result), sca_mask);
    if (const0_mask) result = merge_mask(result, const_vec4_zero, const0_mask);
    if (const1_mask) result = merge_mask(result, const_vec4_one, const1_mask);
    store(it->second, result);
    if (stage == ShaderStage::kVertex) {
      if (dest == 62) out.writes_position = true;
      else out.interpolator_mask |= 1u << dest;
    } else {
      out.color_export_mask |= 1u << dest;
    }
    return true;
  }

  bool eval_vector(uint32_t opc, uint32_t src[3], uint32_t& result,
                   bool& is_kill) {
    is_kill = false;
    auto cmp_select = [&](uint32_t cmp_op, uint32_t a, uint32_t c) {
      const uint32_t cond = binop(cmp_op, t_bvec4, a, c);
      const uint32_t id = b.id();
      b.emit(OpSelect, {t_vec4, id, cond, const_vec4_one, const_vec4_zero});
      return id;
    };
    switch (opc) {
      case 0: result = binop(OpFAdd, t_vec4, src[0], src[1]); return true;
      case 1: result = legacy_mul(src[0], src[1]); return true;
      case 2: {  // max: a>=b?a:b
        const uint32_t cond = binop(OpFOrdGreaterThanEqual, t_bvec4, src[0], src[1]);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_vec4, id, cond, src[0], src[1]});
        result = id;
        return true;
      }
      case 3: {  // min: a<b?a:b
        const uint32_t cond = binop(OpFOrdLessThan, t_bvec4, src[0], src[1]);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_vec4, id, cond, src[0], src[1]});
        result = id;
        return true;
      }
      case 4: result = cmp_select(OpFOrdEqual, src[0], src[1]); return true;
      case 5: result = cmp_select(OpFOrdGreaterThan, src[0], src[1]); return true;
      case 6: result = cmp_select(OpFOrdGreaterThanEqual, src[0], src[1]); return true;
      case 7: result = cmp_select(OpFUnordNotEqual, src[0], src[1]); return true;
      case 8: result = glsl1(GlslFract, t_vec4, src[0]); return true;
      case 9: result = glsl1(GlslTrunc, t_vec4, src[0]); return true;
      case 10: result = glsl1(GlslFloor, t_vec4, src[0]); return true;
      case 11: {  // mad (não-fused)
        const uint32_t prod = legacy_mul(src[0], src[1]);
        result = binop(OpFAdd, t_vec4, prod, src[2]);
        return true;
      }
      case 12: case 13: case 14: {  // cnd_*: src0 cmp 0 ? src1 : src2
        const uint32_t cmp = opc == 12 ? OpFOrdEqual
                             : opc == 13 ? OpFOrdGreaterThanEqual
                                         : OpFOrdGreaterThan;
        const uint32_t cond = binop(cmp, t_bvec4, src[0], const_vec4_zero);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_vec4, id, cond, src[1], src[2]});
        result = id;
        return true;
      }
      case 15: case 16: case 17: {  // dp4/dp3/dp2add
        const uint32_t n = opc == 15 ? 4 : opc == 16 ? 3 : 2;
        uint32_t acc = legacy_mul_scalar(extract(src[0], 0), extract(src[1], 0));
        for (uint32_t i = 1; i < n; ++i)
          acc = binop(OpFAdd, t_float, acc,
                      legacy_mul_scalar(extract(src[0], i), extract(src[1], i)));
        if (opc == 17) acc = binop(OpFAdd, t_float, acc, extract(src[2], 0));
        result = splat(acc);
        return true;
      }
      case 18: {  // cube: src0=Rn.zzxy, src1=Rn.yxzz (R600 ISA);
                  // dst=(T,S,2*MajorAxis,FaceID), face +x/-x/+y/-y/+z/-z
        const uint32_t dx = extract(src[0], 2), dy = extract(src[0], 3),
                       dz = extract(src[0], 0);
        const uint32_t ax = glsl1(GlslFAbs, t_float, dx);
        const uint32_t ay = glsl1(GlslFAbs, t_float, dy);
        const uint32_t az = glsl1(GlslFAbs, t_float, dz);
        auto fsel = [&](uint32_t cond, uint32_t a, uint32_t c) {
          const uint32_t id = b.id();
          b.emit(OpSelect, {t_float, id, cond, a, c});
          return id;
        };
        auto neg = [&](uint32_t v) {
          return binop(OpFSub, t_float, fconst(0.0f), v);
        };
        const uint32_t x_major = binop(
            OpLogicalAnd, t_bool,
            binop(OpFOrdGreaterThanEqual, t_bool, ax, ay),
            binop(OpFOrdGreaterThanEqual, t_bool, ax, az));
        const uint32_t y_major = binop(
            OpLogicalAnd, t_bool, logical_not(x_major),
            binop(OpFOrdGreaterThanEqual, t_bool, ay, az));
        const uint32_t x_pos =
            binop(OpFOrdGreaterThanEqual, t_bool, dx, fconst(0.0f));
        const uint32_t y_pos =
            binop(OpFOrdGreaterThanEqual, t_bool, dy, fconst(0.0f));
        const uint32_t z_pos =
            binop(OpFOrdGreaterThanEqual, t_bool, dz, fconst(0.0f));
        // sc/tc/ma/face por eixo maior (tabela D3D/GL)
        uint32_t sc = fsel(z_pos, dx, neg(dx));          // z: +x/-x
        sc = fsel(y_major, dx, sc);                      // y: +x
        sc = fsel(x_major, fsel(x_pos, neg(dz), dz), sc);
        uint32_t tc = neg(dy);                           // x/z: -y
        tc = fsel(y_major, fsel(y_pos, dz, neg(dz)), tc);
        uint32_t ma = az;
        ma = fsel(y_major, ay, ma);
        ma = fsel(x_major, ax, ma);
        uint32_t face = fsel(z_pos, fconst(4.0f), fconst(5.0f));
        face = fsel(y_major, fsel(y_pos, fconst(2.0f), fconst(3.0f)), face);
        face = fsel(x_major, fsel(x_pos, fconst(0.0f), fconst(1.0f)), face);
        const uint32_t ma_safe = fsel(
            binop(OpFOrdGreaterThan, t_bool, ma, fconst(0.0f)), ma,
            fconst(1.0f));
        auto coord = [&](uint32_t v) {
          const uint32_t q = binop(OpFDiv, t_float, v, ma_safe);
          return binop(OpFMul, t_float,
                       binop(OpFAdd, t_float, q, fconst(1.0f)),
                       fconst(0.5f));
        };
        const uint32_t parts[4] = {
            coord(tc), coord(sc),
            binop(OpFMul, t_float, ma, fconst(2.0f)), face};
        const uint32_t id = b.id();
        b.emit(OpCompositeConstruct,
               {t_vec4, id, parts[0], parts[1], parts[2], parts[3]});
        result = id;
        return true;
      }
      case 20: case 21: case 22: case 23: {  // setp_*_push
        // Contador de predicado (R600 PRED_SET*_PUSH): se
        // (src1 cmp 0 && src0 == 0) dst=0, p0=execute; senao
        // dst=src0+1, p0=skip. Resultado por componente; p0 do .w
        // (contador vive em .w no padrao do compilador).
        const uint32_t cmp = opc == 20 ? OpFOrdEqual
                             : opc == 21 ? OpFUnordNotEqual
                             : opc == 22 ? OpFOrdGreaterThan
                                         : OpFOrdGreaterThanEqual;
        const uint32_t cond4 = binop(cmp, t_bvec4, src[1],
                                     const_vec4_zero);
        const uint32_t zero4 = binop(OpFOrdEqual, t_bvec4, src[0],
                                     const_vec4_zero);
        const uint32_t both = binop(OpLogicalAnd, t_bvec4, cond4, zero4);
        const uint32_t inc = binop(OpFAdd, t_vec4, src[0],
                                   const_vec4_one);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_vec4, id, both, const_vec4_zero, inc});
        result = id;
        store(pred_var, extract_bool(both, 3));
        return true;
      }
      case 19: {  // max4
        uint32_t m = extract(src[0], 0);
        for (uint32_t i = 1; i < 4; ++i) {
          const uint32_t c = extract(src[0], i);
          const uint32_t cond = binop(OpFOrdGreaterThanEqual, t_bool, m, c);
          const uint32_t id = b.id();
          b.emit(OpSelect, {t_float, id, cond, m, c});
          m = id;
        }
        result = splat(m);
        return true;
      }
      case 24: case 25: case 26: case 27: {  // kill_*
        if (stage != ShaderStage::kPixel)
          return fail("kill vetorial fora de pixel shader");
        const uint32_t cmp = opc == 24 ? OpFOrdEqual
                             : opc == 25 ? OpFOrdGreaterThan
                             : opc == 26 ? OpFOrdGreaterThanEqual
                                         : OpFUnordNotEqual;
        const uint32_t cond4 = binop(cmp, t_bvec4, src[0], src[1]);
        uint32_t any = extract_bool(cond4, 0);
        for (uint32_t i = 1; i < 4; ++i)
          any = binop(OpLogicalOr, t_bool, any, extract_bool(cond4, i));
        kill_if(any);
        is_kill = true;
        result = const_vec4_zero;
        return true;
      }
      case 29: {  // maxa: max por componente + a0 de src0.w
        const uint32_t cond = binop(OpFOrdGreaterThanEqual, t_bvec4, src[0], src[1]);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_vec4, id, cond, src[0], src[1]});
        result = id;
        write_a0(extract(src[0], 3), true);
        return true;
      }
      case 28: {  // dst: (1, a.y*b.y, a.z, b.w)
        const uint32_t parts[4] = {
            fconst(1.0f),
            legacy_mul_scalar(extract(src[0], 1), extract(src[1], 1)),
            extract(src[0], 2), extract(src[1], 3)};
        const uint32_t id = b.id();
        b.emit(OpCompositeConstruct,
               {t_vec4, id, parts[0], parts[1], parts[2], parts[3]});
        result = id;
        return true;
      }
      default:
        return fail("ALU vetorial opcode " + std::to_string(opc) +
                    " nao suportado (cube/setp_push/...)");
    }
  }
  uint32_t extract_bool(uint32_t vec, uint32_t comp) {
    const uint32_t id = b.id();
    b.emit(OpCompositeExtract, {t_bool, id, vec, comp});
    return id;
  }

  bool eval_scalar(uint32_t opc, uint32_t a, uint32_t bb, uint32_t& result) {
    const uint32_t ps = load(t_ptr_fn_float, ps_var, t_float);
    const uint32_t zero = fconst(0.0f), one = fconst(1.0f);
    auto cmp01 = [&](uint32_t cmp_op, uint32_t x, uint32_t y) {
      const uint32_t cond = binop(cmp_op, t_bool, x, y);
      const uint32_t id = b.id();
      b.emit(OpSelect, {t_float, id, cond, one, zero});
      return id;
    };
    bool update_ps = true;
    switch (opc) {
      case 0: result = binop(OpFAdd, t_float, a, bb); break;
      case 1: result = binop(OpFAdd, t_float, a, ps); break;
      case 2: result = legacy_mul_scalar(a, bb); break;
      case 3: result = legacy_mul_scalar(a, ps); break;
      case 4: {  // muls_prev2 (emulação LIT): a*ps, ou -FLT_MAX se
                 // ps==-FLT_MAX, ps/b não-finitos ou b<=0
        const float flt_max = 3.4028235e38f;
        const uint32_t neg_max = fconst(-flt_max);
        auto finite = [&](uint32_t x) {
          return binop(OpFOrdLessThanEqual, t_bool,
                       glsl1(GlslFAbs, t_float, x), fconst(flt_max));
        };
        uint32_t bad = binop(OpFOrdEqual, t_bool, ps, neg_max);
        bad = binop(OpLogicalOr, t_bool, bad,
                    logical_not(finite(ps)));
        bad = binop(OpLogicalOr, t_bool, bad,
                    logical_not(finite(bb)));
        bad = binop(OpLogicalOr, t_bool, bad,
                    binop(OpFOrdLessThanEqual, t_bool, bb, zero));
        const uint32_t prod = legacy_mul_scalar(a, ps);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, bad, neg_max, prod});
        result = id;
        break;
      }
      case 5: {
        const uint32_t cond = binop(OpFOrdGreaterThanEqual, t_bool, a, bb);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, a, bb});
        result = id;
        break;
      }
      case 6: {
        const uint32_t cond = binop(OpFOrdLessThan, t_bool, a, bb);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, a, bb});
        result = id;
        break;
      }
      case 7: result = cmp01(OpFOrdEqual, a, zero); break;
      case 8: result = cmp01(OpFOrdGreaterThan, a, zero); break;
      case 9: result = cmp01(OpFOrdGreaterThanEqual, a, zero); break;
      case 10: result = cmp01(OpFUnordNotEqual, a, zero); break;
      case 11: result = glsl1(GlslFract, t_float, a); break;
      case 12: result = glsl1(GlslTrunc, t_float, a); break;
      case 13: result = glsl1(GlslFloor, t_float, a); break;
      case 14: result = glsl1(GlslExp2, t_float, a); break;
      case 15: case 16: {  // logc/log: clamp -FLT_MAX
        const uint32_t l = glsl1(GlslLog2, t_float, a);
        const uint32_t cond = binop(OpFOrdEqual, t_bool, a, one);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, zero, l});
        // FClamp (não FMax: glsl3 com FMax emitia OpExtInst inválido
        // de 3 operandos — spirv-val rejeitava todo PS com log,
        // incl. o do getGradients; resultado era sobrescrito):
        result = glsl3(GlslFClamp, t_float, id, fconst(-3.4028235e38f),
                       fconst(3.4028235e38f));
        break;
      }
      case 17: case 18: case 19: {  // rcp variants
        const uint32_t r = binop(OpFDiv, t_float, one, a);
        const uint32_t cond = binop(OpFOrdEqual, t_bool, a, one);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, one, r});
        if (opc == 17)
          result = glsl3(GlslFClamp, t_float, id, fconst(-3.4028235e38f),
                         fconst(3.4028235e38f));
        else if (opc == 18) {
          const uint32_t is_inf = binop(OpFOrdGreaterThan, t_bool,
              glsl1(GlslFAbs, t_float, id), fconst(3.4028235e38f));
          const uint32_t id2 = b.id();
          b.emit(OpSelect, {t_float, id2, is_inf, zero, id});
          result = id2;
        } else result = id;
        break;
      }
      case 20: case 21: case 22: {  // rsq variants
        const uint32_t s = glsl1(GlslSqrt, t_float, a);
        const uint32_t r = binop(OpFDiv, t_float, one, s);
        const uint32_t cond = binop(OpFOrdEqual, t_bool, a, one);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, one, r});
        if (opc == 20)
          result = glsl3(GlslFClamp, t_float, id, fconst(-3.4028235e38f),
                         fconst(3.4028235e38f));
        else if (opc == 21) {
          const uint32_t is_inf = binop(OpFOrdGreaterThan, t_bool,
              glsl1(GlslFAbs, t_float, id), fconst(3.4028235e38f));
          const uint32_t id2 = b.id();
          b.emit(OpSelect, {t_float, id2, is_inf, zero, id});
          result = id2;
        } else result = id;
        break;
      }
      case 23: case 24: {  // maxas/maxasf: max(a,b) + a0 de a
        const uint32_t cond = binop(OpFOrdGreaterThanEqual, t_bool, a, bb);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, a, bb});
        result = id;
        write_a0(a, opc == 23);
        break;
      }
      case 25: result = binop(OpFSub, t_float, a, bb); break;
      case 26: result = binop(OpFSub, t_float, a, ps); break;
      case 27: case 28: case 29: case 30: {  // setp_eq/ne/gt/ge
        const uint32_t cmp = opc == 27 ? OpFOrdEqual
                             : opc == 28 ? OpFUnordNotEqual
                             : opc == 29 ? OpFOrdGreaterThan
                                         : OpFOrdGreaterThanEqual;
        const uint32_t cond = binop(cmp, t_bool, a, zero);
        store(pred_var, cond);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, zero, one});
        result = id;
        break;
      }
      case 31: {  // setp_inv
        const uint32_t is_one = binop(OpFOrdEqual, t_bool, a, one);
        const uint32_t is_zero = binop(OpFOrdEqual, t_bool, a, zero);
        store(pred_var, is_one);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, is_one, zero, a});
        const uint32_t id2 = b.id();
        b.emit(OpSelect, {t_float, id2, is_zero, one, id});
        result = id2;
        break;
      }
      case 32: {  // setp_pop
        const uint32_t dec = binop(OpFSub, t_float, a, one);
        const uint32_t cond = binop(OpFOrdLessThanEqual, t_bool, dec, zero);
        store(pred_var, cond);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, zero, dec});
        result = id;
        break;
      }
      case 33:  // setp_clr
        store(pred_var, bool_false);
        result = fconst(3.4028235e38f);
        break;
      case 34: {  // setp_rstr
        const uint32_t cond = binop(OpFOrdEqual, t_bool, a, zero);
        store(pred_var, cond);
        const uint32_t id = b.id();
        b.emit(OpSelect, {t_float, id, cond, zero, a});
        result = id;
        break;
      }
      case 35: case 36: case 37: case 38: case 39: {  // kills_*
        if (stage != ShaderStage::kPixel)
          return fail("kills fora de pixel shader");
        const uint32_t cmp = opc == 35 ? OpFOrdEqual
                             : opc == 36 ? OpFOrdGreaterThan
                             : opc == 37 ? OpFOrdGreaterThanEqual
                             : opc == 38 ? OpFUnordNotEqual
                                         : OpFOrdEqual;
        const uint32_t ref = opc == 39 ? one : zero;
        kill_if(binop(cmp, t_bool, a, ref));
        result = a;
        break;
      }
      case 40: result = glsl1(GlslSqrt, t_float, a); break;
      // 42-47: a = constante, bb = temp (operandos montados em
      // translate_alu; ver encoding repartido lá). 46=subsc0, 47=subsc1
      // (o dígito é bit0 do índice do temp, não a constante).
      case 42: case 43: result = legacy_mul_scalar(a, bb); break;
      case 44: case 45: result = binop(OpFAdd, t_float, a, bb); break;
      case 46: case 47: result = binop(OpFSub, t_float, a, bb); break;
      case 48: result = glsl1(GlslSin, t_float, a); break;
      case 49: result = glsl1(GlslCos, t_float, a); break;
      case 50: result = ps; update_ps = false; break;  // retain_prev
      default:  // 41 e 51-63: inválidos no encoding
        return fail("ALU escalar opcode " + std::to_string(opc) +
                    " nao suportado (invalido)");
    }
    if (update_ps && result) store(ps_var, result);
    return true;
  }

  // ---------------------------------------------------------- CF
  struct CfInstr {
    uint32_t opcode;
    uint32_t dword0, dword1;  // dword1 = 16 bits baixos
  };
  static std::array<CfInstr, 2> unpack_cf(const uint32_t* d) {
    return {CfInstr{bits(d[1], 12, 4), d[0], d[1] & 0xFFFF},
            CfInstr{bits(d[2], 28, 4), (d[1] >> 16) | (d[2] << 16), d[2] >> 16}};
  }
  static bool is_exec_opcode(uint32_t op) {
    return (op >= 1 && op <= 6) || op == 13 || op == 14;
  }
  static bool is_end_opcode(uint32_t op) {
    return op == 2 || op == 4 || op == 6 || op == 14;
  }

  bool emit_exec_clause(const CfInstr& cf, uint32_t instr_count) {
    clause_addr_mode = bits(cf.dword1, 11, 1);  // 0=aL, 1=a0 (fetch)
    // Com branch, o full anterior ao mini em ordem CF pode não ter
    // executado: mini só vale com full na mesma clause.
    if (branching) have_prev_vfetch = false;
    const uint32_t addr = bits(cf.dword0, 0, 12);
    const uint32_t count = bits(cf.dword0, 12, 3);
    uint32_t sequence = bits(cf.dword0, 16, 12);
    for (uint32_t k = 0; k < count; ++k, sequence >>= 2) {
      if (addr + k >= instr_count) return fail("exec fora do ucode");
      const uint32_t* w = &ucode[(addr + k) * 3];
      const bool ok = (sequence & 1) ? translate_fetch(w) : translate_alu(w);
      if (!ok) return false;
    }
    return true;
  }
  bool check_alloc(const CfInstr& cf) {
    if (bits(cf.dword1, 9, 2) == 3)
      return fail("alloc export (memexport) nao suportado");
    return true;
  }
  // condição de cond_call/cond_jmp (dword0 bits 13/14, dword1 bool/cond)
  uint32_t call_jmp_condition(const CfInstr& cf) {
    if (bits(cf.dword0, 13, 1)) return bool_true;  // incondicional
    const bool condition = bits(cf.dword1, 10, 1);
    if (bits(cf.dword0, 14, 1)) return pred_condition(condition);
    return bool_const_condition(bits(cf.dword1, 2, 8), condition);
  }

  // Máquina de estados: bloco por instrução CF + dispatch por PC.
  bool emit_state_machine(const std::vector<CfInstr>& cf_list,
                          uint32_t instr_count) {
    const uint32_t n = uint32_t(cf_list.size());
    const uint32_t header = b.new_block();
    const uint32_t dispatch = b.new_block();
    std::vector<uint32_t> cf_blocks;
    for (uint32_t i = 0; i < n; ++i) cf_blocks.push_back(b.new_block());
    const uint32_t switch_merge_label = b.reserve_label();
    const uint32_t continue_label = b.reserve_label();
    const uint32_t exit_label = b.reserve_label();

    // entry (bloco atual) -> header
    store(pc_var, iconst(0));
    store(cf_step_var, iconst(0));
    b.emit(OpBranch, {header});
    b.blocks[b.current].terminated = true;

    // header: teto de passos + OpLoopMerge
    b.switch_to(header);
    const uint32_t step = ibinop(OpIAdd, load_int(cf_step_var), iconst(1));
    store(cf_step_var, step);
    const uint32_t over = icmp(OpSGreaterThan, step, iconst(1000000));
    b.emit(OpLoopMerge, {exit_label, continue_label, 0});
    b.emit(OpBranchConditional, {over, exit_label, dispatch});
    b.blocks[b.current].terminated = true;

    // dispatch por PC (PC fora da região = fim do shader); casos
    // convergem p/ switch_merge (dentro do loop) -> continue -> header.
    b.switch_to(dispatch);
    {
      const uint32_t pc = load_int(pc_var);
      b.emit(OpSelectionMerge, {switch_merge_label, 0});
      std::vector<uint32_t> ops = {pc, switch_merge_label};
      for (uint32_t i = 0; i < n; ++i) {
        ops.push_back(i);
        ops.push_back(cf_blocks[i]);
      }
      b.emitv(OpSwitch, ops);
      b.blocks[b.current].terminated = true;
    }

    for (uint32_t i = 0; i < n; ++i) {
      b.switch_to(cf_blocks[i]);
      if (!emit_cf_body(i, cf_list[i], n, switch_merge_label, instr_count))
        return false;
    }

    b.new_block_with_label(switch_merge_label);
    b.switch_to(switch_merge_label);
    // PC fora da região CF (incl. sentinela de fim) sai do loop.
    const uint32_t pc_now = load_int(pc_var);
    const uint32_t pc_out = binop(
        OpLogicalOr, t_bool, icmp(OpSLessThan, pc_now, iconst(0)),
        icmp(OpSGreaterThanEqual, pc_now, iconst(int32_t(n))));
    b.emit(OpBranchConditional, {pc_out, exit_label, continue_label});
    b.blocks[b.current].terminated = true;

    b.new_block_with_label(continue_label);
    b.switch_to(continue_label);
    b.emit(OpBranch, {header});
    b.blocks[b.current].terminated = true;

    b.new_block_with_label(exit_label);
    b.switch_to(exit_label);
    return true;  // chamador emite OpReturn aqui
  }

  bool emit_cf_body(uint32_t i, const CfInstr& cf, uint32_t n,
                    uint32_t merge_label, uint32_t instr_count) {
    auto finish = [&](uint32_t next_pc) {
      store(pc_var, next_pc);
      b.emit(OpBranch, {merge_label});
      b.blocks[b.current].terminated = true;
    };
    const uint32_t next = i + 1;
    switch (cf.opcode) {
      case 0:   // cnop
      case 15:  // mark_vs_fetch_done
        finish(iconst(int32_t(next)));
        return true;
      case 12:  // alloc
        if (!check_alloc(cf)) return false;
        finish(iconst(int32_t(next)));
        return true;
      case 1: case 2: case 3: case 4: case 5: case 6: case 13: case 14: {
        const bool is_end = is_end_opcode(cf.opcode);
        uint32_t cond = 0;
        if (cf.opcode == 3 || cf.opcode == 4 || cf.opcode == 13 ||
            cf.opcode == 14) {
          cond = bool_const_condition(bits(cf.dword1, 2, 8),
                                      bits(cf.dword1, 10, 1));
        } else if (cf.opcode == 5 || cf.opcode == 6) {
          cond = pred_condition(bits(cf.dword1, 10, 1));
        }
        if (!cond) {
          if (!emit_exec_clause(cf, instr_count)) return false;
          finish(iconst(int32_t(is_end ? n : next)));
          return true;
        }
        const uint32_t then_label = b.new_block();
        const uint32_t merge_label = b.new_block();
        b.emit(OpSelectionMerge, {merge_label, 0});
        b.emit(OpBranchConditional, {cond, then_label, merge_label});
        b.blocks[b.current].terminated = true;
        b.switch_to(then_label);
        if (!emit_exec_clause(cf, instr_count)) return false;
        if (!b.blocks[b.current].terminated) {
          b.emit(OpBranch, {merge_label});
          b.blocks[b.current].terminated = true;
        }
        b.switch_to(merge_label);
        // *_end só termina se a condição foi atendida.
        finish(is_end ? select_int(cond, iconst(int32_t(n)),
                                   iconst(int32_t(next)))
                      : iconst(int32_t(next)));
        return true;
      }
      case 7: {  // loop_start i#, skip
        const uint32_t skip = bits(cf.dword0, 0, 13);
        const bool repeat = bits(cf.dword0, 13, 1);
        const uint32_t loop_id = bits(cf.dword0, 16, 5);
        const uint32_t word = load_bool_loop_word(8 + loop_id);
        const uint32_t count = ibinop(OpBitwiseAnd, word, iconst(0xFF));
        const uint32_t start = ibinop(
            OpBitwiseAnd, ibinop(OpShiftRightLogical, word, iconst(8)),
            iconst(0xFF));
        const uint32_t step = ibinop(
            OpShiftRightArithmetic, ibinop(OpShiftLeftLogical, word, iconst(8)),
            iconst(24));
        const uint32_t depth = load_int(loop_depth_var);
        const uint32_t can = binop(
            OpLogicalAnd, t_bool, icmp(OpSLessThan, depth, iconst(4)),
            icmp(OpINotEqual, count, iconst(0)));
        const uint32_t then_label = b.new_block();
        const uint32_t merge_label = b.new_block();
        b.emit(OpSelectionMerge, {merge_label, 0});
        b.emit(OpBranchConditional, {can, then_label, merge_label});
        b.blocks[b.current].terminated = true;
        b.switch_to(then_label);
        store_stack(loop_count_vars, depth, count);
        store_stack(loop_iter_vars, depth, iconst(0));
        store_stack(loop_step_vars, depth, step);
        store_stack(loop_saved_aL_vars, depth, load_int(aL_var));
        store_stack(loop_repeat_vars, depth, iconst(repeat ? 1 : 0));
        store(loop_depth_var, ibinop(OpIAdd, depth, iconst(1)));
        if (!repeat) store(aL_var, start);  // repeat reusa aL atual
        b.emit(OpBranch, {merge_label});
        b.blocks[b.current].terminated = true;
        b.switch_to(merge_label);
        finish(select_int(can, iconst(int32_t(next)),
                          iconst(int32_t(skip))));
        return true;
      }
      case 8: {  // loop_end body [, (p0) break]
        const uint32_t body = bits(cf.dword0, 0, 13);
        const bool pred_break = bits(cf.dword0, 21, 1);
        const uint32_t depth = load_int(loop_depth_var);
        const uint32_t active = icmp(OpSGreaterThan, depth, iconst(0));
        const uint32_t frame = ibinop(OpISub, depth, iconst(1));
        const uint32_t iter =
            ibinop(OpIAdd, load_stack(loop_iter_vars, frame), iconst(1));
        const uint32_t count = load_stack(loop_count_vars, frame);
        const uint32_t step = load_stack(loop_step_vars, frame);
        const uint32_t saved = load_stack(loop_saved_aL_vars, frame);
        const uint32_t repeat = load_stack(loop_repeat_vars, frame);
        // Incremento de aL antes dos checks de count/break (spec).
        const uint32_t aL_cur = load_int(aL_var);
        store(aL_var, select_int(active, ibinop(OpIAdd, aL_cur, step),
                                 aL_cur));
        store_stack(loop_iter_vars, frame, iter);
        const uint32_t break_cond =
            pred_break ? pred_condition(bits(cf.dword1, 10, 1)) : bool_false;
        uint32_t cont = binop(OpLogicalAnd, t_bool, active,
                              icmp(OpSLessThan, iter, count));
        cont = binop(OpLogicalAnd, t_bool, cont, logical_not(break_cond));
        const uint32_t exit_loop =
            binop(OpLogicalAnd, t_bool, active, logical_not(cont));
        store(loop_depth_var,
              select_int(exit_loop, frame, depth));
        const uint32_t restore = binop(
            OpLogicalAnd, t_bool, exit_loop,
            icmp(OpIEqual, repeat, iconst(0)));
        store(aL_var, select_int(restore, saved, load_int(aL_var)));
        finish(select_int(cont, iconst(int32_t(body)),
                          iconst(int32_t(next))));
        return true;
      }
      case 9: {  // cond_call
        const uint32_t target = bits(cf.dword0, 0, 13);
        const uint32_t cond = call_jmp_condition(cf);
        const uint32_t sp = load_int(call_sp_var);
        const uint32_t can = binop(OpLogicalAnd, t_bool, cond,
                                   icmp(OpSLessThan, sp, iconst(4)));
        // Slot acima do topo: escrever mesmo sem chamar é inofensivo.
        store_stack(call_stack_vars, sp, iconst(int32_t(next)));
        store(call_sp_var,
              select_int(can, ibinop(OpIAdd, sp, iconst(1)), sp));
        finish(select_int(can, iconst(int32_t(target)),
                          iconst(int32_t(next))));
        return true;
      }
      case 10: {  // return (sem call = nop)
        const uint32_t sp = load_int(call_sp_var);
        const uint32_t active = icmp(OpSGreaterThan, sp, iconst(0));
        const uint32_t frame = ibinop(OpISub, sp, iconst(1));
        const uint32_t ret = load_stack(call_stack_vars, frame);
        store(call_sp_var, select_int(active, frame, sp));
        finish(select_int(active, ret, iconst(int32_t(next))));
        return true;
      }
      case 11: {  // cond_jmp
        const uint32_t target = bits(cf.dword0, 0, 13);
        const uint32_t cond = call_jmp_condition(cf);
        finish(select_int(cond, iconst(int32_t(target)),
                          iconst(int32_t(next))));
        return true;
      }
      default:
        return fail("CF opcode " + std::to_string(cf.opcode) +
                    " nao suportado");
    }
  }

  bool run() {
    out.stage = stage;
    if (ucode.empty() || ucode.size() % 3 != 0)
      return fail("ucode vazio ou nao multiplo de 3 dwords");
    uint64_t hash = 1469598103934665603ull;
    for (uint32_t w : ucode) { hash ^= w; hash *= 1099511628211ull; }
    if (options.screen_space_xy) {
      // Variante de módulo: mesma ucode, SPIR-V diferente (cache!).
      for (float f : {options.xy_scale[0], options.xy_scale[1],
                      options.xy_offset[0], options.xy_offset[1]}) {
        uint32_t bitsv; std::memcpy(&bitsv, &f, 4);
        hash ^= bitsv; hash *= 1099511628211ull;
      }
      hash ^= 0x53534352ull;  // 'SSCR'
    }
    if (options.screen_space_w0) hash ^= 0x5730464dull;  // 'W0FM'
    // Rodada25: variantes PS na chave do cache de modulos.
    hash ^= options.ps_zero_interpolators * 1099511628211ull;
    if (options.ps_param_gen) hash ^= 0x5047454Eull;  // 'PGEN'
    if (options.ps_force_magenta) hash ^= 0x4D414745ull;
    if (options.ps_force_white) hash ^= 0x57484954ull;
    if (options.ps_force_interp >= 0)
      hash ^= 0x494E5450ull + uint64_t(options.ps_force_interp);
    {
      uint32_t bitsv;
      std::memcpy(&bitsv, &options.ps_color_scale, 4);
      hash ^= uint64_t(bitsv) * 1099511628211ull;
    }
    out.ucode_hash = hash;

    const uint32_t instr_count = uint32_t(ucode.size() / 3);
    // Limite da região CF: menor address de exec (método freedreno/Xenia).
    uint32_t cf_bound = instr_count;
    for (uint32_t i = 0; i < cf_bound; ++i) {
      for (const auto& cf : unpack_cf(&ucode[i * 3])) {
        if (is_exec_opcode(cf.opcode)) {
          cf_bound = std::min(cf_bound, bits(cf.dword0, 0, 12));
        }
      }
    }
    if (cf_bound == 0 || cf_bound > instr_count)
      return fail("ucode sem exec valido (regiao CF vazia)");

    std::vector<CfInstr> cf_list;
    for (uint32_t i = 0; i < cf_bound; ++i)
      for (const auto& cf : unpack_cf(&ucode[i * 3])) cf_list.push_back(cf);
    const uint32_t cf_count = uint32_t(cf_list.size());

    bool any_exec = false;
    for (const auto& cf : cf_list) {
      const uint32_t op = cf.opcode;
      if (is_exec_opcode(op)) any_exec = true;
      if (is_end_opcode(op)) ended = true;
      if (op >= 3 && op <= 11) branching = true;
      if (op == 13 || op == 14) branching = true;
      if (op == 3 || op == 4 || op == 13 || op == 14 || op == 7 || op == 8)
        uses_bool_loop = true;
      if ((op == 9 || op == 11) && !bits(cf.dword0, 13, 1) &&
          !bits(cf.dword0, 14, 1))
        uses_bool_loop = true;  // cond por bool const
      // Alvos CF validados já na tradução (nunca PC inválido silencioso;
      // skip/jmp p/ cf_count = sair do shader, permitido).
      const uint32_t target = bits(cf.dword0, 0, 13);
      if (op == 7 && target > cf_count)
        return fail("loop_start skip addr " + std::to_string(target) +
                    " fora da regiao CF");
      if (op == 8 && target >= cf_count)
        return fail("loop_end body addr " + std::to_string(target) +
                    " fora da regiao CF");
      if (op == 9 && target >= cf_count)
        return fail("cond_call target " + std::to_string(target) +
                    " fora da regiao CF");
      if (op == 11 && target > cf_count)
        return fail("cond_jmp target " + std::to_string(target) +
                    " fora da regiao CF");
    }
    if (!any_exec) return fail("ucode sem exec valido (regiao CF vazia)");
    out.uses_bool_loop_constants = uses_bool_loop;

    // Pré-análise: locations de input, exports, texturas (p/ declarar antes).
    // Varre TODAS as exec clauses da região CF (incl. subrotinas/loops);
    // a tradução real valida tudo de novo.
    std::set<uint32_t> vs_inputs, ps_inputs, exports, textures;
    uint32_t vfetch_locations = 0;
    uint32_t ssbo_count = 0;
    std::vector<VertexAttributeFetch> seen_attrs, seen_ssbo;
    VertexAttributeFetch prev{};
    bool have_prev = false;
    uint64_t ps_read_temps = 0, ps_written = 0;
    // vfetch calculado (rodada16): classificacao por fetch na ordem CF.
    // Calculado = src relativo, src != r0.x, ou r0 ja escrito pelo guest
    // antes do fetch (instancing div/mod). Com branching, escrita em r0
    // em qualquer ponto pode preceder o fetch em execucao (loop/call),
    // entao qualquer escrita em r0 torna todo fetch r0 calculado.
    struct PreFetch {
      VertexAttributeFetch fetch;
      bool computed_src = false;     // src_rel / src_reg!=0 / swiz!=0
      bool r0_written_before = false;
    };
    std::vector<PreFetch> pre_fetches;
    uint64_t written_pre = 0;
    bool writes_r0_anywhere = false;
    auto note_write = [&](uint32_t reg, bool relative) {
      if (relative) {
        // Ordem linear: fetch depois de dest relativo pode ler r0
        // escrito -> calculado. Mas nao marca writes_r0_anywhere:
        // converter todo fetch r0 de shader com branch + dest relativo
        // (padrao comum, ex. vfetch dst r[1+a0]) p/ SSBO quebraria
        // draws atuais sem evidencia de que o dest acerta r0.
        written_pre = ~0ull;
      } else {
        written_pre |= 1ull << reg;
        if (reg == 0) writes_r0_anywhere = true;
      }
    };
    for (const auto& cf : cf_list) {
      if (!is_exec_opcode(cf.opcode)) continue;
      if (branching) {  // mini só com full na mesma clause (ver tradução)
        have_prev = false;
        prev = VertexAttributeFetch{};
      }
      const uint32_t addr = bits(cf.dword0, 0, 12);
      const uint32_t count = bits(cf.dword0, 12, 3);
      uint32_t sequence = bits(cf.dword0, 16, 12);
      for (uint32_t k = 0; k < count; ++k, sequence >>= 2) {
        if (addr + k >= instr_count) return fail("exec fora do ucode");
        const uint32_t* w = &ucode[(addr + k) * 3];
        if (sequence & 1) {  // fetch
          const uint32_t fop = bits(w[0], 0, 5);
          if (fop == 0 && stage == ShaderStage::kVertex) {
            VertexAttributeFetch f;
            f.format = bits(w[1], 16, 6);
            f.exp_adjust = sign_extend(bits(w[1], 24, 6), 6);
            f.is_signed = bits(w[1], 12, 1);
            f.is_normalized = !bits(w[1], 13, 1);
            f.offset_dwords = sign_extend(bits(w[2], 8, 23), 23);
            if (bits(w[1], 30, 1)) {  // mini
              f.vf_index = prev.vf_index;
              f.stride_dwords = prev.stride_dwords;
            } else {
              f.vf_index = bits(w[0], 20, 5) * 3 + bits(w[0], 25, 2);
              f.stride_dwords = bits(w[2], 0, 8);
              prev = f;
              have_prev = true;
            }
            (void)have_prev;
            PreFetch pf;
            pf.fetch = f;
            pf.computed_src = bits(w[0], 11, 1) || bits(w[0], 5, 6) != 0 ||
                              bits(w[0], 30, 2) != 0;
            pf.r0_written_before = (written_pre & 1ull) != 0;
            pre_fetches.push_back(pf);
            note_write(bits(w[0], 12, 6), bits(w[0], 18, 1));
            if (!bits(w[0], 18, 1))  // dst não-relativo
              ps_written |= 1ull << bits(w[0], 12, 6);
          } else if (fop == 1 || fop == 18) {
            // getGradients (18) lê src/dest como tfetch p/ interpolador
            // e escrita, mas não amostra: sem binding de textura.
            if (fop == 1) textures.insert(bits(w[0], 20, 5));
            if (stage == ShaderStage::kPixel) {
              if (bits(w[0], 11, 1)) {  // src relativo: pode ler r0..15
                ps_read_temps |= 0xFFFFull;
              } else {
                const uint32_t sr = bits(w[0], 5, 6);
                if (sr < 16 && (branching || !(ps_written & (1ull << sr))))
                  ps_read_temps |= 1ull << sr;
              }
            }
            note_write(bits(w[0], 12, 6), bits(w[0], 18, 1));
            if (!bits(w[0], 18, 1))
              ps_written |= 1ull << bits(w[0], 12, 6);
          }
        } else {  // ALU
          const bool is_export = bits(w[0], 15, 1);
          if (is_export) exports.insert(bits(w[0], 0, 6));
          if (!is_export) {
            if (bits(w[0], 16, 4))
              note_write(bits(w[0], 0, 6), bits(w[0], 6, 1));
            if (bits(w[0], 20, 4))
              note_write(bits(w[0], 8, 6), bits(w[0], 14, 1));
          }
          if (stage == ShaderStage::kPixel) {
            const bool src_temp[3] = {bool(bits(w[2], 31, 1)),
                                      bool(bits(w[2], 30, 1)),
                                      bool(bits(w[2], 29, 1))};
            const uint32_t src_reg[3] = {bits(w[2], 16, 8), bits(w[2], 8, 8),
                                         bits(w[2], 0, 8)};
            for (int s = 0; s < 3; ++s) {
              if (!src_temp[s]) continue;
              if (src_reg[s] & 0x40) {  // r[base+aL]: pode ler r0..15
                ps_read_temps |= 0xFFFFull;
              } else if ((src_reg[s] & 0x3F) < 16 &&
                         (branching ||
                          !(ps_written & (1ull << (src_reg[s] & 0x3F))))) {
                ps_read_temps |= 1ull << (src_reg[s] & 0x3F);
              }
            }
            if (!is_export) {
              if (bits(w[0], 16, 4) && !bits(w[0], 6, 1))
                ps_written |= 1ull << bits(w[0], 0, 6);
              if (bits(w[0], 20, 4) && !bits(w[0], 14, 1))
                ps_written |= 1ull << bits(w[0], 8, 6);
            }
          }
        }
      }
      // Linear: traducao para no exec_end; pre-analise idem (a fila de
      // classificacao tem que casar 1:1 com os fetches traduzidos).
      if (!branching && cf.opcode == 2) break;
    }
    for (const auto& pf : pre_fetches) {
      const bool computed =
          pf.computed_src || pf.r0_written_before ||
          (branching && writes_r0_anywhere);
      fetch_is_ssbo.push_back(computed ? 1 : 0);
      auto& seen = computed ? seen_ssbo : seen_attrs;
      bool dup = false;
      for (const auto& s : seen)
        if (same_fetch(s, pf.fetch)) dup = true;
      if (!dup) {
        seen.push_back(pf.fetch);
        if (computed)
          ++ssbo_count;
        else
          vs_inputs.insert(vfetch_locations++);
      }
    }
    if (stage == ShaderStage::kPixel) {
      for (uint32_t i = 0; i < 16; ++i)
        if (ps_read_temps & (1ull << i)) {
          out.interpolator_mask |= 1u << i;
          // Rodada25: interpolador sem export do VS le 0 (temp ja
          // inicializado 0); nao declara input Vulkan sem produtor.
          // param_gen: r0 e vPos, nao interpolador.
          if (!(options.ps_zero_interpolators & (1u << i)) &&
              !(options.ps_param_gen && i == 0))
            ps_inputs.insert(i);
        }
    }
    if (!setup_types_and_globals(vs_inputs, ps_inputs, exports, textures,
                                 ssbo_count))
      return false;
    // vec2 type (criado após globals mas antes da função — ainda na seção
    // de tipos, ordem lógica OK porque fn_header é montado depois).
    t_vec2_global = b.id();
    Builder::put(b.types_consts_globals, OpTypeVector,
                 {t_vec2_global, t_float, 2});

    // bloco inicial + variáveis de função
    const uint32_t entry_label = b.new_block();
    b.switch_to(entry_label);
    for (uint32_t i = 0; i < 64; ++i) {
      temp_vars[i] = b.id();
      b.emit(OpVariable, {t_ptr_fn_vec4, temp_vars[i], StorageFunction,
                          const_vec4_zero});
    }
    pred_var = b.id();
    b.emit(OpVariable, {t_ptr_fn_bool, pred_var, StorageFunction, bool_true});
    ps_var = b.id();
    b.emit(OpVariable, {t_ptr_fn_float, ps_var, StorageFunction, fconst(0.0f)});
    a0_var = b.id();
    b.emit(OpVariable, {t_ptr_fn_int, a0_var, StorageFunction, iconst(0)});
    aL_var = b.id();
    b.emit(OpVariable, {t_ptr_fn_int, aL_var, StorageFunction, iconst(0)});
    if (branching) {
      auto int_var = [&]() {
        const uint32_t v = b.id();
        b.emit(OpVariable, {t_ptr_fn_int, v, StorageFunction, iconst(0)});
        return v;
      };
      pc_var = int_var();
      call_sp_var = int_var();
      loop_depth_var = int_var();
      cf_step_var = int_var();
      for (uint32_t i = 0; i < 4; ++i) {
        call_stack_vars[i] = int_var();
        loop_count_vars[i] = int_var();
        loop_iter_vars[i] = int_var();
        loop_step_vars[i] = int_var();
        loop_saved_aL_vars[i] = int_var();
        loop_repeat_vars[i] = int_var();
      }
    }
    if (stage == ShaderStage::kPixel && options.ps_force_interp >= 0) {
      diag_interp_var = b.id();
      b.emit(OpVariable, {t_ptr_fn_vec4, diag_interp_var, StorageFunction,
                          const_vec4_zero});
    }
    // PS: r0..15 = interpoladores
    if (stage == ShaderStage::kPixel) {
      for (uint32_t loc : ps_inputs) {
        const uint32_t v = load(t_ptr_in_vec4, input_vars[loc], t_vec4);
        store(temp_vars[loc], v);
        written_temps |= 1ull << loc;
      }
      if (options.ps_param_gen) {
        // vPos: (x, y, 0, 1) em pixels (FragCoord.xy; z/w do
        // hardware sao point-sprite/1 — sem point sprite aqui).
        const uint32_t fc = load(t_ptr_in_vec4, frag_coord_var, t_vec4);
        const uint32_t r0 = b.id();
        b.emit(OpCompositeConstruct,
               {t_vec4, r0, extract(fc, 0), extract(fc, 1), fconst(0.0f),
                fconst(1.0f)});
        store(temp_vars[0], r0);
        written_temps |= 1ull;
      }
    }
    if (diag_interp_var)
      store(diag_interp_var,
            load_vec4(temp_vars[options.ps_force_interp]));
    // VS: r0.x = gl_VertexIndex (hardware); r0.yzw = 0. Sem isso o
    // instancing div/mod sobre r0 calculava a partir de 0. Nao marca
    // written_temps: escrita do guest em r0 e outra coisa (pre-scan).
    if (stage == ShaderStage::kVertex) {
      const uint32_t vi = load(t_ptr_in_int, vertex_index_var, t_int);
      const uint32_t vf = b.id();
      b.emit(OpConvertSToF, {t_float, vf, vi});
      const uint32_t r0 = b.id();
      b.emit(OpCompositeConstruct,
             {t_vec4, r0, vf, fconst(0.0f), fconst(0.0f), fconst(0.0f)});
      store(temp_vars[0], r0);
    }
    // exports inicializados (merge masked precisa de base definida)
    for (const auto& [exp, var] : output_vars) {
      if (stage == ShaderStage::kPixel && exp == 61)
        store(var, fconst(0.0f));
      else if (stage == ShaderStage::kVertex && exp == 62)
        store(var, vec4_const(0, 0, 0, 1));
      else
        store(var, const_vec4_zero);
    }

    if (branching) {
      if (!emit_state_machine(cf_list, instr_count)) return false;
    } else {
      // CF linear: emissão sequencial (SPIR-V idêntico ao de antes,
      // exceto variáveis a0/aL declaradas e não usadas).
      bool done = false;
      for (const auto& cf : cf_list) {
        if (done) break;
        switch (cf.opcode) {
          case 0: break;   // cnop
          case 15: break;  // mark_vs_fetch_done
          case 12:         // alloc
            if (!check_alloc(cf)) return false;
            break;
          case 1: case 2:  // exec / exec_end
            if (!emit_exec_clause(cf, instr_count)) return false;
            if (cf.opcode == 2) done = true;
            break;
          default:
            return fail("CF opcode " + std::to_string(cf.opcode) +
                        " inesperado em shader linear");
        }
      }
    }
    if (!ended)
      return fail("ucode sem exec_end");
    if (stage == ShaderStage::kVertex && !out.writes_position)
      return fail("VS sem export de posicao (oPos)");
    if (stage == ShaderStage::kPixel && out.color_export_mask == 0 &&
        !out.writes_depth)
      return fail("PS sem export de cor/profundidade");
    if (stage == ShaderStage::kVertex &&
        (options.screen_space_xy || options.screen_space_w0) &&
        out.writes_position) {
      // oPos.xy screen-space -> clip (ver ShaderTranslateOptions).
      // Sem screen_space_xy (video YUV: xy ja NDC, so w0_fmt), a base
      // e o proprio oPos e so o w e reconstruido abaixo.
      const uint32_t var = output_vars[62];
      const uint32_t pos = load(t_ptr_out_vec4, var, t_vec4);
      uint32_t clip = pos;
      if (options.screen_space_xy) {
        const uint32_t sub = binop(OpFSub, t_vec4, pos,
            vec4_const(options.xy_offset[0], options.xy_offset[1], 0, 0));
        clip = binop(OpFDiv, t_vec4, sub,
            vec4_const(options.xy_scale[0], options.xy_scale[1], 1, 1));
      }
      if (options.screen_space_w0) {
        // oPos.w = 1/w: gl_Position = (ndc_xy, z, 1) / w0.
        const uint32_t one = extract(vec4_const(1, 1, 1, 1), 0);
        const uint32_t inv_w0 = binop(OpFDiv, t_float, one, extract(pos, 3));
        const uint32_t scaled = binop(OpFMul, t_vec4, clip, splat(inv_w0));
        store(var, merge_mask(splat(inv_w0), scaled, 0x7));
      } else {
        store(var, merge_mask(pos, clip, 0x3));
      }
    }
    if (stage == ShaderStage::kPixel && options.ps_force_interp >= 0 &&
        options.ps_force_interp < 16 && output_vars.count(0)) {
      store(output_vars[0], load_vec4(diag_interp_var));
    }
    if (stage == ShaderStage::kPixel && options.ps_force_magenta &&
        output_vars.count(0)) {
      store(output_vars[0], vec4_const(1, 0, 1, 1));
    }
    if (stage == ShaderStage::kPixel && options.ps_force_white &&
        output_vars.count(0)) {
      const uint32_t v = load(t_ptr_out_vec4, output_vars[0], t_vec4);
      const uint32_t id = b.id();
      b.emit(OpCompositeConstruct,
             {t_vec4, id, fconst(1.0f), fconst(1.0f), fconst(1.0f),
              extract(v, 3)});
      store(output_vars[0], id);
    }
    if (stage == ShaderStage::kPixel && options.ps_color_scale != 1.0f) {
      for (const auto& [exp, var] : output_vars) {
        if (exp > 3) continue;  // oC0..3 (61=depth)
        const uint32_t v = load(t_ptr_out_vec4, var, t_vec4);
        store(var, binop(OpFMul, t_vec4, v,
                         vec4_const(options.ps_color_scale,
                                    options.ps_color_scale,
                                    options.ps_color_scale,
                                    options.ps_color_scale)));
      }
    }
    if (stage == ShaderStage::kPixel && options.ps_gamma_encode) {
      for (const auto& [exp, var] : output_vars) {
        if (exp > 3) continue;
        const uint32_t v = load(t_ptr_out_vec4, var, t_vec4);
        const uint32_t clamped = glsl3(
            GlslFClamp, t_vec4, v, vec4_const(0, 0, 0, 0),
            vec4_const(1, 1, 1, 1));
        const float gamma_exp = options.ps_gamma_inverse ? 2.2f
                                                         : 0.45454545f;
        const uint32_t enc = glsl2(
            GlslPow, t_vec4, clamped,
            vec4_const(gamma_exp, gamma_exp, gamma_exp, 1.0f));
        // Alpha nao encoda: restaura componente 3 original.
        store(var, merge_mask(v, enc, 0x7));
      }
    }
    b.emit(OpReturn, {});
    b.blocks[b.current].terminated = true;
    out.spirv = std::make_shared<const std::vector<uint32_t>>(b.assemble(0, {}));
    return true;
  }
};

}  // namespace

bool translate_shader(ShaderStage stage, std::span<const uint32_t> ucode_dwords,
                      TranslatedShader& out, std::string& error,
                      const ShaderTranslateOptions& options) {
  if (std::getenv("F1_DUMP_UCODE")) {
    uint64_t h = 1469598103934665603ull;
    for (uint32_t w : ucode_dwords) { h ^= w; h *= 1099511628211ull; }
    static std::set<uint64_t> seen;
    if (seen.insert(h ^ (uint64_t(stage) << 56)).second) {
      std::fprintf(stderr, "DUMP_UCODE stage=%s size_dwords=%zu hash=%016llx:",
                   stage == ShaderStage::kVertex ? "VS" : "PS",
                   ucode_dwords.size(), (unsigned long long)h);
      for (uint32_t w : ucode_dwords) std::fprintf(stderr, " %08x", w);
      std::fprintf(stderr, "\n");
    }
  }
  Translator t;
  t.stage = stage;
  t.options = options;
  t.ucode = ucode_dwords;
  if (!t.run()) {
    error = t.error;
    return false;
  }
  out = std::move(t.out);
  return true;
}

}  // namespace xenos_draw
