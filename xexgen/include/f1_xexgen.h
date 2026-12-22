#pragma once
// Geração do mapped_guest.bin a partir do default.xex (XEX2), no app.
//
// O mapped_guest.bin histórico é byte a byte a imagem produzida pelo
// Xex2LoadImage do XenonRecomp (MIT, hedge-dev) — confirmado pelo
// verify_mapped_guest.cpp do backup, que compara os dois. Esta é uma
// reimplementação com bounds-checking completo: XEX inválido/corrompido
// retorna erro nomeado, nunca crash/assert. Formato conforme as definições
// públicas do XenonRecomp (XenonUtils/xex.h, MIT) usadas como especificação.
//
// Peças de terceiros:
//  - AES: tiny-AES-c (Unlicense), em thirdparty/tiny-aes/.
//  - LZX (compressão "normal"): libmspack (LGPL-2.1), linkada como .so
//    separada (libf1lzx.so) — símbolo externo f1_lzx_decompress abaixo.
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace f1_xexgen {

struct Result {
    bool ok = false;
    std::string error;          // vazio se ok; mensagem PT pronta p/ tela
    uint32_t image_base = 0;    // ex.: 0x82000000
    uint32_t image_size = 0;    // == tamanho do mapped_guest.bin gerado
    uint32_t entry_point = 0;
    int encryption_type = -1;   // 0=none, 1=normal(AES)
    int compression_type = -1;  // 0=none, 1=basic, 2=normal(LZX)
    int imports_patched = 0;    // thunks de função patchados (0x60...)
    int sections = 0;
};

// Gera a imagem guest mapeada (offset = VA - image_base) a partir dos bytes
// do XEX. Em sucesso, `out` tem exatamente image_size bytes.
Result generate_mapped_image(const uint8_t* xex, size_t xex_size,
                             std::vector<uint8_t>& out);

}  // namespace f1_xexgen

// Fornecido por libf1lzx.so (libmspack LGPL-2.1 + glue). Retorna 0 em sucesso.
// window_size é o valor do XEX (ex.: 0x8000..0x200000); a conversão p/ bits
// acontece dentro do glue, igual ao xex_patcher do XenonRecomp.
extern "C" int f1_lzx_decompress(const void* src, size_t src_len, void* dst,
                                 size_t dst_len, uint32_t window_size);
