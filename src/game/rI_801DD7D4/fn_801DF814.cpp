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

typedef struct GXColor { u8 r, g, b, a; } GXColor;
void* nodeTableAt(int);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxSetRgbScale(int);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxDepthAdd(f32);
int textLineHeightScaled(int, f32);
#if TARGET_PC
FE10_PROTO int textWidthEscaped(p32arg, int, f32);
FE10_PROTO int textHeightMeasureEscaped(p32arg, int, f32);
#else
int textWidthEscaped(int, int, f32);
int textHeightMeasureEscaped(int, int, f32);
#endif
void cursorArrowBounceDraw(int, int, int);
void captionLabelDraw(int, int, int, int, int, int, int);
GXColor* textColourGet(int);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(GXColor*);
#endif
void gfxTextSetOffsetX(int, f32);
void gfxTextSetOffsetY(int, f32);
void gfxTextSetOffsetXColour(int, GXColor*, f32);
#if TARGET_PC
FE10_PROTO void gfxAppendText(p32arg);
#else
void gfxAppendText(int);
#endif
void gfxDrawEnd(void);
void gfxDrawBegin(int);
void gfxSetQuadPos(f32, f32);
#if TARGET_PC
FE10_PROTO void messageTextResolve(p32arg);
#else
void messageTextResolve(int);
#endif
void askWindowAltRuleDraw(int, int, int);
void actionStateSet(void*, int);
#if TARGET_PC
FE10_PROTO void soundSfxStart(p32arg, f32);
#else
void soundSfxStart(int, f32);
#endif
void fn_80079210(void*);
extern char lbl_803CA870[];

#if TARGET_PC
typedef struct Ent { u8 pad[0x30]; s16 x; s16 y; FE10_P32(VO0) x34; u8 pad38; u8 x39; } Ent;
#else
typedef struct Ent { u8 pad[0x30]; s16 x; s16 y; VO0* x34; u8 pad38; u8 x39; } Ent;
#endif
#if TARGET_PC
typedef struct List {
    u8 pad0[0x2d];
    u8 x2d;
    u8 x2e;
    u8 pad2f[0x38 - 0x2f];
    s16 x38;
    s16 x3a;
    FE10_P32(VO4) x3c;
    u8 ids[0x64];
    s8 n;
    u8 pada5;
    s8 sel;
} List;
#else
typedef struct List {
    u8 pad0[0x2d];
    u8 x2d;
    u8 x2e;
    u8 pad2f[0x38 - 0x2f];
    s16 x38;
    s16 x3a;
    VO4* x3c;
    u8 ids[0x64];
    s8 n;
    u8 pada5;
    s8 sel;
} List;
#endif
class Scr : public VO4 {
public:
    u8 pad[0x24 - 8];
    u8 x24;
};

void askWindowDrawCursor(Scr* o, List* l) {
    s16 h;
    s16 w;
    s16 x;
    s16 y;
    Ent* p;
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): this menu's labels are centred on the entry x */
    {
        extern void fe10_mouse_menu_centered(void);
        fe10_mouse_menu_centered();
    }
#endif
    p = (Ent*)nodeTableAt(l->ids[l->sel]);
    x = p->x;
    y = p->y;
    h = textLineHeightScaled(-1, 1.0f);
    w = textWidthEscaped(p->x34->v0C(), -1, 1.0f);
    x -= w / 2;
    if (l->x38 < 0 || l->x3a < 0) {
        l->x38 = x;
        l->x3a = y;
    } else {
        l->x38 = (l->x38 + x) / 2;
        l->x3a = (l->x3a + y) / 2;
    }
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    {
        int d = (s16)o->vCC() - h;
        f32 m = 0.5f * d;
        cursorArrowBounceDraw(l->x38, l->x3a + m, 1);
    }
    if (o->x24 != 0) {
        int a = o->v58();
        int b = o->v5C();
        gfxStateBegin();
        gfxDepthAdd(1.5f);
        gfxStateEnd();
        captionLabelDraw(l->x38 + (w >> 1), l->x3a + ((s16)b >> 1), (s16)a, 0x18, 0x19, 0x4c, !(l->x2d || l->x2e));
        gfxStateBegin();
        gfxDepthAdd(-1.5f);
        gfxStateEnd();
    }
}

int askWindowRowState(void) { return 0; }

void answerItemCaption(u8* o) { messageTextResolve(*(int*)(o + 8)); }

