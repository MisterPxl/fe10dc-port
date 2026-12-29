#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

/* translucent panel with a light border */
struct GXColor { u8 r, g, b, a; };
extern "C" {
void gfxStateBegin(void);
void gfxStateLoadTexture(void* tex, int a);
void gfxStateEnd(void);
void gfxDrawBegin(int a);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxSetColourPacked(GXColor c);
void gfxDrawEnd(void);
void gfxSetColour(int r, int g, int b, int a);

struct Col2 { GXColor a; GXColor b; };
static inline void set_c(GXColor c) { gfxSetColourPacked(c); }
static inline void assignC(GXColor& d, GXColor c) { d = c; }
void unitInfoLinkedPreviewBackgroundDraw(int x, int y) {
    Col2 t;
    { GXColor c0 = {0, 0, 0, 0x66}; assignC(t.a, c0); } /* template lbl_804CCD38 */

    int w;
    int h;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    w = 0xde;
    h = 0x3f;
    gfxSetQuadRect(x, y, w, h);
    gfxSetColourPacked(t.a);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y, w, (0.0f));
    gfxSetColour(0xff, 0xff, 0xff, 0x33);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y + 0x40, w, (0.0f));
    gfxSetColour(0xff, 0xff, 0xff, 0x33);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y, (0.0f), h);
    gfxSetColour(0xff, 0xff, 0xff, 0x33);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x + 0xdf, y, (0.0f), h);
    gfxSetColour(0xff, 0xff, 0xff, 0x33);
    gfxDrawEnd();
}
}
