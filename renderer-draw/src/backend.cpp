// Backend PM4 do draw: trata SET_CONSTANT*/LOAD_ALU_CONSTANT/IM_LOAD*/
// DRAW_INDX/DRAW_INDX_2 sobre o register file do CommandProcessor existente
// (lido via callback) e entrega PreparedDraw ao sink (Vulkan ou teste).
#include "xenos_draw/xenos_draw.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <functional>
#include <mutex>
#include <set>
#include <unordered_set>
#include <unistd.h>
#include <unordered_map>

namespace xenos_draw {
namespace {
constexpr uint32_t kPhysicalMask = 0x1FFFFFFFu;
// Rodada 12: ms monotônico p/ ordenar DIAG_SHADER/LOAD_ALU_CONSTANT contra
// o watchpoint host (WATCH_SHADER ms=, mesmo relógio steady).
int64_t diag_now_ms() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

// Rodada44 frente A: corte nowrite antecipado p/ o prepare. O corte
// r43 no sink ja evitava o record do dummy p1 (aux 58% + FRONT
// ~128/swap, censo r43), mas o prepare ainda pagava translate
// (hash do ucode), snapshot de constantes, indice/atributo e
// textura por dummy. Aqui o draw p1 sem nenhuma escrita
// guest-visivel vira stub leve (vertex_count=0, marcador impossivel
// num prepare real com num_indices>=1) e o sink faz so a
// bookkeeping (latch/last_surf/guest_rect; clear/virgin diferidos
// p/ o proximo draw real da superficie). Predicado mais estrito que
// o do sink: write_mask=0 nos 4 targets (export do PS ainda nao
// traduzido), depth_write=0, stencil_test=0, alpha_to_mask=0,
// viz_query=0 e sem alloc export (memexport) no CF de VS/PS —
// memexport e a unica escrita guest fora de cor/depth/stencil.
// Rollback: F1_R44_PREP_NOWRITE=0 volta ao corte so no sink (r43,
// FRONT p1 volta a gravar); F1_R43_SKIP_NOWRITE=0 desliga os dois.
bool r44_prep_nowrite_on() {
  static const bool on = [] {
    const char* e = std::getenv("F1_R44_PREP_NOWRITE");
    if (e && std::strcmp(e, "0") == 0) return false;
    const char* r43 = std::getenv("F1_R43_SKIP_NOWRITE");
    return !r43 || std::strcmp(r43, "0") != 0;
  }();
  return on;
}
// Scan da regiao CF (mesmo cf_bound do translator em shader.cpp):
// alloc (opcode 12) com tipo 3 = memexport, rejeitado na traducao.
bool ucode_has_memexport(const std::vector<uint32_t>& ucode) {
  if (ucode.empty() || ucode.size() % 3 != 0) return true;  // legado erra
  const uint32_t instr_count = uint32_t(ucode.size() / 3);
  auto bits = [](uint32_t v, int lo, int n) {
    return (v >> lo) & ((1u << n) - 1u);
  };
  // unpack_cf de shader.cpp: 2 CFs por instrucao de 3 dwords.
  auto cf_opcode = [&](uint32_t i, int half, uint32_t& dword1) {
    const uint32_t* d = &ucode[i * 3];
    if (half == 0) {
      dword1 = d[1] & 0xFFFF;
      return bits(d[1], 12, 4);
    }
    dword1 = d[2] >> 16;
    return bits(d[2], 28, 4);
  };
  uint32_t cf_bound = instr_count;
  for (uint32_t i = 0; i < cf_bound; ++i) {
    for (int half = 0; half < 2; ++half) {
      uint32_t dword1 = 0;
      const uint32_t op = cf_opcode(i, half, dword1);
      if ((op >= 1 && op <= 6) || op == 13 || op == 14) {
        const uint32_t* d = &ucode[i * 3];
        const uint32_t dword0 =
            half == 0 ? d[0] : ((d[1] >> 16) | (d[2] << 16));
        cf_bound = std::min(cf_bound, bits(dword0, 0, 12));
      }
    }
  }
  if (cf_bound == 0 || cf_bound > instr_count) return true;
  for (uint32_t i = 0; i < cf_bound; ++i) {
    for (int half = 0; half < 2; ++half) {
      uint32_t dword1 = 0;
      if (cf_opcode(i, half, dword1) == 12 && bits(dword1, 9, 2) == 3)
        return true;
    }
  }
  return false;
}

// Rodada19: hash rápido de conteúdo guest (4 lanes, multiply-rotate).
// Valida o cache de textura a cada draw: vídeo YUV e resolve mutam a
// memória guest in-place com a mesma fetch constant, então chave sem
// conteúdo serviria frame congelado. Custo ~memcpy+hash do footprint
// guest (BC: bem menor que o RGBA decodificado), contra decode completo.
uint64_t hash_mix64(uint64_t h, uint64_t v) {
  h ^= v + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
  return h;
}
struct FastHash {
  // Rodada21 frente B: 8 lanes/64B por iteracao (era 4/32B). hash_ms era
  // 44us/draw (2,07GB/60s VM) validando o cache de textura. Chave so
  // vive dentro do processo; trocar o hash nao invalida nada persistido.
  // F1_HASH_WIDE=0 volta as 4 lanes (A/B mesmo binario).
  static bool wide() {
    static const bool on = [] {
      const char* e = std::getenv("F1_HASH_WIDE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  uint64_t lane[8] = {0x243f6a8885a308d3ull, 0x13198a2e03707344ull,
                      0xa4093822299f31d0ull, 0x082efa98ec4e6c89ull,
                      0x452821e638d01377ull, 0xbe5466cf34e90c6cull,
                      0xc0ac29b7c97c50ddull, 0x3f84d5b5b5470917ull};
  uint64_t total = 0;
  static uint64_t rotl(uint64_t v, int r) { return (v << r) | (v >> (64 - r)); }
  void add_word(uint64_t w, int i) {
    lane[i] = rotl((lane[i] ^ w) * 0x9e3779b97f4a7c15ull, 27);
  }
  void add(const uint8_t* data, size_t size) {
    total += size;
    size_t i = 0;
    if (wide()) {
      for (; i + 64 <= size; i += 64)
        for (int l = 0; l < 8; ++l) {
          uint64_t w;
          std::memcpy(&w, data + i + size_t(l) * 8, 8);
          add_word(w, l);
        }
      for (; i + 8 <= size; i += 8) {
        uint64_t w;
        std::memcpy(&w, data + i, 8);
        add_word(w, int((i / 8) & 7));
      }
    } else {
      for (; i + 32 <= size; i += 32)
        for (int l = 0; l < 4; ++l) {
          uint64_t w;
          std::memcpy(&w, data + i + size_t(l) * 8, 8);
          add_word(w, l);
        }
      for (; i + 8 <= size; i += 8) {
        uint64_t w;
        std::memcpy(&w, data + i, 8);
        add_word(w, int((i / 8) & 3));
      }
    }
    if (i < size) {
      uint64_t w = 0;
      std::memcpy(&w, data + i, size - i);
      add_word(w ^ (uint64_t(size - i) << 56), 0);
    }
  }
  uint64_t finish() const {
    uint64_t h = total * 0x9e3779b97f4a7c15ull;
    const int lanes = wide() ? 8 : 4;
    for (int l = 0; l < lanes; ++l) h = hash_mix64(h, lane[l]);
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdull;
    h ^= h >> 33;
    return h;
  }
};

struct GuestRegion {
  uint32_t address = 0;
  uint64_t size = 0;
};
uint64_t align_up64(uint64_t v, uint64_t a) { return (v + a - 1) / a * a; }
uint32_t next_pow2_u32_local(uint32_t v) {
  uint32_t p = 1;
  while (p < v) p <<= 1;
  return p;
}
// Footprint guest conservador da textura (base + cadeia de mips), com as
// mesmas fórmulas de stride/extent de decode_texture_mips_rgba8. Região
// a mais só gera miss falso; região a menos geraria hit falso, então
// packed tail entra com extent generoso. false = sem cache (decode
// legado decide erro/sucesso como antes).
bool texture_footprint(const TextureFetchConstant& c,
                       std::vector<GuestRegion>& regions) {
  regions.clear();
  const uint32_t bpb = texture_format_block_bytes(c.format);
  if (!c.valid || bpb == 0 || c.width == 0 || c.height == 0 ||
      c.width > 8192 || c.height > 8192)
    return false;
  const bool block4 = c.format == 18 || c.format == 19 || c.format == 20 ||
                      c.format == 49 || c.format == 51 || c.format == 52 ||
                      c.format == 53 || c.format == 58 || c.format == 59 ||
                      c.format == 61;
  const uint32_t bw = block4 ? 4 : 1, bh = block4 ? 4 : 1;
  const uint64_t blocks_x = (c.width + bw - 1) / bw;
  const uint64_t blocks_y = (c.height + bh - 1) / bh;
  const uint64_t tail_extent =
      align_up64((32 + bw - 1) / bw, 32) * align_up64((32 + bh - 1) / bh, 32) *
          bpb +
      65536;
  const bool packed_base = c.packed_mips && std::min(c.width, c.height) <= 16;
  auto level_extent = [&](uint64_t bx, uint64_t by, uint64_t pitch_blocks) {
    if (c.tiled)
      return align_up64(pitch_blocks, 32) * align_up64(by, 32) * bpb;
    return pitch_blocks * bpb * by;
    (void)bx;
  };
  const bool has_base = c.base_address != 0;
  const bool has_mip = c.mip_address != 0;
  if (!has_base && !has_mip) return false;
  if (has_base && c.base_address != c.mip_address) {
    uint64_t pitch_blocks;
    if (c.pitch_pixels != 0)
      pitch_blocks = std::max<uint64_t>(c.pitch_pixels / bw, 1);
    else if (c.tiled)
      pitch_blocks = align_up64(blocks_x, 32);
    else
      pitch_blocks = align_up64(blocks_x * bpb, 256) / bpb;
    uint64_t extent = level_extent(blocks_x, blocks_y, pitch_blocks);
    if (packed_base) extent = std::max(extent, tail_extent);
    // Rodada34 frente B: cube (dim=3) decodifica 6 faces stacked
    // (state.cpp face_extent align 4096); footprint de 1 face nao
    // detectava mutacao das faces 2-6 no hash (hit falso possivel).
    if (c.dimension == 3) extent = align_up64(extent, 4096) * 6;
    regions.push_back({c.base_address & kPhysicalMask, extent});
  }
  if (has_mip) {
    uint32_t max_level = 0;
    uint32_t lg = 0;
    while ((std::max(c.width, c.height) >> (lg + 1)) != 0) ++lg;
    max_level = std::min(c.mip_max, lg);
    uint64_t mip_extent = 0;
    bool packed_seen = false;
    for (uint32_t level = 1; level <= max_level; ++level) {
      const uint32_t sw = std::max(next_pow2_u32_local(c.width) >> level, 1u);
      const uint32_t sh = std::max(next_pow2_u32_local(c.height) >> level, 1u);
      if (c.packed_mips && std::max(sw, sh) <= 16) {
        if (!packed_seen) {
          mip_extent += tail_extent;
          packed_seen = true;
        }
        continue;
      }
      const uint64_t sbx = (sw + bw - 1) / bw, sby = (sh + bh - 1) / bh;
      if (c.tiled)
        mip_extent += align_up64(
            align_up64(sbx, 32) * align_up64(sby, 32) * bpb, 4096);
      else
        mip_extent +=
            align_up64(align_up64(sbx * bpb, 256) * sby, 4096);
    }
    // Base dentro do tail (sem base separado) ou packed sem mip_max:
    // o tail inteiro precisa entrar no hash.
    if (packed_base && (!has_base || c.base_address == c.mip_address))
      mip_extent = std::max(mip_extent, tail_extent);
    if (mip_extent > 0)
      regions.push_back({c.mip_address & kPhysicalMask, mip_extent});
  }
  uint64_t total = 0;
  for (const auto& r : regions) {
    if (r.size == 0 || r.size > (96ull << 20)) return false;
    total += r.size;
  }
  return !regions.empty() && total <= (96ull << 20);
}

// Base de registrador por tipo do SET_CONSTANT/LOAD_ALU_CONSTANT.
bool constant_base(uint32_t type, uint32_t& base) {
  switch (type) {
    case 0: base = reg::kAluConstantBase; return true;
    case 1: base = reg::kFetchConstantBase; return true;
    case 2: base = reg::kBoolConstantBase; return true;
    case 3: base = reg::kLoopConstantBase; return true;
    case 4: base = 0x2000; return true;
    default: return false;
  }
}
}  // namespace

// Rodada56 warmup: gate + snapshot publicado pelo backend (load eager
// no construtor) e consumido pelo VulkanDrawRenderer::attach. Sem a
// env o snapshot fica vazio e nada muda (legado).
bool shader_warmup_enabled() {
  static const bool on = [] {
    const char* e = std::getenv("F1_R56_SHADER_WARMUP");
    return e && std::strcmp(e, "0") != 0;
  }();
  return on;
}
namespace {
std::mutex r56_snapshot_mutex;
std::vector<TranslatedShader> r56_snapshot;
void r56_publish_snapshot(std::vector<TranslatedShader> shaders) {
  std::lock_guard lock(r56_snapshot_mutex);
  r56_snapshot = std::move(shaders);
}
}  // namespace
std::vector<TranslatedShader> warmup_shader_snapshot() {
  std::lock_guard lock(r56_snapshot_mutex);
  return r56_snapshot;
}

struct DrawBackend::Impl {
  ~Impl() { r50_tr_flush(); }  // r56: cauda do cache nao perde no shutdown
  ReadRegister read_reg;
  // Rodada53 frente B (state bulk reader ABI + attr copy/fp).
  // Medido r52int on1: state 176ms/157k draws, reg_legacy 8,07M
  // (51,7/draw, cada um std::function backend->runner->device->CP);
  // attr_copy 112ms + attr_fp 109ms, memo_hit 46k (copia float4[vc]
  // p/ a ABI mesmo com VkBuffer persistente r51b acertando no record).
  // Cortes: (1) snapshot state/resolve/blend/color_info 42 regs +
  // fetch constants (2/6 dw) + fill const/bool-loop faltante em
  // leituras bulk overlay-first (flat r51 resolve hit, miss do CP
  // vai numa chamada RegisterBulkReader; sem bulk injetado loopa
  // read_reg); (2) hit attr entrega shared_ptr (vertex_shared),
  // admissao move o decode fresco p/ o cache sem copia; (3) fp de
  // 1 regiao sem alloc de vector<GuestRegion> (hash identico).
  // Rollbacks: F1_R53_STATE_BULK=0 / F1_R53_ATTR_SHARED=0 /
  // F1_R53_ATTR_FP=0 (legado byte a byte em cada um).
  // F1_R53_VERIFY=1 confere valores bulk vs reg_read por draw.
  RegisterBulkReader bulk_reader;
  uint64_t r53_bulk_calls = 0, r53_bulk_regs = 0, r53_bulk_cp = 0,
           r53_shared_hit = 0, r53_shared_bytes = 0, r53_fp_calls = 0,
           r53_verify_mismatch = 0, r53_unknown = 0;
  std::vector<uint32_t> r53_scratch_idx, r53_scratch_pos, r53_scratch_val;
  std::vector<uint32_t> r53_fill_idx, r53_fill_pos, r53_fill_val;
  static bool r53_env_on(const char* name) {
    const char* e = std::getenv(name);
    return !e || std::strcmp(e, "0") != 0;
  }
  static bool r53_state_bulk() {
    static const bool on = r53_env_on("F1_R53_STATE_BULK");
    return on;
  }
  static bool r53_const_bulk() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R53_CONST_BULK");
      return e && std::strcmp(e, "0") != 0;  // opt-in (v5)
    }();
    return on;
  }
  static bool r53_attr_shared() {
    static const bool on = r53_env_on("F1_R53_ATTR_SHARED");
    return on;
  }
  static bool r53_attr_fp() {
    static const bool on = r53_env_on("F1_R53_ATTR_FP");
    return on;
  }
  static bool r53_verify() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R53_VERIFY");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // Bulk overlay-first: hit no flat r51 = valor do overlay; miss =
  // CP via bulk_reader (1 chamada) ou loop read_reg. Sem flat
  // (F1_R51_STATE_FAST=0) cai no reg_read legado por registrador
  // (map/scan exatos). CP nunca cacheado (r44c).
  void reg_read_bulk(std::span<const uint32_t> indices,
                     std::span<uint32_t> values) {
    ++r53_bulk_calls;
    r53_bulk_regs += indices.size();
    if (!r51_state_fast()) {
      for (size_t i = 0; i < indices.size(); ++i)
        values[i] = reg_read(indices[i]);
      return;
    }
    // v2: caminho quente (state 42/fetch 2-6/bool<=40) usa pilha,
    // sem push_back em vector membro; const fill grande usa membro.
    uint32_t stack_idx[64], stack_pos[64], stack_val[64];
    const bool small = indices.size() <= 64;
    uint32_t* miss_idx = small ? stack_idx : nullptr;
    uint32_t* miss_pos = small ? stack_pos : nullptr;
    if (!small) {
      r53_scratch_idx.clear();
      r53_scratch_pos.clear();
    }
    size_t miss_n = 0;
    for (size_t i = 0; i < indices.size(); ++i) {
      const uint32_t index = indices[i];
      if (index < 65536 &&
          ((overlay_flat_valid[index >> 6] >> (index & 63)) & 1ull)) {
        ++r51_reg_flat_hit;
        values[i] = overlay_flat[index];
      } else if (small) {
        miss_idx[miss_n] = index;
        miss_pos[miss_n++] = uint32_t(i);
      } else {
        r53_scratch_idx.push_back(index);
        r53_scratch_pos.push_back(uint32_t(i));
        ++miss_n;
      }
    }
    if (miss_n == 0) return;
    r53_bulk_cp += miss_n;
    r51_reg_legacy += miss_n;
    std::span<const uint32_t> miss_span =
        small ? std::span<const uint32_t>(miss_idx, miss_n)
              : std::span<const uint32_t>(r53_scratch_idx);
    std::span<uint32_t> val_span;
    if (small) {
      val_span = std::span<uint32_t>(stack_val, miss_n);
    } else {
      r53_scratch_val.resize(miss_n);
      val_span = r53_scratch_val;
    }
    if (bulk_reader) {
      bulk_reader.read(bulk_reader.ctx, miss_span, val_span);
    } else {
      for (size_t i = 0; i < miss_n; ++i)
        val_span[i] = read_reg ? read_reg(miss_span[i]) : 0;
    }
    if (small) {
      for (size_t i = 0; i < miss_n; ++i) values[miss_pos[i]] = val_span[i];
    } else {
      for (size_t i = 0; i < miss_n; ++i)
        values[r53_scratch_pos[i]] = val_span[i];
    }
  }
  // Bulk direto no CP p/ faixas com mirror proprio (ALU/bool/loop):
  // quem chama ja resolveu overlay pelo mirror; flat scan seria
  // redundante. Sem bulk injetado loopa read_reg (legado).
  void reg_read_bulk_cp(std::span<const uint32_t> indices,
                        std::span<uint32_t> values) {
    ++r53_bulk_calls;
    r53_bulk_regs += indices.size();
    r53_bulk_cp += indices.size();
    r51_reg_legacy += indices.size();
    if (bulk_reader) {
      bulk_reader.read(bulk_reader.ctx, indices, values);
    } else {
      for (size_t i = 0; i < indices.size(); ++i)
        values[i] = read_reg ? read_reg(indices[i]) : 0;
    }
  }
  VertexFetchConstant vertex_fetch_bulk(uint32_t vf_index) {
    if (!r53_state_bulk() || vf_index >= 96)
      return decode_vertex_fetch_constant(reader(), vf_index);
    const uint32_t base =
        reg::kFetchConstantBase + (vf_index / 3) * 6 + (vf_index % 3) * 2;
    const uint32_t idx[2] = {base, base + 1};
    uint32_t dw[2] = {};
    reg_read_bulk(idx, dw);
    return decode_vertex_fetch_constant_dwords(dw[0], dw[1]);
  }
  TextureFetchConstant texture_fetch_bulk(uint32_t tf_index) {
    if (!r53_state_bulk() || tf_index >= 32)
      return decode_texture_fetch_constant(reader(), tf_index);
    const uint32_t base = reg::kFetchConstantBase + tf_index * 6;
    uint32_t idx[6], dw[6] = {};
    for (uint32_t i = 0; i < 6; ++i) idx[i] = base + i;
    reg_read_bulk(idx, dw);
    return decode_texture_fetch_constant_dwords(dw);
  }
  ReadGuestBytes read_guest;
  DrawSink sink;
  // Escrita de registrador p/ SET_CONSTANT etc.: o CP é dono do register
  // file, mas o PacketHandler não expõe escrita. Mantemos overlay próprio
  // das faixas de constantes/registradores escritos por esses pacotes e
  // lemos overlay-primeiro. Type-0 direto continua no CP (sem overlay).
  // Limite documentado: se o título misturar type-0 e SET_CONSTANT na mesma
  // faixa, o overlay pode ficar stale — invalidado em INVALIDATE_STATE.
  std::vector<std::pair<uint32_t, uint32_t>> overlay;  // (reg, valor) ordenado
  // Rodada20 frente B: espelho O(1) do overlay (ultima escrita vence,
  // mesma semantica da varredura reversa). Censo long150: const_ms=
  // 15,8s/120k draws (132us/draw, 2048 reg_read do snapshot ALU, cada
  // um varrendo o overlay). F1_OVERLAY_MAP=0 volta a varredura (A/B).
  std::unordered_map<uint32_t, uint32_t> overlay_map;
  // Rodada51 frente A (state): state_ms r50 = 252ms/156k draws
  // (1,6us/draw, ~40 reg_read/draw em decode_draw/resolve/blend,
  // cada um unordered_map::find + fallback CP). Espelho denso do
  // overlay p/ indice <64K (todas as faixas SET_CONSTANT/state:
  // 0x2000..0x4927): array+bitmap valid, mesma semantica
  // overlay-first/ultima-escrita; fora da faixa ou invalido cai
  // no caminho legado (map + CP, CP NUNCA cacheado: r44c verify
  // rejeitou cache CP, type-0 muta entre INVALIDATEs).
  // Rollback F1_R51_STATE_FAST=0 (map legado byte a byte).
  static bool r51_state_fast() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R51_STATE_FAST");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  uint32_t overlay_flat[65536]{};
  uint64_t overlay_flat_valid[65536 / 64]{};
  mutable uint64_t r51_reg_flat_hit = 0, r51_reg_legacy = 0;
  static bool overlay_map_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_OVERLAY_MAP");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // Rodada21 frente B: mirror denso das constantes ALU (2048 dwords) +
  // bool/loop (40) p/ o snapshot por draw ser memcpy + fill dos invalidos,
  // em vez de 2088 unordered_map::find (const_ms 35us/draw VM). Semantica
  // identica ao overlay-first: reg_write atualiza mirror+overlay; indice
  // nunca escrito via overlay cai no read_reg (CP) como antes; escrita
  // type-0 direta no CP por cima de overlay ja era stale documentado.
  // F1_CONST_MIRROR=0 volta ao snapshot por reg_read (A/B mesmo binario).
  static bool const_mirror_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_CONST_MIRROR");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  uint32_t alu_mirror[2048]{};
  uint64_t alu_mirror_valid[2048 / 64]{};
  uint32_t bool_loop_mirror[40]{};
  uint64_t bool_loop_valid = 0;
  // Rodada44 frente C (patch separado, VM only): parar de materializar
  // constantes/hash por draw. Medido r43int nodump90: const_ms=1461/
  // 142800 draws (10,2us/draw) e hash_ms=1544 (10,8us/draw, so
  // fingerprint de textura; hash_calls=200). Causa const: nao e o
  // memcpy 8KB, e o fill dos slots nao-overlay via read_reg (ate
  // 2048/draw) repetido em TODO draw; INVALIDATE_STATE (29k/90s)
  // limpa mirror_valid e o fill recomeca. Causa hash: memo r34
  // morria no INVALIDATE (memo_hit=250, entries=0) e hit de
  // fingerprint r36 nao refrescava o memo, entao todo fetch pagava
  // fingerprint (texfp_hit=59,5k; ssbo_hit=30,6k idem sem memo).
  // Cortes: (a) constantes so materializam os vec4 que VS/PS leem
  // (mascara do translator, dinamico = banco inteiro), fill exato
  // por draw sem cache — cache CP foi testado e REJEITADO no
  // verify (mismatch 206k dwords/66k draws: escrita type-0 direta
  // no CP entre INVALIDATEs muta c1/c2/c258...); bool/loop so
  // materializa se algum shader usa b#/i# (exato: upload ja gateava).
  // (b) memo de hash sobrevive ao INVALIDATE (estado PM4, nao mutacao
  // de memoria guest; tex_fp/ssbo_cache ja sobreviviam) e hit de
  // fingerprint refresca o memo tex; SSBO ganha memo por endereco
  // analogo. Janela 16 hits/4096 draws = mesma classe r34 promovida;
  // invalidacao exata por resolve sobreposto ja existia p/ tex e
  // passa a cobrir o memo SSBO. Rollback: F1_R44C_CONST_USED=0 /
  // F1_R44C_HASH_MEMO=0 (legado byte a byte nos dois caminhos).
  static bool r44c_const_used() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R44C_CONST_USED");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r44c_hash_memo() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R44C_HASH_MEMO");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r44c_verify() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R44C_VERIFY");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  uint64_t r44c_const_used_vec4 = 0;
  uint64_t r44c_const_fill_dw = 0, r44c_bool_skip = 0,
           r44c_tex_memo_refresh = 0, r44c_ssbo_memo_hit = 0,
           r44c_ssbo_memo_verify_ok = 0,
           r44c_ssbo_memo_verify_mismatch = 0,
           r44c_ssbo_memo_volatile = 0, r44c_ssbo_memo_inval = 0,
           t_ssbo_fp_ns = 0, ssbo_fp_calls = 0;
  struct SsboMemo {
    std::shared_ptr<const std::vector<uint32_t>> data;
    uint64_t content_key = 0;
    uint64_t fingerprint = 0;
    uint32_t guest_begin = 0;
    uint64_t guest_size = 0;
    uint64_t last_validate_draw = 0;
    uint32_t hits_since_validate = 0;
    bool is_volatile = false;
    // v2: verify90 ssbo_memo_verify_mismatch=203/18475 hits (buffer
    // dinamico muta dentro da janela). Memo so serve apos 2 checks
    // de fingerprint consecutivos iguais e sem nenhuma mudanca de
    // fingerprint no endereco (mudou uma vez = dinamico, fp sempre).
    uint32_t stable = 0;
    uint32_t changes = 0;
  };
  std::unordered_map<uint64_t, SsboMemo> ssbo_memo;
  void ssbo_memo_refresh(uint64_t key, SsboMemo memo) {
    if (ssbo_memo.size() >= 512 && !ssbo_memo.count(key))
      ssbo_memo.clear();
    auto it = ssbo_memo.find(key);
    if (it != ssbo_memo.end() && !it->second.is_volatile) {
      if (it->second.fingerprint == memo.fingerprint) {
        memo.stable = it->second.stable + 1;
        memo.changes = it->second.changes;
      } else {
        memo.changes = it->second.changes + 1;
      }
    }
    ssbo_memo[key] = std::move(memo);
  }
  void overlay_clear() {
    overlay.clear();
    overlay_map.clear();
    std::memset(overlay_flat_valid, 0, sizeof(overlay_flat_valid));
    std::memset(alu_mirror_valid, 0, sizeof(alu_mirror_valid));
    bool_loop_valid = 0;
    // Rodada41/43: attr_cache NAO limpa aqui. Medido r43c: limpar no
    // INVALIDATE_STATE zerava o cache entre a 2a ocorrencia (admissao)
    // e qualquer hit (hit=0, admit=11910/75s, shapes 59->0 ciclando).
    // A entrada e chaveada por forma+fingerprint de conteudo, sem
    // relacao com o overlay; rede = fingerprint amostrado +
    // revalidacao 64 hits + eviccao por resolve sobreposto, mesma
    // classe do tex_cache (que tambem sobrevive ao INVALIDATE).
  }
  std::vector<uint32_t> vs_ucode, ps_ucode;
  bool have_vs = false, have_ps = false;
  // rodada10: resultado de predicacao PM4 (bit0 do header type3).
  // Default true: D3D emite DRAW predicado sem SET_PREDICATION previo
  // (visto no F1: 4578 draws predicados, nenhum opcode 0x20 no stream);
  // rejeitar todos = zero draws renderizados.
  bool predication_result = true;
  // Rodada26: bin mask/select do predicated tiling (espelho do CP;
  // pacote type3 predicado so executa se (select & mask) != 0).
  uint64_t bin_mask = 0xFFFFFFFFull;
  uint64_t bin_select = 0xFFFFFFFFull;
  uint64_t draws_prepared = 0, draws_rejected = 0, sequence = 0;
  // rodada12 throughput diag (F1_DIAG_TIMING=1): ns acumulados por etapa
  // do prepare(); impresso a cada 600 draws preparados.
  uint64_t t_state_ns = 0, t_translate_ns = 0, t_vertex_ns = 0,
           t_index_ns = 0, t_attr_ns = 0, t_ssbo_ns = 0,
           t_texture_ns = 0, t_prepare_ns = 0;
  // Rodada20 frente B: sub-timers do texture_ms (constantes ALU snapshot
  // vs hash de footprint vs decode bypass) p/ escolher o proximo corte.
  uint64_t t_const_ns = 0, t_hash_ns = 0, t_decode_ns = 0,
           hash_bytes = 0, hash_calls = 0;
  // r49b sub-timers restantes (diag only)
  uint64_t r49_gate_ns=0,r49_vs_ns=0,r49_ps_ns=0,r49_re_ns=0,
    r49_ssbo_read_ns=0,r49_tex_stash_ns=0,r49_tex_key_ns=0,
    r49_tex_cache_ns=0,r49_tex_n=0,r49_stash_hit=0,r49_tex_hit=0,
    r49_ssbo_read_n=0,r49_ssbo_read_dw=0;
  // Rodada21 frente B: censo do vertex_ms (vcount/attrs/ssbo/indices).
  uint64_t census_vcount = 0, census_attrs = 0, census_ssbo_dw = 0,
           census_indices = 0;
  static int64_t now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
  }
  static bool diag_timing() {
    static const bool on = std::getenv("F1_DIAG_TIMING") != nullptr;
    return on;
  }
  // Rodada19: cache de textura decodificada. Censo VM r19a: 99,97% de
  // repetição (3 únicas/12000 decodes, 46% do wall). Chave = fetch
  // constant crua + hash do footprint guest; LRU com cap de entradas e
  // MB. F1_TEX_CACHE=0 desliga (A/B). Resolve com dest sobreposto
  // invalida entradas (hash já pegaria a mutação; invalidação cobre
  // writeback que o footprint não enxerga, ex. packed tail estimado).
  static bool tex_cache_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_TEX_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool shader_cache_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_SHADER_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  struct TexCacheEntry {
    std::shared_ptr<const DecodedTextureRgba8> decoded;
    std::vector<GuestRegion> regions;
    uint64_t bytes = 0;
    uint64_t last_used = 0;
  };
  std::unordered_map<uint64_t, TexCacheEntry> tex_cache;
  uint64_t tex_cache_bytes = 0, tex_cache_clock = 0;
  uint64_t tex_hit = 0, tex_miss = 0, tex_bypass = 0, tex_evict = 0,
           tex_inval = 0, tex_log_n = 0;
  // Rodada34 frente B (meta 60 FPS menu: tirar hash/decode do caminho
  // quente). Medido VM r34b-base3dump 120s seq301: decode_ms=21067,
  // hash_ms=1471/2763MB, TEX_CACHE hit=3320 miss=1819 bypass=864
  // inval=1749. Causa do re-decode: resolve sobreposto evictava a
  // entrada decodificada a cada frame e o fetch seguinte re-decodificava
  // bytes guest identicos (stash mode2 nem escreve o guest; com
  // writeback o hash de conteudo ja detecta a mutacao). Correcao
  // arquitetural: (1) resolve nao evicta mais decoded, so forca
  // revalidacao do memo sobreposto; (2) memo de hash adaptativo por
  // fetch constant: textura estavel revalida a cada 16 hits ou 4096
  // draws, textura que muta na revalidacao vira volatil (hash sempre,
  // ex. video YUV). Rollback: F1_R34B_NO_INVAL=0 / F1_R34B_HASH_MEMO=0.
  // F1_R34B_VERIFY=1 re-hasheia todo memo hit e conta mismatch (serve
  // stale que teria acontecido); mismatch usa o hash fresco.
  static bool r34b_no_inval() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R34B_NO_INVAL");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r34b_hash_memo() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R34B_HASH_MEMO");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r34b_verify() {
    static const bool on = std::getenv("F1_R34B_VERIFY") != nullptr;
    return on;
  }
  struct HashMemo {
    uint64_t content_key = 0;
    std::vector<GuestRegion> regions;
    uint64_t last_validate_draw = 0;
    uint32_t hits_since_validate = 0;
    bool is_volatile = false;
  };
  std::unordered_map<uint64_t, HashMemo> hash_memo;
  // Rodada36 frente hash: memo por footprint SEM endereco. Medido r35:
  // hash 17,6GB/32k calls (8,1s VM) mesmo com memo r34, porque a base
  // da textura rotaciona entre draws (fetch_key muda = memo miss) e o
  // conteudo e o mesmo. Chave de conteudo normalizada (sem base/mip/
  // endereco de regiao) + fingerprint amostrado (inicio/meio/fim 4KB
  // por regiao) servem o hit sem ler o footprint inteiro; a cada 64
  // hits o hash completo revalida e divergencia marca a forma volatil
  // (hash sempre). F1_R36_TEXFP=0 = chave legada com endereco.
  // F1_R36_VERIFY=1 re-hasheia todo hit de fingerprint e conta
  // mismatch (serve o hash fresco).
  static bool r36_texfp() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R36_TEXFP");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r36_verify() {
    static const bool on = std::getenv("F1_R36_VERIFY") != nullptr;
    return on;
  }
  struct TexFpEntry {
    uint64_t fingerprint = 0;
    uint64_t content_key = 0;
    uint64_t content_hash = 0;
    uint64_t hits = 0;
    bool is_volatile = false;
  };
  std::unordered_map<uint64_t, std::vector<TexFpEntry>> tex_fp;
  uint64_t texfp_hit = 0, texfp_miss = 0, texfp_reval = 0,
           texfp_volatile_n = 0, texfp_verify_ok = 0,
           texfp_verify_mismatch = 0;
  // Rodada36 frente SSBO: mesmo fingerprint p/ o buffer de vfetch
  // calculado (vf93 ~90k dwords copiados+swap por draw no prepare e
  // memcpy de novo no record; census r35 ssbo_dw=3,2B). Hit reusa o
  // shared_ptr e a chave de conteudo (VkBuffer persistente no
  // renderer). Revalidacao a cada 64 hits: rele o guest e compara
  // byte a byte com o cacheado; divergencia = volatil (copia sempre).
  // F1_R36_SSBO=0 desliga.
  static bool r36_ssbo() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R36_SSBO");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  struct SsboCacheEntry {
    uint64_t fingerprint = 0;
    uint64_t content_key = 0;
    std::shared_ptr<const std::vector<uint32_t>> data;
    uint64_t hits = 0;
    bool is_volatile = false;
  };
  std::unordered_map<uint64_t, std::vector<SsboCacheEntry>> ssbo_cache;
  uint64_t ssbo_cache_bytes = 0;
  uint64_t ssbo_key_counter = 0;  // rodada40: geracao unica de chave
  uint64_t ssbo_hit = 0, ssbo_miss = 0, ssbo_reval = 0,
           ssbo_volatile_n = 0, ssbo_verify_ok = 0,
           ssbo_verify_mismatch = 0;
  uint64_t memo_hit = 0, memo_reval = 0, memo_volatile_n = 0,
           memo_verify_ok = 0, memo_verify_mismatch = 0,
           inval_skipped = 0, bypass_footprint = 0, bypass_readfail = 0,
           hash_unreadable_pages = 0;
  // Rodada41 frente attr (SEM PROVA, default OFF): cache de atributo
  // decodificado entre draws, mesmo desenho do SSBO r36/r40.
  // attr_ms r40 = 4,05s/135k draws (~30us/draw, maior sub-custo do
  // prepare) e hoje cada atributo paga read_guest bulk do footprint
  // (com gaps do stride) + decode float4/vc + alloc, mesmo se o
  // conteudo guest for identico ao draw anterior. Chave de forma SEM
  // endereco/vf_index/size_words/dest_swizzle (nao afetam a saida do
  // decode; size/validade sao revalidados por draw antes do hit p/
  // preservar o erro nomeado legado) + fingerprint amostrado do
  // footprint (inicio/fim 512B, fingerprint_regions). Admissao so na
  // 2a ocorrencia do fingerprint (placeholder r40: one-off nao paga
  // copia p/ o cache). Hit copia float4[vc] p/ o PreparedDraw (alloc
  // continua: vertex_data e vector por ABI; shared_ptr exigiria
  // mexer no record). Revalidacao a cada 64 hits decodifica fresco e
  // compara bit a bit; divergencia = volatil (bypass p/ sempre).
  // Invalidacao: resolve sobreposto ao ultimo endereco servido
  // (tex_cache_invalidate_overlap). NAO limpa no INVALIDATE_STATE
  // (r43c: hit=0 com a limpeza; ver overlay_clear).
  // Escrita guest CPU/DMA nao tem hook neste arquivo: a rede e
  // fingerprint+revalidacao, mesma classe de risco ja promovida p/
  // texfp/ssbo, NAO e exato. default ON r43 (attr -28% us/draw, verify_mismatch=0); F1_R41_ATTR_CACHE=0 desliga;
  // F1_R41_ATTR_VERIFY=1 (com CACHE=1) revalida todo hit, serve o
  // fresco e conta mismatch (run de correcao, nao de performance).
  static bool r41_attr_cache() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R41_ATTR_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r41_attr_verify() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R41_ATTR_VERIFY");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  struct AttrCacheEntry {
    uint64_t fingerprint = 0;
    // nullptr = placeholder (1a ocorrencia vista, ainda nao admitido).
    std::shared_ptr<const std::vector<std::array<float, 4>>> data;
    uint64_t hits = 0;
    bool is_volatile = false;
    // Ultimo footprint guest servido (p/ invalidacao por resolve).
    uint32_t guest_begin = 0;
    uint64_t guest_size = 0;
  };
  std::unordered_map<uint64_t, std::vector<AttrCacheEntry>> attr_cache;
  uint64_t attr_cache_bytes = 0;
  uint64_t attr_lookups = 0, attr_hit = 0, attr_miss = 0,
           attr_admit = 0, attr_bypass_small = 0, attr_reval = 0,
           attr_volatile_n = 0, attr_verify_ok = 0,
           attr_verify_mismatch = 0, attr_inval = 0,
           attr_hit_vcount = 0;
  // Rodada45 frente A (vertex/index no prepare). Medido r44int
  // nodump90: prepare 34,0us/draw; vertex 19,1 (index 7,3 =
  // 1065ms/94,2M indices, attr 9,6, ssbo 2,2). Indice era o unico
  // sem cache: decode_index_buffer (read_guest + swap por indice,
  // 16-bit relendo o dword a cada indice) + scan de max_index a
  // CADA draw, mesmo mesh repetido (attr hit=40k, shapes=97).
  // Cache de indices decodificados no mesmo desenho do attr r41:
  // forma sem endereco (num/index32/endian) + fingerprint amostrado
  // do footprint guest, admissao na 2a ocorrencia, revalidacao a
  // cada 64 hits (decode fresco + memcmp), divergencia = volatil,
  // invalidacao por resolve sobreposto. Hit = memcpy uint32[num]
  // (ABI PreparedDraw.indices e vector; shared_ptr+chave de
  // conteudo tipo SSBO exigiria vulkan_backend/draw_integration,
  // outras frentes) + vertex_count dos 2 maiores valores distintos
  // cacheados (sem scan; reset/indx_offset aplicados por draw,
  // semantica identica ao scan legado). Validacao
  // needed_words>index_num_words e num pequeno/ilegivel caem no
  // decode legado (erro nomeado exato). Escrita guest CPU/DMA sem
  // hook: rede = fingerprint+revalidacao, mesma classe promovida
  // p/ attr/ssbo/texfp, NAO e exato.
  // Rollback: F1_R45_INDEX_CACHE=0 (legado byte a byte);
  // F1_R45_INDEX_VERIFY=1 re-decodifica todo hit, serve o fresco
  // e conta mismatch (correcao, nao performance).
  static bool r45_index_cache() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R45_INDEX_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r45_index_verify() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R45_INDEX_VERIFY");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // Pool de buffers do PreparedDraw entre draws (indices +
  // vertex_data): sink e sincrono (const&, copia o que retém), o
  // original volta p/ o pool e o proximo prepare reusa a
  // capacidade (assign/resize sem alloc). Nao evita a copia de
  // materializacao da ABI, so alloc/free+page-fault por draw.
  // F1_R45_BUF_POOL=0 desliga.
  static bool r45_buf_pool() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R45_BUF_POOL");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  struct IndexCacheEntry {
    uint64_t fingerprint = 0;
    // nullptr = placeholder (1a ocorrencia, ainda nao admitido).
    std::shared_ptr<const std::vector<uint32_t>> data;
    uint32_t top1 = 0, top2 = 0;  // 2 maiores distintos (p/ reset)
    bool has_top2 = false;
    uint64_t hits = 0;
    bool is_volatile = false;
    uint32_t guest_begin = 0;
    uint64_t guest_size = 0;
  };
  std::unordered_map<uint64_t, std::vector<IndexCacheEntry>> index_cache;
  uint64_t index_cache_bytes = 0;
  uint64_t idx_lookups = 0, idx_hit = 0, idx_miss = 0, idx_admit = 0,
           idx_bypass_small = 0, idx_bypass_indices = 0, idx_reval = 0,
           idx_volatile_n = 0, idx_verify_ok = 0,
           idx_verify_mismatch = 0, idx_inval = 0, idx_hit_indices = 0;
  // Sub-timers r45 (so com F1_DIAG_TIMING): fp = fingerprint,
  // copy = memcpy do hit p/ o PreparedDraw, decode = caminho
  // legado (read+swap; no indice inclui o scan de max).
  uint64_t t_idx_fp_ns = 0, t_idx_copy_ns = 0, t_idx_decode_ns = 0,
           t_attr_fp_ns = 0, t_attr_copy_ns = 0, t_attr_decode_ns = 0;
  // Rodada54 frente A: attr pequeno (vc<16) era bypass direto p/ o
  // decode legado: censo r54 21.706 chamadas/150k draws, vc medio
  // 5,9, attr_decode 428ms (~20us/chamada = read_guest bulk com scan
  // de alocacoes no runner, nao o decode float). Distintos por
  // shape+endereco+footprint: 3.588; repeticao 18.118, conteudo
  // igual 18.103, mudou 15. Fingerprint p/ validar custaria 2
  // read_guest (~2x o decode), entao a revalidacao e o proprio
  // re-decode+memcmp a cada janela (16 serves/4096 draws, mesma do
  // memo r45) e o serve e copia de <=240B. Estavel so apos 1
  // revalidacao igual; mudou = volatil (decode legado sempre).
  // Resolve sobreposto evicta (mesma regra conservadora do memo).
  // Rollback F1_R54_ATTR_SMALL_CACHE=0; verify
  // F1_R54_ATTR_SMALL_VERIFY=1 re-decodifica em todo serve.
  static bool r54_attr_small_cache() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_ATTR_SMALL_CACHE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r54_attr_small_verify() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_ATTR_SMALL_VERIFY");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // Rodada54 frente A: fingerprint 1 amostra/regiao (era inicio+fim,
  // r39). Censo r54: 19.668 fingerprints/150k draws = 41.652
  // read_guest (2,12/fp; tex base+mip = ate 4), cada um pagando o
  // scan de alocacoes do runner (~15-20us) p/ 512B amostrados --
  // hash_ms/attr_fp/ssbo_fp sao dominados pelo numero de leituras,
  // nao pelos bytes. Fica a amostra do FIM da regiao (+size na
  // sequencia); regiao <=512B ja era 1 leitura inteira. Rede igual
  // a das rodadas r38/r39: revalidacao periodica (hash completo
  // texfp a cada 64 hits, janela memo 16/4096, volatilidade em
  // mismatch) e verify (F1_R34B_VERIFY/F1_R36_VERIFY/
  // F1_R45_MEMO_VERIFY) mede a colisao de amostra. Chave so vive no
  // processo. Rollback F1_R54_FP_ONE=0 = inicio+fim legado.
  static bool r54_hook_dedup() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_HOOK_DEDUP");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r54_fp_one() {
    // r54int: NAO promovido default. ABBA limpo cpu125-130: on
    // prepare@120k 3764-4170ms vs off 2281-2307, tex_key
    // 1998-2488 vs 270-345, hash_calls ~3700 vs ~108 (hash_MB
    // ~5,4GB vs 45MB); perna discriminante F1_R54_FP_ONE=0
    // (resto on) voltou a prepare 2399/tex_key 332/steady1,90.
    // Amostra unica colide e dispara rehash completo; fp_reads
    // -55% nao paga. Opt-in F1_R54_FP_ONE=1.
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_FP_ONE");
      return e && std::strcmp(e, "1") == 0;
    }();
    return on;
  }
  struct AttrSmallEntry {
    std::vector<std::array<float, 4>> data;
    uint32_t guest_begin = 0;
    uint64_t guest_size = 0;
    uint64_t last_validate_draw = 0;
    uint32_t hits_since_validate = 0;
    uint32_t stable = 0;
    bool is_volatile = false;
  };
  std::unordered_map<uint64_t, AttrSmallEntry> attr_small_cache;
  uint64_t r54_small_hit = 0, r54_small_decode = 0, r54_small_change = 0,
           r54_small_verify_ok = 0, r54_small_verify_mismatch = 0,
           r54_small_inval = 0, r54_fp_reads = 0, r54_hook_skip = 0;
  std::vector<uint32_t> pool_indices;
  std::vector<std::vector<std::array<float, 4>>> pool_vertex;
  std::vector<std::vector<std::array<float, 4>>> pool_vertex_spare;
  // r56a frente A (prepare vertex/texture restante): os vetores
  // paralelos do PreparedDraw (vertex_keys/shared, ssbo_data/
  // sources/keys, textures) nasciam vazios a cada draw e pagavam
  // alloc/free por draw (assign/resize/push_back), so indices/
  // vertex_data tinham pool (r45). Pool de capacidade identico:
  // sink e sincrono, reclaim limpa shared_ptrs (release no mesmo
  // ponto da destruicao legada) e guarda a capacidade.
  // Rollback F1_R56A_POOL=0 = alloc legado.
  static bool r56a_pool() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R56A_POOL");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r56a_vf_dedup() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R56A_VF_DEDUP");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r56a_tf_slot() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R56A_TF_SLOT");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  std::vector<uint64_t> pool_vertex_keys;
  std::vector<std::shared_ptr<const std::vector<std::array<float, 4>>>>
      pool_vertex_shared;
  std::vector<std::shared_ptr<const std::vector<uint32_t>>> pool_ssbo_data;
  std::vector<PreparedDraw::SsboSource> pool_ssbo_sources;
  std::vector<uint64_t> pool_ssbo_keys;
  std::vector<PreparedTexture> pool_textures;
  uint64_t r56a_pool_reuse = 0, r56a_vf_dup = 0, r56a_vf_n = 0;
  // Sink sincrono ja copiou o que retem: capacidades voltam.
  void reclaim_pool(PreparedDraw& draw) {
    if (r56a_pool()) {
      auto keep = [](auto& pool, auto& v) {
        v.clear();
        if (v.capacity() > pool.capacity() && v.capacity() <= 64)
          pool = std::move(v);
      };
      keep(pool_vertex_keys, draw.vertex_keys);
      keep(pool_vertex_shared, draw.vertex_shared);
      keep(pool_ssbo_data, draw.ssbo_data);
      keep(pool_ssbo_sources, draw.ssbo_sources);
      keep(pool_ssbo_keys, draw.ssbo_keys);
      keep(pool_textures, draw.textures);
    }
    if (!r45_buf_pool()) return;
    if (draw.indices.capacity() > pool_indices.capacity() &&
        draw.indices.capacity() <= (4u << 20))
      pool_indices = std::move(draw.indices);
    pool_vertex = std::move(draw.vertex_data);
  }
  // Rodada45 memo por endereco (attr+index): sub-timers do A/B
  // mostraram fingerprint dominando — attr_fp ~930ms/44,7k lookups
  // (~21us/fp) e idx_fp ~365ms/12k (~30us/fp), porque cada amostra
  // e um read_guest (resolucao fisico->guest com scan de alocacoes
  // no runner). Mesmo desenho do memo SSBO r44c: serve sem
  // fingerprint so apos stable>=2 validacoes consecutivas iguais
  // e changes=0 no endereco, janela 16 hits/4096 draws, resolve
  // sobreposto invalida, revalidacao cai no caminho fingerprint
  // (que refresca o memo). Mutacao CPU/DMA dentro da janela e a
  // mesma classe de risco do ssbo/tex memo; verify mede.
  // Rollback: F1_R45_VTX_MEMO=0; F1_R45_MEMO_VERIFY=1 confere o
  // fingerprint em todo serve de memo (mismatch = volatil + serve
  // pelo caminho fingerprint, contando).
  static bool r45_vtx_memo() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R45_VTX_MEMO");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r45_memo_verify() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R45_MEMO_VERIFY");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  struct AttrMemo {
    std::shared_ptr<const std::vector<std::array<float, 4>>> data;
    uint64_t fingerprint = 0;
    uint32_t guest_begin = 0;
    uint64_t guest_size = 0;
    uint64_t last_validate_draw = 0;
    uint32_t hits_since_validate = 0;
    uint32_t stable = 0, changes = 0;
    bool is_volatile = false;
  };
  std::unordered_map<uint64_t, AttrMemo> attr_memo;
  uint64_t attr_memo_hit = 0, attr_memo_verify_ok = 0,
           attr_memo_verify_mismatch = 0, attr_memo_volatile = 0,
           attr_memo_inval = 0;
  struct IndexMemo {
    std::shared_ptr<const std::vector<uint32_t>> data;
    uint64_t fingerprint = 0;
    uint32_t top1 = 0, top2 = 0;
    bool has_top2 = false;
    uint32_t guest_begin = 0;
    uint64_t guest_size = 0;
    uint64_t last_validate_draw = 0;
    uint32_t hits_since_validate = 0;
    uint32_t stable = 0, changes = 0;
    bool is_volatile = false;
  };
  std::unordered_map<uint64_t, IndexMemo> index_memo;
  uint64_t idx_memo_hit = 0, idx_memo_verify_ok = 0,
           idx_memo_verify_mismatch = 0, idx_memo_volatile = 0,
           idx_memo_inval = 0;
  template <typename Memo>
  void memo_refresh(std::unordered_map<uint64_t, Memo>& map, uint64_t key,
                    Memo memo) {
    if (map.size() >= 512 && !map.count(key)) map.clear();
    auto it = map.find(key);
    if (it != map.end() && !it->second.is_volatile) {
      if (it->second.fingerprint == memo.fingerprint) {
        memo.stable = it->second.stable + 1;
        memo.changes = it->second.changes;
      } else {
        memo.changes = it->second.changes + 1;
      }
    }
    map[key] = std::move(memo);
  }
  template <typename Memo>
  bool memo_serveable(const Memo& m) const {
    return !m.is_volatile && m.data && m.stable >= 2 && m.changes == 0 &&
           m.hits_since_validate < r34b_reval_hits() &&
           draws_prepared - m.last_validate_draw <= 4096;
  }
  static uint32_t r34b_reval_hits() {
    static const uint32_t v = [] {
      const char* e = std::getenv("F1_R34B_REVAL");
      long n = e ? std::atol(e) : 16;
      return uint32_t(n < 1 ? 1 : n);
    }();
    return v;
  }
  std::vector<std::byte> hash_scratch;
  // Rodada34: cap via env p/ medir thrash (VM new2: MB=191/192,
  // evict=1183, miss=1282 no regime pos-menu). Default inalterado;
  // subir default exige RSS no aparelho (decoded RGBA + VK cache).
  static size_t tex_cache_max_entries() {
    static const size_t v = [] {
      const char* e = std::getenv("F1_TEX_CACHE_ENTRIES");
      long n = e ? std::atol(e) : 128;
      return size_t(n < 8 ? 8 : n);
    }();
    return v;
  }
  static uint64_t tex_cache_max_bytes() {
    static const uint64_t v = [] {
      const char* e = std::getenv("F1_TEX_CACHE_MB");
      long n = e ? std::atol(e) : 192;
      return uint64_t(n < 16 ? 16 : n) << 20;
    }();
    return v;
  }

  bool hash_regions(const std::vector<GuestRegion>& regions,
                    uint64_t& out_hash, bool normalized = false) {
    FastHash hash;
    // Rodada23 frente B: chunk 256KB (era 64KB) — cada read_guest no
    // runner paga mutex+scan de alocacoes; footprint medio ~358KB
    // eram ~6 chamadas/hash. Hash muda de valor com o chunk (lanes
    // por posicao no add), mas chave so vive no processo e o split
    // e deterministico p/ mesmo tamanho. F1_HASH_CHUNK_KB=64 legado.
    static const size_t hash_chunk = [] {
      const char* e = std::getenv("F1_HASH_CHUNK_KB");
      long v = e ? std::atol(e) : 256;
      if (v < 8) v = 8;
      if (v > 4096) v = 4096;
      return size_t(v) * 1024;
    }();
    if (hash_scratch.size() < hash_chunk) hash_scratch.resize(hash_chunk);
    // Rodada34: footprint conservador pode passar do fim da alocacao
    // guest; read_guest falhava o chunk inteiro e o fetch caia em
    // bypass = decode completo todo draw (765x na VM, decode_ms
    // dominante residual). Hash tolerante: chunk que falha refina ate
    // pagina de 4KB; pagina ilegivel entra como marker+endereco. Os
    // bytes que o decode le sao legiveis por definicao (senao o decode
    // falharia), entao mutacao relevante continua mudando o hash; se a
    // alocacao aparecer depois, marker->dados muda a chave (miss).
    // F1_R34B_HASH_TOLERANT=0 volta a falhar (bypass legado).
    static const bool tolerant = [] {
      const char* e = std::getenv("F1_R34B_HASH_TOLERANT");
      return !e || std::strcmp(e, "0") != 0;
    }();
    std::function<bool(uint32_t, uint64_t)> add_range =
        [&](uint32_t address, uint64_t size) -> bool {
      uint64_t done = 0;
      while (done < size) {
        const size_t chunk = size_t(std::min<uint64_t>(
            size - done, hash_scratch.size()));
        std::span<std::byte> span(hash_scratch.data(), chunk);
        if (read_guest(address + uint32_t(done), span)) {
          hash.add(reinterpret_cast<const uint8_t*>(hash_scratch.data()),
                   chunk);
        } else if (!tolerant) {
          return false;
        } else if (chunk > 4096) {
          const uint64_t half = (chunk / 2) & ~uint64_t(4095);
          if (!add_range(address + uint32_t(done), half)) return false;
          if (!add_range(address + uint32_t(done + half), chunk - half))
            return false;
        } else {
          hash.add_word(0x9e3779b97f4a7c15ull ^
                            (normalized ? done : address + done),
                        2);
          ++hash_unreadable_pages;
        }
        done += chunk;
      }
      return true;
    };
    for (const auto& region : regions) {
      if (!normalized) hash.add_word(region.address, 0);
      hash.add_word(region.size, 1);
      if (!add_range(region.address, region.size)) return false;
    }
    out_hash = hash.finish();
    return true;
  }
  // Fingerprint amostrado das regioes: 4KB no inicio/meio/fim de cada
  // regiao (regiao pequena = inteira). false se alguma amostra nao le
  // (o hash tolerante completo decide, como antes).
  bool fingerprint_regions(const std::vector<GuestRegion>& regions,
                           uint64_t& out_fp) {
    // Rodada38: amostra por regiao configuravel (3 amostras/regiao,
    // read_guest+memcpy+hash por fetch/draw; texfp+ssbo ~56k hits/
    // 90s VM = ~670MB amostrados). Revalidacao a cada 64 hits +
    // volatilidade limitam o risco de colisao de amostra menor.
    // Rodada38: default 512 (A/B VM prepare/draw 96,6->90,1us,
    // hash_ms 2259->1800 em draws comparaveis; colisao de amostra
    // detectada na revalidacao vira volatil, ssbo volatile=6).
    // F1_R38_FP_SAMPLE=4096 = legado.
    static const uint64_t fp_sample = [] {
      const char* e = std::getenv("F1_R38_FP_SAMPLE");
      long v = e ? std::atol(e) : 512;
      if (v < 64) v = 64;
      if (v > 65536) v = 65536;
      return uint64_t(v);
    }();
    if (hash_scratch.size() < fp_sample) hash_scratch.resize(fp_sample);
    FastHash hash;
    for (const auto& region : regions) {
      hash.add_word(region.size, 1);
      const uint64_t size = region.size;
      const uint64_t sample = std::min<uint64_t>(size, fp_sample);
      // Rodada39 A/B: F1_R39_FP_SAMPLES=2 pula a amostra do meio
      // (inicio/fim); revalidacao 64 hits + volatilidade sao a rede.
      // Default 2 r39 (A/B VM drain+fp2: hash_ms 2451->1235,
      // prepare/draw 96,6->82,3us, seq386->456; F1_R39_FP_SAMPLES=3
      // = legado 3 amostras).
      static const int fp_samples = [] {
        const char* e = std::getenv("F1_R39_FP_SAMPLES");
        return e ? std::atoi(e) : 2;
      }();
      const uint64_t offsets[3] = {0, (size - sample) / 2, size - sample};
      for (int i = 0; i < 3; ++i) {
        if (r54_fp_one() && i < 2) continue;  // r54a: so o fim
        if (fp_samples == 2 && i == 1) continue;
        if (i > 0 && offsets[i] == offsets[i - 1]) continue;
        hash.add_word(offsets[i], 3);
        std::span<std::byte> span(hash_scratch.data(), size_t(sample));
        ++r54_fp_reads;
        if (!read_guest(region.address + uint32_t(offsets[i]), span))
          return false;
        hash.add(reinterpret_cast<const uint8_t*>(hash_scratch.data()),
                 size_t(sample));
      }
    }
    out_fp = hash.finish();
    return true;
  }
  // Rodada53 frente B: fingerprint de 1 regiao (attr) sem alloc de
  // vector<GuestRegion> por lookup. Sequencia de hash IDENTICA a
  // fingerprint_regions({{begin,size}}) (mesmas amostras/offsets/
  // lanes), entao fingerprint/chave nao mudam. Rollback
  // F1_R53_ATTR_FP=0 volta ao caminho com vector.
  bool fingerprint_region(uint32_t begin, uint64_t size,
                          uint64_t& out_fp) {
    ++r53_fp_calls;
    if (!r53_attr_fp()) {
      const std::vector<GuestRegion> region = {{begin, size}};
      return fingerprint_regions(region, out_fp);
    }
    static const uint64_t fp_sample = [] {
      const char* e = std::getenv("F1_R38_FP_SAMPLE");
      long v = e ? std::atol(e) : 512;
      if (v < 64) v = 64;
      if (v > 65536) v = 65536;
      return uint64_t(v);
    }();
    static const int fp_samples = [] {
      const char* e = std::getenv("F1_R39_FP_SAMPLES");
      return e ? std::atoi(e) : 2;
    }();
    if (hash_scratch.size() < fp_sample) hash_scratch.resize(fp_sample);
    FastHash hash;
    hash.add_word(size, 1);
    const uint64_t sample = std::min<uint64_t>(size, fp_sample);
    const uint64_t offsets[3] = {0, (size - sample) / 2, size - sample};
    for (int i = 0; i < 3; ++i) {
      if (r54_fp_one() && i < 2) continue;  // r54a: so o fim
      if (fp_samples == 2 && i == 1) continue;
      if (i > 0 && offsets[i] == offsets[i - 1]) continue;
      hash.add_word(offsets[i], 3);
      std::span<std::byte> span(hash_scratch.data(), size_t(sample));
      ++r54_fp_reads;
      if (!read_guest(begin + uint32_t(offsets[i]), span)) return false;
      hash.add(reinterpret_cast<const uint8_t*>(hash_scratch.data()),
               size_t(sample));
    }
    out_fp = hash.finish();
    return true;
  }
  void attr_cache_maybe_log() {
    if (++attr_lookups % 6000 != 0) return;
    std::fprintf(stderr,
        "R41_ATTR_CACHE hit=%llu miss=%llu admit=%llu bypass_small=%llu "
        "reval=%llu volatile=%llu verify_ok=%llu verify_mismatch=%llu "
        "inval=%llu hit_vcount=%llu shapes=%zu MB=%llu\n",
        (unsigned long long)attr_hit, (unsigned long long)attr_miss,
        (unsigned long long)attr_admit,
        (unsigned long long)attr_bypass_small,
        (unsigned long long)attr_reval,
        (unsigned long long)attr_volatile_n,
        (unsigned long long)attr_verify_ok,
        (unsigned long long)attr_verify_mismatch,
        (unsigned long long)attr_inval,
        (unsigned long long)attr_hit_vcount, attr_cache.size(),
        (unsigned long long)(attr_cache_bytes >> 20));
  }
  // Rodada41: decode de atributo com cache opt-in (ver membros
  // attr_cache). OFF = decode_vertex_attribute legado, byte a byte.
  bool decode_attr_maybe_cached(
      const VertexFetchConstant& constant,
      const VertexAttributeFetch& fetch, uint32_t vertex_count,
      std::vector<std::array<float, 4>>& out,
      std::shared_ptr<const std::vector<std::array<float, 4>>>& out_shared,
      std::string& error, uint64_t& out_key) {
    out_key = 0;  // r51b: so hit/memo/admissao emitem chave
    out_shared.reset();  // r53b: so hit/memo/admissao shared preenchem
    // r53b: entrega hit sem copiar float4[vc] (shared) ou copia
    // legada (rollback). out vazio + shared = fonte autoritativa.
    auto serve_shared = [&](
        const std::shared_ptr<const std::vector<std::array<float, 4>>>&
            data) {
      if (r53_attr_shared()) {
        out.clear();
        out_shared = data;
        ++r53_shared_hit;
        r53_shared_bytes += uint64_t(data->size()) * 16;
      } else {
        const int64_t tcp0 = diag_timing() ? now_ns() : 0;
        out = *data;
        if (tcp0) t_attr_copy_ns += uint64_t(now_ns() - tcp0);
      }
    };
    // Rodada45: sub-timer do decode legado (miss/bypass/reval).
    auto legacy_decode = [&](const VertexFetchConstant& c,
                             const VertexAttributeFetch& f, uint32_t vc,
                             std::vector<std::array<float, 4>>& dst,
                             std::string& err) {
      const int64_t td0 = diag_timing() ? now_ns() : 0;
      const bool ok = decode_vertex_attribute(read_guest, c, f, vc, dst, err);
      if (td0) t_attr_decode_ns += uint64_t(now_ns() - td0);
      return ok;
    };
    if (!r41_attr_cache())
      return legacy_decode(constant, fetch,
                                     vertex_count, out, error);
    attr_cache_maybe_log();
    const uint32_t fmt_bytes = vertex_format_bytes(fetch.format);
    // vc pequeno: fingerprint (ate 2 read_guest) + lookup + copia
    // tende a custar mais que decodificar; bypass_small no log diz
    // que fracao dos atributos cai aqui (limiar e hipotese).
    // Invalido/fora de bounds: legado produz o erro nomeado exato.
    const int64_t last_dword =
        vertex_count == 0
            ? int64_t(fetch.offset_dwords)
            : int64_t(fetch.offset_dwords) +
                  int64_t(vertex_count - 1) * fetch.stride_dwords +
                  (fmt_bytes + 3) / 4;
    if (vertex_count < 16 || !constant.valid || fmt_bytes == 0 ||
        fetch.offset_dwords < 0 ||
        last_dword > int64_t(constant.size_words)) {
      ++attr_bypass_small;
      // r54a: vc<16 valido vai p/ o cache pequeno; invalido/fora de
      // bounds segue legado (erro nomeado exato).
      if (!r54_attr_small_cache() || vertex_count >= 16 ||
          !constant.valid || fmt_bytes == 0 || fetch.offset_dwords < 0 ||
          last_dword > int64_t(constant.size_words))
        return legacy_decode(constant, fetch, vertex_count, out, error);
      const uint64_t small_footprint =
          uint64_t(last_dword - fetch.offset_dwords) * 4;
      const uint32_t small_begin =
          (constant.address_bytes +
           uint32_t(int64_t(fetch.offset_dwords) * 4)) &
          kPhysicalMask;
      if (small_footprint == 0 ||
          uint64_t(small_begin) + small_footprint >
              uint64_t(kPhysicalMask) + 1)
        return legacy_decode(constant, fetch, vertex_count, out, error);
      uint64_t small_shape = hash_mix64(0x9e3779b97f4a7c15ull, fetch.format);
      small_shape = hash_mix64(small_shape, fetch.stride_dwords);
      small_shape = hash_mix64(small_shape, uint32_t(fetch.offset_dwords));
      small_shape = hash_mix64(small_shape, uint32_t(fetch.exp_adjust));
      small_shape = hash_mix64(small_shape, fetch.is_signed ? 1 : 0);
      small_shape = hash_mix64(small_shape, fetch.is_normalized ? 1 : 0);
      small_shape =
          hash_mix64(small_shape, uint64_t(uint32_t(constant.endian) & 3));
      small_shape = hash_mix64(small_shape, vertex_count);
      const uint64_t small_key =
          hash_mix64(hash_mix64(small_shape, small_begin), small_footprint);
      auto sit = attr_small_cache.find(small_key);
      if (sit != attr_small_cache.end() && !sit->second.is_volatile &&
          sit->second.stable >= 1 &&
          sit->second.hits_since_validate < r34b_reval_hits() &&
          draws_prepared - sit->second.last_validate_draw <= 4096 &&
          !r54_attr_small_verify()) {
        ++sit->second.hits_since_validate;
        ++r54_small_hit;
        ++attr_hit;
        attr_hit_vcount += vertex_count;
        out = sit->second.data;  // <=15 float4
        // out_key fica 0 (como no bypass legado): chave por endereco
        // serviria VkBuffer velho se o conteudo mutar no mesmo addr.
        return true;
      }
      // Miss/1a ocorrencia/janela fechada/verify: decode legado e
      // compara com o guardado (revalidacao = o proprio decode).
      ++r54_small_decode;
      if (!legacy_decode(constant, fetch, vertex_count, out, error))
        return false;
      if (attr_small_cache.size() >= 8192 &&
          sit == attr_small_cache.end())
        attr_small_cache.clear();
      AttrSmallEntry& entry = attr_small_cache[small_key];
      if (!entry.data.empty() &&
          (entry.data.size() != out.size() ||
           std::memcmp(entry.data.data(), out.data(),
                       out.size() * sizeof(out[0])) != 0)) {
        ++r54_small_change;
        if (r54_attr_small_verify()) ++r54_small_verify_mismatch;
        entry.is_volatile = true;  // conteudo muta: decode sempre
        entry.data.clear();
        return true;
      }
      if (r54_attr_small_verify() && !entry.data.empty())
        ++r54_small_verify_ok;
      if (!entry.data.empty()) ++entry.stable;
      entry.data = out;
      entry.guest_begin = small_begin;
      entry.guest_size = small_footprint;
      entry.last_validate_draw = draws_prepared;
      entry.hits_since_validate = 0;
      return true;
    }
    const uint64_t footprint =
        uint64_t(last_dword - fetch.offset_dwords) * 4;
    const uint32_t guest_begin =
        (constant.address_bytes +
         uint32_t(int64_t(fetch.offset_dwords) * 4)) &
        kPhysicalMask;
    // Footprint cruzando o fim fisico ou maior que o bulk do decode:
    // fingerprint nao enxergaria igual ao decode; legado decide.
    if (footprint == 0 || footprint > (16ull << 20) ||
        uint64_t(guest_begin) + footprint > (uint64_t(kPhysicalMask) + 1)) {
      ++attr_bypass_small;
      return legacy_decode( constant, fetch,
                                     vertex_count, out, error);
    }
    uint64_t shape = hash_mix64(0x9e3779b97f4a7c15ull, fetch.format);
    shape = hash_mix64(shape, fetch.stride_dwords);
    shape = hash_mix64(shape, uint32_t(fetch.offset_dwords));
    shape = hash_mix64(shape, uint32_t(fetch.exp_adjust));
    shape = hash_mix64(shape, fetch.is_signed ? 1 : 0);
    shape = hash_mix64(shape, fetch.is_normalized ? 1 : 0);
    shape = hash_mix64(shape, uint64_t(uint32_t(constant.endian) & 3));
    shape = hash_mix64(shape, vertex_count);
    // Rodada45 memo por endereco: serve sem fingerprint na janela.
    const uint64_t memo_key =
        hash_mix64(hash_mix64(shape, guest_begin), footprint);
    auto refresh_memo = [&](const std::shared_ptr<
                                const std::vector<std::array<float, 4>>>& data,
                            uint64_t fp) {
      if (!r45_vtx_memo() || !data) return;
      AttrMemo memo;
      memo.data = data;
      memo.fingerprint = fp;
      memo.guest_begin = guest_begin;
      memo.guest_size = footprint;
      memo.last_validate_draw = draws_prepared;
      memo_refresh(attr_memo, memo_key, std::move(memo));
    };
    if (r45_vtx_memo()) {
      auto mit = attr_memo.find(memo_key);
      if (mit != attr_memo.end() && memo_serveable(mit->second)) {
        bool serve = true;
        if (r45_memo_verify()) {
          uint64_t fresh_fp = 0;
          const int64_t tf0 = diag_timing() ? now_ns() : 0;
          const bool fp_ok =
              fingerprint_region(guest_begin, footprint, fresh_fp);
          if (tf0) t_attr_fp_ns += uint64_t(now_ns() - tf0);
          if (fp_ok && fresh_fp == mit->second.fingerprint) {
            ++attr_memo_verify_ok;
          } else {
            ++attr_memo_verify_mismatch;
            mit->second.is_volatile = true;
            ++attr_memo_volatile;
            serve = false;
          }
        }
        if (serve) {
          ++mit->second.hits_since_validate;
          ++attr_memo_hit;
          ++attr_hit;
          attr_hit_vcount += vertex_count;
          serve_shared(mit->second.data);  // r53b
          out_key = hash_mix64(hash_mix64(shape, mit->second.fingerprint),
                               vertex_count) | 1ull;  // r51b
          return true;
        }
      }
    }
    uint64_t fingerprint = 0;
    const int64_t tfp0 = diag_timing() ? now_ns() : 0;
    const bool attr_fp_ok =
        fingerprint_region(guest_begin, footprint, fingerprint);
    if (tfp0) t_attr_fp_ns += uint64_t(now_ns() - tfp0);
    if (!attr_fp_ok) {
      // Amostra ilegivel: legado (bulk ou por-vertice) decide.
      ++attr_bypass_small;
      return legacy_decode( constant, fetch,
                                     vertex_count, out, error);
    }
    auto cit = attr_cache.find(shape);
    if (cit != attr_cache.end()) {
      for (auto& entry : cit->second) {
        if (entry.fingerprint != fingerprint) continue;
        if (entry.is_volatile) {
          ++attr_miss;
          return legacy_decode( constant, fetch,
                                         vertex_count, out, error);
        }
        if (!entry.data) break;  // placeholder: admitir abaixo
        const bool verify = r41_attr_verify();
        const bool reval = verify || (entry.hits + 1) % 64 == 0;
        if (reval) {
          std::vector<std::array<float, 4>> fresh;
          if (!legacy_decode( constant, fetch,
                                       vertex_count, fresh, error))
            return false;
          const bool same =
              fresh.size() == entry.data->size() &&
              std::memcmp(fresh.data(), entry.data->data(),
                          fresh.size() * sizeof(fresh[0])) == 0;
          if (verify) {
            if (same) ++attr_verify_ok;
            else ++attr_verify_mismatch;
          } else {
            ++attr_reval;
          }
          if (!same) {
            entry.is_volatile = true;
            ++attr_volatile_n;
            attr_cache_bytes -=
                uint64_t(entry.data->size()) * sizeof(fresh[0]);
            entry.data.reset();
            ++attr_miss;
            out = std::move(fresh);
            return true;
          }
          if (verify) {  // correcao: serve o fresco, nao o cacheado
            ++entry.hits;
            ++attr_hit;
            attr_hit_vcount += vertex_count;
            entry.guest_begin = guest_begin;
            entry.guest_size = footprint;
            refresh_memo(entry.data, fingerprint);
            out = std::move(fresh);
            out_key = hash_mix64(hash_mix64(shape, fingerprint),
                                 vertex_count) | 1ull;  // r51b
            return true;
          }
        }
        ++entry.hits;
        ++attr_hit;
        attr_hit_vcount += vertex_count;
        entry.guest_begin = guest_begin;
        entry.guest_size = footprint;
        refresh_memo(entry.data, fingerprint);
        serve_shared(entry.data);  // r53b (legado: alloc+memcpy)
        out_key = hash_mix64(hash_mix64(shape, fingerprint),
                             vertex_count) | 1ull;  // r51b
        return true;
      }
    }
    // Miss ou placeholder (2a ocorrencia): decodifica legado e so
    // admite na 2a, copiando p/ o cache (one-off nao paga a copia).
    ++attr_miss;
    if (!legacy_decode( constant, fetch,
                                 vertex_count, out, error))
      return false;
    const uint64_t decoded_bytes =
        uint64_t(out.size()) * sizeof(out[0]);
    if (attr_cache.size() >= 256 && cit == attr_cache.end()) {
      attr_cache.clear();  // mesmo teto grosso do ssbo_cache
      attr_cache_bytes = 0;
      cit = attr_cache.end();
    }
    auto& entries = attr_cache[shape];
    for (auto& entry : entries) {
      if (entry.fingerprint != fingerprint || entry.is_volatile)
        continue;
      if (!entry.data &&
          attr_cache_bytes + decoded_bytes <= (32ull << 20)) {
        if (r53_attr_shared()) {
          // r53b: move do decode fresco (sem copia p/ cache nem ABI)
          entry.data = std::make_shared<
              const std::vector<std::array<float, 4>>>(std::move(out));
          out.clear();
          out_shared = entry.data;
          ++r53_shared_hit;
          r53_shared_bytes += decoded_bytes;
        } else {
          entry.data =
              std::make_shared<const std::vector<std::array<float, 4>>>(
                  out);
        }
        entry.guest_begin = guest_begin;
        entry.guest_size = footprint;
        attr_cache_bytes += decoded_bytes;
        ++attr_admit;
        refresh_memo(entry.data, fingerprint);
        out_key = hash_mix64(hash_mix64(shape, fingerprint),
                             vertex_count) | 1ull;  // r51b admissao
      }
      return true;
    }
    if (entries.size() >= 8) {
      if (entries.front().data)
        attr_cache_bytes -=
            uint64_t(entries.front().data->size()) * sizeof(out[0]);
      entries.erase(entries.begin());
    }
    AttrCacheEntry placeholder;
    placeholder.fingerprint = fingerprint;
    placeholder.guest_begin = guest_begin;
    placeholder.guest_size = footprint;
    entries.push_back(std::move(placeholder));
    return true;
  }
  // Rodada45: indice decodificado com cache (ver membros
  // index_cache). OFF/pequeno/invalido = decode legado + scan.
  bool decode_index_maybe_cached(const DrawPacket& packet, uint32_t reset,
                                 uint32_t indx_offset,
                                 std::vector<uint32_t>& out,
                                 uint32_t& vertex_count, std::string& error,
                                 uint64_t& out_key) {
    out_key = 0;  // r51b: so hit/memo/admissao emitem chave
    uint32_t top1 = 0, top2 = 0;
    bool has_top2 = false;
    auto legacy = [&](std::vector<uint32_t>& dst,
                      uint32_t& vc) -> bool {
      const int64_t td0 = diag_timing() ? now_ns() : 0;
      const bool ok = decode_index_buffer(read_guest, packet, dst, error);
      if (ok) {
        uint32_t max_index = 0;
        top1 = top2 = 0;
        has_top2 = false;
        bool has_top1 = false;
        for (uint32_t idx : dst) {
          if (!has_top1 || idx > top1) {
            if (has_top1) { top2 = top1; has_top2 = true; }
            top1 = idx;
            has_top1 = true;
          } else if (idx < top1 && (!has_top2 || idx > top2)) {
            top2 = idx; has_top2 = true;
          }
          if (idx == reset) continue;
          max_index = std::max(max_index, idx + indx_offset);
        }
        vc = dst.empty() ? 0 : max_index + 1;
      }
      if (td0) t_idx_decode_ns += uint64_t(now_ns() - td0);
      return ok;
    };
    const uint32_t elem = packet.index32 ? 4 : 2;
    const uint64_t bytes = uint64_t(packet.num_indices) * elem;
    const uint64_t needed_words = (bytes + 1) / 2;
    const uint32_t base = packet.index_base & ~(elem - 1) & kPhysicalMask;
    if (!r45_index_cache() || packet.num_indices < 128 ||
        needed_words > packet.index_num_words || bytes > (16ull << 20) ||
        uint64_t(base) + bytes > (uint64_t(kPhysicalMask) + 1)) {
      if (r45_index_cache()) {
        ++idx_bypass_small;
        idx_bypass_indices += packet.num_indices;
      }
      return legacy(out, vertex_count);
    }
    if (++idx_lookups % 6000 == 0)
      std::fprintf(stderr,
          "R45_INDEX_CACHE hit=%llu miss=%llu admit=%llu "
          "bypass_small=%llu bypass_indices=%llu reval=%llu "
          "volatile=%llu verify_ok=%llu verify_mismatch=%llu "
          "inval=%llu hit_indices=%llu shapes=%zu MB=%llu\n",
          (unsigned long long)idx_hit, (unsigned long long)idx_miss,
          (unsigned long long)idx_admit,
          (unsigned long long)idx_bypass_small,
          (unsigned long long)idx_bypass_indices,
          (unsigned long long)idx_reval,
          (unsigned long long)idx_volatile_n,
          (unsigned long long)idx_verify_ok,
          (unsigned long long)idx_verify_mismatch,
          (unsigned long long)idx_inval,
          (unsigned long long)idx_hit_indices, index_cache.size(),
          (unsigned long long)(index_cache_bytes >> 20));
    uint64_t shape = hash_mix64(0x9e3779b97f4a7c15ull, packet.num_indices);
    shape = hash_mix64(shape, packet.index32 ? 1 : 0);
    shape = hash_mix64(shape, uint64_t(uint32_t(packet.index_endian) & 3));
    auto vc_from_tops = [&](uint32_t t1, uint32_t t2, bool has2) {
      // Identico ao scan: max(idx+offset) fora o reset, init 0.
      if (t1 != reset) return t1 + indx_offset + 1;
      if (has2) return t2 + indx_offset + 1;
      return 1u;  // todos == reset
    };
    // Rodada45 memo por endereco: serve sem fingerprint na janela.
    const uint64_t memo_key = hash_mix64(hash_mix64(shape, base), bytes);
    auto refresh_memo = [&](const IndexCacheEntry& entry, uint64_t fp) {
      if (!r45_vtx_memo() || !entry.data) return;
      IndexMemo memo;
      memo.data = entry.data;
      memo.fingerprint = fp;
      memo.top1 = entry.top1;
      memo.top2 = entry.top2;
      memo.has_top2 = entry.has_top2;
      memo.guest_begin = base;
      memo.guest_size = bytes;
      memo.last_validate_draw = draws_prepared;
      memo_refresh(index_memo, memo_key, std::move(memo));
    };
    if (r45_vtx_memo()) {
      auto mit = index_memo.find(memo_key);
      if (mit != index_memo.end() && memo_serveable(mit->second)) {
        bool serve = true;
        if (r45_memo_verify()) {
          uint64_t fresh_fp = 0;
          const std::vector<GuestRegion> region = {{base, bytes}};
          const int64_t tf0 = diag_timing() ? now_ns() : 0;
          const bool fp_ok = fingerprint_regions(region, fresh_fp);
          if (tf0) t_idx_fp_ns += uint64_t(now_ns() - tf0);
          if (fp_ok && fresh_fp == mit->second.fingerprint) {
            ++idx_memo_verify_ok;
          } else {
            ++idx_memo_verify_mismatch;
            mit->second.is_volatile = true;
            ++idx_memo_volatile;
            serve = false;
          }
        }
        if (serve) {
          ++mit->second.hits_since_validate;
          ++idx_memo_hit;
          ++idx_hit;
          idx_hit_indices += packet.num_indices;
          const int64_t tc0 = diag_timing() ? now_ns() : 0;
          out = *mit->second.data;
          if (tc0) t_idx_copy_ns += uint64_t(now_ns() - tc0);
          vertex_count = vc_from_tops(mit->second.top1, mit->second.top2,
                                      mit->second.has_top2);
          out_key = hash_mix64(hash_mix64(shape, mit->second.fingerprint),
                               packet.num_indices) | 1ull;  // r51b
          return true;
        }
      }
    }
    uint64_t fingerprint = 0;
    {
      const std::vector<GuestRegion> region = {{base, bytes}};
      const int64_t tf0 = diag_timing() ? now_ns() : 0;
      const bool fp_ok = fingerprint_regions(region, fingerprint);
      if (tf0) t_idx_fp_ns += uint64_t(now_ns() - tf0);
      if (!fp_ok) {  // amostra ilegivel: legado decide o erro
        ++idx_bypass_small;
        idx_bypass_indices += packet.num_indices;
        return legacy(out, vertex_count);
      }
    }
    auto cit = index_cache.find(shape);
    if (cit != index_cache.end()) {
      for (auto& entry : cit->second) {
        if (entry.fingerprint != fingerprint) continue;
        if (entry.is_volatile) {
          ++idx_miss;
          return legacy(out, vertex_count);
        }
        if (!entry.data) break;  // placeholder: admitir abaixo
        const bool verify = r45_index_verify();
        const bool reval = verify || (entry.hits + 1) % 64 == 0;
        if (reval) {
          std::vector<uint32_t> fresh;
          uint32_t fresh_vc = 0;
          if (!legacy(fresh, fresh_vc)) return false;
          const bool same =
              fresh.size() == entry.data->size() &&
              std::memcmp(fresh.data(), entry.data->data(),
                          fresh.size() * 4) == 0 &&
              fresh_vc == vc_from_tops(entry.top1, entry.top2,
                                       entry.has_top2);
          if (verify) {
            if (same) ++idx_verify_ok;
            else ++idx_verify_mismatch;
          } else {
            ++idx_reval;
          }
          if (!same) {
            entry.is_volatile = true;
            ++idx_volatile_n;
            index_cache_bytes -= uint64_t(entry.data->size()) * 4;
            entry.data.reset();
            ++idx_miss;
            out = std::move(fresh);
            vertex_count = fresh_vc;
            return true;
          }
          if (verify) {  // correcao: serve o fresco
            ++entry.hits;
            ++idx_hit;
            idx_hit_indices += packet.num_indices;
            entry.guest_begin = base;
            entry.guest_size = bytes;
            refresh_memo(entry, fingerprint);
            out = std::move(fresh);
            vertex_count = fresh_vc;
            out_key = hash_mix64(hash_mix64(shape, fingerprint),
                                 packet.num_indices) | 1ull;  // r51b
            return true;
          }
        }
        ++entry.hits;
        ++idx_hit;
        idx_hit_indices += packet.num_indices;
        entry.guest_begin = base;
        entry.guest_size = bytes;
        refresh_memo(entry, fingerprint);
        const int64_t tc0 = diag_timing() ? now_ns() : 0;
        out = *entry.data;  // alloc (pool reusa) + memcpy uint32[num]
        if (tc0) t_idx_copy_ns += uint64_t(now_ns() - tc0);
        vertex_count = vc_from_tops(entry.top1, entry.top2, entry.has_top2);
        out_key = hash_mix64(hash_mix64(shape, fingerprint),
                             packet.num_indices) | 1ull;  // r51b
        return true;
      }
    }
    // Miss ou placeholder (2a ocorrencia): decodifica legado e so
    // admite na 2a (one-off nao paga a copia p/ o cache).
    ++idx_miss;
    if (!legacy(out, vertex_count)) return false;
    const uint64_t decoded_bytes = uint64_t(out.size()) * 4;
    if (index_cache.size() >= 256 && cit == index_cache.end()) {
      index_cache.clear();
      index_cache_bytes = 0;
      cit = index_cache.end();
    }
    auto& entries = index_cache[shape];
    for (auto& entry : entries) {
      if (entry.fingerprint != fingerprint || entry.is_volatile) continue;
      if (!entry.data &&
          index_cache_bytes + decoded_bytes <= (32ull << 20)) {
        entry.data =
            std::make_shared<const std::vector<uint32_t>>(out);
        entry.top1 = top1;
        entry.top2 = top2;
        entry.has_top2 = has_top2;
        entry.guest_begin = base;
        entry.guest_size = bytes;
        index_cache_bytes += decoded_bytes;
        ++idx_admit;
        refresh_memo(entry, fingerprint);
        out_key = hash_mix64(hash_mix64(shape, fingerprint),
                             packet.num_indices) | 1ull;  // r51b
      }
      return true;
    }
    if (entries.size() >= 8) {
      if (entries.front().data)
        index_cache_bytes -= uint64_t(entries.front().data->size()) * 4;
      entries.erase(entries.begin());
    }
    IndexCacheEntry placeholder;
    placeholder.fingerprint = fingerprint;
    placeholder.guest_begin = base;
    placeholder.guest_size = bytes;
    entries.push_back(std::move(placeholder));
    return true;
  }
  void tex_cache_evict_for(uint64_t incoming_bytes) {
    while (!tex_cache.empty() &&
           (tex_cache.size() >= tex_cache_max_entries() ||
            tex_cache_bytes + incoming_bytes > tex_cache_max_bytes())) {
      auto lru = tex_cache.begin();
      for (auto it = tex_cache.begin(); it != tex_cache.end(); ++it)
        if (it->second.last_used < lru->second.last_used) lru = it;
      tex_cache_bytes -= lru->second.bytes;
      tex_cache.erase(lru);
      ++tex_evict;
    }
  }
  void tex_cache_invalidate_overlap(uint32_t address, uint64_t size) {
    if (!address || size == 0) return;
    const uint64_t begin = address & kPhysicalMask, end = begin + size;
    auto overlaps = [&](const std::vector<GuestRegion>& regions) {
      for (const auto& r : regions)
        if (uint64_t(r.address) < end && begin < uint64_t(r.address) + r.size)
          return true;
      return false;
    };
    // Rodada34: memo sobreposto cai p/ revalidar no proximo fetch,
    // EXCETO stash mode2: resolve nao escreve o guest (stale por
    // desenho), entao o memo continua valido e derrubar so forcava
    // re-hash do footprint inteiro todo frame. Decoded so evicta no
    // legado (F1_R34B_NO_INVAL=0).
    const bool guest_written = !(stash && stash->mode() == 2);
    if (guest_written)  // r52a: mesma regra do memo tex
      for (auto& row : r52_tf_tex)
        for (auto& e : row)
          if (e.valid) {
            std::vector<GuestRegion> rs(e.regions,
                                        e.regions + e.regions_n);
            if (overlaps(rs)) {
              r54_tf_pinned_bytes -= e.bytes;  // r54d v2
              e = R52TfTex{};
            }
          }
    for (auto it = hash_memo.begin(); guest_written && it != hash_memo.end();) {
      if (overlaps(it->second.regions))
        it = hash_memo.erase(it);
      else
        ++it;
    }
    // Rodada44 frente C: memo SSBO sobreposto ao dest do resolve cai
    // (mesma regra do memo tex acima; stash mode2 nao escreve guest).
    for (auto it = ssbo_memo.begin();
         guest_written && it != ssbo_memo.end();) {
      const uint64_t b = it->second.guest_begin;
      if (b < end && begin < b + it->second.guest_size) {
        it = ssbo_memo.erase(it);
        ++r44c_ssbo_memo_inval;
      } else {
        ++it;
      }
    }
    for (auto it = tex_cache.begin(); it != tex_cache.end();) {
      if (overlaps(it->second.regions)) {
        if (r34b_no_inval()) {
          ++inval_skipped;
          ++it;
        } else {
          tex_cache_bytes -= it->second.bytes;
          it = tex_cache.erase(it);
          ++tex_inval;
        }
      } else {
        ++it;
      }
    }
    // Rodada41: resolve sobreposto ao ultimo footprint servido de um
    // atributo cacheado evicta a entrada (mesmo em stash mode2:
    // conservador, custo e so um miss). Endereco rotativo nao visto
    // ainda nao e coberto aqui; fingerprint/revalidacao sao a rede.
    for (auto& shape_entries : attr_cache) {
      auto& entries = shape_entries.second;
      for (size_t i = 0; i < entries.size();) {
        const auto& entry = entries[i];
        if (entry.guest_size &&
            uint64_t(entry.guest_begin) < end &&
            begin < uint64_t(entry.guest_begin) + entry.guest_size) {
          if (entry.data)
            attr_cache_bytes -= uint64_t(entry.data->size()) *
                                sizeof(std::array<float, 4>);
          entries.erase(entries.begin() + i);
          ++attr_inval;
        } else {
          ++i;
        }
      }
    }
    // Rodada54: cache attr pequeno sobreposto cai (conservador).
    for (auto it = attr_small_cache.begin();
         it != attr_small_cache.end();) {
      const uint64_t b = it->second.guest_begin;
      if (it->second.guest_size && b < end &&
          begin < b + it->second.guest_size) {
        it = attr_small_cache.erase(it);
        ++r54_small_inval;
      } else {
        ++it;
      }
    }
    // Rodada45: memo attr/index sobreposto cai (conservador).
    for (auto it = attr_memo.begin(); it != attr_memo.end();) {
      const uint64_t b = it->second.guest_begin;
      if (it->second.guest_size && b < end &&
          begin < b + it->second.guest_size) {
        it = attr_memo.erase(it);
        ++attr_memo_inval;
      } else {
        ++it;
      }
    }
    for (auto it = index_memo.begin(); it != index_memo.end();) {
      const uint64_t b = it->second.guest_begin;
      if (it->second.guest_size && b < end &&
          begin < b + it->second.guest_size) {
        it = index_memo.erase(it);
        ++idx_memo_inval;
      } else {
        ++it;
      }
    }
    // Rodada45: idem p/ o cache de indices (conservador, stash
    // mode2 incluso; custo e so um miss).
    for (auto& shape_entries : index_cache) {
      auto& entries = shape_entries.second;
      for (size_t i = 0; i < entries.size();) {
        const auto& entry = entries[i];
        if (entry.guest_size &&
            uint64_t(entry.guest_begin) < end &&
            begin < uint64_t(entry.guest_begin) + entry.guest_size) {
          if (entry.data)
            index_cache_bytes -= uint64_t(entry.data->size()) * 4;
          entries.erase(entries.begin() + i);
          ++idx_inval;
        } else {
          ++i;
        }
      }
    }
  }
  void tex_cache_maybe_log() {
    if (++tex_log_n % (r34b_verify() ? 1000 : 6000) != 0) return;
    std::fprintf(stderr,
        "TEX_CACHE hit=%llu miss=%llu bypass=%llu entries=%zu MB=%llu "
        "evict=%llu inval=%llu shader_hit=%llu shader_miss=%llu "
        "r34b[memo_hit=%llu reval=%llu volatile=%llu verify_ok=%llu "
        "verify_mismatch=%llu inval_skipped=%llu bypass_fp=%llu "
        "bypass_read=%llu unreadable_pg=%llu memo_entries=%zu]\n",
        (unsigned long long)tex_hit, (unsigned long long)tex_miss,
        (unsigned long long)tex_bypass, tex_cache.size(),
        (unsigned long long)(tex_cache_bytes >> 20),
        (unsigned long long)tex_evict, (unsigned long long)tex_inval,
        (unsigned long long)shader_hit, (unsigned long long)shader_miss,
        (unsigned long long)memo_hit, (unsigned long long)memo_reval,
        (unsigned long long)memo_volatile_n,
        (unsigned long long)memo_verify_ok,
        (unsigned long long)memo_verify_mismatch,
        (unsigned long long)inval_skipped,
        (unsigned long long)bypass_footprint,
        (unsigned long long)bypass_readfail, (unsigned long long)hash_unreadable_pages, hash_memo.size());
    std::fprintf(stderr,
        "R36_CACHE texfp[hit=%llu miss=%llu reval=%llu volatile=%llu "
        "verify_ok=%llu verify_mismatch=%llu shapes=%zu] "
        "ssbo[hit=%llu miss=%llu reval=%llu volatile=%llu "
        "verify_ok=%llu verify_mismatch=%llu shapes=%zu MB=%llu]\n",
        (unsigned long long)texfp_hit, (unsigned long long)texfp_miss,
        (unsigned long long)texfp_reval,
        (unsigned long long)texfp_volatile_n,
        (unsigned long long)texfp_verify_ok,
        (unsigned long long)texfp_verify_mismatch, tex_fp.size(),
        (unsigned long long)ssbo_hit, (unsigned long long)ssbo_miss,
        (unsigned long long)ssbo_reval,
        (unsigned long long)ssbo_volatile_n,
        (unsigned long long)ssbo_verify_ok,
        (unsigned long long)ssbo_verify_mismatch, ssbo_cache.size(),
        (unsigned long long)(ssbo_cache_bytes >> 20));
  }
  // Rodada31 frente A: alias resolve->textura host. Registro no
  // prepare do resolve (dest/pitch/height/fmt/endian/swap); fetch
  // cuja base == dest e geometria casa pula hash+decode e marca
  // host_alias_key (o sink registra a fonte RT no renderer e pula
  // readback/writeback). F1_R31A_ALIAS=1 liga; censo sempre conta
  // fetch em dest de resolve (F1_DIAG_TIMING imprime).
  static bool alias_on() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R31A_ALIAS");
      return e && std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  struct ResolveAlias {
    uint32_t pitch = 0, height = 0, format = 0;
    Endian endian = Endian::kNone;
    bool swap = false;
  };
  std::unordered_map<uint32_t, ResolveAlias> resolve_aliases;
  // Rodada33 frente B: stash decoded linear compartilhado com a
  // integracao (put_rect no sink_resolve, lookup aqui no prepare).
  std::shared_ptr<ResolveStash> stash;
  uint64_t stash_log_n = 0;
  // r50a frente A: tex_stash prepare (F1_R50_TEX_STASH_FAST=0 =
  // legado: footprint calculado 2x no miss + vector novo por tex).
  static bool r50_tex_fast() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R50_TEX_STASH_FAST");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  // r52a frente A: tex_key/tex_stash steady (r51int @144k draws:
  // tex_stash=369ms/81k tex, tex_key=467ms, tex_hit=63k,
  // memo_hit=50,6k, texfp_hit=9,3k, hash_calls=108). Cortes exatos
  // + cache por tf_index na MESMA janela do memo r34 (16 hits /
  // 4096 draws desde a revalidacao por fingerprint/hash; popula so
  // em ponto de revalidacao, nunca em memo hit, p/ nao dobrar a
  // janela). Hit por tf pula footprint+memo find+fingerprint+
  // tex_cache find; stash lookup/hook e sync_overlapping (com as
  // regions guardadas, deterministicas da fetch) continuam.
  // Rollback F1_R52_TEX_FAST=0 (legado byte a byte).
  static bool r52_tex_fast() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R52_TEX_FAST");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  struct R52TfTex {
    bool valid = false;
    uint32_t narrow_dw[8] = {};
    uint64_t content_key = 0;
    std::shared_ptr<const DecodedTextureRgba8> decoded;
    GuestRegion regions[2] = {};
    uint32_t regions_n = 0;
    uint64_t last_validate_draw = 0;
    uint32_t hits_since_validate = 0;
    uint32_t stable = 0, changes = 0;  // r54d
    uint64_t bytes = 0;  // r54d v2 pin accounting
  };
  // 4 vias por tf: 1 via thrashava (populate=7k, hit=7,1k,
  // expire=2k @120k on3; tf alterna texturas entre draws).
  R52TfTex r52_tf_tex[32][16];  // r54d v2 (vias via env, teto 16)
  static uint32_t r54_tf_ways() {
    static const uint32_t v = [] {
      const char* e = std::getenv("F1_R54_TF_WAYS");
      long n = e ? std::atol(e) : 16;
      return uint32_t(n <= 4 ? 4 : n <= 8 ? 8 : 16);
    }();
    return v;
  }
  static uint32_t r52_tf_slot(const uint32_t narrow_dw[8]) {
    uint64_t h = 0x243f6a8885a308d3ull;
    for (int i = 0; i < 8; ++i) h = hash_mix64(h, narrow_dw[i]);
    return uint32_t(h & (r54_tf_ways() - 1));
  }
  uint64_t r54_tf_pinned_bytes = 0, r54_tf_pop_skip_cap = 0;
  uint64_t r52_tf_hit = 0, r52_tf_expire = 0, r52_tf_populate = 0;
  // r54d: ver vm-test/r54d/instrument.py. Rollback =0 cada.
  static bool r54_tf_memo_populate() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_TF_MEMO_POPULATE");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  static bool r54_tf_stable_window() {
    static const bool on = [] {
      const char* e = std::getenv("F1_R54_TF_STABLE_WINDOW");
      return !e || std::strcmp(e, "0") != 0;
    }();
    return on;
  }
  bool r54_tf_window_ok(const R52TfTex& e, uint64_t now_draw) const {
    const bool stable = r54_tf_stable_window() && e.stable >= 2;
    const uint32_t hits_lim = stable ? 64 : r34b_reval_hits();
    const uint64_t draws_lim = stable ? 16384 : 4096;
    return e.hits_since_validate < hits_lim &&
           now_draw - e.last_validate_draw <= draws_lim;
  }
  uint64_t r54_tf_memo_pop = 0, r54_tf_stable_serve = 0,
           r54_tf_expire_hits = 0, r54_tf_expire_draws = 0,
           r54_tf_slot_mismatch = 0, r54_tf_no_entry = 0;
  static void r52_narrow_dw(const TextureFetchConstant& tc,
                            uint32_t narrow_dw[8]) {
    narrow_dw[0] = tc.base_address;
    narrow_dw[1] = tc.mip_address;
    narrow_dw[2] = tc.format | (uint32_t(tc.endian) << 8) |
                   (tc.tiled ? 1u << 16 : 0) |
                   (tc.stacked ? 1u << 17 : 0) |
                   (tc.packed_mips ? 1u << 18 : 0) |
                   (tc.num_format_int ? 1u << 19 : 0) |
                   (uint32_t(tc.mip_max) << 20) |
                   (uint32_t(tc.dimension) << 24);
    narrow_dw[3] = tc.width;
    narrow_dw[4] = tc.height;
    narrow_dw[5] = tc.pitch_pixels;
    narrow_dw[6] = tc.depth_or_stack;
    narrow_dw[7] = tc.sign[0] | (tc.sign[1] << 2) | (tc.sign[2] << 4) |
                   (tc.sign[3] << 6) |
                   (uint32_t(tc.exp_adjust & 0x3f) << 8);
  }
  void stash_maybe_log() {
    if (!stash || !diag_timing() || ++stash_log_n % 2000 != 0) return;
    const auto& st = stash->stats();
    std::fprintf(stderr,
        "R32B_STASH mode=%d put=%llu hit=%llu miss_no_entry=%llu "
        "miss_incomplete=%llu miss_mismatch=%llu reasons[dims=%llu fmt=%llu "
        "endian=%llu tiled=%llu mip=%llu sign=%llu dim=%llu] entries=%zu "
        "MB=%llu evict=%llu inval=%llu reset=%llu sync=%llu sync_px=%llu "
        "sync_cause[mismatch=%llu overlap=%llu evict=%llu] "
        "r50_scan[calls=%llu visited=%llu dirty=%d]\n",
        stash->mode(), (unsigned long long)st.put,
        (unsigned long long)st.hit,
        (unsigned long long)st.miss_no_entry,
        (unsigned long long)st.miss_incomplete,
        (unsigned long long)st.miss_mismatch,
        (unsigned long long)st.mismatch_reason[3],
        (unsigned long long)st.mismatch_reason[4],
        (unsigned long long)st.mismatch_reason[5],
        (unsigned long long)st.mismatch_reason[6],
        (unsigned long long)st.mismatch_reason[7],
        (unsigned long long)st.mismatch_reason[8],
        (unsigned long long)st.mismatch_reason[9], stash->entries(),
        (unsigned long long)(stash->bytes() >> 20),
        (unsigned long long)st.evict, (unsigned long long)st.invalidate,
        (unsigned long long)st.reset, (unsigned long long)st.sync,
        (unsigned long long)st.sync_px,
        (unsigned long long)st.sync_cause[0],
        (unsigned long long)st.sync_cause[1],
        (unsigned long long)st.sync_cause[2],
        (unsigned long long)st.sync_scan_calls,
        (unsigned long long)st.sync_scan_visited,
        stash->has_dirty() ? 1 : 0);
  }
  uint64_t alias_fetch_match = 0, alias_fetch_mismatch = 0,
           alias_used = 0, alias_log_n = 0;
  void alias_maybe_log() {
    if (!diag_timing() || ++alias_log_n % 6000 != 0) return;
    std::fprintf(stderr,
        "R31A_ALIAS dests=%zu fetch_match=%llu fetch_mismatch=%llu "
        "used=%llu\n",
        resolve_aliases.size(),
        (unsigned long long)alias_fetch_match,
        (unsigned long long)alias_fetch_mismatch,
        (unsigned long long)alias_used);
  }
  // Rodada19: cache de tradução de shader por hash do ucode + opções
  // (translate_ms=2,1s/84k draws no censo r19a; VS+PS retraduzidos a
  // cada draw). Só sucessos; erro continua erro nomeado a cada draw.
  std::unordered_map<uint64_t, std::shared_ptr<const TranslatedShader>>
      shader_cache;
  uint64_t shader_hit = 0, shader_miss = 0;

  // ---- r50 frente B: cache de translate persistente (opt-in path)
  // Legado: shader_cache em memoria cap 256 com clear() total ao
  // encher (r49: shader_miss=2416, translate_ms=225/162k prepare;
  // modulos distintos ~155). Cap sobe p/ 4096 default
  // (F1_R50_SHADER_ENTRIES=256 = rollback do cap) e, com
  // F1_R50_TRANSLATE_CACHE_PATH=<arquivo>, cada miss anexa o
  // TranslatedShader serializado (append-only, checksum por
  // registro, cauda truncada/corrompida e cortada no load) e o
  // proximo run carrega tudo antes do 1o lookup.
  // Rollback: F1_R50_TRANSLATE_CACHE=0 ou sem path (so memoria).
  // Rodada56: header formato v2 grava kShaderTranslatorVersion no
  // campo res; load com formato/versao diferente (incl. arquivo v1
  // pre-r56) INVALIDA o arquivo (trunca p/ 0, recomeca limpo, appends
  // voltam a funcionar) em vez de servir SPIR-V de tradutor velho ou
  // travar o cache p/ sempre (broken). Magic estranho continua
  // broken=1 sem tocar no arquivo (nao e nosso). Chave = hash do
  // ucode + stage + todas as ShaderTranslateOptions (translate_cached).
  bool r50_tr_loaded = false, r50_tr_broken = false;
  std::unordered_set<uint64_t> r50_tr_disk_keys;
  std::vector<uint8_t> r50_tr_buf; uint64_t r50_tr_buf_n = 0;
  uint64_t r50_tr_disk_hit = 0, r50_tr_appended = 0, r50_tr_load_ns = 0,
           r50_tr_save_ns = 0, r50_tr_loaded_n = 0, r50_tr_spirv_B = 0;
  static const char* r50_tr_path() {
    static const char* p = [] {
      const char* e = std::getenv("F1_R50_TRANSLATE_CACHE");
      if (e && std::strcmp(e, "0") == 0) return (const char*)nullptr;
      const char* path = std::getenv("F1_R50_TRANSLATE_CACHE_PATH");
      return (path && *path) ? path : (const char*)nullptr;
    }();
    return p;
  }
  static size_t r50_shader_cap() {
    static const size_t v = [] {
      const char* e = std::getenv("F1_R50_SHADER_ENTRIES");
      long n = e ? std::atol(e) : 4096;
      if (n < 16) n = 16;
      if (n > 65536) n = 65536;
      return size_t(n);
    }();
    return v;
  }
  static uint32_t r50_fnv(const uint8_t* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) { h ^= p[i]; h *= 16777619u; }
    return h;
  }
  void r50_tr_load() {
    r50_tr_loaded = true;
    const char* path = r50_tr_path();
    if (!path) return;
    const int64_t t0 = now_ns();
    std::vector<uint8_t> data;
    if (FILE* f = std::fopen(path, "rb")) {
      std::fseek(f, 0, SEEK_END);
      const long n = std::ftell(f);
      std::fseek(f, 0, SEEK_SET);
      if (n > 0 && n <= long(256ull << 20)) {
        data.resize(size_t(n));
        if (std::fread(data.data(), 1, data.size(), f) != data.size())
          data.clear();
      }
      std::fclose(f);
    }
    size_t valid_end = 0;
    const char* reject = nullptr;
    bool invalidate = false;  // r56: truncar e recomecar (nao broken)
    if (data.size() >= 16) {
      uint64_t magic; uint32_t ver, res;
      std::memcpy(&magic, data.data(), 8);
      std::memcpy(&ver, data.data() + 8, 4);
      std::memcpy(&res, data.data() + 12, 4);
      if (magic != 0x30355254543146ull /*"F1TR50\0\0" LE*/)
        reject = "header";
      else if (ver != 2 || res != kShaderTranslatorVersion) {
        reject = "translator-version";
        invalidate = true;
      } else valid_end = 16;
    } else if (!data.empty()) {
      reject = "short";  // header truncado (kill no 1o append): recomeca
      invalidate = true;
    }
    size_t off = valid_end;
    while (!reject && off + 16 <= data.size()) {
      uint64_t key; uint32_t len, cks;
      std::memcpy(&key, data.data() + off, 8);
      std::memcpy(&len, data.data() + off + 8, 4);
      std::memcpy(&cks, data.data() + off + 12, 4);
      if (len > (4u << 20) || off + 16 + len > data.size() ||
          r50_fnv(data.data() + off + 16, len) != cks)
        break;  // cauda truncada/corrompida: corta abaixo
      const uint8_t* p = data.data() + off + 16;
      const uint8_t* end = p + len;
      auto rd32 = [&](uint32_t& v) {
        if (end - p < 4) return false;
        std::memcpy(&v, p, 4); p += 4; return true;
      };
      auto rd64 = [&](uint64_t& v) {
        if (end - p < 8) return false;
        std::memcpy(&v, p, 8); p += 8; return true;
      };
      TranslatedShader sh;
      uint32_t stage = 0, flags = 0, n = 0;  // r54int: uninit em cauda truncada
      bool ok = rd32(stage) && stage <= 1 &&
                rd32(sh.interpolator_mask) &&
                rd32(sh.color_export_mask) && rd32(flags) &&
                rd64(sh.ucode_hash);
      sh.stage = ShaderStage(stage);
      sh.writes_position = flags & 1;
      sh.writes_depth = flags & 2;
      sh.uses_bool_loop_constants = flags & 4;
      sh.alu_const_dynamic = flags & 8;
      for (int i = 0; ok && i < 4; ++i) ok = rd64(sh.alu_const_used[i]);
      ok = ok && rd32(n) && n >= 5 && n <= (1u << 20) &&
           end - p >= ptrdiff_t(n) * 4;
      if (ok) {
        auto spirv = std::make_shared<std::vector<uint32_t>>(n);
        std::memcpy(spirv->data(), p, n * 4); p += n * 4;
        ok = (*spirv)[0] == 0x07230203u;
        sh.spirv = spirv;
      }
      auto rd_fetches = [&](auto& vec) {
        uint32_t cnt;
        if (!rd32(cnt) || cnt > 256) return false;
        for (uint32_t i = 0; i < cnt; ++i) {
          typename std::decay_t<decltype(vec)>::value_type use;
          uint32_t v[9];
          for (int j = 0; j < 9; ++j) if (!rd32(v[j])) return false;
          use.fetch.vf_index = v[0]; use.fetch.format = v[1];
          use.fetch.exp_adjust = int32_t(v[2]);
          use.fetch.is_signed = v[3] != 0;
          use.fetch.is_normalized = v[4] != 0;
          use.fetch.stride_dwords = v[5];
          use.fetch.offset_dwords = int32_t(v[6]);
          use.fetch.dest_swizzle = v[7]; use.location = v[8];
          vec.push_back(use);
        }
        return true;
      };
      // SsboFetchUse tem binding no lugar de location: mesmo layout.
      ok = ok && rd_fetches(sh.vertex_fetches);
      if (ok) {
        uint32_t cnt;
        ok = rd32(cnt) && cnt <= 256;
        for (uint32_t i = 0; ok && i < cnt; ++i) {
          SsboFetchUse use; uint32_t v[9];
          for (int j = 0; j < 9; ++j) ok = ok && rd32(v[j]);
          if (!ok) break;
          use.fetch.vf_index = v[0]; use.fetch.format = v[1];
          use.fetch.exp_adjust = int32_t(v[2]);
          use.fetch.is_signed = v[3] != 0;
          use.fetch.is_normalized = v[4] != 0;
          use.fetch.stride_dwords = v[5];
          use.fetch.offset_dwords = int32_t(v[6]);
          use.fetch.dest_swizzle = v[7]; use.binding = v[8];
          sh.ssbo_fetches.push_back(use);
        }
      }
      if (ok) {
        uint32_t cnt;
        ok = rd32(cnt) && cnt <= 256;
        for (uint32_t i = 0; ok && i < cnt; ++i) {
          TextureFetchUse use;
          ok = rd32(use.tf_index) && rd32(use.binding);
          if (ok) sh.texture_fetches.push_back(use);
        }
      }
      if (!ok || p != end) break;
      r50_tr_spirv_B += sh.spirv->size() * 4;
      r50_tr_disk_keys.insert(key);
      shader_cache[key] =
          std::make_shared<const TranslatedShader>(std::move(sh));
      ++r50_tr_loaded_n;
      off += 16 + len;
      valid_end = off;
    }
    if (invalidate) {
      // r56: versao velha/header truncado = arquivo nosso descartavel.
      // Trunca p/ 0; o proximo flush escreve header v2 novo.
      if (FILE* f = std::fopen(path, "wb")) std::fclose(f);
      else r50_tr_broken = true;
      valid_end = 0;
    } else if (reject) {
      r50_tr_broken = true;  // nao anexa em arquivo de outro formato
    } else if (valid_end < data.size()) {
      // corta cauda invalida p/ appends futuros serem alcancaveis
      if (FILE* f = std::fopen(path, "r+b")) {
        if (::ftruncate(::fileno(f), long(valid_end)) != 0)
          r50_tr_broken = true;
        std::fclose(f);
      } else r50_tr_broken = true;
      reject = "tail-truncated";
    }
    r50_tr_load_ns = uint64_t(now_ns() - t0);
    std::fprintf(stderr,
        "R50_TRANSLATE_CACHE loaded=%llu bytes=%zu valid=%zu "
        "spirv_KB=%llu load_ms=%llu reject=%s broken=%d cap=%zu "
        "translator_version=%u warmup=%d\n",
        (unsigned long long)r50_tr_loaded_n, data.size(), valid_end,
        (unsigned long long)(r50_tr_spirv_B / 1024),
        (unsigned long long)(r50_tr_load_ns / 1000000),
        reject ? reject : "-", r50_tr_broken ? 1 : 0, r50_shader_cap(),
        kShaderTranslatorVersion, shader_warmup_enabled() ? 1 : 0);
    if (shader_warmup_enabled()) {
      // Publica os shaders conhecidos p/ o renderer pre-compilar
      // modulos/pipelines no attach (antes do guest).
      std::vector<TranslatedShader> snapshot;
      snapshot.reserve(shader_cache.size());
      for (const auto& [k, v] : shader_cache) snapshot.push_back(*v);
      r56_publish_snapshot(std::move(snapshot));
    }
  }
  // r56: flush do batch pendente (shutdown/destrutor; kill perde a
  // cauda <32 como antes, proximo run retraduz e re-anexa).
  void r50_tr_flush() {
    const char* path = r50_tr_path();
    if (!path || r50_tr_broken || r50_tr_buf.empty()) return;
    const int64_t t0 = now_ns();
    bool ok = false;
    if (FILE* f = std::fopen(path, "ab")) {
      std::fseek(f, 0, SEEK_END);
      if (std::ftell(f) == 0) {
        const uint64_t magic = 0x30355254543146ull;
        const uint32_t ver = 2, res = kShaderTranslatorVersion;
        ok = std::fwrite(&magic, 8, 1, f) == 1 &&
             std::fwrite(&ver, 4, 1, f) == 1 &&
             std::fwrite(&res, 4, 1, f) == 1;
      } else ok = true;
      ok = ok && std::fwrite(r50_tr_buf.data(), 1, r50_tr_buf.size(),
                             f) == r50_tr_buf.size();
      ok = (std::fclose(f) == 0) && ok;
    }
    if (!ok) r50_tr_broken = true;
    r50_tr_buf.clear();
    r50_tr_buf_n = 0;
    r50_tr_save_ns += uint64_t(now_ns() - t0);
  }
  void r50_tr_append(uint64_t key, const TranslatedShader& sh) {
    const char* path = r50_tr_path();
    if (!path || r50_tr_broken || !sh.spirv) return;
    const int64_t t0 = now_ns();
    std::vector<uint8_t> payload;
    auto w32 = [&](uint32_t v) {
      const size_t at = payload.size(); payload.resize(at + 4);
      std::memcpy(payload.data() + at, &v, 4);
    };
    auto w64 = [&](uint64_t v) {
      const size_t at = payload.size(); payload.resize(at + 8);
      std::memcpy(payload.data() + at, &v, 8);
    };
    w32(uint32_t(sh.stage)); w32(sh.interpolator_mask);
    w32(sh.color_export_mask);
    w32((sh.writes_position ? 1 : 0) | (sh.writes_depth ? 2 : 0) |
        (sh.uses_bool_loop_constants ? 4 : 0) |
        (sh.alu_const_dynamic ? 8 : 0));
    w64(sh.ucode_hash);
    for (int i = 0; i < 4; ++i) w64(sh.alu_const_used[i]);
    w32(uint32_t(sh.spirv->size()));
    for (uint32_t w : *sh.spirv) w32(w);
    auto w_fetches = [&](const auto& vec, auto loc) {
      w32(uint32_t(vec.size()));
      for (const auto& use : vec) {
        w32(use.fetch.vf_index); w32(use.fetch.format);
        w32(uint32_t(use.fetch.exp_adjust));
        w32(use.fetch.is_signed ? 1 : 0);
        w32(use.fetch.is_normalized ? 1 : 0);
        w32(use.fetch.stride_dwords);
        w32(uint32_t(use.fetch.offset_dwords));
        w32(use.fetch.dest_swizzle); w32(loc(use));
      }
    };
    w_fetches(sh.vertex_fetches,
              [](const VertexFetchUse& u) { return u.location; });
    w_fetches(sh.ssbo_fetches,
              [](const SsboFetchUse& u) { return u.binding; });
    w32(uint32_t(sh.texture_fetches.size()));
    for (const auto& use : sh.texture_fetches) {
      w32(use.tf_index); w32(use.binding);
    }
    // Batch: fopen/fclose por registro custava ~1,7ms (smoke r50:
    // save 159ms/93) > o translate que ele economiza. Acumula e
    // flush a cada 32 registros ou 256KB; cauda <32 perde no kill
    // (proximo run retraduz e re-anexa, duplicado inofensivo).
    const uint32_t len = uint32_t(payload.size());
    const uint32_t cks = r50_fnv(payload.data(), payload.size());
    const size_t at = r50_tr_buf.size();
    r50_tr_buf.resize(at + 16 + payload.size());
    std::memcpy(r50_tr_buf.data() + at, &key, 8);
    std::memcpy(r50_tr_buf.data() + at + 8, &len, 4);
    std::memcpy(r50_tr_buf.data() + at + 12, &cks, 4);
    std::memcpy(r50_tr_buf.data() + at + 16, payload.data(),
                payload.size());
    ++r50_tr_appended;
    r50_tr_save_ns += uint64_t(now_ns() - t0);
    if (++r50_tr_buf_n >= 32 || r50_tr_buf.size() >= (256u << 10))
      r50_tr_flush();
  }
  bool translate_cached(ShaderStage stage,
                        const std::vector<uint32_t>& ucode,
                        TranslatedShader& out, std::string& error,
                        const ShaderTranslateOptions& options = {}) {
    if (!shader_cache_on())
      return translate_shader(stage, ucode, out, error, options);
    FastHash hash;
    hash.add(reinterpret_cast<const uint8_t*>(ucode.data()),
             ucode.size() * 4);
    uint64_t key = hash.finish();
    key = hash_mix64(key, uint64_t(stage) + 1);
    key = hash_mix64(key, options.screen_space_xy ? 1 : 0);
    key = hash_mix64(key, options.screen_space_w0 ? 1 : 0);
    key = hash_mix64(key, options.ps_zero_interpolators);
    key = hash_mix64(key, options.ps_param_gen ? 1 : 0);
    key = hash_mix64(key, options.ps_gamma_encode ? 1 : 0);
    key = hash_mix64(key, options.ps_gamma_inverse ? 1 : 0);
    key = hash_mix64(key, options.ps_force_magenta ? 1 : 0);
    key = hash_mix64(key, options.ps_force_white ? 1 : 0);
    key = hash_mix64(key, uint64_t(options.ps_force_interp + 1));
    {
      uint32_t bits;
      std::memcpy(&bits, &options.ps_color_scale, 4);
      key = hash_mix64(key, bits);
    }
    for (int i = 0; i < 2; ++i) {
      uint32_t bits;
      std::memcpy(&bits, &options.xy_scale[i], 4);
      key = hash_mix64(key, bits);
      std::memcpy(&bits, &options.xy_offset[i], 4);
      key = hash_mix64(key, bits);
    }
    if (!r50_tr_loaded) r50_tr_load();
    auto it = shader_cache.find(key);
    if (it != shader_cache.end()) {
      ++shader_hit;
      if (r50_tr_disk_keys.count(key)) ++r50_tr_disk_hit;
      out = *it->second;
      return true;
    }
    ++shader_miss;
    if (!translate_shader(stage, ucode, out, error, options)) return false;
    r50_tr_append(key, out);
    if (shader_cache.size() >= r50_shader_cap()) shader_cache.clear();
    shader_cache.emplace(
        key, std::make_shared<const TranslatedShader>(out));
    return true;
  }

  uint32_t reg_read(uint32_t index) const {
    // Censo 1a run: reg_flat=7062 vs legacy=3,13M @60k draws --
    // state/fetch leem do CP (type-0), overlay quase nunca tem o
    // reg; o custo era o unordered_map::find por leitura. Flat
    // espelha o map exato p/ <64K (toda escrita via reg_write,
    // clear limpa os dois): miss no bitmap = CP direto, sem find.
    if (r51_state_fast() && index < 65536) {
      if ((overlay_flat_valid[index >> 6] >> (index & 63)) & 1ull) {
        ++r51_reg_flat_hit;
        return overlay_flat[index];
      }
      ++r51_reg_legacy;
      return read_reg ? read_reg(index) : 0;
    }
    ++r51_reg_legacy;
    if (overlay_map_on()) {
      auto it = overlay_map.find(index);
      if (it != overlay_map.end()) return it->second;
    } else {
      for (auto it = overlay.rbegin(); it != overlay.rend(); ++it)
        if (it->first == index) return it->second;
    }
    return read_reg ? read_reg(index) : 0;
  }
  void reg_write(uint32_t index, uint32_t value) {
    overlay.emplace_back(index, value);
    overlay_map[index] = value;
    if (index < 65536) {
      overlay_flat[index] = value;
      overlay_flat_valid[index >> 6] |= 1ull << (index & 63);
    }
    if (index >= reg::kAluConstantBase &&
        index < reg::kAluConstantBase + 2048) {
      const uint32_t i = index - reg::kAluConstantBase;
      alu_mirror[i] = value;
      alu_mirror_valid[i / 64] |= 1ull << (i % 64);
    } else if (index >= reg::kBoolConstantBase &&
               index < reg::kBoolConstantBase + 8) {
      const uint32_t i = index - reg::kBoolConstantBase;
      bool_loop_mirror[i] = value;
      bool_loop_valid |= 1ull << i;
    } else if (index >= reg::kLoopConstantBase &&
               index < reg::kLoopConstantBase + 32) {
      const uint32_t i = 8 + (index - reg::kLoopConstantBase);
      bool_loop_mirror[i] = value;
      bool_loop_valid |= 1ull << i;
    }
    if (overlay.size() > 65536) {  // compacta mantendo o mais recente
      std::vector<std::pair<uint32_t, uint32_t>> kept;
      for (auto it = overlay.rbegin(); it != overlay.rend(); ++it) {
        bool seen = false;
        for (const auto& k : kept) if (k.first == it->first) seen = true;
        if (!seen) kept.push_back(*it);
      }
      std::reverse(kept.begin(), kept.end());
      overlay = std::move(kept);
    }
  }
  ReadRegister reader() {
    return [this](uint32_t i) { return reg_read(i); };
  }

  bool load_shader(uint32_t type, std::vector<uint32_t> ucode,
                  std::string& error, uint32_t address = 0,
                  const char* source = "?") {
    // Diagnóstico rodada11: IM_LOAD distinto (dedup por type/addr/size/hash)
    // com primeiros dwords já bswap — p/ ver se o CF está onde lemos.
    if (std::getenv("F1_DIAG_SHADER")) {
      uint64_t h = 1469598103934665603ull;
      for (uint32_t w : ucode) { h ^= w; h *= 1099511628211ull; }
      static std::set<uint64_t> seen;
      const uint64_t key = h ^ (uint64_t(type) << 56) ^ address;
      if (seen.insert(key).second) {
        std::fprintf(stderr,
            "DIAG_SHADER %s type=%u addr=0x%08x size_dwords=%zu hash=%016llx "
            "sq_program_cntl=0x%08x ms=%lld first:",
            source, type, address, ucode.size(),
            (unsigned long long)h, reg_read(reg::kSqProgramCntl),
            (long long)diag_now_ms());
        for (size_t i = 0; i < ucode.size() && i < 12; ++i)
          std::fprintf(stderr, " %08x", ucode[i]);
        std::fprintf(stderr, "\n");
        // Scan ±512KB: onde está um CF que traduz? (endereço errado?)
        if (address && type <= 1 && ucode.size() >= 6 &&
            std::getenv("F1_DIAG_SHADER_SCAN")) {
          TranslatedShader trial; std::string terr;
          const bool self_ok = translate_shader(
              type == 0 ? ShaderStage::kVertex : ShaderStage::kPixel,
              ucode, trial, terr);
          std::fprintf(stderr, "DIAG_SHADER_SCAN addr=0x%08x self_ok=%d %s\n",
                       address, self_ok ? 1 : 0, terr.c_str());
          if (!self_ok) {
            const int32_t kRange = std::getenv("F1_DIAG_SHADER_SCAN_RANGE")
                ? int32_t(std::strtol(std::getenv("F1_DIAG_SHADER_SCAN_RANGE"), nullptr, 0))
                : 512 * 1024;
            const uint32_t base = address - kRange;
            std::vector<std::byte> buf(size_t(2 * kRange));
            std::vector<char> valid(size_t(2 * kRange / 4096), 0);
            for (size_t pg = 0; pg < valid.size(); ++pg) {
              std::span<std::byte> page(buf.data() + pg * 4096, 4096);
              valid[pg] = read_guest(base + uint32_t(pg * 4096), page) ? 1 : 0;
            }
            int found = 0;
            for (int32_t delta = -kRange; delta < kRange && found < 8; delta += 4) {
              const size_t off = size_t(delta + kRange);
              if (off + ucode.size() * 4 > buf.size()) continue;
              if (!valid[off / 4096]) continue;
              std::vector<uint32_t> cand(ucode.size());
              for (size_t i = 0; i < cand.size(); ++i) {
                uint32_t v; std::memcpy(&v, buf.data() + off + i * 4, 4);
                cand[i] = __builtin_bswap32(v);
              }
              const uint32_t cf_op = (cand[1] >> 12) & 0xF;
              if (cf_op < 1 || cf_op > 6) continue;
              if ((cand[0] & 0xFFF) >= cand.size() / 3) continue;
              TranslatedShader t2; std::string e2;
              if (translate_shader(type == 0 ? ShaderStage::kVertex
                                             : ShaderStage::kPixel,
                                   cand, t2, e2)) {
                std::fprintf(stderr,
                    "DIAG_SHADER_SCAN_FOUND addr=0x%08x delta=%d first: %08x %08x %08x\n",
                    address, delta, cand[0], cand[1], cand[2]);
                ++found;
              }
            }
            std::fprintf(stderr, "DIAG_SHADER_SCAN_DONE addr=0x%08x found=%d\n",
                         address, found);
          }
        }
      }
    }
    if (type == 0) { vs_ucode = std::move(ucode); have_vs = true; return true; }
    if (type == 1) { ps_ucode = std::move(ucode); have_ps = true; return true; }
    error = "IM_LOAD tipo de shader invalido: " + std::to_string(type);
    return false;
  }

  bool prepare(const DrawPacket& packet, PreparedDraw& out,
               std::string& error) {
    const int64_t t0 = diag_timing() ? now_ns() : 0;
    out = PreparedDraw{};
    // Rodada45: buffers do pool (capacidade do draw anterior;
    // conteudo limpo aqui, preenchido abaixo ou fica vazio em
    // stub/resolve/auto-index como no legado).
    if (r56a_pool()) {
      auto take = [this](auto& pool, auto& v) {
        if (!pool.empty() || pool.capacity() > 0) ++r56a_pool_reuse;
        v = std::move(pool);
        v.clear();
      };
      take(pool_vertex_keys, out.vertex_keys);
      take(pool_vertex_shared, out.vertex_shared);
      take(pool_ssbo_data, out.ssbo_data);
      take(pool_ssbo_sources, out.ssbo_sources);
      take(pool_ssbo_keys, out.ssbo_keys);
      take(pool_textures, out.textures);
    }
    if (r45_buf_pool()) {
      out.indices = std::move(pool_indices);
      out.indices.clear();
      // vertex_data fica VAZIO (stub/resolve/erro = legado); os
      // buffers internos esperam no spare ate a secao de atributos.
      for (auto& inner : pool_vertex) {
        if (pool_vertex_spare.size() < 16)
          pool_vertex_spare.push_back(std::move(inner));
      }
      pool_vertex.clear();
    }
    out.packet = packet;
    if (r53_state_bulk()) {
      // r53b: 42 regs overlay-first numa leitura bulk + decode do
      // snapshot (mesmos decodes legados sobre os valores).
      const auto indices = draw_state_snapshot_indices();
      uint32_t values[42] = {};
      reg_read_bulk(indices, values);
      if (r53_verify()) {
        for (size_t i = 0; i < indices.size(); ++i)
          if (values[i] != reg_read(indices[i])) ++r53_verify_mismatch;
      }
      r53_unknown += decode_draw_state_snapshot(
          values, out.state, out.resolve, out.blends,
          out.color_info_raw);
    } else {
      out.state = decode_draw_state(reader());
      // Rodada13: snapshot overlay-first do resolve e do MRT. O sink
      // lia RB_COPY_*/RB_BLENDCONTROL1..3 direto do CP, mas escrita
      // via SET_CONSTANT tipo 4 (base 0x2000) só existe neste
      // overlay: CP=0, resolve dest=0 sempre, sem writeback.
      out.resolve = decode_resolve_state(reader());
      for (uint32_t i = 0; i < 4; ++i) {
        out.blends[i] = decode_blend_state(reader(), i, out.state.blend);
        out.color_info_raw[i] = reg_read(reg::kRbColorInfo + i);
      }
    }
    out.mrt_state_valid = true;
    const int64_t t1 = diag_timing() ? now_ns() : 0;
    if (t0) t_state_ns += uint64_t(t1 - t0);
    out.sequence = sequence;
    // Gates de estado (explícitos, sem fingir suporte).
    if (packet.viz_query & 0x100)
      { error = "draw condicional a viz query nao suportado"; return false; }
    if (out.state.surface.msaa_samples_log2 != 0 || out.state.raster.msaa_enable) {
      // MSAA guest >1x: host RT é 1x nesta fase; geometria renderiza sem
      // resolve multisample (o sink loga PM4_MSAA_1X_FALLBACK). Manter o
      // draw é melhor p/ menu do que pular a cena inteira.
    }
    if (out.state.surface.edram_mode == 6) {
      // Resolve EDRAM (RB_MODECONTROL=copy): não é draw de geometria — sem
      // shader/vfetch/textura p/ preparar. Entrega packet+estado ao sink
      // (edram_mode==6 é o marcador), que executa a cópia do host RT
      // conforme o snapshot RB_COPY_* em out.resolve (overlay-first).
      // Rodada19: writeback do resolve muta a textura guest destino;
      // invalida entradas do cache sobrepostas ao dest (hash de conteúdo
      // pegaria a mutação, isto cobre footprint estimado/packed tail).
      if (out.resolve.dest_address) {
        const uint64_t pitch = out.resolve.dest_pitch_pixels
                                   ? out.resolve.dest_pitch_pixels
                                   : 1280;
        const uint64_t height =
            out.resolve.copy_height ? out.resolve.copy_height : 720;
        tex_cache_invalidate_overlap(
            out.resolve.dest_address,
            std::min<uint64_t>(pitch * height * 4, 16ull << 20));
        // Rodada33 frente B: resolve em dest sobreposto invalida stash
        // de outro dest (mesmo dest = banda, acumula no put_rect).
        if (stash)
          stash->invalidate_overlap(out.resolve.dest_address,
                                    pitch * height * 4,
                                    out.resolve.dest_address);
        if (out.resolve.dest_format == 6 ||
            out.resolve.dest_format == 14) {
          ResolveAlias a;
          a.pitch = uint32_t(pitch);
          a.height = uint32_t(height);
          a.format = out.resolve.dest_format;
          a.endian = out.resolve.dest_endian;
          a.swap = out.resolve.dest_swap;
          resolve_aliases[out.resolve.dest_address] = a;
        }
      }
      return true;
    }
    if (out.state.vs_export_mode != 0) {
      error = "VS export mode " + std::to_string(out.state.vs_export_mode) +
              " (sprite/edge/kill/multipass) nao suportado";
      return false;
    }
    // param_gen (rodada25): r0 do PS = vPos via FragCoord.
    // color_exp_bias aplicado como escala no PS (ps_color_scale).
    // Alpha test fixo: estado (func/ref de RB_COLOR_CONTROL/RB_ALPHA_REF)
    // já vem decodificado em state.raster; o backend Vulkan injeta discard
    // no PS (apply_alpha_test_spirv). Alpha-to-mask com host RT 1x não tem
    // máscara p/ modular: aceito e ignorado, sink loga a degradação.
    if (!have_vs || !have_ps) {
      error = std::string("draw sem shader carregado (VS=") +
              (have_vs ? "ok" : "ausente") + " PS=" + (have_ps ? "ok" : "ausente") + ")";
      return false;
    }
    // Rodada44 frente A: stub nowrite p1 (ver r44_prep_nowrite_on).
    // Depois dos gates de viz/resolve/vs_export/sem-shader p/ o erro
    // legado desses casos nao mudar; antes de translate/const/
    // indice/atributo/textura, que e o custo que o corte economiza.
    // Erros de traducao/leitura de IB/textura de um p1 sem escrita
    // deixam de ser reportados (draw nao escreveria nada; no legado
    // era so log+skip, sem efeito guest).
    if (r44_prep_nowrite_on() && packet.prim_type == 1 &&
        packet.num_indices == 1 && packet.viz_query == 0 &&
        !out.state.depth_stencil.depth_write &&
        !out.state.depth_stencil.stencil_test &&
        !out.state.raster.alpha_to_mask &&
        out.blends[0].write_mask == 0 && out.blends[1].write_mask == 0 &&
        out.blends[2].write_mask == 0 && out.blends[3].write_mask == 0 &&
        !ucode_has_memexport(vs_ucode) &&
        !ucode_has_memexport(ps_ucode)) {
      out.vertex_count = 0;  // marcador de stub p/ o sink
      static uint64_t prep_cut_n = 0;
      if (++prep_cut_n == 1 || prep_cut_n % 6000 == 0)
        std::fprintf(stderr,
            "R44_PREP_CUT_NOWRITE n=%llu pitch=%u fmt=%u msaa=%u\n",
            (unsigned long long)prep_cut_n,
            out.state.surface.pitch_pixels,
            out.state.surface.color_format,
            out.state.surface.msaa_samples_log2);
      if (t0) t_prepare_ns += uint64_t(now_ns() - t0);
      return true;
    }
    const int64_t r49_tgate = diag_timing() ? now_ns() : 0;
    if (t0) r49_gate_ns += uint64_t(r49_tgate - t1);
    ShaderTranslateOptions vs_options;
    // Rodada18 frente B: vte=0x43f (w0_fmt=1, xy_fmt=0, enables de
    // viewport ligados) cobre DOIS casos medidos na VM: UI do loading
    // (VS sem vertex fetch, posicao gerada de constantes em screen
    // space — sem converter pixel->clip o logo some) e quad de video
    // YUV (VS com vertex fetch, a0=(-1,-1)..(1,1) NDC — converter
    // colapsa o triangulo fullscreen p/ ~2px e o video nunca aparece,
    // dump pos-draw = logo intacto mesmo sem depth test). Discriminador:
    // enables ligados + vertex fetch => oPos clip (viewport transform
    // do hardware); sem fetch => screen space. Sprite vte=0x400
    // (enables desligados, oPos screen) fica no caminho screen.
    // A decisao final e apos a 1a traducao (vertex_fetches), abaixo.
    if ((out.state.vtx_xy_fmt || out.state.vtx_w0_fmt) &&
        out.state.vport_x_scale != 0.0f &&
        out.state.vport_y_scale != 0.0f) {
      vs_options.screen_space_xy = true;
      vs_options.xy_scale[0] = out.state.vport_x_scale;
      vs_options.xy_scale[1] = out.state.vport_y_scale;
      vs_options.xy_offset[0] = out.state.vport_x_offset;
      vs_options.xy_offset[1] = out.state.vport_y_offset;
    }
    vs_options.screen_space_w0 = out.state.vtx_w0_fmt;
    const int64_t r49_tvs = diag_timing() ? now_ns() : 0;
    const bool r49_vs_ok = translate_cached(ShaderStage::kVertex, vs_ucode, out.vertex_shader, error,
                          vs_options);
    if (t0) r49_vs_ns += uint64_t(now_ns() - r49_tvs);
    if (!r49_vs_ok) {
      // Rodada 12: na falha do VS, dump das fetch constants (endereços de
      // textura/vértice do draw) p/ ver se referenciam a mesma região do
      // IM_LOAD (overlap superfície/shader).
      if (std::getenv("F1_DIAG_SHADER")) {
        static std::set<uint64_t> seen_fetch;
        uint64_t h = 1469598103934665603ull;
        for (uint32_t i = 0; i < 32 * 6; ++i) {
          h ^= reg_read(reg::kFetchConstantBase + i);
          h *= 1099511628211ull;
        }
        if (seen_fetch.insert(h).second) {
          std::fprintf(stderr, "DIAG_FETCH_ON_VS_FAIL ms=%lld prim=%u "
                               "num_indices=%u source=%u fetch:",
                       (long long)diag_now_ms(), packet.prim_type,
                       packet.num_indices, packet.source_select);
          for (uint32_t g = 0; g < 32; ++g) {
            const uint32_t d0 = reg_read(reg::kFetchConstantBase + g * 6);
            if (!d0) continue;
            std::fprintf(stderr, " [%u]=%08x %08x %08x %08x %08x %08x", g, d0,
                         reg_read(reg::kFetchConstantBase + g * 6 + 1),
                         reg_read(reg::kFetchConstantBase + g * 6 + 2),
                         reg_read(reg::kFetchConstantBase + g * 6 + 3),
                         reg_read(reg::kFetchConstantBase + g * 6 + 4),
                         reg_read(reg::kFetchConstantBase + g * 6 + 5));
          }
          std::fprintf(stderr, "\n");
        }
      }
      error = "VS: " + error; return false;
    }
    ShaderTranslateOptions ps_base_options;
    ps_base_options.ps_param_gen = out.state.param_gen;
    // Rodada28: F1_R28_FORCE_FROM=<sequence> limita magenta/white ao
    // menu (sequence>=250), sem perturbar loading/video.
    // Rodada40: env cacheado (getenv por draw no caminho quente).
    static const uint64_t force_from = [] {
      const char* e = std::getenv("F1_R28_FORCE_FROM");
      return e ? std::strtoull(e, nullptr, 10) : 0;
    }();
    static const bool force_magenta_env =
        std::getenv("F1_R25_FORCE_MAGENTA") != nullptr;
    static const bool force_white_env =
        std::getenv("F1_R25_FORCE_WHITE") != nullptr;
    static const int force_interp_env = [] {
      const char* e = std::getenv("F1_R28_FORCE_INTERP");
      return e ? std::atoi(e) : -1;
    }();
    ps_base_options.ps_force_magenta = force_magenta_env &&
        sequence >= force_from;
    ps_base_options.ps_force_white = force_white_env &&
        sequence >= force_from;
    if (force_interp_env >= 0 && sequence >= force_from)
      ps_base_options.ps_force_interp = force_interp_env;
    // Rodada35 gamma: fmt1 = 8_8_8_8_GAMMA EDRAM (encode na escrita).
    // F1_R35_GAMMA=1 par encode+decode sign3; =2 so encode
    // (discriminador); default off ate A/B de frame provar.
    {
      static const int gamma_mode = [] {
        const char* e = std::getenv("F1_R35_GAMMA");
        return e ? std::atoi(e) : 0;
      }();
      ps_base_options.ps_gamma_encode =
          gamma_mode > 0 && gamma_mode != 4 &&
          out.state.surface.color_format == 1;
      ps_base_options.ps_gamma_inverse =
          gamma_mode == 3 || gamma_mode == 5;
    }
    ps_base_options.ps_color_scale =
        out.state.surface.color_exp_bias >= 0
            ? float(1 << std::min(out.state.surface.color_exp_bias, 20))
            : 1.0f / float(1 << std::min(-out.state.surface.color_exp_bias, 20));
    { const int64_t r49_tps = diag_timing() ? now_ns() : 0;
      const bool r49_ps_ok = translate_cached(ShaderStage::kPixel, ps_ucode, out.pixel_shader,
                          error, ps_base_options);
      if (t0) r49_ps_ns += uint64_t(now_ns() - r49_tps);
      if (!r49_ps_ok) { error = "PS: " + error; return false; } }
    // Rodada29: F1_R29_POS_MODE A/B da semantica PA_CL_VTE_CNTL.
    // Spec R5xx: VTX_XY_FMT=0 => xy ainda NAO dividido por W0 (setup
    // divide); VTX_W0_FMT=1 => W0 incoming NAO e 1/W0 (setup
    // reciproca). Logo vte=0x43f (enables 0x3f, xy/z_fmt=0,
    // w0_fmt=1) = oPos clip puro (x,y,z,w), gl_Position=oPos.
    // Legado convertia screen->clip + invertia w salvo PS tex>=2,
    // colapsando cena/UI com fetch p/ ~1/640 da tela (nz cena=0,
    // UI ~15px, interp forcado 0 por nao rasterizar).
    // mode1: clip puro se VS tem vfetch/ssbo; mode2: sem screen_xy
    // mas mantem inversao w0; mode3: clip puro p/ todo 0x43f.
    static const int r29_pos_mode = [] {
      const char* e = std::getenv("F1_R29_POS_MODE");
      return e ? std::atoi(e) : 1;  // default rodada29; 0=legado
    }();
    static const bool no_clip_retranslate =
        std::getenv("F1_NO_CLIP_RETRANSLATE") != nullptr;
    const bool r29_fetch = !out.vertex_shader.vertex_fetches.empty() ||
                           !out.vertex_shader.ssbo_fetches.empty();
    if (vs_options.screen_space_xy && !out.state.vtx_xy_fmt &&
        out.state.vtx_w0_fmt && (out.state.vte_cntl & 0x3f) == 0x3f &&
        !no_clip_retranslate &&
        ((r29_pos_mode == 1 && r29_fetch) ||
         (r29_pos_mode == 2 && r29_fetch) || r29_pos_mode == 3 ||
         (r29_pos_mode == 0 &&
          !out.vertex_shader.vertex_fetches.empty() &&
          out.pixel_shader.texture_fetches.size() >= 2))) {
      // oPos clip/NDC (video YUV multi-plano, PS tex>=2): retraduz
      // sem conversao screen->clip, mantendo w0 (oPos.w=1/w). Sem o
      // gate tex>=2, draws de UI com vertex fetch quebravam e o
      // loading latchava preto (VM r18b; F1_NO_CLIP_RETRANSLATE
      // restaurava logo 14690 em 76/88 latches).
      vs_options.screen_space_xy = false;
      if (r29_pos_mode == 1 || r29_pos_mode == 3)
        vs_options.screen_space_w0 = false;
      { const int64_t r49_tr = diag_timing() ? now_ns() : 0;
        const bool r49_ok = translate_cached(ShaderStage::kVertex, vs_ucode,
                            out.vertex_shader, error, vs_options);
        if (t0) r49_re_ns += uint64_t(now_ns() - r49_tr);
        if (!r49_ok) { error = "VS: " + error; return false; } }
    }
    const int64_t t2 = diag_timing() ? now_ns() : 0;
    if (t0) t_translate_ns += uint64_t(t2 - t1);
    // MRT (oC1..3): aceito aqui; o sink grava via record_draw_mrt com
    // blend/write-mask por target lidos dos registradores. Sink de target
    // único rejeita com erro nomeado no record_draw.
    if (out.state.raster.alpha_test && out.state.raster.alpha_func != 7 &&
        !(out.pixel_shader.color_export_mask & 1u)) {
      error = "alpha test sem export oC0 no PS (alpha indefinido)";
      return false;
    }
    const uint32_t missing_interp =
        out.pixel_shader.interpolator_mask & ~out.vertex_shader.interpolator_mask;
    if (missing_interp) {
      // Rodada25: nao pular o draw. ps_mask superaproxima (branching/
      // relativo marca r0..15; medido ps=0xffff vs=0x7f interp_cntl
      // low=0x7f) e interpolador sem produtor le 0 no hardware.
      // Retraduz o PS sem declarar esses inputs (temp nasce 0).
      // F1_NO_INTERP_ZERO=1 volta a rejeitar (A/B mesmo binario).
      static const bool interp_zero_on = [] {
        const char* e = std::getenv("F1_NO_INTERP_ZERO");
        return !e || std::strcmp(e, "0") == 0;
      }();
      if (!interp_zero_on) {
        error = "PS le interpolador nao exportado pelo VS (mask=0x" +
                std::to_string(missing_interp) + ")";
        return false;
      }
      ShaderTranslateOptions ps_options;
      ps_options.ps_zero_interpolators = missing_interp;
      ps_options.ps_param_gen = out.state.param_gen;
      ps_options.ps_color_scale = ps_base_options.ps_color_scale;
      ps_options.ps_gamma_encode = ps_base_options.ps_gamma_encode;
      ps_options.ps_gamma_inverse = ps_base_options.ps_gamma_inverse;
      ps_options.ps_force_magenta = ps_base_options.ps_force_magenta;
      ps_options.ps_force_white = ps_base_options.ps_force_white;
      ps_options.ps_force_interp = ps_base_options.ps_force_interp;
      { const int64_t r49_tr = diag_timing() ? now_ns() : 0;
        const bool r49_ok = translate_cached(ShaderStage::kPixel, ps_ucode,
                            out.pixel_shader, error, ps_options);
        if (t0) r49_re_ns += uint64_t(now_ns() - r49_tr);
        if (!r49_ok) { error = "PS: " + error; return false; } }
    }
    // Índices / contagem de vértices (rodada45: cache de indices
    // decodificados; F1_R45_INDEX_CACHE=0 = decode+scan legado).
    if (packet.source_select == 0) {
      const uint32_t reset = out.state.raster.multi_prim_ib_enable
                                 ? out.state.multi_prim_reset_index
                                 : UINT32_MAX;
      out.index_key = 0;  // r51b
      if (!decode_index_maybe_cached(packet, reset, out.state.indx_offset,
                                     out.indices, out.vertex_count, error,
                                     out.index_key))
        return false;
    } else {  // auto-index
      out.vertex_count = packet.num_indices + out.state.indx_offset;
    }
    if (packet.num_indices == 0) { error = "draw com num_indices=0"; return false; }
    if (out.vertex_count > (1u << 22)) {
      error = "draw com vertex_count implausivel (>4M)";
      return false;
    }
    const int64_t t_idx = diag_timing() ? now_ns() : 0;
    if (t0) t_index_ns += uint64_t(t_idx - t2);
    // Atributos (rodada41: cache opt-in F1_R41_ATTR_CACHE=1, default
    // OFF = decode legado; ver decode_attr_maybe_cached).
    // Rodada45 pool: extras vao p/ o spare em vez de destruir a
    // capacidade; faltantes voltam do spare.
    if (r45_buf_pool()) {
      const size_t want = out.vertex_shader.vertex_fetches.size();
      while (out.vertex_data.size() > want) {
        if (pool_vertex_spare.size() < 8)
          pool_vertex_spare.push_back(std::move(out.vertex_data.back()));
        out.vertex_data.pop_back();
      }
      while (out.vertex_data.size() < want) {
        if (!pool_vertex_spare.empty()) {
          out.vertex_data.push_back(std::move(pool_vertex_spare.back()));
          pool_vertex_spare.pop_back();
        } else {
          out.vertex_data.emplace_back();
        }
      }
      for (auto& inner : out.vertex_data) inner.clear();
    } else {
      out.vertex_data.resize(out.vertex_shader.vertex_fetches.size());
    }
    out.vertex_keys.assign(out.vertex_data.size(), 0);  // r51b
    out.vertex_shared.assign(out.vertex_data.size(), nullptr);  // r53b
    // r56a: dedup da fetch constant por draw (attr+ssbo repetem o
    // mesmo vf_index; registrador nao muda durante o prepare, sem
    // PM4 intercalado). Rollback F1_R56A_VF_DEDUP=0 = releitura.
    struct VfSeen { uint32_t vf; VertexFetchConstant c; };
    VfSeen vf_seen[24];
    size_t vf_seen_n = 0;
    auto vf_constant = [&](uint32_t vf) {
      ++r56a_vf_n;
      if (r56a_vf_dedup()) {
        for (size_t i = 0; i < vf_seen_n; ++i)
          if (vf_seen[i].vf == vf) { ++r56a_vf_dup; return vf_seen[i].c; }
      }
      VertexFetchConstant c = vertex_fetch_bulk(vf);
      if (r56a_vf_dedup() && vf_seen_n < 24)
        vf_seen[vf_seen_n++] = {vf, c};
      return c;
    };
    for (const auto& use : out.vertex_shader.vertex_fetches) {
      const auto constant = vf_constant(use.fetch.vf_index);
      uint64_t r51_key = 0;
      if (!decode_attr_maybe_cached(
              constant, use.fetch, out.vertex_count,
              out.vertex_data[use.location],
              out.vertex_shared[use.location], error, r51_key))
        return false;
      if (use.location < out.vertex_keys.size())
        out.vertex_keys[use.location] = r51_key;
    }
    const int64_t t_attr = diag_timing() ? now_ns() : 0;
    if (t0) t_attr_ns += uint64_t(t_attr - t_idx);
    // vfetch calculado (rodada16): buffer cru p/ SSBO, paralelo aos
    // ssbo_fetches. O indice e calculado no shader (instancing), entao
    // nao ha decode CPU por vertice; range e clampado no shader contra
    // o tamanho do SSBO (OpArrayLength).
    out.ssbo_data.resize(out.vertex_shader.ssbo_fetches.size());
    out.ssbo_sources.resize(out.vertex_shader.ssbo_fetches.size());
    out.ssbo_keys.assign(out.vertex_shader.ssbo_fetches.size(), 0);
    // F1_SSBO_DEDUP=0 volta a copiar por slot (A/B mesmo binario).
    static const bool ssbo_dedup = [] {
      const char* e = std::getenv("F1_SSBO_DEDUP");
      return !e || std::strcmp(e, "0") != 0;
    }();
    // Rodada23 frente B: SSBO lazy — nao le nem copia no prepare; o
    // record le o guest direto p/ o scratch e aplica endian
    // in-place. Censo profile120: vf93 ~90k dwords/draw, vertex_ms
    // 40us/draw + record 53us/draw com 2 copias de 360KB. Validacao
    // de tamanho/validade identica a read_vertex_buffer_dwords;
    // falha de leitura vira erro de record (draw pulado, mesmo
    // destino). A/B VM r23b 60s: lazy foi liquido NEGATIVO
    // (vertex -24us/draw, record +60us/draw; total +34us/draw) —
    // default DESLIGADO, F1_SSBO_LAZY=1 opt-in p/ retestar no
    // device (memoria host-visible do Mali pode diferir do
    // lavapipe; nao provado).
    static const bool ssbo_lazy = [] {
      const char* e = std::getenv("F1_SSBO_LAZY");
      return e && std::strcmp(e, "0") != 0;
    }();
    // Rodada38: dedup por draw com vetor pequeno (ssbo_fetches <= ~8);
    // unordered_map por draw pagava hash+alloc de buckets em todo
    // prepare, mesmo com 0/1 fetch.
    struct SsboSeen {
      uint64_t key;
      std::shared_ptr<const std::vector<uint32_t>> data;
      uint64_t content_key;
    };
    SsboSeen ssbo_seen_buf[16];
    size_t ssbo_seen_n = 0;
    auto ssbo_seen_put = [&](uint64_t key,
                             std::shared_ptr<const std::vector<uint32_t>> data,
                             uint64_t content_key) {
      for (size_t s = 0; s < ssbo_seen_n; ++s)
        if (ssbo_seen_buf[s].key == key) {
          ssbo_seen_buf[s].data = std::move(data);
          ssbo_seen_buf[s].content_key = content_key;
          return;
        }
      if (ssbo_seen_n < 16)
        ssbo_seen_buf[ssbo_seen_n++] = {key, std::move(data), content_key};
    };
    for (size_t i = 0; i < out.vertex_shader.ssbo_fetches.size(); ++i) {
      const auto& use = out.vertex_shader.ssbo_fetches[i];
      const auto constant = vf_constant(use.fetch.vf_index);
      const uint64_t ssbo_key =
          (uint64_t(constant.address_bytes) << 32) |
          (uint64_t(constant.size_words) << 2) |
          uint64_t(uint32_t(constant.endian) & 3);
      if (ssbo_dedup) {
        bool seen_hit = false;
        for (size_t s = 0; s < ssbo_seen_n; ++s)
          if (ssbo_seen_buf[s].key == ssbo_key) {
            out.ssbo_data[i] = ssbo_seen_buf[s].data;
            out.ssbo_keys[i] = ssbo_seen_buf[s].content_key;
            if (!out.ssbo_data[i])
              out.ssbo_sources[i] = {constant.address_bytes,
                                     constant.size_words,
                                     constant.endian, true};
            seen_hit = true;
            break;
          }
        if (seen_hit) continue;
      }
      static const bool diag_ssbo = std::getenv("F1_DIAG_SSBO") != nullptr;
      if (diag_ssbo) {
        static std::unordered_map<uint64_t, uint64_t> seen;
        const uint64_t key = (uint64_t(constant.address_bytes) << 32) |
                             constant.size_words;
        if (++seen[key] <= 2)
          std::fprintf(stderr,
              "DIAG_SSBO addr=0x%08x size_dw=%u endian=%u vf=%u fmt=%u "
              "stride=%u offset=%d vcount=%u indices=%zu\n",
              constant.address_bytes, constant.size_words,
              uint32_t(constant.endian), use.fetch.vf_index,
              use.fetch.format, use.fetch.stride_dwords,
              use.fetch.offset_dwords, out.vertex_count,
              out.indices.size());
      }
      if (ssbo_lazy) {
        if (!constant.valid) {
          error = "vfetch SSBO: fetch constant invalida (type!=vertex)";
          return false;
        }
        if (constant.size_words == 0 || constant.size_words > (1u << 22)) {
          error = "vfetch SSBO: size_words implausivel (" +
                  std::to_string(constant.size_words) + ")";
          return false;
        }
        out.ssbo_sources[i] = {constant.address_bytes,
                               constant.size_words, constant.endian, true};
        continue;
      }
      // Rodada44 frente C: memo SSBO por endereco (addr/size/endian)
      // serve sem fingerprint dentro da janela r34 (16 hits/4096
      // draws); revalidacao cai no caminho r36 abaixo, que refresca
      // o memo no hit/admissao e marca volatil se o conteudo mutou.
      // Resolve sobreposto invalida (tex_cache_invalidate_overlap).
      if (r44c_hash_memo() && r36_ssbo() && constant.valid &&
          constant.size_words && constant.size_words <= (1u << 22)) {
        auto mit = ssbo_memo.find(ssbo_key);
        if (mit != ssbo_memo.end() && !mit->second.is_volatile &&
            mit->second.data && mit->second.stable >= 2 &&
            mit->second.changes == 0 &&
            mit->second.hits_since_validate < r34b_reval_hits() &&
            draws_prepared - mit->second.last_validate_draw <= 4096) {
          bool serve_memo = true;
          if (r44c_verify()) {
            const std::vector<GuestRegion> region = {
                {constant.address_bytes & kPhysicalMask,
                 uint64_t(constant.size_words) * 4}};
            uint64_t fresh_fp = 0;
            const int64_t th0 = diag_timing() ? now_ns() : 0;
            const bool fp_ok = fingerprint_regions(region, fresh_fp);
            if (th0) {
              t_ssbo_fp_ns += uint64_t(now_ns() - th0);
              ++ssbo_fp_calls;
            }
            if (fp_ok && fresh_fp == mit->second.fingerprint) {
              ++r44c_ssbo_memo_verify_ok;
            } else {
              ++r44c_ssbo_memo_verify_mismatch;
              mit->second.is_volatile = true;
              ++r44c_ssbo_memo_volatile;
              serve_memo = false;  // caminho r36 decide com fp fresco
            }
          }
          if (serve_memo) {
            ++mit->second.hits_since_validate;
            ++r44c_ssbo_memo_hit;
            out.ssbo_data[i] = mit->second.data;
            out.ssbo_keys[i] = mit->second.content_key;
            if (ssbo_dedup)
              ssbo_seen_put(ssbo_key, mit->second.data,
                            mit->second.content_key);
            continue;
          }
        }
      }
      // Rodada36: cache SSBO por forma+fingerprint (sem endereco).
      uint64_t ssbo_shape = 0, ssbo_fp = 0;
      bool ssbo_fp_ok = false;
      bool ssbo_admit_now = false;  // rodada40: 2a ocorrencia do fp
      if (r36_ssbo() && constant.valid && constant.size_words &&
          constant.size_words <= (1u << 22)) {
        ssbo_shape = hash_mix64(0x243f6a8885a308d3ull,
                                constant.size_words);
        ssbo_shape = hash_mix64(
            ssbo_shape, uint64_t(uint32_t(constant.endian) & 3));
        const std::vector<GuestRegion> region = {
            {constant.address_bytes & kPhysicalMask,
             uint64_t(constant.size_words) * 4}};
        {
          const int64_t th0 = diag_timing() ? now_ns() : 0;
          ssbo_fp_ok = fingerprint_regions(region, ssbo_fp);
          if (th0) {
            t_ssbo_fp_ns += uint64_t(now_ns() - th0);
            ++ssbo_fp_calls;
          }
        }
        if (ssbo_fp_ok) {
          auto cit = ssbo_cache.find(ssbo_shape);
          if (cit != ssbo_cache.end()) {
            for (auto& entry : cit->second) {
              if (entry.fingerprint != ssbo_fp || entry.is_volatile)
                continue;
              if (!entry.data) {  // placeholder rodada40: admitir agora
                ssbo_admit_now = true;
                break;
              }
              const bool reval =
                  r36_verify() || (entry.hits + 1) % 64 == 0;
              bool serve = true;
              if (reval) {
                std::vector<uint32_t> fresh;
                std::string fresh_error;
                if (!read_vertex_buffer_dwords(read_guest, constant,
                                               fresh, fresh_error))
                  return false;
                const bool same =
                    fresh.size() == entry.data->size() &&
                    std::memcmp(fresh.data(), entry.data->data(),
                                fresh.size() * 4) == 0;
                if (r36_verify()) {
                  if (same) ++ssbo_verify_ok;
                  else ++ssbo_verify_mismatch;
                } else {
                  ++ssbo_reval;
                }
                if (!same) {
                  entry.is_volatile = true;
                  ++ssbo_volatile_n;
                  serve = false;
                  // r44c: conteudo mutou sob o mesmo endereco/fp.
                  if (auto mit = ssbo_memo.find(ssbo_key);
                      mit != ssbo_memo.end() && !mit->second.is_volatile) {
                    mit->second.is_volatile = true;
                    ++r44c_ssbo_memo_volatile;
                  }
                }
              }
              if (!serve) break;
              ++entry.hits;
              ++ssbo_hit;
              if (r44c_hash_memo()) {
                SsboMemo memo;
                memo.data = entry.data;
                memo.content_key = entry.content_key;
                memo.fingerprint = ssbo_fp;
                memo.guest_begin = constant.address_bytes & kPhysicalMask;
                memo.guest_size = uint64_t(constant.size_words) * 4;
                memo.last_validate_draw = draws_prepared;
                ssbo_memo_refresh(ssbo_key, std::move(memo));
              }
              out.ssbo_data[i] = entry.data;
              out.ssbo_keys[i] = entry.content_key;
              if (ssbo_dedup)
                ssbo_seen_put(ssbo_key, entry.data, entry.content_key);
              break;
            }
          }
          if (out.ssbo_data[i]) continue;
          ++ssbo_miss;
        }
      }
      // Rodada40: miss de SSBO grande (>64KB) nao copia no prepare;
      // record le guest->scratch 1 copia (lazy) e so a 2a ocorrencia
      // do mesmo fingerprint admite no cache (placeholder sem dados).
      // A/B VM nodump90: seq444->451, steady1,50/1,57->1,60,
      // record_ms 13,0->7,4, upload_ms 6,0->2,8, ssbo_ms 1,11->0,50
      // (submit_wait sobe: llvmpipe vira o teto na VM; no device o
      // corte e CPU do worker). F1_R40_SSBO_MISS_LAZY=0 = legado.
      static const bool ssbo_miss_lazy = [] {
        const char* e = std::getenv("F1_R40_SSBO_MISS_LAZY");
        return !e || std::strcmp(e, "0") != 0;
      }();
      if (ssbo_miss_lazy && !ssbo_admit_now && constant.valid &&
          constant.size_words > 16384) {
        if (ssbo_fp_ok) {
          if (ssbo_cache.size() >= 256) {
            ssbo_cache.clear();
            ssbo_cache_bytes = 0;
          }
          auto& entries = ssbo_cache[ssbo_shape];
          bool known = false;
          for (auto& entry : entries)
            if (entry.fingerprint == ssbo_fp && !entry.is_volatile)
              known = true;
          if (!known && entries.size() < 16) {
            SsboCacheEntry entry;
            entry.fingerprint = ssbo_fp;
            entry.content_key = hash_mix64(
                hash_mix64(ssbo_shape, ssbo_fp), ++ssbo_key_counter);
            if (!entry.content_key) entry.content_key = 1;
            entries.push_back(std::move(entry));
          }
        }
        out.ssbo_sources[i] = {constant.address_bytes,
                               constant.size_words, constant.endian, true};
        if (ssbo_dedup) ssbo_seen_put(ssbo_key, nullptr, 0);
        continue;
      }
      auto ssbo_buf = std::make_shared<std::vector<uint32_t>>();
      { const int64_t r49_tr = diag_timing() ? now_ns() : 0;
        const bool r49_ok = read_vertex_buffer_dwords(read_guest, constant, *ssbo_buf, error);
        if (t0) { r49_ssbo_read_ns += uint64_t(now_ns() - r49_tr);
          ++r49_ssbo_read_n; r49_ssbo_read_dw += ssbo_buf->size(); }
        if (!r49_ok) return false; }
      out.ssbo_data[i] = ssbo_buf;
      if (ssbo_fp_ok) {
        // Geracao na chave: fingerprint igual com conteudo diferente
        // (volatil detectado na revalidacao) nao pode reusar o
        // VkBuffer persistente da entrada anterior.
        const uint64_t content_key = hash_mix64(
            hash_mix64(ssbo_shape, ssbo_fp), ++ssbo_key_counter);
        out.ssbo_keys[i] = content_key ? content_key : 1;
        if (ssbo_cache.size() >= 256) {
          ssbo_cache.clear();
          ssbo_cache_bytes = 0;
        }
        auto& entries = ssbo_cache[ssbo_shape];
        bool known = false;
        for (auto& entry : entries) {
          if (entry.fingerprint == ssbo_fp && !entry.is_volatile) {
            if (!entry.data)  // placeholder rodada40 admitido
              ssbo_cache_bytes += uint64_t(constant.size_words) * 4;
            entry.data = ssbo_buf;
            out.ssbo_keys[i] = entry.content_key;
            known = true;
          }
        }
        if (!known && ssbo_cache_bytes < (64ull << 20)) {
          if (entries.size() >= 8) entries.erase(entries.begin());
          SsboCacheEntry entry;
          entry.fingerprint = ssbo_fp;
          entry.content_key = out.ssbo_keys[i];
          entry.data = ssbo_buf;
          entries.push_back(std::move(entry));
          ssbo_cache_bytes += uint64_t(constant.size_words) * 4;
        }
      }
      if (r44c_hash_memo() && ssbo_fp_ok && out.ssbo_keys[i]) {
        SsboMemo memo;
        memo.data = ssbo_buf;
        memo.content_key = out.ssbo_keys[i];
        memo.fingerprint = ssbo_fp;
        memo.guest_begin = constant.address_bytes & kPhysicalMask;
        memo.guest_size = uint64_t(constant.size_words) * 4;
        memo.last_validate_draw = draws_prepared;
        ssbo_memo_refresh(ssbo_key, std::move(memo));
      }
      if (ssbo_dedup)
        ssbo_seen_put(ssbo_key, ssbo_buf, out.ssbo_keys[i]);
    }
    census_vcount += out.vertex_count;
    census_attrs += out.vertex_shader.vertex_fetches.size();
    census_indices += out.indices.size();
    for (size_t i = 0; i < out.ssbo_data.size(); ++i)
      census_ssbo_dw += out.ssbo_data[i]
                            ? out.ssbo_data[i]->size()
                            : out.ssbo_sources[i].size_dwords;
    const int64_t t3 = diag_timing() ? now_ns() : 0;
    if (t0) {
      t_vertex_ns += uint64_t(t3 - t2);
      t_ssbo_ns += uint64_t(t3 - t_attr);
    }
    // Diag rodada12 (F1_DIAG_CONST=1): vec4 não-zero nos 512 slots ALU
    // (0x4000..0x47FF) p/ mapear bancos VS/PS.
    static const bool diag_const = std::getenv("F1_DIAG_CONST") != nullptr;
    if (diag_const) {
      static uint64_t const_diag_n = 0;
      if (++const_diag_n <= 3 || const_diag_n % 100 == 0) {
        std::fprintf(stderr, "DIAG_CONST draw=%llu prim=%u nonzero:",
                     (unsigned long long)const_diag_n, packet.prim_type);
        for (uint32_t i = 0; i < 512; ++i) {
          float f[4];
          bool nz = false;
          for (uint32_t c = 0; c < 4; ++c) {
            const uint32_t v = reg_read(reg::kAluConstantBase + i * 4 + c);
            std::memcpy(&f[c], &v, 4);
            nz = nz || v != 0;
          }
          if (nz)
            std::fprintf(stderr, " c%u=(%g,%g,%g,%g)", i, f[0], f[1], f[2], f[3]);
        }
        std::fprintf(stderr, "\n");
      }
    }
    // Constantes ALU snapshot. Rodada44 frente C: materializa so os
    // vec4 que VS/PS leem (alu_const_used do translator; leitura
    // dinamica c[base+aL/a0] = banco inteiro do stage). Fill exato
    // por draw: overlay (mirror) ou read_reg do CP, sem cache —
    // cache CP servia stale (verify mismatch 206k dwords/66k draws,
    // escrita type-0 entre INVALIDATEs). Slot nao usado fica 0 no
    // PreparedDraw (zero-init) e o shader nao le; upload UBO 8KB no
    // record continua (vulkan_backend, fora desta frente).
    // F1_R44C_CONST_USED=0 = fill legado dos 512 vec4.
    if (const_mirror_on() && r44c_const_used()) {
      uint64_t used[8]{};
      for (int w = 0; w < 4; ++w) {
        used[w] = out.vertex_shader.alu_const_dynamic
                      ? ~0ull
                      : out.vertex_shader.alu_const_used[w];
        used[4 + w] = out.pixel_shader.alu_const_dynamic
                          ? ~0ull
                          : out.pixel_shader.alu_const_used[w];
      }
      // r53b: faltantes do mirror coletados e lidos em bulk (1
      // chamada); rollback = read_reg por dword como legado.
      // v2: buffers membros reusados (v1 alocava 3 vectors/draw).
      r53_fill_idx.clear();
      r53_fill_pos.clear();
      for (uint32_t w = 0; w < 8; ++w) {
        uint64_t bits = used[w];
        while (bits) {
          const uint32_t slot = w * 64 + uint32_t(__builtin_ctzll(bits));
          bits &= bits - 1;
          ++r44c_const_used_vec4;
          for (uint32_t c = 0; c < 4; ++c) {
            const uint32_t i = slot * 4 + c;
            if (alu_mirror_valid[i / 64] & (1ull << (i % 64))) {
              const uint32_t v = alu_mirror[i];
              std::memcpy(&out.alu_constants[slot][c], &v, 4);
            } else if (r53_const_bulk()) {
              r53_fill_idx.push_back(reg::kAluConstantBase + i);
              r53_fill_pos.push_back(i);
              ++r44c_const_fill_dw;
            } else {
              const uint32_t v =
                  read_reg ? read_reg(reg::kAluConstantBase + i) : 0;
              ++r44c_const_fill_dw;
              std::memcpy(&out.alu_constants[slot][c], &v, 4);
            }
          }
        }
      }
      if (!r53_fill_idx.empty()) {
        r53_fill_val.resize(r53_fill_idx.size());
        reg_read_bulk_cp(r53_fill_idx, r53_fill_val);  // v4
        float* flat = &out.alu_constants[0][0];
        for (size_t k = 0; k < r53_fill_idx.size(); ++k)
          std::memcpy(&flat[r53_fill_pos[k]], &r53_fill_val[k], 4);
      }
    } else if (const_mirror_on()) {
      std::memcpy(out.alu_constants, alu_mirror, sizeof(alu_mirror));
      for (uint32_t w = 0; w < 2048 / 64; ++w) {
        uint64_t missing = ~alu_mirror_valid[w];
        while (missing) {
          const uint32_t i = w * 64 + uint32_t(__builtin_ctzll(missing));
          missing &= missing - 1;
          const uint32_t v = read_reg ? read_reg(reg::kAluConstantBase + i) : 0;
          std::memcpy(&out.alu_constants[i / 4][i % 4], &v, 4);
          ++r44c_const_fill_dw;
        }
      }
    } else {
      for (uint32_t i = 0; i < 512; ++i)
        for (uint32_t c = 0; c < 4; ++c) {
          const uint32_t v = reg_read(reg::kAluConstantBase + i * 4 + c);
          std::memcpy(&out.alu_constants[i][c], &v, 4);
        }
    }
    // Bool/loop constants snapshot (v194 wiring): 8 dwords de bool
    // (256 bits) + 32 dwords de loop, na ordem do membro bool_loop[40]
    // do UBO. Rodada44 frente C: sem b#/i# em nenhum shader nao
    // materializa (upload ja gateava pelo mesmo flag; exato).
    if (const_mirror_on() && r44c_const_used() &&
        !out.vertex_shader.uses_bool_loop_constants &&
        !out.pixel_shader.uses_bool_loop_constants) {
      ++r44c_bool_skip;
    } else if (const_mirror_on()) {
      std::memcpy(out.bool_loop_constants.data(), bool_loop_mirror,
                  sizeof(bool_loop_mirror));
      uint64_t missing = ~bool_loop_valid & ((1ull << 40) - 1);
      if (r53_const_bulk()) {
        uint32_t idx[40], pos[40], val[40] = {};
        size_t n = 0;
        while (missing) {
          const uint32_t i = uint32_t(__builtin_ctzll(missing));
          missing &= missing - 1;
          idx[n] = i < 8 ? reg::kBoolConstantBase + i
                         : reg::kLoopConstantBase + (i - 8);
          pos[n++] = i;
        }
        if (n) {
          reg_read_bulk_cp(std::span<const uint32_t>(idx, n),
                           std::span<uint32_t>(val, n));  // v4
          for (size_t k = 0; k < n; ++k)
            out.bool_loop_constants[pos[k]] = val[k];
        }
      } else {
        while (missing) {
          const uint32_t i = uint32_t(__builtin_ctzll(missing));
          missing &= missing - 1;
          out.bool_loop_constants[i] = reg_read(
              i < 8 ? reg::kBoolConstantBase + i
                    : reg::kLoopConstantBase + (i - 8));
        }
      }
    } else {
      for (uint32_t i = 0; i < 8; ++i)
        out.bool_loop_constants[i] = reg_read(reg::kBoolConstantBase + i);
      for (uint32_t i = 0; i < 32; ++i)
        out.bool_loop_constants[8 + i] = reg_read(reg::kLoopConstantBase + i);
    }
    const int64_t t_const_end = diag_timing() ? now_ns() : 0;
    if (t0) t_const_ns += uint64_t(t_const_end - t3);
    // Texturas (união VS+PS por tf_index). Rodada38: array fixo
    // (tf_index < 32 no Xenos) sem alloc por draw.
    uint32_t tf_indices_buf[32];
    size_t tf_indices_n = 0;
    auto tf_add = [&](uint32_t tf) {
      for (size_t s = 0; s < tf_indices_n; ++s)
        if (tf_indices_buf[s] == tf) return;
      if (tf_indices_n < 32) tf_indices_buf[tf_indices_n++] = tf;
    };
    for (const auto& u : out.vertex_shader.texture_fetches)
      tf_add(u.tf_index);
    for (const auto& u : out.pixel_shader.texture_fetches)
      tf_add(u.tf_index);
    // r50a: regions reusado entre tex (capacidade fica) e footprint
    // do miss do stash reusado no tex cache (era calculado 2x).
    std::vector<GuestRegion> regions;  // r50a hoisted
    for (size_t tf_i = 0; tf_i < tf_indices_n; ++tf_i) {
      bool r50_fp_done = false, r50_fp_ok = false;
      if (!r50_tex_fast()) { regions.clear(); regions.shrink_to_fit(); }  // rollback: alloc legado
      const int64_t r49_tt0 = diag_timing() ? now_ns() : 0;
      if (t0) ++r49_tex_n;
      const uint32_t tf = tf_indices_buf[tf_i];
      uint32_t r52_narrow[8] = {};
      bool r52_narrow_done = false, r52_nonvolatile = false;
      uint32_t r56a_slot = 0;  // r56a: slot tf 1x (era 3-5x/tex)
      // r54d: ancora da janela do populate (memo-hit herda a do memo).
      uint64_t r54_anchor_draw = draws_prepared;
      uint32_t r54_anchor_hits = 0;
      bool r54_from_memo = false;
      auto r52_populate = [&](
          uint64_t key,
          const std::shared_ptr<const DecodedTextureRgba8>& decoded) {
        if (!r52_tex_fast() || !r52_nonvolatile || !r52_narrow_done ||
            tf >= 32 || !key || !decoded || regions.empty() ||
            regions.size() > 2 || !r34b_hash_memo() || r34b_verify())
          return;
        uint64_t bytes = 0;
        for (const auto& l : decoded->levels) bytes += l.size();
        if (bytes > (8ull << 20)) return;  // nao pinar decoded gigante
        auto& e = r52_tf_tex[tf][r52_tf_slot(r52_narrow)];
        // r54d v2: teto pin total 64MB (decoded retido alem do
        // tex_cache); refresh do mesmo slot sempre cabe.
        const uint64_t r54_old_bytes = e.valid ? e.bytes : 0;
        if (r54_tf_pinned_bytes - r54_old_bytes + bytes > (64ull << 20)) {
          ++r54_tf_pop_skip_cap;
          return;
        }
        r54_tf_pinned_bytes =
            r54_tf_pinned_bytes - r54_old_bytes + bytes;
        // r54d: estabilidade atraves de revalidacoes do mesmo slot.
        uint32_t r54_stable = 0, r54_changes = 0;
        if (e.valid &&
            std::memcmp(e.narrow_dw, r52_narrow, sizeof(r52_narrow)) == 0) {
          if (e.content_key == key) {
            r54_stable = e.stable + 1;
            r54_changes = e.changes;
          } else {
            r54_changes = e.changes + 1;
          }
        }
        e = R52TfTex{};
        e.stable = r54_stable;
        e.changes = r54_changes;
        e.bytes = bytes;  // r54d v2
        e.valid = true;
        std::memcpy(e.narrow_dw, r52_narrow, sizeof(e.narrow_dw));
        e.content_key = key;
        e.decoded = decoded;
        e.regions_n = uint32_t(regions.size());
        for (uint32_t i = 0; i < e.regions_n; ++i)
          e.regions[i] = regions[i];
        e.last_validate_draw = r54_anchor_draw;  // r54d
        e.hits_since_validate = r54_anchor_hits;
        ++r52_tf_populate;
        if (r54_from_memo) ++r54_tf_memo_pop;
      };
      PreparedTexture tex;
      tex.constant = texture_fetch_bulk(tf);  // r53b
      tex.binding = 1 + tf;
      // Rodada31 frente A: fetch do destino de resolve. Geometria
      // estrita (dims == pitch/height do resolve, fmt 6/14/50,
      // endian igual ao do writeback) p/ o alias ser byte-equivalente
      // ao decode; fora disso conta mismatch e segue o caminho legado
      // (com alias ligado a memoria guest estaria stale: mismatch
      // alto no censo = nao ligar default).
      if (auto ait = (r50_tex_fast() && resolve_aliases.empty())
                         ? resolve_aliases.end()
                         : resolve_aliases.find(tex.constant.base_address);
          ait != resolve_aliases.end() && tex.constant.valid) {
        const ResolveAlias& a = ait->second;
        const bool match =
            tex.constant.width == a.pitch &&
            tex.constant.height == a.height &&
            (tex.constant.format == 6 || tex.constant.format == 14 ||
             tex.constant.format == 50) &&
            tex.constant.endian == a.endian &&
            tex.constant.dimension == 1 && !tex.constant.stacked;
        if (match) ++alias_fetch_match; else ++alias_fetch_mismatch;
        alias_maybe_log();
        if (match && alias_on()) {
          ++alias_used;
          tex.host_alias_key = tex.constant.base_address;
          tex.host_alias_decoded_bgra = !a.swap;
          out.textures.push_back(std::move(tex));
          continue;
        }
      }
      // Rodada33 frente B: hit no stash pula hash+decode (o buffer ja
      // esta em ordem decodificada; renderer reusa imagem persistente
      // por dest e re-upload so na mudanca de geracao). Mismatch com
      // entrada existente: modo 2 sincroniza o guest antes do decode
      // legado; sem entrada, base dentro de outra entrada idem.
      if (stash && stash->mode() != 0 && tex.constant.valid) {
        ResolveStash::Hit hit;
        int reason = 1;
        if (stash->lookup(tex.constant, hit, reason)) {
          tex.decoded = hit.decoded;
          tex.stash_key = tex.constant.base_address;
          tex.stash_generation = hit.generation;
          tex.stash_rb_swapped = hit.rb_swapped;  // r48
          out.textures.push_back(std::move(tex));
          stash_maybe_log();
          if (t0) { r49_tex_stash_ns += uint64_t(now_ns() - r49_tt0); ++r49_stash_hit; }
          continue;
        }
        if (reason >= 2) {
          // Diag: primeiros mismatches com a fetch completa (discrimina
          // ex. dim=cube amostrando dest de resolve -> sync por geracao).
          static uint64_t mismatch_logged = 0;
          if (mismatch_logged < 20 && std::getenv("F1_DIAG_TIMING")) {
            ++mismatch_logged;
            const auto& c = tex.constant;
            std::fprintf(stderr,
                "R32B_STASH_MISMATCH reason=%d base=0x%x mip=0x%x fmt=%u "
                "%ux%u tiled=%d pitch=%u endian=%u dim=%u stack=%d/%u "
                "packed=%d mipmax=%u sign=%u%u%u%u exp=%d\n",
                reason, c.base_address, c.mip_address, c.format, c.width,
                c.height, c.tiled ? 1 : 0, c.pitch_pixels,
                uint32_t(c.endian), c.dimension, c.stacked ? 1 : 0,
                c.depth_or_stack, c.packed_mips ? 1 : 0, c.mip_max,
                c.sign[0], c.sign[1], c.sign[2], c.sign[3], c.exp_adjust);
          }
          (void)stash->sync_dest(tex.constant.base_address);
        }
        else if (r52_tex_fast() && tex_cache_on() && r34b_hash_memo() &&
                 !r34b_verify() && tf < 32 &&
                 (r52_narrow_dw(tex.constant, r52_narrow),
                  r52_narrow_done = true,
                  r56a_slot = r52_tf_slot(r52_narrow), true) &&
                 r52_tf_tex[tf][r56a_slot].valid &&
                 std::memcmp(
                     r52_narrow,
                     r52_tf_tex[tf][r56a_tf_slot() ? r56a_slot
                                                   : r52_tf_slot(r52_narrow)]
                         .narrow_dw,
                     sizeof(r52_narrow)) == 0 &&
                 r54_tf_window_ok(
                     r52_tf_tex[tf][r56a_tf_slot() ? r56a_slot
                                                   : r52_tf_slot(r52_narrow)],
                     draws_prepared)) {
          // r52a: hit por tf na janela do memo. Sync overlap com as
          // regions guardadas (mesmas do footprint deterministico);
          // footprint/memo/fingerprint/tex_cache find pulados.
          auto& e = r52_tf_tex[tf][r56a_tf_slot() ? r56a_slot
                                                  : r52_tf_slot(r52_narrow)];
          // r54a: lookup ja hookou [base, base+w*h*4+64K)
          const uint64_t hook_end =
              uint64_t(tex.constant.base_address) +
              uint64_t(tex.constant.width) * tex.constant.height * 4 +
              (64ull << 10);
          for (uint32_t i = 0; i < e.regions_n; ++i) {
            const bool covered = r54_hook_dedup() &&
                uint64_t(e.regions[i].address) >=
                    tex.constant.base_address &&
                uint64_t(e.regions[i].address) + e.regions[i].size <=
                    hook_end;
            if (covered) ++r54_hook_skip;
            stash->sync_overlapping(e.regions[i].address, e.regions[i].size,
                                    covered);
          }
          ++e.hits_since_validate;
          ++r52_tf_hit;
          if (e.stable >= 2) ++r54_tf_stable_serve;  // r54d
          tex.content_key = e.content_key;
          tex.decoded = e.decoded;
          out.textures.push_back(std::move(tex));
          stash_maybe_log();
          if (t0) {
            r49_tex_stash_ns += uint64_t(now_ns() - r49_tt0);
            ++r49_tex_hit;
          }
          continue;
        }
        else {
          if (r52_tex_fast() && tf < 32 && r52_narrow_done) {
            // r54d censo: motivo do tf miss neste draw.
            const auto& te =
                r52_tf_tex[tf][r56a_tf_slot() ? r56a_slot
                                              : r52_tf_slot(r52_narrow)];
            if (!te.valid) {
              ++r54_tf_no_entry;
            } else if (std::memcmp(r52_narrow, te.narrow_dw,
                                   sizeof(r52_narrow)) != 0) {
              ++r54_tf_slot_mismatch;
            } else {
              ++r52_tf_expire;  // janela fechou: revalida normal
              const bool stable =
                  r54_tf_stable_window() && te.stable >= 2;
              if (te.hits_since_validate >=
                  (stable ? 64u : r34b_reval_hits()))
                ++r54_tf_expire_hits;
              else
                ++r54_tf_expire_draws;
            }
          }
          // Footprint exato da fetch (base+mips): o aprox w*h*4 gerava
          // sync falso de frame inteiro (fetch 0x1c008000+1MB vs dest
          // 0x1c028000, 52 syncs/47Mpx na VM r33b) sem overlap real.
          std::vector<GuestRegion> legacy_regions;
          std::vector<GuestRegion>& fp_regions =
              r50_tex_fast() ? regions : legacy_regions;
          r50_fp_ok = texture_footprint(tex.constant, fp_regions);
          r50_fp_done = r50_tex_fast();
          if (r50_fp_ok) {
            const uint64_t hook_end =
                uint64_t(tex.constant.base_address) +
                uint64_t(tex.constant.width) * tex.constant.height * 4 +
                (64ull << 10);
            for (const auto& r : fp_regions) {
              const bool covered = r54_hook_dedup() &&
                  uint64_t(r.address) >= tex.constant.base_address &&
                  uint64_t(r.address) + r.size <= hook_end;
              if (covered) ++r54_hook_skip;
              stash->sync_overlapping(r.address, r.size, covered);
            }
          } else {
            stash->sync_overlapping(
                tex.constant.base_address,
                uint64_t(tex.constant.width) * tex.constant.height * 4);
          }
        }
        stash_maybe_log();
      }
      const int64_t r49_tt1 = diag_timing() ? now_ns() : 0;
      if (t0) r49_tex_stash_ns += uint64_t(r49_tt1 - r49_tt0);
      // Rodada19: cache decodificado. Chave = 6 dwords crus da fetch
      // constant + hash do footprint guest (base+mips). Hit entrega
      // shared_ptr sem decode nem cópia; o VkImage cache do
      // vulkan_backend usa a mesma content_key. Footprint ilegível ou
      // F1_TEX_CACHE=0 => caminho legado abaixo, idêntico ao anterior.
      uint64_t content_key = 0;
      if (tex_cache_on() &&
          ((r50_tex_fast() && r50_fp_done)
               ? r50_fp_ok
               : texture_footprint(tex.constant, regions))) {
        uint32_t fetch_dw[6] = {};
        // r52a: com chave estreita (default) os 6 dwords crus nao
        // entram em chave nenhuma; ler era 6 reg_read CP por tex.
        static const bool r52_narrow_key_early = [] {
          const char* e = std::getenv("F1_R35_TEXKEY");
          return !e || std::strcmp(e, "0") != 0;
        }();
        if (!r52_tex_fast() || !r52_narrow_key_early)
          for (uint32_t i = 0; i < 6; ++i)
            fetch_dw[i] = reg_read(reg::kFetchConstantBase + tf * 6 + i);
        // Rodada35: chave estreita. Os 6 dwords crus incluem clamp/
        // swizzle/filtros/mip_min e bits nao usados que variam por
        // draw sem mudar o conteudo decodificado: memo quase nunca
        // acertava (hash 16,9GB/30k calls r34) e o VkImage cache
        // bypassava+upload todo draw (31k bypass). Decoded depende
        // so dos campos abaixo; swizzle/clamp/filtro/LOD sao da
        // view/sampler e entram na chave de variante do VK cache.
        // F1_R35_TEXKEY=0 = chave legada (6 dwords).
        static const bool narrow_key = [] {
          const char* e = std::getenv("F1_R35_TEXKEY");
          return !e || std::strcmp(e, "0") != 0;
        }();
        const auto& tc = tex.constant;
        uint32_t narrow_dw[8];
        if (r52_narrow_done) {
          std::memcpy(narrow_dw, r52_narrow, sizeof(narrow_dw));
        } else {
          r52_narrow_dw(tc, narrow_dw);
          std::memcpy(r52_narrow, narrow_dw, sizeof(narrow_dw));
          r52_narrow_done = true;
        }
        auto key_from_hash = [&](uint64_t content_hash) {
          uint64_t k = content_hash;
          if (narrow_key) {
            // Rodada36: com texfp a chave nao inclui base/mip (endereco
            // rotativo, mesmo conteudo = mesma entrada decodificada).
            const int first = r36_texfp() ? 2 : 0;
            for (int i = first; i < 8; ++i)
              k = hash_mix64(k, narrow_dw[i]);
          } else {
            for (uint32_t i = 0; i < 6; ++i) k = hash_mix64(k, fetch_dw[i]);
          }
          return k == 0 ? uint64_t(1) : k;
        };
        uint64_t fetch_key = 0x243f6a8885a308d3ull;
        if (narrow_key) {
          for (uint32_t v : narrow_dw) fetch_key = hash_mix64(fetch_key, v);
          for (const auto& r : regions) {
            fetch_key = hash_mix64(fetch_key, r.address);
            fetch_key = hash_mix64(fetch_key, r.size);
          }
        } else {
          for (uint32_t i = 0; i < 6; ++i)
            fetch_key = hash_mix64(fetch_key, fetch_dw[i]);
        }
        // Rodada34: memo adaptativo. Hit estavel pula hash_regions
        // (read_guest+memcpy+hash do footprint inteiro por draw).
        bool memo_served = false;
        if (r34b_hash_memo()) {
          auto mit = hash_memo.find(fetch_key);
          if (mit != hash_memo.end() && !mit->second.is_volatile &&
              mit->second.hits_since_validate < r34b_reval_hits() &&
              draws_prepared - mit->second.last_validate_draw <= 4096) {
            ++memo_hit;
            ++mit->second.hits_since_validate;
            content_key = mit->second.content_key;
            // r54d: memo nao-volatil dentro da janela = mesmo bound
            // do tf-cache; popula herdando a ancora (sem estender).
            if (r54_tf_memo_populate()) {
              r52_nonvolatile = true;
              r54_anchor_draw = mit->second.last_validate_draw;
              r54_anchor_hits = mit->second.hits_since_validate;
              r54_from_memo = true;
            }
            // r52a: copia (alloc) de regions por memo hit so serve
            // ao verify; fetch_key ja inclui addr/size das regions.
            if (!r52_tex_fast() || r34b_verify())
              regions = mit->second.regions;
            memo_served = true;
            if (r34b_verify()) {
              uint64_t fresh_hash = 0;
              // Rodada44 frente C: content_key r36 vem do hash
              // normalizado (sem endereco); verify legado hasheava
              // com endereco e mismatchava 113/113 memo hits,
              // marcando tudo volatil. Mesmo modo do caminho real.
              if (hash_regions(regions, fresh_hash, r36_texfp())) {
                const uint64_t fresh_key = key_from_hash(fresh_hash);
                if (fresh_key == content_key) {
                  ++memo_verify_ok;
                } else {
                  ++memo_verify_mismatch;
                  std::fprintf(stderr,
                      "R34B_VERIFY_MISMATCH tf=%u base=0x%x fmt=%u %ux%u "
                      "memo_key=%llx fresh_key=%llx\n",
                      tf, tex.constant.base_address, tex.constant.format,
                      tex.constant.width, tex.constant.height,
                      (unsigned long long)content_key,
                      (unsigned long long)fresh_key);
                  content_key = fresh_key;
                  mit->second.content_key = fresh_key;
                  mit->second.is_volatile = true;
                  ++memo_volatile_n;
                }
              }
            }
          }
        }
        bool hash_ok = memo_served;
        // Rodada36: fingerprint por forma (sem endereco) antes do hash
        // completo. So com chave estreita (forma = campos de decode).
        uint64_t shape_key = 0, fingerprint = 0;
        bool fp_computed = false;
        if (!memo_served && narrow_key && r36_texfp()) {
          shape_key = 0x243f6a8885a308d3ull;
          for (int i = 2; i < 8; ++i)
            shape_key = hash_mix64(shape_key, narrow_dw[i]);
          for (const auto& r : regions)
            shape_key = hash_mix64(shape_key, r.size);
          const int64_t th0 = diag_timing() ? now_ns() : 0;
          fp_computed = fingerprint_regions(regions, fingerprint);
          if (th0) t_hash_ns += uint64_t(now_ns() - th0);
          if (fp_computed) {
            auto fit = tex_fp.find(shape_key);
            if (fit != tex_fp.end()) {
              for (auto& entry : fit->second) {
                if (entry.fingerprint != fingerprint ||
                    entry.is_volatile)
                  continue;
                const bool reval =
                    r36_verify() || (entry.hits + 1) % 64 == 0;
                if (reval) {
                  uint64_t fresh_hash = 0;
                  if (!hash_regions(regions, fresh_hash, true))
                    break;
                  if (r36_verify()) {
                    if (fresh_hash == entry.content_hash)
                      ++texfp_verify_ok;
                    else
                      ++texfp_verify_mismatch;
                  } else {
                    ++texfp_reval;
                  }
                  if (fresh_hash != entry.content_hash) {
                    // Amostra igual, conteudo diferente: forma nao e
                    // confiavel p/ fingerprint, hash sempre.
                    entry.is_volatile = true;
                    ++texfp_volatile_n;
                    break;
                  }
                }
                ++entry.hits;
                ++texfp_hit;
                r52_nonvolatile = true;  // r52a populate point
                content_key = entry.content_key;
                hash_ok = true;
                memo_served = true;  // pula o hash completo abaixo
                // Rodada44 frente C: hit de fingerprint (conteudo
                // validado neste draw) refresca o memo por endereco;
                // sem isto o memo nunca revalidava e todo fetch
                // pagava fingerprint (hash 10,8us/draw r43int,
                // memo_hit=250). Volatil nao refresca (hash sempre).
                if (r44c_hash_memo() && r34b_hash_memo()) {
                  auto mit = hash_memo.find(fetch_key);
                  if (mit == hash_memo.end() || !mit->second.is_volatile) {
                    if (hash_memo.size() >= 512 &&
                        mit == hash_memo.end())
                      hash_memo.clear();
                    HashMemo memo;
                    memo.content_key = content_key;
                    memo.regions = regions;
                    memo.last_validate_draw = draws_prepared;
                    hash_memo[fetch_key] = std::move(memo);
                    ++r44c_tex_memo_refresh;
                  }
                }
                break;
              }
            }
            if (!hash_ok) ++texfp_miss;
          }
        }
        if (!memo_served) {
          uint64_t content_hash = 0;
          const int64_t th0 = diag_timing() ? now_ns() : 0;
          hash_ok = hash_regions(regions, content_hash, r36_texfp());
          if (th0) {
            t_hash_ns += uint64_t(now_ns() - th0);
            ++hash_calls;
            for (const auto& r : regions) hash_bytes += r.size;
          }
          if (hash_ok) {
            content_key = key_from_hash(content_hash);
            if (fp_computed && shape_key) {
              if (tex_fp.size() >= 512) tex_fp.clear();
              auto& entries = tex_fp[shape_key];
              bool known = false;
              for (auto& entry : entries) {
                if (entry.fingerprint == fingerprint) {
                  entry.content_key = content_key;
                  entry.content_hash = content_hash;
                  known = true;
                }
              }
              if (!known) {
                if (entries.size() >= 8) entries.erase(entries.begin());
                TexFpEntry entry;
                entry.fingerprint = fingerprint;
                entry.content_key = content_key;
                entry.content_hash = content_hash;
                entries.push_back(entry);
              }
            }
            if (r34b_hash_memo()) {
              if (hash_memo.size() >= 512) hash_memo.clear();
              auto mit = hash_memo.find(fetch_key);
              if (mit == hash_memo.end()) {
                HashMemo memo;
                memo.content_key = content_key;
                memo.regions = regions;
                memo.last_validate_draw = draws_prepared;
                hash_memo.emplace(fetch_key, std::move(memo));
              } else {
                ++memo_reval;
                if (mit->second.content_key != content_key &&
                    !mit->second.is_volatile) {
                  // (r52_nonvolatile fica false: conteudo mutou)
                  // Conteudo mutou entre revalidacoes (video/dinamica):
                  // hash sempre daqui em diante p/ esta fetch.
                  mit->second.is_volatile = true;
                  ++memo_volatile_n;
                }
                mit->second.content_key = content_key;
                mit->second.regions = regions;
                mit->second.last_validate_draw = draws_prepared;
                mit->second.hits_since_validate = 0;
                r52_nonvolatile = !mit->second.is_volatile;
              }
              if (mit == hash_memo.end() || true) {
                auto it2 = hash_memo.find(fetch_key);
                if (it2 != hash_memo.end() && !it2->second.is_volatile &&
                    it2->second.last_validate_draw == draws_prepared)
                  r52_nonvolatile = true;
              }
            }
          } else {
            ++bypass_readfail;
          }
        }
        if (hash_ok) {
          auto it = tex_cache.find(content_key);
          if (it != tex_cache.end()) {
            ++tex_hit;
            it->second.last_used = ++tex_cache_clock;
            tex.content_key = content_key;
            tex.decoded = it->second.decoded;
            r52_populate(content_key, tex.decoded);
            out.textures.push_back(std::move(tex));
            tex_cache_maybe_log();
            if (t0) { r49_tex_key_ns += uint64_t(now_ns() - r49_tt1); ++r49_tex_hit; }
            continue;
          }
          ++tex_miss;
        } else {
          ++tex_bypass;
        }
      } else if (tex_cache_on()) {
        ++tex_bypass;
        ++bypass_footprint;
        static uint64_t bypass_logged = 0;
        if (bypass_logged < 20 && diag_timing()) {
          ++bypass_logged;
          const auto& c = tex.constant;
          std::fprintf(stderr,
              "R34B_BYPASS_FOOTPRINT tf=%u valid=%d base=0x%x mip=0x%x "
              "fmt=%u %ux%u tiled=%d pitch=%u dim=%u stack=%d/%u "
              "packed=%d mipmax=%u\n",
              tf, c.valid ? 1 : 0, c.base_address, c.mip_address, c.format,
              c.width, c.height, c.tiled ? 1 : 0, c.pitch_pixels,
              c.dimension, c.stacked ? 1 : 0, c.depth_or_stack,
              c.packed_mips ? 1 : 0, c.mip_max);
        }
      }
      // v194 wiring: cadeia de mips completa (não só o base). rgba fica
      // com o nível 0 p/ compat; mip_levels leva todos os níveis presentes
      // p/ o upload Vulkan multi-nível. Sem nível 0 (base ausente, só
      // mips), rgba = primeiro nível presente e o Vulkan sintetiza os
      // níveis que faltam por upscale nearest (amostragem definida).
      const int64_t r49_tt2 = diag_timing() ? now_ns() : 0;
      if (t0) r49_tex_key_ns += uint64_t(r49_tt2 - r49_tt1);
      DecodedTextureRgba8 decoded;
      const int64_t td0 = diag_timing() ? now_ns() : 0;
      const bool decode_ok =
          decode_texture_mips_rgba8(read_guest, tex.constant, decoded, error);
      if (td0) t_decode_ns += uint64_t(now_ns() - td0);
      if (!decode_ok)
        return false;
      if (decoded.levels.empty()) {
        error = "tfetch: nenhum nivel de textura decodificado";
        return false;
      }
      if (content_key != 0) {
        auto shared =
            std::make_shared<const DecodedTextureRgba8>(std::move(decoded));
        uint64_t bytes = 0;
        for (const auto& level : shared->levels) bytes += level.size();
        if (bytes <= tex_cache_max_bytes()) {
          tex_cache_evict_for(bytes);
          TexCacheEntry entry;
          entry.decoded = shared;
          entry.regions = regions;
          entry.bytes = bytes;
          entry.last_used = ++tex_cache_clock;
          tex_cache.emplace(content_key, std::move(entry));
          tex_cache_bytes += bytes;
        }
        tex.content_key = content_key;
        r52_populate(content_key, shared);
        tex.decoded = std::move(shared);
      } else {
        tex.rgba = decoded.levels.front().rgba;
        tex.mip_levels = std::move(decoded.levels);
      }
      out.textures.push_back(std::move(tex));
      tex_cache_maybe_log();
      if (t0) r49_tex_cache_ns += uint64_t(now_ns() - r49_tt2);
    }
    if (t0) {
      const int64_t t4 = now_ns();
      t_texture_ns += uint64_t(t4 - t3);
      t_prepare_ns += uint64_t(t4 - t0);
    }
    return true;
  }
};

