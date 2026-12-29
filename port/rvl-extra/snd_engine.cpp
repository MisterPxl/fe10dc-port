/* Host sound engine: voices, channels, sequence / wave-sound / stream players and sounds.
   See snd_engine.h. Formulas follow the decompiled FE10 nw4r::snd (lib/ogws/src/nw4r/snd);
   the file names in the comments refer to it. */
#include "snd_engine.h"
#include "snd_fx.h"

#include <algorithm>
#include <array>
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <unordered_map>

namespace snd {
void readAdpcmInfo(const uint8_t* a, WaveData::Ch& c);   /* snd_archive.cpp */

namespace {
inline uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
inline uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
inline float bef32(const uint8_t* p) { uint32_t v = be32(p); float f; memcpy(&f, &v, 4); return f; }
template <class T> inline T clampv(T v, T lo, T hi) { return v < lo ? lo : (v > hi ? hi : v); }

bool gTrace = false;
#define TRACE(...) do { if (gTrace) fprintf(stderr, "fe10-snd: " __VA_ARGS__); } while (0)

/* ------------------------------------------------------------------ Util (snd_Util.cpp) */
float volumeRatio(float db) {            /* Util::CalcVolumeRatio */
    db = clampv(db, -90.4f, 6.0f);
    if (db <= -90.4f) return 0.0f;
    return powf(10.0f, db / 20.0f);
}
float pitchRatio(float microtones) {     /* Util::CalcPitchRatio, 256 per semitone */
    return powf(2.0f, microtones / (12.0f * 256.0f));
}
/* PAN_CURVE_SQRT table: tbl[i] = sqrt(1 - i/256), the curve of all archive sounds; PAN_CURVE_SINCOS:
   tbl[i] = cos(i/256 * pi/2), set by Sound3DActor::SetupSound for sounds with a place on the map or stage */
float panRatio(float pan, bool sinCos) {
    pan = (clampv(pan, -1.0f, 1.0f) + 1.0f) / 2.0f;
    int i = (int)(pan * 256 + 0.5f);
    return sinCos ? cosf(i / 256.0f * ((float)M_PI / 2)) : sqrtf(1.0f - i / 256.0f);
}
bool gMono = false;   /* Options > Sound > Mono (OUTPUT_MODE_MONO) */
uint32_t gRand = 0x12345678;
int32_t calcRandom() {                   /* Util::CalcRandom */
    gRand = gRand * 0x19660Du + 0x3C6EF35Fu;
    return (int32_t)(uint16_t)(gRand >> 16);
}

/* ------------------------------------------------------------------ envelope (snd_EnvGenerator.cpp) */
const int16_t kDbSquare[128] = {
    -723, -722, -721, -651, -601, -562, -530, -503, -480, -460, -442, -425, -410, -396, -383, -371,
    -360, -349, -339, -330, -321, -313, -305, -297, -289, -282, -276, -269, -263, -257, -251, -245,
    -239, -234, -229, -224, -219, -214, -210, -205, -201, -196, -192, -188, -184, -180, -176, -173,
    -169, -165, -162, -158, -155, -152, -149, -145, -142, -139, -136, -133, -130, -127, -125, -122,
    -119, -116, -114, -111, -109, -106, -103, -101, -99,  -96,  -94,  -91,  -89,  -87,  -85,  -82,
    -80,  -78,  -76,  -74,  -72,  -70,  -68,  -66,  -64,  -62,  -60,  -58,  -56,  -54,  -52,  -50,
    -49,  -47,  -45,  -43,  -42,  -40,  -38,  -36,  -35,  -33,  -31,  -30,  -28,  -27,  -25,  -23,
    -22,  -20,  -19,  -17,  -16,  -14,  -13,  -11,  -10,  -8,   -7,   -6,   -4,   -3,   -1,   0};
const float kAttack[128] = {
    0.9992175f, 0.9984326f, 0.9976452f, 0.9968553f, 0.9960629f, 0.9952679f, 0.9944704f, 0.9936704f,
    0.9928677f, 0.9920625f, 0.9912546f, 0.9904441f, 0.9896309f, 0.9888151f, 0.9879965f, 0.9871752f,
    0.9863512f, 0.9855244f, 0.9846949f, 0.9838625f, 0.9830273f, 0.9821893f, 0.9813483f, 0.9805045f,
    0.9796578f, 0.9788081f, 0.9779555f, 0.9770999f, 0.9762413f, 0.9753797f, 0.9745150f, 0.9736472f,
    0.9727763f, 0.9719023f, 0.9710251f, 0.9701448f, 0.9692612f, 0.9683744f, 0.9674844f, 0.9665910f,
    0.9656944f, 0.9647944f, 0.9638910f, 0.9629842f, 0.9620740f, 0.9611604f, 0.9602433f, 0.9593226f,
    0.9583984f, 0.9574706f, 0.9565392f, 0.9556042f, 0.9546655f, 0.9537231f, 0.9527769f, 0.9518270f,
    0.9508732f, 0.9499157f, 0.9489542f, 0.9479888f, 0.9470195f, 0.9460462f, 0.9450689f, 0.9440875f,
    0.9431020f, 0.9421124f, 0.9411186f, 0.9401206f, 0.9391184f, 0.9381118f, 0.9371009f, 0.9360856f,
    0.9350659f, 0.9340417f, 0.9330131f, 0.9319798f, 0.9309420f, 0.9298995f, 0.9288523f, 0.9278004f,
    0.9267436f, 0.9256821f, 0.9246156f, 0.9235442f, 0.9224678f, 0.9213864f, 0.9202998f, 0.9192081f,
    0.9181112f, 0.9170091f, 0.9159016f, 0.9147887f, 0.9136703f, 0.9125465f, 0.9114171f, 0.9102821f,
    0.9091414f, 0.9079949f, 0.9068427f, 0.9056845f, 0.9045204f, 0.9033502f, 0.9021740f, 0.9009916f,
    0.8998029f, 0.8986080f, 0.8974066f, 0.8961988f, 0.8949844f, 0.8900599f, 0.8824622f, 0.8759247f,
    0.8691861f, 0.8636406f, 0.8535788f, 0.8430189f, 0.8286135f, 0.8149099f, 0.8002172f, 0.7780663f,
    0.7554750f, 0.7242125f, 0.6828239f, 0.6329169f, 0.5592135f, 0.4551411f, 0.3298770f, 0.0000000f};

float calcRelease(int r) {
    if (r == 127) return 65535.0f;
    if (r == 126) return 24.0f;
    if (r < 50) return (r * 2 + 1) / 128.0f / 5.0f;
    return 60.0f / (127 - 1 - r) / 5.0f;
}

struct Env {
    enum { ATTACK, HOLD, DECAY, SUSTAIN, RELEASE } status = ATTACK;
    float value = -904.0f, attack = 0.0f, decay = 0.0f, release = 0.0f;
    int sustain = 127, hold = 0, holdCounter = 0;
    void init() { setAttack(127); setHold(0); setDecay(127); setSustain(127); setRelease(127); reset(); }
    void reset() { value = -90.4f * 10.0f; status = ATTACK; }
    void setAttack(int a) { attack = kAttack[clampv(a, 0, 127)]; }
    void setDecay(int d) { decay = calcRelease(clampv(d, 0, 127)); }
    void setSustain(int s) { sustain = clampv(s, 0, 127); }
    void setHold(int h) { h = clampv(h, 0, 127); hold = (h + 1) * (h + 1) / 4; }
    void setRelease(int r) { release = calcRelease(clampv(r, 0, 127)); }
    float get() const { return (status == ATTACK && attack == 0.0f) ? 0.0f : value / 10.0f; }
    void update(int ms) {
        switch (status) {
        case ATTACK:
            while (ms > 0) {
                value *= attack;
                if (value > -(1.0f / 32.0f)) {
                    value = 0.0f;
                    status = HOLD;
                    holdCounter = hold;
                    break;
                }
                ms--;
            }
            break;
        case HOLD:
            if (ms < holdCounter) {
                holdCounter -= ms;
                break;
            }
            ms -= holdCounter;
            holdCounter = 0;
            status = DECAY;
            /* fallthrough */
        case DECAY: {
            float d = kDbSquare[sustain];
            value -= decay * ms;
            if (value < d) {
                value = d;
                status = SUSTAIN;
            }
            break;
        }
        case SUSTAIN: break;
        case RELEASE: value -= release * ms; break;
        }
    }
};

/* ------------------------------------------------------------------ LFO (snd_Lfo.cpp) */
struct LfoParam { float depth = 0.0f; int range = 1; float speed = 6.25f; int delay = 0; };
struct Lfo {
    LfoParam p;
    float counter = 0.0f;
    int delayCounter = 0;
    void reset() { counter = 0.0f; delayCounter = 0; }
    void update(int ms) {
        if (delayCounter < p.delay) {
            if (delayCounter + ms <= p.delay) { delayCounter += ms; return; }
            ms -= p.delay - delayCounter;
            delayCounter = p.delay;
        }
        counter += p.speed * ms / 1000.0f;
        counter -= (int)counter;
    }
    static int sinIdx(int i) {
        static const uint8_t t[33] = {0,   6,   12,  19,  25,  31,  37,  43,  49,  54,  60,
                                      65,  71,  76,  81,  85,  90,  94,  98,  102, 106, 109,
                                      112, 115, 117, 120, 122, 123, 125, 126, 126, 127, 127};
        if (i < 32) return t[i];
        if (i < 64) return t[32 - (i - 32)];
        if (i < 96) return -t[i - 64];
        return -t[32 - (i - 96)];
    }
    float value() const {
        if (p.depth == 0.0f || delayCounter < p.delay) return 0.0f;
        float v = sinIdx((int)(4 * (32 * counter))) / 127.0f;
        return v * p.depth * p.range;
    }
};

/* ------------------------------------------------------------------ sample sources */
struct Strm;   /* stream data shared by the voices of one stream sound */

struct Voice {
    bool active = false, paused = false, ended = false;
    /* source */
    const WaveData* wave = nullptr;     /* one-shot / looped wave (not owned) */
    Strm* strm = nullptr;
    int ch = 0;
    uint32_t pos = 0;                   /* index of the next sample to decode */
    int16_t h1 = 0, h2 = 0;
    int16_t buf[14];
    int bufN = 0, bufI = 0;
    /* resampler */
    double frac = 0.0;
    float s0 = 0.0f, s1 = 0.0f;
    bool primed = false;
    /* params (set by the owner every frame) */
    float rate = kRate, pitch = 1.0f;
    float gL = 0, gR = 0, tL = 0, tR = 0;   /* volume x pan x main out, ramped per frame */
    float sMain = 1.0f, sFx[3] = {0, 0, 0}; /* main send and aux A/B/C sends */
    bool lpfOn = false;                     /* AX one-pole low-pass (AxVoice::SetLpf) */
    float lpfB = 0.0f, lpfY = 0.0f;

