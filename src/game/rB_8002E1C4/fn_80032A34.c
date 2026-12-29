#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

extern void* lbl_804CB58C;     /* UI texture archive */

typedef struct TexObj { u8 data[0x20]; } TexObj;
typedef struct Tex { TexObj tex; u16 w; u16 h; } Tex;
void gfxDepthAddScoped(f32 a);
void tplGetTextureObject(void* arc, TexObj* tex, u16 id);
u16 fn_80305DF8(TexObj* tex); /* GXGetTexObjWidth */
u16 fn_80305E0C(TexObj* tex); /* GXGetTexObjHeight */
void gfxStateBegin(void);
void gfxStateLoadTexture(TexObj* tex, int a);
void gfxStateEnd(void);
void gfxDrawBegin(int a);
void gfxSetQuadRect(f32 x, f32 y, f32 w, f32 h);
void gfxDrawEnd(void);

/* draw weapon-advantage arrow icon */
void unitInfoCardBiorhythmIconDraw(int kind, int x, int y)
{
    int id;
    Tex t;
    switch (kind) {
    case 0: id = 0x30; break;
    case 1: id = 0x31; break;
    case 2: id = -1; break;
    case 3: id = 0x32; break;
    case 4: id = 0x33; break;
    }
    if (id < 0) return;
    gfxDepthAddScoped((-1.0f));
    tplGetTextureObject(lbl_804CB58C, &t.tex, id);
    t.w = fn_80305DF8(&t.tex);
    t.h = fn_80305E0C(&t.tex);
    gfxStateBegin();
    gfxStateLoadTexture(&t.tex, 0x10);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRect(x + 0xd8, y + ((0x1c - t.h) >> 1), t.w, t.h);
    gfxDrawEnd();
    gfxDepthAddScoped((1.0f));
}
