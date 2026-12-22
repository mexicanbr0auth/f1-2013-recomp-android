#!/usr/bin/env python3
"""Fixtures sintéticas XEX2 p/ testar o gerador mapped_guest.bin.

Constrói XEX2 válidos (PE mapeado conhecido) nas combinações:
  none_none, basic_none, none_aes, basic_aes, lzx_none, lzx_aes
e o mapped esperado (imagem PE com thunks de import patchados, igual ao
Xex2LoadImage do XenonRecomp). Nenhum arquivo de jogo envolvido.
AES via openssl (chave retail pública do formato + chave de sessão fixa).
LZX: bloco uncompressed construído à mão (type=3), frame único <=32KiB.
"""
import hashlib
import struct
import subprocess
import sys
from pathlib import Path

OUT = Path(__file__).parent / "fixtures"
BASE = 0x82000000
ENTRY = 0x82001000
IMAGE_SIZE = 0x8000
RETAIL_KEY = bytes.fromhex("20b185a59d28fdc340583fbb0896bf91")
SESSION_KEY = bytes(range(0x10, 0x20))


def be32(v): return struct.pack(">I", v)
def be16(v): return struct.pack(">H", v)


def aes_cbc_encrypt(key: bytes, data: bytes) -> bytes:
    assert len(data) % 16 == 0
    p = subprocess.run(
        ["openssl", "enc", "-aes-128-cbc", "-K", key.hex(),
         "-iv", "00" * 16, "-nopad"],
        input=data, capture_output=True, check=True)
    return p.stdout


def make_pe_image(extra_section=None) -> bytes:
    """Imagem guest mapeada (antes do patch de thunks).

    extra_section=(nome, vsize, vaddr, chars) adiciona uma 3ª seção
    (casos reloc_overflow / code_outside / absurd_section da rodada 5).
    """
    img = bytearray(IMAGE_SIZE)
    # padrão reconhecível por offset
    for i in range(0, IMAGE_SIZE, 4):
        img[i:i + 4] = be32(0xA5000000 | i)
    # DOS + PE
    img[0:2] = b"MZ"
    struct.pack_into("<I", img, 0x3C, 0x80)          # e_lfanew
    img[0x80:0x84] = b"PE\0\0"
    struct.pack_into("<H", img, 0x84, 0x01F2)        # machine PPC BE-ish
    struct.pack_into("<H", img, 0x86, 3 if extra_section else 2)
    struct.pack_into("<H", img, 0x94, 0xE0)          # size of optional header
    sec = 0x80 + 24 + 0xE0
    def section(off, name, vsize, vaddr, chars):
        img[off:off + 8] = name.ljust(8, b"\0")[:8]
        struct.pack_into("<I", img, off + 8, vsize)
        struct.pack_into("<I", img, off + 12, vaddr)
        struct.pack_into("<I", img, off + 36, chars)
    section(sec, b".text", 0x4000, 0x1000, 0x60000020)
    section(sec + 40, b".data", 0x2000, 0x5000, 0xC0000040)
    if extra_section:
        section(sec + 80, *extra_section)
    # thunks de import em 0x6000: função (type=1), variável (type=0), função
    # formato BE: type<<24 | hint<<16 | ordinal
    img[0x6000:0x6010] = be32((1 << 24) | (3 << 16) | 42) + b"\x11" * 12
    img[0x6010:0x6020] = be32((0 << 24) | (0 << 16) | 7) + b"\x22" * 12
    img[0x6020:0x6030] = be32((1 << 24) | (5 << 16) | 99) + b"\x33" * 12
    img[0x7000:0x8000] = b"\0" * 0x1000  # região zero p/ compressão basic
    return bytes(img)


