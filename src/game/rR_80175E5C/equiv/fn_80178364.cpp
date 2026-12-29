#include "game/names.h"
/* trailRebuild (0x934): functionally equal at `regs` level (tools/check_regs.py, round 20; 42 words differ in
 * registers). New this round, written from the disassembly.
 * Caveats a port must undo or know:
 *   - InitCast is OSInitFastCast (GQR2..5); U8F/ToU8 are the SDK's __OSu8tof32/__OSf32tou8 (psq_l/psq_st through
 *     GQR2). On another CPU they are plain (f32)u8 and a saturating (u8)f32 conversion.
 *   - `tot` is unused: the original also computes count*sub and starts converting it to float without using it.
 *   - ToU8b and SetGrey exist only to place the stack slots (tmp 0xC, colour 0x10, its copy 0x14).
 *   - The grey {0x80,0x80,0x80} is the 3-byte constant at lbl_804CE470+0x28 (.sdata2), written here as a local
 *     initialiser; gActorTrailSetColour is declared as taking a pointer to the colour copy (really a by-value colour).
 *   - The arc length loops read verts[0] for the first midpoint, not verts[base]; that is what the original does.
 *   - Field names in Pt/Trail are guesses; Trail matches fn_8017794C.cpp (x4A is `nv` here).
 */
/* trailRebuild: weapon trail update: resamples the ring of recorded segments with a Catmull-Rom style spline into
 * the vertex list (count * sub points), smooths the newest points, then sets each point's alpha and texture
 * coordinate from its distance along the trail, and uploads the trail colour. Names guessed. */
#include "game/rR_80175E5C/types.h"
#pragma use_lmw_stmw off
struct C4 { u8 r, g, b, a; };
struct V3 { f32 x, y, z; };
struct Pt {
    V3 v[2];     /* 0x00: the two edge points */
    V3 mid;      /* 0x18 */
    u8 alpha;    /* 0x24 */
    u8 x25;
    s16 tc;      /* 0x26 */
};
struct Trail {
    u8 pad0[0x30];
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
    FE10_P32(void) arch;
    FE10_P32(void) tex;
    C4 c0;
    C4 c1;
    FE10_P32(Pt) segs;
    FE10_P32(Pt) verts;
#else
    void* arch;
    void* tex;
    C4 c0;
    C4 c1;
    Pt* segs;
    Pt* verts;
#endif
    u16 head;
    u16 nv;
    u16 count;
    u16 cap;
    u8 flags;
    u8 pad51;
    u8 sub;
    u8 x53;
    u8 x54;
    u8 fade;
    s16 speed;
};
extern "C" {
void splineTangentsBalance(V3*, V3*, V3*, V3*);
f32 splineCatmullRomFloat(f32, f32, f32, f32, f32);
f32 lerpFloat(f32, f32, f32, f32);
void fn_80313484(const V3*, const V3*, V3*);
f32 fn_80313508(const V3*);
void gActorTrailSetColour(void*, C4*);
void gActorTrailRecordPose(void*);
}
#if TARGET_PC   /* OSInitFastCast and the SDK's u8 <-> f32 casts through GQR2 (fe10/gekko.h) */
static inline void InitCast() { fe10_fastcast_init(); }
static inline f32 U8F(u8* p) { return fe10_psq_l(p, 2); }
static inline u8 ToU8(f32 f) { u8 r; fe10_psq_st(&r, f, 2); return r; }
#else
static inline void InitCast() {
    asm {
        li r3, 4
        oris r3, r3, 4
        mtspr GQR2, r3
        li r3, 5
        oris r3, r3, 5
        mtspr GQR3, r3
        li r3, 6
        oris r3, r3, 6
        mtspr GQR4, r3
        li r3, 7
        oris r3, r3, 7
        mtspr GQR5, r3
    }
}
static inline f32 U8F(register u8* p) { register f32 r; asm { psq_l r, 0(p), 1, 2 } return r; }
static inline u8 ToU8(register f32 f) {
    u32 tmp;
    register u8* p = (u8*)&tmp;
    register u8 r;
    asm {
        psq_st f, 0(p), 1, 2
        lbz r, 0(p)
    }
    return r;
}
#endif
static inline void Mid(V3* o, Trail* t, int i) {
    o->x = 0.5f * (t->verts[i].v[0].x + t->verts[i].v[1].x);
    o->y = 0.5f * (t->verts[i].v[0].y + t->verts[i].v[1].y);
    o->z = 0.5f * (t->verts[i].v[0].z + t->verts[i].v[1].z);
}

