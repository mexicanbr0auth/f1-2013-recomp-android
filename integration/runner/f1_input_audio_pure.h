#pragma once
// Logica pura (sem Android/guest) do runner v197: IPC de input, conversao
// de audio XAudio e ring SPSC. Incluido pelo diag-runner-v197.cpp e pelo
// teste host em tests/test_input_audio_pure.cpp. Codigo original.
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace f1_pure {

// ---------------- Input IPC (filesDir/input.state, 64B LE, seqlock) -------
// Contrato com o app (InputStateWriter.java):
//   0 u32 magic 0x4E493146 ("F1IN")   4 u32 seq (impar = escrevendo)
//   8 u16 buttons (bits XInput)      10 u8 lt        11 u8 rt
//  12 i16 lx  14 i16 ly  16 i16 rx  18 i16 ry   (positivo = cima)
//  20 u32 reservado                  24 u64 timestamp_ms (wall clock)
//  32..63 zero
constexpr uint32_t kInputMagic = 0x4E493146u;
constexpr size_t kInputStateBytes = 64;

struct InputState {
    uint16_t buttons = 0;
    uint8_t lt = 0;
    uint8_t rt = 0;
    int16_t lx = 0;
    int16_t ly = 0;
    int16_t rx = 0;
    int16_t ry = 0;
    uint32_t seq = 0;
    uint64_t timestamp_ms = 0;
};

inline uint16_t load_le16(const uint8_t* p) {
    return uint16_t(uint16_t(p[0]) | (uint16_t(p[1]) << 8));
}
inline uint32_t load_le32(const uint8_t* p) {
    return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) |
           (uint32_t(p[3]) << 24);
}
inline uint64_t load_le64(const uint8_t* p) {
    return uint64_t(load_le32(p)) | (uint64_t(load_le32(p + 4)) << 32);
}

// Parse de um snapshot ja consistente. false = magic errado / seq impar /
// buffer curto (chamador trata como estado neutro).
inline bool parse_input_snapshot(const uint8_t* p, size_t len, InputState& out) {
    if (!p || len < kInputStateBytes) return false;
    if (load_le32(p) != kInputMagic) return false;
    const uint32_t seq = load_le32(p + 4);
    if (seq & 1u) return false;
    out.buttons = load_le16(p + 8);
    out.lt = p[10];
    out.rt = p[11];
    out.lx = int16_t(load_le16(p + 12));
    out.ly = int16_t(load_le16(p + 14));
    out.rx = int16_t(load_le16(p + 16));
    out.ry = int16_t(load_le16(p + 18));
    out.seq = seq;
    out.timestamp_ms = load_le64(p + 24);
    return true;
}

// Leitura seqlock lock-free sobre memoria compartilhada (mmap). Retry
// limitado: seq impar persistente ou contencao longa -> false (neutro),
// nunca gira esperando o escritor.
inline bool read_input_seqlock(const uint8_t* shared, InputState& out,
                               int max_retries = 64) {
    if (!shared) return false;
    for (int attempt = 0; attempt < max_retries; ++attempt) {
        const uint32_t seq1 = __atomic_load_n(
            reinterpret_cast<const uint32_t*>(shared + 4), __ATOMIC_ACQUIRE);
        if (seq1 & 1u) continue;
        uint8_t snapshot[kInputStateBytes];
        for (size_t i = 0; i < kInputStateBytes; ++i)
            snapshot[i] = __atomic_load_n(shared + i, __ATOMIC_RELAXED);
        const uint32_t seq2 = __atomic_load_n(
            reinterpret_cast<const uint32_t*>(shared + 4), __ATOMIC_ACQUIRE);
        if (seq1 != seq2) continue;
        return parse_input_snapshot(snapshot, sizeof(snapshot), out);
    }
    return false;
}

