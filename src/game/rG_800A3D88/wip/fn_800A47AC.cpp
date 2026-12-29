#include "game/names.h"
// WIP, does not match: 7 lines: one float register in the x/y/z store after lerpFloat (y in f3, then f3 reloaded with the 1.0f argument).
#include "game/rG_800A3D88/chr.h"

// Battle camera: recompute the target position and view flags.
extern "C" {
#if TARGET_PC
struct Tgt { u8 p[0x54]; s8 m54; u8 p55[0x78 - 0x55]; FE10_P32(void) m78; u8 p7c[4]; FE10_P32(Tgt) m80; };
#else
struct Tgt { u8 p[0x54]; s8 m54; u8 p55[0x78 - 0x55]; void* m78; u8 p7c[4]; Tgt* m80; };
#endif
#if TARGET_PC
struct Body {
    u8 p[0x30];
    Vec m30;
    u8 p3c[0x60 - 0x3C];
    f32 m60, m64, m68;
    u8 p6c[3];
    u8 m6f;
    u8 p70[2];
    u16 m72;
    u8 p74[0x94 - 0x74];
    FE10_P32(Tgt) m94;
    FE10_P32(Tgt) m98;
    FE10_P32(Tgt) m9c;
    FE10_P32(Tgt) mA0[2];
};
#else
struct Body {
    u8 p[0x30];
    Vec m30;
    u8 p3c[0x60 - 0x3C];
    f32 m60, m64, m68;
    u8 p6c[3];
    u8 m6f;
    u8 p70[2];
    u16 m72;
    u8 p74[0x94 - 0x74];
    Tgt* m94;
    Tgt* m98;
    Tgt* m9c;
    Tgt* mA0[2];
};
#endif
extern char lbl_80365064[];
struct W3 { u32 a, b, c; };
#if TARGET_PC
FE10_PROTO ptr32<void> fxEntryHasNamedFlag(void*, const char*);
#else
void* fxEntryHasNamedFlag(void*, const char*);
#endif
#if TARGET_PC   /* fxSeqComputeOffset returns its struct by value on the host (arm64: registers / x8, not an out pointer) */
#ifndef FE10_SRET_fn_800A4D88
#define FE10_SRET_fn_800A4D88
struct fe10_ret_fn_800A4D88 { f32 x, y, z; };
extern "C" fe10_ret_fn_800A4D88 fe10_sret_fn_800A4D88(Body*) FE10_ASM_SYM("fn_800A4D88");
#define fn_800A4D88(o, ...) ((void)(*(fe10_ret_fn_800A4D88*)(o) = fe10_sret_fn_800A4D88(__VA_ARGS__)))
#endif
#else
void fxSeqComputeOffset(W3*, Body*);
#endif
f32 fxSeqComputeScale(Body*);
f32 lerpFloat(f32, f32, f32, f32);
f32 fxSeqBiggestTargetScale(Body*);
int fxEntityHasModel(Tgt*);
void fxEntityShowWithWeapons(Tgt*);
void fxEntityHideWithWeapons(Tgt*);
static inline Tgt* Target(Body* b) {
    Tgt* t = b->m98;
    if (t == NULL) return NULL;
    switch (b->m72 & 0xE000) {
    case 0:
    case 0x4000:
    case 0x8000:
    case 0xA000:
        return t;
    case 0x2000:
        return t->m80;
    case 0x6000:
        return b->m94;
    }
    return NULL;
}
static inline void Set(Vec* d, f32 x, f32 y, f32 z) { d->x = x; d->y = y; d->z = z; }
static inline void Set2(Body* d, f32 x, f32 y, f32 z) { d->m30.x = x; d->m30.y = y; d->m30.z = z; }
static inline void Set3(Body* d, f32 x, const Vec& v) { d->m30.x = x; d->m30.y = v.y; d->m30.z = v.z; }
static inline void Slide(Body* b, const Vec& a, f32 v) { b->m30.x = lerpFloat(b->m30.x, a.x, 1.0f, 0.125f); b->m30.y = a.y; b->m30.z = a.z; b->m60 = lerpFloat(b->m60, v, 1.0f, 0.125f); }
static inline void Ap(f32& x, f32 t) { x = lerpFloat(x, t, 1.0f, 0.125f); }
static inline void Ap2(f32* x, f32 t) { *x = lerpFloat(*x, t, 1.0f, 0.125f); }
static inline f32 Ap3(f32 x, f32 t) { return lerpFloat(x, t, 1.0f, 0.125f); }
struct F47AC { Vec r0; Vec r1; Vec a1; };
void fxSeqUpdateMotion(Body* b, int mode) {
    F47AC f;
/*P*/
Tgt* t;
Tgt* u;
Body* q2;
Body* q;
bool side;
int i;
int i2;
/*E*/
    side = 0;
    t = Target(b);
    if (t != NULL) {
        if (t->m54 == 1) side = 1;
        if (t->m78 != NULL && fxEntryHasNamedFlag(t->m78, lbl_80365064 + 0xF) != NULL) {
            side = side == 0;
        }
    }
    b->m6f = side;
    if (mode != 0) {
        fxSeqComputeOffset((W3*)&f.r1, b);
        *(W3*)&f.a1 = *(W3*)&f.r1;
        f32 v = fxSeqComputeScale(b);
        f32 nx, z, y;
        nx = lerpFloat(b->m30.x, f.a1.x, 1.0f, 0.125f);
        y = f.a1.y;
        z = f.a1.z;
        b->m30.x = nx;
        b->m30.y = y;
        b->m30.z = z;
        b->m60 = lerpFloat(b->m60, v, 1.0f, 0.125f);
    } else {
        fxSeqComputeOffset((W3*)&f.r0, b);
        b->m30 = f.r0;
        b->m60 = fxSeqComputeScale(b);
    }
    b->m64 = 1.0f;
    b->m68 = fxSeqBiggestTargetScale(b);
    if (b->m72 & 0x100) {
        for (q = b, i = 0; i < 2; i++, q = (Body*)((u8*)q + 4)) {
            u = q->mA0[0];
            if (fxEntityHasModel(u)) {
                if (u == Target(b)) fxEntityShowWithWeapons(u);
                else fxEntityHideWithWeapons(u);
            }
        }
    } else {
        for (q2 = b, i2 = 0; i2 < 2; i2++, q2 = (Body*)((u8*)q2 + 4)) {
            if (fxEntityHasModel(q2->mA0[0])) fxEntityShowWithWeapons(q2->mA0[0]);
        }
    }
    b->m9c = t;
}
}
