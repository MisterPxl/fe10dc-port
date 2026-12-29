#include "game/names.h"
#ifndef RR_TYPES_H
#define RR_TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
typedef int BOOL;
#ifndef NULL
#define NULL 0
#endif

/* Source rectangle of a window-sheet sprite (guessed). */
struct Rect {
    s16 x0, y0, x1, y1;
};
#define RW(r) ((s16)((r).x1 - (r).x0))
#define RH(r) ((s16)((r).y1 - (r).y0))

#if TARGET_PC   /* trivially copyable on the host: by value in a register like the definitions' fe10_rgba
                   (a user copy constructor makes AAPCS64 pass it by address) */
struct Color {
    u8 r, g, b, a;
    Color() {}
    Color(const Color& o) = default;
    Color(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
    Color& operator=(const Color& o) = default;
};
#else
struct Color {
    u8 r, g, b, a;
    Color() {}
    Color(const Color& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
    Color(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
    Color& operator=(const Color& o) {
        if (this != &o) {
            r = o.r;
            g = o.g;
            b = o.b;
            a = o.a;
        }
        return *this;
    }
};
#endif

extern "C" {
/* Prim2D */
void gfxStateBegin();
void gfxStateEnd();
void gfxStateLoadTexture(void* tex, u16 flags);
void gfxStateLoadTextureAndPalette(void* a, void* b, int c, u16 flags);
void gfxDrawBegin(int mode);
void gfxDrawEnd();
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxSetQuadUvRect(f32 u, f32 v, f32 w, f32 h);
void gfxSetQuadCorners(f32 x, f32 y, f32 w, f32 h);
void gfxSetQuadRectOffset(f32 x, f32 y, f32 u, f32 v, f32 w, f32 h);
void gfxQuadFlipU();
void gfxQuadFlipV();
void gfxSetColourPacked(Color c);
void drawStateQuadFinish(int);
void gfxQuadRotateUvBackward();
void gfxQuadRotateUvForward();
void gfxSetVertexColours(Color a, Color b, Color c, Color d);
/* Save/restore of a Prim2D float state. */
void* drawStateMatrixGet(f32* out);
void drawStateMatrixSetDepth(void* p, f32 v);
void gfxDepthAdd(f32 v);

void tplGetTextureObject(void* tex, void* out, int idx);
}
#endif
