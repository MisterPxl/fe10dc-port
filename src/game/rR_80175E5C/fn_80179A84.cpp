#include "game/names.h"
/* scrollGaugeDraw: scroll bar of the text panel: positions and steps the two arrows, then draws the track (top, tiled
 * middle, bottom) and the thumb (one piece when shorter than 16, else cap, tiled body, cap). Names guessed. */
#include "game/rR_80175E5C/types.h"
#pragma use_lmw_stmw off
struct Arrow {
    u8 pad0[0x39];
    u8 x39;         /* alpha */
    u8 pad3A[2];
    f32 x3C;        /* x */
    f32 x40;        /* y */
    f32 x44;        /* z */
    u8 pad48[0x54 - 0x48];
    int x54;        /* extra animation steps */
    int x58;
    u8 x5C;
    u8 x5D;         /* shown */
};
#if TARGET_PC
class Bar {
public:
    FE10_P32(void) tex; /* 0x00 */
    f32 x;          /* 0x04 */
    f32 y;          /* 0x08 */
    f32 z;          /* 0x0C */
    s16 len;        /* 0x10 */
    s16 total;      /* 0x12 */
    s16 vis;        /* 0x14 */
    s16 pos;        /* 0x16 */
    s16 prev;       /* 0x18 */
    u8 alpha;       /* 0x1A */
    Color col;        /* 0x1B */
    FE10_P32(Arrow) up; /* 0x20 */
    FE10_P32(Arrow) down; /* 0x24 */ uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 u8 capTile() { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x08); }   u8 bodyTile() { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x0C); }  /* vtable +0xC */
};
#else
class Bar {
public:
    void* tex;      /* 0x00 */
    f32 x;          /* 0x04 */
    f32 y;          /* 0x08 */
    f32 z;          /* 0x0C */
    s16 len;        /* 0x10 */
    s16 total;      /* 0x12 */
    s16 vis;        /* 0x14 */
    s16 pos;        /* 0x16 */
    s16 prev;       /* 0x18 */
    u8 alpha;       /* 0x1A */
    Color col;        /* 0x1B */
    Arrow* up;      /* 0x20 */
    Arrow* down;    /* 0x24 */
    virtual u8 capTile();   /* vtable +0x8 */
    virtual u8 bodyTile();  /* vtable +0xC */
};
#endif
extern "C" {
void scrollArrowsUpdate(Arrow*);
void gfxSetAlphaScale(u8);
void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadSheetTexture(void*, p32arg, int);
#else
void gfxStateLoadSheetTexture(void*, int, int);
#endif
void gfxSetQuadUv(f32, f32, f32, f32);

static inline void ArrowPos(Arrow* a, f32 x, f32 y) {
    a->x3C = x;
    a->x40 = y;
}

void scrollGaugeDraw(Bar* b) {
    int x = (int)b->x;
    int y = (int)b->y;
    int h = b->len;
    if (h < 0x10) {
        return;
    }
    if (b->up) {
        y += 8;
        h -= 0x10;
        if (b->pos <= 0) {
            b->up->x5D = 0;
        } else {
            b->up->x5D = 1;
        }
        if (b->pos + b->vis >= b->total) {
            b->down->x5D = 0;
        } else {
            b->down->x5D = 1;
        }
        ArrowPos(b->up, x + 4, y - 8);
        b->up->x44 = b->z;
        b->up->x39 = b->alpha;
        scrollArrowsUpdate(b->up);
        ArrowPos(b->down, x + 4, y + h + 8);
        b->down->x44 = b->z;
        b->down->x39 = b->alpha;
        scrollArrowsUpdate(b->down);
        if (b->pos < b->prev) {
            Arrow* a = b->up;
            if (a->x5C) {
                a->x54 = 0x1e;
            } else {
                a->x54 = 1;
            }
        }
        if (b->pos > b->prev) {
            Arrow* a = b->down;
            if (a->x5C) {
                a->x54 = 0x1e;
            } else {
                a->x54 = 1;
            }
        }
    }
    gfxSetAlphaScale(b->alpha);
    gfxStateBegin();
    transformSetTranslateScale(x, y, 1.0f + b->z, 1.0f);
    gfxStateLoadSheetTexture(b->tex, 2, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 8.0f, 24.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, h - 0x18, 0.0f, 0.0f, 8.0f, 24.0f);
    gfxQuadFlipV();
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    transformSetTranslateScale(x, y, 1.0f + b->z, 1.0f);
    gfxStateLoadSheetTexture(b->tex, 3, 0x11);
    gfxStateEnd();
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(-4.0f, 24.0f, 0.0f, 0.0f, 16.0f, h - 0x30);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    {
        int off = (h - 0x30) * b->pos / b->total;
        int sz = (h - 0x30) * b->vis / b->total;
        int room = h - 0x30;
        if (off + sz > room) {
            sz = room - sz;
        }
        if (sz < 0x10) {
            if (sz <= 4) {
                sz = 4;
            }
            gfxStateBegin();
            transformSetTranslateScale(x + 2, y + off + 0x18, b->z, 1.0f);
            gfxStateLoadSheetTexture(b->tex, b->bodyTile(), 0x11);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadCorners(0.0f, 0.0f, 8.0f, sz);
            gfxSetQuadUv(0.0f, 0.0f, 8.0f, 24.0f);
            drawStateQuadFinish(0);
            gfxSetColourPacked(b->col);
            gfxDrawEnd();
        } else {
            gfxStateBegin();
            y = y + off + 0x18;
            transformSetTranslateScale(x + 2, y, b->z, 1.0f);
            gfxStateLoadSheetTexture(b->tex, b->capTile(), 0x11);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 8.0f, 8.0f);
            drawStateQuadFinish(0);
            gfxSetColourPacked(b->col);
            gfxDrawEnd();
            gfxStateBegin();
            transformSetTranslateScale(x + 2, y + 8, b->z, 1.0f);
            gfxStateLoadSheetTexture(b->tex, b->bodyTile(), 0x11);
            gfxSetColourPacked(b->col);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadCorners(0.0f, 0.0f, 8.0f, sz - 0x10);
            gfxSetQuadUv(0.0f, 0.0f, 8.0f, 24.0f);
            drawStateQuadFinish(0);
            gfxSetColourPacked(b->col);
            gfxDrawEnd();
            gfxStateBegin();
            transformSetTranslateScale(x + 2, sz + y - 8, b->z, 1.0f);
            gfxStateLoadSheetTexture(b->tex, b->capTile(), 0x11);
            gfxStateEnd();
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 8.0f, 8.0f);
            gfxQuadFlipV();
            drawStateQuadFinish(0);
            gfxSetColourPacked(b->col);
            gfxDrawEnd();
        }
    }
    gfxSetAlphaScale(0xff);
    b->prev = b->pos;
}
}
