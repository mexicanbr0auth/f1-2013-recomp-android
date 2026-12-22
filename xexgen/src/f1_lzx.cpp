// libf1lzx.so — único ponto que usa libmspack (LGPL-2.1, ver
// thirdparty/libmspack/COPYING.LIB). Fica em .so separada, linkada
// dinamicamente pelo libf1host.so, para cumprir a LGPL (relinkável).
// Glue de memória seguindo o xex_patcher.cpp do XenonRecomp (MIT).
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

extern "C" {
#include "../thirdparty/libmspack/mspack/system.h"
#include "../thirdparty/libmspack/mspack/lzx.h"
}

namespace {
struct MemFile {
    mspack_system sys;
    uint8_t* buffer;
    size_t size;
    size_t pos;
};

mspack_file* mem_open(mspack_system* sys, const char* filename, int mode) {
    (void)sys; (void)filename; (void)mode;
    return nullptr;  // só usamos arquivos de memória criados abaixo
}
void mem_close(mspack_file* file) { std::free(file); }
int mem_read(mspack_file* file, void* buffer, int chars) {
    auto* f = reinterpret_cast<MemFile*>(file);
    if (chars < 0) return -1;
    size_t avail = f->size - f->pos;
    size_t n = size_t(chars) < avail ? size_t(chars) : avail;
    std::memcpy(buffer, f->buffer + f->pos, n);
    f->pos += n;
    return int(n);
}
int mem_write(mspack_file* file, void* buffer, int chars) {
    auto* f = reinterpret_cast<MemFile*>(file);
    if (chars < 0) return -1;
    size_t avail = f->size - f->pos;
    size_t n = size_t(chars) < avail ? size_t(chars) : avail;
    std::memcpy(f->buffer + f->pos, buffer, n);
    f->pos += n;
    return int(n);
}
int mem_seek(mspack_file* file, off_t offset, int mode) {
    auto* f = reinterpret_cast<MemFile*>(file);
    off_t base = mode == MSPACK_SYS_SEEK_START ? 0
                 : mode == MSPACK_SYS_SEEK_CUR ? off_t(f->pos)
                                               : off_t(f->size);
    off_t target = base + offset;
    if (target < 0 || target > off_t(f->size)) return -1;
    f->pos = size_t(target);
    return 0;
}
off_t mem_tell(mspack_file* file) {
    return off_t(reinterpret_cast<MemFile*>(file)->pos);
}
void mem_message(mspack_file*, const char*, ...) {}
void* mem_alloc(mspack_system*, size_t chars) { return std::malloc(chars); }
void mem_free(void* ptr) { std::free(ptr); }
void mem_copy(void* src, void* dest, size_t chars) { std::memcpy(dest, src, chars); }
}  // namespace

extern "C" int f1_lzx_decompress(const void* src, size_t src_len, void* dst,
                                 size_t dst_len, uint32_t window_size) {
    if (!src || !dst || window_size == 0) return 1;
    uint32_t window_bits = 0;
    while ((1u << window_bits) < window_size) window_bits++;
    if ((1u << window_bits) != window_size) return 1;

    mspack_system sys{};
    sys.open = mem_open;
    sys.close = mem_close;
    sys.read = mem_read;
    sys.write = mem_write;
    sys.seek = mem_seek;
    sys.tell = mem_tell;
    sys.message = mem_message;
    sys.alloc = mem_alloc;
    sys.free = mem_free;
    sys.copy = mem_copy;
    sys.null_ptr = nullptr;

    auto* in = static_cast<MemFile*>(std::calloc(1, sizeof(MemFile)));
    auto* out = static_cast<MemFile*>(std::calloc(1, sizeof(MemFile)));
    if (!in || !out) { std::free(in); std::free(out); return 1; }
    in->buffer = const_cast<uint8_t*>(static_cast<const uint8_t*>(src));
    in->size = src_len;
    out->buffer = static_cast<uint8_t*>(dst);
    out->size = dst_len;

    int rc = 1;
    lzxd_stream* stream = lzxd_init(&sys, reinterpret_cast<mspack_file*>(in),
                                    reinterpret_cast<mspack_file*>(out),
                                    int(window_bits), 0, 0x8000,
                                    off_t(dst_len), 0);
    if (stream) {
        rc = lzxd_decompress(stream, off_t(dst_len));
        lzxd_free(stream);
    }
    std::free(in);
    std::free(out);
    return rc;
}
