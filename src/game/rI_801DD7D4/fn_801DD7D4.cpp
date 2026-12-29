#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#if TARGET_PC   /* second argument (r4) that the Wii code hands on without naming it */
#define R4_ARG , void* r4arg
#else
#define R4_ARG
#endif
#pragma auto_inline off

extern "C" {

extern char lbl_8036ED48[];
#if TARGET_PC
FE10_PROTO void* effectNodeCreateByNameFlagged(const char*, p32arg);
#else
void* effectNodeCreateByNameFlagged(const char*, int);
#endif
void effectSetPosition(void*, f32, f32, f32);
void effectSetUniformSize(void*, f32);
void effectSetAngleZOrRandom(void*, f32);
void effectUpdate(void*);
void effectDraw(void*);
void nodeDestroy(void*);
void fn_80079210(void*);
void actionStateSet(void*, int);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxSetRgbScale(int);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void panelBorderDrawThunk(int, int, int, int, int);
void popupWideArrowBarDraw(int, int, int);
extern char lbl_803CA870[];
extern char lbl_8038C294[];

typedef struct GXColor { u8 r, g, b, a; } GXColor;

typedef struct Mdl { u8 pad0[8]; s16 x8; u8 pada[0x18-0xa]; u32 x18; u8 pad1c[0x64-0x1c]; GXColor col; } Mdl;
#if TARGET_PC
typedef struct Pfx { u8 pad0[0x30]; FE10_P32(Mdl) x30; } Pfx;
#else
typedef struct Pfx { u8 pad0[0x30]; Mdl* x30; } Pfx;
#endif

#if TARGET_PC
class EffObj {   /* Wii layout: 32-bit vptr word (rI window family, option B) */
public:
    uint32_t fe10_vt;
    void v08() { fe10_vcall_vt<void>(this, fe10_vt, 0x08); }
    void v0C() { fe10_vcall_vt<void>(this, fe10_vt, 0x0C); }
    void init() { fe10_vcall_vt<void>(this, fe10_vt, 0x10); }
    f32 scale() { return fe10_vcall_vt<f32>(this, fe10_vt, 0x14); }
    int v18() { return fe10_vcall_vt<int>(this, fe10_vt, 0x18); }
    int v1C() { return fe10_vcall_vt<int>(this, fe10_vt, 0x1C); }
    FE10_P32(Pfx) x4;
    int x8;
    u8 padc[0x18-0xc];
    f32 x18;
    u8 pad1c[0x20-0x1c];
    GXColor x20;
    f32 x24;
};
#else
class EffObj {
public:
    virtual void v08();
    virtual void v0C();
    virtual void init();
    virtual f32 scale();
    virtual int v18();
    virtual int v1C();
    Pfx* x4;
    int x8;
    u8 padc[0x18-0xc];
    f32 x18;
    u8 pad1c[0x20-0x1c];
    GXColor x20;
    f32 x24;
};
#endif

void arrowSpriteLoad(EffObj* e) {
    e->init();
    e->x4 = (Pfx*)effectNodeCreateByNameFlagged(lbl_8036ED48, 4);
    e->x4->x30->x18 |= 0x101c;
}

void arrowSpriteRelease(EffObj* e) {
    if (e->x4 != NULL) {
        nodeDestroy(e->x4);
    }
}

static inline void mdlSetColor(Mdl* m, GXColor c) {
    m->col = c;
}

void arrowSpriteDrawRotated(EffObj* e, f32 a, f32 b, f32 c) {
    f32 z = e->x24 + c;
    effectSetPosition(e->x4, a, b, 0.0f);
    e->x4->x30->x8 = z;
    {
        f32 s = e->x18;
        f32 t = e->scale();
        effectSetUniformSize(e->x4, t * s);
    }
    mdlSetColor(e->x4->x30, e->x20);
    switch (e->x8) {
    case 3:
        break;
    case 0:
        effectSetAngleZOrRandom(e->x4, 90.0f);
        break;
    case 2:
        effectSetAngleZOrRandom(e->x4, 180.0f);
        break;
    case 1:
        effectSetAngleZOrRandom(e->x4, 270.0f);
        break;
    }
    effectUpdate(e->x4);
    effectDraw(e->x4);
}

void arrowSpriteLoadAlt(EffObj* e) {
    e->init();
    e->x4 = (Pfx*)effectNodeCreateByNameFlagged(lbl_8036ED48 + 0xb, 4);
    e->x4->x30->x18 |= 0x101c;
}

static inline int effDimA(const EffObj* e) {
    switch (e->x8) {
    case 2:
    case 3:
        return ((EffObj*)e)->v1C();
    case 0:
    case 1:
        return ((EffObj*)e)->v18();
    }
}

static inline int effDimB(const EffObj* e) {
    switch (e->x8) {
    case 2:
    case 3:
        return ((EffObj*)e)->v18();
    case 0:
    case 1:
        return ((EffObj*)e)->v1C();
    }
}

int arrowSpriteSlideDistance(EffObj* e) { return 10; }
f32 arrowSpriteBaseScale(void) { return 0.05f; }
int arrowSpriteStripHeight(const EffObj* e) {
    f32 s;
    f32 v = (s16)effDimA(e);
    s = e->x18;
    return (int)(v * s);
}

int arrowSpriteFrameHeight(EffObj* e) { return 0x10; }
int arrowSpriteFrameWidth(EffObj* e) { return 0x20; }
int arrowSpriteStripWidth(const EffObj* e) {
    f32 s;
    f32 v = (s16)effDimB(e);
    s = e->x18;
    return (int)(v * s);
}

int arrowSpriteAltFrameHeight(EffObj* e) { return 0x16; }
int arrowSpriteAltFrameWidth(EffObj* e) { return 0x16; }

void* arrowSpriteDtor(void* p, int del) {
    if (p != NULL) {
        if (p != NULL) {
#if TARGET_PC
            *(uint32_t*)(p) = fe10_c32((const void*)(lbl_8038C294));
#else
            *(void**)p = lbl_8038C294;
#endif
            ((VO0*)p)->v10();
        }
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void menuNodeOpenResetActionState(void) { actionStateSet(lbl_803CA870, 0); }

void menuNodeCloseDestroy(VO4* p) {
    if (p != NULL) {
        p->v90(1);
    }
}

void* nodeTableAt(int);
typedef struct Pos { u8 pad[0x30]; s16 x; s16 y; } Pos;
#if TARGET_PC
typedef struct LL { u8 pad[0x3c]; FE10_P32(VO4) x3c; u8 ids[0x64]; s8 n; } LL;
#else
typedef struct LL { u8 pad[0x3c]; VO4* x3c; u8 ids[0x64]; s8 n; } LL;
#endif

void rowNudgeIcons(VO4* o, LL* l) {
    int i;
    Pos* p;
    for (i = 0; i < l->n; i++) {
        p = (Pos*)nodeTableAt(l->ids[i]);
        p->x += o->v98();
        p->y += o->v9C();
    }
}

void menuNodeDrawFrame(VO4* o, void* a) {

    int h;
    int m;
#if TARGET_PC   /* the Wii code leaves the caller's r4 in place: the method draws with it */
    fe10_vcall_vt<int>(o, o->fe10_vt, 0x94, a);
#else
    o->v94();
#endif
    h = o->v54();
    if ((s16)h == 0) {
        {
        int n = o->vA0(a);
        m = o->v5C();
        h = m * n;
        }
        m = (s16)o->v4C() * 2;
        h = (s16)(m + h);
    }
    panelBorderDrawThunk(0, 0, (s16)o->v50(), (s16)h, 0x10);
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

typedef struct St { u8 pad[0x2d]; u8 x2d; u8 x2e; } St;

void menuRowDrawSetup(void* o, St* s) {
    int b;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    b = 0;
    if (s->x2d != 0 || s->x2e != 0) b = 1;
    gfxSetRgbScale(!b ? 0x80 : 0x40);
    gfxStateEnd();
}

void popupWideArrowDraw(VO4* o R4_ARG) {
#if TARGET_PC   /* the Wii code leaves the caller's r4 in place: the method draws with it */
    fe10_vcall_vt<int>(o, o->fe10_vt, 0x94, r4arg);
#else
    o->v94();
#endif
    popupWideArrowBarDraw(0, 0, 0x10);
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

void basesMenuDrawCursorNone(void) {}

#if TARGET_PC
typedef struct St2 { u8 pad[0x38]; u8 x38; u8 x39; u8 pad3a[2]; FE10_P32(VO4) x3c; } St2;
#else
typedef struct St2 { u8 pad[0x38]; u8 x38; u8 x39; u8 pad3a[2]; VO4* x3c; } St2;
#endif

void menuRowDrawSetupAlt(void* o, void* a, St2* s) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxSetRgbScale(s->x38 != 0 ? 0x80 : 0x40);
    gfxStateEnd();
}

#if TARGET_PC
FE10_PROTO void soundSfxStart(p32arg, f32);
#else
void soundSfxStart(int, f32);
#endif

int askYesSelect(void* o, St2* a, St2* s) {
    if (s->x39 == 2) return 0x10;
    actionStateSet(lbl_803CA870, 0x81);
    if (a->x3c->vA8() != 0) {
        soundSfxStart(a->x3c->vA8(), 0.0f);
    }
    return 5;
}

int askNoSelect(void* o, St2* a, St2* s) {
    if (s->x39 == 2) return 0x10;
    actionStateSet(lbl_803CA870, 0x80);
    if (a->x3c->vAC() != 0) {
        soundSfxStart(a->x3c->vAC(), 0.0f);
    }
    return 1;
}

void askWindowOnOpenSetNo(void) { actionStateSet(lbl_803CA870, 0x80); }

void transformApply2D(f32, f32, f32, f32, f32, f32, f32, f32);
void gfxSetAlphaScale(u8);
f32 menuNodeOpenCloseProgress(void*);
f32 easeValue(int, f32, f32, f32, f32);
void askWindowRuleDraw(int, int, int);
GXColor* textColourGet(int);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(GXColor*);
#endif
void gfxTextSetOffsetX(int, f32);

void menuNodeOpenDrawState(VO4* o, St* a) {
    f32 y, z, t, s;
    t = menuNodeOpenCloseProgress(a);
    s = easeValue(5, 0.0f, 1.0f, t, 1.0f);
    gfxStateBegin();
    z = o->v70();
    y = (s16)o->v64();
    transformApply2D((s16)o->v60(), y, z, 0.0f, 0.0f, s, s, 0.0f);
    gfxSetAlphaScale(255.99f * t);
    {
        int b = 0;
        if (a->x2d != 0 || a->x2e != 0) b = 1;
        gfxSetRgbScale(!b ? 0x80 : 0x40);
    }
    gfxStateEnd();
}

void menuRowTint(void* o, void* a, St2* s) {
    if (s->x39 == 2) {
        GXColor c = *textColourGet(0);
        gfxSetColourPacked(&c);
    } else {
        GXColor c = *textColourGet(0x1d);
        gfxSetColourPacked(&c);
        gfxTextSetOffsetX(1, 2.0f);
    }
}

void basesMenuOpenDrawState(VO4* o, void* a) {
    f32 y, z, t, s;
    t = menuNodeOpenCloseProgress(a);
    s = easeValue(5, 0.0f, 1.0f, t, 1.0f);
    gfxStateBegin();
    z = o->v70();
    y = (s16)o->v64();
    transformApply2D((s16)o->v60(), y, z, 0.0f, 0.0f, s, s, 0.0f);
    gfxSetAlphaScale(255.99f * t);
    gfxStateEnd();
}

void askWindowDrawOpenFade(VO4* o, St* a) {
    f32 y, z, ay, ax, t, s;
    t = menuNodeOpenCloseProgress(a);
    s = easeValue(5, 0.0f, 1.0f, t, 1.0f);
    gfxStateBegin();
    ax = (s16)o->v54() / 2;
    ay = (s16)o->v50() / 2;
    z = o->v70();
    y = (s16)o->v64();
    transformApply2D((s16)o->v60(), y, z, ay, ax, s, s, 0.0f);
    gfxSetAlphaScale(255.99f * t);
    {
        int b = 0;
        if (a->x2d != 0 || a->x2e != 0) b = 1;
        gfxSetRgbScale(!b ? 0x80 : 0x40);
    }
    gfxStateEnd();
}

void askWindowDrawFrame(VO4* o R4_ARG) {
#if TARGET_PC   /* the Wii code leaves the caller's r4 in place: the method draws with it */
    fe10_vcall_vt<int>(o, o->fe10_vt, 0x94, r4arg);
#else
    o->v94();
#endif
    askWindowRuleDraw(0, 0, 0x10);
}

#pragma use_lmw_stmw on
static inline void layoutGrid(LL* l, s16 x, s16 y, s16 w, s16 c, s16 h, s16 rr) {
    int r, n;
    int yo, xo, ry, i;
    n = 0;
    r = 0;
    yo = 0;
    for (; r < rr && n < l->n; r++) {
        ry = y + yo;
        i = 0;
        xo = 0;
        for (; i < c && n < l->n; i++, n++) {
            Pos* p = (Pos*)nodeTableAt(l->ids[n]);
            p->x = x + xo;
            xo += w;
            p->y = ry;
        }
        yo += h;
    }
}

#pragma use_lmw_stmw off

#pragma use_lmw_stmw on
void rowSpaceIconsEvenly(VO4* o, LL* l) {
    int i;
    Pos* p;
    s16 d;
    int t;
    s8 n;
    for (i = 0; i < l->n; i++) {
        p = (Pos*)nodeTableAt(l->ids[i]);
        n = l->n;
        d = (s16)l->x3c->v50() / (n + 1);
        p->x = (i + 1) * d + l->x3c->v48();
        t = o->vC8();
        p->y = t - o->vCC();
    }
}
#pragma use_lmw_stmw off

}
