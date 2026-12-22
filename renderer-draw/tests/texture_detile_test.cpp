// Teste CPU do detile Xenos 2D + mips + formatos (sem Vulkan).
// O padrão guest é tileado à mão com uma transcrição independente da
// fórmula de endereçamento (Xenia GetTiledOffset2D como especificação) e
// ancorado em vetores duros conhecidos; o decode tem que devolver os
// pixels esperados. Endian é aplicado na escrita guest (transformação é
// a própria inversa nos 3 modos), inclusive permutação de vizinhos
// menores que o grupo de endian (k_8 com 8in16, k_8_8 com 8in32).
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "xenos_draw/xenos_draw.h"

using namespace xenos_draw;

static int g_checks = 0;
static int g_failures = 0;
#define CHECK(cond)                                                     \
  do {                                                                  \
    ++g_checks;                                                         \
    if (!(cond)) {                                                      \
      ++g_failures;                                                     \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    }                                                                   \
  } while (0)

// Transcrição de referência do endereçamento tiled (independente da
// implementação em state.cpp; vetores duros abaixo ancoram as duas).
static uint32_t ref_tiled_offset(uint32_t x, uint32_t y, uint32_t pitch_blocks,
                                 uint32_t bytes_per_block) {
  uint32_t bpb_log2 = 0;
  while ((1u << bpb_log2) < bytes_per_block) ++bpb_log2;
  const int64_t pitch = (pitch_blocks + 31) / 32 * 32;
  const int64_t macro =
      ((int64_t(x) >> 5) + (int64_t(y) >> 5) * (pitch >> 5)) << (bpb_log2 + 7);
  const int64_t micro = ((x & 7) + ((y & 0xE) << 2)) << bpb_log2;
  const int64_t offset =
      macro + ((micro & ~int64_t(0xF)) << 1) + (micro & 0xF) + ((y & 1) << 4);
  return uint32_t(((offset & ~int64_t(0x1FF)) << 3) + ((y & 16) << 7) +
                  ((offset & 0x1C0) << 2) +
                  (((((y & 8) >> 2) + (x >> 3)) & 3) << 6) + (offset & 0x3F));
}

struct Guest {
  std::vector<uint8_t> mem = std::vector<uint8_t>(4u << 20, 0xCD);
  ReadGuestBytes reader() {
    return [this](uint32_t addr, std::span<std::byte> out) {
      if (uint64_t(addr) + out.size() > mem.size()) return false;
      std::memcpy(out.data(), mem.data() + addr, out.size());
      return true;
    };
  }
  // Escreve um elemento host (já na ordem de componentes) no guest,
  // aplicando o endian inverso no grupo que contém o elemento.
  void put_element(uint32_t addr, const uint8_t* host, uint32_t size,
                   Endian endian) {
    const uint32_t group = endian == Endian::k8in16 ? 2
                           : endian == Endian::kNone ? 1 : 4;
    if (size >= group) {
      std::vector<uint8_t> buf(host, host + size);
      for (uint32_t g = 0; g + group <= size; g += group)
        transform(buf.data() + g, endian);
      std::memcpy(mem.data() + addr, buf.data(), size);
      return;
    }
    const uint32_t chunk_start = addr & ~(group - 1);
    uint8_t chunk[4];
    std::memcpy(chunk, mem.data() + chunk_start, group);
    // Host -> guest: monta o chunk host com o elemento na posição e
    // transforma; vizinhos preservados via chunk guest atual transformado.
    transform(chunk, endian);
    std::memcpy(chunk + (addr - chunk_start), host, size);
    transform(chunk, endian);
    std::memcpy(mem.data() + chunk_start, chunk, group);
  }
  static void transform(uint8_t* g, Endian endian) {
    switch (endian) {
      case Endian::k8in16: std::swap(g[0], g[1]); break;
      case Endian::k8in32: std::swap(g[0], g[3]); std::swap(g[1], g[2]); break;
      case Endian::k16in32: std::swap(g[0], g[2]); std::swap(g[1], g[3]); break;
      default: break;
    }
  }
};

