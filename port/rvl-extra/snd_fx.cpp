/* Host sound engine: the two aux effects FE10 uses, in float.
   Reverb = AXFXReverbHiExp (lib/wiiplay/src/revolution/AXFX/AXFXReverbHiExp.c): pre-delay,
   three combs, two allpasses, damping low-pass, a last allpass per channel, crosstalk.
   Chorus = AXFXChorusExp (lib/wii-ipl/libs/RVL_SDK/src/axfx/AXFXChorusExp.c): 3200-sample
   delay line read at a sine-modulated distance; linear instead of 4-tap interpolation.
   Both run on 96-sample frames of the aux bus (stereo; the Wii's surround channel of the bus
   is always silent in stereo output) and replace the bus contents with their output, which
   the mixer then adds to the main mix (AX aux return). */
#include "snd_fx.h"

#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <cstring>

namespace snd {

static const uint32_t kFilterSize[7][8] = {{1789, 1999, 2333, 433, 149, 47, 73, 67},
                                           {149, 293, 449, 251, 103, 47, 73, 67},
                                           {947, 1361, 1531, 433, 137, 47, 73, 67},
                                           {1279, 1531, 1973, 509, 149, 47, 73, 67},
                                           {1531, 1847, 2297, 563, 179, 47, 73, 67},
                                           {1823, 2357, 2693, 571, 137, 47, 73, 67},
                                           {1823, 2357, 2693, 571, 179, 47, 73, 67}};

static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

void Reverb::set(const ReverbParam& in) {
    ReverbParam p = in;
    p.preDelayTimeMax = std::max(p.preDelayTimeMax, 0.0f);
    p.preDelayTime = clampf(p.preDelayTime, 0.0f, p.preDelayTimeMax);
    p.fusedTime = std::max(p.fusedTime, 0.0f);
    p.coloration = clampf(p.coloration, 0.0f, 1.0f);
    p.damping = clampf(p.damping, 0.0f, 1.0f);
    p.crossTalk = clampf(p.crossTalk, 0.0f, 1.0f);
    p.fusedGain = clampf(p.fusedGain, 0.0f, 1.0f);
    p.outGain = clampf(p.outGain, 0.0f, 1.0f);
    if (p.fusedMode >= 6) p.fusedMode = 0;
    prm = p;
    preLen = (uint32_t)(p.preDelayTime * 32000.0f);
    for (int c = 0; c < 2; c++) {
        pre[c].assign(preLen ? preLen : 1, 0.0f);
        for (int i = 0; i < 3; i++) {
            combLen[i] = kFilterSize[p.fusedMode][i];
            comb[c][i].assign(combLen[i], 0.0f);
        }
        for (int i = 0; i < 2; i++) {
            apLen[i] = kFilterSize[p.fusedMode][3 + i];
            ap[c][i].assign(apLen[i], 0.0f);
        }
        lastApLen[c] = kFilterSize[p.fusedMode][5 + c];
        lastAp[c].assign(lastApLen[c], 0.0f);
        lastLpf[c] = 0.0f;
        lastApPos[c] = 0;
    }
    for (int i = 0; i < 3; i++) {
        combPos[i] = 0;
        combCoef[i] = p.fusedTime > 0.0f ? powf(10.0f, -3.0f * combLen[i] / (p.fusedTime * 32000.0f)) : 0.0f;
    }
    apPos[0] = apPos[1] = 0;
    prePos = 0;
    apCoef = p.coloration;
    lpfCoef = 1.0f - p.damping;
    if (lpfCoef > 0.95f) lpfCoef = 0.95f;
    ready = true;
}

void Reverb::process(float* buf, int n) {
    if (!ready) return;
    const float l1 = 1.0f - lpfCoef, l2 = lpfCoef;
    const float fusedGain = prm.fusedGain * 0.6f, xt = prm.crossTalk * 0.5f;
    for (int s = 0; s < n; s++) {
        float fused[2];
        for (int c = 0; c < 2; c++) {
            float in = buf[2 * s + c];
            float pd = in;
            if (preLen) {
                pd = pre[c][prePos];
                pre[c][prePos] = in;
            }
            float f = 0.0f;
            for (int i = 0; i < 3; i++) {
                float o = comb[c][i][combPos[i]];
                comb[c][i][combPos[i]] = pd + o * combCoef[i];
                f += o;
            }
            for (int i = 0; i < 2; i++) {
                float o = ap[c][i][apPos[i]];
                float a = f + o * apCoef;
                ap[c][i][apPos[i]] = a;
                f = o - a * apCoef;
            }
            float lp = l1 * f + l2 * lastLpf[c];
            lastLpf[c] = lp;
            float o = lastAp[c][lastApPos[c]];
            float a = lp + o * apCoef;
            lastAp[c][lastApPos[c]] = a;
            fused[c] = (o - a * apCoef) * fusedGain;   /* early reflections: earlyGain 0 in FE10 */
            if (++lastApPos[c] >= lastApLen[c]) lastApPos[c] = 0;
        }
        buf[2 * s] = (fused[0] + fused[1] * xt) * prm.outGain;
        buf[2 * s + 1] = (fused[1] + fused[0] * xt) * prm.outGain;
        if (preLen && ++prePos >= preLen) prePos = 0;
        for (int i = 0; i < 3; i++) if (++combPos[i] >= combLen[i]) combPos[i] = 0;
        for (int i = 0; i < 2; i++) if (++apPos[i] >= apLen[i]) apPos[i] = 0;
    }
}

void Chorus::set(const ChorusParam& in) {
    prm = in;
    prm.delayTime = clampf(prm.delayTime, 0.1f, 50.0f);
    prm.depth = clampf(prm.depth, 0.0f, 1.0f);
    prm.rate = clampf(prm.rate, 0.1f, 2.0f);
    prm.feedback = clampf(prm.feedback, 0.0f, 0.99f);
    prm.outGain = clampf(prm.outGain, 0.0f, 1.0f);
    for (auto& l : line) l.assign(kSize, 0.0f);
    inPos = 0;
    phase = 0.0;
    delay = 32.0f * prm.delayTime;
    depth = delay * prm.depth;
    if (depth >= delay) depth = std::max(0.0f, depth - 1.0f);
    ready = true;
}

void Chorus::process(float* buf, int n) {
    if (!ready) return;
    const double step = prm.rate / 32000.0;
    for (int s = 0; s < n; s++) {
        float d = delay + depth * (float)sin(2.0 * M_PI * phase);   /* LFO: sine at `rate` Hz */
        phase += step;
        if (phase >= 1.0) phase -= 1.0;
        float rp = (float)inPos - d;
        while (rp < 0.0f) rp += kSize;
        int i0 = (int)rp;
        float fr = rp - i0;
        int i1 = (i0 + 1) % kSize;
        for (int c = 0; c < 2; c++) {
            float o = line[c][i0] + (line[c][i1] - line[c][i0]) * fr;
            line[c][inPos] = buf[2 * s + c] + o * prm.feedback;
            buf[2 * s + c] = o * prm.outGain;
        }
        if (++inPos >= kSize) inPos = 0;
    }
}

}  // namespace snd
