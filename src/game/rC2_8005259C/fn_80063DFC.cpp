#include "game/names.h"
/* Exact (round m13): tradeScreenDraw, draw routine of the two-column item exchange screen (object O made by mapMenuTradeOpen).
   All locals flat at the top (order found by hill climb), the second column uses its own u/j/q/jt locals,
   alpha passed as (u8)(255.99f * t). */
extern "C" {
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef float f32;
struct Slot { s16 x, y; u8 item[0x28]; u8 enabled, pad[3]; };
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; void* a; void* b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; void* child;
};
extern Slot lbl_803CB4D0[2][7];
extern u8 lbl_8041EB20[];
f32 easeValue(f32 a, f32 b, f32 c, f32 d, int e);
void captionPanelDraw(void* p);
void gfxStateBegin(void);
void gfxStateEnd(void);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetAlphaScale(u8);
void gfxDepthAdd(f32);
void listFrameDrawWithHp(void*, int, int);
void windowFrameDrawThunk(int, int, int, int, int, int);
void* unitItemUseGateWithPrecheck(void*, void*);
void itemRowDrawInfoPanel(void*, void*, int, int);
int helpWindowIsOpen(void*);
void cursorArrowBounceDraw(int, int, int);
void cursorArrowDraw(int, int);
void captionLabelDraw(int, int, int, int, int, int, int);

/* The step count 5 is a local so that 1.0f / 5 is computed at run time, as in the original. */
static inline f32 frac(int cur) { int total = 5; return 1.0f / total * cur; }
static inline void setZ(f32 z) { gfxStateBegin(); gfxDepthAdd(z); gfxStateEnd(); }
static inline void setTint(f32 r, f32 t) {
    gfxStateBegin();
    transformSetTranslateScale(r, 52.0f, 120.0f, 1.0f);
    gfxSetAlphaScale((u8)(255.99f * t));
    gfxStateEnd();
}

void tradeScreenDraw(O* o) {
        u8* it;
    s16 sx;
    s16 sy;
    u8* jt;
    int j;
    f32 t;
    void* v;
    int n;
    void* u;
    Slot* q;
    Slot* p;
    int i;
    n = o->state + 1;
    switch (o->phase) {
    case 0: t = 1.0f; break;
    case 1: t = frac(5 - n); break;
    case 2: t = frac(n); break;
    default: t = 0.0f; break;
    }
    easeValue(0.0f, 1.0f, t, 1.0f, 5);
    if (o->x42 == 1) {
        captionPanelDraw(o->child);
    }
    setTint(308.0f, t);
    u = o->b;
    listFrameDrawWithHp(u, 0, 0);
    windowFrameDrawThunk(0xc, 0x69, 0x10a, 0xdc, 0, o->x45);
    setZ(-1.0f);
    for (i = 0, p = lbl_803CB4D0[1]; i < 7; i++, p++) {
        it = p->item;
        if (*(void**)it) {
            itemRowDrawInfoPanel(it, unitItemUseGateWithPrecheck(u, *(void**)it), p->x - 0x12a, p->y);
        }
    }
    setTint(10.0f, t);
    v = o->a;
    listFrameDrawWithHp(v, 0, 0);
    windowFrameDrawThunk(0xc, 0x69, 0x10a, 0xdc, 0, o->x45);
    setZ(-1.0f);
    for (j = 0, q = lbl_803CB4D0[0]; j < 7; j++, q++) {
        jt = q->item;
        if (*(void**)jt) {
            itemRowDrawInfoPanel(jt, unitItemUseGateWithPrecheck(v, *(void**)jt), q->x, q->y);
        }
    }
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
    if (o->phase == 0) {
        setZ(-1.0f);
        if (o->x38 < 0) {
            o->x38 = lbl_803CB4D0[o->side][o->index].x;
            o->x3a = lbl_803CB4D0[o->side][o->index].y;
        } else {
            o->x38 = (o->x38 + lbl_803CB4D0[o->side][o->index].x) / 2;
            o->x3a = (o->x3a + lbl_803CB4D0[o->side][o->index].y) / 2;
        }
        sx = lbl_803CB4D0[o->oldSide][o->oldIndex].x;
        sy = lbl_803CB4D0[o->oldSide][o->oldIndex].y;
        setZ(-5.0f);
        cursorArrowBounceDraw(o->x38, o->x3a, helpWindowIsOpen(lbl_8041EB20) == 0);
        setZ(5.0f);
        if (o->flag == 1) {
            cursorArrowDraw(sx, sy);
            setZ(1.0f);
            captionLabelDraw(sx + 0x75, sy + 0xd, 0xef, 0x18, 0x19, 0x4b, 0);
            setZ(-1.0f);
        }
        setZ(1.0f);
        captionLabelDraw(lbl_803CB4D0[o->side][o->index].x + 0x75, o->x3a + 0xd, 0xef, 0x18, 0x19, 0x4b, 1);
        setZ(-1.0f);
    }
}
}
