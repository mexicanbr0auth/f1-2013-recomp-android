// guest-hle-pure.h — logica pura (sem dependencia de guest/arena/Android)
// usada pelo diag-runner-v194.cpp e testada host-side em guest-path/tests/.
// Codigo original desta frente; semantica de nomes de device/paths segue o
// comportamento publico do Xbox 360 (Xenia, BSD-3, como referencia de
// semantica — nenhum arquivo copiado).
#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace guest_hle_pure {

// ---------- paths guest ----------
enum class Mount { game, save, cache, none };

inline std::string lower_ascii(std::string s) {
    for (char& c : s) c = char(std::tolower((unsigned char)c));
    return s;
}

// Normaliza separadores e componentes "." / ".." (sem escapar da raiz).
// Retorna "" se o caminho relativo for invalido (ex.: ".." acima da raiz).
inline std::string normalize_relative(const std::string& in) {
    std::vector<std::string> parts;
    std::string cur;
    auto flush = [&]() -> bool {
        if (cur.empty() || cur == ".") { cur.clear(); return true; }
        if (cur == "..") {
            if (parts.empty()) return false;
            parts.pop_back();
        } else parts.push_back(cur);
        cur.clear();
        return true;
    };
    for (char c : in) {
        if (c == '\\' || c == '/') { if (!flush()) return ""; }
        else cur += c;
    }
    if (!flush()) return "";
    std::string out;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i) out += '/';
        out += parts[i];
    }
    return out;
}

struct ResolvedPath {
    Mount mount = Mount::none;
    std::string relative;   // normalizado, separador '/', pode ser ""
    std::string device;     // device/drive original (minusculo), p/ log
    bool valid = false;
};

// Classifica um path guest. `symbolic_links`: pares (link minusculo sem
// separador final, alvo guest) registrados via ObCreateSymbolicLink.
inline ResolvedPath resolve_guest_path(
        const std::string& raw,
        const std::vector<std::pair<std::string, std::string>>& symbolic_links,
        int depth = 0) {
    ResolvedPath out;
    if (raw.empty() || depth > 4) return out;
    std::string path = raw;
    // Symbolic links primeiro: "\??\game:\x", "game:\x", "\Device\...".
    std::string low = lower_ascii(path);
    for (const auto& [link, target] : symbolic_links) {
        std::string l = lower_ascii(link);
        // variantes com prefixo DosDevices
        for (const std::string& cand : {l, "\\??\\" + l, "\\dosdevices\\" + l}) {
            if (low.rfind(cand, 0) == 0 &&
                (low.size() == cand.size() || low[cand.size()] == '\\' ||
                 low[cand.size()] == '/' || low[cand.size()] == ':')) {
                std::string rest = path.substr(cand.size());
                if (!rest.empty() && rest[0] == ':') rest.erase(0, 1);
                return resolve_guest_path(target + rest, symbolic_links, depth + 1);
            }
        }
    }
    auto finish = [&](Mount m, const std::string& dev, const std::string& rest) {
        out.mount = m;
        out.device = dev;
        out.relative = normalize_relative(rest);
        out.valid = m != Mount::none &&
            (out.relative.size() || rest.empty() ||
             rest.find_first_not_of("\\/") == std::string::npos ||
             normalize_relative(rest).size());
        // ".." acima da raiz -> normalize devolve "" com rest nao-trivial
        if (out.valid && out.relative.empty() &&
            rest.find("..") != std::string::npos &&
            rest.find_first_not_of("\\/.") != std::string::npos)
            out.valid = false;
        return out;
    };
    // \Device\<nome>\resto
    const std::string dev_prefix = "\\device\\";
    if (low.rfind(dev_prefix, 0) == 0) {
        std::string rest = path.substr(dev_prefix.size());
        size_t sep = rest.find_first_of("\\/");
        std::string dev = lower_ascii(rest.substr(0, sep));
        std::string tail = sep == std::string::npos ? "" : rest.substr(sep + 1);
        // Harddisk0\PartitionN\... e Cdrom0 sao o conteudo do titulo.
        if (dev == "cdrom0" || dev == "cdrom1")
            return finish(Mount::game, dev, tail);
        if (dev.rfind("harddisk", 0) == 0 || dev.rfind("mass", 0) == 0) {
            std::string tlow = lower_ascii(tail);
            size_t s2 = tlow.find_first_of("\\/");
            std::string part = tlow.substr(0, s2);
            std::string tail2 = s2 == std::string::npos ? "" : tail.substr(s2 + 1);
            if (part == "partition1" || part == "partition2")
                return finish(Mount::game, dev + "\\" + part, tail2);
            if (part == "partition0" || part == "cache")
                return finish(Mount::cache, dev + "\\" + part, tail2);
            return finish(Mount::game, dev, tail);
        }
        if (dev.find("content") != std::string::npos ||
            dev.find("profile") != std::string::npos)
            return finish(Mount::save, dev, tail);
        if (dev.find("cache") != std::string::npos)
            return finish(Mount::cache, dev, tail);
        return finish(Mount::none, dev, tail);  // ex.: ShaderDumpxe (debug)
    }
    // drive:\resto  (game:, d:, cache:, save:, ...)
    size_t colon = path.find(':');
    if (colon != std::string::npos && colon <= 24 &&
        path.find_first_of("\\/") > colon) {
        std::string drive = lower_ascii(path.substr(0, colon));
        std::string tail = path.substr(colon + 1);
        if (drive == "game" || drive == "d" || drive == "cdrom" ||
            drive == "title" || drive == "hdd" || drive == "e")
            return finish(Mount::game, drive + ":", tail);
        if (drive == "cache" || drive == "syscache" || drive == "t" ||
            drive == "z")
            return finish(Mount::cache, drive + ":", tail);
        if (drive == "save" || drive == "content" || drive == "profile" ||
            drive == "u")
            return finish(Mount::save, drive + ":", tail);
        return finish(Mount::none, drive + ":", tail);
    }
    // Relativo (ou "\resto" na raiz do titulo): conteudo do jogo.
    return finish(Mount::game, "(relative)", path);
}

