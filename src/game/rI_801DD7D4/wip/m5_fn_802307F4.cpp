#include "game/names.h"
/* forgeShopAskCoinShow (0x240): enters the "unit chosen" step of the shop: hides widget 5 if it is visible, slides
 * widget 0xb to x=0x149, formats the unit name line into the message buffer and plays voice cue a24.
 * Sibling of forgeShopAskCoinCancelShow. Class `regs` (round 20): same instructions, order and references; two saved
 * registers (r29/r30) are swapped in the formatter. Self-contained copy of fn_80225DB4.cpp's
 * declarations (other exported functions reduced to prototypes). */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiBrightnessTaskCreate(void*, void*, int, f32);
void uiFadeTaskCreate(void*, void*, int);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
f32 uiWindowChainAlpha(void*);
f32 uiWindowChainBrightness(void*);
void unitPanelModelAttach(void*, void*);
void nodeUnblock(void*);
void procScriptGotoState(void*, int);
void* skillRecordAt(int);
int skillTableCapacityUsed(void*);
void* talkWindowResetForMessage(void*);
extern char lbl_80371E1C[];
extern u8 lbl_803CA870[0x130];
extern u8 lbl_8038FB98[];
void warehouseRecipientCanReceiveItem(void* p, void* arg);
struct XY { s16 x, y; };
#if TARGET_PC
class MV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } };
#else
class MV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct Wy { FE10_P32(void) vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; FE10_P32(Wy) parent; FE10_P32(const char) a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; u8 a50, a51; u8 p52[2]; FE10_P32(void) a54; u8 p58[8]; u8 a60; u8 p61[7]; u8 a68; u8 p69[0x13]; FE10_P32(void) a7c; int a80; };
#else
struct Wy { void* vt; int rc; s16 id; s16 x, y; u8 pe[0x22]; f32 a30, a34; u8 p38[4]; Wy* parent; const char* a40; u8 p44[8]; u8 a4c, a4d, a4e, p4f; u8 a50, a51; u8 p52[2]; void* a54; u8 p58[8]; u8 a60; u8 p61[7]; u8 a68; u8 p69[0x13]; void* a7c; int a80; };
#endif
static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeB(s, w, &p, f); }
static inline void mv3(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }
struct HH { u8 p[0x64]; const char* a64; };
static inline void setHelpR(void* s, const char* const& str) { HH* h = (HH*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    Wy* p; Wy* q; Wy* r; Wy* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define FIND(v, id_, fld) v = (Wy*)uiTaskWindowFindById(s, id_, 0); if (v == NULL) { v = s->fld; uiSlideTaskInsertEntry(s, v); }
struct S4 { u8 p[0x44]; Wy* a44; Wy* a48; Wy* a4c; Wy* a50; };
void eduSkillSelectUnitEnter(S4* s);

struct S3 { u8 p[0x7c]; Wy* a7c; u8 p80[8]; struct { u8 p[0x48]; void* a48; u8 p4c[0x44]; const char* a90; }* a88; };
void warehouseListDialogBuild(S3* s);

struct WU { WF w; f32 a40; void* a44; void* a48; };
static inline WU* newU(void) {
    WU* o = (WU*)fn_80079150(0x4c);
    if (o != NULL) {
        wfInit(&o->w, 0x191, 0x45, 0x297, 0x13b, 0x106, 0xf6, 0x1b8, 0x10);
        o->w.vt = lbl_8038FB98;
        o->a40 = -1.0f;
        o->a44 = 0;
        o->a48 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline void newUnit(void* s, void* u) {
    WU* o = newU();
    o->w.id = 0x86;
    o->w.a28 = 8;
    {
#if TARGET_PC
        void* g = ((void*)fe10_p32(*(uint32_t*)(lbl_803CA870)));
#else
        void* g = *(void**)lbl_803CA870;
#endif
        f32 f;
        o->a44 = g;
        f = g != NULL ? (f32)skillTableCapacityUsed((u8*)g + 0x12c) : -1.0f;
        o->a40 = f;
    }
    o->a48 = u;
    uiSlideTaskInsertEntry(s, o);
    mv(s, (Wy*)o, 0x13d, o->w.y0, 1);
}
void eduSkillGetPanelsOpen(void* s);


void uiSlideTaskCreate(void*, void*, void*, int);
static inline void mv2(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreate(s, w, &p, f); }
s16 eduSkillNearestLiveSlot(void*, int);
void** eduUnitListSelectedSlot(void*);
extern u8 lbl_8038FBD0[];
struct WQ { WF w; void* a40; };
struct S5 { u8 p[0x48]; Wy* a48; u8 p4c[0xc]; Wy* a58; };
static inline WQ* newQ(void) {
    WQ* o = (WQ*)fn_80079150(0x4c);
    if (o != NULL) {
        wfInit(&o->w, 0x191, 0x45, 0x297, 0x10b, 0x106, 0xc6, 0x1cc, 0x10);
        o->w.vt = lbl_8038FBD0;
        o->a40 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
struct LS { u8 p[0x4c]; u8 a4c; u8 p4d[3]; s16 a50; };
static inline s16 clampPos(s16 v) { return v < 0 ? 0 : v; }
void uiFadeTaskCreateOut(void*, void*, int);
struct S6 { u8 p[0x88]; struct { u8 p[0x4c]; void* a4c; u8 p50[0x28]; void* a78; }* a88; };
struct W7 { u8 p[0x4e]; u8 a4e; u8 p4f[0x19]; u8 a68; };
void forgeShopAskWhomConfirm(S6* s);

void forgeShopAskWarehouse(S6* s);


void uiTaskWindowUpdateFirst(void*);
void soundSfxStart(const char*, f32);
extern char lbl_80372600[];
extern VO0N* lbl_804CB5B8;
extern u8 lbl_803CAB38[];
int gameDataHasConvoy(void*);
int* convoyListForCurrentArmy(void);
int itemListOccupiedCount(int*);
void procBaseXinfoSpawn(void*, void*, int);
void procBaseUlistSpawn(void*, void*);
#if TARGET_PC
class TW { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); } int v0C(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); } };
#else
class TW { public: virtual int v08(int); virtual int v0C(int); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); virtual int v38(); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*); };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct RC { FE10_P32(void) vt; int rc; };
#else
struct RC { void* vt; int rc; };
#endif
struct S8 { u8 p[0x81]; u8 a81; u8 p82[6]; struct { u8 p[0x68]; void* a68; u8 p6c[0x10]; void* a7c; u8 p80[0x24]; const char* aa4; }* a88; };
static inline void rel(RC* p) {
    if (p != NULL) {
        if (--p->rc == 0 && p != NULL) ((TW*)p)->v08(1);
    }
}
void forgeShopRecipientListInput(S8* s);


void* shopListWindowCtor(void*, int, int, int, int, int, int);
void shopItemListWindowSetSelected(void*, void*);
void forgeCardPanelItemSet(void*, int);
void* forgeCardPanelItemName(void*);
struct C4 { s8 r, g, b, a; };
C4* forgeCardPanelItemBonusData(void*);
void messageArgSetString(int, void*);
void* saveSystemBlockAddress(void);
const char* itemDisplayName(void*);
int itemNameArticle(void*, int);
void fn_80290DDC(char*, const char*, ...);
int itemRecordByName(void*);
extern u8 lbl_8038F8D0[], lbl_8038F898[], lbl_8038F7F0[];
extern u8 lbl_80390B4C[];
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WP { FE10_P32(void) vt; u8 p[0x70]; u8 a74; u8 p75[0x13]; int a88; };
#else
struct WP { void* vt; u8 p[0x70]; u8 a74; u8 p75[0x13]; int a88; };
#endif
struct WN { WF w; s8 a40; int a44; u8 a48; };
struct Un { u8 p[0x16]; u16 a16; };
struct S9 { u8 p[0x70]; struct { u8 p[0x70]; void* a70; }* a70; Wy* a74; u8 p78[0x10]; struct { u8 p[0x24]; void* a24; void* a28; u8 p2c[0xc]; void* a38; void* a3c; u8 p40[0x64]; const char* aa4; }* a88; };
static inline WP* newP(void) {
    WP* o = (WP*)fn_80079150(0x8c);
    if (o != NULL) {
        shopListWindowCtor(o, 0x198, 0x66, 0x104, 0xda, 0x1e0, 1);
        o->vt = lbl_8038F8D0;
        o->a74 = 0;
        o->a88 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline WN* newN(void) {
    WN* o = (WN*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0x19d, 0x13c, 0x293, 0x19c, 0xf6, 0x60, 0x1c2, 0x10);
        o->w.vt = lbl_8038F898;
        o->a40 = -1;
        o->a44 = itemRecordByName(lbl_80390B4C);
        o->a48 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline void fmtUnit(char* buf, WN* w) {
    switch (*((s8*)saveSystemBlockAddress() + 0x1bc8)) {
    case 0: {
        Un* u = (Un*)w->a44;
        int id = u->a16;
        fn_80290DDC(buf, lbl_80372600 + 0x6b, id + 0x80, 0x22, itemDisplayName(u));
        break;
    }
    case 1: {
        Un* u = (Un*)w->a44;
        const char* n;
        int k;
        n = itemDisplayName(u);
        k = itemNameArticle(u, 0);
        fn_80290DDC(buf, lbl_80372600 + 0x7c, k, 0x22, n, u->a16 + 0x80);
        break;
    }
    default: {
        Un* u = (Un*)w->a44;
        int id = u->a16;
        fn_80290DDC(buf, lbl_80372600 + 0x6b, id + 0x80, 0x22, itemDisplayName(u));
        break;
    }
    }
}
void forgeShopAskCoinCancelShow(S9* s);

struct S10 { u8 p[0x70]; struct { u8 p[0x70]; void* a70; }* a70; u8 p74[0x14]; struct { u8 p[0x38]; void* a38; void* a3c; u8 p40[0x64]; const char* aa4; }* a88; };
struct WO { WF w; s8 a40; u8 p41[3]; void* a44; };
static inline WO* newO(void) {
    WO* o = (WO*)fn_80079150(0x48);
    if (o != NULL) {
        wfInit(&o->w, -0x2c, 0x50, 0xcc, 0x190, 0xf8, 0x140, 0x226, 0x10);
        o->w.vt = lbl_8038F7F0;
        o->a40 = -1;
        o->a44 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
void forgeShopParamUpBuild(S10* s);

void rectFadeProcSpawnOut(void*, int);
void* spriteCreateActive(void*, void*);
extern u8 lbl_8038F828[], lbl_80390A38[];
struct WR { WF w; int a40; LN l44; int a4c, a50, a54, a58, a5c; u8 a60; s8 a61; u8 p62[6]; u8 a68; u8 p69; s16 a6a, a6c, a6e; };
struct PR { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33[5]; void* a38; };
struct S11 { u8 p[0x88]; struct { u8 p[0x30]; void* a30; u8 p34[0x60]; const char* a94; }* a88; void* a8c; };
static inline WR* newR(void) {
    WR* o = (WR*)fn_80079150(0x70);
    if (o != NULL) {
        gInit((G40*)o, 4, 0x74, 0x25c, 0x12a, 0x258, 0xb6, 0x244, 0x10);
        o->w.vt = lbl_8038F828;
        o->a60 = 0;
        o->a61 = -1;
        o->a68 = 0;
        o->a6a = 0;
        o->a6c = -0x8000;
        o->a6e = -0x8000;
        o->a4c = 0; o->a50 = 0; o->a54 = 0; o->a58 = 0; o->a5c = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
void moveSessionStartForUnitView(void*, void*);
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
int unitExpUntilLevelCapClamped(void*);
f32 eduExpBonusCostFor(void*, int);
f32 gameDataBonusExpGet(void*);
void* skillGetItem(void*);
extern char lbl_80371CCC[];
extern u8 lbl_8038FB60[];
#if TARGET_PC
class SV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); } };
#else
class SV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*); virtual int v38(); virtual u32 v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*); };
#endif
struct SS { u8 p[0x40]; u8 a40; };
static inline void popup(const char* m, void* s, XY p) { f32 x = p.x; f32 y = p.y; procBasePopupHelpSpawn(m, s, x, y); }
static inline XY mk(u32 r) { XY q; q.x = r >> 16; q.y = r; return q; }
static inline void msgAt(const char* m, void* s, Wy* a) {
    popup(m, s, mk(((SV*)a)->v3C()));
}
static inline void mv6i(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }
static inline void mv6j(void* s, Wy* w, s16 x, s16 y, int f) { mv6i(s, w, x, y, f); }
static inline void mv6(void* s, Wy* w, s16 x, s16 y, int f) { mv6j(s, w, x, y, f); }
static inline void fz(void* s, Wy* a) {
    f32 v0, v1, v2, v3;
    Wy* r; Wy* q; Wy* p; Wy* t2;
    v0 = a->a34; p = a->parent;
    if (p) { v1 = p->a34; q = p->parent; if (q) { v2 = q->a34; r = q->parent; if (r) { v3 = r->a34; t2 = r->parent; if (t2) { v3 *= uiWindowChainBrightness(t2); } v2 *= v3; } v1 *= v2; } v0 *= v1; }
    if (0.5f != v0) uiBrightnessTaskCreate(s, a, 0, 0.5f);
}
void eduSkillSelectUnitUpdate(SS* s);

void eduExpSelectUpdate(SS* s);

struct WQ2 { WF w; void* a40; };
static inline WQ* newQ2(void) { return newQ(); }
static inline WQ2* newV(void) {
    WQ2* o = (WQ2*)fn_80079150(0x44);
    if (o != NULL) {
        wfInit(&o->w, 0x198, 0x13c, 0x28e, 0x19c, 0xf6, 0x60, 0x1e0, 0x10);
        o->w.vt = lbl_8038FB60;
        o->a40 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
struct S12 { u8 p[0x58]; WQ2* a58; };
void eduSkillDropPanelsBuild(S12* s);

template <class T> static inline void mvRi(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, 0); }
template <class T> static inline void mvRj(void* s, T*& w, s16 x) { mvRi(s, w, x); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { mvRj(s, w, x); }
int shopRowsWindowCursorSlot(void*);
int helpWindowIsOpen(void*);
void helpWindowShowText(void*, int, f32, f32);
void helpWindowOpenFromList(void*, void*, int, f32, f32);
void helpWindowClose(void*);
void helpWindowShowItem(void*, void*, f32, f32);
void helpWindowOpenForItem(void*, void*, void*, f32, f32);
struct Ms { u32 fl; u8 p[0x100]; };
extern Ms lbl_8041EB20;
#if TARGET_PC
class LV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } u32 v30() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x30); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); } int v38(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } u32 v4C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } int v60(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60, a0); } };
#else
class LV { public: virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30(); virtual int v34(void*); virtual int v38(int); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual u32 v4C(); virtual int v50(void*); virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(int); };
#endif
struct S13 { u8 p[0x40]; u32 a40; u8 p44[0x28]; LV* a6c; u8 p70[0x11]; u8 a81; f32 a84; struct { u8 p[0xc]; void* ac; u8 p10[0x40]; void* a50; u8 p54[0xc]; void* a60; u8 p64[0x38]; const char* a9c; u8 pa0[4]; const char* aa4; }* a88; };
struct WB4 { u8 p[0x44]; int a44; };
static inline void sf2(int off) { soundSfxStart(lbl_80372600 + off, 0.0f); }
static inline void shA(LV* a) {
    XY c = mk(a->v4C());
    int v = a->v48();
    f32 x = c.x; f32 y = c.y;
    helpWindowShowText(&lbl_8041EB20, v, x, y);
}
static inline void shB(void* s, LV* a) {
    XY c = mk(a->v4C());
    int v = a->v48();
    f32 x = c.x; f32 y = c.y;
    helpWindowOpenFromList(&lbl_8041EB20, s, v, x, y);
    lbl_8041EB20.fl |= 2;
}
void forgeShopKindListInput(S13* s);

