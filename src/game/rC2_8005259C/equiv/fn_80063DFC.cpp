#include "game/names.h"
/* EQUIVALENT (regs, round 19b): tradeScreenDraw, draw routine of the two-column item exchange screen (object O made by mapMenuTradeOpen). */
extern "C" {
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef float f32;
struct Slot { s16 x, y; u8 item[0x28]; u8 enabled, pad[3]; };
#if TARGET_PC
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; FE10_P32(void) a; FE10_P32(void) b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; FE10_P32(void) child;
};
#else
struct O {
    u8 pad[0x28]; s16 state; u8 p2a[6]; void* a; void* b; s16 x38, x3a;
    s8 side, index, oldSide, oldIndex; u8 flag, phase, x42, mode, filter, x45, p46[2]; void* child;
};
#endif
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
#if TARGET_PC
FE10_PROTO void itemRowDrawInfoPanel(void*, ptr32<const void>, int, int);
#else
void itemRowDrawInfoPanel(void*, void*, int, int);
#endif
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
    gfxSetAlphaScale((int)(255.99f * t));
    gfxStateEnd();
}

void tradeScreenDraw(O* o) {
    f32 t;
    int n = o->state + 1;
    void* u;
    Slot* p;
    int i;
    s16 sx, sy;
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
        u8* it = p->item;
#if TARGET_PC
        if (((void*)fe10_p32(*(uint32_t*)(it))))
#else
        if (*(void**)it)
#endif
        {
#if TARGET_PC
            itemRowDrawInfoPanel(it, unitItemUseGateWithPrecheck(u, ((void*)fe10_p32(*(uint32_t*)(it)))), p->x - 0x12a, p->y);
#else
            itemRowDrawInfoPanel(it, unitItemUseGateWithPrecheck(u, *(void**)it), p->x - 0x12a, p->y);
#endif
        }
    }
    setTint(10.0f, t);
    u = o->a;
    listFrameDrawWithHp(u, 0, 0);
    windowFrameDrawThunk(0xc, 0x69, 0x10a, 0xdc, 0, o->x45);
    setZ(-1.0f);
    for (i = 0, p = lbl_803CB4D0[0]; i < 7; i++, p++) {
        u8* it = p->item;
#if TARGET_PC
        if (((void*)fe10_p32(*(uint32_t*)(it))))
#else
        if (*(void**)it)
#endif
        {
#if TARGET_PC
            itemRowDrawInfoPanel(it, unitItemUseGateWithPrecheck(u, ((void*)fe10_p32(*(uint32_t*)(it)))), p->x, p->y);
#else
            itemRowDrawInfoPanel(it, unitItemUseGateWithPrecheck(u, *(void**)it), p->x, p->y);
#endif
        }
    }
    gfxStateBegin();
    gfxSetAlphaScale(0xff);
    gfxStateEnd();
    if (o->phase == 0) {
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the cursor goes to the slot under the mouse
                    (only slots the d-pad could reach: enabled), like the input handler tradePickDestinationInput */
        {
            extern int fe10_mouse_point(float* x, float* y, const float* m60);
            extern void fe10_mouse_confirm(void);
            extern f32* drawStateMatrixGet(f32*);
            extern char lbl_8037F914[];
            extern void soundSfxStart(const char*, f32);
            extern void helpWindowShowItem(void*, void*, f32, f32);
            extern void helpWindowClose(void*);
            float mx, my;
            int mr = fe10_mouse_point(&mx, &my, drawStateMatrixGet(0));
            int ts = -1, ti = -1;
            if (mr) {
                int row = lbl_803CB4D0[0][1].y - lbl_803CB4D0[0][0].y;
                if (row <= 0) row = 22;
                for (int sd = 0; sd < 2; sd++)
                    for (int k = 0; k < 7; k++) {
                        Slot* q = &lbl_803CB4D0[sd][k];
                        if (mx >= q->x - 40 && mx < q->x + 250 && my >= q->y && my < q->y + row) ts = sd, ti = k;
                    }
            }
            if (ts >= 0 && lbl_803CB4D0[ts][ti].enabled) {
                if (ts != o->side || ti != o->index) {
                    o->side = ts;
                    o->index = ti;
                    soundSfxStart(lbl_8037F914, 0.0f);
                    if (helpWindowIsOpen(lbl_8041EB20)) {   /* item help open: follow the cursor */
                        Slot* q = &lbl_803CB4D0[ts][ti];
                        if (*(unsigned int*)q->item) helpWindowShowItem(lbl_8041EB20, q->item, q->x, q->y + 0x28);
                        else helpWindowClose(lbl_8041EB20);
                    }
                }
                if (mr == 2) fe10_mouse_confirm();   /* a click on a slot: Confirm there */
            }
        }
#endif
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
