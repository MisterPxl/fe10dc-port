#include "game/names.h"
/* unitItemListDraw (round 19, `regs`). Fixes over the round 18 draft: the scale before the map sprite is
   0.5f (was 1.0f), the item pointer is taken through the item array, and the halved width is cast to
   s16 before the call. */
/* unitItemListDraw: draw of a unit's 7-slot inventory panel, with the unit's map sprite on top when enabled. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void panelBorderDrawDepthAdd(int, int, int, int, int, int);
void listFrameDrawWithHp(void*, int, int);
u32* uiNodeMapPoint(void*, s16*, s16*);
void uiWindowApplyScissor(void* p, void* arg);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
int textLineHeightScaled(f32, int);
void* unitPortraitNameByPerson(void*);
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Spr { u8 p[0x34]; struct Spr_x34_t { u8 p[0x26]; FE10_BES16 x26; };   /* face record: big-endian file data */ FE10_P32(Spr_x34_t) x34; u8 p38[0x10]; u32 x48; };
#else
struct Spr { u8 p[0x34]; struct { u8 p[0x26]; s16 x26; }* x34; u8 p38[0x10]; u32 x48; };
#endif
Spr* portraitCardCreate(void*, int);
void faceDrawWithMouthAndEyes(int, int, int, Spr*);
void faceReleaseAlt(Spr*);
}
struct Job { u8 p[8]; u8 x8; };
#if TARGET_PC
struct Unit { u8 p[0xf4]; FE10_P32(Job) xf4; u8 pf8[0xc4]; int item[7][10]; };
#else
struct Unit { u8 p[0xf4]; Job* xf4; u8 pf8[0xc4]; int item[7][10]; };
#endif
#if TARGET_PC
class Inv { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(int* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } int v3C(int a0, int a1, int a2, int* a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C, a0, a1, a2, a3, a4); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; u8 p40[0xe]; u8 a4e; u8 p4f[9]; s16 a58; u8 p5a[2]; FE10_P32(Unit) a5c; u8 p60[8]; u8 a68; u8 p69; s16 a6a, a6c, a6e, a70;
};
#else
class Inv { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(int*); virtual int v3C(int, int, int, int*, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; u8 p40[0xe]; u8 a4e; u8 p4f[9]; s16 a58; u8 p5a[2]; Unit* a5c; u8 p60[8]; u8 a68; u8 p69; s16 a6a, a6c, a6e, a70;
};
#endif
static inline void setR(Inv* o, s16 a, s16 b, s16 c, s16 d) { o->a6a = a; o->a6c = b; o->a6e = c; o->a70 = d; }
static inline s16 lt(s16 a, s16 b) { return a < b; }
static inline int lti(s16 a, s16 b) { return a < b; }
static inline void setF(Spr* p, s16 v) { p->x48 = (p->x48 & ~1) | v; }
static inline void setFi(Spr* p, int v) { p->x48 = (p->x48 & ~1) | (s16)v; }
static inline int idOf(const int* it) { return *it; }
extern "C" void unitItemListDraw(Inv* o, void* c) {
    s16 rowH;
    s16 x;
    int dy;
    int i, yo, off;
    o->v14();
    panelBorderDrawDepthAdd(0, 0, (s16)(o->x1 - o->x0), (s16)(o->y1 - o->y0), o->a5c->xf4->x8, 0x10);
    switch (o->a68) {
    case 1:
        listFrameDrawWithHp(o->a5c, -0xc, -0x69);
        break;
    }
    o->v18(c);
    setR(o, 0, 0, o->ix1 - o->ix0, o->iy1 - o->iy0);
    uiNodeMapPoint(o, &o->a6a, &o->a6a);
    uiNodeMapPoint(o, &o->a6e, &o->a6e);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxSetStateCallback(uiWindowApplyScissor, &o->a6a);
    gfxStateEnd();
    rowH = o->a58;
    x = o->tx;
    dy = (rowH - textLineHeightScaled(1.0f, -1)) >> 1;
    for (i = 0, yo = 0; i < 7; i++, yo += rowH) {
        s16 y = o->ty + (dy + yo);
        int* it;
        it = o->a5c->item[i];
        if (*it != 0) {
            o->v3C(x, y, 0, it, o->v38(it));
        }
    }
    if (o->a4e != 0) {
        Spr* p;
        gfxStateBegin();
        gfxDepthAdd(0.5f);
        gfxStateEnd();
        p = portraitCardCreate(unitPortraitNameByPerson(o->a5c), 0x200);
        setFi(p, lti(o->x0 + ((s16)(o->x1 - o->x0) >> 1), 0x130));
        { s16 w, h; w = o->ix1 - o->ix0; h = o->iy1 - o->iy0; faceDrawWithMouthAndEyes((s16)(w >> 1), (s16)(h + p->x34->x26), 0x4c, p); }
        faceReleaseAlt(p);
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}
