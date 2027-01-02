#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* fileMenuDrawRankPrompt: difficulty select window draw. */
#include "game/rF_8017F400/types.h"
extern "C" {
#if TARGET_PC
typedef struct DEnt { s16 flags; s16 x2; s16 x4; s16 x6; s16 x8; s16 xa; s16 xc; u8 pade[0x1a-0xe]; s16 x1a; f32 x1c; FE10_P32(void) x20; FE10_P32(void) x24; } DEnt;
#else
typedef struct DEnt { s16 flags; s16 x2; s16 x4; s16 x6; s16 x8; s16 xa; s16 xc; u8 pade[0x1a-0xe]; s16 x1a; f32 x1c; void* x20; void* x24; } DEnt;
#endif
typedef struct TexH { u16 x0, x2; } TexH;
typedef struct Sys { u8 pad[0x20]; u32 x20; } Sys;
/* Hard (third choice) is drawn grey until a game was cleared on Normal (system flags +0x20
   bit 2). The mod menu's "Unlock Hard" (rules.unlock_hard, port/rvl-extra/gameplay.cpp)
   lifts the lock without touching the save. */
#if TARGET_PC
extern int fe10_unlock_hard(void);
#define HARD_LOCKED(s) (!((s)->x20 & 4) && !fe10_unlock_hard())
#else
#define HARD_LOCKED(s) (!((s)->x20 & 4))
#endif
extern void* lbl_804CB92C;
extern char lbl_80388874[];
extern void* tplGetEntry(void*, int);
extern u8* textColourGet(int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
extern void gfxDepthAddInState(f32);
extern void gfxSelectScreenMatrix(void);
extern void tplEntryQuadDraw(void* a, int b, GXColor c, int d, u32 fl, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8);
extern int textWidthEscaped(const char*, int, f32);
extern void textDrawFormattedSimple(s16, s16, int, const char*, ...);
extern char* messageTextResolve(const char*);
extern Sys* saveSystemBlockAddress(void);
extern void gfxDrawBegin(int);
extern void gfxDrawEnd(void);
extern void gfxSetQuadPos(f32, f32);
extern void gfxSetColour(int, int, int, int);
extern void gfxSetColourPacked(GXColor);
extern void gfxTextSetOffsetXColour(int, void*, f32);
extern void gfxAppendText(const char*);
extern void* memcpy(void*, const void*, u32);
extern void rankPromptFrameDraw(int, int, int, int);
extern void scrollArrowPositionSet(void*, int, int);
extern void scrollArrowsUpdate(void*);
static inline GXColor mk(const u8* p, u8 a) { GXColor c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = a; return c; }
static inline void DrawC(void* arch, int tile, GXColor c, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    TexH** t = (TexH**)tplGetEntry(arch, tile);
    f32 tw = (*t)->x2, th = (*t)->x0;
    tplEntryQuadDraw(lbl_804CB92C, tile, c, 0x11, fl, x, y, x + w, y + h, 0.0f, 0.0f, tw, th);
}
static inline void Sprite2(int col, u8 alpha, int tile, u32 fl, f32 x, f32 y, f32 w, f32 h) {
    DrawC(lbl_804CB92C, tile, mk(textColourGet(col), alpha), fl, x, y, w, h);
}
void fileMenuDrawRankPrompt(DEnt* e) {
    /*P*/
    Sys* sys;
    f32 w;
    f32 h;
    f32 hw;
    f32 hh;
    int tw;
    int cnt;
    int i;
    char* p;
    char* start;
    char* dst;
    int n;
    char* s;
    char* s2;
    int tw2;
    int j;
/*E*/
    char lines[7][0x41];
    w = 416.0f;
    h = 343.0f;
    hw = 0.5f * w;
    hh = 0.5f * h;
    sys = saveSystemBlockAddress();
    if (!(e->flags & 1)) return;
#if TARGET_PC
    fe10_menu_begin(e, e, FE10_FILE_RANK);
#endif
    gfxStateBegin();
    transformSetTranslateScale(e->x6 + hw, e->x8 + hh, 120.0f, e->x1c);
    gfxStateEnd();
    gfxDepthAddInState(-9.0f);
    Sprite2(1, 0xFF, 0x14, 0, -hw, -hh, w, h);
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    s = messageTextResolve(lbl_80388874);
    tw = textWidthEscaped(s, -1, 1.0f);
    {f32 q = tw/2; int x = 208.0f + -hw - q; textDrawFormattedSimple(x, 30.0f + -hh, 8, s);}
    {
    const char* t[3] = { "FM_NORMAL", "FM_HARD", "FM_MANIAC" };
    for (i = 0; i < 3; i++) {
        s2 = messageTextResolve(t[i]);
        gfxDrawBegin(5);
        tw2 = textWidthEscaped(s2, -1, 1.0f);
        {f32 m = tw2/2; gfxSetQuadPos(85.0f + -hw + i*0x73 - m, 80.0f + -hh);}
        if (i == 2 && HARD_LOCKED(sys)) gfxSetColour(0x5a, 0x50, 0x40, 0xff);
        else gfxSetColourPacked(*(GXColor*)textColourGet(8));
        gfxTextSetOffsetXColour(1, textColourGet(0x2a), 1.0f);
        gfxAppendText(s2);
        gfxDrawEnd();
    }
    }
    {
    const char* t2[3] = { "FM_NORMAL_EX", "FM_HARD_EX", "FM_MANIAC_EX" };
    p = messageTextResolve(t2[e->x1a]);
    start = p;
    dst = lines[0];
    n = 0;
    cnt = 0;
    for (;;) {
        if (*p == 0 || *p == '\n') {
            if (n > 0) memcpy(dst, start, n);
            dst[n] = 0;
            dst += 0x41;
            cnt++;
            if (*p == 0) break;
            p++;
            n = 0;
            start = p;
        } else {
            p++;
            n++;
        }
    }
    }
    for (j = 0; j < cnt; j++) {
        textDrawFormattedSimple(40.0f + -hw, 140.0f + -hh + j * 24, 8, lines[j]);
    }
    gfxDepthAddInState(10.0f);
    if (e->x2 == 3) {
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 120.0f, 1.0f);
        gfxStateEnd();
        gfxDepthAddInState(-11.0f);
        rankPromptFrameDraw(e->xa - 0x37, e->xc - 0xe, 0x6e, 0x1c);
        gfxDepthAddInState(11.0f);
        scrollArrowPositionSet(e->x20, e->xa - 0x37, e->xc);
        scrollArrowPositionSet(e->x24, e->xa + 0x37, e->xc);
        scrollArrowsUpdate(e->x20);
        scrollArrowsUpdate(e->x24);
    }
#if TARGET_PC
    fe10_menu_end();
#endif
}
}
