#include "game/names.h"
/* video.cpp: draw the screen position / width adjust menu. Names guessed. */
#include "game/rJ_800799AC/types.h"

struct C4 { u8 r, g, b, a; };
struct Tex { u8 d[0x20]; };
struct TexWH { Tex tex; u16 w, h; };
#if TARGET_PC
struct AdjProc {
    u8 pad[0x30];
    FE10_P32(void) img;      /* 0x30 */
    u8 dirty;       FE10_P32(void) arrow[3]; /* 0x38 */
};
#else
struct AdjProc {
    u8 pad[0x30];
    void* img;      /* 0x30 */
    u8 dirty;       /* 0x34 */
    void* arrow[3]; /* 0x38 */
};
#endif

extern "C" {
extern s8 lbl_804CB600;
extern s8 lbl_804CB601;
extern s8 lbl_804CA3D4;
extern char lbl_803814C0[], lbl_803814B0[], lbl_803814A4[], lbl_80381498[], lbl_80381484[];
extern char lbl_80381438[], lbl_8038144C[], lbl_80381460[], lbl_80381474[];
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxStateLoadTexture(void*, int);
void gfxDrawBegin(int);
#if TARGET_PC
void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSet(void*, void*);
#endif
void gfxDrawEnd(void);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetAlphaScale(int);
void tplGetTextureObject(void*, Tex*, int);
u16 fn_80305DF8(Tex*);
u16 fn_80305E0C(Tex*);
void gfxSetQuadRect(f32, f32, f32, f32);
void gfxDepthAdd(f32);
const char* messageTextResolve(const char*);
int fn_80290DDC(char*, const char*, ...);
int textWidthEscaped(f32, const char*, int);
void textDrawFormattedSized(f32 a, f32 b, s16 x, s16 y, u8 c, int d, int e, const char* fmt, ...);
void gfxSetQuadPos(f32, f32);
void gfxSetColourPacked(C4);
void gfxAppendText(const char*);
void textDrawFormattedSimple(int, int, int, const char*, ...);
void textDrawWithShadowThunk(char*, int, int, int);
void scrollArrowsUpdate(void*);
void scrollArrowPositionSet(void*, int, int);
const char* controlGlyphBar(void);
const char* controlGlyphMinus(void);
const char* controlGlyphLowerL(void);
const char* controlGlyphB(void);
const char* controlGlyphX(void);
const char* controlGlyphA(void);
void screenAdjustRecordUpdate(void);

void screenAdjustDraw(AdjProc* p) {
    TexWH t;
    char buf[0x80];
    int w;
    int v;
    int y;
    int i;
    if (p->dirty) {
        gfxStateBegin();
        gfxStateLoadTexture(0, 0x410);
        gfxStateEnd();
        gfxDrawBegin(0xb);
        drawStateCallbackSet(screenAdjustRecordUpdate, 0);
        gfxDrawEnd();
        p->dirty = 0;
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 10.0f, 1.0f);
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
    tplGetTextureObject(p->img, &t.tex, 0);
    t.w = fn_80305DF8(&t.tex);
    t.h = fn_80305E0C(&t.tex);
    gfxStateBegin();
    gfxStateLoadTexture(&t.tex, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(0.0f, 0.0f, t.w, t.h);
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateEnd();
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    fn_80290DDC(buf, "%s", messageTextResolve(lbl_803814C0));
    w = textWidthEscaped(0.75f, buf, -1);
    textDrawFormattedSized(0.75f, 0.0f, 0x130 - w / 2, 0x44, 1, 0, 0, buf);
    fn_80290DDC(buf, "%s", messageTextResolve(lbl_803814B0));
    gfxDrawBegin(5);
    w = textWidthEscaped(1.0f, buf, -1);
    gfxSetQuadPos(0x130 - w / 2, 114.0f);
    {
        C4 c = {0xFF, 0xBC, 0x75, 0xFF};
        gfxSetColourPacked(c);
    }
    gfxAppendText(buf);
    gfxDrawEnd();
    fn_80290DDC(buf, "%s %s", controlGlyphBar(), messageTextResolve(lbl_803814A4));
    textDrawFormattedSimple(0x6d, 0xa4, 1, buf);
    v = (s8)*(u8*)&lbl_804CB601;
    if (v == 0) {
        fn_80290DDC(buf, " %2d", v);
    } else if (-v < 0) {
        fn_80290DDC(buf, "-%2d", v);
    } else {
        fn_80290DDC(buf, "+%2d", -v);
    }
    textDrawFormattedSimple(0x1c8, 0xa4, 1, buf);
    fn_80290DDC(buf, "%s %s", controlGlyphMinus(), messageTextResolve(lbl_80381498));
    textDrawFormattedSimple(0x6d, 0xe4, 1, buf);
    v = (s8)*(u8*)&lbl_804CB600;
    if (v == 0) {
        fn_80290DDC(buf, " %2d", v);
    } else if (v < 0) {
        fn_80290DDC(buf, "-%2d", -v);
    } else {
        fn_80290DDC(buf, "+%2d", v);
    }
    textDrawFormattedSimple(0x1c8, 0xe4, 1, buf);
    fn_80290DDC(buf, "%s %s", controlGlyphLowerL(), messageTextResolve(lbl_80381484));
    textDrawFormattedSimple(0x6d, 0x124, 1, buf);
    v = lbl_804CA3D4 - 0x40;
    if (v == 0) {
        fn_80290DDC(buf, " %2d", v);
    } else if (v < 0) {
        fn_80290DDC(buf, "-%2d", -v);
    } else {
        fn_80290DDC(buf, "+%2d", v);
    }
    textDrawFormattedSimple(0x1c8, 0x124, 1, buf);
    fn_80290DDC(buf, lbl_80381474, controlGlyphA(), messageTextResolve(lbl_80381460), controlGlyphX(),
                messageTextResolve(lbl_8038144C), controlGlyphB(), messageTextResolve(lbl_80381438));
    textDrawWithShadowThunk(buf, 0xff, 0xff, 0);
    for (i = 0, y = 0xb1; i < 3; i++, y += 0x40) {
        scrollArrowsUpdate(p->arrow[i]);
        scrollArrowPositionSet(p->arrow[i], 0x19a, y);
    }
}
}
