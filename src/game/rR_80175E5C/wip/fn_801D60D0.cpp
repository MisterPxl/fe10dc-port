#include "game/names.h"
/* frameBandDrawTall: 14 of 190 words differ */
void frameBandDrawTall(int x, int y, int fl, Rect* src, const Color* g, int flip) {
    gfxStateBegin();
    gfxStateLoadTexture(0, fl | 2);
    gfxStateEnd();
    Color c0 = g[0];
    Color c1 = g[1];
    Color c2 = g[2];
    Color c3 = g[3];
    gfxDrawBegin(3);
    gfxSetQuadRect(x, y, (s16)(src->x1 - src->x0), (s16)(src->y1 - src->y0));
    if (flip & 1) {
        gfxQuadFlipU();
        Swap(c0, c1);
    }
    if (flip & 2) {
        gfxQuadFlipV();
        Swap(c2, c3);
    }
    drawStateQuadFinish(0);
    if (flip & 0x100) gfxQuadRotateUvBackward();
    if (flip & 0x200) gfxQuadRotateUvForward();
    gfxSetVertexColours(c0, c1, c2, c3);
    gfxDrawEnd();
}

