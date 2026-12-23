// Rodada33 frente B: testes do ResolveStash (stash decoded linear por
// dest+geracao). Cobertura: equivalencia byte a byte com
// decode_texture_mips_rgba8 sobre o guest tiled que o pack escreveria,
// bandas/cobertura, geracao, mismatch estrito, reset de geometria,
// invalidacao por overlap, LRU e sync preguicoso do modo 2.
#include "xenos_draw/xenos_draw.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>

using namespace xenos_draw;

static int failures = 0;
#define CHECK(cond, msg)                                        \
  do {                                                          \
    if (!(cond)) {                                              \
      std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, msg);  \
      ++failures;                                               \
    }                                                           \
  } while (0)

// Pixels host RGBA deterministas.
static std::vector<uint8_t> make_pixels(uint32_t w, uint32_t h, uint8_t seed) {
  std::vector<uint8_t> px(size_t(w) * h * 4);
  for (uint32_t y = 0; y < h; ++y)
    for (uint32_t x = 0; x < w; ++x) {
      uint8_t* p = &px[(size_t(y) * w + x) * 4];
      p[0] = uint8_t(seed + x * 3 + y);
      p[1] = uint8_t(seed + x + y * 5);
      p[2] = uint8_t(seed + x * 7 + y * 11);
      p[3] = uint8_t(200 + ((x + y) & 31));
    }
  return px;
}

static ResolveStash::PutRect put(uint32_t dest, uint32_t pitch, uint32_t height,
                                 uint32_t x, uint32_t y, uint32_t w, uint32_t h,
                                 const uint8_t* pixels, bool swap = false,
                                 bool bgra = false, bool synced = true) {
  ResolveStash::PutRect p;
  p.dest = dest; p.pitch = pitch; p.height = height; p.format = 6;
  p.endian = Endian::k8in32; p.swap = swap; p.guest_tiled = true;
  p.x = x; p.y = y; p.w = w; p.h = h; p.pixels = pixels;
  p.src_bgra = bgra; p.guest_synced = synced;
  return p;
}

static TextureFetchConstant fetch(uint32_t dest, uint32_t w, uint32_t h) {
  TextureFetchConstant c;
  c.valid = true; c.type = 2; c.base_address = dest; c.format = 50;
  c.endian = Endian::k8in32; c.tiled = true; c.pitch_pixels = w;
  c.dimension = 1; c.width = w; c.height = h; c.swizzle = 0x688;
  return c;
}

// Guest tiled como o pack do sink_resolve escreveria (swap/endian).
static std::map<uint32_t, uint8_t> pack_guest(
    uint32_t dest, uint32_t pitch, const std::vector<uint8_t>& rgba,
    uint32_t w, uint32_t h, bool swap, Endian endian) {
  std::map<uint32_t, uint8_t> guest;
  for (uint32_t y = 0; y < h; ++y)
    for (uint32_t x = 0; x < w; ++x) {
      const uint8_t* px = &rgba[(size_t(y) * w + x) * 4];
      uint8_t r = px[0], g = px[1], b = px[2], a = px[3];
      if (swap) std::swap(r, b);
      const uint32_t word = gpu_swap32(
          (uint32_t(a) << 24) | (uint32_t(r) << 16) | (uint32_t(g) << 8) | b,
          endian);
      const uint32_t off = dest + xenos_tiled_offset_2d(x, y, pitch, 4);
      for (int i = 0; i < 4; ++i)
        guest[off + i] = uint8_t(word >> (8 * i));
    }
  return guest;
}

