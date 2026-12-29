#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxDepthAdd(f32);
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
int textWidthEscaped(f32, const char*, int);
int textHeightMeasureEscaped(f32, const char*, int);
void textDrawFormattedSized(f32, f32, int, int, int, int, int, const char*, ...);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetColourPacked(C4);
void gfxTextSetOffsetX(int, f32);
void gfxSetQuadCorner1Y(f32);
void gfxSetAlpha(u8);
C4* textColourGet(u8);
void textDrawNumberAligned(int, int, int, int, int);
void fn_80291CEC(int, char*, int);
void scrollListRowFrameDraw(s16, s16, s16, int);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct MV { FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; u8 p3c[0x18]; s16 a54; u8 p56[0x1e]; u8 a74; u8 p75[3]; f32 a78[4]; };
#else
struct MV { void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; u8 p3c[0x18]; s16 a54; u8 p56[0x1e]; u8 a74; u8 p75[3]; f32 a78[4]; };
#endif
static inline int cm(int d) { if (d > 0) return 4; if (d < 0) return 3; return 1; }
void forgeStatRowDraw(MV* o, int i, int x, int y, const char* l, int v, int d) {
    char buf[8];
/*P*/
    int yy;
    int xx;
    int m;
    s16 w;
    int c1;
    int dw;
    int dh;
    f32* fp;
    int t;
    int t2;
    int ty;
/*E*/
    ty = o->a54;
    w = (s16)(o->ix1 - o->ix0) - o->tx * 2;
    ty = (ty - textLineHeightScaled(1.0f, -1)) >> 1;
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    yy = y + ty;
    textDrawFormattedSized(1.0f, 0.0f, (s16)(x + 8), (s16)yy, 0x1d, 1, 0, messageTextResolve(l));
    gfxDrawBegin(5);
    gfxSetColourPacked(*textColourGet(cm(d)));
    gfxTextSetOffsetX(1, 2.0f);
    xx = x + w - 8;
    textDrawNumberAligned(xx, yy, 0, 0, v);
    gfxDrawEnd();
    c1 = 1;
    m = c1 << i;
    if (m & o->a74) {
        gfxStateBegin();
        gfxDepthAdd(-1.0f);
        gfxStateEnd();
        fp = (f32*)((u8*)o + (u8)i * 4);
        fn_80291CEC(v, buf, 10);
        t = textWidthEscaped(fp[0x78 / 4], buf, -1);
        dw = (s16)(t - textWidthEscaped(1.0f, buf, -1));
        t2 = textHeightMeasureEscaped(fp[0x78 / 4], buf, -1);
        dh = (s16)(t2 - textHeightMeasureEscaped(1.0f, buf, -1));
        gfxDrawBegin(5);
        if (d > 0) c1 = 4; else if (d < 0) c1 = 3;
        gfxSetColourPacked(*textColourGet(c1));
        gfxSetQuadCorner1Y(fp[0x78 / 4]);
        gfxSetAlpha(255.99f * (fp[0x78 / 4] - 1.0f));
        textDrawNumberAligned((dw >> 1) + xx, yy - (dh >> 1), 0, 0, v);
        gfxDrawEnd();
        gfxStateBegin();
        gfxDepthAdd(1.0f);
        gfxStateEnd();
        fp[0x78 / 4] -= 0.05f;
        if (fp[0x78 / 4] <= 1.0f) {
            o->a74 &= ~m;
            fp[0x78 / 4] = 1.0f;
        }
    }
    scrollListRowFrameDraw(x, y + o->a54 - 10, w, 0x10);
}
}
