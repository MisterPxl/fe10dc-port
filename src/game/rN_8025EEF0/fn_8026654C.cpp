#include "game/names.h"
/* Dictionary relation chart: pulsing frame */
#include "game/rN_8025EEF0/dict.h"
#include "game/rN_8025EEF0/prim2d.h"

struct GXC { u8 r, g, b, a; };

extern "C" {

f32 easeValue(f32 a, f32 b, f32 c, f32 d, int e);
void gfxDepthAddInState(f32 v);
u16** tplGetEntry(void* tex, int i);
u8* textColourGet(int i);
void tplEntryQuadDraw(f32 x, f32 y, f32 x2, f32 y2, f32 a, f32 b, f32 w, f32 h, void* tex, int i, GXC c, int d, int e);

static inline GXC mk(const u8* p, u8 a) { GXC c; c.r = p[0]; c.g = p[1]; c.b = p[2]; c.a = a; return c; }

static inline void Corner(int x, int y, int rot, int alpha) {
        u16* d;
    u16 w;
    u16 h;
    u8* p;
    GXC c;
    void* tex;

#if TARGET_PC   /* resource slot: 32-bit (tplLoadAndBindFlags) */
    tex = ((void*)fe10_p32(*(u32*)(lbl_804CC008->m20)));
#else
    tex = *(void**)lbl_804CC008->m20;
#endif
    d = *tplGetEntry(tex, 0);
    w = d[1];
    h = d[0];
    p = textColourGet(2);
    c.r = p[0];
    c.g = p[1];
    c.b = p[2];
    c.a = alpha;
    tplEntryQuadDraw(x, y, x + w, y + h, 0.0f, 0.0f, w, h, tex, 0, c, 0x11, rot);
}

void relationChartCornersDraw(void) {
    int alpha;
    int n;
    n = 0x18;
    if (lbl_804CC008->m48 == 0) {
        lbl_804CC008->m4A += 1;
        alpha = (int)easeValue(245.0f, 255.0f, lbl_804CC008->m4A, n, 0);
        if (lbl_804CC008->m4A >= 0x18) {
            lbl_804CC008->m48 = 1;
        }
    } else {
        lbl_804CC008->m4A -= 1;
        alpha = (int)easeValue(255.0f, 245.0f, n - lbl_804CC008->m4A, n, 0);
        if (lbl_804CC008->m4A <= 0) {
            lbl_804CC008->m48 = 0;
        }
    }
    gfxDepthAddInState(-6.0f);
    Corner(0, 0, 0, alpha);
    Corner(304, 0, 1, alpha);
    Corner(0, 224, 2, alpha);
    Corner(304, 224, 3, alpha);
    gfxDepthAddInState(6.0f);
}

}
