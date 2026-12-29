#include "game/names.h"
/* convoyExchangeSlotApply (0x470), zero-idiom family, round 20: complete draft, class `other`.
 * Convoy "swap": exchanges the unit's current item with the selected convoy item. The convoy entry is
 * removed from its category list; if the unit's slot held an item, that item is stored in the convoy,
 * the twelve lists are re-sorted and the cursor is put on it. Returns 1 when a swap happened.
 * Differences from the original (tools/equiv/dd.py, registers masked): 283 of 284 instructions;
 *   1. the zero idiom: original `li r26,0; li r29,0; mr r30,r26`, ours three `li` (same values);
 *   2. the original sign-extends the row index once more (`extsh r4,r4`) before uiPagedListScrollClamp.
 * NOT only the mr/li instruction: one redundant extsh is also missing. Functionally equal.
 * `ItemBuf old` is a stack copy of the 0x28-byte item (itemSlotCopyFull = copy constructor,
 * itemSlotDtor(&old, -1) = destructor). Self-contained (declarations of fn_801FA670.cpp). */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#define NULL 0
extern "C" {
extern u32 lbl_804CB700;
extern char lbl_803E7290[];
extern char lbl_803C8E80[];
struct C4 { u8 r, g, b, a; };
int textLineHeightScaled(int, f32);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
void gfxSetRgbScale(int);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxTextSetOffsetX(int, f32);
void gfxAppendText(const char*);
void textDrawAligned(int, int, int, const char*);
void scrollListRowFrameDraw(int, int, int, int);
const char* messageTextResolve(const char*);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
void textDrawFormattedSimple(int, int, int, const char*, ...);
C4* textColourGet(int i);
void gfxSetColourPacked(C4);
void textDrawNumberAligned(int, int, int, int, int);
u32* uiNodeMapPoint(void*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
}
struct DB { u8 pad[0x44]; };
#if TARGET_PC
class DV : public DB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18(int a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0, a1, a2); }
    int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
};
#else
class DV : public DB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
    virtual int v18(int, int, int);
    virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48();
    virtual int v4C(); virtual int v50();
};
#endif
#define FONT ((DV*)lbl_803E7290)
#if TARGET_PC
class WV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
class WV { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34(); };
#endif
static inline void ALPHA(f32 f) { gfxStateBegin(); gfxDepthAdd(f); gfxStateEnd(); }