int main() {
  setenv("F1_R32B_STASH_ENTRIES", "2", 1);
  setenv("F1_R32B_STASH_MB", "64", 1);
  const uint32_t W = 128, H = 96, DEST = 0x100000;
  auto pixels = make_pixels(W, H, 7);

  // Equivalencia com decode do guest tiled, nos 4 combos swap x bgra.
  for (bool swap : {false, true}) {
    for (bool bgra : {false, true}) {
      ResolveStash stash;
      stash.set_mode_for_test(1);
      std::vector<uint8_t> host = pixels;
      if (bgra)
        for (size_t i = 0; i < host.size(); i += 4) std::swap(host[i], host[i + 2]);
      CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, H, host.data(), swap, bgra)),
            "put full");
      ResolveStash::Hit hit; int reason = -1;
      CHECK(stash.lookup(fetch(DEST, W, H), hit, reason) && reason == 0,
            "lookup hit");
      auto guest = pack_guest(DEST, W, pixels, W, H, swap, Endian::k8in32);
      auto read_guest = [&](uint32_t addr, std::span<std::byte> out) {
        for (size_t i = 0; i < out.size(); ++i) {
          auto it = guest.find(addr + uint32_t(i));
          out[i] = std::byte(it == guest.end() ? 0 : it->second);
        }
        return true;
      };
      DecodedTextureRgba8 decoded; std::string error;
      CHECK(decode_texture_mips_rgba8(read_guest, fetch(DEST, W, H), decoded,
                                      error),
            "decode guest");
      // r48: rb_swapped = decoded em ordem do readback; trocando R/B
      // volta a equivalencia byte a byte com o decode guest. Sem
      // rbflag (rollback) rb_swapped=0 e a equivalencia e direta.
      auto& lvl0 = hit.decoded->levels[0];
      std::vector<uint8_t> stash_rgba(lvl0.data(), lvl0.data() + lvl0.size());
      if (hit.rb_swapped)
        for (size_t i = 0; i < stash_rgba.size(); i += 4)
          std::swap(stash_rgba[i], stash_rgba[i + 2]);
      CHECK(decoded.levels.size() == 1 &&
                decoded.levels[0].rgba == stash_rgba,
            "stash == decode byte a byte (modulo rb_swapped r48)");
    }
  }

  // Bandas: incompleto nao da hit; completo da; geracao sobe por banda;
  // update parcial pos-completo mantem hit com conteudo novo na banda.
  {
    ResolveStash stash; stash.set_mode_for_test(1);
    auto band0 = make_pixels(W, 32, 1);
    auto band1 = make_pixels(W, 32, 2);
    auto band2 = make_pixels(W, 32, 3);
    ResolveStash::Hit hit; int reason = -1;
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, 32, band0.data())), "b0");
    CHECK(!stash.lookup(fetch(DEST, W, H), hit, reason) && reason == 2,
          "incompleto sem hit");
    CHECK(stash.put_rect(put(DEST, W, H, 0, 32, W, 32, band1.data())), "b1");
    const uint64_t g1 = [&] {
      ResolveStash::Hit h2; int r2;
      (void)stash.lookup(fetch(DEST, W, H), h2, r2);
      return h2.generation;
    }();
    CHECK(stash.put_rect(put(DEST, W, H, 0, 64, W, 32, band2.data())), "b2");
    CHECK(stash.lookup(fetch(DEST, W, H), hit, reason), "completo hit");
    CHECK(hit.generation > g1, "geracao monotonica");
    const uint64_t g_full = hit.generation;
    auto band0b = make_pixels(W, 32, 99);
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, 32, band0b.data())), "b0b");
    CHECK(stash.lookup(fetch(DEST, W, H), hit, reason) &&
              hit.generation > g_full,
          "parcial pos-completo hit nova geracao");
    // Banda0 nova (decoded [b,g,r,a] sem swap) + banda1 antiga intacta.
    const auto& rgba = hit.decoded->levels[0].rgba;
    // swap=0,bgra=0: legado decoded=[b,g,r,a]; r48 rb_swapped guarda
    // [r,g,b,a] (ordem do readback).
    const int c0 = hit.rb_swapped ? 0 : 2, c2 = hit.rb_swapped ? 2 : 0;
    CHECK(rgba[0] == band0b[c0] && rgba[2] == band0b[c2], "banda0 atualizada");
    const size_t row32 = size_t(32) * W * 4;
    CHECK(rgba[row32] == band1[c0] && rgba[row32 + 2] == band1[c2],
          "banda1 preservada");
    // Mismatch estrito.
    auto c = fetch(DEST, W, H); c.height = H / 2;
    CHECK(!stash.lookup(c, hit, reason) && reason == 3, "mismatch dims");
    c = fetch(DEST, W, H); c.mip_address = 0x200000; c.mip_max = 2;
    CHECK(!stash.lookup(c, hit, reason) && reason == 7, "mismatch mip");
    c = fetch(DEST, W, H); c.endian = Endian::kNone;
    CHECK(!stash.lookup(c, hit, reason) && reason == 5, "mismatch endian");
    c = fetch(DEST, W, H); c.tiled = false;
    CHECK(!stash.lookup(c, hit, reason) && reason == 6, "mismatch tiled");
    c = fetch(DEST, W, H); c.format = 18;
    CHECK(!stash.lookup(c, hit, reason) && reason == 4, "mismatch fmt");
    c = fetch(0x300000, W, H);
    CHECK(!stash.lookup(c, hit, reason) && reason == 1, "sem entrada");
    // Reset de geometria: altura muda -> cobertura zera.
    CHECK(stash.put_rect(put(DEST, W, 64, 0, 0, W, 32, band0.data())),
          "put nova geometria");
    CHECK(!stash.lookup(fetch(DEST, W, 64), hit, reason) && reason == 2,
          "reset incompleto");
  }

  // Overlap: outro dest sobreposto invalida; mesmo dest mantem.
  {
    ResolveStash stash; stash.set_mode_for_test(1);
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, H, pixels.data())), "put");
    stash.invalidate_overlap(DEST, uint64_t(W) * H * 4, DEST);
    CHECK(stash.has_entry(DEST), "overlap mesmo dest mantem");
    stash.invalidate_overlap(DEST + 4096, 8192, DEST + 4096);
    CHECK(!stash.has_entry(DEST), "overlap outro dest invalida");
  }

  // LRU cap 2 entradas: tocar a antiga protege; a outra sai.
  {
    ResolveStash stash; stash.set_mode_for_test(1);
    const uint32_t A = 0x100000, B = 0x200000, C = 0x300000;
    CHECK(stash.put_rect(put(A, W, H, 0, 0, W, H, pixels.data())), "put A");
    CHECK(stash.put_rect(put(B, W, H, 0, 0, W, H, pixels.data())), "put B");
    ResolveStash::Hit hit; int reason;
    CHECK(stash.lookup(fetch(A, W, H), hit, reason), "touch A");
    CHECK(stash.put_rect(put(C, W, H, 0, 0, W, H, pixels.data())), "put C");
    CHECK(stash.has_entry(A) && stash.has_entry(C) && !stash.has_entry(B),
          "LRU evicta B");
    CHECK(stash.entries() == 2, "cap entradas");
  }

  // Modo 2: put dirty sem pack; sync escreve o guest tiled identico ao
  // pack; evict de dirty sincroniza antes de apagar.
  {
    ResolveStash stash; stash.set_mode_for_test(2);
    std::map<uint32_t, uint8_t> guest;
    stash.set_writer([&](uint32_t addr, std::span<const std::byte> data) {
      for (size_t i = 0; i < data.size(); ++i)
        guest[addr + uint32_t(i)] = uint8_t(data[i]);
      return true;
    });
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, H, pixels.data(), false,
                             false, /*synced=*/false)),
          "put dirty");
    CHECK(guest.empty(), "sem pack no modo2");
    CHECK(stash.sync_dest(DEST), "sync");
    auto expected = pack_guest(DEST, W, pixels, W, H, false, Endian::k8in32);
    CHECK(guest == expected, "sync == pack tiled");
    // Dirty de novo + evict por LRU (cap 2): sync antes de apagar.
    const uint32_t B = 0x200000, C = 0x300000;
    auto px2 = make_pixels(W, H, 42);
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, H, px2.data(), false,
                             false, false)),
          "put dirty 2");
    CHECK(stash.put_rect(put(B, W, H, 0, 0, W, H, pixels.data())), "put B");
    CHECK(stash.put_rect(put(C, W, H, 0, 0, W, H, pixels.data())), "put C");
    CHECK(!stash.has_entry(DEST), "evict dirty");
    auto expected2 = pack_guest(DEST, W, px2, W, H, false, Endian::k8in32);
    bool same = true;
    for (const auto& [addr, byte] : expected2)
      if (guest[addr] != byte) same = false;
    CHECK(same, "evict sincronizou guest");
  }

  // r48 censo put morto: put full repetido sem hit = 1 put morto
  // inteiro; hit consome o pending (overwrite seguinte nao e morto).
  {
    ResolveStash stash; stash.set_mode_for_test(1);
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, H, pixels.data())), "c1");
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, H, pixels.data())), "c2");
    CHECK(stash.stats().dead_overwrite_px == uint64_t(W) * H,
          "censo dead_overwrite");
    CHECK(stash.stats().dead_put_full == 1, "censo dead_put_full");
    ResolveStash::Hit hit; int reason;
    CHECK(stash.lookup(fetch(DEST, W, H), hit, reason), "censo hit");
    CHECK(stash.stats().consumed_hit_px == uint64_t(W) * H,
          "censo consumed_hit");
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, H, pixels.data())), "c3");
    CHECK(stash.stats().dead_overwrite_px == uint64_t(W) * H,
          "censo sem morto pos-hit");
  }

  // r52a zero-copy adopt: full-cover adota buffer externo sem copia;
  // lookup/sync leem do ext; banda parcial materializa; rollback
  // F1_R52_PUT_ZC=0 ignora adocao e copia (owner nao consumido).
  {
    ResolveStash stash; stash.set_mode_for_test(2);
    std::map<uint32_t, uint8_t> guest;
    stash.set_writer([&](uint32_t addr, std::span<const std::byte> data) {
      for (size_t i = 0; i < data.size(); ++i)
        guest[addr + uint32_t(i)] = uint8_t(data[i]);
      return true;
    });
    auto buf = std::make_shared<std::vector<uint8_t>>(pixels);
    auto pr = put(DEST, W, H, 0, 0, W, H, buf->data(), false, false, false);
    pr.adopt_owner = buf;
    pr.adopt_data = buf->data();
    pr.adopt_size = buf->size();
    pr.adopt_vk_buffer = 0x1234000ull;  // r53a handle ficticio
    pr.adopt_vk_offset = 64;
    CHECK(stash.put_rect(pr), "adopt put");
    const bool zc_off = [] {
      const char* e = std::getenv("F1_R52_PUT_ZC");
      const char* r = std::getenv("F1_R48_STASH_RBFLAG");
      return (e && std::strcmp(e, "0") == 0) ||
             (r && std::strcmp(r, "0") == 0);  // sem rbflag nao adota
    }();
    CHECK(stash.stats().adopt_put == (zc_off ? 0u : 1u), "adopt census");
    ResolveStash::Hit hit; int reason;
    CHECK(stash.lookup(fetch(DEST, W, H), hit, reason), "adopt hit");
    auto& al = hit.decoded->levels[0];
    {
      std::vector<uint8_t> expect(al.data(), al.data() + al.size());
      const char* r = std::getenv("F1_R48_STASH_RBFLAG");
      if (r && std::strcmp(r, "0") == 0)
        for (size_t i = 0; i < expect.size(); i += 4)
          std::swap(expect[i], expect[i + 2]);
      // rbflag on: decoded=readback=pixels (rb_swapped so marca).
      // rbflag off: decoded trocado na copia; volta = pixels.
      CHECK(expect == pixels, "adopt bytes == pixels (modulo rb)");
    }
    if (!zc_off) CHECK(al.rgba.empty() && al.ext_data == buf->data(),
                       "adopt sem copia (ext)");
    if (!zc_off) CHECK(al.ext_vk_buffer == 0x1234000ull &&
                           al.ext_vk_offset == 64,
                       "r53a adopt_vk propagado p/ nivel");
    CHECK(stash.sync_dest(DEST), "adopt sync");
    CHECK(guest == pack_guest(DEST, W, pixels, W, H, false,
                              Endian::k8in32),
          "adopt sync == pack");
    // Banda parcial sobre adotado: materializa e sobrescreve a banda.
    auto band = make_pixels(W, 32, 99);
    CHECK(stash.put_rect(put(DEST, W, H, 0, 0, W, 32, band.data(), false,
                             false, false)),
          "banda pos-adopt");
    if (!zc_off) CHECK(stash.stats().adopt_materialize == 1,
                       "materialize census");
    CHECK(stash.lookup(fetch(DEST, W, H), hit, reason), "hit pos-banda");
    auto& bl = hit.decoded->levels[0];
    if (!zc_off) CHECK(bl.ext_vk_buffer == 0 && bl.ext_data == nullptr,
                       "r53a materialize limpa ext_vk");
    if (!zc_off)
      CHECK(std::memcmp(bl.data(), band.data(), band.size()) == 0 &&
                std::memcmp(bl.data() + band.size(),
                            pixels.data() + band.size(),
                            pixels.size() - band.size()) == 0,
            "banda + resto adotado preservados");
  }

  if (failures == 0) std::printf("resolve_stash_test PASS\n");
  return failures ? 1 : 0;
}
