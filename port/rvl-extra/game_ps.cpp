/* P4: game functions that are paired-single assembly on the Wii (no compilable C source),
   written in plain C++ for the host. Each follows its draft in src/game (named per function);
   data layouts are the host's: .ga files converted to native order on load (fmt_gs.cpp). */
#include <math.h>
#include <cstdint>
#include "fe10/names.h"

extern "C" uintptr_t fe10_win;

namespace {
template <class T> T* W(uint32_t v) { return v ? (T*)(fe10_win + v) : nullptr; }

/* .ga header (graphics.md 5.1), native after fe10_ga_native: flags +0x0C, curves +0x24,
   frame lookup table +0x28, keys +0x2C (32-bit window addresses) */
struct GaHdr {
    uint8_t x0[0xC];
    uint32_t flags;
    uint8_t x10[0x1C - 0x10];
    int32_t ntr;          /* 0x1C: number of tracks */
    uint32_t trs;         /* 0x20: GaTrack array */
    uint32_t curves, lut, keys;
};
struct GaTrack { uint32_t node, flags, first, count; };
struct CurveA { uint16_t id; uint8_t shift, x3; uint16_t x4, n; uint32_t ofs; };   /* s16 / packed */
struct CurveC { int32_t id, n, ofs, ofs2; float def; };                           /* float */
struct KeyA { int16_t f, v; };
struct KeyC { int32_t f; float v, in, out; };

/* index of the last key with frame <= k (keys sorted, k inside the range) */
template <class F> int findKey(int n, int k, F frame) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + ((hi - lo) >> 1);
        int kv = frame(mid);
        if (kv < k) lo = mid + 1;
        else if (kv > k) hi = mid - 1;
        else return mid;
    }
    return hi;
}

float evalC(const CurveC* e, const GaHdr* o, float t) {
    if (e->n == 0) return e->def;
    const KeyC* kc = W<KeyC>(o->keys) + e->ofs2;
    int ix = W<int16_t>(o->lut)[e->ofs + (int)t];
    float f0, v;
    if (ix < 0) {
        f0 = 0.0f;
        v = e->def;
    } else {
        kc += ix;
        f0 = (float)kc->f;
        v = kc->v;
        kc++;
    }
    if (ix == e->n - 1) return v;
    float v1 = kc->v, f1 = (float)kc->f;
    if (e->id >= 0x1B && e->id <= 0x1E) {   /* quaternion channels: Hermite when the tangent is set */
        if (kc->out < 300000.0f) {
            float dt = f1 - f0, m0 = dt * kc->in, s = (t - f0) / dt;
            dt = dt * kc->out;
            float s2 = s * s, s3 = s * s2;
            float h01 = -2.0f * s3 + 3.0f * s2, h10 = s + (s3 - 2.0f * s2), h11 = s3 - s2;
            return v + h10 * m0 + h01 * (v1 - v) + h11 * dt;
        }
        return v;
    }
    return (v1 - v) * ((t - f0) / (f1 - f0)) + v;
}
/* GQR scale: a signed 6-bit number (shift 255 of a few cape curves = times 2) */
float scaleOf(int shift) {
    int s = shift & 0x3F;
    if (s & 0x20) s -= 0x40;
    return ldexpf(1.0f, -s);
}
int dec20(uint32_t v) { return (int)(v & 0x7FFFF) - (int)(v & 0x80000); }
} // namespace