u32 shopGridCellItem(void*);
void itemSlotInit(void*, u32);
int itemSlotTotalPrice(void*);
int gameDataMoneyGet(void*);
void forgeShopKindListShow(void*);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct C0 { FE10_P32(void) vt; int rc; };
#else
struct C0 { void* vt; int rc; };
#endif
static inline void setUnit(S13* s, u32 v) {
    if (s->a40 != v) itemSlotInit(&s->a40, v);
}
void forgeShopTypeGridInput(S13* s);

void* skillGetDescription(void*);
int itemListFirstEmptySlot(void*);
int unitFirstFreeItemSlot(void*);
struct It2 { u8 p[0x1c]; u8 a1c; u8 p1d[3]; u8 a20; };
#if TARGET_PC
class LI { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } u32 v30() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x30); } };
#else
class LI { public: virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30(); };
#endif
static inline void* curOf(void* a) { void* r; if (eduUnitListSelectedSlot(a) != NULL) { r = *eduUnitListSelectedSlot(a); } else { r = NULL; } return r; }
struct S14 { u8 p[0x58]; C0* a58; };
static inline BOOL canUse(void) {
    if (gameDataHasConvoy(lbl_803CAB38) != 0 && itemListFirstEmptySlot(convoyListForCurrentArmy()) >= 0) return 1;
#if TARGET_PC
    return ((u32)unitFirstFreeItemSlot(((void*)fe10_p32(*(uint32_t*)(lbl_803CA870)))) >> 31) ^ 1;
#else
    return ((u32)unitFirstFreeItemSlot(*(void**)lbl_803CA870) >> 31) ^ 1;
#endif
}
static inline void msgAt2(const char* m, void* s, void* a) {
    popup(m, s, mk(((LI*)a)->v30()));
}
static inline void sh1(void* a, void* cur) {
    XY c = mk(((LI*)a)->v30());
    void* v = skillGetDescription(cur);
    f32 x = c.x; f32 y = c.y;
    helpWindowShowText(&lbl_8041EB20, (int)v, x, y);
}
static inline void sh2(void* s, void* a, void* cur) {
    XY c = mk(((LI*)a)->v30());
    void* v = skillGetDescription(cur);
    f32 x = c.x; f32 y = c.y;
    helpWindowOpenFromList(&lbl_8041EB20, s, (int)v, x, y);
    lbl_8041EB20.fl |= 2;
}
void eduSkillDropSelectUpdate(S14* s);