// ---------- tempo NT (100 ns desde 1601) <-> TIME_FIELDS ----------
struct TimeFields {
    uint16_t year, month, day, hour, minute, second, milliseconds, weekday;
};
inline TimeFields nt_ticks_to_fields(uint64_t ticks) {
    uint64_t days = ticks / 864000000000ull;
    uint64_t rem = ticks % 864000000000ull;
    TimeFields f{};
    f.hour = uint16_t(rem / 36000000000ull); rem %= 36000000000ull;
    f.minute = uint16_t(rem / 600000000ull); rem %= 600000000ull;
    f.second = uint16_t(rem / 10000000ull); rem %= 10000000ull;
    f.milliseconds = uint16_t(rem / 10000ull);
    f.weekday = uint16_t((days + 1) % 7);  // 1601-01-01 = segunda (1)
    // civil-from-days (Howard Hinnant, dominio publico), epoca 1601-01-01
    int64_t z = int64_t(days) - 134774;    // dias de 1601-01-01 a 1970-01-01
    z += 719468;
    int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    uint64_t doe = uint64_t(z - era * 146097);
    uint64_t yoe = (doe - doe/1460 + doe/36524 - doe/146096) / 365;
    int64_t y = int64_t(yoe) + era * 400;
    uint64_t doy = doe - (365*yoe + yoe/4 - yoe/100);
    uint64_t mp = (5*doy + 2) / 153;
    uint64_t d = doy - (153*mp + 2)/5 + 1;
    uint64_t m = mp < 10 ? mp + 3 : mp - 9;
    f.year = uint16_t(y + (m <= 2));
    f.month = uint16_t(m);
    f.day = uint16_t(d);
    return f;
}
inline uint64_t fields_to_nt_ticks(const TimeFields& f) {
    int64_t y = f.year - (f.month <= 2);
    int64_t era = (y >= 0 ? y : y - 399) / 400;
    uint64_t yoe = uint64_t(y - era * 400);
    uint64_t mp = f.month > 2 ? f.month - 3 : f.month + 9;
    uint64_t doy = (153*mp + 2)/5 + f.day - 1;
    uint64_t doe = yoe * 365 + yoe/4 - yoe/100 + doy;
    int64_t days_unix = era * 146097 + int64_t(doe) - 719468;
    uint64_t days = uint64_t(days_unix + 134774);
    return days * 864000000000ull + uint64_t(f.hour) * 36000000000ull +
           uint64_t(f.minute) * 600000000ull + uint64_t(f.second) * 10000000ull +
           uint64_t(f.milliseconds) * 10000ull;
}

