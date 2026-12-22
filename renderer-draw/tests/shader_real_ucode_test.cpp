// Teste do tradutor com ucode REAL capturado do guest (rodada 12).
// O ucode em si NÃO fica neste fonte (arquivo do jogo, privado): o teste
// lê um arquivo texto externo, uma linha por shader:
//   NOME VS|PS hash_hex dword_hex...
// e traduz cada um, conferindo o hash FNV-1a (mesmo do DIAG_SHADER do
// backend) e escrevendo <out_dir>/<NOME>.spv p/ spirv-val.
// Uso: shader_real_ucode_test <ucode.txt> [out_dir]
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "xenos_draw/xenos_draw.h"

using namespace xenos_draw;

int main(int argc, char** argv) {
  if (argc < 2) {
    std::fprintf(stderr, "uso: %s <ucode.txt> [out_dir]\n", argv[0]);
    return 2;
  }
  const std::string out_dir = argc > 2 ? argv[2] : "";
  std::ifstream in(argv[1]);
  if (!in) {
    std::fprintf(stderr, "FAIL: nao abriu %s\n", argv[1]);
    return 1;
  }
  int failures = 0, count = 0;
  std::string line;
  while (std::getline(in, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream ss(line);
    std::string name, stage_s, hash_s;
    if (!(ss >> name >> stage_s >> hash_s)) continue;
    std::vector<uint32_t> ucode;
    std::string tok;
    while (ss >> tok)
      ucode.push_back(uint32_t(std::strtoul(tok.c_str(), nullptr, 16)));
    const ShaderStage stage =
        stage_s == "VS" ? ShaderStage::kVertex : ShaderStage::kPixel;
    uint64_t h = 1469598103934665603ull;
    for (uint32_t w : ucode) { h ^= w; h *= 1099511628211ull; }
    const uint64_t want = std::strtoull(hash_s.c_str(), nullptr, 16);
    TranslatedShader sh;
    std::string error;
    const bool ok = translate_shader(stage, ucode, sh, error);
    std::printf("%s %s %zudw hash=%016llx translate=%s", name.c_str(),
                stage_s.c_str(), ucode.size(), (unsigned long long)h,
                ok ? "ok" : error.c_str());
    if (ok)
      std::printf(" spirv_words=%zu interp_mask=0x%x color_mask=0x%x "
                  "writes_pos=%d vfetch=%zu tfetch=%zu",
                  sh.spirv->size(), sh.interpolator_mask,
                  sh.color_export_mask, sh.writes_position ? 1 : 0,
                  sh.vertex_fetches.size(), sh.texture_fetches.size());
    std::printf("\n");
    if (!ok || h != want) ++failures;
    if (ok && !out_dir.empty()) {
      const std::string path = out_dir + "/" + name + ".spv";
      FILE* f = std::fopen(path.c_str(), "wb");
      if (!f) { ++failures; continue; }
      std::fwrite(sh.spirv->data(), 4, sh.spirv->size(), f);
      std::fclose(f);
    }
    ++count;
  }
  if (count == 0) {
    std::fprintf(stderr, "FAIL: nenhum shader no arquivo\n");
    return 1;
  }
  std::printf("shader_real_ucode_test %s (%d shaders)\n",
              failures ? "FAIL" : "PASS", count);
  return failures ? 1 : 0;
}
