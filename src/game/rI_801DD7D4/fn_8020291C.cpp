#include "game/names.h"
#include "game/rI_801DD7D4/fn_wf.h"
extern "C" {
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
extern u8 lbl_8038E0A8[];
}
struct XY { s16 x, y; };
#if TARGET_PC
struct LN2 { FE10_P32(LN2) prev; FE10_P32(LN2) next; int val[2]; };
#else
struct LN2 { LN2* prev; LN2* next; int val[2]; };
#endif
#if TARGET_PC
struct RG { int size; FE10_P32(LN2) prev; FE10_P32(LN2) next; };
#else
struct RG { int size; LN2* prev; LN2* next; };
#endif
#if TARGET_PC
struct W { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
struct W { virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual int v34(); };
#endif
struct SS { u8 p[0x68]; s16 cur[12]; u8 p80[8]; RG l[12]; };
struct Ctx { u8 p[0x28]; int x28; };
#if TARGET_PC
struct Sc { u8 p[0x40]; FE10_P32(W) x40; u8 p44[4]; FE10_P32(Ctx) x48; };
#else
struct Sc { u8 p[0x40]; W* x40; u8 p44[4]; Ctx* x48; };
#endif
struct G48 { WF w; int a40; int a44; };
static inline LN2* adv(LN2* p, s16 n) {
    if (n >= 0) {
        for (s16 k = n; k > 0; k--) p = p->next;
    } else {
        for (s16 k = n; k < 0; k++) p = p->prev;
    }
    return p;
}
static inline int* curVal(W* b) {
    int i = b->v34();
    SS* s = (SS*)b;
    s16* c = &s->cur[i];
    RG* r = &s->l[i];
    if (r->size == 0) return 0;
    return adv(r->next, *c)->val;
}
static inline void setXb(void* o, void* w, s16 x, int f) { s16 yy = ((WF*)w)->y0; XY t; t.x = x; t.y = yy; uiSlideTaskCreateModeB(o, w, &t, f); }
extern "C" void sellShopListSlideIn(Sc* o) {
    G48* g;
    W* b = (W*)uiTaskWindowFindById(o, 0, 0);
    if (b == 0) {
        b = o->x40;
        uiSlideTaskInsertEntry(o, b);
    }
    if (((WF*)b)->x0 != 0xe0) setXb(o, b, 0xe0, 0);
    if (uiTaskWindowFindById(o, 2, 0) == 0) {
        g = (G48*)fn_80079150(0x48);
        if (g) {
            wfInit(&g->w, 0x144, 0x130, 0x284, 0x190, 0x140, 0x60, 0x1f4, 0x10);
            g->w.vt = lbl_8038E0A8;
            g->a40 = 0;
            g->a44 = 0;
            ((Lst*)g)->v2C();
        }
        g->w.id = 2;
        g->w.a28 = 8;
        if (curVal(b)) {
            g->a40 = curVal(b)[1];
            g->a44 = curVal(b)[0];
        }
        uiSlideTaskInsertEntry(o, g);
        setXb(o, g, 0xf0, 0);
    }
    uiSlideTaskMoveEntryToEnd(o, b);
    {
    int s = o->x48->x28;
    void* w = uiTaskWindowFindById(o, -0x1000, 0);
    if (w) *(int*)((u8*)w + 0x64) = s;
    }
}
