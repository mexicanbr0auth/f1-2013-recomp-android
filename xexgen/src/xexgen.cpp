// Gerador mapped_guest.bin a partir de XEX2 — ver include/f1_xexgen.h.
// Reimplementação bounds-checked do caminho Xex2LoadImage (XenonRecomp, MIT,
// usado como especificação do formato). Diferenças deliberadas:
//  - toda leitura é validada contra o tamanho do arquivo/imagem;
//  - erro retorna mensagem nomeada em PT (p/ tela do app), sem assert;
//  - o patch de thunks de import é idêntico (0x00000060 x3 + 0x2000804E,
//    big-endian na imagem), pois o runner depende dele.
#include "f1_xexgen.h"

#include <cstdio>
#include <cstring>

#include "../thirdparty/tiny-aes/aes.hpp"

namespace f1_xexgen {
namespace {

// Chave retail pública do XEX2 (constante do formato, XenonRecomp xex.h MIT).
constexpr uint8_t kRetailKey[16] = {0x20, 0xB1, 0x85, 0xA5, 0x9D, 0x28, 0xFD, 0xC3,
                                    0x40, 0x58, 0x3F, 0xBB, 0x08, 0x96, 0xBF, 0x91};
constexpr uint8_t kBlankIv[16] = {};

constexpr uint32_t kHeaderFileFormatInfo = 0x000003FF;
constexpr uint32_t kHeaderEntryPoint = 0x00010100;
constexpr uint32_t kHeaderImageBase = 0x00010201;
constexpr uint32_t kHeaderImportLibraries = 0x000103FF;

// Limites de sanidade (imagem F1: 21,7 MB; folga ampla sem aceitar lixo).
constexpr uint32_t kMaxImageSize = 512u * 1024 * 1024;
constexpr uint32_t kMaxHeaderCount = 4096;

uint32_t be32(const uint8_t* p) {
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) |
           uint32_t(p[3]);
}
uint16_t be16(const uint8_t* p) { return uint16_t((uint16_t(p[0]) << 8) | p[1]); }

// SHA-1 padrão (FIPS 180-1), só p/ conferir digest dos blocos LZX.
struct Sha1 {
    uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    uint64_t total = 0;
    uint8_t buf[64] = {};
    size_t buf_len = 0;
    static uint32_t rol(uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }
    void block(const uint8_t* p) {
        uint32_t w[80];
        for (int i = 0; i < 16; i++) w[i] = be32(p + i * 4);
        for (int i = 16; i < 80; i++) w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; i++) {
            uint32_t f, k;
            if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999; }
            else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
            else { f = b ^ c ^ d; k = 0xCA62C1D6; }
            uint32_t tmp = rol(a, 5) + f + e + k + w[i];
            e = d; d = c; c = rol(b, 30); b = a; a = tmp;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    void update(const uint8_t* p, size_t n) {
        total += n;
        while (n) {
            size_t take = 64 - buf_len;
            if (take > n) take = n;
            std::memcpy(buf + buf_len, p, take);
            buf_len += take; p += take; n -= take;
            if (buf_len == 64) { block(buf); buf_len = 0; }
        }
    }
    void finish(uint8_t out[20]) {
        uint64_t bits = total * 8;
        uint8_t pad = 0x80;
        update(&pad, 1);
        uint8_t zero = 0;
        while (buf_len != 56) update(&zero, 1);
        uint8_t len[8];
        for (int i = 0; i < 8; i++) len[i] = uint8_t(bits >> (56 - 8 * i));
        // total já mudou com o padding; escreve o comprimento direto no bloco.
        std::memcpy(buf + 56, len, 8);
        block(buf);
        for (int i = 0; i < 5; i++) {
            out[i * 4] = uint8_t(h[i] >> 24); out[i * 4 + 1] = uint8_t(h[i] >> 16);
            out[i * 4 + 2] = uint8_t(h[i] >> 8); out[i * 4 + 3] = uint8_t(h[i]);
        }
    }
};

struct Reader {
    const uint8_t* data;
    size_t size;
    bool range(size_t off, size_t len) const {
        return off <= size && len <= size - off;
    }
    // Optional header: retorna ponteiro p/ o valor (chave &0xFF == 0/1) ou
    // p/ o conteúdo no offset indicado; nullptr se ausente/fora do arquivo.
    const uint8_t* opt_header(uint32_t key, uint32_t header_count) const {
        for (uint32_t i = 0; i < header_count; i++) {
            size_t off = 24 + size_t(i) * 8;  // Xex2Header + i*Xex2OptHeader
            if (!range(off, 8)) return nullptr;
            if (be32(data + off) != key) continue;
            if ((key & 0xFF) == 0 || (key & 0xFF) == 1) return data + off + 4;
            uint32_t target = be32(data + off + 4);
            if (!range(target, 4)) return nullptr;
            return data + target;
        }
        return nullptr;
    }
};

Result fail(Result r, const char* msg) {
    r.ok = false;
    r.error = msg;
    return r;
}

}  // namespace