extern "C" {
/* rA wip/fn_8000D228.cpp: sample the curves of one track at frame t (integer frame k) into the
   31-float transform record `out` (graphics.md 5.2). On the Wii, psq_l with GQR5 = (shift,
   s16) scales the s16 keys by 2^-shift. */
void gAnimTrackSample(float t, void* anim, void* track, uint32_t k, float* out) {
    const GaHdr* o = (const GaHdr*)anim;
    const GaTrack* tr = (const GaTrack*)track;
    if (o->flags & 0x10) {
        const CurveA* a = W<CurveA>(o->curves) + tr->first;
        for (uint32_t i = 0; i < tr->count; i++, a++) {
            const KeyA* keys = W<KeyA>(o->keys) + a->ofs;
            float scale = scaleOf(a->shift);
            int n = a->n;
            float v;
            if ((int)k >= keys[n - 1].f) {
                v = keys[n - 1].v * scale;
            } else if ((int)k < keys[0].f) {
                v = keys[0].v * scale;
            } else {
                int s = findKey(n, (int)k, [&](int j) { return (int)(uint16_t)keys[j].f; });
                const KeyA* p = &keys[s];
                float v0 = p[0].v * scale, v1 = p[1].v * scale, f0 = p[0].f, f1 = p[1].f;
                v = v0 + (v1 - v0) * (t - f0) / (f1 - f0);
            }
            out[a->id] = v;
        }
    } else if (o->flags & 0x20) {
        const CurveA* b = W<CurveA>(o->curves) + tr->first;
        for (uint32_t i = 0; i < tr->count; i++, b++) {
            const uint32_t* keys = W<uint32_t>(o->keys) + b->ofs;
            int n = b->n;
            float v;
            if (k >= keys[n - 1] >> 20) {
                v = (float)dec20(keys[n - 1]);
            } else if (k < keys[0] >> 20) {
                v = (float)dec20(keys[0]);
            } else {
                int s = findKey(n, (int)k, [&](int j) { return (int)(keys[j] >> 20); });
                uint32_t a0 = keys[s], a1 = keys[s + 1];
                float v0 = (float)dec20(a0), v1 = (float)dec20(a1), f0 = (float)(a0 >> 20), f1 = (float)(a1 >> 20);
                v = v0 + (v1 - v0) * (t - f0) / (f1 - f0);
            }
            out[b->id] = v * scaleOf(b->shift);
        }
    } else {
        const CurveC* e = W<CurveC>(o->curves) + tr->first;
        for (uint32_t i = 0; i < tr->count; i++, e++) out[e->id] = evalC(e, o, t);
    }
}
}

/* rA wip/fn_8000DD0C.cpp: pose of one model node at frame t (effects, rE animEventPointLightSpawn): the node's
   rest transform, then the curves of the track that drives it (same sampling as gAnimTrackSample).
   Node (model data, native): flags +0x0C, rest transform NXf +0x40 (31 floats + 0x30), id = top
   12 bits of the word at +0xEC (MWCC bit-field). */
extern "C" {
void* gActorOwnerClip(void* a);
float gAnimGetTime(void* a);
void* gAnimNodePoseSample(float t, void* a, void* node, float* x) {
    const GaHdr* o = (const GaHdr*)gActorOwnerClip(a);
    if (!o) return nullptr;
    if (t < 0.0f) t = gAnimGetTime(a);
    const uint8_t* n = (const uint8_t*)node;
    const float* rest = (const float*)(n + 0x40);
    uint32_t nflags = *(const uint32_t*)(n + 0xC);
    uint32_t id = *(const uint32_t*)(n + 0xEC) >> 20;
    for (int i = 0; i < 0xAC / 4; i++) x[i] = 0.0f;
    x[0] = x[1] = x[2] = 1.0f;
    float tc = t < -32768.0f ? -32768.0f : t > 32767.0f ? 32767.0f : t;   /* psq_st s16 */
    int k = (int16_t)(int)tc;
    enum { SCALE = 0, ROT = 3, TRANS = 6, ROTOFS = 9, ROTPIV = 12, SCLPIV = 15, ROTPIV2 = 18, SCLPIV2 = 21, ROTPOST = 24, QUAT = 27 };
    auto cp = [&](int at, int cnt) { for (int i = 0; i < cnt; i++) x[at + i] = rest[at + i]; };
    auto rest3 = [&](uint32_t f) {
        if (f & 8) { cp(SCALE, 3); if (f & 0x100) { cp(SCLPIV, 3); if (f & 0x400) cp(SCLPIV2, 3); } }
        if (f & 0x20) cp(TRANS, 3);
        if (f & 0x10) {
            cp(ROT, 3);
            if (f & 0x40) cp(ROTOFS, 3);
            if (f & 0x800) cp(ROTPOST, 3);
            if (f & 0x80) { cp(ROTPIV, 3); if (f & 0x200) cp(ROTPIV2, 3); }
            return true;
        }
        return false;
    };
    rest3(nflags);
    const GaTrack* tr = W<GaTrack>(o->trs);
    for (int c = o->ntr; c > 0; c--, tr++) {
        if (tr->node == id) {
            if (rest3(tr->flags | nflags) && (o->flags & 2)) cp(QUAT, 4);
            gAnimTrackSample(t, (void*)o, (void*)tr, (uint32_t)k, x);
            return (void*)tr;
        }
    }
    return nullptr;
}
}