def expected_mapped(pe: bytes) -> bytes:
    img = bytearray(pe)
    # bytes do XenonRecomp: nop PPC (0x60000000) x3 + blr (0x4E800020), BE
    thunk = be32(0x60000000) * 3 + be32(0x4E800020)
    img[0x6000:0x6010] = thunk
    img[0x6020:0x6030] = thunk
    # thunk variável: 1ª word byte-swapada pelo XenonRecomp
    img[0x6010:0x6014] = struct.pack("<I", 7)
    return bytes(img)


def lzx_uncompressed_stream(data: bytes) -> bytes:
    """Stream LZX com um bloco uncompressed (frame único)."""
    assert len(data) <= 0x8000
    # bits LSB-first em words LE de 16 bits: intel=0(1), type=3(3),
    # block_length 16 bits altos + 8 bits baixos (leitura i<<8|j)
    bits = []
    def put(value, count):
        # LZX: bits MSB-first dentro de words LE de 16 bits (BITS_ORDER_MSB)
        for i in range(count - 1, -1, -1):
            bits.append((value >> i) & 1)
    put(0, 1)
    put(3, 3)
    put(len(data) >> 8, 16)
    put(len(data) & 0xFF, 8)
    while len(bits) % 16:
        bits.append(0)
    out = bytearray()
    for w in range(0, len(bits), 16):
        word = 0
        for b in bits[w:w + 16]:
            word = (word << 1) | b
        out += struct.pack("<H", word)
    out += b"\x01\0\0\0\x02\0\0\0\x03\0\0\0"  # R0/R1/R2
    out += data
    if len(data) % 2:
        out += b"\0"
    return bytes(out)


def make_xex(pe: bytes, encryption: int, compression: int) -> bytes:
    # payload conforme compressão
    fmt_extra = b""
    if compression == 0:
        payload = pe
    elif compression == 1:
        # basic: [data 0x7000][zero 0x1000]
        blocks = [(0x7000, 0x1000)]
        payload = pe[:0x7000]
        fmt_extra = b"".join(be32(d) + be32(z) for d, z in blocks)
    else:
        stream = lzx_uncompressed_stream(pe)
        # chunks de até 0x8000 com prefixo u16 BE, terminador 0
        chunks = b""
        for i in range(0, len(stream), 0x4000):
            part = stream[i:i + 0x4000]
            chunks += struct.pack(">H", len(part)) + part
        chunks += b"\0\0"
        block = be32(0) + b"\0" * 20 + chunks  # próximo bloco = fim
        # primeiro bloco vai no header (windowSize + blockSize + hash);
        # o payload começa com o header do próximo bloco
        fmt_extra = be32(0x8000) + be32(len(block)) + hashlib.sha1(block).digest()
        payload = block
    if encryption == 1:
        if len(payload) % 16:
            payload += b"\0" * (16 - len(payload) % 16)
        payload = aes_cbc_encrypt(SESSION_KEY, payload)

    # optional headers: file-format, entry, base, imports
    # layout: header(24) + opt headers(4*8) + fmt info + import info + security
    fmt_info = be32(8 + len(fmt_extra)) + be16(encryption) + be16(compression) + fmt_extra
    # imports: 1 biblioteca "xboxkrnl.exe", 3 descriptors
    names = b"xboxkrnl.exe\0\0\0\0"
    lib = (be32(0x28 + 3 * 4) + b"\0" * 0x14 + be32(1) + be32(0) + be32(0)
           + be16(0) + be16(3))
    descs = be32(BASE + 0x6000) + be32(BASE + 0x6010) + be32(BASE + 0x6020)
    import_info = be32(12 + len(names) + len(lib) + len(descs)) + be32(len(names)) + be32(1) + names + lib + descs

    header_size_placeholder = 0
    opt_count = 4
    fmt_off = 24 + opt_count * 8
    imp_off = fmt_off + len(fmt_info)
    sec_off = imp_off + len(import_info)
    header_size = sec_off + 0x184
    header_size = (header_size + 15) & ~15

    security = bytearray(0x184)
    struct.pack_into(">I", security, 0, 0x184)
    struct.pack_into(">I", security, 4, IMAGE_SIZE)
    struct.pack_into(">I", security, 0x110, BASE)
    enc_key = aes_cbc_encrypt(RETAIL_KEY, SESSION_KEY)
    security[0x150:0x160] = enc_key
    struct.pack_into(">I", security, 0x178, 0xFFFFFFFF)  # region

    header = b"XEX2" + be32(0) + be32(header_size) + be32(0) + be32(sec_off) + be32(opt_count)
    opts = (be32(0x000003FF) + be32(fmt_off)
            + be32(0x00010100) + be32(ENTRY)
            + be32(0x00010201) + be32(BASE)
            + be32(0x000103FF) + be32(imp_off))
    blob = header + opts + fmt_info + import_info + bytes(security)
    blob += b"\0" * (header_size - len(blob))
    return blob + payload