    void start(const WaveData* w, int c, uint32_t offset);
    void startStrm(Strm* s, int c, uint32_t offset);
    int16_t next();
    void mix(float* out, float* const* aux, int n);
};

struct Strm {
    MappedFile file;
    WaveData info;                    /* format, loop, channels, rate, loopStart, end */
    int nch = 0;
    uint32_t blockCount = 0, blockSize = 0, blockSamples = 0, lastPadded = 0, lastSamples = 0;
    const uint8_t* data = nullptr;    /* first block */
    const uint8_t* adpc = nullptr;    /* ADPC payload: {yn1, yn2} per block per channel */
    int trackVolume = 127, trackPan = 64;
    bool open(const std::string& path);
    const uint8_t* blockPtr(uint32_t b, int c) const {
        size_t stride = (size_t)blockSize * nch;
        bool last = b == blockCount - 1;
        return data + stride * b + (size_t)c * (last ? lastPadded : blockSize);
    }
};

bool Strm::open(const std::string& path) {
    if (!file.mapDisc(path, true)) return false;
    const uint8_t* r = file.p;
    if (file.n < 0x40 || memcmp(r, "RSTM", 4) != 0) return false;
    uint32_t headOff = be32(r + 0x10), adpcOff = be32(r + 0x18), dataOff = be32(r + 0x20);
    const uint8_t* h = r + headOff + 8;
    const uint8_t* si = h + be32(h + 4);
    info.format = si[0];
    info.loop = si[1] != 0;
    nch = si[2];
    info.channels = std::min(nch, 2);
    info.rate = (si[3] << 16) + be16(si + 4);
    info.loopStart = be32(si + 8);
    info.end = be32(si + 12);
    blockCount = be32(si + 0x14);
    blockSize = be32(si + 0x18);
    blockSamples = be32(si + 0x1C);
    lastSamples = be32(si + 0x24);
    lastPadded = be32(si + 0x28);
    /* tracks: first track's volume/pan */
    const uint8_t* tt = h + be32(h + 12);
    if (tt[0] > 0 && tt[1] == 1) {
        const uint8_t* t = h + be32(tt + 4 + 4);
        trackVolume = t[0];
        trackPan = t[1];
    }
    /* channels */
    const uint8_t* ct = h + be32(h + 20);
    for (int c = 0; c < info.channels && c < ct[0]; c++) {
        const uint8_t* ce = h + be32(ct + 4 + 8 * c + 4);
        if (info.format == 2) readAdpcmInfo(h + be32(ce + 4), info.ch[c]);
    }
    adpc = r + adpcOff + 8;
    const uint8_t* d = r + dataOff + 8;   /* DATA payload: u32 offset of the samples from the payload */
    data = d + be32(d);
    return info.end > 0 && blockSamples > 0;
}

void Voice::start(const WaveData* w, int c, uint32_t offset) {
    *this = Voice();
    wave = w;
    ch = c;
    active = true;
    rate = (float)w->rate;
    h1 = w->ch[c].yn1;
    h2 = w->ch[c].yn2;
    pos = offset < w->end ? offset : 0;
    if (pos && w->format == 2) { h1 = h2 = 0; }   /* nw4r: start offset -> history from frame (approx.) */
}

void Voice::startStrm(Strm* s, int c, uint32_t offset) {
    *this = Voice();
    strm = s;
    ch = c;
    active = true;
    rate = (float)s->info.rate;
    pos = offset < s->info.end ? offset : 0;
    h1 = s->info.ch[c].yn1;
    h2 = s->info.ch[c].yn2;
}

void decodeAdpcmFrame(const uint8_t* f, const int16_t* coef, int16_t& h1, int16_t& h2, int from, int16_t* out) {
    int ps = f[0];
    int c1 = coef[(ps >> 4) * 2], c2 = coef[(ps >> 4) * 2 + 1];
    int scale = 1 << (ps & 0xF);
    for (int i = 0; i < 14; i++) {
        int b = f[1 + (i >> 1)];
        int nib = (i & 1) ? (b & 0xF) : (b >> 4);
        if (nib >= 8) nib -= 16;
        if (i < from) continue;
        int s = ((nib * scale) << 11) + 1024 + c1 * h1 + c2 * h2;
        s >>= 11;
        s = clampv(s, -32768, 32767);
        h2 = h1;
        h1 = (int16_t)s;
        *out++ = (int16_t)s;
    }
}

int16_t Voice::next() {
    if (bufI < bufN) return buf[bufI++];
    if (ended) return 0;
    const WaveData& w = strm ? strm->info : *wave;
    if (pos >= w.end) {
        if (!w.loop) { ended = true; return 0; }
        pos = w.loopStart;
        if (w.format != 2) {
            /* PCM: no decoder history */
        } else if (strm) {
            /* history at the loop block from the ADPC table, then decode up to the loop sample */
            uint32_t b = pos / strm->blockSamples;
            const uint8_t* a = strm->adpc + ((size_t)b * strm->nch + ch) * 4;
            h1 = (int16_t)be16(a);
            h2 = (int16_t)be16(a + 2);
            uint32_t s = b * strm->blockSamples;
            const uint8_t* bp = strm->blockPtr(b, ch);
            int16_t tmp[14];
            while (s + 14 <= pos) {
                decodeAdpcmFrame(bp + ((s - b * strm->blockSamples) / 14) * 8, strm->info.ch[ch].coef, h1, h2, 0, tmp);
                s += 14;
            }
            /* the remaining (pos - s) samples of this frame are decoded and skipped below */
            if (pos > s) {
                const uint8_t* f = bp + ((s - b * strm->blockSamples) / 14) * 8;
                int skip = (int)(pos - s);
                decodeAdpcmFrame(f, strm->info.ch[ch].coef, h1, h2, 0, buf);
                bufN = 14;
                bufI = skip;
                pos = s + 14;
                return buf[bufI++];
            }
        } else {
            h1 = w.ch[ch].loopYn1;
            h2 = w.ch[ch].loopYn2;
        }
    }
    if (w.format == 2) {
        uint32_t frame, within;
        const uint8_t* fp;
        if (strm) {
            uint32_t b = pos / strm->blockSamples;
            uint32_t in = pos - b * strm->blockSamples;
            frame = in / 14;
            within = in % 14;
            fp = strm->blockPtr(b, ch) + frame * 8;
        } else {
            frame = pos / 14;
            within = pos % 14;
            fp = w.ch[ch].data + frame * 8;
        }
        int n = 14 - (int)within;
        int16_t tmp[14];
        decodeAdpcmFrame(fp, w.ch[ch].coef, h1, h2, (int)within, tmp);
        if (pos + n > w.end) n = (int)(w.end - pos);
        memcpy(buf, tmp, n * 2);
        bufN = n;
        bufI = 0;
        pos += n;
    } else {
        /* PCM: decode up to 14 samples */
        int n = (int)std::min<uint32_t>(14, w.end - pos);
        for (int i = 0; i < n; i++) {
            uint32_t s = pos + i;
            const uint8_t* base;
            uint32_t idx = s;
            if (strm) {
                uint32_t b = s / strm->blockSamples;
                idx = s - b * strm->blockSamples;
                base = strm->blockPtr(b, ch);
            } else {
                base = w.ch[ch].data;
            }
            buf[i] = w.format == 1 ? (int16_t)be16(base + idx * 2) : (int16_t)((int8_t)base[idx] << 8);
        }
        bufN = n;
        bufI = 0;
        pos += n;
    }
    if (bufN == 0) { ended = true; return 0; }
    return buf[bufI++];
}

void Voice::mix(float* out, float* const* aux, int n) {
    if (!active || paused) return;
    if (!primed) {
        s0 = 0.0f;
        s1 = next() / 32768.0f;
        primed = true;
    }
    double step = (double)rate / kRate * pitch;
    if (step > 16.0) step = 16.0;
    float dL = (tL - gL) / n, dR = (tR - gR) / n;
    const bool anyFx = sFx[0] > 0.0f || sFx[1] > 0.0f || sFx[2] > 0.0f;
    for (int i = 0; i < n; i++) {
        float s = s0 + (s1 - s0) * (float)frac;
        if (lpfOn) {
            lpfY = s * (1.0f - lpfB) + lpfY * lpfB;
            s = lpfY;
        }
        gL += dL;
        gR += dR;
        float l = s * gL, r = s * gR;
        out[2 * i] += l * sMain;
        out[2 * i + 1] += r * sMain;
        if (anyFx)
            for (int b = 0; b < 3; b++)
                if (sFx[b] > 0.0f) {
                    aux[b][2 * i] += l * sFx[b];
                    aux[b][2 * i + 1] += r * sFx[b];
                }
        frac += step;
        while (frac >= 1.0) {
            frac -= 1.0;
            s0 = s1;
            s1 = next() / 32768.0f;
        }
    }
    gL = tL;
    gR = tR;
    if (ended && bufI >= bufN && s0 == 0.0f && s1 == 0.0f) active = false;
    else if (ended && bufI >= bufN) { /* let the last two samples play out */ s0 = s1; s1 = 0.0f; }
}

/* output gains of one voice (Voice::CalcMixParam, stereo output, PAN_MODE_DUAL);
   lpf is the nw4r scale (1.0 = open, Util::CalcLpfFreq) */
void setGains(Voice& v, int nch, int c, float volume, float pan, float mainOut, float mainSend,
              const float* fx, float lpf, bool sinCos) {
    float voicePan = nch == 2 ? (c == 0 ? -1.0f : 1.0f) : 0.0f;
    float p = pan + voicePan;
    float vol = clampv(volume, 0.0f, 1.0f) * mainOut;
    v.tL = vol * panRatio(p, sinCos);
    v.tR = vol * panRatio(-p, sinCos);
    if (gMono) v.tL = v.tR = 0.5f * (v.tL + v.tR);
    v.sMain = clampv(mainSend + 1.0f, 0.0f, 1.0f);
    for (int b = 0; b < 3; b++) v.sFx[b] = fx ? clampv(fx[b], 0.0f, 1.0f) : 0.0f;
    int freq = (int)(32000 * pow(2.0, 10.0 * (clampv(lpf, 0.0f, 1.0f) - 1.0)));
    if (freq >= 16000) {
        v.lpfOn = false;
    } else {
        if (!v.lpfOn) v.lpfY = 0.0f;
        v.lpfOn = true;
        float w = 2.0f * (float)M_PI * freq / kRate;
        float k = 2.0f - cosf(w);
        v.lpfB = k - sqrtf(k * k - 1.0f);   /* one-pole, -3 dB at freq */
    }
}

/* ------------------------------------------------------------------ channel (snd_Channel.cpp) */
struct Channel;
typedef void (*ChannelCallback)(Channel*, bool stopped, void* arg);

struct Channel {
    bool used = false, active = false, pause = false, autoSweep = true, releasePriorityFix = false, ignoreNoteOff = false;
    Voice voice[2];
    WaveData wave;
    int nch = 1;
    int priority = 64;
    int length = 0, key = 60, originalKey = 60, keyGroup = 0;
    float initVolume = 1, initPan = 0, tune = 1;
    float userVolume = 1, userPitch = 0, userPitchRatio = 1, userPan = 0, userLpf = 0;
    float mainOut = 1, mainSend = 0, fxSend[3] = {0, 0, 0};
    bool sinCosPan = false;
    float sweepPitch = 0;
    int sweepLength = 0, sweepCounter = 0;
    Env env;
    Lfo lfo;
    int lfoTarget = 0;   /* 0 pitch, 1 volume, 2 pan */
    ChannelCallback cb = nullptr;
    void* cbArg = nullptr;
    Channel* nextTrack = nullptr;
    uint64_t age = 0;

