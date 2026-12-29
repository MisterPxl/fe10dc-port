#include "game/names.h"
/* baseUnitSkillListDraw: draw of a unit's skill/item list panel (18 slots, 8 bytes each, at unit+0x12c) with a
   6-row backdrop, an insert/remove animation (mode 1: rows below the cursor slide, mode 2: the cursor
   row fades), and the unit's map sprite on top when enabled. Sibling of unitItemListDraw. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void panelBorderDrawDepthAdd(int, int, int, int, int, int);
void scrollListRowFrameDraw(int, int, int, int);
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
struct Skl { u8 p[0x1f]; u8 x1f; };
#if TARGET_PC
struct Slot { FE10_P32(Skl) s; int x4; };
#else
struct Slot { Skl* s; int x4; };
#endif
#if TARGET_PC
struct Unit { u8 p[0xf4]; FE10_P32(Job) xf4; u8 pf8[0x34]; Slot slot[18]; };
#else
struct Unit { u8 p[0xf4]; Job* xf4; u8 pf8[0x34]; Slot slot[18]; };
#endif
#if TARGET_PC
class Inv { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(Slot* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } int v3C(int a0, int a1, int a2, int a3, Slot* a4, int a5) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C, a0, a1, a2, a3, a4, a5); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; u8 p40[0xe]; u8 a4e; u8 p4f[9]; s16 a58; u8 p5a[2]; FE10_P32(Unit) a5c; u8 a60; u8 p61[3];
    int mode; s16 cur; u8 p6a[2]; f32 t; s16 a70, a72, a74, a76;
};
#else
class Inv { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(Slot*); virtual int v3C(int, int, int, int, Slot*, int);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; u8 p40[0xe]; u8 a4e; u8 p4f[9]; s16 a58; u8 p5a[2]; Unit* a5c; u8 a60; u8 p61[3];
    int mode; s16 cur; u8 p6a[2]; f32 t; s16 a70, a72, a74, a76;
};
#endif
static inline void setR(Inv* o, s16 a, s16 b, s16 c, s16 d) { o->a70 = a; o->a72 = b; o->a74 = c; o->a76 = d; }
static inline int lti(s16 a, s16 b) { return a < b; }
static inline void setFi(Spr* p, int v) { p->x48 = (p->x48 & ~1) | (s16)v; }
static inline int fade(f32 t) { return 255.99f * t; }
static inline void put(Spr* p, s16 w, s16 h) { faceDrawWithMouthAndEyes((s16)(w >> 1), (s16)(h + p->x34->x26), 0x4c, p); }
static inline BOOL used(Slot* it) { return it != NULL && it->s != NULL && it->s->x1f != 0; }
extern "C" void baseUnitSkillListDraw(Inv* o, void* c) {
    int dy;
    s16 rowH;
    Slot* it;
    int off;
    int yo;
    s16 x;
    int alpha, sh;
    s16 n;
    int i;
    o->v14();
    panelBorderDrawDepthAdd(0, 0, (s16)(o->x1 - o->x0), (s16)(o->y1 - o->y0), o->a5c->xf4->x8, 0x10);
    switch (o->a60) {
    case 1:
        listFrameDrawWithHp(o->a5c, -0xc, -0x69);
        break;
    }
    o->v18(c);
    setR(o, 0, 0, o->ix1 - o->ix0, o->iy1 - o->iy0);
    uiNodeMapPoint(o, &o->a70, &o->a70);
    uiNodeMapPoint(o, &o->a74, &o->a74);
    gfxStateBegin();
    gfxSetStateCallback(uiWindowApplyScissor, &o->a70);
    gfxStateEnd();
    rowH = o->a58;
    x = o->tx;
    dy = (rowH - textLineHeightScaled(1.0f, -1)) >> 1;
    gfxStateBegin();
    gfxDepthAdd(0.5f);
    gfxStateEnd();
    for (off = 0, yo = 0; off < 6; off++, yo += rowH) {
        scrollListRowFrameDraw(x, (s16)(rowH + (s16)(o->ty + (dy + yo)) - 0xc), (s16)((s16)(o->ix1 - o->ix0) - o->tx * 2), 0x10);
    }
    gfxStateBegin();
    gfxDepthAdd(-0.5f);
    gfxStateEnd();
    alpha = 0xff;
    sh = 0;
    switch (o->mode) {
    case 1:
        sh = (f32)rowH * o->t;
        break;
    case 2:
        alpha = fade(o->t);
        break;
    }
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    n = 0;
    for (i = 0, off = 0, yo = 0; i < 18; i++, off += 8) {
        it = (Slot*)((u8*)o->a5c + off + 0x12c);
        if (it != NULL && it->s != NULL && it->s->x1f != 0) {
            s16 y = o->ty + (dy + yo);
            switch (o->mode) {
            case 1:
                if (n < o->cur) {
                    o->v3C(x, y, 0, 0xff, it, o->v38(it));
                } else {
                    o->v3C(x, (s16)(y + (u8)sh), 0, 0xff, it, o->v38(it));
                }
                break;
            case 2:
                if (n != o->cur) {
                    o->v3C(x, y, 0, 0xff, it, o->v38(it));
                } else {
                    o->v3C(x, y, 0, (u8)alpha, it, o->v38(it));
                }
                break;
            default:
                o->v3C(x, y, 0, 0xff, it, o->v38(it));
                break;
            }
            yo += rowH;
            n++;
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
