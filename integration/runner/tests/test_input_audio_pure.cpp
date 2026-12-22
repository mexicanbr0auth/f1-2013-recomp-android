// Teste host (sem Android/guest) da logica pura v197: IPC input seqlock,
// XINPUT_STATE BE, conversao audio planar BE 6ch -> stereo, ring SPSC,
// parse de volume. Compilar: g++ -std=c++20 -O2 -Wall -Wextra -pthread
//   test_input_audio_pure.cpp -o /tmp/test_input_audio_pure
#include "../f1_input_audio_pure.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <thread>
#include <vector>

static int failures = 0;
#define CHECK(cond, name)                                              \
    do {                                                               \
        if (cond) {                                                    \
            std::printf("ok   %s\n", name);                            \
        } else {                                                       \
            std::printf("FAIL %s (linha %d)\n", name, __LINE__);       \
            ++failures;                                                \
        }                                                              \
    } while (0)

static bool near(float a, float b) { return std::fabs(a - b) < 1e-6f; }

static void put_le16(uint8_t* p, uint16_t v) {
    p[0] = uint8_t(v);
    p[1] = uint8_t(v >> 8);
}
static void put_le32(uint8_t* p, uint32_t v) {
    put_le16(p, uint16_t(v));
    put_le16(p + 2, uint16_t(v >> 16));
}
static void put_le64(uint8_t* p, uint64_t v) {
    put_le32(p, uint32_t(v));
    put_le32(p + 4, uint32_t(v >> 32));
}
static void put_be_f32(uint8_t* p, float v) {
    uint32_t bits;
    std::memcpy(&bits, &v, 4);
    p[0] = uint8_t(bits >> 24);
    p[1] = uint8_t(bits >> 16);
    p[2] = uint8_t(bits >> 8);
    p[3] = uint8_t(bits);
}