    void initParam(ChannelCallback c, void* a) {
        cb = c; cbArg = a; pause = false; autoSweep = true; releasePriorityFix = false; ignoreNoteOff = false;
        length = 0; key = 60; originalKey = 60;
        initVolume = 1; initPan = 0; tune = 1;
        userVolume = 1; userPitch = 0; userPitchRatio = 1; userPan = 0; userLpf = 0;
        mainOut = 1; mainSend = 0; fxSend[0] = fxSend[1] = fxSend[2] = 0; sinCosPan = false;
        sweepPitch = 0; sweepLength = 0; sweepCounter = 0;
        env.init();
        lfo.p = LfoParam();
        lfoTarget = 0;
        keyGroup = 0;
        nextTrack = nullptr;
    }
    void start(const WaveData& w, int len, uint32_t offset) {
        wave = w;
        nch = w.channels;
        length = len;
        lfo.reset();
        env.reset();
        sweepCounter = 0;
        for (int c = 0; c < nch; c++) voice[c].start(&wave, c, offset);
        active = true;
    }
    void release() {
        if (env.status != Env::RELEASE) {
            if (!releasePriorityFix) priority = 1;
            env.status = Env::RELEASE;
        }
        pause = false;
    }
    void noteOff() { if (!ignoreNoteOff) release(); }
    float sweepValue() const {
        if (sweepPitch == 0.0f || sweepCounter >= sweepLength) return 0.0f;
        return sweepPitch * (sweepLength - sweepCounter) / sweepLength;
    }
    void updateSweep(int n) { sweepCounter += n; if (sweepCounter > sweepLength) sweepCounter = sweepLength; }
    void stop(bool byOwner);
    void update(bool periodic);
};

constexpr int kMaxChannels = 96;
Channel gChannels[kMaxChannels];
uint64_t gAgeCounter = 0;

void Channel::stop(bool /*byOwner*/) {
    if (!active && !used) return;
    for (auto& v : voice) v.active = false;
    active = false;
    ChannelCallback c = cb;
    void* a = cbArg;
    cb = nullptr;
    used = false;
    if (c) c(this, true, a);
}

void Channel::update(bool periodic) {
    if (!active) return;
    if (pause) periodic = false;
    float lfoValue = lfo.value();
    float volume = initVolume * userVolume;
    float ve = volumeRatio(env.get());
    if (lfoTarget == 1) ve *= volumeRatio(6.0f * lfoValue);
    if (env.status == Env::RELEASE && volume * ve == 0.0f) { stop(false); return; }
    if (env.status == Env::RELEASE && ve == 0.0f) { stop(false); return; }
    float cent = (float)(key - originalKey) + sweepValue() + userPitch;
    if (lfoTarget == 0) cent += lfoValue;
    float pitch = pitchRatio(256.0f * cent) * tune * userPitchRatio;
    float pan = initPan + userPan + (lfoTarget == 2 ? lfoValue : 0.0f);
    if (periodic) {
        if (autoSweep) updateSweep(3);
        lfo.update(3);
        env.update(3);
    }
    bool allEnded = true;
    for (int c = 0; c < nch; c++) {
        Voice& v = voice[c];
        v.paused = pause;
        v.pitch = pitch;
        setGains(v, nch, c, volume * ve, pan, mainOut, mainSend, fxSend, 1.0f + userLpf, sinCosPan);
        if (v.active) allEnded = false;
    }
    if (allEnded) stop(false);
}

Channel* allocChannel(int priority, ChannelCallback cb, void* arg) {
    Channel* best = nullptr;
    for (auto& c : gChannels)
        if (!c.used) { best = &c; break; }
    if (!best) {
        /* steal the lowest-priority (then oldest) channel if it is not above ours */
        for (auto& c : gChannels)
            if (!best || c.priority < best->priority || (c.priority == best->priority && c.age < best->age)) best = &c;
        if (!best || best->priority > priority) return nullptr;
        best->stop(false);
    }
    best->initParam(cb, arg);
    best->used = true;
    best->active = false;
    best->priority = priority;
    best->age = ++gAgeCounter;
    return best;
}

/* ------------------------------------------------------------------ players */
struct PlayerParams {   /* BasicPlayer: set by the sound (game frame), read by the player (3 ms) */
    float volume = 1, pitch = 1, pan = 0, surroundPan = 0, lpf = 0, mainOut = 1, mainSend = 0;
    float fxSend[3] = {0, 0, 0};
    bool sinCosPan = false;
};

struct Player {
    PlayerParams prm;
    bool started = false, paused = false, active = true;
    virtual ~Player() {}
    virtual bool start() { started = true; return true; }
    virtual void stop() = 0;                /* immediate */
    virtual void pauseFlag(bool on) { paused = on; }
    virtual void tick() = 0;                /* every 3 ms, before the channel updates */
    virtual void mix(float* /*out*/, float* const* /*aux*/) {}   /* streams mix their own voices */
};

/* ---- bank (snd_Bank.cpp / snd_BankFile.cpp) */
struct BankFile {
    const uint8_t* raw = nullptr;
    const uint8_t* wavePool = nullptr;
    const uint8_t* data = nullptr;    /* DATA payload */
    const uint8_t* waveBlk = nullptr; /* WAVE payload */
    std::vector<std::unique_ptr<WaveData>> waves;   /* decoded lazily */

