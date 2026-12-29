#include "game/names.h"
/* trialResultDrawTitle (title bars and caption): 103/105 words. Only "lwz r0; extsh r3,r0" versus the original
   "lwz r3; extsh r3,r3" on the x argument differs. */
void trialResultDrawTitle(PData* d) {
    int b = 0x4A;
    int a = 0x12;
    gfxDepthAddInState(-1.0f);
    gfxStateBegin();
    gfxStateLoadSheetTexture(d->x10, 1, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(304.0f, a, 0.0f, 0.0f);
    gfxSetQuadCorner1(608.0f, b, 304.0f, 56.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(1);
    gfxSetQuadCorner0(0.0f, a, 304.0f, 0.0f);
    gfxSetQuadCorner1(304.0f, b, 0.0f, 56.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDepthAddInState(-1.0f);
    gfxSelectScreenMatrix();
    {
        const char* t = messageTextResolve(lbl_8036D68C + 0x1BD);
        f32 w = textWidthEscaped(t, -1, 1.2f);
        s16 x = 304.0f - 0.5f * w;
        textDrawFormattedSized(1.2f, 0.0f, x, 0x1E, 2, 0, 0, t);
    }
    gfxDepthAddInState(2.0f);
}

