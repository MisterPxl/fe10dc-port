#include "game/names.h"
/* NEAR MISS: 5 words. off should be r29 and the hoisted lis of recordRoomScissorMainAlt r28; only those two swapped. */
/* Scrolling list: row backgrounds and whole screen */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxQuadFlipU(void);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4* c);
#endif
void recordRoomScissorMain(void*);
void recordRoomScissorMainAlt(void*);
void recordRoomScissorTop(void*);
void recordRoomScissorBottom(void*);
void entryTextRowDraw(void* e);

#if TARGET_PC
struct Rows {
    u8 pad[0x34];
    FE10_P32(void) tex;
    u8 pad38[4];
    u16 x;
    s16 y;
    u8 pad40[0xC];
    FE10_P32(u8) list;
    int count;
};
#else
struct Rows {
    u8 pad[0x34];
    void* tex;
    u8 pad38[4];
    u16 x;
    s16 y;
    u8 pad40[0xC];
    u8* list;
    int count;
};
#endif

static inline void cb(void* f) { if (f != 0) { gfxSetStateCallback(f, 0); } }

#define TEX1(tt, i, fl) do { tt = p->tex; gfxStateBegin(); gfxStateLoadSheetTexture(tt, i, fl); gfxSetAlphaScale(0xFF); gfxStateEnd(); } while (0)

void warRecordRowsDraw(Rows* p) {
/*P*/
    int off;
    u16 x;
    u8* end;
    void* t1;
    void* t2;
    int ix;
    void* t3;
    u16 y;
    u8* e;
    void* t5;
    void* t4;
/*E*/
    e = p->list;
    end = e + p->count * 8;
    off = 0;
    for (; e != end; e += 8, off += 0x4C) {
        x = p->x;
        y = p->y + off;
        if (y + 0x4C >= 0x18 && y <= 0x1A8) {
            gfxStateBegin();
            transformSetTranslateScale(x, y, 400.0f, 1.0f);
            gfxStateEnd();
            TEX1(t1, 3, 0x11);
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 440.0f, 56.0f);
            drawStateQuadFinish(0);
            gfxDrawEnd();
            TEX1(t2, 3, 0x11);
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(168.0f, 6.0f, 0.0f, 0.0f, 440.0f, 56.0f);
            gfxQuadFlipU();
            drawStateQuadFinish(0);
            gfxDrawEnd();
            {
                if (widescreenFlagGet() != 0 || (s8)saveSystemBlockAddress()[0x1BC8] == 0) {
                    ix = 0x74;
                } else {
                    ix = 0x7A;
                }
                TEX1(t3, 4, 0x11);
                gfxDrawBegin(1);
                gfxSetQuadRectOffset(ix, 10.0f, 0.0f, 0.0f, 10.0f, 19.0f);
            }
            drawStateQuadFinish(0);
            gfxDrawEnd();
            TEX1(t4, 5, 1);
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(283.0f, 37.0f, 0.0f, 0.0f, 48.0f, 13.0f);
            drawStateQuadFinish(2);
            gfxDrawEnd();
            TEX1(t5, 6, 1);
            gfxDrawBegin(1);
            gfxSetQuadRectOffset(407.0f, 37.0f, 0.0f, 0.0f, 40.0f, 13.0f);
            drawStateQuadFinish(2);
            gfxDrawEnd();
            gfxStateBegin();
            transformSetTranslateScale(x, y, 350.0f, 1.0f);
            gfxStateLoadTexture(0, 0x13);
            gfxSetStateCallback((void*)recordRoomScissorMainAlt, 0);
            gfxStateEnd();
            entryTextRowDraw(e);
        }
    }
}

}