typedef struct Ent2 { u8 pad[0x30]; s16 x; s16 y; u8 pad34[5]; u8 x39; } Ent2;
#if TARGET_PC
typedef struct L3 { u8 pad[0x3c]; FE10_P32(VO4) x3c; } L3;
#else
typedef struct L3 { u8 pad[0x3c]; VO4* x3c; } L3;
#endif

void answerItemDraw(VO0* o, L3* a, Ent2* b) {
    f32 x = b->x;
    f32 y = b->y;
    u8 c;
    VO4* w;
    if (b->x39 == 0) {
        c = o->v64();
    } else {
        c = 0;
    }
    w = a->x3c;
    x -= textWidthEscaped(o->v0C(), -1, 1.0f) / 2;
    {
        int yy = (s16)w->vCC();
        y += (yy - textHeightMeasureEscaped(o->v0C(), -1, 1.0f)) / 2;
    }
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    gfxDrawBegin(5);
    gfxSetQuadPos(x, y);
    {
        GXColor col = *textColourGet(c);
        gfxSetColourPacked(&col);
    }
    if ((u8)o->v70(1)) {
        gfxTextSetOffsetX(1, 2.0f);
    } else if ((u8)o->v70(2)) {
        gfxTextSetOffsetY(1, 1.0f);
    } else if ((u8)o->v70(4)) {
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
    }
    gfxAppendText(o->v0C());
    gfxDrawEnd();
}

void windowDrawDepthShifted(VO4* o R4_ARG) {
#if TARGET_PC   /* the Wii code leaves the caller's r4 in place: the method draws with it */
    fe10_vcall_vt<int>(o, o->fe10_vt, 0x94, r4arg);
#else
    o->v94();
#endif
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

int askWindowYesNoCaptionHeight(void) { return 0x20; }
int askWindowYesNoPanelWidth(void) { return 0x1c; }
int askWindowYesNoFrameHeight(void) { return 0x1c; }
int askWindowYesNoCloseCue(void) { return 0; }
int askWindowYesNoOpenCue(void) { return 0; }

void* askWindowYesNoDestroy(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void menuLabelDrawCentred(VO0* o, L3* a, Ent2* b) {
    f32 x = b->x;
    f32 y = b->y;
    u8 c;
    VO4* w;
    if (b->x39 == 0) {
        c = o->v64();
    } else {
        c = 0;
    }
    w = a->x3c;
    x -= textWidthEscaped(o->v0C(), 2, 1.0f) / 2;
    {
        int yy = (s16)w->vCC();
        y += (yy - textHeightMeasureEscaped(o->v0C(), 2, 1.0f)) / 2;
    }
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    gfxDrawBegin(6);
    gfxSetQuadPos(x, y);
    {
        GXColor col = *textColourGet(c);
        gfxSetColourPacked(&col);
    }
    if ((u8)o->v70(1)) {
        gfxTextSetOffsetX(1, 2.0f);
    } else if ((u8)o->v70(2)) {
        gfxTextSetOffsetY(1, 1.0f);
    } else if ((u8)o->v70(4)) {
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
    }
    gfxAppendText(o->v0C());
    gfxDrawEnd();
}

#if TARGET_PC
typedef struct St2 { u8 pad[0x38]; u8 x38; u8 x39; u8 pad3a[2]; FE10_P32(VO4) x3c; } St2;
#else
typedef struct St2 { u8 pad[0x38]; u8 x38; u8 x39; u8 pad3a[2]; VO4* x3c; } St2;
#endif

int askNoTextSelect(void* o, St2* a, St2* s) {
    if (s->x39 == 2) return 0x10;
    actionStateSet(lbl_803CA870, 0x80);
    if (a->x3c->vAC() != 0) {
        soundSfxStart(a->x3c->vAC(), 0.0f);
    }
    return 5;
}

int askYesTextSelect(void* o, St2* a, St2* s) {
    if (s->x39 == 2) return 0x10;
    actionStateSet(lbl_803CA870, 0x81);
    if (a->x3c->vA8() != 0) {
        soundSfxStart(a->x3c->vA8(), 0.0f);
    }
    return 5;
}

void askWindowAltDrawFrame(VO4* o R4_ARG) {
#if TARGET_PC   /* the Wii code leaves the caller's r4 in place: the method draws with it */
    fe10_vcall_vt<int>(o, o->fe10_vt, 0x94, r4arg);
#else
    o->v94();
#endif
    askWindowAltRuleDraw(0, 0, 0x10);
}

int askWindowAltCaptionHeight(void) { return 0x1c; }
int askWindowAltPanelWidth(void) { return 0x62; }
int askWindowAltFrameHeight(void) { return 0x38; }

}