DrawBackend::DrawBackend(ReadRegister read_reg, ReadGuestBytes read_guest,
                         DrawSink sink)
    : impl_(std::make_unique<Impl>()) {
  impl_->read_reg = std::move(read_reg);
  impl_->read_guest = std::move(read_guest);
  impl_->sink = std::move(sink);
  // Rodada56 warmup: load eager do cache persistente de traducao na
  // construcao (DrawIntegration::attach, antes do guest) em vez de no
  // 1o draw do loading. Publica snapshot p/ o renderer.
  if (shader_warmup_enabled()) warmup_translate_cache();
}
uint64_t DrawBackend::warmup_translate_cache() {
  auto& im = *impl_;
  if (!im.r50_tr_loaded) im.r50_tr_load();
  if (!Impl::r50_tr_path()) r56_publish_snapshot({});
  std::fprintf(stderr,
      "R56_WARMUP phase=translate entries=%llu load_ms=%llu "
      "path_set=%d broken=%d\n",
      (unsigned long long)im.r50_tr_loaded_n,
      (unsigned long long)(im.r50_tr_load_ns / 1000000),
      Impl::r50_tr_path() ? 1 : 0, im.r50_tr_broken ? 1 : 0);
  std::fflush(stderr);
  return im.r50_tr_loaded_n;
}
std::vector<TranslatedShader> DrawBackend::cached_shaders() const {
  std::vector<TranslatedShader> out;
  out.reserve(impl_->shader_cache.size());
  for (const auto& [k, v] : impl_->shader_cache) out.push_back(*v);
  return out;
}
DrawBackend::~DrawBackend() = default;
void DrawBackend::set_sink(DrawSink sink) { impl_->sink = std::move(sink); }
void DrawBackend::set_bulk_register_reader(RegisterBulkReader reader) {
  impl_->bulk_reader = reader;
}
void DrawBackend::set_resolve_stash(std::shared_ptr<ResolveStash> stash) {
  impl_->stash = std::move(stash);
}
void DrawBackend::invalidate_overlay() { impl_->overlay_clear(); }
uint64_t DrawBackend::draws_prepared() const noexcept { return impl_->draws_prepared; }
uint64_t DrawBackend::draws_rejected() const noexcept { return impl_->draws_rejected; }
bool DrawBackend::has_vertex_shader() const noexcept { return impl_->have_vs; }
bool DrawBackend::has_pixel_shader() const noexcept { return impl_->have_ps; }