extern u8 lbl_8038CE68[], lbl_8038CE30[];
void eduExpCanAssignAny(void* p);
struct K58 { WF w; void* a40; u8 a44; u8 a45[8]; };
struct K50 { WF w; void* a40; u8 a44; };
struct S15 { u8 p[0x48]; L84* a48; K58* a4c; K50* a50; };
static inline L84* newK84(void) {
    L84* o = (L84*)fn_80079150(0x84);
    if (o != NULL) {
        gInit((G40*)o, 0, 0x1c, 0x260, 0xe4, 0x260, 0xc8, 0x226, 0x10);
        o->w.vt = lbl_8038CD00;
        o->a4c = 0;
        o->a50 = 1;
        o->a51 = 0;
        o->a52 = 0;
        o->a56 = -0x8000;
        o->a58 = -0x8000;
        o->a5a = 0;
        o->a5c = 3;
        o->a5e = 0x1e;
        o->a60 = 0.0f;
        o->a64 = 0;
        o->a70 = 0;
        {LN* l = &o->l74; l->next = l; l->prev = l;}
        o->a7c = 0;
        ((Lst*)o)->v2C();
    }
    return o;
}
static inline K58* newK58(void) {
    K58* o = (K58*)fn_80079150(0x58);
    if (o != NULL) {
        wfInit(&o->w, 0x20, 0xc0, 0x120, 0x19c, 0x100, 0xdc, 0x1c2, 0x10);
        o->w.vt = lbl_8038CE68;
        o->a40 = 0;
        o->a44 = 0;
        o->a45[7] = 0; o->a45[6] = 0; o->a45[5] = 0; o->a45[4] = 0; o->a45[3] = 0; o->a45[2] = 0; o->a45[1] = 0; o->a45[0] = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline K50* newK50(void) {
    K50* o = (K50*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0x129, 0x12d, 0x241, 0x19c, 0x118, 0x6f, 0x1c2, 0x10);
        o->w.vt = lbl_8038CE30;
        o->a40 = 0;
        o->a44 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
#if TARGET_PC
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = ((u8*)fe10_p32(*(uint32_t*)(u + 0xe8)))) l->v30(u); }
#else
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = *(u8**)(u + 0xe8)) l->v30(u); }
#endif
void eduExpScreenBuild(S15* s);

