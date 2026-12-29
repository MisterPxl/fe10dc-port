#include "game/names.h"
/* tradeScreenOpen, zero-idiom family, round 20 copy: complete self-contained draft, class `other`.
 * Source: wip/r18i/fn_801F4850.cpp, improved this round: 925 of 925 instructions (was 917).
 * Fix (a real bug of the round 18 draft): lbl_8038D720 is not a pointer-to-member constant copied dead to
 * the stack; it is a 12-byte constant {0,0x60,0} passed BY VALUE to the header child's v2C (the draft
 * called v2C with no argument). The older header comment below is superseded on that point.
 * Is the mr/li instruction the only difference? NO: besides `li r28,0; mr r31,r28` (original) vs `li; li`,
 * one `neg` is scheduled a slot apart and the `li`/`lfs`/`addi` constants of the 0x48 info-box
 * constructor are materialised in another order (the stores are in the original order). Functionally equal.
 */
/* WIP (round 18): class `other`, 917 of 925 instructions, 42 masked diff lines. Left:
   - zero idiom before the rowListMergeSort loop (`li r28,0; lwz; mr r31,r28` vs our three `li`);
   - a dead 12-byte copy of lbl_8038D720 (a pointer-to-member constant, vtable slot 0x60) to the stack
     before the header child's v2C call, which our each0(MF(...)) drops entirely;
   - `li` scheduling in the 0x48 info-box constructor and one `lha` in setPos. */
/* tradeScreenOpen: builds the three widgets of an item-list screen (a 0x7c selector, the 0x13c
   twelve-list item box with its 0x50 header child, and the 0x48 detail box), then fills the
   item box from the two unit lists and the convoy. */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
void gridCursorToCellScrolling(void*, int);
void tradePairHasItems(void* p, void* arg);
void outfitItemUsable(void* p, void* arg);
void outfitScrollListInit(void*);
void outfitScrollListNodesFreeDtor(void*, int);
void fn_8028BFD8(void*, void*, void*, u32, u32);
void* memset(void*, int, u32);
int reinforceProcIsRunning(void);
int skillTableHasName(void*, void*);
u32* itemSlotAttrsPtr(void*);
int gameDataHasConvoy(void*);
int* convoyListForCurrentArmy(void);
void rowListMergeSort(void*, void*);
extern u8* lbl_803CA870[];
extern u8 lbl_803CAB38[];
extern void* lbl_804CA4E8;
extern u8 lbl_8038CDE8[], lbl_8038DD34[], lbl_8038DCD0[], lbl_8038DCA0[], lbl_8038DC70[], lbl_8038DC40[];
struct T3 { int a[3]; };
extern T3 lbl_803741A8;
}
#if TARGET_PC
struct El { int size; FE10_P32(void) prev; FE10_P32(void) next; void clear(); };
#else
struct El { int size; void* prev; void* next; void clear(); };
#endif
typedef void (El::*PMF)();
extern "C" PMF lbl_8038D714;
extern "C" T3 lbl_8038D720;
#if TARGET_PC
class VA3 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C(T3 a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0); } };
#else
class VA3 { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(T3); };
#endif

#if TARGET_PC
struct CB { FE10_P32(void) f; int a; };
#else
struct CB { void* f; int a; };
#endif
#if TARGET_PC
struct LNv { FE10_P32(LNv) prev; FE10_P32(LNv) next; int val[2]; };
#else
struct LNv { LNv* prev; LNv* next; int val[2]; };
#endif
#if TARGET_PC
struct RG { int size; FE10_P32(LNv) prev; FE10_P32(LNv) next; };
#else
struct RG { int size; LNv* prev; LNv* next; };
#endif
#if TARGET_PC
class Wv { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C(void* a0, void* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C, a0, a1); } };
#else
class Wv { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual int v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(void*, void*); };
#endif
#if TARGET_PC
class Wa { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0); } };
#else
class Wa { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(void*); };
#endif

