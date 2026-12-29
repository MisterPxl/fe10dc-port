#include "game/names.h"
/* unitInfoLinkedPreviewBackgroundDraw: size 0x268 vs 0x278 - original keeps two stack copies of the colour
 * (0xc and 0x10) plus a by-value temp at 0x8; we only get one copy. */
#include "game/rB_8002E1C4/types.h"

typedef struct GXColor { u8 r, g, b, a; } GXColor;
extern GXColor lbl_804CCD38; /* {0, 0, 0, 0x66} */
extern const f32 lbl_804CCCF4; /* 0.0f */
void gfxStateBegin(void);
void gfxStateLoadTexture(void* tex, int a);
void gfxStateEnd(void);
void gfxDrawBegin(int a);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxSetColourPacked(GXColor c);
void gfxDrawEnd(void);
void gfxSetColour(int r, int g, int b, int a);

static inline void set_color(GXColor c) { gfxSetColourPacked(c); }

/* translucent panel with a light border */
void unitInfoLinkedPreviewBackgroundDraw(int x, int y)
{
    int w;
    int h;
/*V*/
/*V*/
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    w = 0xde;
    h = 0x3f;
    gfxSetQuadRect(x, y, w, h);
    set_color(c);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y, w, lbl_804CCCF4);
    gfxSetColour(0xff, 0xff, 0xff, 0x33);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y + 0x40, w, lbl_804CCCF4);
    gfxSetColour(0xff, 0xff, 0xff, 0x33);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x, y, lbl_804CCCF4, h);
    gfxSetColour(0xff, 0xff, 0xff, 0x33);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x + 0xdf, y, lbl_804CCCF4, h);
    gfxSetColour(0xff, 0xff, 0xff, 0x33);
    gfxDrawEnd();
}
