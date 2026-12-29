#include "game/names.h"
/* reinforceMenuRowDraw: near miss, 4 of 82 words differ. Depends on types and helpers from ../fn_8002468C.cpp; goes there in address order. */
void reinforceMenuRowDraw(VP0* self, WinA* a, WinB* b) {
    s32 tw;
    s32 w;
    s32 h;
    w = a->p3C->v50();
    h = (0x1F - textLineHeightScaled(-1, 1.0f)) >> 1;
    tw = textWidthEscaped(b->p34->v18(b), -1, 1.0f);
    menuLineHighlightIconsDraw(0, b->s32, b->b38);
    self->v50(a);
    gfxDrawBegin(5);
    gfxSetQuadPos(((s16)w - tw) >> 1, h + b->s32);
    self->v54(b);
    gfxTextSetOffsetX(1, 2.0f);
    gfxAppendText(b->p34->v18(b));
    gfxDrawEnd();
}