static inline void SetGrey(Trail* t) {
    C4 c = {0x80, 0x80, 0x80, (u32)t->c0.a >> 1};
    C4 cc = c;
    gActorTrailSetColour(t->arch, &cc);
}
static inline u8 ToU8b(f32 f) { return ToU8(f); }
extern "C" void trailRebuild(Trail* t) {
    int i;
    int j;
    int base;
    f32 al;
    f32 total;
    f32 acc;
    InitCast();
    f32 tot = t->count * t->sub;
    for (i = 0; i < t->count; i++) {
        Pt p[4];
        u8 k;
        if (i > 0) {
            p[0] = t->segs[(i + t->cap + t->head - 1) % t->cap];
        } else {
            p[0] = t->segs[(t->head + i) % t->cap];
        }
        p[1] = t->segs[(t->head + i) % t->cap];
        if (i < t->count - 1) {
            p[2] = t->segs[(i + t->head + 1) % t->cap];
        } else {
            p[2] = p[1];
        }
        if (i < t->count - 2) {
            p[3] = t->segs[(i + t->head + 2) % t->cap];
        } else {
            p[3] = p[2];
        }
        for (j = 0; j < 2; j++) {
            splineTangentsBalance(&p[0].v[j], &p[1].v[j], &p[2].v[j], &p[3].v[j]);
        }
        for (k = 0; k < t->sub; k++) {
            f32 u = (1.0f + U8F(&k)) / U8F(&t->sub);
            int idx = k + i * t->sub;
            for (j = 0; j < 2; j++) {
                t->verts[idx].v[j].x = splineCatmullRomFloat(p[0].v[j].x, p[1].v[j].x, p[2].v[j].x, p[3].v[j].x, u);
                t->verts[idx].v[j].y = splineCatmullRomFloat(p[0].v[j].y, p[1].v[j].y, p[2].v[j].y, p[3].v[j].y, u);
                t->verts[idx].v[j].z = splineCatmullRomFloat(p[0].v[j].z, p[1].v[j].z, p[2].v[j].z, p[3].v[j].z, u);
            }
        }
    }
    al = t->c0.a * t->x54 / 255;
    base = t->count * t->sub - t->nv;
    for (i = 0; i < t->nv; i++) {
        int idx = i + base;
        t->verts[idx].mid.x = lerpFloat(t->verts[idx].v[0].x, t->verts[idx].v[1].x, 1.0f, 0.125f);
        t->verts[idx].mid.y = lerpFloat(t->verts[idx].v[0].y, t->verts[idx].v[1].y, 1.0f, 0.125f);
        t->verts[idx].mid.z = lerpFloat(t->verts[idx].v[0].z, t->verts[idx].v[1].z, 1.0f, 0.125f);
    }
    if (t->nv != 0) {
        V3 prev;
        V3 cur;
        total = 0.0f;
        acc = total;
        Mid(&prev, t, 0);
        for (i = 1; i < t->nv; i++) {
            int idx = i + base;
            Mid(&cur, t, idx);
            fn_80313484(&cur, &prev, &prev);
            total += fn_80313508(&prev);
            prev = cur;
        }
        Mid(&prev, t, 0);
        for (i = 0; i < t->nv; i++) {
            int idx = i + base;
            if (i > 0) {
                Mid(&cur, t, idx);
                fn_80313484(&cur, &prev, &prev);
                acc += fn_80313508(&prev);
                prev = cur;
            }
            if (t->tex != 0) {
                f32 v = lerpFloat(0.0f, 1.0f, total, acc);
                t->verts[idx].tc = 256.0f * v;
                t->verts[idx].alpha = al;
            } else {
                u8 a = ToU8b(lerpFloat(0.0f, al, total, acc));
                t->verts[idx].alpha = a;
            }
        }
    }
    if (t->flags & 4) {
        SetGrey(t);
        gActorTrailRecordPose(t->arch);
    }
}