// Igualdade do estado "de controle" (sem seq/timestamp): decide se o
// dwPacketNumber do XINPUT_STATE incrementa.
inline bool input_control_equal(const InputState& a, const InputState& b) {
    return a.buttons == b.buttons && a.lt == b.lt && a.rt == b.rt &&
           a.lx == b.lx && a.ly == b.ly && a.rx == b.rx && a.ry == b.ry;
}

// XINPUT_STATE guest (16B, BIG-ENDIAN): +0 u32 packet, +4 u16 buttons,
// +6 u8 lt, +7 u8 rt, +8/+10/+12/+14 i16 thumbs lx,ly,rx,ry.
inline void write_xinput_state_be(uint8_t* out, uint32_t packet,
                                  const InputState& s) {
    auto put32 = [&](size_t off, uint32_t v) {
        out[off] = uint8_t(v >> 24);
        out[off + 1] = uint8_t(v >> 16);
        out[off + 2] = uint8_t(v >> 8);
        out[off + 3] = uint8_t(v);
    };
    auto put16 = [&](size_t off, uint16_t v) {
        out[off] = uint8_t(v >> 8);
        out[off + 1] = uint8_t(v);
    };
    put32(0, packet);
    put16(4, s.buttons);
    out[6] = s.lt;
    out[7] = s.rt;
    put16(8, uint16_t(s.lx));
    put16(10, uint16_t(s.ly));
    put16(12, uint16_t(s.rx));
    put16(14, uint16_t(s.ry));
}

// ---------------- Audio XAudio (frame 256 x 6ch planar BE f32) -----------
// Formato (referencias publicas Xenia/xsdk): 256 amostras/canal, 6 canais
// planares FL FR C LFE BL BR, floats big-endian, 48 kHz, periodo 5,33 ms.
constexpr size_t kAudioFrameSamples = 256;
constexpr size_t kAudioChannels = 6;
constexpr size_t kAudioFrameBytes = kAudioFrameSamples * kAudioChannels * 4;
constexpr uint32_t kAudioSampleRate = 48000;

inline float load_be_f32(const uint8_t* p) {
    const uint32_t bits = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) |
                          (uint32_t(p[2]) << 8) | uint32_t(p[3]);
    float v;
    std::memcpy(&v, &bits, 4);
    return v;
}

inline float sanitize_sample(float v) {
    return std::isfinite(v) ? v : 0.0f;  // NaN/Inf -> silencio
}
inline float clamp_sample(float v) {
    if (v > 1.0f) return 1.0f;
    if (v < -1.0f) return -1.0f;
    return v;
}

// Converte 1 frame planar BE 6ch -> stereo interleaved (256 frames).
// L = FL + 0.707*C + 0.707*BL ; R = FR + 0.707*C + 0.707*BR (LFE fora).
// Aplica volume e clamp [-1,1]. Retorna o pico absoluto pos-clamp.
inline float convert_planar_be_6ch_to_stereo(const uint8_t* guest,
                                             float* out_stereo,
                                             float volume) {
    constexpr float kCenter = 0.70710678f;
    const uint8_t* fl = guest;
    const uint8_t* fr = guest + kAudioFrameSamples * 4;
    const uint8_t* c = guest + 2 * kAudioFrameSamples * 4;
    const uint8_t* bl = guest + 4 * kAudioFrameSamples * 4;
    const uint8_t* br = guest + 5 * kAudioFrameSamples * 4;
    float peak = 0.0f;
    for (size_t i = 0; i < kAudioFrameSamples; ++i) {
        const float center = sanitize_sample(load_be_f32(c + i * 4)) * kCenter;
        const float l = clamp_sample(
            (sanitize_sample(load_be_f32(fl + i * 4)) + center +
             sanitize_sample(load_be_f32(bl + i * 4)) * kCenter) * volume);
        const float r = clamp_sample(
            (sanitize_sample(load_be_f32(fr + i * 4)) + center +
             sanitize_sample(load_be_f32(br + i * 4)) * kCenter) * volume);
        out_stereo[i * 2] = l;
        out_stereo[i * 2 + 1] = r;
        const float al = std::fabs(l), ar = std::fabs(r);
        if (al > peak) peak = al;
        if (ar > peak) peak = ar;
    }
    return peak;
}

