#include "game/names.h"
/* worldMapDispDraw: world map draw, one label per country. */
#include "game/rF_8017F400/types.h"
extern "C" {
typedef struct TexH { u16 x0, x2; } TexH;
extern void* tplGetEntry(void*, int);
extern u8* textColourGet(int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxSetAlphaScale(int);
extern void gfxSetRgbScale(int);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void tplEntryQuadDraw(void* a, int b, GXColor c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern void gfxDrawBegin(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetQuadRect(f32, f32, f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxSetColourPacked(GXColor);
extern void drawStateQuadFinish(int);
extern void gfxSetQuadCorner1Y(f32);
extern void gfxAppendText(const char*);
extern int widescreenFlagGet(void);
extern int fn_80290DDC(char*, const char*, ...);
typedef struct Ent { u8 x0; s8 x1; s16 x2; s16 x4; s8 x6; u8 x7; } Ent;
#if TARGET_PC
typedef struct GMap { FE10_P32(void) x0; FE10_P32(void) x4; u8 pad8[0xc-8]; u8 xc; u8 padd[0x10-0xd]; f32 x10, x14, x18, x1c, x20, x24; u8 x28; u8 pad29[0x14c-0x29]; Ent ent[9]; u8 pad[0x244-0x194]; f32 x244; } GMap;
#else
typedef struct GMap { void* x0; void* x4; u8 pad8[0xc-8]; u8 xc; u8 padd[0x10-0xd]; f32 x10, x14, x18, x1c, x20, x24; u8 x28; u8 pad29[0x14c-0x29]; Ent ent[9]; u8 pad[0x244-0x194]; f32 x244; } GMap;
#endif
extern void* lbl_804CB908[2];
extern void transformApply2D(f32, f32, f32, f32, f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetQuadCorner0(f32, f32, f32, f32);
extern void gfxSetQuadCorner1(f32, f32, f32, f32);
extern void gfxSetAlpha(int);
#if TARGET_PC
extern void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
extern void drawStateCallbackSet(void*, void*);
#endif
extern void worldMapCurvesDraw(void* p);
extern int textWidthEscaped(const char*, int, f32);
extern char* messageTextResolve(const char*);
static inline void DrawK(GMap* m, Ent* e, int tile, f32 off, f32 w, f32 h, f32 sc) {
    GXColor k = { 0xff, 0xff, 0xff, e->x7 };
    tplEntryQuadDraw(m->x0, tile, k, 0x11, 0, e->x2 + off, e->x4, e->x2 + off + w * sc, e->x4 + h, 0.0f, 0.0f, w, h);
}
void worldMapDispDraw(GMap* m) {
    /*P*/
    Ent* e;
    GMap* q;
    int i;
    u8* c;
    int tile;
    const char* s;
    f32 w;
    f32 h;
/*E*/
    gfxStateBegin();
    transformApply2D(m->x10, m->x14, m->x244, 0.0f, 0.0f, m->x18, m->x1c, 0.0f);
    gfxSetAlphaScale(m->x28);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadSheetTexture(m->x4, 0, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(0.0f, 0.0f, 0.0f, 0.0f);
    gfxSetQuadCorner1(m->x20, m->x24, m->x20, m->x24);
    gfxSetColour(0xff, 0xff, 0xff, 0xff);
    gfxDrawEnd();
    gfxDepthAddInState(-2.0f);
    gfxStateBegin();
    transformApply2D(0.0f, 0.0f, 925.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);
    gfxStateEnd();
    q = m;
    e = m->ent;
    for (i = 0; i < 9; i++, e++, q = (GMap*)((u8*)q + 8)) {
        const char* names[9] = {
            "MS_CHIMEI_CRIMEA", "MS_CHIMEI_GALIA", "MS_CHIMEI_DAYNE", "MS_CHIMEI_BEGNION", "MS_CHIMEI_SERINOS",
            "MS_CHIMEI_KILVAS", "MS_CHIMEI_PHENICIS", "MS_CHIMEI_GOLDOA", "MS_CHIMEI_HATALI",
        };
        GXColor cols[9] = {
            { 0xcf, 0xe7, 0x9a, 0x00 }, { 0x6c, 0x92, 0x62, 0x00 }, { 0xed, 0xc1, 0xbb, 0x00 }, { 0xa2, 0xc5, 0xf6, 0x00 },
            { 0x00, 0x80, 0x80, 0x00 }, { 0x75, 0x71, 0x6b, 0x00 }, { 0x97, 0x74, 0x4e, 0x00 }, { 0xc9, 0xb9, 0xd4, 0x00 },
            { 0x6d, 0x93, 0x83, 0x00 },
        };
        if (q->ent[0].x1 == 0) continue;
        if (!(e->x0 & 1)) {
            TexH** t = (TexH**)tplGetEntry(m->x0, 0x17);
            w = (*t)->x2;
            h = (*t)->x0;
            gfxStateBegin();
            gfxStateLoadSheetTexture(m->x0, 0x17, 0x10);
            gfxStateEnd();
            c = (u8*)&cols[e->x6];
            gfxDrawBegin(1);
            gfxSetQuadRect(e->x2 + 0x24, e->x4 + 0x16, w, h);
            gfxSetColour(c[0], c[1], c[2], e->x7);
            gfxSetAlpha(e->x7);
            gfxDrawEnd();
        }
        gfxDepthAddInState(-1.0f);
        tile = (u16)(e->x6 + 9);
        {
        TexH** t = (TexH**)tplGetEntry(m->x0, tile);
        f32 sc;
        w = (*t)->x2;
        h = (*t)->x0;
        if (widescreenFlagGet()) sc = 0.764f; else sc = 1.0f;
        {
        f32 off = 0.5f * ((1.0f - sc) * w);
        DrawK(m, e, tile, off, w, h, sc);
        }
        }
        if (!(e->x0 & 1)) {
            int tw;
            s = names[e->x6];
            gfxSelectScreenMatrix();
            gfxDrawBegin(5);
            tw = textWidthEscaped(messageTextResolve(s), -1, 0.8f);
            f32 fx = e->x2 + 0x73 - tw / 2; gfxSetQuadPos(fx, e->x4 + 0x1a);
            gfxSetColour(0, 0, 0, e->x7);
            gfxSetQuadCorner1Y(0.8f);
            gfxAppendText(messageTextResolve(s));
            gfxDrawEnd();
        }
        gfxDepthAddInState(1.0f);
    }
    gfxStateBegin();
    gfxStateLoadSheetTexture(m->x0, 0, 0x10);
    gfxStateEnd();
    gfxDrawBegin(0xb);
    drawStateCallbackSet((void*)worldMapCurvesDraw, lbl_804CB908[m->xc]);
    gfxDrawEnd();
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
}
}
