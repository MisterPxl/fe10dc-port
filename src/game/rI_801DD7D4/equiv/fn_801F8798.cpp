#include "game/names.h"
/* useItemScreenOpen (0x898): builds the widgets of the convoy unit-select screen: the unit list (0x84, id 0x100,
 * starts above the screen with sz 0.5), the selector (0x7c, id 0x103, callback useItemHolderItemUsableCheck), a caption
 * (0x50, id 0x102), a detail box (0x50, id 0x101) and two info panels (0x58 id 0x107, 0x50 id 0x108).
 * Sibling of outfitSelectUnitStep. Class `regs` (round 20): same instructions, order and references.
 * Note: this function was listed with the zero-idiom family in earlier notes, but it contains no list
 * sort and no `mr rZ,rI` idiom.
 * Caveat: constructors are inlines over plain structs (fn_wf.h); the two info panels are used without a
 * null check after allocation, as in the original. */
/* (declarations shared with outfitSelectUnitStep): builds the four widgets of a unit-list screen (0x84 unit list, 0x7c selector,
   0x50 caption, 0x50 detail box) and fills the list from both unit chains. */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
int reinforceProcIsRunning(void);
void unitPanelModelAttach(void*, void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
extern u8 lbl_8038CDE8[], lbl_8038CA50[], lbl_8038CA18[], lbl_8038CEA8[], lbl_8038CE68[], lbl_8038CE30[];
extern u8 lbl_803CA870[];
void unitListWindowCursorToEntry(void*, void*);
void useItemHolderItemUsableCheck(void* p, void* arg);
void* uiTaskWindowFindById(void*, int, int);
extern char lbl_8036F03C[];
}
#if TARGET_PC
class VA { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } };
#else
class VA { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(void*); virtual int v34(void*); };
#endif
#if TARGET_PC
struct L7C { WF w; int a40; LN l44; u8 a4c, a4d, a4e; u8 p4f; s16 a50; u8 p52[2]; s16 a54, a56, a58; u8 p5a[2]; int a5c, a60; u8 p64[4]; u8 a68; u8 p69[0xb]; FE10_P32(void) a74; FE10_P32(void) a78; };
#else
struct L7C { WF w; int a40; LN l44; u8 a4c, a4d, a4e; u8 p4f; s16 a50; u8 p52[2]; s16 a54, a56, a58; u8 p5a[2]; int a5c, a60; u8 p64[4]; u8 a68; u8 p69[0xb]; void* a74; void* a78; };
#endif
#if TARGET_PC
struct L50a { WF w; FE10_P32(const char) a40; s16 a44; u8 a46; u8 p47[9]; };
#else
struct L50a { WF w; const char* a40; s16 a44; u8 a46; u8 p47[9]; };
#endif
struct L50b { WF w; int a40; u8 p44[8]; int a4c; };
#if TARGET_PC
struct Units { FE10_P32(u8) h0; u8 p[0x38]; FE10_P32(u8) h3c; };
#else
struct Units { u8* h0; u8 p[0x38]; u8* h3c; };
#endif
#if TARGET_PC
struct Sc { u8 p[0x40]; FE10_P32(L84) x40; FE10_P32(L50b) x44; FE10_P32(L50a) x48; FE10_P32(L7C) x4c; };
#else
struct Sc { u8 p[0x40]; L84* x40; L50b* x44; L50a* x48; L7C* x4c; };
#endif