static TextureFetchConstant make_const(uint32_t format, uint32_t w, uint32_t h,
                                       bool tiled, Endian endian,
                                       uint32_t pitch_pixels,
                                       uint32_t base = 0x10000) {
  TextureFetchConstant c;
  c.valid = true;
  c.type = 2;
  c.format = format;
  c.width = w;
  c.height = h;
  c.dimension = 1;
  c.tiled = tiled;
  c.endian = endian;
  c.pitch_pixels = pitch_pixels;
  c.base_address = base;
  c.swizzle = 0 | (1 << 3) | (2 << 6) | (3 << 9);
  return c;
}

static std::array<uint8_t, 4> pixel(const std::vector<uint8_t>& rgba,
                                    uint32_t w, uint32_t x, uint32_t y) {
  const uint8_t* p = &rgba[(size_t(y) * w + x) * 4];
  return {p[0], p[1], p[2], p[3]};
}
static bool px_eq(const std::vector<uint8_t>& rgba, uint32_t w, uint32_t x,
                  uint32_t y, std::array<uint8_t, 4> want) {
  return pixel(rgba, w, x, y) == want;
}

// Bloco BC1 sólido: c0 = RGB565(r,g,b), índices todos 0.
static std::array<uint8_t, 8> bc1_solid(uint8_t r, uint8_t g, uint8_t b) {
  const uint16_t c0 = uint16_t(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
  std::array<uint8_t, 8> block{};
  std::memcpy(block.data(), &c0, 2);
  return block;
}
static std::array<uint8_t, 4> bc1_solid_expected(uint8_t r, uint8_t g, uint8_t b) {
  const uint32_t r5 = r >> 3, g6 = g >> 2, b5 = b >> 3;
  return {uint8_t((r5 << 3) | (r5 >> 2)), uint8_t((g6 << 2) | (g6 >> 4)),
          uint8_t((b5 << 3) | (b5 >> 2)), 255};
}

int main() {
  std::string error;

  // --- vetores duros do endereçamento tiled (pitch 32 blocos)
  CHECK(xenos_tiled_offset_2d(0, 0, 32, 4) == 0);
  CHECK(xenos_tiled_offset_2d(1, 0, 32, 4) == 4);
  CHECK(xenos_tiled_offset_2d(0, 1, 32, 4) == 16);
  CHECK(xenos_tiled_offset_2d(8, 0, 32, 4) == 64);
  CHECK(xenos_tiled_offset_2d(0, 16, 32, 4) == 2048);
  CHECK(xenos_tiled_offset_2d(31, 0, 32, 4) == 236);
  CHECK(xenos_tiled_offset_2d(0, 31, 32, 4) == 3984);
  CHECK(xenos_tiled_offset_2d(31, 31, 32, 1) == 2431);
  CHECK(xenos_tiled_offset_2d(31, 0, 32, 8) == 488);
  // Implementação == referência em grade ampla, todos os tamanhos de bloco.
  for (uint32_t bpb : {1u, 2u, 4u, 8u, 16u})
    for (uint32_t pitch : {32u, 64u, 96u, 128u})
      for (uint32_t y = 0; y < 96; ++y)
        for (uint32_t x = 0; x < pitch; ++x)
          CHECK(xenos_tiled_offset_2d(x, y, pitch, bpb) ==
                ref_tiled_offset(x, y, pitch, bpb));

  // --- tiled 8_8_8_8 64x64, endian 8in32, pitch 64 texels
  {
    Guest guest;
    auto c = make_const(6, 64, 64, true, Endian::k8in32, 64);
    for (uint32_t y = 0; y < 64; ++y)
      for (uint32_t x = 0; x < 64; ++x) {
        const uint8_t host[4] = {uint8_t(x * 4), uint8_t(y * 4), 128, 255};
        guest.put_element(c.base_address + ref_tiled_offset(x, y, 64, 4),
                          host, 4, c.endian);
      }
    std::vector<uint8_t> rgba;
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    bool all = rgba.size() == 64u * 64 * 4;
    for (uint32_t y = 0; y < 64 && all; ++y)
      for (uint32_t x = 0; x < 64; ++x)
        all &= px_eq(rgba, 64, x, y,
                     {uint8_t(x * 4), uint8_t(y * 4), 128, 255});
    CHECK(all);
  }

  // --- ordem de componentes: x = campo baixo (A8R8G8B8 + swizzle .zyxw
  // na view vira RGBA; aqui a saída é x,y,z,w crus)
  {
    Guest guest;
    auto c = make_const(6, 1, 1, false, Endian::k8in32, 32);
    const uint32_t word = 0x11223344;  // guest BE
    guest.mem[c.base_address + 0] = uint8_t(word >> 24);
    guest.mem[c.base_address + 1] = uint8_t(word >> 16);
    guest.mem[c.base_address + 2] = uint8_t(word >> 8);
    guest.mem[c.base_address + 3] = uint8_t(word);
    std::vector<uint8_t> rgba;
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0, {0x44, 0x33, 0x22, 0x11}));
  }

  // --- tiled BC1 64x32, endian 8in16, pitch 64 texels = 16 blocos
  {
    Guest guest;
    auto c = make_const(18, 64, 32, true, Endian::k8in16, 64);
    for (uint32_t by = 0; by < 8; ++by)
      for (uint32_t bx = 0; bx < 16; ++bx) {
        auto block = bc1_solid(uint8_t(bx * 16), uint8_t(by * 32), 200);
        guest.put_element(
            c.base_address + ref_tiled_offset(bx, by, 16, 8), block.data(),
            8, c.endian);
      }
    std::vector<uint8_t> rgba;
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    bool all = true;
    for (uint32_t by = 0; by < 8; ++by)
      for (uint32_t bx = 0; bx < 16; ++bx)
        all &= px_eq(rgba, 64, bx * 4 + 1, by * 4 + 2,
                     bc1_solid_expected(uint8_t(bx * 16), uint8_t(by * 32), 200));
    CHECK(all);
  }

  // --- tiled BC3 32x32, endian 16in32 (alpha interpolado + cor)
  {
    Guest guest;
    auto c = make_const(20, 32, 32, true, Endian::k16in32, 32);
    for (uint32_t by = 0; by < 8; ++by)
      for (uint32_t bx = 0; bx < 8; ++bx) {
        std::array<uint8_t, 16> block{};
        block[0] = 255;  // a0; a1=0, índices 0 -> alpha 255
        auto color = bc1_solid(0, 255, 0);
        std::memcpy(block.data() + 8, color.data(), 8);
        guest.put_element(
            c.base_address + ref_tiled_offset(bx, by, 8, 16), block.data(),
            16, c.endian);
      }
    std::vector<uint8_t> rgba;
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 32, 5, 7, bc1_solid_expected(0, 255, 0)));
  }

  // --- tiled k_8 128x64, endian 8in16 (vizinhos permutados no grupo)
  {
    Guest guest;
    auto c = make_const(2, 128, 64, true, Endian::k8in16, 128);
    for (uint32_t y = 0; y < 64; ++y)
      for (uint32_t x = 0; x < 128; ++x) {
        const uint8_t v = uint8_t((x * 3 + y * 5) & 0xFF);
        guest.put_element(c.base_address + ref_tiled_offset(x, y, 128, 1),
                          &v, 1, c.endian);
      }
    std::vector<uint8_t> rgba;
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    bool all = true;
    for (uint32_t y = 0; y < 64; ++y)
      for (uint32_t x = 0; x < 128; ++x) {
        const uint8_t v = uint8_t((x * 3 + y * 5) & 0xFF);
        all &= px_eq(rgba, 128, x, y, {v, v, v, v});  // 1 comp replica
      }
    CHECK(all);
  }

  // --- tiled 5_6_5 64x64 endian 8in16 + NPOT 48x32 8_8_8_8 pitch 64
  {
    Guest guest;
    auto c = make_const(4, 64, 64, true, Endian::k8in16, 64);
    for (uint32_t y = 0; y < 64; ++y)
      for (uint32_t x = 0; x < 64; ++x) {
        const uint16_t v = uint16_t((x & 31) | ((y & 63) << 5) |
                                    (((x + y) & 31) << 11));
        uint8_t host[2];
        std::memcpy(host, &v, 2);
        guest.put_element(c.base_address + ref_tiled_offset(x, y, 64, 2),
                          host, 2, c.endian);
      }
    std::vector<uint8_t> rgba;
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    auto exp5 = [](uint32_t v) { return uint8_t((v * 255 + 15) / 31); };
    auto exp6 = [](uint32_t v) { return uint8_t((v * 255 + 31) / 63); };
    bool all = true;
    for (uint32_t y = 0; y < 64; y += 7)
      for (uint32_t x = 0; x < 64; x += 5)
        all &= px_eq(rgba, 64, x, y,
                     {exp5(x & 31), exp6(y & 63), exp5((x + y) & 31), 255});
    CHECK(all);

    Guest guest2;
    auto c2 = make_const(6, 48, 32, true, Endian::kNone, 64);
    for (uint32_t y = 0; y < 32; ++y)
      for (uint32_t x = 0; x < 48; ++x) {
        const uint8_t host[4] = {uint8_t(x * 5), uint8_t(y * 8), 7, 255};
        guest2.put_element(c2.base_address + ref_tiled_offset(x, y, 64, 4),
                           host, 4, c2.endian);
      }
    CHECK(decode_texture_rgba8(guest2.reader(), c2, rgba, error));
    CHECK(px_eq(rgba, 48, 47, 31, {uint8_t(47 * 5), uint8_t(31 * 8), 7, 255}));
    CHECK(px_eq(rgba, 48, 0, 0, {0, 0, 7, 255}));
  }

  // --- formatos lineares (pitch 32 texels): campos baixos primeiro
  {
    Guest guest;
    std::vector<uint8_t> rgba;
    auto put16 = [&](uint32_t addr, uint16_t v, Endian e) {
      uint8_t host[2];
      std::memcpy(host, &v, 2);
      guest.put_element(addr, host, 2, e);
    };
    auto put32 = [&](uint32_t addr, uint32_t v, Endian e) {
      uint8_t host[4];
      std::memcpy(host, &v, 4);
      guest.put_element(addr, host, 4, e);
    };
    // 8_8 com 8in32: elemento menor que o grupo, vizinho permutado.
    auto c = make_const(10, 2, 1, false, Endian::k8in32, 32);
    put16(c.base_address, 0xA05F, c.endian);
    put16(c.base_address + 2, 0x1234, c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 2, 0, 0, {0x5F, 0xA0, 0, 255}));
    CHECK(px_eq(rgba, 2, 1, 0, {0x34, 0x12, 0, 255}));
    // 2_10_10_10
    c = make_const(7, 1, 1, false, Endian::k8in32, 32);
    put32(c.base_address, (2u << 30) | (700u << 20) | (300u << 10) | 100u,
          c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0,
                {uint8_t((100 * 255 + 511) / 1023),
                 uint8_t((300 * 255 + 511) / 1023),
                 uint8_t((700 * 255 + 511) / 1023), 170}));
    // 1_5_5_5 / 4_4_4_4 / 6_5_5
    c = make_const(3, 1, 1, false, Endian::k8in16, 32);
    put16(c.base_address, uint16_t((1u << 15) | (6u << 10) | (25u << 5) | 11u),
          c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(pixel(rgba, 1, 0, 0)[3] == 255);
    CHECK(pixel(rgba, 1, 0, 0)[0] == uint8_t((11 * 255 + 15) / 31));
    c = make_const(15, 1, 1, false, Endian::k8in16, 32);
    put16(c.base_address, uint16_t((9u << 12) | (5u << 8) | (12u << 4) | 2u),
          c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0, {34, 204, 85, 153}));
    c = make_const(5, 1, 1, false, Endian::k8in16, 32);
    put16(c.base_address, uint16_t((50u << 10) | (9u << 5) | 21u), c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(pixel(rgba, 1, 0, 0)[2] == uint8_t((50 * 255 + 31) / 63));
    // 16 / 16_16 / 16_16_16_16
    c = make_const(24, 1, 1, false, Endian::k8in16, 32);
    put16(c.base_address, 0x8000, c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0, {128, 128, 128, 128}));
    c = make_const(25, 1, 1, false, Endian::k8in32, 32);
    put32(c.base_address, 0x80004000u, c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0, {64, 128, 0, 255}));
    c = make_const(26, 1, 1, false, Endian::k8in32, 32);
    put32(c.base_address, 0xFFFF0000u, c.endian);
    put32(c.base_address + 4, 0x00008000u, c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0, {0, 255, 128, 0}));
    // 16_16_FLOAT (0.5, 1.0) e 10_11_11 (x=1.0)
    c = make_const(31, 1, 1, false, Endian::k8in32, 32);
    put32(c.base_address, (0x3C00u << 16) | 0x3800u, c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0, {128, 255, 0, 255}));
    c = make_const(16, 1, 1, false, Endian::k8in32, 32);
    put32(c.base_address, 0x1E0u /* exp 15, frac 0 -> 1.0 no campo x10 */,
          c.endian);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0, {255, 0, 0, 255}));
    // DXT5A (BC4 sólido 200) e DXN (x=200, y=100)
    c = make_const(59, 4, 4, false, Endian::kNone, 32);
    {
      std::array<uint8_t, 8> block{};
      block[0] = 200;
      guest.put_element(c.base_address, block.data(), 8, c.endian);
    }
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 4, 2, 2, {200, 200, 200, 200}));
    c = make_const(49, 4, 4, false, Endian::kNone, 32);
    {
      std::array<uint8_t, 16> block{};
      block[0] = 200;
      block[8] = 100;
      guest.put_element(c.base_address, block.data(), 16, c.endian);
    }
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 4, 2, 2, {200, 100, 0, 255}));
    // Sign gamma aceito (pass-through), signed é gate.
    c = make_const(6, 1, 1, false, Endian::kNone, 32);
    c.sign = {3, 3, 3, 0};
    put32(c.base_address, 0xFF804020u, Endian::kNone);
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 1, 0, 0, {0x20, 0x40, 0x80, 0xFF}));
    c.sign = {1, 0, 0, 0};
    CHECK(!decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(error.find("signed") != std::string::npos);
  }

  // --- mips separados tiled: DXT1 64x64, packed_mips=false, mip_max=3
  // Stride de cada nível mip: pitch 32 blocos x 32 blocos x 8 B = 8192.
  {
    Guest guest;
    auto c = make_const(18, 64, 64, true, Endian::k8in16, 64);
    c.mip_address = 0x40000;
    c.mip_max = 3;
    const uint8_t colors[4][3] = {{255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}};
    auto fill_level = [&](uint32_t addr, uint32_t blocks, uint32_t pitch_blocks,
                          int idx) {
      auto block = bc1_solid(colors[idx][0], colors[idx][1], colors[idx][2]);
      for (uint32_t by = 0; by < blocks; ++by)
        for (uint32_t bx = 0; bx < blocks; ++bx)
          guest.put_element(addr + ref_tiled_offset(bx, by, pitch_blocks, 8),
                            block.data(), 8, c.endian);
    };
    fill_level(c.base_address, 16, 16, 0);
    fill_level(c.mip_address, 8, 32, 1);           // 32x32
    fill_level(c.mip_address + 8192, 4, 32, 2);    // 16x16
    fill_level(c.mip_address + 16384, 2, 32, 3);   // 8x8
    DecodedTextureRgba8 decoded;
    CHECK(decode_texture_mips_rgba8(guest.reader(), c, decoded, error));
    CHECK(decoded.levels.size() == 4);
    if (decoded.levels.size() == 4) {
      for (uint32_t i = 0; i < 4; ++i) {
        CHECK(decoded.levels[i].level == i);
        CHECK(decoded.levels[i].width == (64u >> i));
        CHECK(px_eq(decoded.levels[i].rgba, decoded.levels[i].width, 1, 1,
                    bc1_solid_expected(colors[i][0], colors[i][1], colors[i][2])));
      }
    }
  }

  // --- mips separados lineares: 8_8_8_8 64x64, mip1 pitch 256 B, stride 8192
  {
    Guest guest;
    auto c = make_const(6, 64, 64, false, Endian::kNone, 64);
    c.mip_address = 0x40000;
    c.mip_max = 1;
    for (uint32_t y = 0; y < 64; ++y)
      for (uint32_t x = 0; x < 64; ++x) {
        const uint8_t host[4] = {10, 20, 30, 255};
        guest.put_element(c.base_address + (y * 64 + x) * 4, host, 4, c.endian);
      }
    for (uint32_t y = 0; y < 32; ++y)
      for (uint32_t x = 0; x < 32; ++x) {
        const uint8_t host[4] = {uint8_t(x * 8), uint8_t(y * 8), 99, 255};
        guest.put_element(c.mip_address + y * 256 + x * 4, host, 4, c.endian);
      }
    DecodedTextureRgba8 decoded;
    CHECK(decode_texture_mips_rgba8(guest.reader(), c, decoded, error));
    CHECK(decoded.levels.size() == 2);
    if (decoded.levels.size() == 2)
      CHECK(px_eq(decoded.levels[1].rgba, 32, 31, 31,
                  {uint8_t(31 * 8), uint8_t(31 * 8), 99, 255}));
  }

  // --- packed mips: DXT1 64x64 tiled, packed_level=2, mip_max=6
  // L1 separado (stride 8192); tail em mip+8192 com offsets em blocos:
  // L2(16px)=(4,0) L3(8)=(2,0) L4(4)=(1,0) L5(2)=(0,2) L6(1)=(0,1).
  {
    Guest guest;
    auto c = make_const(18, 64, 64, true, Endian::k8in16, 64);
    c.mip_address = 0x40000;
    c.mip_max = 6;
    c.packed_mips = true;
    const uint32_t tail = c.mip_address + 8192;
    struct PackedFill { uint32_t ox, oy, blocks; uint8_t r, g, b; };
    const PackedFill fills[] = {
        {4, 0, 4, 255, 0, 0},   // L2 16x16
        {2, 0, 2, 0, 255, 0},   // L3 8x8
        {1, 0, 1, 0, 0, 255},   // L4 4x4
        {0, 2, 1, 255, 255, 0}, // L5 2x2 (1 bloco)
        {0, 1, 1, 0, 255, 255}, // L6 1x1 (1 bloco)
    };
    for (const auto& f : fills) {
      auto block = bc1_solid(f.r, f.g, f.b);
      for (uint32_t by = 0; by < f.blocks; ++by)
        for (uint32_t bx = 0; bx < f.blocks; ++bx)
          guest.put_element(
              tail + ref_tiled_offset(f.ox + bx, f.oy + by, 32, 8),
              block.data(), 8, c.endian);
    }
    // Base e L1 sólidos p/ não falhar leitura.
    auto base_block = bc1_solid(40, 40, 40);
    for (uint32_t by = 0; by < 16; ++by)
      for (uint32_t bx = 0; bx < 16; ++bx)
        guest.put_element(c.base_address + ref_tiled_offset(bx, by, 16, 8),
                          base_block.data(), 8, c.endian);
    auto l1_block = bc1_solid(80, 80, 80);
    for (uint32_t by = 0; by < 8; ++by)
      for (uint32_t bx = 0; bx < 8; ++bx)
        guest.put_element(c.mip_address + ref_tiled_offset(bx, by, 32, 8),
                          l1_block.data(), 8, c.endian);
    DecodedTextureRgba8 decoded;
    CHECK(decode_texture_mips_rgba8(guest.reader(), c, decoded, error));
    CHECK(decoded.packed_level == 2);
    CHECK(decoded.levels.size() == 7);
    if (decoded.levels.size() == 7) {
      for (uint32_t i = 0; i < 5; ++i) {
        const auto& level = decoded.levels[2 + i];
        CHECK(px_eq(level.rgba, level.width, 0, 0,
                    bc1_solid_expected(fills[i].r, fills[i].g, fills[i].b)));
      }
    }
  }

  // --- base packed pequeno: DXT1 16x16 tiled packed, offset (4,0) blocos
  {
    Guest guest;
    auto c = make_const(18, 16, 16, true, Endian::k8in16, 32);
    c.packed_mips = true;
    auto block = bc1_solid(255, 128, 0);
    for (uint32_t by = 0; by < 4; ++by)
      for (uint32_t bx = 0; bx < 4; ++bx)
        guest.put_element(c.base_address + ref_tiled_offset(4 + bx, by, 32, 8),
                          block.data(), 8, c.endian);
    std::vector<uint8_t> rgba;
    CHECK(decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(px_eq(rgba, 16, 3, 3, bc1_solid_expected(255, 128, 0)));
  }

  // --- packed mais largo que alto: 64x16 8_8_8_8, base no tail (0,16)
  // e mips no tail do mip_address: L1 32x8 offset (0,8), L3 8x2 offset (32,0).
  {
    Guest guest;
    auto c = make_const(6, 64, 16, true, Endian::kNone, 64);
    c.packed_mips = true;
    c.mip_address = 0x40000;
    c.mip_max = 3;
    for (uint32_t y = 0; y < 16; ++y)
      for (uint32_t x = 0; x < 64; ++x) {
        const uint8_t host[4] = {uint8_t(x * 4), uint8_t(y * 16), 1, 255};
        guest.put_element(c.base_address + ref_tiled_offset(x, 16 + y, 64, 4),
                          host, 4, c.endian);
      }
    for (uint32_t y = 0; y < 8; ++y)
      for (uint32_t x = 0; x < 32; ++x) {
        const uint8_t host[4] = {200, uint8_t(y * 32), 2, 255};
        guest.put_element(c.mip_address + ref_tiled_offset(x, 8 + y, 64, 4),
                          host, 4, c.endian);
      }
    for (uint32_t y = 0; y < 2; ++y)
      for (uint32_t x = 0; x < 8; ++x) {
        const uint8_t host[4] = {3, 4, 5, 255};
        guest.put_element(c.mip_address + ref_tiled_offset(32 + x, y, 64, 4),
                          host, 4, c.endian);
      }
    DecodedTextureRgba8 decoded;
    CHECK(decode_texture_mips_rgba8(guest.reader(), c, decoded, error));
    CHECK(decoded.packed_level == 0);
    CHECK(decoded.levels.size() == 4);
    if (decoded.levels.size() == 4) {
      CHECK(px_eq(decoded.levels[0].rgba, 64, 63, 15,
                  {uint8_t(63 * 4), uint8_t(15 * 16), 1, 255}));
      CHECK(px_eq(decoded.levels[1].rgba, 32, 0, 7,
                  {200, uint8_t(7 * 32), 2, 255}));
      CHECK(px_eq(decoded.levels[3].rgba, 8, 7, 1, {3, 4, 5, 255}));
    }
  }

  // --- NPOT packed: 48x32, packed_level=1, L1 24x16 offset y=16 texels
  {
    Guest guest;
    auto c = make_const(6, 48, 32, true, Endian::kNone, 64);
    c.packed_mips = true;
    c.mip_address = 0x40000;
    c.mip_max = 1;
    for (uint32_t y = 0; y < 32; ++y)
      for (uint32_t x = 0; x < 48; ++x) {
        const uint8_t host[4] = {9, 9, 9, 255};
        guest.put_element(c.base_address + ref_tiled_offset(x, y, 64, 4),
                          host, 4, c.endian);
      }
    for (uint32_t y = 0; y < 16; ++y)
      for (uint32_t x = 0; x < 24; ++x) {
        const uint8_t host[4] = {uint8_t(x * 10), uint8_t(y * 16), 3, 255};
        guest.put_element(c.mip_address + ref_tiled_offset(x, 16 + y, 32, 4),
                          host, 4, c.endian);
      }
    DecodedTextureRgba8 decoded;
    CHECK(decode_texture_mips_rgba8(guest.reader(), c, decoded, error));
    CHECK(decoded.packed_level == 1);
    CHECK(decoded.levels.size() == 2);
    if (decoded.levels.size() == 2)
      CHECK(px_eq(decoded.levels[1].rgba, 24, 23, 15,
                  {uint8_t(23 * 10), uint8_t(15 * 16), 3, 255}));
  }

  // --- gates nomeados
  {
    Guest guest;
    std::vector<uint8_t> rgba;
    auto c = make_const(6, 32, 32, true, Endian::kNone, 32);
    c.dimension = 3;
    CHECK(!decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(error.find("cube") != std::string::npos);
    c = make_const(11, 32, 32, true, Endian::kNone, 32);  // Cr_Y1_Cb_Y0
    CHECK(!decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(error.find("TextureFormat 11") != std::string::npos);
    c = make_const(6, 32, 32, true, Endian::kNone, 32);
    c.exp_adjust = -2;
    CHECK(!decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(error.find("exp_adjust") != std::string::npos);
    c = make_const(6, 32, 32, true, Endian::kNone, 32);
    c.stacked = true;
    c.depth_or_stack = 4;
    CHECK(!decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(error.find("stacked") != std::string::npos);
    c = make_const(6, 32, 32, true, Endian::kNone, 32);
    c.base_address = 0x3FF800;  // leitura fora do guest de teste (4 MiB)
    CHECK(!decode_texture_rgba8(guest.reader(), c, rgba, error));
    CHECK(error.find("fora de range") != std::string::npos);
  }

  if (g_failures == 0) {
    std::printf("texture_detile_test PASS (%d checks)\n", g_checks);
    return 0;
  }
  std::fprintf(stderr, "texture_detile_test FAIL (%d/%d)\n", g_failures, g_checks);
  return 1;
}
