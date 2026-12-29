#include "game/names.h"
/* levelUpWindowUpdate: class change / level up screen: per-frame state machine (fade in, stat growth one stat at a time with the
 * "up" markers, wait for input, fade out), then the backdrop and the two draw passes. */
#include "game/rF_8017F400/types.h"
#pragma use_lmw_stmw off
extern "C" {
#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } /* +0x48 */
};
#else
class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};
#endif
#if TARGET_PC
typedef struct UEnt { int st; u8 pad4[0xC]; FE10_P32(void) m; } UEnt;
#else
typedef struct UEnt { int st; u8 pad4[0xC]; void* m; } UEnt;
#endif
#if TARGET_PC
typedef struct UData {
    int x0, x4, x8, xC; /* 0x00 */
    int mode;      FE10_P32(u8) unit;      FE10_P32(void) res;     /* 0x18 */
    u8 stat[11];   /* 0x1C */
    s8 diff[10];   /* 0x27 */
    u8 pad31[3];
    f32 scale[10]; /* 0x34 */
    u32 x5C, x60, x64;
    u8 x68;
    u8 pad69[3];
    u32 x6C;       /* 0x6C */
    UEnt ent[10];  /* 0x70 */
    f32 x138;      /* 0x138 */
    u32 x13C;      /* 0x13C */
} UData;
#else
typedef struct UData {
    int x0, x4, x8, xC; /* 0x00 */
    int mode;      /* 0x10 */
    u8* unit;      /* 0x14 */
    void* res;     /* 0x18 */
    u8 stat[11];   /* 0x1C */
    s8 diff[10];   /* 0x27 */
    u8 pad31[3];
    f32 scale[10]; /* 0x34 */
    u32 x5C, x60, x64;
    u8 x68;
    u8 pad69[3];
    u32 x6C;       /* 0x6C */
    UEnt ent[10];  /* 0x70 */
    f32 x138;      /* 0x138 */
    u32 x13C;      /* 0x13C */
} UData;
#endif
#if TARGET_PC
typedef struct UProc { u8 pad[0x30]; FE10_P32(UData) d; } UProc;
#else
typedef struct UProc { u8 pad[0x30]; UData* d; } UProc;
#endif
typedef struct GNode { u8 pad[8]; s16 x8; u8 padA[0x64 - 0xA]; u8 r, g, b, a; } GNode;
#if TARGET_PC
typedef struct GMdl { u8 pad[0x30]; FE10_P32(GNode) n; } GMdl;
#else
typedef struct GMdl { u8 pad[0x30]; GNode* n; } GMdl;
#endif
typedef struct LC4 { u8 r, g, b, a; } LC4;
static s16 sX[10] = { 0x2A, 0x2A, 0x2A, 0x2A, 0xAB, 0xAB, 0xAB, 0xAB, 0x2A, 0xAB };
static s16 sY[10] = { 0x20, 0x42, 0x63, 0x84, 0x20, 0x42, 0x63, 0x84, 0xA5, 0xA5 };
static u8 sOrd[12] = { 0, 1, 2, 3, 8, 4, 5, 6, 7, 9, 0, 0 };
extern Pad* lbl_804CB5B8;
extern char lbl_8036D360[];
extern f32 easeValue(int, f32, f32, f32, f32);
extern void soundSfxStart(const char*, f32);
extern GMdl* effectNodeCreateByNameOnScreen(const char*, void*);
extern void effectSetPosition(GMdl*, f32, f32, f32);
extern void effectSetUniformSize(GMdl*, f32);
extern void* battleFindPlayerSideUnit(void);
extern void skillTableLearnWithPopup(void*, void*);
extern void fadeOverlayStartMapped(int, int);
extern void nodeUnblock(void*);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void gfxDrawBegin(int);
extern void gfxSetQuadCorner0(f32, f32, f32, f32);
extern void gfxSetQuadCorner1(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
extern void unitNamePlateDraw(UData*, f32, f32);
extern void levelUpPanelDraw(UData*, f32, f32, f32, f32);
static inline void SetC(GNode* n, LC4 c) { n->r = c.r; n->g = c.g; n->b = c.b; n->a = c.a; }
void levelUpWindowUpdate(UProc* p) {
    /*P*/
    f32 bx;
    f32 by;
    f32 cx;
    f32 cy;
    f32 ay;
    int k;
    UData* d;
    u32 held;
    f32 ax;
    GMdl* m;
    GMdl* m6;
    int o;
    int lim;
/*E*/
    d = p->d;
    held = lbl_804CB5B8->held();
    if (d->mode == 0) { ax = 445.0f; ay = 363.0f; bx = 27.0f; by = 105.0f; cx = 26.0f; cy = 159.0f; }
    if (d->mode == 1) { ax = 445.0f; ay = 361.0f; bx = 20.0f; by = 80.0f; cx = 22.0f; cy = 129.0f; }
    if (d->mode == 2) { ax = 445.0f; ay = 359.0f; bx = 22.0f; by = 76.0f; cx = 23.0f; cy = 126.0f; }
    if (d->x4 >= 9 && (held & 0xFFF0)) d->x0 |= 1;
    switch (d->x4) {
    case 0:
        d->x4 = 1;
        d->xC = 0;
        break;
    case 1:
        if (++d->xC >= 20) { d->x4 = 2; d->xC = 0; }
        break;
    case 2:
        ax = easeValue(4, ax, ax, ++d->xC, 10.0f);
        d->x68 = easeValue(0, 0.0f, 255.0f, d->xC, 15.0f);
        if (d->xC >= 15) { d->x4 = 5; d->xC = 0; }
        break;
    case 5:
        if (++d->xC >= 30) {
            if (d->mode == 0) { d->x4 = 6; d->xC = 0; }
            else { d->x4 = 7; d->xC = 0; soundSfxStart(lbl_8036D360 + 0x18, 0.0f); }
        }
        break;
    case 6: {
        soundSfxStart(lbl_8036D360 + 0x2E, 0.0f);
        m6 = effectNodeCreateByNameOnScreen(lbl_8036D360 + 0x3D, p);
        effectSetPosition(m6, 255.0f + bx, 23.0f + by, 0.0f);
        m6->n->x8 = 0;
        d->x5C = 0x3C;
        d->x60 = 0x41;
        d->x64 = 0x46;
        d->x4 = 9;
        d->xC = 0x23;
        d->stat[0]++;
        break;
    }
    case 7:
        d->x138 = easeValue(0, 1.0f, 0.0f, ++d->xC, 10.0f);
        if (d->xC >= 10) {
            d->x4 = 8;
            d->xC = 0;
            d->stat[0] = 1;
#if TARGET_PC
            d->x13C = *(u32*)fe10_p32(d->x13C + 0x14);
#else
            d->x13C = *(u32*)(d->x13C + 0x14);
#endif
        }
        break;
    case 8:
        d->x138 = easeValue(0, 0.0f, 1.0f, ++d->xC, 10.0f);
        if (d->xC >= 10) { d->x4 = 9; d->xC = 0x19; }
        break;
    case 9:
        if (--d->xC <= 0) { d->x4 = 10; d->xC = 0; }
        break;
    case 10:
    next:
        for (;;) {
            if (d->x8 >= 10) { d->x4 = 0x13; goto end; }
            o = sOrd[d->x8];
            lim = d->mode == 0 ? 8 : 10;
            if (o < lim && d->diff[o] != 0) {
                d->x4 = 0xF;
                d->xC = 0;
                if (!(d->x0 & 1)) goto end;
                break;
            }
            d->x8++;
        }
    case 15:
    c15: {
        k = sOrd[d->x8];
        if (!(d->x0 & 2)) soundSfxStart(lbl_8036D360 + 0x48, 0.0f);
        if (d->x0 & 1) d->x0 |= 2;
        m = effectNodeCreateByNameOnScreen(lbl_8036D360 + 0x3D, p);
        effectSetPosition(m, 52.0f + (cx + sX[k]), 12.0f + (cy + sY[k]), 0.0f);
        m->n->x8 = 0;
        d->ent[k].st = 5;
        m = effectNodeCreateByNameOnScreen(lbl_8036D360 + 0x5E, p);
        d->ent[k].m = m;
        effectSetPosition(m, 105.0f + (cx + sX[k]), 7.0f + (cy + sY[k]), 0.0f);
        m->n->x8 = 0;
        effectSetUniformSize(m, 0.05f);
        {
            LC4 c;
            c.r = m->n->r; c.g = m->n->g; c.b = m->n->b; c.a = 0xFF;
            SetC(m->n, c);
        }
        d->x4 = 0x10;
        d->xC = 0;
        d->scale[k] = 2.0f;
        if (d->x0 & 1) {
            d->x4 = 10;
            d->x8++;
            d->xC = 0;
            goto next;
        }
        break;
    }
    case 16:
        if (++d->xC >= 20 || (d->x0 & 1)) {
            d->x4 = 10;
            d->x8++;
            d->xC = 0;
        }
        break;
    case 19:
        d->xC++;
        switch (d->mode) {
        case 1:
        case 2:
            if (d->xC >= 1200 || (d->xC >= 20 && (held & 0xFFF0))) { d->xC = 0; d->x4 = 0x14; }
            break;
        case 0:
            if (d->xC >= 180 || (d->xC >= 20 && (held & 0xFFF0))) { d->xC = 0; d->x4 = 0x14; }
            break;
        }
        break;
    case 20:
        skillTableLearnWithPopup(battleFindPlayerSideUnit(), p);
        d->x4 = 0x15;
        break;
    case 21:
        ax = easeValue(4, ax, ax, ++d->xC, 10.0f);
        if (d->xC >= 10) {
            d->x4 = 0x19;
            d->xC = 0;
            if (d->mode) fadeOverlayStartMapped(3, 500);
        }
        break;
    case 25:
        d->xC++;
        if (d->mode == 0) d->x68 = easeValue(0, 255.0f, 0.0f, d->xC > 15 ? 15 : d->xC, 15.0f);
        else d->x68 = 0xFF;
        if (d->xC >= 30) nodeUnblock(p);
        break;
    }
end:
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 8.0f, 1.0f);
    gfxSetAlphaScale(d->x68);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
    gfxSetQuadCorner1(608.0f, 448.0f, 0.0f, 0.0f);
    gfxSetColour(0, 0, 0, 0x40);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    unitNamePlateDraw(d, ax, ay);
    levelUpPanelDraw(d, bx, by, cx, cy);
}
}