    bool init(const uint8_t* r, const uint8_t* pool) {
        raw = r;
        wavePool = pool;
        if (memcmp(r, "RBNK", 4) != 0) return false;
        uint32_t dOff = be32(r + 0x10), wOff = be32(r + 0x18);
        data = r + dOff + 8;
        waveBlk = wOff ? r + wOff + 8 : nullptr;
        if (waveBlk) waves.resize(be32(waveBlk));
        return true;
    }
    const uint8_t* subRegion(const uint8_t* ref, int split) {
        int type = ref[1];
        const uint8_t* o = data + be32(ref + 4);
        if (type == 1) return ref;
        if (type == 2) {
            int n = o[0];
            int i = 0;
            while (split > o[1 + i]) {
                if (++i >= n) return nullptr;
            }
            return o + ((n + 1 + 3) & ~3) + i * 8;
        }
        if (type == 3) {
            int lo = o[0], hi = o[1];
            if (split < lo || split > hi) return nullptr;
            return o + 4 + (split - lo) * 8;
        }
        return nullptr;
    }
    const uint8_t* instParam(int prg, int key, int vel) {
        if (prg < 0 || prg >= (int)be32(data)) return nullptr;
        const uint8_t* ref = data + 4 + prg * 8;
        if (ref[1] == 0) return nullptr;
        if (ref[1] != 1) {
            ref = subRegion(ref, key);
            if (!ref || ref[1] == 0) return nullptr;
        }
        if (ref[1] != 1) {
            ref = subRegion(ref, vel);
            if (!ref) return nullptr;
        }
        if (ref[1] != 1) return nullptr;
        const uint8_t* p = data + be32(ref + 4);
        if ((int32_t)be32(p) < 0) return nullptr;
        return p;
    }
    const WaveData* wave(int idx) {
        if (!waveBlk || idx < 0 || idx >= (int)waves.size()) return nullptr;
        if (!waves[idx]) {
            auto w = std::make_unique<WaveData>();
            const uint8_t* wi = waveBlk + be32(waveBlk + 4 + 8 * idx + 4);
            if (!readWaveInfo(wi, wavePool, w.get())) return nullptr;
            waves[idx] = std::move(w);
        }
        return waves[idx].get();
    }
};
/* engine state is never destroyed: the mixer thread may still run while the process exits */
auto& gBanks = *new std::unordered_map<uint32_t, std::unique_ptr<BankFile>>;   /* by file id */

BankFile* bankFor(Archive& ar, uint32_t bankId) {
    if (bankId >= ar.bankFile.size()) return nullptr;
    uint32_t fid = ar.bankFile[bankId];
    auto it = gBanks.find(fid);
    if (it != gBanks.end()) return it->second.get();
    const uint8_t *d, *w;
    if (!ar.file(fid, &d, &w)) return nullptr;
    auto b = std::make_unique<BankFile>();
    if (!b->init(d, w)) return nullptr;
    BankFile* p = b.get();
    gBanks[fid] = std::move(b);
    return p;
}

/* ---- sequence player (snd_SeqPlayer.cpp, snd_SeqTrack.cpp, snd_MmlParser.cpp) */
int16_t gGlobalVar[16];
bool gGlobalVarInit = false;

struct SeqPlayer;
struct Track {
    bool open = false;
    SeqPlayer* player = nullptr;
    int no = 0;
    const uint8_t* base = nullptr;
    const uint8_t* cur = nullptr;
    const uint8_t* end = nullptr;
    int prgNo = 0, priority = 64, wait = 0;
    bool mute = false, silence = false, noteFinishWait = false, portaFlag = false, damper = false;
    int volume = 127, volume2 = 127, pan = 0, initPan = 0, surroundPan = 0, pitchBend = 0;
    int attack = 0xFF, decay = 0xFF, sustain = 0xFF, release = 0xFF, hold = 0xFF;
    int mainSend = 127, fxSend[3] = {0, 0, 0}, lpfFreq = 64, bendRange = 2, portaKey = 60, portaTime = 0;
    float sweepPitch = 0;
    int transpose = 0;
    LfoParam lfo;
    int lfoTarget = 0;
    int16_t var[16];
    /* MML parser state */
    bool noteWait = true, tie = false, cmp = true;
    int depth = 0;
    uint8_t loopCount[3];
    const uint8_t* stack[3];
    Channel* channels = nullptr;

    void initParam() {
        prgNo = 0; priority = 64; wait = 0; mute = silence = noteFinishWait = portaFlag = damper = false;
        volume = volume2 = 127; pan = initPan = surroundPan = pitchBend = 0;
        attack = decay = sustain = release = hold = 0xFF;
        mainSend = 127; fxSend[0] = fxSend[1] = fxSend[2] = 0; lpfFreq = 64; bendRange = 2; portaKey = 60; portaTime = 0;
        sweepPitch = 0; transpose = 0; lfo = LfoParam(); lfoTarget = 0;
        for (auto& v : var) v = -1;
        noteWait = true; tie = false; cmp = true; depth = 0;
    }
    void close();
    void releaseAll(int rel);
    void freeAll();
    void updateChannelParam();
    void updateChannelLength();
    int parseNextTick(bool noteOn);
    int parse(bool noteOn);
    void command(uint32_t cmd, int32_t a1, int32_t a2);
    Channel* noteOn(int key, int vel, int32_t len, bool tieOn);
    int16_t* varPtr(int idx);
    uint8_t rd() { return cur < end ? *cur++ : 0xFF; }
    uint16_t rd16() { uint16_t v = rd(); return (uint16_t)(v << 8 | rd()); }
    uint32_t rd24() { uint32_t v = rd(); v = v << 8 | rd(); return v << 8 | rd(); }
    int32_t rdVar() { uint32_t v = 0; uint8_t b; int n = 0; do { b = rd(); v = v << 7 | (b & 0x7F); } while ((b & 0x80) && ++n < 5); return (int32_t)v; }
    int32_t rdArg(int type);
    static void channelCb(Channel* ch, bool stopped, void* arg);
};

enum { ARG_U8, ARG_S16, ARG_VMIDI, ARG_RANDOM, ARG_VARIABLE };

struct SeqPlayer : Player {
    Track tracks[16];
    bool trackUsed[16] = {};
    int tempo = 120, timebase = 48, volume = 127, chPriority = 64;
    bool releasePriorityFix = false;
    float tempoRatio = 1.0f, tickFraction = 0.0f;
    int16_t localVar[16];
    BankFile* bank = nullptr;
    int panMode = 0, panCurve = 0;