// ---------- SHA-1 / SHA-256 / SHA-512 (implementacao original, FIPS 180-4) ----------
inline uint32_t rotr32(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }
inline uint64_t rotr64(uint64_t x, int n) { return (x >> n) | (x << (64 - n)); }

struct Sha1 {
    uint32_t h[5] = {0x67452301,0xEFCDAB89,0x98BADCFE,0x10325476,0xC3D2E1F0};
    uint64_t len = 0; uint8_t buf[64]{}; size_t buflen = 0;
    void block(const uint8_t* p) {
        uint32_t w[80];
        for (int i = 0; i < 16; ++i)
            w[i] = uint32_t(p[4*i])<<24 | uint32_t(p[4*i+1])<<16 |
                   uint32_t(p[4*i+2])<<8 | p[4*i+3];
        for (int i = 16; i < 80; ++i) {
            uint32_t x = w[i-3]^w[i-8]^w[i-14]^w[i-16];
            w[i] = (x << 1) | (x >> 31);
        }
        uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4];
        for (int i = 0; i < 80; ++i) {
            uint32_t f, k;
            if (i < 20)      { f = (b&c)|(~b&d);          k = 0x5A827999; }
            else if (i < 40) { f = b^c^d;                 k = 0x6ED9EBA1; }
            else if (i < 60) { f = (b&c)|(b&d)|(c&d);     k = 0x8F1BBCDC; }
            else             { f = b^c^d;                 k = 0xCA62C1D6; }
            uint32_t t = ((a<<5)|(a>>27)) + f + e + k + w[i];
            e=d; d=c; c=(b<<30)|(b>>2); b=a; a=t;
        }
        h[0]+=a; h[1]+=b; h[2]+=c; h[3]+=d; h[4]+=e;
    }
    void update(const uint8_t* p, size_t n) {
        len += n;
        while (n) {
            size_t take = std::min(n, 64 - buflen);
            std::memcpy(buf + buflen, p, take); buflen += take; p += take; n -= take;
            if (buflen == 64) { block(buf); buflen = 0; }
        }
    }
    std::array<uint8_t,20> finish() {
        uint64_t bits = len * 8;
        uint8_t pad = 0x80; update(&pad, 1); len -= 1;
        uint8_t zero = 0;
        while (buflen != 56) { update(&zero, 1); len -= 1; }
        uint8_t lb[8]; for (int i = 0; i < 8; ++i) lb[i] = uint8_t(bits >> (56 - 8*i));
        // escreve o comprimento sem passar por update (len ja fechado)
        std::memcpy(buf + 56, lb, 8); block(buf);
        std::array<uint8_t,20> out{};
        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 4; ++j) out[4*i+j] = uint8_t(h[i] >> (24 - 8*j));
        return out;
    }
};