bool DrawBackend::handle_type3(uint8_t opcode, bool predicate,
                               std::span<const uint32_t> payload, bool& handled,
                               std::string& error) {
  handled = true;
  auto& im = *impl_;
  // Rodada 12: dump de pacotes type3 (contexto do IM_LOAD no IB).
  if (std::getenv("F1_DIAG_PM4")) {
    static uint64_t pm4_seq = 0;
    const uint64_t s = pm4_seq++;
    const uint64_t cap = std::getenv("F1_DIAG_PM4_CAP")
        ? std::strtoull(std::getenv("F1_DIAG_PM4_CAP"), nullptr, 0) : 4000;
    if (s < cap) {
      std::fprintf(stderr, "DIAG_PM4 seq=%llu opcode=0x%02x pred=%d "
                           "payload_dwords=%zu ms=%lld payload:",
                   (unsigned long long)s, opcode, predicate ? 1 : 0,
                   payload.size(), (long long)diag_now_ms());
      for (size_t i = 0; i < payload.size() && i < 10; ++i)
        std::fprintf(stderr, " %08x", payload[i]);
      if (payload.size() > 10) std::fprintf(stderr, " ...");
      std::fprintf(stderr, "\n");
    }
  }
  static const bool no_bin_pred = std::getenv("F1_NO_BIN_PRED") != nullptr;
  if (predicate &&
      (!im.predication_result ||
       (!no_bin_pred && (im.bin_select & im.bin_mask) == 0))) {
    // Pacote predicado fora da banda atual: CP pula sem executar.
    return true;
  }
  switch (opcode) {
    case 0x60: case 0x61: case 0x62: case 0x63: {
      // SET_BIN_MASK_LO/HI, SET_BIN_SELECT_LO/HI (rodada26).
      if (payload.size() != 1) { error = "SET_BIN_*_LO/HI curto"; return false; }
      const uint32_t v = payload[0];
      if (opcode == 0x60) im.bin_mask = (im.bin_mask & 0xFFFFFFFF00000000ull) | v;
      else if (opcode == 0x61) im.bin_mask = (im.bin_mask & 0xFFFFFFFFull) | (uint64_t(v) << 32);
      else if (opcode == 0x62) im.bin_select = (im.bin_select & 0xFFFFFFFF00000000ull) | v;
      else im.bin_select = (im.bin_select & 0xFFFFFFFFull) | (uint64_t(v) << 32);
      return true;
    }
    case 0x50: case 0x51: {  // SET_BIN_MASK / SET_BIN_SELECT (hi, lo)
      if (payload.size() != 2) { error = "SET_BIN_MASK/SELECT curto"; return false; }
      const uint64_t v = (uint64_t(payload[0]) << 32) | payload[1];
      if (opcode == 0x50) im.bin_mask = v; else im.bin_select = v;
      return true;
    }
    case 0x20: {  // SET_PREDICATION: addr, op
      if (payload.size() < 2) { error = "SET_PREDICATION curto"; return false; }
      const uint32_t address = payload[0] & kPhysicalMask;
      const uint32_t op = payload[1];
      if (!address) {
        im.predication_result = true;
      } else {
        uint32_t value = 0;
        std::byte raw[4]{};
        if (im.read_guest(address, raw)) {
          std::memcpy(&value, raw, 4);
          value = __builtin_bswap32(value);  // guest BE
        }
        // op bit0: inverte (predica em zero); demais bits = fonte
        // (vizquery/memoria) nao distinguida nesta fase.
        im.predication_result = (op & 1u) ? (value == 0) : (value != 0);
      }
      return true;
    }
    case 0x2D: {  // SET_CONSTANT
      if (payload.empty()) { error = "SET_CONSTANT vazio"; return false; }
      const uint32_t offset_type = payload[0];
      uint32_t base;
      if (!constant_base((offset_type >> 16) & 0xFF, base)) {
        error = "SET_CONSTANT tipo desconhecido";
        return false;
      }
      uint32_t index = base + (offset_type & 0x7FF);
      // Diag rodada13: quem escreve RB_COPY_*/RB_MODECONTROL e por qual
      // pacote (type4 overlay vs type0 CP), p/ explicar dest=0.
      if (std::getenv("F1_DIAG_RESOLVE") &&
          ((index < 0x2010 && index + payload.size() > 0x2000) ||
           (index < 0x231C && index + payload.size() > 0x2318) ||
           (index <= 0x2208 && index + payload.size() > 0x2208))) {
        static uint64_t diag_n = 0;
        if (++diag_n <= 40 || diag_n % 600 == 0) {
          std::fprintf(stderr,
                       "DIAG_SET_CONSTANT type=%u index=0x%04x payload:",
                       (offset_type >> 16) & 0xFF, index);
          for (size_t i = 1; i < payload.size() && i < 17; ++i)
            std::fprintf(stderr, " %08x", payload[i]);
          std::fprintf(stderr, " n=%llu\n", (unsigned long long)diag_n);
        }
      }
      for (size_t i = 1; i < payload.size(); ++i) im.reg_write(index++, payload[i]);
      return true;
    }
    case 0x55:   // SET_CONSTANT2: index absoluto 16-bit
    case 0x56: { // SET_SHADER_CONSTANTS: idem
      if (payload.empty()) { error = "SET_CONSTANT2 vazio"; return false; }
      uint32_t index = payload[0] & 0xFFFF;
      if (std::getenv("F1_DIAG_RESOLVE") &&
          ((index < 0x2010 && index + payload.size() > 0x2000) ||
           (index < 0x231C && index + payload.size() > 0x2318) ||
           (index <= 0x2208 && index + payload.size() > 0x2208))) {
        static uint64_t diag_n = 0;
        if (++diag_n <= 40 || diag_n % 600 == 0) {
          std::fprintf(stderr,
                       "DIAG_SET_CONSTANT2 opcode=0x%02x index=0x%04x payload:",
                       opcode, index);
          for (size_t i = 1; i < payload.size() && i < 17; ++i)
            std::fprintf(stderr, " %08x", payload[i]);
          std::fprintf(stderr, " n=%llu\n", (unsigned long long)diag_n);
        }
      }
      for (size_t i = 1; i < payload.size(); ++i) im.reg_write(index++, payload[i]);
      return true;
    }
    case 0x2F: {  // LOAD_ALU_CONSTANT: addr, offset_type, size_dwords
      if (payload.size() < 3) { error = "LOAD_ALU_CONSTANT curto"; return false; }
      const uint32_t address = payload[0] & 0x3FFFFFFF & kPhysicalMask;
      const uint32_t offset_type = payload[1];
      const uint32_t size_dwords = payload[2] & 0xFFF;
      uint32_t base;
      if (!constant_base((offset_type >> 16) & 0xFF, base)) {
        error = "LOAD_ALU_CONSTANT tipo desconhecido";
        return false;
      }
      std::vector<std::byte> raw(size_t(size_dwords) * 4);
      if (size_dwords && !im.read_guest(address, raw)) {
        error = "LOAD_ALU_CONSTANT leitura guest fora de range";
        return false;
      }
      // Rodada 12 controle: LOAD_ALU_CONSTANT vizinho ao IM_LOAD — prova
      // leitura sã na mesma região/heap (dedup addr/size/hash).
      if (std::getenv("F1_DIAG_SHADER")) {
        uint64_t h = 1469598103934665603ull;
        for (uint32_t i = 0; i < size_dwords; ++i) {
          uint32_t v; std::memcpy(&v, raw.data() + size_t(i) * 4, 4);
          h ^= __builtin_bswap32(v); h *= 1099511628211ull;
        }
        static std::set<uint64_t> seen_alu;
        if (seen_alu.insert(h ^ (uint64_t(address) << 1) ^ size_dwords).second) {
          std::fprintf(stderr,
              "DIAG_LOAD_ALU_CONSTANT addr=0x%08x size_dwords=%u "
              "offset_type=0x%08x hash=%016llx ms=%lld first:",
              address, size_dwords, offset_type, (unsigned long long)h,
              (long long)diag_now_ms());
          for (uint32_t i = 0; i < size_dwords && i < 8; ++i) {
            uint32_t v; std::memcpy(&v, raw.data() + size_t(i) * 4, 4);
            v = __builtin_bswap32(v);
            float f; std::memcpy(&f, &v, 4);
            std::fprintf(stderr, " %08x(%g)", v, double(f));
          }
          std::fprintf(stderr, "\n");
        }
      }
      uint32_t index = base + (offset_type & 0x7FF);
      for (uint32_t i = 0; i < size_dwords; ++i) {
        uint32_t v;
        std::memcpy(&v, raw.data() + size_t(i) * 4, 4);
        im.reg_write(index++, __builtin_bswap32(v));  // guest BE
      }
      return true;
    }
    case 0x27: {  // IM_LOAD: addr|type, start<<16|size_dwords
      if (payload.size() < 2) { error = "IM_LOAD curto"; return false; }
      const uint32_t type = payload[0] & 3;
      const uint32_t address = payload[0] & ~3u & kPhysicalMask;
      const uint32_t start = payload[1] >> 16;
      const uint32_t size_dwords = payload[1] & 0xFFFF;
      if (start != 0) { error = "IM_LOAD start!=0 nao suportado"; return false; }
      std::vector<std::byte> raw(size_t(size_dwords) * 4);
      if (size_dwords && !im.read_guest(address, raw)) {
        error = "IM_LOAD leitura guest fora de range";
        return false;
      }
      std::vector<uint32_t> ucode(size_dwords);
      for (uint32_t i = 0; i < size_dwords; ++i) {
        uint32_t v;
        std::memcpy(&v, raw.data() + size_t(i) * 4, 4);
        ucode[i] = __builtin_bswap32(v);
      }
      return im.load_shader(type, std::move(ucode), error, address, "IM_LOAD");
    }
    case 0x2B: {  // IM_LOAD_IMMEDIATE: type, start<<16|size, ucode...
      if (payload.size() < 2) { error = "IM_LOAD_IMMEDIATE curto"; return false; }
      const uint32_t type = payload[0] & 3;
      const uint32_t start = payload[1] >> 16;
      const uint32_t size_dwords = payload[1] & 0xFFFF;
      if (start != 0) { error = "IM_LOAD_IMMEDIATE start!=0 nao suportado"; return false; }
      if (payload.size() - 2 < size_dwords) {
        error = "IM_LOAD_IMMEDIATE payload menor que size_dwords";
        return false;
      }
      std::vector<uint32_t> ucode(payload.begin() + 2,
                                  payload.begin() + 2 + size_dwords);
      return im.load_shader(type, std::move(ucode), error, 0, "IM_LOAD_IMMEDIATE");
    }
    case 0x22: case 0x36: {  // DRAW_INDX / DRAW_INDX_2
      DrawPacket packet;
      if (!parse_draw_packet(opcode, payload, packet, error)) {
        ++im.draws_rejected;
        return false;
      }
      // Registra VGT_DMA_*/DRAW_INITIATOR no overlay (como hardware).
      PreparedDraw prepared;
      if (!im.prepare(packet, prepared, error)) {
        im.reclaim_pool(prepared);
        ++im.draws_rejected;
        return false;
      }
      ++im.sequence;
      ++im.draws_prepared;
      if (Impl::diag_timing() && im.draws_prepared % 600 == 0)
        std::fprintf(stderr,
            "DIAG_TIMING_PREPARE draws=%llu overlay=%zu state_ms=%llu "
            "translate_ms=%llu vertex_ms=%llu texture_ms=%llu "
            "prepare_ms=%llu const_ms=%llu hash_ms=%llu hash_MB=%llu "
            "hash_calls=%llu decode_ms=%llu vcount=%llu attrs=%llu "
            "ssbo_dw=%llu indices=%llu index_ms=%llu attr_ms=%llu ssbo_ms=%llu\n",
            (unsigned long long)im.draws_prepared, im.overlay.size(),
            (unsigned long long)(im.t_state_ns / 1000000),
            (unsigned long long)(im.t_translate_ns / 1000000),
            (unsigned long long)(im.t_vertex_ns / 1000000),
            (unsigned long long)(im.t_texture_ns / 1000000),
            (unsigned long long)(im.t_prepare_ns / 1000000),
            (unsigned long long)(im.t_const_ns / 1000000),
            (unsigned long long)(im.t_hash_ns / 1000000),
            (unsigned long long)(im.hash_bytes >> 20),
            (unsigned long long)im.hash_calls,
            (unsigned long long)(im.t_decode_ns / 1000000),
            (unsigned long long)im.census_vcount,
            (unsigned long long)im.census_attrs,
            (unsigned long long)im.census_ssbo_dw,
            (unsigned long long)im.census_indices,
            (unsigned long long)(im.t_index_ns / 1000000),
            (unsigned long long)(im.t_attr_ns / 1000000),
            (unsigned long long)(im.t_ssbo_ns / 1000000));
      if (Impl::diag_timing() && im.draws_prepared % 6000 == 0)
        std::fprintf(stderr,
            "R44C_CONST_HASH const_fill_dw=%llu const_used_vec4=%llu "
            "bool_skip=%llu "
            "tex_memo_refresh=%llu ssbo_memo_hit=%llu "
            "ssbo_memo_verify_ok=%llu ssbo_memo_verify_mismatch=%llu "
            "ssbo_memo_volatile=%llu ssbo_memo_inval=%llu "
            "ssbo_fp_ms=%llu ssbo_fp_calls=%llu\n",
            (unsigned long long)im.r44c_const_fill_dw,
            (unsigned long long)im.r44c_const_used_vec4,
            (unsigned long long)im.r44c_bool_skip,
            (unsigned long long)im.r44c_tex_memo_refresh,
            (unsigned long long)im.r44c_ssbo_memo_hit,
            (unsigned long long)im.r44c_ssbo_memo_verify_ok,
            (unsigned long long)im.r44c_ssbo_memo_verify_mismatch,
            (unsigned long long)im.r44c_ssbo_memo_volatile,
            (unsigned long long)im.r44c_ssbo_memo_inval,
            (unsigned long long)(im.t_ssbo_fp_ns / 1000000),
            (unsigned long long)im.ssbo_fp_calls);
      if (Impl::diag_timing() && im.draws_prepared % 6000 == 0)
        std::fprintf(stderr,
            "R45_VTXIDX idx_fp_ms=%llu idx_copy_ms=%llu "
            "idx_decode_ms=%llu attr_fp_ms=%llu attr_copy_ms=%llu "
            "attr_decode_ms=%llu attr_memo[hit=%llu vok=%llu "
            "vmis=%llu vol=%llu inval=%llu] idx_memo[hit=%llu "
            "vok=%llu vmis=%llu vol=%llu inval=%llu]\n",
            (unsigned long long)(im.t_idx_fp_ns / 1000000),
            (unsigned long long)(im.t_idx_copy_ns / 1000000),
            (unsigned long long)(im.t_idx_decode_ns / 1000000),
            (unsigned long long)(im.t_attr_fp_ns / 1000000),
            (unsigned long long)(im.t_attr_copy_ns / 1000000),
            (unsigned long long)(im.t_attr_decode_ns / 1000000),
            (unsigned long long)im.attr_memo_hit,
            (unsigned long long)im.attr_memo_verify_ok,
            (unsigned long long)im.attr_memo_verify_mismatch,
            (unsigned long long)im.attr_memo_volatile,
            (unsigned long long)im.attr_memo_inval,
            (unsigned long long)im.idx_memo_hit,
            (unsigned long long)im.idx_memo_verify_ok,
            (unsigned long long)im.idx_memo_verify_mismatch,
            (unsigned long long)im.idx_memo_volatile,
            (unsigned long long)im.idx_memo_inval);
      if (Impl::diag_timing() && im.draws_prepared % 6000 == 0)
        std::fprintf(stderr,
          "R49_PREP_SUB draws=%llu gate_ms=%llu vs_ms=%llu ps_ms=%llu re_ms=%llu "
          "ssbo_read_ms=%llu ssbo_read_n=%llu ssbo_read_MB=%llu tex_n=%llu "
          "tex_stash_ms=%llu stash_hit=%llu tex_key_ms=%llu tex_hit=%llu tex_post_ms=%llu r52[tf_hit=%llu tf_expire=%llu tf_populate=%llu] r50tr[loaded=%llu disk_hit=%llu appended=%llu load_ms=%llu save_ms=%llu entries=%zu cap=%zu] r51[reg_flat=%llu reg_legacy=%llu] "
          "r53[bulk_calls=%llu bulk_regs=%llu bulk_cp=%llu shared=%llu "
          "shared_MB=%llu fp=%llu vmis=%llu unk=%llu] "
          "r54d[memo_pop=%llu stable_serve=%llu expire_hits=%llu "
          "expire_draws=%llu slot_mismatch=%llu no_entry=%llu "
          "pinned_MB=%llu pop_skip_cap=%llu]\n",
          (unsigned long long)im.draws_prepared,
          (unsigned long long)(im.r49_gate_ns/1000000),
          (unsigned long long)(im.r49_vs_ns/1000000),
          (unsigned long long)(im.r49_ps_ns/1000000),
          (unsigned long long)(im.r49_re_ns/1000000),
          (unsigned long long)(im.r49_ssbo_read_ns/1000000),
          (unsigned long long)im.r49_ssbo_read_n,
          (unsigned long long)(im.r49_ssbo_read_dw*4/1048576),
          (unsigned long long)im.r49_tex_n,
          (unsigned long long)(im.r49_tex_stash_ns/1000000),
          (unsigned long long)im.r49_stash_hit,
          (unsigned long long)(im.r49_tex_key_ns/1000000),
          (unsigned long long)im.r49_tex_hit,
          (unsigned long long)(im.r49_tex_cache_ns/1000000),
          (unsigned long long)im.r52_tf_hit,
          (unsigned long long)im.r52_tf_expire,
          (unsigned long long)im.r52_tf_populate,
          (unsigned long long)im.r50_tr_loaded_n,
          (unsigned long long)im.r50_tr_disk_hit,
          (unsigned long long)im.r50_tr_appended,
          (unsigned long long)(im.r50_tr_load_ns/1000000),
          (unsigned long long)(im.r50_tr_save_ns/1000000),
          im.shader_cache.size(), Impl::r50_shader_cap(),
          (unsigned long long)im.r51_reg_flat_hit,
          (unsigned long long)im.r51_reg_legacy,
          (unsigned long long)im.r53_bulk_calls,
          (unsigned long long)im.r53_bulk_regs,
          (unsigned long long)im.r53_bulk_cp,
          (unsigned long long)im.r53_shared_hit,
          (unsigned long long)(im.r53_shared_bytes >> 20),
          (unsigned long long)im.r53_fp_calls,
          (unsigned long long)im.r53_verify_mismatch,
          (unsigned long long)im.r53_unknown,
          (unsigned long long)im.r54_tf_memo_pop,
          (unsigned long long)im.r54_tf_stable_serve,
          (unsigned long long)im.r54_tf_expire_hits,
          (unsigned long long)im.r54_tf_expire_draws,
          (unsigned long long)im.r54_tf_slot_mismatch,
          (unsigned long long)im.r54_tf_no_entry,
          (unsigned long long)(im.r54_tf_pinned_bytes >> 20),
          (unsigned long long)im.r54_tf_pop_skip_cap);
      if (Impl::diag_timing() && im.draws_prepared % 6000 == 0)
        std::fprintf(stderr,
            "R54_PREP small[hit=%llu decode=%llu change=%llu vok=%llu "
            "vmis=%llu inval=%llu entries=%zu] fp_reads=%llu "
            "hook_skip=%llu\n",
            (unsigned long long)im.r54_small_hit,
            (unsigned long long)im.r54_small_decode,
            (unsigned long long)im.r54_small_change,
            (unsigned long long)im.r54_small_verify_ok,
            (unsigned long long)im.r54_small_verify_mismatch,
            (unsigned long long)im.r54_small_inval,
            im.attr_small_cache.size(),
            (unsigned long long)im.r54_fp_reads,
            (unsigned long long)im.r54_hook_skip);
      if (Impl::diag_timing() && im.draws_prepared % 6000 == 0)
        std::fprintf(stderr,
            "R56A_PREP pool_reuse=%llu vf_n=%llu vf_dup=%llu\n",
            (unsigned long long)im.r56a_pool_reuse,
            (unsigned long long)im.r56a_vf_n,
            (unsigned long long)im.r56a_vf_dup);
      const bool sink_ok = im.sink ? im.sink(prepared, error) : true;
      im.reclaim_pool(prepared);
      return sink_ok;
    }
    case 0x34: case 0x35:
      error = "DRAW_INDX_BIN nao suportado (predicated tiling)";
      ++im.draws_rejected;
      return false;
    case 0x3B:  // INVALIDATE_STATE: overlay pode ficar stale
      if (std::getenv("F1_DIAG_RESOLVE")) {
        static uint64_t diag_n = 0;
        if (++diag_n <= 20 || diag_n % 600 == 0)
          std::fprintf(stderr,
                       "DIAG_INVALIDATE_STATE payload=0x%08x overlay=%zu "
                       "rb_copy_dest_overlay=0x%08x n=%llu\n",
                       payload.empty() ? 0u : payload[0], im.overlay.size(),
                       im.reg_read(reg::kRbCopyDestBase),
                       (unsigned long long)diag_n);
      }
      im.overlay_clear();
      // Rodada34 limpava o memo aqui; com INVALIDATE a cada ~5 draws
      // (29k/90s r43int) o memo nunca servia (hit=250). Rodada44
      // frente C: INVALIDATE e estado PM4, nao mutacao de memoria
      // guest; memo sobrevive como tex_fp/ssbo_cache ja sobreviviam,
      // com invalidacao exata por resolve sobreposto e janela
      // 16 hits/4096 draws. F1_R44C_HASH_MEMO=0 = legado (limpa).
      if (!Impl::r44c_hash_memo()) im.hash_memo.clear();
      handled = false;  // CP também trata (no-op lá)
      return true;
    default:
      handled = false;
      return true;
  }
}

}  // namespace xenos_draw
