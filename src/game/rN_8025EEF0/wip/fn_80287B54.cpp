#include "game/names.h"
/* NEAR MISS: 9 lines: entry pointer e should be r27, name s r28; declaration order has no effect. */
/* Result report: list body */
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };
struct Ent { u8 id; u8 p1; s16 m2; int v; };
#if TARGET_PC
struct Rep {
    FE10_P32(void) tex;
    FE10_P32(void) bar;
    s16 n;
    u8 padA[2];
    Ent e[0x40];
    f32 pad;
};
#else
struct Rep {
    void* tex;
    void* bar;
    s16 n;
    u8 padA[2];
    Ent e[0x40];
    f32 pad;
};
#endif
struct Rect16 { s16 x, y, w, h; };

extern "C" {

extern Rep* lbl_804CC0D4;
extern s8 lbl_804CC0D8;
extern Rect16 lbl_804CC0E0;
extern char lbl_80373CF0[];
void resultReportScissorSetRect(void* p, void* arg);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxClearStateCallback(void);
void scrollbarSetRect(void* p, int a, int b, int c);
void scrollbarSetScrollRow(void* p, int a);
void scrollbarSetTotalRows(void* p, int a);
void scrollbarSetPageRows(void* p, int a);
void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
#if TARGET_PC   /* the definition takes the colour by value (PPC passed it by reference) */
FE10_PROTO void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);
#define fn_801BC88C(x, y, x2, y2, a, b, w, h, tex, i, c, d, e) tplEntryQuadDraw(x, y, x2, y2, a, b, w, h, tex, i, *(const GXC*)(c), d, e)  /* FE10_PROTO */
#else
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC* c, int d, int e);
#endif
void* chapterDataFind(int a);
void resultReportBannerDraw(f32 x, f32 y);
const char* nameStringBuildSuffix0Alt(void* p);
const char* nameStringBuildSuffix1(void* p);
int textWidthEscaped(const char* s, int a, f32 v);
void textDrawPulsedAt(f32 x, f32 y, int a, const char* s);
void* personRecordById(int a);
const char* personDisplayName(void* p);
void gfxSetColour(int r, int g, int b, int a);
void gfxSetQuadPos(f32 x, f32 y);
void gfxTextSetOffsetXColour(f32 s, int a, u8* c);
void gfxAppendText(const char* s);

static inline f32 frac(f32 v) { return v - (f32)(int)v; }
static inline f32 row(int i, f32 v) { return (f32)i - (v - (f32)(int)v); }
void resultReportListDraw(f32 x, f32 y) {
    char buf[0x10];
/*P*/
    int i;
    const char* s;
    const char* s2;
    Ent* e;
    void* v;
    void* b;
    int k;
    f32 yy;
/*E*/
    b = lbl_804CC0D4->bar;
    scrollbarSetRect(b, (int)(505.0f + x), (int)(86.0f + y), 0x10C);
    { f32 mm = *(f32*)((u8*)lbl_804CC0D4 + 0x210); scrollbarSetScrollRow(b, mm * 28.0f); }
    if (lbl_804CC0D4->n > 0) {
        scrollbarSetTotalRows(b, lbl_804CC0D4->n * 0x1C);
        scrollbarSetPageRows(b, 0xFC);
    } else {
        scrollbarSetTotalRows(b, 0x1C);
        scrollbarSetPageRows(b, 0x1C);
    }
    gfxDepthAddInState(-1.0f);
    {
        u16* d = *tplGetEntry(lbl_804CC0D4->tex, 1);
        f32 h;
        f32 w;
        w = d[1];
        h = d[0];
        {
            GXC t; GXC a;
            const u8* p = textColourGet(1);
            t.r = p[0]; t.g = p[1]; t.b = p[2]; t.a = 0xFF;
            d = *tplGetEntry(lbl_804CC0D4->tex, 1);
            {
                f32 tw = d[1];
                f32 th = d[0];
                *(u32*)&a = *(u32*)&t;
                tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, tw, th, lbl_804CC0D4->tex, 1, &a, 0x11, 0);
            }
        }
    }
    gfxDepthAddInState(-1.0f);
    if (lbl_804CC0D8 == 0) {
        lbl_804CC0E0.x = 0;
        lbl_804CC0E0.y = (int)(95.0f + y);
        lbl_804CC0E0.w = 0x280;
        lbl_804CC0E0.h = 0xFE;
        lbl_804CC0D8 = 1;
    }
    gfxStateBegin();
    gfxSetStateCallback(resultReportScissorSetRect, &lbl_804CC0E0);
    gfxStateEnd();
    for (i = 0; i < 10; i++) {
        k = i + (int)*(f32*)((u8*)lbl_804CC0D4 + 0x210);
        if (k >= lbl_804CC0D4->n) break;
        e = &lbl_804CC0D4->e[k];
        v = chapterDataFind(e->id);
        yy = 28.0f * ((f32)i - frac(*(f32*)((u8*)lbl_804CC0D4 + 0x210))) + (96.0f + y);
        if (i == 0) resultReportBannerDraw(54.0f + x, yy);
        gfxSelectScreenMatrix();
        s = nameStringBuildSuffix0Alt(v);
        textDrawPulsedAt((98.0f + x) - (f32)(textWidthEscaped(s, -1, 1.0f) / 2), 2.0f + yy, 8, s);
        s2 = nameStringBuildSuffix1(v);
        textDrawPulsedAt((160.0f + x) - (f32)(textWidthEscaped(nameStringBuildSuffix1(v), -1, 1.0f) / 2), 2.0f + yy, 8, s2);
        textDrawPulsedAt(220.0f + x, 2.0f + yy, 8, personRecordById(e->m2) != 0 ? personDisplayName(personRecordById(e->m2)) : messageTextResolve(lbl_80373CF0));
        fn_80290DDC(buf, lbl_80373CF0 + 0x12, e->v);
        gfxSelectScreenMatrix();
        gfxDrawBegin(5);
        gfxSetQuadPos((int)(386.0f + x), (int)(2.0f + yy));
        gfxSetColour(0, 0x61, 0, 0xFF);
        gfxTextSetOffsetXColour(2.0f, 1, textColourGet(0x2A));
        gfxAppendText(buf);
        gfxDrawEnd();
        resultReportBannerDraw(54.0f + x, 28.0f + yy);
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxDepthAddInState(2.0f);
}

}