// volume=0..1 de um texto tipo audio.cfg. false = nao achou/invalido.
inline bool parse_volume_cfg(const char* text, float& out) {
    if (!text) return false;
    const char* p = std::strstr(text, "volume=");
    if (!p) return false;
    p += 7;
    char* end = nullptr;
    const double v = std::strtod(p, &end);
    if (end == p || !std::isfinite(v)) return false;
    out = float(v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v));
    return true;
}

// Ring SPSC de frames stereo (256 amostras/frame). Produtor unico logico
// (o runner serializa Submit com mutex entre produtores); consumidor unico
// (callback AAudio) sem lock/alocacao. Cheio -> descarta o frame NOVO
// (drop-newest): nunca bloqueia o guest nem avanca o tail do consumidor.
template <size_t kFrames>
class StereoFrameRing {
public:
    static constexpr size_t kCapacityFrames = kFrames;
    static constexpr size_t kCapacitySamples = kFrames * kAudioFrameSamples;

    // true = enfileirou; false = cheio (frame descartado, contado).
    bool push_frame(const float* stereo256) {
        const uint64_t write = write_.load(std::memory_order_relaxed);
        const uint64_t read = read_.load(std::memory_order_acquire);
        if (write - read + kAudioFrameSamples > kCapacitySamples) {
            drops_.fetch_add(1, std::memory_order_relaxed);
            return false;
        }
        float* dst = buffer_ + (write % kCapacitySamples) * 2;
        std::memcpy(dst, stereo256, kAudioFrameSamples * 2 * sizeof(float));
        write_.store(write + kAudioFrameSamples, std::memory_order_release);
        return true;
    }

    // Copia ate `frames` amostras stereo p/ out, completa com silencio.
    // Retorna quantas amostras reais sairam; o resto e underrun (contado
    // em amostras, so quando count_underrun=true).
    size_t pop_samples(float* out, size_t frames, bool count_underrun) {
        const uint64_t read = read_.load(std::memory_order_relaxed);
        const uint64_t write = write_.load(std::memory_order_acquire);
        const uint64_t available = write - read;
        const size_t real = size_t(available < frames ? available : frames);
        // Copia em ate 2 trechos (wrap do ring).
        size_t done = 0;
        while (done < real) {
            const size_t offset = size_t((read + done) % kCapacitySamples);
            const size_t chunk =
                std::min(real - done, kCapacitySamples - offset);
            std::memcpy(out + done * 2, buffer_ + offset * 2,
                        chunk * 2 * sizeof(float));
            done += chunk;
        }
        if (real < frames) {
            std::memset(out + real * 2, 0,
                        (frames - real) * 2 * sizeof(float));
            if (count_underrun)
                underrun_samples_.fetch_add(frames - real,
                                            std::memory_order_relaxed);
        }
        read_.store(read + real, std::memory_order_release);
        return real;
    }

    size_t fill_samples() const {
        const uint64_t write = write_.load(std::memory_order_acquire);
        const uint64_t read = read_.load(std::memory_order_acquire);
        return size_t(write - read);
    }
    uint64_t drops() const { return drops_.load(std::memory_order_relaxed); }
    uint64_t underrun_samples() const {
        return underrun_samples_.load(std::memory_order_relaxed);
    }

private:
    float buffer_[kCapacitySamples * 2]{};
    std::atomic<uint64_t> write_{0};  // em amostras stereo
    std::atomic<uint64_t> read_{0};
    std::atomic<uint64_t> drops_{0};
    std::atomic<uint64_t> underrun_samples_{0};
};

}  // namespace f1_pure
