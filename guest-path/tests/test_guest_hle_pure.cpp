// Testes host da logica pura (paths, tempo NT, SHA). Compilar:
//   g++ -std=c++20 -O2 -Wall -Wextra -o /tmp/test_guest_hle_pure test_guest_hle_pure.cpp
#include "../guest-hle-pure.h"
#include <cstdio>
#include <string>
using namespace guest_hle_pure;
static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { \
    std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); ++failures; } } while (0)
static std::string hex(const uint8_t* p, size_t n) {
    std::string s; char b[3];
    for (size_t i = 0; i < n; ++i) { std::snprintf(b, 3, "%02x", p[i]); s += b; }
    return s;
}
int main() {
    // paths
    auto r = resolve_guest_path("game:\\cars\\F1\\file.PSSG", {});
    CHECK(r.valid && r.mount == Mount::game && r.relative == "cars/F1/file.PSSG");
    r = resolve_guest_path("\\Device\\Cdrom0\\default.xex", {});
    CHECK(r.valid && r.mount == Mount::game && r.relative == "default.xex");
    r = resolve_guest_path("\\Device\\Harddisk0\\Partition1\\tracks\\a.bin", {});
    CHECK(r.valid && r.mount == Mount::game && r.relative == "tracks/a.bin");
    r = resolve_guest_path("cache:\\shader\\x.bin", {});
    CHECK(r.valid && r.mount == Mount::cache && r.relative == "shader/x.bin");
    r = resolve_guest_path("ShaderDumpxe:\\CompareBackEnds", {});
    CHECK(!r.valid && r.mount == Mount::none);
    r = resolve_guest_path("game:\\a\\..\\b\\c.txt", {});
    CHECK(r.valid && r.relative == "b/c.txt");
    r = resolve_guest_path("game:\\..\\escape.txt", {});
    CHECK(!r.valid);
    r = resolve_guest_path("relative\\file.txt", {});
    CHECK(r.valid && r.mount == Mount::game && r.relative == "relative/file.txt");
    r = resolve_guest_path("\\??\\game:\\x.txt",
        {{"game:", "\\Device\\Cdrom0"}});
    CHECK(r.valid && r.mount == Mount::game && r.relative == "x.txt");
    r = resolve_guest_path("save:\\profile\\save.dat", {});
    CHECK(r.valid && r.mount == Mount::save);
    // tempo NT: 2026-12-21 01:42:46 UTC (weekday seg=1)
    TimeFields f{2026,12,21,1,42,46,500,1};
    uint64_t ticks = fields_to_nt_ticks(f);
    TimeFields g = nt_ticks_to_fields(ticks);
    CHECK(g.year==2026 && g.month==12 && g.day==21 && g.hour==1 &&
          g.minute==42 && g.second==46 && g.milliseconds==500 && g.weekday==1);
    // 1970-01-01 00:00 UTC = 116444736000000000 ticks, quinta (4)
    g = nt_ticks_to_fields(116444736000000000ull);
    CHECK(g.year==1970 && g.month==1 && g.day==1 && g.weekday==4);
    // SHA vetores FIPS ("abc" e vazio, update em pedacos)
    { Sha1 s; s.update((const uint8_t*)"a",1); s.update((const uint8_t*)"bc",2);
      auto d=s.finish();
      CHECK(hex(d.data(),20)=="a9993e364706816aba3e25717850c26c9cd0d89d"); }
    { Sha1 s; auto d=s.finish();
      CHECK(hex(d.data(),20)=="da39a3ee5e6b4b0d3255bfef95601890afd80709"); }
    { Sha256 s; s.update((const uint8_t*)"abc",3); auto d=s.finish();
      CHECK(hex(d.data(),32)=="ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"); }
    { Sha512 s; s.update((const uint8_t*)"abc",3); auto d=s.finish();
      CHECK(hex(d.data(),64)=="ddaf35a193617abacc417349ae20413112e6fa4e89a97ea20a9eeee64b55d39a"
                              "2192992a274fc1a836ba3c23a3feebbd454d4423643ce80e2a9ac94fa54ca49f"); }
    { Sha512 s(true); s.update((const uint8_t*)"abc",3); auto d=s.finish();
      CHECK(hex(d.data(),48)=="cb00753f45a35e8bb5a03d699ac65007272c32ab0eded1631a8b605a43ff5bed"
                              "8086072ba1e7cc2358baeca134c825a7"); }
    // mensagem longa (>1 bloco) SHA-256: 1.000.000 x 'a'
    { Sha256 s; std::string chunk(1000,'a');
      for (int i=0;i<1000;++i) s.update((const uint8_t*)chunk.data(),1000);
      auto d=s.finish();
      CHECK(hex(d.data(),32)=="cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0"); }
    std::printf(failures ? "FAILURES=%d\n" : "ALL PASS\n", failures);
    return failures ? 1 : 0;
}