#if TARGET_PC
struct K58 { WF w; FE10_P32(void) a40; u8 a44; u8 a45[8]; };
#else
struct K58 { WF w; void* a40; u8 a44; u8 a45[8]; };
#endif
#if TARGET_PC
struct K50 { WF w; FE10_P32(void) a40; u8 a44; };
#else
struct K50 { WF w; void* a40; u8 a44; };
#endif
#if TARGET_PC
struct HH { u8 p[0x64]; FE10_P32(const char) a64; };
#else
struct HH { u8 p[0x64]; const char* a64; };
#endif
static inline L84* newL() {
    L84* o = (L84*)fn_80079150(0x84);
    if (o != NULL) l84Init(o, 0, -0x32, 0x260, 0x96, 0x260, 0xc8, 0x226, 0x10);
    return o;
}
static inline L7C* newN() {
    L7C* o = (L7C*)fn_80079150(0x7c);
    if (o != NULL) {
        gInit((G40*)o, 0x20, 0xc0, 0x12a, 0x19c, 0x10a, 0xdc, 500, 0x10);
        o->w.vt = lbl_8038CDE8;
        o->a4c = 1; o->a4d = 0; o->a4e = 1;
        o->a54 = -0x8000; o->a56 = -0x8000; o->a58 = 0x1c;
        o->a5c = 0; o->a60 = 0; o->a68 = 0; o->a74 = 0;
        ((VA*)o)->v2C();
    }
    return o;
}
static inline L50a* newC() {
    L50a* o = (L50a*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0x10, -0x2d, 0x250, -5, 0x240, 0x28, 0x1fe, 0x10);
        o->w.vt = lbl_8038CA50;
        o->a40 = 0;
        o->a44 = 0x20;
        o->a46 = 0;
        ((VA*)o)->v2C();
        o->w.vt = lbl_8038CA18;
        ((VA*)o)->v2C();
    }
    return o;
}
static inline L50b* newD() {
    L50b* o = (L50b*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0x17e, 0x12a, 0x2a6, 0x19a, 0x128, 0x70, 500, 0x10);
        o->w.vt = lbl_8038CEA8;
        o->a40 = 0;
        o->a4c = 0;
        ((VA*)o)->v2C();
    }
    return o;
}
static inline K58* newK58(void) {
    K58* o = (K58*)fn_80079150(0x58);
    if (o != NULL) {
        wfInit(&o->w, 0x13d, 0x50, 0x23d, 0x12c, 0x100, 0xdc, 500, 0x10);
        o->w.vt = lbl_8038CE68;
        o->a40 = 0;
        o->a44 = 0;
        o->a45[7] = 0; o->a45[6] = 0; o->a45[5] = 0; o->a45[4] = 0; o->a45[3] = 0; o->a45[2] = 0; o->a45[1] = 0; o->a45[0] = 0;
        ((VA*)o)->v2C();
    }
    return o;
}
static inline K50* newK50(void) {
    K50* o = (K50*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0x131, 0x12d, 0x249, 0x19c, 0x118, 0x6f, 500, 0x10);
        o->w.vt = lbl_8038CE30;
        o->a40 = 0;
        o->a44 = 0;
        ((VA*)o)->v2C();
    }
    return o;
}
#if TARGET_PC
static inline void addAll(VA* l, u8* n) { while (n != NULL) { l->v30(n); n = ((u8*)fe10_p32(*(u32*)(n + 0xe8))); } }
#else
static inline void addAll(VA* l, u8* n) { while (n != NULL) { l->v30(n); n = *(u8**)(n + 0xe8); } }
#endif
static inline void setHelp(void* s, const char* const& t) {
    HH* h = (HH*)uiTaskWindowFindById(s, -0x1000, 0);
    if (h != NULL) h->a64 = t;
}
extern "C" void useItemScreenOpen(Sc* o) {
#if TARGET_PC
    void* g = ((void*)fe10_p32(*(u32*)(lbl_803CA870)));
#else
    void* g = *(void**)lbl_803CA870;
#endif
    {
        L84* p = newL();
        o->x40 = p;
        if (p != NULL) p->w.rc++;
    }
    o->x40->w.a28 = 8;
    o->x40->w.id = 0x100;
    if (reinforceProcIsRunning() == 0) addAll((VA*)o->x40, ((Units*)lbl_804CB814)->h0);
    addAll((VA*)o->x40, ((Units*)lbl_804CB814)->h3c);
    unitListWindowCursorToEntry(o->x40, g);
    o->x40->w.sz = 0.5f;
    {
        L7C* p = newN();
        o->x4c = p;
        if (p != NULL) p->w.rc++;
    }
    o->x4c->w.a28 = 8;
    o->x4c->w.id = 0x103;
    ((VA*)o->x4c)->v34(unitListWindowEntryAtCursor(o->x40));
    o->x4c->a4c = 1;
    o->x4c->a68 = 1;
    o->x4c->a4e = 0;
    {
        L7C* l = o->x4c;
        l->a74 = (void*)useItemHolderItemUsableCheck;
        l->a78 = g;
    }
    o->x4c->a50 = ((int*)lbl_803CA870)[7];
    uiSlideTaskInsertEntry(o, o->x4c);
    {
        L50a* p = newC();
        o->x48 = p;
        if (p != NULL) p->w.rc++;
    }
    o->x48->w.a28 = 8;
    o->x48->w.id = 0x102;
    o->x48->a40 = lbl_8036F03C + 1;
    {
        L50b* p = newD();
        o->x44 = p;
        if (p != NULL) p->w.rc++;
    }
    o->x44->w.id = 0x101;
    o->x44->w.a28 = 8;
    unitPanelModelAttach(o->x44, unitListWindowEntryAtCursor(o->x40));
    {
        K58* k = newK58();
        k->w.id = 0x107;
        k->a40 = unitListWindowEntryAtCursor(o->x40);
        k->a44 = 1;
        k->w.a28 = 8;
        uiSlideTaskInsertEntry(o, k);
    }
    {
        K50* k = newK50();
        k->w.id = 0x108;
        k->a44 = 0;
        k->a40 = unitListWindowEntryAtCursor(o->x40);
        k->w.a28 = 8;
        uiSlideTaskInsertEntry(o, k);
    }
    uiSlideTaskMoveEntryToEnd(o, o->x4c);
    setHelp(o, lbl_8036F03C + 0x15b);
}
