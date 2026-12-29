#include "game/names.h"
/* Dictionary list page frame and text lines */
#pragma inline_max_size(4000)
#pragma inline_max_total_size(4000)
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };
struct DRect { s16 x, y, w, h; };

extern "C" {

void gfxDepthAddInState(f32 v);
void gfxSelectScreenMatrix(void);
void* residentSymbolFind(const char* s);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);
const char* personDisplayName(void* u);
void textDrawFormattedSimple(s16 x, s16 y, int a, const char* f, ...);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxClearStateCallback(void);
void captionLabelDraw(int x, int y, int w, int h, int a, int b, int c);
void cursorArrowBounceDraw(int x, int y, int a);
void glossaryScissorSetRect(void* p, void* arg);

extern char lbl_804CC014;
extern DRect lbl_804CC018;

static inline GXC mk(const u8* p) { GXC c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; return c; }

static inline void draw(int i, int x0, int y0, int x1, int y1, int r) {
/*P*/
    u16* d;
    u16 w;
    u16 h;
    void* tex;
    u8* p;
    GXC c;
/*E*/
#if TARGET_PC
    tex = ((void*)fe10_p32(*(u32*)(lbl_804CC004)));
#else
    tex = *(void**)lbl_804CC004;
#endif
    d = *tplGetEntry(tex, i);
    w = d[1];
    h = d[0];
    p = textColourGet(1);
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    tplEntryQuadDraw(x0, y0, x1, y1, 0.0f, 0.0f, w, h, tex, i, c, 0x11, r);
}
static inline void draw2(int i, int x0, int y0, int r) {
/*P*/
    u16* d;
    u16 w;
    u16 h;
    void* tex;
    u8* p;
    GXC c;
/*E*/
#if TARGET_PC
    tex = ((void*)fe10_p32(*(u32*)(lbl_804CC004)));
#else
    tex = *(void**)lbl_804CC004;
#endif
    d = *tplGetEntry(tex, i);
    w = d[1];
    h = d[0];
    p = textColourGet(1);
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    tplEntryQuadDraw(x0, y0, x0 + w, y0 + h, 0.0f, 0.0f, w, h, tex, i, c, 0x11, r);
}

static inline void drawB(int i, int x0, int y0, int x1, int y1, int r, void*& tex, u16& w, u16& h) {
/*P*/
    u16* d;
    u8* p;
    GXC c;
/*E*/
#if TARGET_PC
    tex = ((void*)fe10_p32(*(u32*)(lbl_804CC004)));
#else
    tex = *(void**)lbl_804CC004;
#endif
    d = *tplGetEntry(tex, i);
    w = d[1];
    h = d[0];
    p = textColourGet(1);
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    tplEntryQuadDraw(x0, y0, x1, y1, 0.0f, 0.0f, w, h, tex, i, c, 0x11, r);
}
static inline void draw2B(int i, int x0, int y0, int r, void*& tex, u16& w, u16& h) {
/*P*/
    u16* d;
    u8* p;
    GXC c;
/*E*/
#if TARGET_PC
    tex = ((void*)fe10_p32(*(u32*)(lbl_804CC004)));
#else
    tex = *(void**)lbl_804CC004;
#endif
    d = *tplGetEntry(tex, i);
    w = d[1];
    h = d[0];
    p = textColourGet(1);
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    tplEntryQuadDraw(x0, y0, x0 + w, y0 + h, 0.0f, 0.0f, w, h, tex, i, c, 0x11, r);
}

static inline void sides(int x, int y) {
/*P*/
        u16 w;
        u16 h;
        int ym;
        u16 w2;
        u16 h2;
        void* tex2;
        void* tex;
/*E*/
        ym = y + 0x10;
        drawB(5, x, ym, x + 8, ym + 0xF8, 0, tex, w, h);
        drawB(5, x + 0xB8, ym, x + 0xC0, ym + 0xF8, 1, tex2, w2, h2);
}
static inline void bottom(int x, int y) {
/*P*/
        u16 w;
        u16 w2;
        u16 w3;
        u16 h2;
        u16 h;
        void* tex2;
        u16 h3;
        void* tex;
        void* tex3;
        int ym2;
/*E*/
        ym2 = y + 0x108;
        draw2B(7, x, ym2, 2, tex, w, h);
        drawB(6, x + 0x20, ym2 + 8, x + 0xA0, ym2 + 0x10, 2, tex2, w2, h2);
        draw2B(7, x + 0xA0, ym2, 3, tex3, w3, h3);
}
static inline void lines(int x, int y, DictState* pg, f32 frac, const char*& s) {
/*P*/
    int k;
    DictState* st;
    int i;
    void* u;
/*E*/
    {
        for (i = 0; i < 10; i++) {
            k = (int)pg->f38 + i;
            if (k >= (st = lbl_804CC004)->listCount) break;
            switch (st->page) {
            case 0: {
#if TARGET_PC   /* entries of dictionary.bin: big-endian name pointer at +0 */
                u = residentSymbolFind(((const char*)fe10_p32(fe10_ld32((const void*)st->list[k]))));
#else
                u = residentSymbolFind(*(const char**)st->list[k]);
#endif
                if (u == 0) {
                    s = lbl_80372C90 + 0x213;
                } else {
                    s = personDisplayName(u);
                }
                break;
            }
            case 1:
#if TARGET_PC   /* entries of dictionary.bin: big-endian name pointer at +0 */
                s = ((const char*)fe10_p32(fe10_ld32((const void*)st->list[k])));
#else
                s = *(const char**)st->list[k];
#endif
                break;
            }
            textDrawFormattedSimple(x + 0xC, 28.0f * ((f32)i - frac) + (f32)(y + 0x10), 1, messageTextResolve(s));
        }
    }
}
static inline void inner(int x,int y,const char*& s){
/*P*/
 f32 frac;
 DictState* pg;
/*E*/
    pg = DICT_PAGE(lbl_804CC004, lbl_804CC004->page);
    lbl_804CC018.x = x + 0xB;
    lbl_804CC018.y = y + 9;
    lbl_804CC018.w = 0x96;
    lbl_804CC018.h = 0x105;
    frac = pg->f38 - (f32)(int)pg->f38;
    gfxDepthAddInState(-1.0f);
    draw(8, x, y, x + 0xC7, y + 0x118, 0);
    gfxDepthAddInState(-1.0f);
    draw2(7, x, y, 0);
    draw(6, x + 0x20, y, x + 0xA0, y + 8, 0);
    draw2(7, x + 0xA0, y, 1);
    sides(x, y);
    bottom(x, y);
    gfxDepthAddInState(-1.0f);
    gfxStateBegin();
    gfxSetStateCallback(glossaryScissorSetRect, &lbl_804CC018);
    gfxStateEnd();
    gfxSelectScreenMatrix();
    lines(x, y, pg, frac, s);
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    if (lbl_804CC004->mode == 1) {
        gfxDepthAddInState(-1.0f);
        captionLabelDraw(pg->m2A + 0x50, pg->m2C + 0x10, 0xA0, 0x17, 0x19, 0x4B, 1);
        gfxDepthAddInState(-1.0f);
        cursorArrowBounceDraw(pg->m2A, pg->m2C, 1);
        gfxDepthAddInState(2.0f);
    }
    gfxDepthAddInState(3.0f);
}
void glossaryListBoxDraw(int x, int y) {
    const char* s;
    if (!lbl_804CC014) {
        lbl_804CC014 = 1;
    }
    inner(x,y,s);
}

}