extern "C" {
extern char lbl_8036F03C[];
extern u8 lbl_8041EB20[0x100];
struct PtS { u16 x, y; };
struct Fl2 { s16 x, y; };
void* unitItemListSelectedSlot(void*);
void uiTaskWindowUpdateFirst(void*);
void nodeUnblock(void*);
void* unitItemListSlotAt(void*, int);
void itemSlotAssign(void*, void*);
void fn_80079210(void*);
void itemSlotClear(void*);
void unitItemListCompact(void*);
int unitItemListPrevSlot(void*, int);
int helpWindowIsOpen(void*);
void helpWindowShowItem(void*, void*, f32, f32);
void helpWindowClose(void*);
void helpWindowOpenForItem(void*, void*, void*, f32, f32);
u32* itemSlotAttrsPtr(void*);
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
int convoyExchangeSlotApply(void*);
void soundSfxStart(const char*, f32);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void procScriptGotoState(void*, int);
void uiPagedListScrollClamp(void*, int);
int unitItemListFirstEmptySlot(void*);
int unitItemListNextSlot(void*, int);
}
#if TARGET_PC
class VL { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } PtS v30() { return fe10_vcall_vt<PtS>(this, this->fe10_vt, 0x30); } };
#else
class VL { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual PtS v30(); };
#endif
#if TARGET_PC
class IN { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
class IN { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern "C" IN* lbl_804CB5B8;
#if TARGET_PC
struct LL { u8 p[0xa]; s16 xa, xc; u8 pe[0x3e]; u8 x4c; u8 p4d[3]; s16 x50; u8 p52[2]; PtS x54; u8 p58[4]; FE10_P32(void) x5c; int x60; };
#else
struct LL { u8 p[0xa]; s16 xa, xc; u8 pe[0x3e]; u8 x4c; u8 p4d[3]; s16 x50; u8 p52[2]; PtS x54; u8 p58[4]; void* x5c; int x60; };
#endif
struct LM { u8 p[0xa]; s16 xa, xc; u8 pe[0x43]; u8 x51, x52; u8 p53[0x35]; s16 x88; PtS x8a; };
#if TARGET_PC
struct It { FE10_P32(void) x0; u8 x4; u8 q:2; u8 b:1; u8 p:5; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct It { void* x0; u8 x4; u8 p:5; u8 b:1; u8 q:2; };
#endif
#if TARGET_PC
struct BX { u8 p[0x40]; FE10_P32(void) x40; FE10_P32(void) x44; };
#else
struct BX { u8 p[0x40]; void* x40; void* x44; };
#endif
#if TARGET_PC
struct OO { u8 p[0x4c]; FE10_P32(LL) x4c; u8 p50[4]; FE10_P32(LM) x54; FE10_P32(BX) x58; };
#else
struct OO { u8 p[0x4c]; LL* x4c; u8 p50[4]; LM* x54; BX* x58; };
#endif
static inline BOOL blk(void) {
    u32 f1 = *(volatile u32*)&lbl_804CB700;
    u32 f2 = *(volatile u32*)&lbl_804CB700;
    BOOL b = FALSE;
    if ((f1 & 0x10) && !(f2 & 0x20)) b = TRUE;
    return b;
}
static inline PtS getP(LL* l) { return ((VL*)l)->v30(); }
static inline void a1(LL* l, It* it) { PtS p = getP(l); Fl2 q = *(Fl2*)&p; helpWindowShowItem(lbl_8041EB20, it, q.x, q.y); }
static inline void a2(LL* l, OO* o) { PtS p = getP(l); Fl2 q = *(Fl2*)&p; procBasePopupHelpSpawn(lbl_8036F03C + 0x22e, o, q.x, q.y); }
static inline void a3(LL* l, OO* o, It* it) { PtS p = getP(l); Fl2 q = *(Fl2*)&p; helpWindowOpenForItem(lbl_8041EB20, o, it, q.x, q.y); }
static inline void setB(BX* b, void* a, void* c) { b->x40 = a; b->x44 = c; if (!b->x44) b->x40 = 0; }
extern "C" void convoyStoreListRun(OO* o);

#if TARGET_PC
struct LN { FE10_P32(LN) prev; FE10_P32(LN) next; FE10_P32(void) val; };
#else
struct LN { LN* prev; LN* next; void* val; };
#endif
#if TARGET_PC
struct RG { u32 size; FE10_P32(LN) prev; FE10_P32(LN) next; };
#else
struct RG { u32 size; LN* prev; LN* next; };
#endif
#if TARGET_PC
class SS { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } PtS v48() { return fe10_vcall_vt<PtS>(this, this->fe10_vt, 0x48); } u8 p4[0x6c]; s16 cur[12]; u8 p88[0x10]; RG l[12]; };
#else
class SS { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual int v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual PtS v48(); u8 p4[0x6c]; s16 cur[12]; u8 p88[0x10]; RG l[12]; };
#endif
static inline LN* adv(LN* p, s16 n) {
    if (n >= 0) {
        for (s16 k = n; k > 0; k--) p = p->next;
    } else {
        for (s16 k = n; k < 0; k++) p = p->prev;
    }
    return p;
}
#if TARGET_PC
static inline ptr32<void>* curVal(SS* s)
#else
static inline void** curVal(SS* s)
#endif
{
    int i = s->v34();
    s16* c = &s->cur[i];
    RG* r = &s->l[i];
    if (r->size == 0) return 0;
    return &adv(r->next, *c)->val;
}
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Pr { int pad; FE10_P32(void) v; Pr(void* x) { v = x; } };
#else
struct Pr { int pad; void* v; Pr(void* x) { v = x; } };
#endif
static inline LN* fnd(LN* b, LN* e, Pr p) { while (b != e && b->val != p.v) b = b->next; return b; }
static inline PtS getM(SS* s) { return s->v48(); }
static inline void a4(SS* s, const char* m, OO* o) { PtS p = getM(s); Fl2 q = *(Fl2*)&p; f32 x = q.x; f32 y = q.y; procBasePopupHelpSpawn(m, o, x, y); }
extern "C" void convoyTakeSelectedItem(OO* o);


/* ---- from build/tmp/r20i/frag_43E0.cpp ---- */
extern "C" {
extern "C" {
int* convoyListForCurrentArmy(void);
int itemListFirstEmptySlot(int*);
int itemListAddItem(int*, void*);
void* spriteCreateActive(void*, void*);
void rowListMergeSort(void*, void*);
void itemSlotCopyFull(void*, void*);
void itemSlotDtor(void*, int);
extern u8 lbl_8038D690[];
extern u8 lbl_803CA870[];
}
#if TARGET_PC
class SQ { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30, a0); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } int v44(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44, a0); } PtS v48() { return fe10_vcall_vt<PtS>(this, this->fe10_vt, 0x48); } void v4C(void* a0, void* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C, a0, a1); } };
#else
class SQ { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(int); virtual int v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual int v44(void*); virtual PtS v48(); virtual void v4C(void*, void*); };
#endif
struct EC { u8 c; EC() { c = 0; } };
static inline void sortAll(SS* s) {
    int i = 0;
    while (1) { EC e; rowListMergeSort((u8*)s + i * 0xc + 0x98, &e); if (++i == 12) break; }
}
#if TARGET_PC
struct Bk { int n; FE10_P32(u8) items; };
#else
struct Bk { int n; u8* items; };
#endif
/* index of `it` in its category list, or -1 */
static inline int indexOf(SS* s, void* it) {
    int r;
    int k = ((SQ*)s)->v44(it);
    if (k == 0xd) {
        r = -1;
    } else {
        RG* g = &s->l[k];
        Pr pr(it);
        LN* b = g->next;
        LN* f = fnd(b, (LN*)&g->prev, pr);
        r = -1;
        if (f != (LN*)&g->prev) {
            int n = 0;
            for (; b != f; b = b->next) n++;
            r = (s16)n;
        }
    }
    return r;
}
#pragma use_lmw_stmw on
struct ItemBuf { u8 d[0x28]; };
extern "C" int convoyExchangeSlotApply(void* oo) {
    OO* o = (OO*)oo;
    SS* s = (SS*)o->x54;
    LL* l = o->x4c;
#if TARGET_PC
    ptr32<void>* pv = curVal(s);
#else
    void** pv = curVal(s);
#endif
    It* u = (It*)unitItemListSelectedSlot(l);
    if (u != NULL && pv != NULL) {
        ItemBuf old;
        void* cv = *pv;
        BOOL had = u->x0 != 0;
        RG* r;
        int j;
        itemSlotCopyFull(&old, u);
        itemSlotAssign(u, cv);
        r = s->l;
        for (j = 0; j < 12; r++, j++) {
            Pr pr(cv);
            LN* f = fnd(r->next, (LN*)&r->prev, pr);
            if (f != (LN*)&r->prev) {
                f->prev->next = f->next;
                f->next->prev = f->prev;
                fn_80079210(f);
                {
                u32 sz = --r->size;
                s16* c = &s->cur[j];
                if (*c >= sz) *c = sz - 1;
                }
                break;
            }
        }
        {
        int i = s->v34();
        uiPagedListScrollClamp(s, s->cur[i]);
        }
        itemSlotClear(cv);
        if (had) {
            int n = itemListFirstEmptySlot(convoyListForCurrentArmy());
            itemListAddItem(convoyListForCurrentArmy(), &old);
            void* e = ((Bk*)convoyListForCurrentArmy())->items + n * 0x28;
            ((SQ*)s)->v4C(e, 0);
            sortAll(s);
            ((SQ*)s)->v30(((SQ*)s)->v44(e));
            uiPagedListScrollClamp(s, (s16)indexOf(s, e));
        }
#if TARGET_PC
        ((u32*)lbl_803CA870)[1] = 0;   /* 32-bit slot at +4 */
#else
        ((void**)lbl_803CA870)[1] = 0;
#endif
        spriteCreateActive(lbl_8038D690, o);
        itemSlotDtor(&old, -1);
        return 1;
    }
    return 0;
}
#pragma use_lmw_stmw off

}