int itemForgeTotalValue(void*, int, int, int, int);
#if TARGET_PC
class LS2 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } u32 v4C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x4C); } };
#else
class LS2 { public: virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(int); virtual int v34(); virtual int v38(int); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual u32 v4C(); };
#endif
struct Bf { u8 p5[5]; u8 b0 : 2; u8 fl : 1; u8 b3 : 5; };
struct S16 { u8 p[0x40]; u32 a40; u8 p44[0x28]; Wy* a6c; struct LS3 { LS2* d; }* dummy; u8 p74[0x10]; f32 a84; struct { u8 p[0x10]; void* a10; u8 p14[0x4c]; void* a60; u8 p64[0x28]; const char* a8c; u8 p90[0x14]; const char* aa4; }* a88; };
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct LI3 { FE10_P32(void) vt; u8 p[0x6c]; FE10_P32(Bf) a70; };
#else
struct LI3 { void* vt; u8 p[0x6c]; Bf* a70; };
#endif
#if TARGET_PC
#define L70(s) (((LI3*)fe10_p32(*(uint32_t*)((u8*)(s) + 0x70))))
#else
#define L70(s) (*(LI3**)((u8*)(s) + 0x70))
#endif
u32 baseCharGridCellAtCursor(void*);
void nameEntryCharPut(void*, u32);
void nameCursorRight(void*, int);
void nameCursorLeft(void*, int);
extern char lbl_80372034[];
#if TARGET_PC
class FO { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } void* v10(int a0, int a1) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x10, a0, a1); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28, a0); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); } };
#else
class FO { public: virtual int v08(); virtual int v0C(); virtual void* v10(int, int); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(void*); virtual int v2C(); virtual int v30(int); };
#endif
void nameEntryKeyboardRun(void* s);

