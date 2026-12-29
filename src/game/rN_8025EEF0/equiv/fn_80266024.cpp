#include "game/names.h"
/* r20: `regs` (check_regs.py; r20/r21 of tile and t swapped, r19..r22 rotated in the logo block).
   Fixes against the wip draft:
   - tplEntryQuadDraw is declared with its integer arguments first (as in rF: arch, tile, colour, 0x11, flags, floats) and
     the tile fallback is a ternary inside the call, `(u16)(tile == -1 ? t : tile)`; that puts `mr r3,tex` before the
     branch as in the original;
   - REAL BUG in the draft: the last call is gfxDepthAddInState(1.0f), not 0.0f (lbl_804D00C0). */
/* Dictionary relation chart: tiled background */
#include "game/rN_8025EEF0/dict.h"

struct GXC { u8 r, g, b, a; };

extern "C" {

void gfxDepthAddInState(f32 v);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
#if TARGET_PC
FE10_PROTO void tplEntryQuadDraw(void* tex, int i, fe10_rgba, int d, int e, f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_801BC88C(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) tplEntryQuadDraw(a0, a1, *(const fe10_rgba*)(a2), a3, a4, a5, a6, a7, a8, a9, a10, a11, a12)  /* FE10_PROTO */
#else
void tplEntryQuadDraw(void* tex, int i, GXC* c, int d, int e, f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h);
#endif

static inline GXC mk(const u8* p) { GXC c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF; return c; }

static inline void cell(void*& tex, int x, int y, int w, int h, int tile, int t) {
#if TARGET_PC   /* resource slot: 32-bit (tplLoadAndBindFlags) */
    tex = ((void*)fe10_p32(*(u32*)(lbl_804CC008->m20)));
#else
    tex = *(void**)lbl_804CC008->m20;
#endif
    u8* p = textColourGet(1);
    GXC c;
    GXC cc;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    *(u32*)&cc = *(u32*)&c;
    GXC* q = &cc;
    tplEntryQuadDraw(tex, (u16)(tile == -1 ? t : tile), q, 0x11, 0, x, y, x + w, y + h, 0.0f, 0.0f, w, h);
}

static inline void logo(void) {
/*P*/
    u16 w2;
    u16 h2;
    void* tex;
    u16* d;
/*E*/
#if TARGET_PC   /* resource slot: 32-bit (tplLoadAndBindFlags) */
    tex = ((void*)fe10_p32(*(u32*)(lbl_804CC008->m20)));
#else
    tex = *(void**)lbl_804CC008->m20;
#endif
    d = *tplGetEntry(tex, 1);
    w2 = d[1];
    h2 = d[0];
    u8* p = textColourGet(1);
    GXC c;
    GXC c2;
    c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = 0xFF;
    *(u32*)&c2 = *(u32*)&c;
    tplEntryQuadDraw(tex, 1, &c2, 0x11, 0, 1032.0f, 1160.0f, w2 + 0x408, h2 + 0x488, 0.0f, 0.0f, w2, h2);
}

void tiledFrameDraw(void) {
/*P*/
    int i;
    int j;
    int px;
    int py;
    int w;
    int h;
    void* tex;
    int tile;
    int t;
/*E*/
    for (j = 0; j < 12; j++) {
        t = 3;
        if (j % 2 != 0) {
            t = 2;
        }
        for (i = 0; i < 12; i++) {
            px = i * 0x98;
            py = j * 0x70;
            w = 0x98;
            h = 0x70;
            tile = -1;
            if (i == 0 && j == 0) {
                tile = 4;
            } else if (i == 11 && j == 11) {
                tile = 5;
                px = 0x638;
                py = 0x498;
            } else if (i == 11 && j == 10) {
                h = 0x508 - py - h;
            } else if (i == 10 && j == 11) {
                w = 0x6D0 - px - w;
            }
            cell(tex, px, py, w, h, tile, t);
            { int n = 2; if (t == 2) n = 3; t = n; }
        }
    }
    gfxDepthAddInState(-1.0f);
    logo();
    gfxDepthAddInState(1.0f);
}

}
