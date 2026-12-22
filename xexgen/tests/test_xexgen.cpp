// Teste host do gerador mapped_guest.bin contra fixtures sintéticas.
// Uso: test_xexgen <dir-fixtures>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

#include "../include/f1_xexgen.h"

static std::vector<uint8_t> read_file(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return {};
    f.seekg(0, std::ios::end);
    auto n = f.tellg();
    f.seekg(0);
    std::vector<uint8_t> data;
    data.resize(size_t(n));
    f.read(reinterpret_cast<char*>(data.data()), n);
    return data;
}

static int failures = 0;
static void check(bool cond, const char* what) {
    std::printf("%s %s\n", cond ? "ok  " : "FAIL", what);
    if (!cond) failures++;
}

int main(int argc, char** argv) {
    if (argc != 2) { std::printf("uso: %s <fixtures>\n", argv[0]); return 2; }
    std::string dir = argv[1];
    auto expected = read_file(dir + "/expected_mapped.bin");
    check(!expected.empty(), "expected_mapped.bin lido");

    const char* good[] = {"none_none", "basic_none", "lzx_none",
                          "none_aes", "basic_aes", "lzx_aes"};
    for (const char* name : good) {
        auto xex = read_file(dir + "/" + name + ".xex");
        std::vector<uint8_t> out;
        auto r = f1_xexgen::generate_mapped_image(xex.data(), xex.size(), out);
        char msg[256];
        std::snprintf(msg, sizeof(msg), "%s gera ok (%s)", name, r.error.c_str());
        check(r.ok, msg);
        if (!r.ok) continue;
        std::snprintf(msg, sizeof(msg), "%s bytes == esperado", name);
        check(out == expected, msg);
        std::snprintf(msg, sizeof(msg),
                      "%s base/entry/imports/sections", name);
        check(r.image_base == 0x82000000 && r.entry_point == 0x82001000 &&
              r.imports_patched == 2 && r.sections == 2 &&
              r.image_size == expected.size(), msg);
    }

    // Rodada 5: .reloc descartável estourando o fim da imagem (bug v195 no
    // título real) tem que gerar ok, bytes == esperado, 3 seções.
    auto expected_reloc = read_file(dir + "/expected_reloc_overflow.bin");
    check(!expected_reloc.empty(), "expected_reloc_overflow.bin lido");
    const char* reloc[] = {"reloc_overflow", "reloc_overflow_basic",
                           "reloc_overflow_lzx"};
    for (const char* name : reloc) {
        auto xex = read_file(dir + "/" + name + ".xex");
        std::vector<uint8_t> out;
        auto r = f1_xexgen::generate_mapped_image(xex.data(), xex.size(), out);
        char msg[256];
        std::snprintf(msg, sizeof(msg), "%s gera ok (%s)", name, r.error.c_str());
        check(r.ok, msg);
        if (!r.ok) continue;
        std::snprintf(msg, sizeof(msg), "%s bytes == esperado", name);
        check(out == expected_reloc, msg);
        std::snprintf(msg, sizeof(msg), "%s sections/imports/image_size", name);
        check(r.sections == 3 && r.imports_patched == 2 &&
              r.image_size == expected_reloc.size(), msg);
    }

    const char* bad[] = {"invalid_magic", "truncated", "lzx_bad_digest",
                         "code_outside", "absurd_section"};
    for (const char* name : bad) {
        auto xex = read_file(dir + "/" + name + ".xex");
        std::vector<uint8_t> out;
        auto r = f1_xexgen::generate_mapped_image(xex.data(), xex.size(), out);
        char msg[512];
        std::snprintf(msg, sizeof(msg), "%s rejeitado com erro nomeado: %s",
                      name, r.error.c_str());
        check(!r.ok && !r.error.empty(), msg);
    }
    // Erro de seção carrega números p/ diagnóstico num print (rodada 5).
    for (const char* name : {"code_outside", "absurd_section"}) {
        auto xex = read_file(dir + "/" + name + ".xex");
        std::vector<uint8_t> out;
        auto r = f1_xexgen::generate_mapped_image(xex.data(), xex.size(), out);
        char msg[512];
        std::snprintf(msg, sizeof(msg),
                      "%s erro com nome/VA/vsize/image_size: %s",
                      name, r.error.c_str());
        check(!r.ok && r.error.find("0x") != std::string::npos &&
              r.error.find("image_size") != std::string::npos, msg);
    }

    // Entradas degeneradas não crasham.
    std::vector<uint8_t> out;
    check(!f1_xexgen::generate_mapped_image(nullptr, 0, out).ok, "nullptr rejeitado");
    uint8_t tiny[4] = {'X', 'E', 'X', '2'};
    check(!f1_xexgen::generate_mapped_image(tiny, 4, out).ok, "XEX de 4 bytes rejeitado");

    std::printf(failures ? "XEXGEN TEST FAIL (%d)\n" : "XEXGEN TEST PASS\n", failures);
    return failures ? 1 : 0;
}