/* P4: the MTX44 part of the SDK matrix library (paired-single on the Wii, inert stubs before):
   projection matrices of the 3D map and battle cameras (rA gCameraRenderCommandsSort). Mtx44 = float[4][4]. */
extern "C" {
typedef float fe10_mtx44[4][4];
struct fe10_vec3f { float x, y, z; };

void fe10_PSMTX44Copy(const fe10_mtx44 src, fe10_mtx44 dst) {
    if (src == dst) return;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) dst[i][j] = src[i][j];
}

void fe10_PSMTX44Concat(const fe10_mtx44 a, const fe10_mtx44 b, fe10_mtx44 ab) {
    fe10_mtx44 t;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            t[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
    fe10_PSMTX44Copy(t, ab);
}

void fe10_PSMTX44MultVec(const fe10_mtx44 m, const fe10_vec3f* src, fe10_vec3f* dst) {
    float x = src->x, y = src->y, z = src->z;
    float w = m[3][0] * x + m[3][1] * y + m[3][2] * z + m[3][3];
    float iw = 1.0f / w;
    fe10_vec3f r;
    r.x = (m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3]) * iw;
    r.y = (m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3]) * iw;
    r.z = (m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3]) * iw;
    *dst = r;
}

/* Gauss-Jordan with partial pivoting, as C_MTX44Inverse: 0 when singular */
uint32_t fe10_C_MTX44Inverse(const fe10_mtx44 src, fe10_mtx44 inv) {
    float a[4][8];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) { a[i][j] = src[i][j]; a[i][j + 4] = i == j ? 1.0f : 0.0f; }
    for (int c = 0; c < 4; c++) {
        int p = c;
        for (int r = c + 1; r < 4; r++)
            if ((a[r][c] < 0 ? -a[r][c] : a[r][c]) > (a[p][c] < 0 ? -a[p][c] : a[p][c])) p = r;
        if (a[p][c] == 0.0f) return 0;
        if (p != c)
            for (int j = 0; j < 8; j++) { float t = a[c][j]; a[c][j] = a[p][j]; a[p][j] = t; }
        float iv = 1.0f / a[c][c];
        for (int j = 0; j < 8; j++) a[c][j] *= iv;
        for (int r = 0; r < 4; r++)
            if (r != c && a[r][c] != 0.0f) {
                float f = a[r][c];
                for (int j = 0; j < 8; j++) a[r][j] -= f * a[c][j];
            }
    }
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) inv[i][j] = a[i][j + 4];
    return 1;
}
}

/* Debugging (FE10_TRACE_POSE=NODES[:EVERY[:MAX]]): after rA gAnimModelUpdate (per-actor node
   animation), print the local node matrices of actors whose model has NODES nodes, every
   EVERY-th such call (default 600), at most MAX dumps (default 4). Compare with
   tools/formats/gmodel.py (GNode.local_matrix of GAnim.sample). */
#include <cstdio>
#include <cstdlib>
extern "C" void fe10_pose_dump(void* actor, void* model, void* anim, float t, void* mtx) {
    static int nodes = -1, every = 600, maxN = 4, calls, dumps;
    if (nodes < 0) {
        const char* e = getenv("FE10_TRACE_POSE");
        nodes = 0;
        if (e) sscanf(e, "%d:%d:%d", &nodes, &every, &maxN);
    }
    if (!nodes || dumps >= maxN) return;
    int count = *(int32_t*)((uint8_t*)model + 8);
    if (count != nodes || calls++ % every) return;
    dumps++;
    const uint8_t* a = (const uint8_t*)anim;
    fprintf(stderr, "POSE actor %p anim %p t %.3f weight %.3f", actor, anim, t, *(float*)((uint8_t*)actor + 0x78));
    if (a) fprintf(stderr, " ga flags %#x frames %d..%d tracks %u", *(uint32_t*)(a + 0xC), *(int32_t*)(a + 0x14),
                   *(int32_t*)(a + 0x18), *(uint32_t*)(a + 0x1C));
    fprintf(stderr, "\n");
    const float* m = (const float*)mtx;
    for (int i = 0; i < count; i++, m += 12)
        fprintf(stderr, "POSE %d %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f\n", i, m[0], m[1], m[2], m[3],
                m[4], m[5], m[6], m[7], m[8], m[9], m[10], m[11]);
}
