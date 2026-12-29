#include "game/names.h"
/* rectDrawSolid: ['DIFF rectDrawSolid: 35 of 103 words differ'] */
void rectDrawSolid(RectPart* p) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x10);
    gfxStateEnd();
    gfxDrawBegin(3);
    gfxSetQuadDepth(p->z);
    gfxSetQuadCorners(p->x0, p->y0, p->x1, p->y1);
    drawStateQuadFinish(0);
    {
        u32 c0 = p->c[0].a + (p->c[0].b << 8) + ((p->c[0].r << 24) + (p->c[0].g << 16));
        u32 c1 = p->c[1].a + (p->c[1].b << 8) + ((p->c[1].r << 24) + (p->c[1].g << 16));
        u32 c2 = p->c[2].a + (p->c[2].b << 8) + ((p->c[2].r << 24) + (p->c[2].g << 16));
        u32 c3 = p->c[3].a + (p->c[3].b << 8) + ((p->c[3].r << 24) + (p->c[3].g << 16));
        gfxSetVertexColours(*(Color*)&c0, *(Color*)&c1, *(Color*)&c2, *(Color*)&c3);
    }
    gfxDrawEnd();
}

/* objectFrameChildrenDraw: ['DIFF objectFrameChildrenDraw: 1 of 97 words differ'] */
void objectFrameChildrenDraw(Layout* l, f32 f) {
    u8 m = l->mode;
    if (m == 0) {
        int i;
        for (i = l->n - 1; i >= 0; i--) {
            l->parts[i]->v0C(0xFF);
        }
    } else if (m == 2) {
        int i = f;
        int next = (i + 1) % l->n;
        f32 a = 255.99f * (f - (f32)(int)f);
        if (0.0f != a) {
            l->parts[next]->v0C(256.0f + a);
        }
        l->parts[i]->v0C(0x1FF - (int)a);
    } else if (m == 1) {
        l->parts[(int)f]->v0C(0xFF);
    }
}

/* objectFrameDraw: ['DIFF objectFrameDraw: 28 of 187 words differ'] */
void objectFrameDraw(WinProc* p) {
    f32 z = p->z + p->l->z;
    gfxStateBegin();
    transformApply2D(p->x, p->y, z, p->w, p->h, p->sx, p->sy, p->rot);
    switch (p->l->bF & 7) {
    case 1:
        drawStateWidescreenSqueeze(1);
        break;
    case 2:
        drawStateWidescreenSqueeze(2);
        break;
    case 4:
        drawStateWidescreenSqueeze(3);
        break;
    case 3:
        break;
    }
    gfxSetAlphaScale(p->alpha);
    gfxSetRgbScale(p->b65);
    gfxStateEnd();
    objectFrameChildrenDraw(p->l, p->cur);
    gfxStateBegin();
    gfxSetAlphaScale(0xFF);
    gfxSetRgbScale(0x80);
    gfxStateEnd();
    if (p->fence) {
        gfxStateBegin();
        transformSetTranslateScale(0.0f, 0.0f, 20.0f, 1.0f);
        gfxSetAlphaScale(p->alpha);
        gfxStateLoadSheetTexture(p->fence, 0, 0x11);
        gfxStateEnd();
        FenceDraw();
        gfxStateBegin();
        gfxSetAlphaScale(0xFF);
        gfxSetRgbScale(0x80);
        gfxStateEnd();
    }
}

