#include "game/names.h"
/* NEAR MISS: 11 words. String base should be lowest in both branches (r29, r28), and c2 r31. Pool-string literals give the same registers. */
/* Result report window draw */
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };

extern "C" {

#if TARGET_PC
struct Rep {
    FE10_P32(void) tex;
    FE10_P32(void) win;
    s16 m8;
    u8 padA[0x21C - 0xA];
    char text[1];
};
#else
struct Rep {
    void* tex;
    void* win;
    s16 m8;
    u8 padA[0x21C - 0xA];
    char text[1];
};
#endif
extern Rep* lbl_804CC0D4;
extern char lbl_80373CF0[];
void pathBuildLanguage(const char* a, const char* b, char* out);
void tplLoadAndBind(void* p, void* q);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
#if TARGET_PC   /* the definition takes the colour by value (PPC passed it by reference) */
FE10_PROTO void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);
#define fn_801BC88C(x, y, x2, y2, a, b, w, h, tex, i, c, d, e) tplEntryQuadDraw(x, y, x2, y2, a, b, w, h, tex, i, *(const GXC*)(c), d, e)  /* FE10_PROTO */
#else
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC* c, int d, int e);
#endif
void gfxDepthAddInState(f32 v);
void resultReportListDraw(f32 a, f32 b);
const char* controlGlyphB(void);
const char* controlGlyphPlus(void);
void textDrawWithShadowThunk(char* s, int a, int b, int c);
void scrollGaugeDraw(void* w);

static inline void bg(f32 x, f32 y) {
    GXC c;
    GXC t;
    u16* d = *tplGetEntry(lbl_804CC0D4->tex, 0);
    f32 h;
    f32 w;
    u8* p;
    w = d[1];
    h = d[0];
    p = textColourGet(1);
    c.r = p[0];
    c.g = p[1];
    c.b = p[2];
    c.a = 0xFF;
    d = *tplGetEntry(lbl_804CC0D4->tex, 0);
    {
        f32 w2 = d[1];
        f32 h2 = d[0];
        *(u32*)&t = *(u32*)&c;
        tplEntryQuadDraw(x, y, x + w, y + h, x, y, w2, h2, lbl_804CC0D4->tex, 0, &t, 0x11, 0);
    }
}

void resultReportDraw(void) {
    char name[0x60];
    pathBuildLanguage(lbl_80373CF0 + 0x16, lbl_80373CF0 + 0x37, name);
    if (fileTableIsReady(name) == 0) {
        return;
    }
    if (lbl_804CC0D4->tex == 0) {
        tplLoadAndBind(lbl_804CC0D4, name);
    }
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, 100.0f, 1.0f);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
    bg(0.0f, 0.0f);
    resultReportListDraw(20.0f, 16.0f);
    gfxDepthAddInState(-0.5f);
    {
/*P*/
    const char* b2;
    const char* a2;
    const char* s2;
    const char* c2;
    const char* s;
    const char* a;
/*E*/
    if (lbl_804CC0D4->m8 < 9) {
        s = lbl_80373CF0;
        a = messageTextResolve(s + 0x41);
        fn_80290DDC(lbl_804CC0D4->text, s + 0x3C, controlGlyphB(), a);
    } else {
        s2 = lbl_80373CF0;
        a2 = messageTextResolve(s2 + 0x41);
        b2 = controlGlyphB();
        c2 = messageTextResolve(s2 + 0x5F);
        fn_80290DDC(lbl_804CC0D4->text, s2 + 0x55, controlGlyphPlus(), c2, b2, a2);
    }
    }
    textDrawWithShadowThunk(lbl_804CC0D4->text, 0xFF, 0xFF, 0);
    gfxDepthAddInState(0.5f);
    scrollGaugeDraw(lbl_804CC0D4->win);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}

}