    bool setup(const uint8_t* base, const uint8_t* end, uint32_t offset, uint32_t allocMask, BankFile* b, int prio, bool fix) {
        bank = b;
        chPriority = prio;
        releasePriorityFix = fix;
        for (auto& v : localVar) v = -1;
        if (!gGlobalVarInit) { for (auto& v : gGlobalVar) v = -1; gGlobalVarInit = true; }
        const uint8_t* start = base + offset;
        if (start >= end) return false;
        if (start[0] == 0xFE) allocMask = (uint32_t)(start[1] << 8 | start[2]);
        if (!allocMask) allocMask = 1;
        for (int i = 0; i < 16; i++) {
            Track& t = tracks[i];
            t.player = this;
            t.no = i;
            t.initParam();
            t.base = base;
            t.end = end;
            t.cur = nullptr;
            trackUsed[i] = (allocMask >> i) & 1;
        }
        trackUsed[0] = true;
        tracks[0].cur = start;
        tracks[0].open = true;
        return true;
    }
    float baseTempo() const { return tempoRatio * (timebase * tempo) / 60000.0f; }
    Track* track(int i) { return (i >= 0 && i < 16 && trackUsed[i]) ? &tracks[i] : nullptr; }
    int parseNextTick(bool noteOn) {
        bool any = false;
        for (int i = 0; i < 16; i++) {
            Track* t = track(i);
            if (!t) continue;
            t->updateChannelLength();
            if (t->parseNextTick(noteOn) < 0) closeTrack(i);
            if (t->open) any = true;
        }
        return any ? 0 : 1;
    }
    void closeTrack(int i) {
        Track* t = track(i);
        if (!t) return;
        t->close();
        trackUsed[i] = i == 0;   /* track 0 slot stays, closed */
    }
    void finish() {
        for (int i = 0; i < 16; i++) if (trackUsed[i]) tracks[i].close();
        active = false;
    }
    void stop() override { finish(); }
    void pauseFlag(bool on) override {
        if (paused == on) return;
        paused = on;
        for (int i = 0; i < 16; i++) {
            if (!trackUsed[i]) continue;
            for (Channel* c = tracks[i].channels; c; c = c->nextTrack)
                if (c->active) c->pause = on;
        }
    }
    void tick() override {
        if (!active || !started) return;
        if (!paused) {
            float tpm = baseTempo();
            if (tpm != 0.0f) {
                float rest = 3.0f;
                float nextMs = tickFraction / tpm;
                int guard = 0;
                while (nextMs < rest && guard++ < 1000) {
                    rest -= nextMs;
                    if (parseNextTick(true) != 0) { finish(); return; }
                    tpm = baseTempo();
                    if (tpm == 0.0f) return;
                    nextMs = 1.0f / tpm;
                }
                nextMs -= rest;
                tickFraction = nextMs * tpm;
            }
        }
        for (int i = 0; i < 16; i++)
            if (trackUsed[i]) tracks[i].updateChannelParam();
    }
};

void Track::channelCb(Channel* ch, bool, void* arg) {
    Track* t = (Track*)arg;
    if (t->channels == ch) { t->channels = ch->nextTrack; return; }
    for (Channel* it = t->channels; it && it->nextTrack; it = it->nextTrack) {
        if (it->nextTrack == ch) { it->nextTrack = ch->nextTrack; return; }
    }
}

void Track::close() {
    releaseAll(-1);
    freeAll();
    open = false;
}

void Track::releaseAll(int rel) {
    updateChannelParam();
    for (Channel* c = channels; c; c = c->nextTrack) {
        if (c->active) {
            if (rel >= 0) c->env.setRelease(rel);
            c->release();
        }
    }
}

void Track::freeAll() {
    /* FreeChannel: the channel keeps playing its release on its own, without the track */
    for (Channel* c = channels; c;) {
        Channel* n = c->nextTrack;
        c->cb = nullptr;
        c->nextTrack = nullptr;
        c = n;
    }
    channels = nullptr;
}

void Track::updateChannelLength() {
    if (!open) return;
    for (Channel* c = channels; c; c = c->nextTrack) {
        if (c->length > 0) c->length--;
        if (c->length == 0 && c->env.status != Env::RELEASE && !damper) c->noteOff();
        if (!c->autoSweep) c->updateSweep(1);
    }
}

void Track::updateChannelParam() {
    if (!open || !channels) return;
    SeqPlayer* p = player;
    float pv = volume / 127.0f, pv2 = volume2 / 127.0f, mv = p->volume / 127.0f;
    float vol = pv * pv * pv2 * pv2 * mv * mv * p->prm.volume;
    float pitch = (pitchBend / 128.0f) * bendRange;
    float pr = p->prm.pitch;
    float pn = clampv(pan / 63.0f, -1.0f, 1.0f) + p->prm.pan;
    float mainS = (mainSend / 127.0f) - 1.0f + p->prm.mainSend;
    float lpf = (lpfFreq - 64) / 64.0f + p->prm.lpf;
    float fx[3];
    for (int i = 0; i < 3; i++) fx[i] = fxSend[i] / 127.0f + p->prm.fxSend[i];
    for (Channel* c = channels; c; c = c->nextTrack) {
        c->userLpf = lpf;
        for (int i = 0; i < 3; i++) c->fxSend[i] = fx[i];
        c->userVolume = vol;
        c->userPitch = pitch;
        c->userPitchRatio = pr;
        c->userPan = pn;
        c->sinCosPan = p->prm.sinCosPan;
        c->mainOut = p->prm.mainOut;
        c->mainSend = mainS;
        c->lfo.p = lfo;
        c->lfoTarget = lfoTarget;
    }
}

int16_t* Track::varPtr(int idx) {
    if (idx < 16) return &player->localVar[idx];
    if (idx < 32) return &gGlobalVar[idx - 16];
    if (idx < 48) return &var[idx - 32];
    return nullptr;
}

int32_t Track::rdArg(int type) {
    switch (type) {
    case ARG_U8: return rd();
    case ARG_S16: return (int16_t)rd16();
    case ARG_VMIDI: return rdVar();
    case ARG_VARIABLE: { int16_t* v = varPtr(rd()); return v ? *v : 0; }
    case ARG_RANDOM: {
        int16_t mn = (int16_t)rd16(), mx = (int16_t)rd16();
        int32_t r = calcRandom();
        r *= (mx - mn) + 1;
        r >>= 16;
        return r + mn;
    }
    }
    return 0;
}

int Track::parseNextTick(bool noteOnFlag) {
    if (!open) return 0;
    if (noteFinishWait) {
        if (channels) return 1;
        noteFinishWait = false;
    }
    if (wait > 0 && --wait > 0) return 1;
    if (cur) {
        int guard = 0;
        while (wait == 0 && !noteFinishWait) {
            if (parse(noteOnFlag) == 1) return -1;
            if (++guard > 10000) return -1;   /* runaway data */
        }
    }
    return 1;
}

int Track::parse(bool doNoteOn) {
    int argType = 0;
    bool useArgType = false, exec = true;
    uint32_t cmd = rd();
    if (cmd == 0xA2) { cmd = rd(); exec = cmp; }
    if (cmd == 0xA0) { cmd = rd(); argType = ARG_RANDOM; useArgType = true; }
    if (cmd == 0xA1) { cmd = rd(); argType = ARG_VARIABLE; useArgType = true; }
    if (!(cmd & 0x80)) {
        uint8_t vel = rd();
        int32_t len = rdArg(useArgType ? argType : ARG_VMIDI);
        int k = (int)cmd + transpose;
        if (!exec) return 0;
        k = clampv(k, 0, 127);
        if (!mute && doNoteOn) noteOn(k, vel, len > 0 ? len : -1, tie);
        if (noteWait) {
            wait = len;
            if (len == 0) noteFinishWait = true;
        }
        return 0;
    }
    int32_t a1 = 0, a2 = 0;
    switch (cmd & 0xF0) {
    case 0x80:
        switch (cmd) {
        case 0x80: { int32_t t = rdArg(useArgType ? argType : ARG_VMIDI); if (exec) wait = t; break; }
        case 0x81: { a1 = rdArg(useArgType ? argType : ARG_VMIDI); if (exec) command(cmd, a1, a2); break; }
        case 0x88: { a1 = rd(); a2 = (int32_t)rd24(); if (exec) command(cmd, a1, a2); break; }
        case 0x89:
        case 0x8A: { a1 = (int32_t)rd24(); if (exec) command(cmd, a1, a2); break; }
        }
        break;
    case 0xB0:
    case 0xC0:
    case 0xD0: {
        uint8_t a = (uint8_t)rdArg(useArgType ? argType : ARG_U8);
        if (!exec) break;
        a1 = (cmd == 0xC3 || cmd == 0xC4) ? (int8_t)a : a;
        command(cmd, a1, a2);
        break;
    }
    case 0x90:
        if (exec) command(cmd, a1, a2);
        break;
    case 0xE0:
        a1 = (int16_t)rdArg(useArgType ? argType : ARG_S16);
        if (exec) command(cmd, a1, a2);
        break;
    case 0xF0:
        switch (cmd) {
        case 0xFE: rd16(); break;
        case 0xFF: return 1;
        case 0xF0: {
            uint32_t ex = rd();
            switch (ex & 0xF0) {
            case 0xE0:
                a1 = (int16_t)rdArg(useArgType ? argType : ARG_S16);
                if (exec) command((cmd << 8) + ex, a1, a2);
                break;
            case 0x80:
            case 0x90:
                a1 = rd();
                a2 = (int16_t)rdArg(useArgType ? argType : ARG_S16);
                if (exec) command((cmd << 8) + ex, a1, a2);
                break;
            }
            /* fallthrough as in snd_MmlParser.cpp: the 0xF0 command itself is a no-op */
            if (exec) command(cmd, a1, a2);
            break;
        }
        default:
            if (exec) command(cmd, a1, a2);
            break;
        }
        break;
    }
    return 0;
}

void Track::command(uint32_t c, int32_t a1, int32_t a2) {
    SeqPlayer* p = player;
    if (c <= 0xFF) {
        switch (c) {
        case 0xE1: p->tempo = a1; break;
        case 0xB0: p->timebase = a1; break;
        case 0xB1: hold = (uint8_t)a1; break;
        case 0x81: if (a1 < 0x10000) prgNo = a1 & 0xFFFF; break;
        case 0xDD:
            switch (a1) {
            case 0: mute = false; break;
            case 1: for (Channel* ch = channels; ch;) { Channel* n = ch->nextTrack; ch->cb = nullptr; ch->stop(true); ch = n; } channels = nullptr; mute = true; break;
            case 2: releaseAll(-1); freeAll(); mute = true; break;
            case 3: mute = true; break;
            }
            break;
        case 0xC1: volume = a1; break;
        case 0xD5: volume2 = a1; break;
        case 0xC2: p->volume = a1; break;
        case 0xC3: transpose = a1; break;
        case 0xC4: pitchBend = a1; break;
        case 0xC5: bendRange = a1; break;
        case 0xC0: pan = a1 - 64; break;
        case 0xDC: initPan = a1 - 64; break;
        case 0xD7: surroundPan = a1; break;
        case 0xC6: priority = a1; break;
        case 0xC7: noteWait = a1 != 0; break;
        case 0xCF: portaTime = a1; break;
        case 0xCA: lfo.depth = (uint8_t)a1 / 128.0f; break;
        case 0xCB: lfo.speed = (uint8_t)a1 * (100.0f / 256.0f); break;
        case 0xCC: lfoTarget = a1; break;
        case 0xCD: lfo.range = a1; break;
        case 0xE0: lfo.delay = a1 * 5; break;
        case 0xE3: sweepPitch = a1 / 32.0f; break;
        case 0xD0: attack = a1; break;
        case 0xD1: decay = a1; break;
        case 0xD2: sustain = a1; break;
        case 0xD3: release = a1; break;
        case 0xDF: damper = (uint8_t)a1 >= 64; break;
        case 0xC8: tie = a1 != 0; releaseAll(-1); freeAll(); break;
        case 0xC9: portaKey = a1 + transpose; portaFlag = true; break;
        case 0xCE: portaFlag = a1 != 0; break;
        case 0xD8: lpfFreq = a1; break;
        case 0xD9: fxSend[0] = a1; break;
        case 0xDA: fxSend[1] = a1; break;
        case 0xDE: fxSend[2] = a1; break;
        case 0xDB: mainSend = a1; break;
        case 0x88: {
            Track* nt = p->track(a1);
            if (!nt && a1 >= 0 && a1 < 16) {   /* not allocated: allocate it (host has enough tracks) */
                p->trackUsed[a1] = true;
                nt = &p->tracks[a1];
                nt->initParam();
            }
            if (nt && nt != this) {
                nt->close();
                nt->initParam();
                nt->base = base;
                nt->end = end;
                nt->cur = base + a2;
                nt->open = true;
            }
            break;
        }
        case 0x89: cur = base + a1; break;
        case 0x8A:
            if (depth >= 3) break;
            stack[depth++] = cur;
            cur = base + a1;
            break;
        case 0xFD:
            if (depth == 0) break;
            cur = stack[--depth];
            break;
        case 0xD4:
            if (depth >= 3) break;
            stack[depth] = cur;
            loopCount[depth] = (uint8_t)a1;
            depth++;
            break;
        case 0xFC: {
            if (depth == 0) break;
            uint8_t n = loopCount[depth - 1];
            if (n != 0 && --n == 0) depth--;
            else { loopCount[depth - 1] = n; cur = stack[depth - 1]; }
            break;
        }
        }
        return;
    }
    uint32_t ex = c & 0xFF;
    int16_t* v = nullptr;
    if ((ex & 0xF0) == 0x80 || (ex & 0xF0) == 0x90) {
        v = varPtr(a1);
        if (!v) return;
    }
    switch (ex) {
    case 0x80: *v = (int16_t)a2; break;
    case 0x81: *v += a2; break;
    case 0x82: *v -= a2; break;
    case 0x83: *v *= a2; break;
    case 0x84: if (a2) *v /= a2; break;
    case 0x85: if (a2 >= 0) *v <<= a2; else *v >>= -a2; break;
    case 0x86: {
        bool neg = a2 < 0;
        if (neg) a2 = (int16_t)-a2;
        int32_t r = calcRandom();
        r *= a2 + 1;
        r >>= 16;
        *v = (int16_t)(neg ? -r : r);
        break;
    }
    case 0x87: *v &= a2; break;
    case 0x88: *v |= a2; break;
    case 0x89: *v ^= a2; break;
    case 0x8A: *v = (int16_t)~(uint16_t)a2; break;
    case 0x8B: if (a2) *v %= a2; break;
    case 0x90: cmp = *v == a2; break;
    case 0x91: cmp = *v >= a2; break;
    case 0x92: cmp = *v > a2; break;
    case 0x93: cmp = *v <= a2; break;
    case 0x94: cmp = *v < a2; break;
    case 0x95: cmp = *v != a2; break;
    }
}

Channel* Track::noteOn(int k, int vel, int32_t len, bool tieOn) {
    SeqPlayer* p = player;
    Channel* ch = nullptr;
    if (tieOn) {
        ch = channels;   /* GetLastChannel: AddChannel pushes at the front, the newest is the head */
        if (ch) {
            ch->key = k;
            float iv = vel / 127.0f;
            ch->initVolume = iv * iv;
        }
    }
    if (!ch) {
        if (!p->bank) return nullptr;
        const uint8_t* ip = p->bank->instParam(prgNo, k, vel);
        if (!ip) return nullptr;
        const WaveData* w = p->bank->wave((int32_t)be32(ip));
        if (!w) return nullptr;
        int prio = clampv(p->chPriority + priority, 0, 127);
        ch = allocChannel(prio, channelCb, this);
        if (!ch) return nullptr;
        ch->key = k;
        ch->originalKey = ip[0xC];
        float iv = vel / 127.0f;
        ch->initVolume = iv * iv * (ip[0xD] / 127.0f);
        ch->tune = bef32(ip + 0x10);
        ch->env.setAttack(ip[4]);
        ch->env.setHold(ip[8]);
        ch->env.setDecay(ip[5]);
        ch->env.setSustain(ip[6]);
        ch->env.setRelease(ip[7]);
        ch->initPan = (ip[0xE] - 64) / 63.0f + initPan / 63.0f;
        ch->keyGroup = ip[0xB];
        ch->ignoreNoteOff = ip[0xA] == 1;
        ch->start(*w, tieOn ? -1 : len, 0);
        if (ch->keyGroup > 0) {
            for (Channel* c = channels; c; c = c->nextTrack)
                if (c->keyGroup == ch->keyGroup) c->release();
        }
        ch->nextTrack = channels;
        channels = ch;
    }
    if (attack <= 127) ch->env.setAttack(attack);
    if (decay <= 127) ch->env.setDecay(decay);
    if (sustain <= 127) ch->env.setSustain(sustain);
    if (release <= 127) ch->env.setRelease(release);
    if (hold <= 127) ch->env.setHold(hold);
    float sweep = sweepPitch;
    if (portaFlag) sweep += portaKey - k;
    if (portaTime == 0) {
        ch->sweepPitch = sweep; ch->sweepLength = len; ch->autoSweep = false; ch->sweepCounter = 0;
    } else {
        int t = portaTime;
        t *= t;
        t = (int)(t * (sweep >= 0.0f ? sweep : -sweep));
        t = (int)((uint32_t)t >> 5);
        t = (int)((uint32_t)t << 2) + t;
        ch->sweepPitch = sweep; ch->sweepLength = t; ch->autoSweep = true; ch->sweepCounter = 0;
    }
    portaKey = k;
    ch->releasePriorityFix = p->releasePriorityFix;
    return ch;
}

/* ---- wave sound player (snd_WsdPlayer.cpp) */
struct WsdPlayer : Player {
    Channel* ch = nullptr;
    bool playing = false;
    const WaveData* wave = nullptr;
    std::unique_ptr<WaveData> waveOwned;
    float infoPitch = 1.0f;
    int infoPan = 64, infoMainSend = 127, infoFx[3] = {0, 0, 0};
    int attack = 127, hold = 0, decay = 127, sustain = 127, release = 127;
    int chPriority = 0;
    bool releasePriorityFix = false;