void nameEntryCharDelete(void*);
void nameEntryBufferSet(void*, const char*);
void nameEntryBufferWidthTrim(void*, int);
void actionStateSet(void*, int);
struct S20 { u8 p[0x40]; int a40; int a44; char a48[1]; const char* a4c; };
struct S21 { u8 p[0x40]; int a40; u32 a44; const char* a48; const char* a4c; };
#if TARGET_PC
class FP { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } void* v10(int a0, int a1) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x10, a0, a1); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28, a0); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } u32 v4C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x4C); } };
#else
class FP { public: virtual int v08(); virtual int v0C(); virtual void* v10(int, int); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(void*); virtual int v2C(); virtual int v30(int); virtual int v34(); virtual int v38(int); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual u32 v4C(); };
#endif
static inline const char* nm(S21* s) { return (s->a44 >> 31) == 0 ? (char*)s + 0x45 : s->a4c; }
void nameEntryTabMenuRun(S21* s);

struct S22 { u8 p[0x44]; int a44; u8 p48[0x10]; struct { void* vt; int rc; u8 p8[0x40]; int a48; }* a58; };
void eduExpAssignInput(S22* s);

void forgeShopCardListBuild(S11* s);

void* procCreate(void*, void*);
struct PR2 { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33; void* a34; void* a38; };
void rectFadeProcSpawnIn(void*, int);

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WR2 { FE10_P32(void) vt; u8 p4[0x48]; int a4c[5]; u8 a60; u8 p61[7]; u8 a68; u8 p69; s16 a6a; };
#else
struct WR2 { void* vt; u8 p4[0x48]; int a4c[5]; u8 a60; u8 p61[7]; u8 a68; u8 p69; s16 a6a; };
#endif
struct S23 { u8 p[0x8c]; void* a8c; };
static inline int rSel(WR2* a) { return a->a4c[a->a6a]; }
#if TARGET_PC
class FO2 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); } };
#else
class FO2 { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual u32 v34(); };
#endif
void forgeShopCardListInput(S23* s);