def main():
    OUT.mkdir(exist_ok=True)
    pe = make_pe_image()
    expected = expected_mapped(pe)
    (OUT / "expected_mapped.bin").write_bytes(expected)
    cases = {
        "none_none": (0, 0), "basic_none": (0, 1), "lzx_none": (0, 2),
        "none_aes": (1, 0), "basic_aes": (1, 1), "lzx_aes": (1, 2),
    }
    for name, (enc, comp) in cases.items():
        xex = make_xex(pe, enc, comp)
        (OUT / f"{name}.xex").write_bytes(xex)
        print(name, len(xex))
    # Rodada 5 (bug v195 no aparelho): .reloc descartável começando dentro
    # da imagem e VirtualSize estourando o fim — igual ao título real
    # (.reloc RVA 0x1400200 size 0x12c2d4, image_size 0x14b0000, estoura
    # 0x7c4d4). Aqui: RVA 0x7a00 size 0xe00, image 0x8000, estoura 0x800.
    # chars 0x42000040 = INITIALIZED_DATA|DISCARDABLE (sem CNT_CODE).
    # A seção estourada não muda byte nenhum: esperado = imagem de
    # IMAGE_SIZE bytes com thunks patchados (só o header da 3ª seção difere
    # do expected_mapped.bin das 6 fixtures antigas).
    pe_reloc = make_pe_image((b".reloc", 0x0E00, 0x7A00, 0x42000040))
    (OUT / "expected_reloc_overflow.bin").write_bytes(expected_mapped(pe_reloc))
    for name, (enc, comp) in {"reloc_overflow": (0, 0),
                              "reloc_overflow_basic": (0, 1),
                              "reloc_overflow_lzx": (0, 2)}.items():
        xex = make_xex(pe_reloc, enc, comp)
        (OUT / f"{name}.xex").write_bytes(xex)
        print(name, len(xex))
    # inválidos
    # seção de CÓDIGO começando fora da imagem = imagem errada de verdade
    pe_code_out = make_pe_image((b".code", 0x1000, 0x9000, 0x60000020))
    (OUT / "code_outside.xex").write_bytes(make_xex(pe_code_out, 0, 0))
    # seção absurda: VirtualSize maior que o teto de sanidade da imagem
    pe_absurd = make_pe_image((b".reloc", 0xFFFFFFFF, 0x7A00, 0x42000040))
    (OUT / "absurd_section.xex").write_bytes(make_xex(pe_absurd, 0, 0))
    (OUT / "invalid_magic.xex").write_bytes(b"NOPE" + b"\0" * 200)
    (OUT / "truncated.xex").write_bytes(make_xex(pe, 0, 0)[:100])
    bad = bytearray(make_xex(pe, 0, 2))
    bad[-10] ^= 0xFF  # corrompe chunk LZX -> digest não confere
    (OUT / "lzx_bad_digest.xex").write_bytes(bytes(bad))
    print("expected", len(expected), hashlib.sha256(expected).hexdigest())


if __name__ == "__main__":
    main()
