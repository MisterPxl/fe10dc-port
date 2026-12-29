#include "game/names.h"
/* Dictionary relation chart: background frame */
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };
#if TARGET_PC
struct DS { FE10_P32(void) tex; int mode; int page; u8 padC[0xC]; s16 m18; };
#else
struct DS { void* tex; int mode; int page; u8 padC[0xC]; s16 m18; };
#endif

extern "C" {

extern DS* lbl_804CC004;
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
#if TARGET_PC   /* the definition (rF fn_801BC88C.cpp) takes the colour by value; EABI passed it by address */
#ifndef FE10_BC88C_BYVAL
#define FE10_BC88C_BYVAL
FE10_PROTO void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);
#define fn_801BC88C(x, y, x2, y2, a, b, w, h, tex, i, c, d, e) tplEntryQuadDraw(x, y, x2, y2, a, b, w, h, tex, i, *(const GXC*)(c), d, e)  /* FE10_PROTO */
#endif
#else
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC* c, int d, int e);
#endif
void gfxDepthAddInState(f32 v);

static inline void spr(int i, f32 x, f32 y, int ix, int iy) {
    GXC t0; GXC a0;
    u32 w; u32 h; void* tx;
    u16* d;
    const u8* p;
    tx = lbl_804CC004->tex;
    d = *tplGetEntry(tx, i);
    w = d[1];
    h = d[0];
    p = textColourGet(1);
    t0.r = p[0]; t0.g = p[1]; t0.b = p[2]; t0.a = 0xFF;
    *(u32*)&a0 = *(u32*)&t0;
    tplEntryQuadDraw(x, y, (int)(w + ix), (int)(h + iy), 0.0f, 0.0f, w, h, tx, i, &a0, 0x11, 0);
}

void windowFramePiecesDraw(void) {
    spr(0, 0.0f, 0.0f, 0, 0);
    gfxDepthAddInState(-0.5f);
    switch (lbl_804CC004->mode) {
    case 0:
        if (lbl_804CC004->m18 == 0) spr(1, 230.0f, 24.0f, 0xE6, 0x18);
        if (lbl_804CC004->m18 == 1) spr(2, 230.0f, 24.0f, 0xE6, 0x18);
        break;
    case 1:
        if (lbl_804CC004->m18 == 0 && lbl_804CC004->page < 7) spr(3, 230.0f, 256.0f, 0xE6, 0x100);
        break;
    }
    gfxDepthAddInState(-0.5f);
    spr(4, 0.0f, 15.0f, 0, 0xF);
    gfxDepthAddInState(1.0f);
}

}