void* eduSkillListSelectedEntry(void*);
#if TARGET_PC
class LV2 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } };
#else
class LV2 { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual u32 v3C(); };
#endif
int unitSkillCapacityMax(void*);
int skillTableHasKey(void*, void*);
int skillIsObtainable(void*, void*);
struct It3 { u8 p[0x1c]; u8 a1c; u8 p1d; u8 a1e; };
struct S24 { u8 p[0x54]; Wy* a54; Wy* a58; };
template <class T> static inline void mvR1(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, 1); }
template <class T> static inline void mvRa(void* s, T*& w, s16 x) { mvR1(s, w, x); }
static inline void msg3(const char* m, void* s, void* a) { popup(m, s, mk(((LV2*)a)->v3C())); }
static inline void sha(void* a, void* cur) {
    XY c = mk(((LV2*)a)->v3C());
    void* v = skillGetDescription(cur);
    f32 x = c.x; f32 y = c.y;
    helpWindowShowText(&lbl_8041EB20, (int)v, x, y);
}
static inline void shb(void* s, void* a, void* cur) {
    XY c = mk(((LV2*)a)->v3C());
    void* v = skillGetDescription(cur);
    f32 x = c.x; f32 y = c.y;
    helpWindowOpenFromList(&lbl_8041EB20, s, (int)v, x, y);
    lbl_8041EB20.fl |= 2;
}
static inline void rel2(Wy*& w) {
    C0* p = (C0*)w;
    if (p) {
        if (--p->rc == 0 && p) ((LI*)p)->v08(1);
        w = 0;
    }
}
void eduSkillSelectSkillUpdate(S24* s);