struct Sha256 {
    uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,
                     0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    uint64_t len = 0; uint8_t buf[64]{}; size_t buflen = 0;
    void block(const uint8_t* p) {
        static constexpr uint32_t K[64] = {
            0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
            0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
            0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
            0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
            0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
            0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
            0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
            0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
        uint32_t w[64];
        for (int i = 0; i < 16; ++i)
            w[i] = uint32_t(p[4*i])<<24 | uint32_t(p[4*i+1])<<16 |
                   uint32_t(p[4*i+2])<<8 | p[4*i+3];
        for (int i = 16; i < 64; ++i) {
            uint32_t s0 = rotr32(w[i-15],7)^rotr32(w[i-15],18)^(w[i-15]>>3);
            uint32_t s1 = rotr32(w[i-2],17)^rotr32(w[i-2],19)^(w[i-2]>>10);
            w[i] = w[i-16]+s0+w[i-7]+s1;
        }
        uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],hh=h[7];
        for (int i = 0; i < 64; ++i) {
            uint32_t S1 = rotr32(e,6)^rotr32(e,11)^rotr32(e,25);
            uint32_t ch = (e&f)^(~e&g);
            uint32_t t1 = hh+S1+ch+K[i]+w[i];
            uint32_t S0 = rotr32(a,2)^rotr32(a,13)^rotr32(a,22);
            uint32_t mj = (a&b)^(a&c)^(b&c);
            uint32_t t2 = S0+mj;
            hh=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=hh;
    }
    void update(const uint8_t* p, size_t n) {
        len += n;
        while (n) {
            size_t take = std::min(n, 64 - buflen);
            std::memcpy(buf + buflen, p, take); buflen += take; p += take; n -= take;
            if (buflen == 64) { block(buf); buflen = 0; }
        }
    }
    std::array<uint8_t,32> finish() {
        uint64_t bits = len * 8;
        uint8_t pad = 0x80; update(&pad, 1); len -= 1;
        uint8_t zero = 0;
        while (buflen != 56) { update(&zero, 1); len -= 1; }
        uint8_t lb[8]; for (int i = 0; i < 8; ++i) lb[i] = uint8_t(bits >> (56 - 8*i));
        std::memcpy(buf + 56, lb, 8); block(buf);
        std::array<uint8_t,32> out{};
        for (int i = 0; i < 8; ++i)
            for (int j = 0; j < 4; ++j) out[4*i+j] = uint8_t(h[i] >> (24 - 8*j));
        return out;
    }
};

struct Sha512 {
    uint64_t h[8];
    uint64_t len = 0; uint8_t buf[128]{}; size_t buflen = 0;
    explicit Sha512(bool is384 = false) {
        static constexpr uint64_t H512[8] = {
            0x6a09e667f3bcc908ull,0xbb67ae8584caa73bull,0x3c6ef372fe94f82bull,
            0xa54ff53a5f1d36f1ull,0x510e527fade682d1ull,0x9b05688c2b3e6c1full,
            0x1f83d9abfb41bd6bull,0x5be0cd19137e2179ull};
        static constexpr uint64_t H384[8] = {
            0xcbbb9d5dc1059ed8ull,0x629a292a367cd507ull,0x9159015a3070dd17ull,
            0x152fecd8f70e5939ull,0x67332667ffc00b31ull,0x8eb44a8768581511ull,
            0xdb0c2e0d64f98fa7ull,0x47b5481dbefa4fa4ull};
        std::memcpy(h, is384 ? H384 : H512, sizeof(h));
    }
    void block(const uint8_t* p) {
        static constexpr uint64_t K[80] = {
            0x428a2f98d728ae22ull,0x7137449123ef65cdull,0xb5c0fbcfec4d3b2full,0xe9b5dba58189dbbcull,
            0x3956c25bf348b538ull,0x59f111f1b605d019ull,0x923f82a4af194f9bull,0xab1c5ed5da6d8118ull,
            0xd807aa98a3030242ull,0x12835b0145706fbeull,0x243185be4ee4b28cull,0x550c7dc3d5ffb4e2ull,
            0x72be5d74f27b896full,0x80deb1fe3b1696b1ull,0x9bdc06a725c71235ull,0xc19bf174cf692694ull,
            0xe49b69c19ef14ad2ull,0xefbe4786384f25e3ull,0x0fc19dc68b8cd5b5ull,0x240ca1cc77ac9c65ull,
            0x2de92c6f592b0275ull,0x4a7484aa6ea6e483ull,0x5cb0a9dcbd41fbd4ull,0x76f988da831153b5ull,
            0x983e5152ee66dfabull,0xa831c66d2db43210ull,0xb00327c898fb213full,0xbf597fc7beef0ee4ull,
            0xc6e00bf33da88fc2ull,0xd5a79147930aa725ull,0x06ca6351e003826full,0x142929670a0e6e70ull,
            0x27b70a8546d22ffcull,0x2e1b21385c26c926ull,0x4d2c6dfc5ac42aedull,0x53380d139d95b3dfull,
            0x650a73548baf63deull,0x766a0abb3c77b2a8ull,0x81c2c92e47edaee6ull,0x92722c851482353bull,
            0xa2bfe8a14cf10364ull,0xa81a664bbc423001ull,0xc24b8b70d0f89791ull,0xc76c51a30654be30ull,
            0xd192e819d6ef5218ull,0xd69906245565a910ull,0xf40e35855771202aull,0x106aa07032bbd1b8ull,
            0x19a4c116b8d2d0c8ull,0x1e376c085141ab53ull,0x2748774cdf8eeb99ull,0x34b0bcb5e19b48a8ull,
            0x391c0cb3c5c95a63ull,0x4ed8aa4ae3418acbull,0x5b9cca4f7763e373ull,0x682e6ff3d6b2b8a3ull,
            0x748f82ee5defb2fcull,0x78a5636f43172f60ull,0x84c87814a1f0ab72ull,0x8cc702081a6439ecull,
            0x90befffa23631e28ull,0xa4506cebde82bde9ull,0xbef9a3f7b2c67915ull,0xc67178f2e372532bull,
            0xca273eceea26619cull,0xd186b8c721c0c207ull,0xeada7dd6cde0eb1eull,0xf57d4f7fee6ed178ull,
            0x06f067aa72176fbaull,0x0a637dc5a2c898a6ull,0x113f9804bef90daeull,0x1b710b35131c471bull,
            0x28db77f523047d84ull,0x32caab7b40c72493ull,0x3c9ebe0a15c9bebcull,0x431d67c49c100d4cull,
            0x4cc5d4becb3e42b6ull,0x597f299cfc657e2aull,0x5fcb6fab3ad6faecull,0x6c44198c4a475817ull};
        uint64_t w[80];
        for (int i = 0; i < 16; ++i) {
            w[i] = 0;
            for (int j = 0; j < 8; ++j) w[i] = (w[i] << 8) | p[8*i+j];
        }
        for (int i = 16; i < 80; ++i) {
            uint64_t s0 = rotr64(w[i-15],1)^rotr64(w[i-15],8)^(w[i-15]>>7);
            uint64_t s1 = rotr64(w[i-2],19)^rotr64(w[i-2],61)^(w[i-2]>>6);
            w[i] = w[i-16]+s0+w[i-7]+s1;
        }
        uint64_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],hh=h[7];
        for (int i = 0; i < 80; ++i) {
            uint64_t S1 = rotr64(e,14)^rotr64(e,18)^rotr64(e,41);
            uint64_t ch = (e&f)^(~e&g);
            uint64_t t1 = hh+S1+ch+K[i]+w[i];
            uint64_t S0 = rotr64(a,28)^rotr64(a,34)^rotr64(a,39);
            uint64_t mj = (a&b)^(a&c)^(b&c);
            uint64_t t2 = S0+mj;
            hh=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=hh;
    }
    void update(const uint8_t* p, size_t n) {
        len += n;
        while (n) {
            size_t take = std::min(n, 128 - buflen);
            std::memcpy(buf + buflen, p, take); buflen += take; p += take; n -= take;
            if (buflen == 128) { block(buf); buflen = 0; }
        }
    }
    std::array<uint8_t,64> finish() {
        uint64_t bits = len * 8;
        uint8_t pad = 0x80; update(&pad, 1); len -= 1;
        uint8_t zero = 0;
        while (buflen != 112) { update(&zero, 1); len -= 1; }
        std::memset(buf + 112, 0, 8);
        for (int i = 0; i < 8; ++i) buf[120+i] = uint8_t(bits >> (56 - 8*i));
        block(buf);
        std::array<uint8_t,64> out{};
        for (int i = 0; i < 8; ++i)
            for (int j = 0; j < 8; ++j) out[8*i+j] = uint8_t(h[i] >> (56 - 8*j));
        return out;
    }
};

} // namespace guest_hle_pure