    static void cb(Channel*, bool, void* arg) { ((WsdPlayer*)arg)->ch = nullptr; }
    bool setup(const uint8_t* rwsd, const uint8_t* pool, int index) {
        if (memcmp(rwsd, "RWSD", 4) != 0) return false;
        const uint8_t* d = rwsd + be32(rwsd + 0x10) + 8;
        if (index < 0 || index >= (int)be32(d)) return false;
        const uint8_t* wsd = d + be32(d + 4 + 8 * index + 4);
        const uint8_t* inf = d + be32(wsd + 4);
        infoPitch = bef32(inf);
        infoPan = inf[4];
        infoMainSend = inf[9];
        for (int i = 0; i < 3; i++) infoFx[i] = inf[6 + i];
        const uint8_t* nt = d + be32(wsd + 16 + 4);
        if (be32(nt) == 0) return false;
        const uint8_t* note = d + be32(nt + 4 + 4);
        int waveIdx = (int32_t)be32(note);
        attack = note[4]; decay = note[5]; sustain = note[6]; release = note[7]; hold = note[8];
        uint32_t wOff = be32(rwsd + 0x18);
        if (!wOff) return false;
        const uint8_t* wb = rwsd + wOff;
        if (waveIdx < 0 || waveIdx >= (int)be32(wb + 8)) return false;
        const uint8_t* wi = wb + be32(wb + 12 + 4 * waveIdx);
        waveOwned = std::make_unique<WaveData>();
        if (!readWaveInfo(wi, pool, waveOwned.get())) return false;
        wave = waveOwned.get();
        return true;
    }
    void stop() override {
        /* FinishPlayer: the channel is released and plays its release on its own */
        if (ch) { ch->cb = nullptr; ch->release(); ch = nullptr; }
        active = false;
    }
    void pauseFlag(bool on) override { paused = on; if (ch) ch->pause = on; }
    void tick() override {
        if (!active || !started) return;
        if (!paused) {
            if (playing && !ch) { active = false; return; }
            if (!playing) {
                ch = allocChannel(clampv(chPriority + 64, 0, 127), cb, this);
                if (!ch) { active = false; return; }
                ch->env.setAttack(attack);
                ch->env.setHold(hold);
                ch->env.setDecay(decay);
                ch->env.setSustain(sustain);
                ch->env.setRelease(release);
                ch->releasePriorityFix = releasePriorityFix;
                ch->start(*wave, -1, 0);
                playing = true;
            }
        }
        if (!ch) return;
        float pan = infoPan <= 1 ? (infoPan - 63) / 63.0f : (infoPan - 64) / 63.0f;
        ch->userVolume = prm.volume;
        ch->userPitchRatio = prm.pitch * infoPitch;
        ch->userPan = pan + prm.pan;
        ch->sinCosPan = prm.sinCosPan;
        ch->mainOut = prm.mainOut;
        ch->mainSend = (infoMainSend / 127.0f) - 1.0f + prm.mainSend;
        ch->userLpf = prm.lpf;
        for (int i = 0; i < 3; i++) ch->fxSend[i] = infoFx[i] / 127.0f + prm.fxSend[i];
    }
};

/* ---- stream player (snd_StrmPlayer.cpp; whole file mapped, no DVD buffering) */
struct StrmPlayer : Player {
    std::unique_ptr<Strm> s;
    Voice v[2];
    bool startedVoices = false;
    uint32_t startOffset = 0;
    void stop() override { for (auto& x : v) x.active = false; active = false; }
    void tick() override {
        if (!active || !started) return;
        if (!startedVoices) {
            for (int c = 0; c < s->info.channels; c++) v[c].startStrm(s.get(), c, startOffset);
            startedVoices = true;
        }
        float vol = prm.volume * (s->trackVolume / 127.0f);
        float pan = prm.pan + (s->trackPan <= 1 ? (s->trackPan - 63) / 63.0f : (s->trackPan - 64) / 63.0f);
        bool any = false;
        for (int c = 0; c < s->info.channels; c++) {
            v[c].paused = paused;
            v[c].pitch = prm.pitch;
            setGains(v[c], s->info.channels, c, vol, pan, prm.mainOut, prm.mainSend, prm.fxSend, 1.0f + prm.lpf, prm.sinCosPan);
            if (v[c].active) any = true;
        }
        if (!any) active = false;
    }
    void mix(float* out, float* const* aux) override {
        for (int c = 0; c < 2; c++) v[c].mix(out, aux, kFrame);
    }
};

}  // namespace

/* ------------------------------------------------------------------ sounds (snd_BasicSound.cpp) */
struct Move {   /* MoveValue<f32, int> */
    float cur = 1, target = 1;
    int frames = 0;
    void set(float t, int f) { if (f <= 0) { cur = target = t; frames = 0; } else { target = t; frames = f; } }
    void update() { if (frames > 0) { cur += (target - cur) / frames; frames--; if (!frames) cur = target; } }
    bool finished() const { return frames == 0; }
};

struct Sound {
    uint32_t id = 0;
    const SoundInfo* info = nullptr;
    std::unique_ptr<Player> player;
    void* user = nullptr;
    void* actor = nullptr;
    bool actorLost = false;            /* the actor is gone: its last position counts */
    std::array<float, 3> lastPos{};
    bool startFlag = false, started = false, dead = false;
    bool fadeOut = false, pauseFlag = false, pauseFade = false;
    Move ext, fade, pauseVol;
    float initVolume = 1, extPan = 0, extPitch = 1, extSurround = 0, lpf = 0, mainSend = 0, fxSend[3] = {0, 0, 0};
    float actorVol = 1, actorPan = 0;
    float amb[5] = {1, 1, 0, 0, 0};   /* ambient param written by the game: volume, pitch, pan, fxSend, lpf */
    int priority = 64;
    uint64_t serial = 0;
};

namespace {
std::mutex& gLock = *new std::mutex;
Archive& gArchive = *new Archive;
bool gReady = false;
auto& gSounds = *new std::vector<std::unique_ptr<Sound>>;
uint64_t gSerial = 0;
float gPlayerVolume[8] = {1, 1, 1, 1, 1, 1, 1, 1};
/* 3D listener */
float gListener[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
float gInterior = 1.0f, gMaxVolDist = 1.0f, gUnitDist = 1.0f;
auto& gActors = *new std::unordered_map<void*, std::array<float, 3>>;
bool gHasListener = false;

void shutdown(Sound* s) {
    if (s->player) s->player->stop();
    s->dead = true;
}

int countPlayer(uint32_t pid) {
    int n = 0;
    for (auto& s : gSounds) if (!s->dead && s->info->playerId == pid) n++;
    return n;
}

void calc3d(Sound* s) {
    s->actorVol = 1.0f;
    s->actorPan = 0.0f;
    if (!s->actor || !gHasListener) return;
    auto it = s->actorLost ? gActors.end() : gActors.find(s->actor);
    if (!s->actorLost && it == gActors.end()) return;
    const float* m = gListener;
    const auto& p = s->actorLost ? s->lastPos : it->second;
    float x = m[0] * p[0] + m[1] * p[1] + m[2] * p[2] + m[3];
    float y = m[4] * p[0] + m[5] * p[1] + m[6] * p[2] + m[7];
    float z = m[8] * p[0] + m[9] * p[1] + m[10] * p[2] + m[11];
    float dist = sqrtf(x * x + y * y + z * z);
    const SoundInfo* in = s->info;
    if (in->has3d && !(in->s3dFlags & 1)) {
        float ratio = in->decayRatio / 256.0f;
        float vol = 1.0f;
        if (dist > gMaxVolDist && gUnitDist > 0.0f) {
            float units = (dist - gMaxVolDist) / gUnitDist;
            if (in->decayCurve == 1) vol = powf(ratio, units);
            else vol = std::max(0.0f, 1.0f - units * ratio);
        }
        s->actorVol = vol;
    }
    if (in->has3d && !(in->s3dFlags & 2) && dist > 0.0f) {
        /* CalcPanStereo: angle in the XZ plane, speakers at +-45 degrees, pan range 0.9 */
        float dxz = sqrtf(x * x + z * z);
        float ax = x, az = z;
        if (dxz > gInterior && dxz > 0.0f) { ax *= gInterior / dxz; az *= gInterior / dxz; }
        float r = sqrtf(ax * ax + az * az);
        float px = x * r / dist, pz = z * r / dist;
        float angle = atan2f(px, -pz);
        float dn = sqrtf(px * px + pz * pz) / gInterior;
        const float sa = (float)M_PI / 4;
        auto lin = [](float a, float d0, float c0, float df, float cf) {
            if (d0 == c0) return (df + cf) / 2;
            float b = d0 - c0;
            return a * (cf - df) / b + (d0 * df - c0 * cf) / b;
        };
        float f;
        if (angle < -(float)M_PI + sa) f = lin(angle, -(float)M_PI, -(float)M_PI + sa, -1.0f, 0.0f);
        else if (angle < -sa) f = -1.0f;
        else if (angle < sa) f = lin(angle, -sa, sa, 1.0f, -1.0f);
        else if (angle < (float)M_PI - sa) f = 1.0f;
        else f = lin(angle, (float)M_PI - sa, (float)M_PI, 0.0f, 1.0f);
        s->actorPan = f * 0.9f * dn;
    }
}

void updateParams(Sound* s) {
    if (!s->player) return;
    PlayerParams& p = s->player->prm;
    uint32_t pid = s->info->playerId;
    float pv = pid < 8 ? gPlayerVolume[pid] : 1.0f;
    p.volume = s->initVolume * pv * s->ext.cur * s->fade.cur * s->pauseVol.cur * s->amb[0] * s->actorVol;
    p.pan = s->extPan + s->amb[2] + s->actorPan;
    p.sinCosPan = s->actor != nullptr;
    p.surroundPan = s->extSurround;
    p.pitch = s->extPitch * s->amb[1];
    p.lpf = s->lpf + s->amb[4];
    p.mainSend = s->mainSend;
    for (int i = 0; i < 3; i++) p.fxSend[i] = s->fxSend[i];
    p.fxSend[0] += s->amb[3];
}
}  // namespace

std::mutex& lock() { return gLock; }
Archive* archive() { return gReady ? &gArchive : nullptr; }

bool init(const char* brsarDiscPath) {
    gTrace = getenv("FE10_TRACE_SND") != nullptr;
    if (gReady) return true;
    if (!gArchive.open(brsarDiscPath)) return false;
    gReady = true;
    return true;
}

Sound* prepare(uint32_t id, const float* actorPos, void* actor) {
    if (!gReady || id >= gArchive.sounds.size()) return nullptr;
    const SoundInfo* in = &gArchive.sounds[id];
    /* player limit: evict the lowest priority (then oldest) sound of the player */
    uint32_t pid = in->playerId;
    int maxS = pid < gArchive.players.size() ? gArchive.players[pid].maxSounds : 4;
    int prio = in->playerPriority;
    if (countPlayer(pid) >= maxS) {
        Sound* low = nullptr;
        for (auto& s : gSounds) {
            if (s->dead || s->info->playerId != pid) continue;
            if (!low || s->priority < low->priority || (s->priority == low->priority && s->serial < low->serial)) low = s.get();
        }
        if (!low || low->priority > prio) {
            TRACE("prepare %s: player %u full\n", in->name.c_str(), pid);
            return nullptr;
        }
        shutdown(low);
    }
    auto s = std::make_unique<Sound>();
    s->id = id;
    s->info = in;
    s->priority = prio;
    s->initVolume = in->volume / 127.0f;
    s->serial = ++gSerial;
    s->actor = actor;
    if (actor && actorPos) gActors[actor] = {actorPos[0], actorPos[1], actorPos[2]};
    const uint8_t *d = nullptr, *w = nullptr;
    switch (in->type) {
    case kSeq: {
        if (!gArchive.file(in->fileId, &d, &w) || memcmp(d, "RSEQ", 4) != 0) return nullptr;
        uint32_t dOff = be32(d + 0x10), dSize = be32(d + 0x14);
        const uint8_t* blk = d + dOff;
        const uint8_t* base = blk + be32(blk + 8);
        auto p = std::make_unique<SeqPlayer>();
        if (!p->setup(base, blk + dSize, in->seqOffset, in->allocTrack, bankFor(gArchive, in->bankId),
                      in->channelPriority, in->releasePriorityFix))
            return nullptr;
        s->player = std::move(p);
        break;
    }
    case kWave: {
        if (!gArchive.file(in->fileId, &d, &w)) return nullptr;
        auto p = std::make_unique<WsdPlayer>();
        if (!p->setup(d, w, in->waveIndex)) return nullptr;
        p->chPriority = in->channelPriority;
        p->releasePriorityFix = in->releasePriorityFix;
        s->player = std::move(p);
        break;
    }
    case kStrm: {
        if (in->fileId >= gArchive.files.size()) return nullptr;
        const std::string& ext = gArchive.files[in->fileId].extPath;
        auto p = std::make_unique<StrmPlayer>();
        p->s = std::make_unique<Strm>();
        if (ext.empty() || !p->s->open(gArchive.dir + ext)) {
            TRACE("prepare %s: stream %s missing\n", in->name.c_str(), ext.c_str());
            return nullptr;
        }
        p->startOffset = in->strmStart;
        s->player = std::move(p);
        break;
    }
    default:
        return nullptr;
    }
    TRACE("prepare %u %s (type %d, player %u)\n", id, in->name.c_str(), in->type, pid);
    calc3d(s.get());
    updateParams(s.get());
    Sound* r = s.get();
    gSounds.push_back(std::move(s));
    return r;
}

void start(Sound* s) { if (s && !s->dead) s->startFlag = true; }

void stop(Sound* s, int frames) {
    if (!s || s->dead) return;
    /* as BasicSound::Stop (0x802A1E48): a paused sound ends at once (its fade would never run and it kept its
       place in the player: after four of them the paused map music was thrown out), a fading one is the
       first to make room */
    if (frames <= 0 || !s->started || (s->player && s->player->paused)) { shutdown(s); return; }
    s->pauseFlag = s->pauseFade = false;
    s->priority = 0;
    s->fade.set(0.0f, frames);
    s->fadeOut = true;
}

void pause(Sound* s, bool on, int frames) {
    if (!s || s->dead) return;
    if (on) {
        s->pauseFlag = true;
        s->pauseVol.set(0.0f, frames);
        s->pauseFade = true;
        if (frames <= 0 && s->player) s->player->pauseFlag(true);
    } else {
        s->pauseFlag = false;
        if (s->player) s->player->pauseFlag(false);
        s->pauseVol.set(1.0f, frames);
        s->pauseFade = frames > 0;
    }
}

void fadeIn(Sound* s, int frames) {
    if (!s || s->dead || s->fadeOut) return;
    if (!s->started) s->fade.set(0.0f, 0);
    s->fade.set(1.0f, frames);
}

bool isPaused(Sound* s) { return s && !s->dead && s->pauseFlag; }
void setVolume(Sound* s, float v, int frames) { if (s) s->ext.set(std::clamp(v, 0.0f, 1.0f), frames); }   /* limits: 0x802A2F5C */
void setPitch(Sound* s, float v) { if (s) s->extPitch = v; }
void setPan(Sound* s, float v) { if (s) s->extPan = v; }
void setSurroundPan(Sound* s, float v) { if (s) s->extSurround = v; }
void setLpf(Sound* s, float v) { if (s) s->lpf = v; }
void setMainSend(Sound* s, float v) { if (s) s->mainSend = v; }
void setFxSend(Sound* s, int bus, float v) { if (s && bus >= 0 && bus < 3) s->fxSend[bus] = v; }
void setTempoRatio(Sound* s, float v) {
    if (s && s->info->type == kSeq && s->player) static_cast<SeqPlayer*>(s->player.get())->tempoRatio = v;
}
void setChannelPriority(Sound* s, int v) {
    if (s && s->info->type == kWave && s->player) static_cast<WsdPlayer*>(s->player.get())->chPriority = v;
}
bool readVariable(Sound* s, int idx, int16_t* out) {
    if (!s || s->info->type != kSeq || !s->player || idx < 0 || idx >= 16) return false;
    *out = static_cast<SeqPlayer*>(s->player.get())->localVar[idx];
    return true;
}
bool writeVariable(Sound* s, int idx, int16_t v) {
    if (!s || s->info->type != kSeq || !s->player || idx < 0 || idx >= 16) return false;
    static_cast<SeqPlayer*>(s->player.get())->localVar[idx] = v;
    return true;
}
bool readGlobalVariable(int idx, int16_t* out) {
    if (idx < 0 || idx >= 16) return false;
    if (!gGlobalVarInit) { for (auto& v : gGlobalVar) v = -1; gGlobalVarInit = true; }
    *out = gGlobalVar[idx];
    return true;
}
bool writeGlobalVariable(int idx, int16_t v) {
    if (idx < 0 || idx >= 16) return false;
    if (!gGlobalVarInit) { for (auto& x : gGlobalVar) x = -1; gGlobalVarInit = true; }
    gGlobalVar[idx] = v;
    return true;
}
int typeOf(Sound* s) { return s ? s->info->type : 0; }
void setPlayerVolume(int pid, float v) { if (pid >= 0 && pid < 8) gPlayerVolume[pid] = v; }
void setListener(const float m[12]) { memcpy(gListener, m, sizeof gListener); gHasListener = true; }
void setListenerParams(float interior, float maxVol, float unit) {
    if (interior > 0) gInterior = interior;
    if (maxVol >= 0) gMaxVolDist = maxVol;
    if (unit > 0) gUnitDist = unit;
}
void setActorPos(void* actor, const float p[3]) { gActors[actor] = {p[0], p[1], p[2]}; }
void actorGone(void* actor) {
    /* the original keeps the last position for sounds still running (0x802ABA74), else they jump to full
       volume and the centre while they fade out */
    auto it = gActors.find(actor);
    if (it == gActors.end()) return;
    for (auto& s : gSounds)
        if (!s->dead && s->actor == actor && !s->actorLost) { s->lastPos = it->second; s->actorLost = true; }
    gActors.erase(it);
}
void* userData(Sound* s) { return s ? s->user : nullptr; }
void setUserData(Sound* s, void* u) { if (s) s->user = u; }

void setAmbient(Sound* s, float vol, float pitch, float pan, float fx, float lpf) {
    if (!s) return;
    s->amb[3] = (fx > -4.0f && fx < 4.0f) ? fx : 0.0f;
    s->amb[4] = (lpf > -4.0f && lpf < 4.0f) ? lpf : 0.0f;
    s->amb[0] = (vol >= 0.0f && vol < 16.0f) ? vol : 1.0f;
    s->amb[1] = (pitch > 0.0f && pitch < 16.0f) ? pitch : 1.0f;
    s->amb[2] = (pan > -4.0f && pan < 4.0f) ? pan : 0.0f;
}
void forEach(void (*fn)(Sound*, void*), void* ctx) {
    for (auto& s : gSounds) if (!s->dead) fn(s.get(), ctx);
}

void update(void (*finished)(Sound*, void*), void* ctx) {
    for (auto& up : gSounds) {
        Sound* s = up.get();
        if (s->dead) continue;
        Player* pl = s->player.get();
        if (!s->started) {
            if (!s->startFlag) continue;
        }
        if (s->started && !pl->active) { shutdown(s); continue; }
        if (pl->paused && s->pauseFlag && !s->pauseFade) continue;
        if (s->pauseFade) s->pauseVol.update();
        else s->ext.update();
        s->fade.update();
        calc3d(s);
        updateParams(s);
        if (s->fadeOut && s->fade.finished()) { s->fadeOut = false; shutdown(s); continue; }
        if (s->pauseFade && s->pauseVol.finished()) {
            s->pauseFade = false;
            if (s->pauseFlag) pl->pauseFlag(true);
        }
        if (!s->started) {
            pl->start();
            s->started = true;
            s->startFlag = false;
        }
    }
    {   /* FE10_TRACE_BGM: the streams that can be heard (started, not paused, volume > 0) */
        static const bool tr = getenv("FE10_TRACE_BGM") != nullptr;
        static std::string last;
        static unsigned frame;
        frame++;
        if (tr) {
            std::string now;
            for (auto& up : gSounds) {
                Sound* s = up.get();
                if (s->dead || !s->started || !s->player || s->info->type != kStrm) continue;
                if (s->player->paused) continue;
                float v = s->player->prm.volume;
                if (v < 0.05f) continue;
                char b[160];
                snprintf(b, sizeof b, "%s(%.1f) ", s->info->name.c_str(), v);
                now += b;
            }
            if (now != last) fprintf(stderr, "fe10-bgm: u%u audible: %s\n", frame, now.empty() ? "-" : now.c_str());
            last.swap(now);
        }
    }
    /* report and free ended sounds */
    for (size_t i = 0; i < gSounds.size();) {
        if (gSounds[i]->dead) {
            if (finished) finished(gSounds[i].get(), ctx);
            gSounds.erase(gSounds.begin() + i);
        } else {
            i++;
        }
    }
}

void stopAll() {
    for (auto& s : gSounds) if (!s->dead) shutdown(s.get());
}

namespace {
float gAux[3][kFrame * 2];
Reverb& gReverb = *new Reverb;
Chorus& gChorus = *new Chorus;
int gBusFx[3] = {0, 0, 0};   /* 0 none, 1 reverb, 2 chorus */
}  // namespace

void setReverb(const void* p) { ReverbParam r; memcpy(&r, p, sizeof r); gReverb.set(r); }
void setChorus(const void* p) { ChorusParam c; memcpy(&c, p, sizeof c); gChorus.set(c); }
void setMono(bool on) { gMono = on; }
void setBusEffect(int bus, int kind) { if (bus >= 0 && bus < 3) gBusFx[bus] = kind; }

void mixFrame(float* out) {
    memset(out, 0, sizeof(float) * kFrame * 2);
    memset(gAux, 0, sizeof gAux);
    if (!gReady) return;
    float* const aux[3] = {gAux[0], gAux[1], gAux[2]};
    for (auto& s : gSounds)
        if (!s->dead && s->player) s->player->tick();
    for (auto& c : gChannels)
        if (c.used && c.active) c.update(true);
    for (auto& c : gChannels)
        if (c.used && c.active)
            for (int v = 0; v < c.nch; v++) c.voice[v].mix(out, aux, kFrame);
    for (auto& s : gSounds)
        if (!s->dead && s->player) s->player->mix(out, aux);
    /* aux effects; their output returns into the main mix (a bus without an effect is silent) */
    for (int b = 0; b < 3; b++) {
        if (gBusFx[b] == 1) gReverb.process(gAux[b], kFrame);
        else if (gBusFx[b] == 2) gChorus.process(gAux[b], kFrame);
        else continue;
        for (int i = 0; i < kFrame * 2; i++) out[i] += gAux[b][i];
    }
}

}  // namespace snd