Result generate_mapped_image(const uint8_t* xex, size_t xex_size,
                             std::vector<uint8_t>& out) {
    Result r;
    out.clear();
    if (!xex || xex_size < 24)
        return fail(r, "Arquivo XEX muito pequeno ou vazio — selecione o default.xex do jogo.");
    if (std::memcmp(xex, "XEX2", 4) != 0)
        return fail(r, "Arquivo selecionado não é um XEX2 válido (magic diferente). "
                       "Selecione o default.xex original do jogo.");

    Reader rd{xex, xex_size};
    const uint32_t module_flags = be32(xex + 4);
    const uint32_t header_size = be32(xex + 8);
    const uint32_t security_offset = be32(xex + 16);
    const uint32_t header_count = be32(xex + 20);
    if (module_flags & 0x70)  // patch full/delta/module patch
        return fail(r, "XEX de patch (title update) não serve — selecione o default.xex base do jogo.");
    if (header_count > kMaxHeaderCount || !rd.range(24, size_t(header_count) * 8))
        return fail(r, "XEX corrompido: tabela de headers fora do arquivo.");
    if (header_size < 24 || header_size > xex_size)
        return fail(r, "XEX corrompido: tamanho de header inválido.");
    // Xex2SecurityInfo: headerSize,imageSize,rsa[0x100],unknown,imageFlags,
    // loadAddress,sectionDigest[0x14],importTableCount,importTableDigest[0x14],
    // xgd2MediaId[0x10],aesKey[0x10],... => aesKey em +0x150, region +0x178.
    if (!rd.range(security_offset, 0x184))
        return fail(r, "XEX corrompido: bloco de segurança fora do arquivo.");
    const uint8_t* sec = xex + security_offset;
    const uint32_t image_size = be32(sec + 4);
    const uint32_t load_address = be32(sec + 0x110);
    if (image_size == 0 || image_size > kMaxImageSize)
        return fail(r, "XEX corrompido: tamanho de imagem inválido.");
    r.image_size = image_size;
    r.image_base = load_address;

    const uint8_t* fmt = rd.opt_header(kHeaderFileFormatInfo, header_count);
    if (!fmt || !rd.range(size_t(fmt - xex), 8))
        return fail(r, "XEX sem file-format-info — não dá pra gerar a imagem.");
    const uint32_t info_size = be32(fmt);
    r.encryption_type = be16(fmt + 4);
    r.compression_type = be16(fmt + 6);
    if (info_size < 8 || !rd.range(size_t(fmt - xex), info_size))
        return fail(r, "XEX corrompido: file-format-info fora do arquivo.");
    if (r.encryption_type > 1)
        return fail(r, "XEX com tipo de criptografia desconhecido.");
    if (r.compression_type > 2)
        return fail(r, "XEX com compressão delta/desconhecida — selecione o default.xex base.");

    // Payload (depois do header), decriptado se preciso.
    const uint8_t* payload = xex + header_size;
    size_t payload_size = xex_size - header_size;
    std::vector<uint8_t> decrypted;
    if (r.encryption_type == 1) {
        if (payload_size % 16 != 0)
            return fail(r, "XEX corrompido: payload criptografado não é múltiplo de 16.");
        uint8_t key[16];
        std::memcpy(key, sec + 0x150, 16);
        AES_ctx ctx;
        AES_init_ctx_iv(&ctx, kRetailKey, kBlankIv);
        AES_CBC_decrypt_buffer(&ctx, key, 16);
        decrypted.assign(payload, payload + payload_size);
        AES_init_ctx_iv(&ctx, key, kBlankIv);
        AES_CBC_decrypt_buffer(&ctx, decrypted.data(), decrypted.size());
        payload = decrypted.data();
    }

    std::vector<uint8_t> image;
    if (r.compression_type == 0) {
        if (payload_size < image_size)
            return fail(r, "XEX truncado: payload menor que a imagem.");
        image.assign(payload, payload + image_size);
    } else if (r.compression_type == 1) {
        // Basic: blocos {dataSize, zeroSize} após o file-format-info.
        if (info_size < 8 + 8)
            return fail(r, "XEX corrompido: blocos de compressão basic ausentes.");
        const size_t num_blocks = (info_size / 8) - 1;
        image.reserve(image_size);
        size_t src = 0;
        for (size_t i = 0; i < num_blocks; i++) {
            const uint8_t* blk = fmt + 8 + i * 8;
            uint32_t data_size = be32(blk);
            uint32_t zero_size = be32(blk + 4);
            if (src > payload_size || data_size > payload_size - src)
                return fail(r, "XEX truncado nos blocos de compressão basic.");
            if (image.size() + data_size + zero_size > image_size)
                return fail(r, "XEX corrompido: compressão basic estoura a imagem.");
            image.insert(image.end(), payload + src, payload + src + data_size);
            src += data_size;
            image.insert(image.end(), zero_size, 0);
        }
        if (image.size() != image_size)
            return fail(r, "XEX corrompido: compressão basic não fecha o tamanho da imagem.");
    } else {
        // Normal (LZX): info = {windowSize, firstBlock{blockSize, hash[20]}}.
        if (info_size < 8 + 4 + 24)
            return fail(r, "XEX corrompido: info de compressão LZX ausente.");
        const uint32_t window_size = be32(fmt + 8);
        // Reúne os chunks: cadeia de blocos com digest SHA-1 conferido.
        std::vector<uint8_t> compressed;
        compressed.reserve(payload_size);
        uint32_t block_size = be32(fmt + 12);
        uint8_t block_hash[20];
        std::memcpy(block_hash, fmt + 16, 20);
        size_t p = 0;
        while (block_size != 0) {
            if (p > payload_size || block_size > payload_size - p || block_size < 24)
                return fail(r, "XEX truncado nos blocos LZX.");
            Sha1 sha;
            sha.update(payload + p, block_size);
            uint8_t digest[20];
            sha.finish(digest);
            if (std::memcmp(digest, block_hash, 20) != 0)
                return fail(r, "XEX corrompido ou chave errada: digest de bloco LZX não confere. "
                               "Confira se é o default.xex original, sem modificação.");
            size_t q = p + 24;             // próximo header de bloco fica no início
            const size_t block_end = p + block_size;
            uint32_t next_size = be32(payload + p);
            uint8_t next_hash[20];
            std::memcpy(next_hash, payload + p + 4, 20);
            while (true) {
                if (q + 2 > block_end)
                    return fail(r, "XEX corrompido: chunk LZX fora do bloco.");
                size_t chunk = (size_t(payload[q]) << 8) | payload[q + 1];
                q += 2;
                if (chunk == 0) break;
                if (chunk > block_end - q)
                    return fail(r, "XEX corrompido: chunk LZX estoura o bloco.");
                compressed.insert(compressed.end(), payload + q, payload + q + chunk);
                q += chunk;
            }
            p = block_end;
            block_size = next_size;
            std::memcpy(block_hash, next_hash, 20);
        }
        image.assign(image_size, 0);
        int rc = f1_lzx_decompress(compressed.data(), compressed.size(),
                                   image.data(), image.size(), window_size);
        if (rc != 0)
            return fail(r, "Falha ao descomprimir LZX do XEX — arquivo pode estar corrompido.");
    }

    // Base/entry dos optional headers (vencem o security info, igual XenonRecomp).
    if (const uint8_t* p = rd.opt_header(kHeaderImageBase, header_count))
        r.image_base = be32(p);
    if (const uint8_t* p = rd.opt_header(kHeaderEntryPoint, header_count))
        r.entry_point = be32(p);
    if (r.image_base == 0)
        return fail(r, "XEX sem endereço base de imagem.");

    // Valida o PE mapeado e conta seções (DOS header + NT headers na imagem).
    if (image.size() < 0x40 || image[0] != 'M' || image[1] != 'Z')
        return fail(r, "Imagem gerada inválida (sem MZ) — XEX pode estar corrompido ou ser de outro título.");
    uint32_t e_lfanew = uint32_t(image[0x3C]) | (uint32_t(image[0x3D]) << 8) |
                        (uint32_t(image[0x3E]) << 16) | (uint32_t(image[0x3F]) << 24);
    if (e_lfanew + 24 > image.size() || std::memcmp(image.data() + e_lfanew, "PE\0\0", 4) != 0)
        return fail(r, "Imagem gerada inválida (sem PE) — XEX pode estar corrompido.");
    uint16_t num_sections = uint16_t(image[e_lfanew + 6]) |
                            uint16_t(uint16_t(image[e_lfanew + 7]) << 8);
    uint16_t opt_size = uint16_t(image[e_lfanew + 20]) |
                        uint16_t(uint16_t(image[e_lfanew + 21]) << 8);
    size_t sec_table = size_t(e_lfanew) + 24 + opt_size;
    if (num_sections == 0 || num_sections > 96 ||
        sec_table + size_t(num_sections) * 40 > image.size()) {
        char msg[256];
        std::snprintf(msg, sizeof(msg),
                      "Imagem gerada inválida (tabela de seções PE fora da imagem: "
                      "seções=%u tabela=0x%zx image_size=0x%zx).",
                      num_sections, sec_table, image.size());
        return fail(r, msg);
    }
    r.sections = num_sections;
    // Critério de seções (rodada 5, bug v195 no título real): o XenonRecomp
    // original NÃO exige VA+VirtualSize <= imageSize — ele mapeia a seção
    // com data=image+VA/size=VirtualSize e image.size=security imageSize.
    // No F1 2013 a última seção (.reloc descartável, RVA 0x1400200,
    // VirtualSize 0x12c2d4) estoura o image_size 0x14b0000 em 0x7c4d4: o
    // security info já exclui a cauda dela da imagem mapeada, e foi assim
    // que o mapped_guest.bin histórico (21.692.416 B) foi gerado. Exigir
    // caber rejeitava o XEX legítimo. Aqui a tabela de seções é só
    // metadado de validação: nenhum caminho lê/escreve usando vaddr/vsize
    // (o patch de thunks abaixo tem bounds próprios contra image.size()),
    // então seção não-código passando do fim (.reloc/BSS) é aceita sem
    // risco de acesso fora da imagem. Rejeita só o absurdo/errado de
    // verdade, sempre com números p/ diagnóstico num print:
    //  - vaddr ou vsize além do teto de sanidade kMaxImageSize (lixo);
    //  - seção de CÓDIGO (IMAGE_SCN_CNT_CODE) começando fora da imagem:
    //    código executável fora do mapeado = imagem/título errado.
    constexpr uint32_t kScnCntCode = 0x20;
    for (int i = 0; i < num_sections; i++) {
        const uint8_t* s = image.data() + sec_table + size_t(i) * 40;
        auto le32 = [](const uint8_t* p) {
            return uint32_t(p[0]) | (uint32_t(p[1]) << 8) |
                   (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
        };
        uint32_t vsize = le32(s + 8);
        uint32_t vaddr = le32(s + 12);
        uint32_t chars = le32(s + 36);
        bool absurd = vaddr >= kMaxImageSize || vsize > kMaxImageSize ||
                      uint64_t(vaddr) + vsize > 0xFFFFFFFFull;
        bool code_outside = (chars & kScnCntCode) && vaddr >= image.size();
        if (absurd || code_outside) {
            char name[9] = {};
            for (int k = 0; k < 8 && s[k]; k++)
                name[k] = (s[k] >= 0x20 && s[k] < 0x7F) ? char(s[k]) : '.';
            char msg[320];
            std::snprintf(msg, sizeof(msg),
                          "Imagem gerada inválida (seção PE %d '%s' %s: "
                          "VA=0x%x vsize=0x%x chars=0x%x image_size=0x%zx).",
                          i, name,
                          code_outside ? "de código fora da imagem" : "absurda",
                          vaddr, vsize, chars, image.size());
            return fail(r, msg);
        }
    }

    // Patch dos thunks de import de função (idêntico ao XenonRecomp: o
    // runner resolve __imp__* pelo endereço do thunk patchado).
    if (const uint8_t* imp = rd.opt_header(kHeaderImportLibraries, header_count)) {
        size_t imp_off = size_t(imp - xex);
        if (rd.range(imp_off, 12)) {
            uint32_t size_of_header = be32(imp);
            uint32_t string_table_size = be32(imp + 4);
            uint32_t num_imports = be32(imp + 8);
            size_t lib_off = imp_off + 12 + string_table_size;
            bool sane = size_of_header >= 12 && rd.range(imp_off, size_of_header) &&
                        num_imports <= 64;
            for (uint32_t i = 0; sane && i < num_imports; i++) {
                // Xex2ImportLibrary: size,digest[0x14],id,version,minVersion,
                // name(u16),numberOfImports(u16) = 0x28 bytes; depois descriptors.
                if (!rd.range(lib_off, 0x28)) break;
                uint32_t lib_size = be32(xex + lib_off);
                uint16_t count = be16(xex + lib_off + 0x26);
                size_t desc_off = lib_off + 0x28;
                if (lib_size < 0x28 || !rd.range(lib_off, lib_size) ||
                    desc_off + size_t(count) * 4 > lib_off + lib_size)
                    break;
                for (int j = 0; j < count; j++) {
                    uint32_t thunk_va = be32(xex + desc_off + size_t(j) * 4);
                    if (thunk_va < r.image_base) continue;
                    size_t off = thunk_va - r.image_base;
                    if (off + 16 > image.size()) continue;
                    uint32_t original = be32(image.data() + off);
                    // XenonRecomp byte-swapa a 1ª word de todo thunk, mesmo
                    // variável (o mapped_guest.bin histórico tem esse swap).
                    image[off] = uint8_t(original);
                    image[off + 1] = uint8_t(original >> 8);
                    image[off + 2] = uint8_t(original >> 16);
                    image[off + 3] = uint8_t(original >> 24);
                    // type = byte alto do word BE (Xex2ThunkData.originalData.type)
                    if ((original >> 24) == 0) continue;  // variável: só o swap
                    // Bytes exatos do XenonRecomp (uint32 LE no host):
                    // 0x60000000 = ori r0,r0,0 (nop PPC) x3, 0x4E800020 = blr.
                    static constexpr uint8_t kThunk[16] = {
                        0x60, 0x00, 0x00, 0x00, 0x60, 0x00, 0x00, 0x00,
                        0x60, 0x00, 0x00, 0x00, 0x4E, 0x80, 0x00, 0x20};
                    std::memcpy(image.data() + off, kThunk, 16);
                    r.imports_patched++;
                }
                lib_off += lib_size;
            }
        }
    }

    out = std::move(image);
    r.ok = true;
    return r;
}

}  // namespace f1_xexgen
