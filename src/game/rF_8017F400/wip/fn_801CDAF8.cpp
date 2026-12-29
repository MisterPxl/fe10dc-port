#include "game/names.h"
/* near misses; take the declarations from ../fn_801CDAF8.cpp */
void effectNameBannerSpawn(const char* s, u32 f, void* parent) {
    int i;
    PS* p;
    int y = 0;
    int z = 0;
    int x = 0;
    if (f & 1) x = 0;
    if (f & 2) x = 0x260;
    if (f & 8) y = 0x50;
    if (f & 4) { y = 0x190; z = 1; }
    if (f) {
        i = 0;
        p = (PS*)effectNodeCreateByNameKeptOnScreen(lbl_8036EA00 + 0x2A, parent);
        p->x60 = i;
        p->x30->x98 = (void*)effectNameBannerBuffersCreate;
        p->x30->x9C = (void*)effectNameBannerUpdate;
        p->x30->xA0 = (void*)effectNameBannerBufferFree;
        strcpy(p->x40, s);
        p->x3A = x;
        p->x3C = y;
        p->x3E = z;
        p->x3F = i;
        p->x34 = 1;
        p->x30->x4 = 4;
        p->x36 = i;
        {
            int yy = p->x3C + i * 0x24;
            int xx = p->x3A;
            Pt a;
            *(int*)&a.x = i; *(int*)&a.y = i; *(int*)&a.z = i;
            a.x = xx;
            a.y = yy;
            {
            Pt b = a;
            Pt c = b;
            effectSetPositionFromVec(p, &c);
            }
        }
        muEffectProcFirstResult((void*)effectNameBannerPushOthers, p);
    }
}

void unitInfoFrameQuadDraw(u8* c, f32 x0, f32 y0, f32 x1, f32 y1) {
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x12);
    gfxStateEnd();
    if (x0 > x1) { f32 ty = y0; f32 tx = x0; x0 = x1; y0 = y1; x1 = tx; y1 = ty; }
    x1 -= x0; y1 -= y0;
    gfxDrawBegin(4);
    gfxSetQuadRect(x0 - 2.4f, y0, 4.8f + x1, y1);
    gfxSetColour(c[0], c[1], c[2], c[3] >> 2);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(4);
    gfxSetQuadRect(x0, y0, x1, y1);
    gfxSetColour(c[0], c[1], c[2], c[3]);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}