struct L7C { WF w; int a40; LN l44; u8 a4c, a4d, a4e; u8 p4f[5]; s16 a54, a56, a58; u8 p5a[2]; int a5c, a60; u8 p64[4]; u8 a68; u8 p69[0xb]; int a74; u8 p78[4]; };
struct L50 { WF w; int a40; T3 a44; };
#if TARGET_PC
struct M13C {
    WF w; int a40; LN l44; int a4c; u8 a50, a51, a52; u8 p53; f32 a54;
    u8 a58[0x18]; s16 cur[12]; s16 a88; s16 a8a, a8c, a8e; f32 a90; s16 a94, a96;
    El l[12]; u8 p128[8]; CB cb; FE10_P32(L50) a138;
};
#else
struct M13C {
    WF w; int a40; LN l44; int a4c; u8 a50, a51, a52; u8 p53; f32 a54;
    u8 a58[0x18]; s16 cur[12]; s16 a88; s16 a8a, a8c, a8e; f32 a90; s16 a94, a96;
    El l[12]; u8 p128[8]; CB cb; L50* a138;
};
#endif
struct G48 { WF w; int a40; int a44; };
struct Lsel { u8 p[0x52]; s16 a52, a54; u8 p56[0x1a]; u32 a70; u8 p74[8]; CB cb; };
#if TARGET_PC
struct Sc { u8 p[0x40]; FE10_P32(Lsel) x40; u8 p44[0xc]; FE10_P32(L7C) x50; FE10_P32(M13C) x54; FE10_P32(G48) x58; };
#else
struct Sc { u8 p[0x40]; Lsel* x40; u8 p44[0xc]; L7C* x50; M13C* x54; G48* x58; };
#endif
#if TARGET_PC
struct Units { FE10_P32(u8) h0; u8 p[0x38]; FE10_P32(u8) h3c; };
#else
struct Units { u8* h0; u8 p[0x38]; u8* h3c; };
#endif
struct EC { u8 c; EC() { c = 0; } };

static inline LNv* adv(LNv* p, s16 n) {
    if (n >= 0) {
        for (s16 k = n; k > 0; k--) p = p->next;
    } else {
        for (s16 k = n; k < 0; k++) p = p->prev;
    }
    return p;
}
static inline int* curVal(M13C* m) {
    int i = ((Wv*)m)->v34();
    s16* c = &m->cur[i];
    RG* r = (RG*)&m->l[i];
    if (r->size == 0) return 0;
    return adv(r->next, *c)->val;
}
static inline void setCB(Lsel* l, void (*f)(void*, void*), int a) { l->cb.f = (void*)f; l->cb.a = a; }
static inline void setCB2(M13C* l, void (*f)(void*, void*), int a) { l->cb.f = (void*)f; l->cb.a = a; }
static inline void setI3(G48* h, int t) { h->a44 = t; if (t == 0) h->a40 = 0; }

struct MF { PMF f; MF(PMF p) : f(p) {} void operator()(El* e) const { (e->*f)(); } };
static inline void forEach(El* a, El* b, MF f) { for (; a != b; ++a) f(a); }

static inline void setPos(WF* w, s16 x, s16 y) {
    w->x1 = x + (s16)(w->x1 - w->x0);
    w->x0 = x;
    w->y1 = y + (s16)(w->y1 - w->y0);
    w->y0 = y;
}
static inline void setW(WF* w, s16 n) { w->x1 = w->x0 + n; }