int main() {
    using namespace f1_pure;

    // ---- Input: snapshot valido ----
    uint8_t buf[kInputStateBytes]{};
    put_le32(buf, kInputMagic);
    put_le32(buf + 4, 42);               // seq par
    put_le16(buf + 8, 0x1001);           // A + dpad up
    buf[10] = 10;                        // lt
    buf[11] = 255;                       // rt (acelerador)
    put_le16(buf + 12, uint16_t(int16_t(-32768)));
    put_le16(buf + 14, 32767);
    put_le16(buf + 16, uint16_t(int16_t(-1234)));
    put_le16(buf + 18, 5678);
    put_le64(buf + 24, 1766000000000ull);
    InputState s;
    CHECK(parse_input_snapshot(buf, sizeof(buf), s), "input snapshot parse");
    CHECK(s.buttons == 0x1001 && s.lt == 10 && s.rt == 255, "input buttons/triggers");
    CHECK(s.lx == -32768 && s.ly == 32767 && s.rx == -1234 && s.ry == 5678,
          "input thumbs i16");
    CHECK(s.seq == 42 && s.timestamp_ms == 1766000000000ull, "input seq/timestamp");

    // ---- Input: rejeicoes ----
    uint8_t bad[kInputStateBytes];
    std::memcpy(bad, buf, sizeof(bad));
    put_le32(bad, 0xDEADBEEF);
    CHECK(!parse_input_snapshot(bad, sizeof(bad), s), "input magic errado rejeita");
    std::memcpy(bad, buf, sizeof(bad));
    put_le32(bad + 4, 43);  // seq impar
    CHECK(!parse_input_snapshot(bad, sizeof(bad), s), "input seq impar rejeita");
    CHECK(!parse_input_snapshot(buf, 32, s), "input buffer curto rejeita");
    CHECK(!read_input_seqlock(nullptr, s), "input seqlock null rejeita");

    // ---- Input: seqlock com escritor concorrente ----
    // Escritor publica rt = seq/2 (consistente); leitor nunca pode ver
    // combinacao rasgada (rt != seq/2) nem seq impar.
    alignas(8) static uint8_t shared[kInputStateBytes];
    std::memset(shared, 0, sizeof(shared));
    put_le32(shared, kInputMagic);
    std::atomic<bool> stop{false};
    std::thread writer([&] {
        uint32_t seq = 0;
        while (!stop.load(std::memory_order_relaxed)) {
            seq += 2;
            __atomic_store_n(reinterpret_cast<uint32_t*>(shared + 4), seq - 1,
                             __ATOMIC_RELEASE);
            shared[11] = uint8_t((seq / 2) & 0xFF);
            put_le16(shared + 8, uint16_t(seq));
            __atomic_store_n(reinterpret_cast<uint32_t*>(shared + 4), seq,
                             __ATOMIC_RELEASE);
        }
    });
    bool torn = false;
    int reads_ok = 0;
    for (int i = 0; i < 200000; ++i) {
        InputState r;
        if (read_input_seqlock(shared, r)) {
            ++reads_ok;
            if ((r.seq & 1u) || r.buttons != uint16_t(r.seq) ||
                r.rt != uint8_t((r.seq / 2) & 0xFF))
                torn = true;
        }
    }
    stop.store(true);
    writer.join();
    CHECK(!torn, "input seqlock sem leitura rasgada");
    CHECK(reads_ok > 1000, "input seqlock leituras validas sob contencao");

    // ---- XINPUT_STATE BE ----
    InputState in;
    in.buttons = 0x8001;
    in.lt = 0x12;
    in.rt = 0x34;
    in.lx = -2;
    in.ly = 0x0102;
    in.rx = -32768;
    in.ry = 32767;
    uint8_t out[16]{};
    write_xinput_state_be(out, 0x01020304, in);
    const uint8_t want[16] = {0x01, 0x02, 0x03, 0x04, 0x80, 0x01, 0x12, 0x34,
                              0xFF, 0xFE, 0x01, 0x02, 0x80, 0x00, 0x7F, 0xFF};
    CHECK(std::memcmp(out, want, 16) == 0, "xinput_state big-endian exato");
    InputState same = in;
    same.seq = 999;
    same.timestamp_ms = 123;
    CHECK(input_control_equal(in, same), "input equal ignora seq/timestamp");
    same.rt ^= 1;
    CHECK(!input_control_equal(in, same), "input equal detecta mudanca");

    // ---- Audio: conversao planar BE 6ch -> stereo ----
    std::vector<uint8_t> frame(kAudioFrameBytes, 0);
    auto set_ch = [&](size_t ch, size_t i, float v) {
        put_be_f32(frame.data() + (ch * kAudioFrameSamples + i) * 4, v);
    };
    // amostra 0: FL=0.5 FR=-0.5 C=0.0 LFE=1.0 BL=0.0 BR=0.0
    set_ch(0, 0, 0.5f);
    set_ch(1, 0, -0.5f);
    set_ch(3, 0, 1.0f);  // LFE nao entra no downmix
    // amostra 1: so centro 1.0 -> L=R=0.7071
    set_ch(2, 1, 1.0f);
    // amostra 2: FL=1 BL=1 -> 1.707 clamp 1.0 ; FR=-1 BR=-1 -> -1.0
    set_ch(0, 2, 1.0f);
    set_ch(4, 2, 1.0f);
    set_ch(1, 2, -1.0f);
    set_ch(5, 2, -1.0f);
    // amostra 3: NaN/Inf -> 0
    set_ch(0, 3, NAN);
    set_ch(1, 3, INFINITY);
    set_ch(2, 3, -INFINITY);
    // amostra 4: BE de verdade (bytes 3F800000 = 1.0); LE leria ~4.6e-41
    frame[(0 * kAudioFrameSamples + 4) * 4 + 0] = 0x3F;
    frame[(0 * kAudioFrameSamples + 4) * 4 + 1] = 0x80;
    float stereo[kAudioFrameSamples * 2];
    const float peak =
        convert_planar_be_6ch_to_stereo(frame.data(), stereo, 1.0f);
    CHECK(near(stereo[0], 0.5f) && near(stereo[1], -0.5f), "audio FL/FR + LFE fora");
    CHECK(near(stereo[2], 0.70710678f) && near(stereo[3], 0.70710678f),
          "audio centro 0.707 nos dois");
    CHECK(near(stereo[4], 1.0f) && near(stereo[5], -1.0f), "audio clamp +-1");
    CHECK(stereo[6] == 0.0f && stereo[7] == 0.0f, "audio NaN/Inf -> 0");
    CHECK(near(stereo[8], 1.0f) && stereo[9] == 0.0f, "audio float big-endian");
    CHECK(near(peak, 1.0f), "audio peak pos-clamp");
    // volume 0.5
    const float peak_half =
        convert_planar_be_6ch_to_stereo(frame.data(), stereo, 0.5f);
    CHECK(near(stereo[0], 0.25f) && near(peak_half, 0.85355339f),
          "audio volume aplicado antes do clamp");

    // ---- Ring SPSC ----
    StereoFrameRing<4> ring;  // 4 frames = 1024 amostras
    float in_frame[kAudioFrameSamples * 2];
    for (size_t i = 0; i < kAudioFrameSamples; ++i) {
        in_frame[i * 2] = float(i);
        in_frame[i * 2 + 1] = -float(i);
    }
    CHECK(ring.push_frame(in_frame), "ring push 1");
    CHECK(ring.fill_samples() == kAudioFrameSamples, "ring fill apos push");
    float out_buf[kAudioFrameSamples * 2];
    size_t real = ring.pop_samples(out_buf, 100, true);
    CHECK(real == 100 && near(out_buf[0], 0) && near(out_buf[99 * 2], 99) &&
              near(out_buf[99 * 2 + 1], -99),
          "ring pop parcial ordenado");
    real = ring.pop_samples(out_buf, 200, true);  // 156 reais + 44 silencio
    CHECK(real == 156 && near(out_buf[155 * 2], 255) && out_buf[156 * 2] == 0 &&
              out_buf[199 * 2 + 1] == 0,
          "ring underrun completa silencio");
    CHECK(ring.underrun_samples() == 44, "ring underrun contado");
    // Enche ate o limite: 4 frames cabem, 5o descarta (drop-newest).
    for (int i = 0; i < 4; ++i) CHECK(ring.push_frame(in_frame), "ring enche");
    CHECK(!ring.push_frame(in_frame) && ring.drops() == 1,
          "ring cheio descarta novo e conta");
    // Wrap: drena tudo e empurra de novo (posicoes absolutas crescem).
    std::vector<float> drain(1024 * 2);
    real = ring.pop_samples(drain.data(), 1024, false);
    CHECK(real == 1024 && ring.fill_samples() == 0, "ring drena total");
    CHECK(ring.push_frame(in_frame), "ring push apos wrap");
    real = ring.pop_samples(out_buf, kAudioFrameSamples, false);
    CHECK(real == kAudioFrameSamples && near(out_buf[255 * 2], 255),
          "ring dados corretos apos wrap");

    // ---- volume cfg ----
    float vol = -1;
    CHECK(parse_volume_cfg("volume=0.25\n", vol) && near(vol, 0.25f),
          "volume cfg 0.25");
    CHECK(parse_volume_cfg("x=1 volume=2", vol) && near(vol, 1.0f),
          "volume cfg clamp 1");
    CHECK(parse_volume_cfg("volume=-0.5", vol) && near(vol, 0.0f),
          "volume cfg clamp 0");
    CHECK(!parse_volume_cfg("sem volume", vol), "volume cfg ausente");
    CHECK(!parse_volume_cfg("volume=abc", vol), "volume cfg invalido");
    CHECK(!parse_volume_cfg(nullptr, vol), "volume cfg null");

    std::printf(failures ? "RESULT FAIL failures=%d\n" : "RESULT PASS\n",
                failures);
    return failures ? 1 : 0;
}
