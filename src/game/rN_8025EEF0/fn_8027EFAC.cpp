#include "game/names.h"
/* Scrolling list: screen draw and auto scroll */
#include "game/rN_8025EEF0/prim2d.h"

struct C4 { u8 r, g, b, a; };

extern "C" {

#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void* f, void* a);
#endif
void gfxClearStateCallback(void);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4* c);
#endif
void recordRoomScissorMain(void*);
void recordRoomScissorTop(void*);
void recordRoomScissorBottom(void*);

#if TARGET_PC
struct Rows {
    u8 pad[0x34];
    FE10_P32(void) tex;
    u8 pad38[4];
    u16 x;
    s16 y;
    s16 wait;
    u8 div;
    s8 step;
    u8 pad44[2];
    u8 cnt;
};
#else
struct Rows {
    u8 pad[0x34];
    void* tex;
    u8 pad38[4];
    u16 x;
    s16 y;
    s16 wait;
    u8 div;
    s8 step;
    u8 pad44[2];
    u8 cnt;
};
#endif

void warRecordRowsDraw(Rows* p);

static const C4 k0 = {0, 0, 0, 0xFF};
static const C4 k1 = {0, 0, 0, 0xFF};

static inline void cb(void (*f)(void*)) { if (f != 0) { gfxSetStateCallback((void*)f, 0); } }

static inline void tex1(void* tex, int i, int fl, void (*f)(void*)) {
    gfxStateBegin();
    gfxStateLoadSheetTexture(tex, i, fl);
    gfxSetAlphaScale(0xFF);
    cb(f);
    gfxStateEnd();
}
static inline void tex2(void* tex, int i) {
    gfxStateBegin();
    gfxStateLoadSheetTexture(tex, i, 0x11);
    gfxSetAlphaScale(0xFF);
    gfxStateEnd();
}
static inline void pos(f32 z) {
    gfxStateBegin();
    transformSetTranslateScale(0.0f, 0.0f, z, 1.0f);
    gfxStateEnd();
}
static inline void col(C4 c) { gfxSetColourPacked(&c); }

static inline void col0(C4 c) { col(c); }

void procWarRecordDraw(Rows* p) {
    pos(500.0f);
    tex1(p->tex, 0, 1, recordRoomScissorMain);
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 24.0f, 0.0f, 0.0f, 608.0f, 400.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    warRecordRowsDraw(p);
    pos(300.0f);
    tex1(p->tex, 0, 1, recordRoomScissorTop);
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 608.0f, 24.0f);
    col0(k0);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    tex2(p->tex, 1);
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 24.0f, 0.0f, 0.0f, 608.0f, 80.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    tex1(p->tex, 0, 1, recordRoomScissorBottom);
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 424.0f, 0.0f, 0.0f, 608.0f, 24.0f);
    col(k1);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    tex2(p->tex, 2);
    gfxDrawBegin(1);
    gfxSetQuadRectOffset(0.0f, 400.0f, 0.0f, 0.0f, 608.0f, 24.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    if (p->wait > 0) {
        p->wait--;
    } else if (p->div > p->cnt) {
        p->cnt++;
    } else {
        p->cnt = 0;
        p->y -= p->step;
    }
}

}
