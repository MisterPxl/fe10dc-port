#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxDepthAdd(f32);
int textLineHeightScaled(f32, int);
int textWidthEscaped(f32, const char*, int);
void uiTextDrawColour(int, int, int, const char*, ...);
const char* personDisplayName(void*);
#if TARGET_PC
FE10_PROTO ptr32<void> affinityIconIndex(u8);
#else
void* affinityIconIndex(u8);
#endif
void* unitGetFaceId(void*);
u8* portraitCardCreate(void*, int);
void faceDrawWithMouthAndEyes(int, int, int, void*);
void faceReleaseAlt(void*);
extern u8 lbl_803E7290[];
struct D44 { u8 p[0x44]; };
#if TARGET_PC
struct FontV : D44 { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(int a0, int a1, void* a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } int v4c() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } };
#else
struct FontV : D44 { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(int, int, void*); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual int v4c(); virtual int v50(); };
#endif
#define FONT ((FontV*)lbl_803E7290)
struct It { u8 p[0xe1]; u8 ae1; };
#if TARGET_PC
struct U { u8 p[0xec]; FE10_P32(It) aec; u8 pf0[0x28]; u8 a118; };
#else
struct U { u8 p[0xec]; It* aec; u8 pf0[0x28]; u8 a118; };
#endif
struct G { u8 p[0x48]; u32 a48; };
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; FE10_P32(U) a40;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(void*);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* parent; U* a40;
};
#endif
static inline u8 ic(U* u) { u8 c = u->a118; if ((s8)c == -1) return u->aec->ae1; return c; }
static inline s16 mWd(MV* o) { return o->x1 - o->x0; }
static inline BOOL lf(MV* o) { s16 cx = o->x0 + (mWd(o) >> 1); return cx < 0x130; }
static inline BOOL lf2(MV* o) { s16 cx = o->x0 + ((s16)(o->x1 - o->x0) >> 1); return cx < 0x130; }
static inline s16 cxf(MV* o) { return o->x0 + (mWd(o) >> 1); }
static inline BOOL lf4(MV* o) { int d = o->x1 - o->x0; s16 cx = o->x0 + ((s16)d >> 1); return cx < 0x130; }
static inline BOOL lf5(MV* o) { s16 d = o->x1 - o->x0; s16 cx = o->x0 + (d >> 1); return cx < 0x130; }
static inline BOOL lf6(MV* o, s16 x0, s16 x1) { int d = x1 - x0; s16 cx = x0 + ((s16)d >> 1); return cx < 0x130; }
static inline BOOL lf3(s16 cx) { return cx < 0x130; }
void supportUnitRowDrawContent(MV* o, void* a) {
/*P*/
    int w;
    int t2;
    U* u;
    int nw;
    int t1;
    void* sp;
    G* g;
/*E*/
    o->v18(a);
    w = (s16)(o->ix1 - o->ix0) >> 1;
    u = o->a40;
    t1 = (0x1c - FONT->v50()) >> 1;
    t2 = (0x1c - textLineHeightScaled(1.0f, -1)) >> 1;
    nw = (s16)textWidthEscaped(1.0f, personDisplayName(u->aec), -1);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    {
        u8 v = ic(u);
        nw = w - (nw >> 1);
        sp = affinityIconIndex(v);
    }
    FONT->v18(nw - FONT->v4c(), t1 - 2, sp);
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    uiTextDrawColour((s16)(nw + 2), t2, 0x1f, personDisplayName(u->aec));
    g = (G*)portraitCardCreate(unitGetFaceId(u), 0x200);
    g->a48 = (g->a48 & ~1) | (s16)lf(o);
    faceDrawWithMouthAndEyes(w, 0x99, 0xff, g);
    faceReleaseAlt(g);
    o->v38(a);
}
}
