#include "game/names.h"
/* sellShopSellListBuild, zero-idiom family, round 20 copy: complete self-contained draft, class `other`.
 * Source: wip/r15a/fn_80202344.cpp, improved this round: 374 of 374 instructions (was 373, frame 0x10 too big).
 * Fixes: the header row's v2C takes the 12-byte constant lbl_8038E4B0 {0,0x60,0} by value (was a local
 * initialiser), position set through one setXY inline, v38 takes no argument.
 * Is the mr/li instruction the only difference? NO: besides `li r28,0; mr r31,r28` (original) vs two `li`,
 * this uses one more saved register (_savegpr_25; ix1's constant in r26 instead of r7) and one `neg` is
 * scheduled a slot apart. Functionally equal.
 */
#include "game/rI_801DD7D4/fn_wf.h"
extern "C" {
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void fn_8028BFD8(void*, void*, void*, int, int);
void sellShopRowListInit(void* p);
void scrollListNodesFreeDtor(void* p, void* arg);
void* memset(void*, int, u32);
extern u8 lbl_8038E548[], lbl_8038CED8[], lbl_8038E518[], lbl_8038E4E8[];
extern char lbl_8036FBC0[];
extern u8 lbl_803CAB38[];
int gameDataHasConvoy(void*);
void* convoyListForCurrentArmy(void);
void talkOpenById(void*, void*);
void* menuObjectSpawn(const char*, void*);
void rectFadeProcSpawnIn(void*, int);
struct Z8 { u8 v; };
void sellShopRowListMergeSort(void*, Z8*);
}
struct El { void f(); u8 p[0xc]; };
typedef void (El::*MF)();
struct FnE { MF f; };
extern "C" MF lbl_8038E4A4;
static inline void forEach(El* b, El* e, FnE f) {
    while (b != e) {
        (b->*f.f)();
        b++;
    }
}
struct W2 { u32 a, b; };
struct W3 { W2 ab; u32 c; };
extern "C" W3 lbl_803741A8;
struct T3 { int a, b, c; };
#if TARGET_PC
class VA { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C(T3 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0); } };
#else
class VA { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(T3); };
#endif
#if TARGET_PC
class VL { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C(void* a0, void* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C, a0, a1); } };
#else
class VL { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(void*, void*); };
#endif
#if TARGET_PC
struct BB { WF w; int a40; LN l44; int x4c; u8 x50, x51, x52; f32 x54; u8 x58[0x10]; u8 x68[0x10]; u8 p78[2]; s16 x7a, x7c, x7e; f32 x80; s16 x84, x86; El arr[8]; u8 pe8[8]; int xf0; u8 pf4[4]; FE10_P32(WF) xf8; };
#else
struct BB { WF w; int a40; LN l44; int x4c; u8 x50, x51, x52; f32 x54; u8 x58[0x10]; u8 x68[0x10]; u8 p78[2]; s16 x7a, x7c, x7e; f32 x80; s16 x84, x86; El arr[8]; u8 pe8[8]; int xf0; u8 pf4[4]; WF* xf8; };
#endif
struct Nw { WF w; int a40; W3 a44; };
struct Unit { u8 p[0xe8]; Unit* next; u8 p2[0x1bc - 0xec]; struct Item { int x0; u8 p4[0x24]; } it[7]; };
#if TARGET_PC
struct Ctx { FE10_P32(void) x0; u8 p4[0x2c]; int x30; };
#else
struct Ctx { void* x0; u8 p4[0x2c]; int x30; };
#endif
#if TARGET_PC
struct Sc { u8 p[0x40]; FE10_P32(BB) x40; u8 p44[4]; FE10_P32(Ctx) x48; FE10_P32(void) x4c; };
#else
struct Sc { u8 p[0x40]; BB* x40; u8 p44[4]; Ctx* x48; void* x4c; };
#endif
static inline void setXr(WF* w, s16 x) { w->x1 = x + (s16)(w->x1 - w->x0); w->x0 = x; }
static inline void setYr(WF* w, s16 y) { w->y1 = y + (s16)(w->y1 - w->y0); w->y0 = y; }
static inline int hgt(WF* w) { return (s16)(w->y1 - w->y0); }
static inline void setXY(WF* w, s16 x, s16 y) { setXr(w, x); setYr(w, y); }
extern "C" T3 lbl_8038E4B0;
#if TARGET_PC
class VM38 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } };
#else
class VM38 { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); };
#endif
struct ZC { u8 c; ZC() { c = 0; } };
static inline BB* mkB() {
    BB* b = (BB*)fn_80079150(0xfc);
    if (b) {
        gInit((G40*)b, 0xe0, 0x63, 0x238, 0x125, 0x158, 0xc2, 0x1f4, 0x10);
        b->w.vt = lbl_8038E548;
        b->x4c = 0;
        b->x50 = 0;
        b->x51 = 1;
        b->x52 = 0;
        b->x54 = 0.5f;
        b->x7a = -0x8000;
        b->x7c = -0x8000;
        b->x7e = 0;
        b->x80 = 0.0f;
        b->x84 = 0;
        b->x86 = 0;
        fn_8028BFD8(b->arr, sellShopRowListInit, scrollListNodesFreeDtor, 0xc, 8);
        b->xf0 = 0;
        memset(b->x58, 0, 0x10);
        memset(b->x68, 0, 0x10);
        {
            FnE g;
            g.f = lbl_8038E4A4;
            forEach(&b->arr[0], &b->arr[8], g);
        }
        b->w.vt = lbl_8038CED8;
        ((Lst*)b)->v2C();
        {
            Nw* n = (Nw*)fn_80079150(0x50);
            if (n) {
                s16 a = b->w.a26;
                wfInit(&n->w, 0, 0, 0x154, 0x20, 0x154, 0x20, a, 0x10);
                n->w.vt = lbl_8038E518;
                n->a40 = 0;
                n->a44 = lbl_803741A8;
                n->w.vt = lbl_8038E4E8;
            }
            b->xf8 = &n->w;
        }
        {
            WF* w = b->xf8;
            setXY(w, -b->w.ix0, 4 - hgt(w));
            b->xf8->x1 = b->xf8->x0 + (s16)(b->w.x1 - b->w.x0);
            b->xf8->flags |= 0x10;
            ((VA*)b->xf8)->v2C(lbl_8038E4B0);
            uiWindowAddChild(b, b->xf8);
            b->w.tx = 0x12;
            b->w.ty = 8;
            b->x7e = 6;
        }
    }
    return b;
}
extern "C" void sellShopSellListBuild(Sc* o) {
    BB* b = mkB();
    o->x40 = b;
    if (b) b->w.rc++;
    o->x40->w.id = 0;
    o->x40->w.a28 = 8;
    {
        VL* l = (VL*)o->x40;
        for (Unit* u = (Unit*)((void**)lbl_804CB814)[0]; u; u = u->next) {
            Unit::Item* it = u->it;
            for (int i = 0; i < 7; i++, it++) {
                if (it == 0 || it->x0 == 0) break;
                l->v4C(it, u);
            }
        }
    }
    {
        VL* l = (VL*)o->x40;
        for (Unit* u = (Unit*)((void**)lbl_804CB814)[0xf]; u; u = u->next) {
            Unit::Item* it = u->it;
            for (int i = 0; i < 7; i++, it++) {
                if (it == 0 || it->x0 == 0) break;
                l->v4C(it, u);
            }
        }
    }
    if (gameDataHasConvoy(lbl_803CAB38)) {
        int* c = (int*)convoyListForCurrentArmy();
        VL* l = (VL*)o->x40;
        int k = 0;
        for (int i = 0; i < c[0]; i++) {
            Unit::Item* it = (Unit::Item*)((u8*)c[1] + k);
            if (it && it->x0) l->v4C(it, 0);
            k += 0x28;
        }
    }
    {
        BB* q = o->x40;
        int i = 0;
        while (1) { ZC e; sellShopRowListMergeSort((u8*)q + i * 0xc + 0x88, (Z8*)&e); if (++i == 8) break; }
    }
    o->x40->x51 = 0;
    ((VM38*)o->x40)->v38();
    uiSlideTaskInsertEntry(o, o->x40);
    talkOpenById(o->x48->x0, o);
    o->x4c = menuObjectSpawn(lbl_8036FBC0 + 0xc, o);
    rectFadeProcSpawnIn(o->x4c, 0xc);
    {
    int s = o->x48->x30;
    void* w = uiTaskWindowFindById(o, -0x1000, 0);
    if (w) *(int*)((u8*)w + 0x64) = s;
    }
}