extern u8 lbl_8038FA38[], lbl_8038E160[];
void talkOpenById(void*, void*);
void* menuObjectSpawn(const char*, void*);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct W74 { FE10_P32(void) vt; u8 p[0x6c]; int a70; };
#else
struct W74 { void* vt; u8 p[0x6c]; int a70; };
#endif
struct WH { WF w; int a40; int a44; };
struct S27 { u8 p[0x68]; W74* a68; u8 p6c[0xc]; WH* a78; u8 p7c[0xc]; struct { void* a0; u8 p4[0x9c]; const char* aa0; }* a88; void* a8c; };
static inline W74* newW74(void) {
    W74* o = (W74*)fn_80079150(0x74);
    if (o != NULL) {
        shopListWindowCtor(o, 0xe0, 0x66, 0x158, 0xda, 0x226, 0);
        o->vt = lbl_8038FA38;
        o->a70 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline WH* newWH(void) {
    WH* o = (WH*)fn_80079150(0x48);
    if (o != NULL) {
        wfInit(&o->w, 0x14e, 0x149, 0x236, 0x173, 0xe8, 0x2a, 0x226, 0x10);
        o->w.vt = lbl_8038E160;
        o->a40 = 0;
        o->a44 = -1;
        ((VO0N*)o)->v2C();
    }
    return o;
}
void forgeShopKindListBuild(S27* s);

u32 itemSlotNameText(void*);
void procBaseStringEditorSpawn(void*, const char*, int, void*);
struct S28 { u8 p[0x70]; struct { u8 p[0x70]; void** a70; }* a70; u8 p74[0x14]; struct { u8 p[0x40]; void* a40; void* a44; u8 p48[0x68]; const char* ab0; }* a88; };
static inline void pick(S28* s) {
    u16 id;
    void** u;
    const char* n;
    Un* r;
    u = s->a70->a70;
    r = (Un*)u[0];
    if (r != NULL) id = r->a16; else id = 0;
    n = itemDisplayName(r);
    procBaseStringEditorSpawn((void*)itemSlotNameText(u), n, (u8)id + 0x81, s);
}
void forgeShopItemNameEditOpen(S28* s);

void forgeShopItemMessageShowAlt(S28* s);

}

/* ---- from build/tmp/r20i/frag_07F4.cpp ---- */
extern "C" {
void forgeShopAskCoinShow(S9* s) {
    Wy* a;
    f32 v3, v2, v1, v0;
    char buf[0x40];
    FIND(a, 5, a74)
    CHAIN(a, a30, uiWindowChainAlpha, v0, v1, v2, v3)
    if (1.0f != v0) uiFadeTaskCreate(s, a, 0);
    a = (Wy*)uiTaskWindowFindById(s, 0xb, 0);
    if (a->x != 0x149) mv(s, a, 0x149, a->y, 0);
    fmtUnit(buf, (WN*)a);
    messageArgSetString(0, buf);
    talkWindowResetForMessage(s->a88->a24);
}
}