static inline L7C* newSel() {
    L7C* o = (L7C*)fn_80079150(0x7c);
    if (o != NULL) {
        gInit((G40*)o, 0x18c, 0xc0, 0x296, 0x19c, 0x10a, 0xdc, 500, 0x10);
        o->w.vt = lbl_8038CDE8;
        o->a4c = 1; o->a4d = 0; o->a4e = 1;
        o->a54 = -0x8000; o->a56 = -0x8000; o->a58 = 0x1c;
        o->a5c = 0; o->a60 = 0; o->a68 = 0; o->a74 = 0;
        ((Lst*)o)->v2C();
    }
    return o;
}
static inline L50* newHead(M13C* m) {
    L50* o = (L50*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0, 0, 0x11c, 0x20, 0x11c, 0x20, m->w.a26, 0x10);
        o->w.vt = lbl_8038DCA0;
        o->a40 = 0;
        o->a44 = lbl_803741A8;
        o->w.vt = lbl_8038DC70;
    }
    return o;
}
static inline void each0(MF f) {}
static inline M13C* newBox() {
    M13C* o = (M13C*)fn_80079150(0x13c);
    if (o != NULL) {
        gInit((G40*)o, 0x189, 0x64, 0x299, 0x13e, 0x110, 0xda, 0x1ea, 0x10);
        o->w.vt = lbl_8038DD34;
        o->a4c = 0;
        o->a50 = 0; o->a51 = 1; o->a52 = 0;
        o->a54 = 0.5f;
        o->a8a = -0x8000; o->a8c = -0x8000; o->a8e = 0;
        o->a90 = 0.0f;
        o->a94 = 0; o->a96 = 0;
        fn_8028BFD8(o->l, outfitScrollListInit, outfitScrollListNodesFreeDtor, 0xc, 0xc);
        o->cb.f = 0;
        memset(o->a58, 0, 0x18);
        memset(o->cur, 0, 0x18);
        forEach(o->l, o->l + 12, MF(lbl_8038D714));
        o->w.vt = lbl_8038DCD0;
        ((Lst*)o)->v2C();
        o->a138 = newHead(o);
        setPos(&o->a138->w, -o->w.ix0, 4 - (s16)(o->a138->w.y1 - o->a138->w.y0));
        setW(&o->a138->w, (s16)(o->w.x1 - o->w.x0));
        o->a138->w.flags |= 0x10;
        ((VA3*)o->a138)->v2C(lbl_8038D720);
        uiWindowAddChild(o, o->a138);
        o->w.tx = 0x12;
        o->w.ty = 8;
        o->a8e = 7;
    }
    return o;
}
static inline G48* newInfo() {
    G48* o = (G48*)fn_80079150(0x48);
    if (o != NULL) {
        WF* w = &o->w;
        w->rc = 0;
        w->vt = lbl_8038CB1C;
        w->id = -1;
        w->x0 = 0x197; w->y0 = 0x145; w->x1 = 0x289; w->y1 = 0x19d;
        w->a1a = 0; w->a1c = 0; w->tx = 0; w->ty = 0;
        w->c[0] = 0xff; w->c[1] = 0xff; w->c[2] = 0xff; w->c[3] = 0xff;
        w->a26 = 500; w->a28 = 0;
        w->sx = 1.0f; w->sy = 1.0f; w->sz = 1.0f;
        w->flags = 0x10; w->a3c = 0;
        w->vt = lbl_8038DC40;
        o->a40 = 0;
        w->ix0 = 0; w->iy0 = 0; w->ix1 = 0xf2; w->iy1 = 0x58;
    }
    return o;
}
static inline BOOL usable(u8* u, int* it) {
    u8* g = lbl_803CA870[0];
    if (u == NULL) return TRUE;
    if (u == g) return FALSE;
#if TARGET_PC
    if (skillTableHasName(((u8*)fe10_p32(*(u32*)(u + 0xf0))) + 0x24, lbl_804CA4E8) && (itemSlotAttrsPtr(it)[1] & 4)) return FALSE;
#else
    if (skillTableHasName(*(u8**)(u + 0xf0) + 0x24, lbl_804CA4E8) && (itemSlotAttrsPtr(it)[1] & 4)) return FALSE;
#endif
    return TRUE;
}
static inline void addUnits(M13C* m, u8* u) {
#if TARGET_PC
    for (; u != NULL; u = ((u8*)fe10_p32(*(u32*)(u + 0xe8))))
#else
    for (; u != NULL; u = *(u8**)(u + 0xe8))
#endif
    {
        int* it = (int*)(u + 0x1bc);
        for (int i = 0; i < 7; i++, it += 10) {
            if (it == NULL || *it == 0) break;
            if (usable(u, it)) ((Wv*)m)->v4C(it, u);
        }
    }
}
extern "C" void tradeScreenOpen(Sc* o) {
    Lsel* l = o->x40;
    l->a54 = l->a52;
    setCB(l, tradePairHasItems, *(int*)lbl_803CA870);
    if ((u32)l->a52 < l->a70 - 1) {
        s16 k = l->a52 + 1;
        if ((u32)k < l->a70) gridCursorToCellScrolling(l, k);
    } else {
        s16 k = l->a52 - 1;
        if (k >= 0) gridCursorToCellScrolling(l, k);
    }
    {
        L7C* p = newSel();
        o->x50 = p;
        if (p != NULL) p->w.rc++;
    }
    o->x50->w.a28 = 8;
    o->x50->w.id = 0x104;
    ((Wa*)o->x50)->v34(unitListWindowEntryAtCursor(l));
    o->x50->a4c = 0;
    {
        M13C* p = newBox();
        o->x54 = p;
        if (p != NULL) p->w.rc++;
    }
    o->x54->w.id = 0x105;
    o->x54->w.a28 = 8;
    if (reinforceProcIsRunning() == 0) {
        addUnits(o->x54, ((Units*)lbl_804CB814)->h0);
    }
    addUnits(o->x54, ((Units*)lbl_804CB814)->h3c);
    if (gameDataHasConvoy(lbl_803CAB38)) {
        int* c = convoyListForCurrentArmy();
        M13C* m = o->x54;
        for (int i = 0; i < c[0]; i++) {
            int* it = (int*)(c[1] + i * 0x28);
            if (it != NULL && *it != 0) ((Wv*)m)->v4C(it, 0);
        }
    }
    {
        M13C* m = o->x54;
        int i = 0;
        while (1) { EC e; rowListMergeSort((u8*)m + i * 0xc + 0x98, &e); if (++i == 12) break; }
    }
    setCB2(o->x54, outfitItemUsable, *(int*)lbl_803CA870);
    ((Wv*)o->x54)->v38();
    uiSlideTaskInsertEntry(o, o->x54);
    {
        G48* p = newInfo();
        o->x58 = p;
        if (p != NULL) p->w.rc++;
    }
    o->x58->w.id = 0x109;
    o->x58->w.a28 = 8;
    if (curVal(o->x54)) {
        o->x58->a40 = curVal(o->x54)[1];
        setI3(o->x58, curVal(o->x54)[0]);
    } else {
        o->x58->a40 = 0;
        setI3(o->x58, 0);
    }
    uiSlideTaskInsertEntry(o, o->x58);
}
