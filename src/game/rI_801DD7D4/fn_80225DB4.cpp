#include "game/names.h"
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
#if TARGET_PC
FE10_PROTO void warehouseRecipientCanReceiveItem(void* p, ptr32<const void>);
#else
void warehouseRecipientCanReceiveItem(void* p, void* arg);
#endif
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
#if TARGET_PC
struct HH { u8 p[0x64]; FE10_P32(const char) a64; };
#else
struct HH { u8 p[0x64]; const char* a64; };
#endif
static inline void setHelpR(void* s, const char* const& str) { HH* h = (HH*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    Wy* p; Wy* q; Wy* r; Wy* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define FIND(v, id_, fld) v = (Wy*)uiTaskWindowFindById(s, id_, 0); if (v == NULL) { v = s->fld; uiSlideTaskInsertEntry(s, v); }
#if TARGET_PC
struct S4 { u8 p[0x44]; FE10_P32(Wy) a44; FE10_P32(Wy) a48; FE10_P32(Wy) a4c; FE10_P32(Wy) a50; };
#else
struct S4 { u8 p[0x44]; Wy* a44; Wy* a48; Wy* a4c; Wy* a50; };
#endif
void eduSkillSelectUnitEnter(S4* s) {
    Wy* a;
    Wy* b;
    f32 v3, v2, v1, v0;
    FIND(a, 0x81, a44)
    if (a->y != 0x1c) mv(s, a, a->x, 0x1c, 1);
    CHAIN(a, a34, uiWindowChainBrightness, v0, v1, v2, v3)
    if (1.0f != v0) uiBrightnessTaskCreate(s, a, 1, 1.0f);
    FIND(b, 0x82, a4c)
    if (b->x != 0x20) mv(s, b, 0x20, b->y, 0);
    ((MV*)b)->v34(unitListWindowEntryAtCursor(a));
    b->a4c = 0;
    b->a60 = 0;
    FIND(b, 0x84, a50)
    if (b->x != 0x12a) mv(s, b, 0x12a, b->y, 0);
    unitPanelModelAttach(b, unitListWindowEntryAtCursor(a));
    FIND(b, 0x83, a48)
    if (b->x != 0x150) mv(s, b, 0x150, b->y, 0);
#if TARGET_PC
    *(u32*)((u8*)b + 0x50) = fe10_c32((const void*)(unitListWindowEntryAtCursor(a)));
#else
    *(void**)((u8*)b + 0x50) = unitListWindowEntryAtCursor(a);
#endif
    {
        Wy* t = (Wy*)uiTaskWindowFindById(s, 0x80, 0);
        const char* c = lbl_80371E1C;
        t->a40 = c;
        uiSlideTaskMoveEntryToEnd(s, a);
        setHelpR(s, c + 0x19);
    }
}
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S3 { u8 p[0x7c]; FE10_P32(Wy) a7c; u8 p80[8]; struct S3_a88_t { u8 p[0x48]; FE10_P32(void) a48; u8 p4c[0x44]; FE10_P32(const char) a90; }; FE10_P32(S3_a88_t) a88; };
#else
struct S3 { u8 p[0x7c]; Wy* a7c; u8 p80[8]; struct { u8 p[0x48]; void* a48; u8 p4c[0x44]; const char* a90; }* a88; };
#endif
void warehouseListDialogBuild(S3* s) {
    Wy* a;
    Wy* b;
    f32 w0, w1, w2, w3;
    f32 v3, v2, v1, v0;
    FIND(a, 0xa, a7c)
    CHAIN(a, a30, uiWindowChainAlpha, v3, v2, v1, v0)
    if (1.0f != v3) uiFadeTaskCreate(s, a, 0);
    a = (Wy*)uiTaskWindowFindById(s, 6, 0);
    a->a50 = 1;
    if (a->y != 0x1c) mv(s, a, a->x, 0x1c, 1);
    a->a51 = 0;
    a->a7c = warehouseRecipientCanReceiveItem;
    a->a80 = 1;
    CHAIN(a, a34, uiWindowChainBrightness, w0, w1, w2, w3)
    if (1.0f != w0) uiBrightnessTaskCreate(s, a, 0, 1.0f);
    b = (Wy*)uiTaskWindowFindById(s, 7, 0);
    if (b->x != 0x20) mv(s, b, 0x20, b->y, 0);
    ((MV*)b)->v34(unitListWindowEntryAtCursor(a));
    b->a4c = 0;
    b->a68 = 0;
    b->a4e = 1;
    {
        Wy* w = (Wy*)uiTaskWindowFindById(s, 9, 0);
        if (w != NULL && w->x != 0x150) mv(s, w, 0x150, w->y, 0);
    }
    {
        Wy* w = (Wy*)uiTaskWindowFindById(s, 8, 0);
        if (w->x != 0x12a) mv(s, w, 0x12a, w->y, 0);
    }
    uiSlideTaskMoveEntryToEnd(s, a);
    talkWindowResetForMessage(s->a88->a48);
    { void* t = s; s = (S3*)s->a88->a90; setHelpR(t, (const char*)s); }
}
#if TARGET_PC
struct WU { WF w; f32 a40; FE10_P32(void) a44; FE10_P32(void) a48; };
#else
struct WU { WF w; f32 a40; void* a44; void* a48; };
#endif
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
        void* g = ((void*)fe10_p32(*(u32*)(lbl_803CA870)));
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
void eduSkillGetPanelsOpen(void* s) {
    u8* g = lbl_803CA870;
    void* u = skillRecordAt(*(int*)(g + 0x18));
    Wy* a = (Wy*)uiTaskWindowFindById(s, 0x83, 0);
    Wy* b = (Wy*)uiTaskWindowFindById(s, 0x87, 0);
    mv3(s, b, 0x191, b->y, 0);
    switch (g[0xc]) {
    case 0x81:
        mv3(s, a, 0x1a4, a->y, 0);
        newUnit(s, u);
        nodeUnblock(s);
        break;
    case 0x80:
        procScriptGotoState(s, 8);
        break;
    }
}

void uiSlideTaskCreate(void*, void*, void*, int);
static inline void mv2(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreate(s, w, &p, f); }
s16 eduSkillNearestLiveSlot(void*, int);
#if TARGET_PC   /* returns the unit skill slot: its first word is a 32-bit pointer */
FE10_P32(void)* eduUnitListSelectedSlot(void*);
#else
void** eduUnitListSelectedSlot(void*);
#endif
extern u8 lbl_8038FBD0[];
#if TARGET_PC
struct WQ { WF w; FE10_P32(void) a40; };
#else
struct WQ { WF w; void* a40; };
#endif
#if TARGET_PC
struct S5 { u8 p[0x48]; FE10_P32(Wy) a48; u8 p4c[0xc]; FE10_P32(Wy) a58; };
#else
struct S5 { u8 p[0x48]; Wy* a48; u8 p4c[0xc]; Wy* a58; };
#endif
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
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S6 { u8 p[0x88]; struct S6_a88_t { u8 p[0x4c]; FE10_P32(void) a4c; u8 p50[0x28]; FE10_P32(void) a78; }; FE10_P32(S6_a88_t) a88; };
#else
struct S6 { u8 p[0x88]; struct { u8 p[0x4c]; void* a4c; u8 p50[0x28]; void* a78; }* a88; };
#endif
struct W7 { u8 p[0x4e]; u8 a4e; u8 p4f[0x19]; u8 a68; };
void forgeShopAskWhomConfirm(S6* s) {
    f32 v3, v2, v1, v0;
    Wy* a = (Wy*)uiTaskWindowFindById(s, 6, 0);
    CHAIN(a, a34, uiWindowChainBrightness, v0, v1, v2, v3)
    if (0.5f != v0) uiBrightnessTaskCreate(s, a, 1, 0.5f);
    {
        W7* w = (W7*)uiTaskWindowFindById(s, 7, 0);
        w->a68 = 1;
        w->a4e = 0;
    }
    uiFadeTaskCreateOut(s, uiTaskWindowFindById(s, 0xa, 0), 0);
    talkWindowResetForMessage(s->a88->a4c);
}
void forgeShopAskWarehouse(S6* s) {
    f32 v3, v2, v1, v0;
    Wy* a = (Wy*)uiTaskWindowFindById(s, 6, 0);
    CHAIN(a, a34, uiWindowChainBrightness, v0, v1, v2, v3)
    if (0.5f != v0) uiBrightnessTaskCreate(s, a, 1, 0.5f);
    {
        W7* w = (W7*)uiTaskWindowFindById(s, 7, 0);
        w->a68 = 0;
    }
    uiFadeTaskCreateOut(s, uiTaskWindowFindById(s, 0xa, 0), 0);
    talkWindowResetForMessage(s->a88->a78);
}

void uiTaskWindowUpdateFirst(void*);
void soundSfxStart(const char*, f32);
extern char lbl_80372600[];
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern u8 lbl_803CAB38[];
int gameDataHasConvoy(void*);
int* convoyListForCurrentArmy(void);
int itemListOccupiedCount(int*);
#if TARGET_PC
FE10_PROTO void procBaseXinfoSpawn(void*, void*, p32arg);
#else
void procBaseXinfoSpawn(void*, void*, int);
#endif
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
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S8 { u8 p[0x81]; u8 a81; u8 p82[6]; struct S8_a88_t { u8 p[0x68]; FE10_P32(void) a68; u8 p6c[0x10]; FE10_P32(void) a7c; u8 p80[0x24]; FE10_P32(const char) aa4; }; FE10_P32(S8_a88_t) a88; };
#else
struct S8 { u8 p[0x81]; u8 a81; u8 p82[6]; struct { u8 p[0x68]; void* a68; u8 p6c[0x10]; void* a7c; u8 p80[0x24]; const char* aa4; }* a88; };
#endif
static inline void rel(RC* p) {
    if (p != NULL) {
        if (--p->rc == 0 && p != NULL) ((TW*)p)->v08(1);
    }
}
void forgeShopRecipientListInput(S8* s) {
/*P*/
    Wy* a;
    RC* b;
    Wy* c;
    Wy* d;
    Wy* e;
    void* f;
    int k;
/*E*/
    a = (Wy*)uiTaskWindowFindById(s, 6, 0);
    b = (RC*)uiTaskWindowFindById(s, 0xa, 0);
    c = (Wy*)uiTaskWindowFindById(s, 7, 0);
    d = (Wy*)uiTaskWindowFindById(s, 9, 0);
    e = (Wy*)uiTaskWindowFindById(s, 8, 0);
    f = unitListWindowEntryAtCursor(a);
    uiTaskWindowUpdateFirst(s);
    if (f != unitListWindowEntryAtCursor(a)) {
        f = unitListWindowEntryAtCursor(a);
        ((TW*)c)->v34(f);
        unitPanelModelAttach(e, f);
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && f != NULL) {
        soundSfxStart(lbl_80372600 + 0x32, 0.0f);
        if (((TW*)a)->v50(f) == 0) {
            talkWindowResetForMessage(s->a88->a68);
            { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
            procScriptGotoState(s, 0x2b);
        } else {
            procScriptGotoState(s, 0x25);
        }
        return;
    }
    if ((k & 0x4000) && gameDataHasConvoy(lbl_803CAB38) != 0) {
        soundSfxStart(lbl_80372600 + 0x32, 0.0f);
        {
            int* m = convoyListForCurrentArmy();
            if (*m - itemListOccupiedCount(m) < 1) {
                talkWindowResetForMessage(s->a88->a7c);
                { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
                procScriptGotoState(s, 0x2e);
            } else {
                procScriptGotoState(s, 0x26);
            }
        }
        return;
    }
    if ((k & 0x2000) && f != NULL) {
        procBaseXinfoSpawn(f, s, 1);
        s->a81 = 0x23;
        procScriptGotoState(s, 0x2f);
    } else if ((k & 0x1000) && f != NULL) {
        procBaseUlistSpawn(f, s);
        s->a81 = 0x23;
        procScriptGotoState(s, 0x30);
    } else if (k & 0x800) {
        mv3(s, a, a->x, -0x24, 0);
        mv3(s, c, -0x34, c->y, 0);
        if (d != NULL) mv3(s, d, 0x1a4, d->y, 0);
        mv3(s, e, 0x17e, e->y, 0);
        uiFadeTaskCreateOut(s, b, 0);
        rel(b);
        procScriptGotoState(s, 0x1e);
        soundSfxStart(lbl_80372600 + 0x42, 0.0f);
    }
}

void* shopListWindowCtor(void*, int, int, int, int, int, int);
void shopItemListWindowSetSelected(void*, void*);
void forgeCardPanelItemSet(void*, int);
void* forgeCardPanelItemName(void*);
struct C4 { s8 r, g, b, a; };
#if TARGET_PC
FE10_PROTO ptr32<C4> forgeCardPanelItemBonusData(void*);
#else
C4* forgeCardPanelItemBonusData(void*);
#endif
void messageArgSetString(int, void*);
void* saveSystemBlockAddress(void);
const char* itemDisplayName(void*);
#if TARGET_PC
FE10_PROTO p32ret itemNameArticle(void*, int);
#else
int itemNameArticle(void*, int);
#endif
void fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
FE10_PROTO p32ret itemRecordByName(void*);
#else
int itemRecordByName(void*);
#endif
extern u8 lbl_8038F8D0[], lbl_8038F898[], lbl_8038F7F0[];
extern u8 lbl_80390B4C[];
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WP { FE10_P32(void) vt; u8 p[0x70]; u8 a74; u8 p75[0x13]; int a88; };
#else
struct WP { void* vt; u8 p[0x70]; u8 a74; u8 p75[0x13]; int a88; };
#endif
struct WN { WF w; s8 a40; int a44; u8 a48; };
struct Un { u8 p[0x16]; u16 a16; };
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S9 { u8 p[0x70]; struct S9_a70_t { u8 p[0x70]; FE10_P32(void) a70; }; FE10_P32(S9_a70_t) a70; FE10_P32(Wy) a74; u8 p78[0x10]; struct S9_a88_t { u8 p[0x24]; FE10_P32(void) a24; FE10_P32(void) a28; u8 p2c[0xc]; FE10_P32(void) a38; FE10_P32(void) a3c; u8 p40[0x64]; FE10_P32(const char) aa4; }; FE10_P32(S9_a88_t) a88; };
#else
struct S9 { u8 p[0x70]; struct { u8 p[0x70]; void* a70; }* a70; Wy* a74; u8 p78[0x10]; struct { u8 p[0x24]; void* a24; void* a28; u8 p2c[0xc]; void* a38; void* a3c; u8 p40[0x64]; const char* aa4; }* a88; };
#endif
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
#if TARGET_PC
        Un* u = (Un*)fe10_p32(w->a44);
#else
        Un* u = (Un*)w->a44;
#endif
        int id = u->a16;
        fn_80290DDC(buf, lbl_80372600 + 0x6b, id + 0x80, 0x22, itemDisplayName(u));
        break;
    }
    case 1: {
        int k;
        const char* n;
#if TARGET_PC
        Un* u = (Un*)fe10_p32(w->a44);
#else
        Un* u = (Un*)w->a44;
#endif
        n = itemDisplayName(u);
        k = itemNameArticle(u, 0);
        fn_80290DDC(buf, lbl_80372600 + 0x7c, k, 0x22, n, u->a16 + 0x80);
        break;
    }
    default: {
#if TARGET_PC
        Un* u = (Un*)fe10_p32(w->a44);
#else
        Un* u = (Un*)w->a44;
#endif
        int id = u->a16;
        fn_80290DDC(buf, lbl_80372600 + 0x6b, id + 0x80, 0x22, itemDisplayName(u));
        break;
    }
    }
}
void forgeShopAskCoinCancelShow(S9* s) {
    Wy* a;
    WN* n;
    f32 v3, v2, v1, v0;
    char buf[0x40];
    FIND(a, 5, a74)
    CHAIN(a, a30, uiWindowChainAlpha, v0, v1, v2, v3)
    if (1.0f != v0) uiFadeTaskCreate(s, a, 0);
    a = (Wy*)uiTaskWindowFindById(s, 3, 0);
    if (a == NULL) {
        WP* o = newP();
        a = (Wy*)o;
        *(s16*)((u8*)o + 8) = 3;
        *(s16*)((u8*)o + 0x28) = 8;
        shopItemListWindowSetSelected(o, s->a70->a70);
        uiSlideTaskInsertEntry(s, o);
    }
    if (a->x != 0x144) mv(s, a, 0x144, a->y, 0);
    n = (WN*)uiTaskWindowFindById(s, 0xb, 0);
    if (n == NULL) {
        n = newN();
        n->w.id = 0xb;
        n->w.a28 = 8;
        n->a40 = 1;
        uiSlideTaskInsertEntry(s, n);
    }
    if (n->w.x0 != 0x149) mv(s, (Wy*)n, 0x149, n->w.y0, 0);
    fmtUnit(buf, n);
    messageArgSetString(0, buf);
    talkWindowResetForMessage(s->a88->a28);
}
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S10 { u8 p[0x70]; struct S10_a70_t { u8 p[0x70]; FE10_P32(void) a70; }; FE10_P32(S10_a70_t) a70; u8 p74[0x14]; struct S10_a88_t { u8 p[0x38]; FE10_P32(void) a38; FE10_P32(void) a3c; u8 p40[0x64]; FE10_P32(const char) aa4; }; FE10_P32(S10_a88_t) a88; };
#else
struct S10 { u8 p[0x70]; struct { u8 p[0x70]; void* a70; }* a70; u8 p74[0x14]; struct { u8 p[0x38]; void* a38; void* a3c; u8 p40[0x64]; const char* aa4; }* a88; };
#endif
#if TARGET_PC
struct WO { WF w; s8 a40; u8 p41[3]; FE10_P32(void) a44; };
#else
struct WO { WF w; s8 a40; u8 p41[3]; void* a44; };
#endif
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
void forgeShopParamUpBuild(S10* s) {
    Wy* a;
    Wy* b;
    Wy* c;
    a = (Wy*)uiTaskWindowFindById(s, 0xd, 0);
    if (a->x != 0x68) mv2(s, a, 0x68, 0x74, 1);
    b = (Wy*)uiTaskWindowFindById(s, 0xe, 0);
    if (b == NULL) {
        WO* o = newO();
        b = (Wy*)o;
        o->w.id = 0xe;
        o->w.a28 = 8;
        forgeCardPanelItemSet(o, (s8)*((u8*)a + 0x40));
        uiSlideTaskInsertEntry(s, o);
    }
    if (b->x != 0x28) mv(s, b, 0x28, b->y, 0);
    c = (Wy*)uiTaskWindowFindById(s, 3, 0);
    if (c == NULL) {
        WP* o = newP();
        c = (Wy*)o;
        *(s16*)((u8*)o + 8) = 3;
        *(s16*)((u8*)o + 0x28) = 8;
        shopItemListWindowSetSelected(o, s->a70->a70);
        uiSlideTaskInsertEntry(s, o);
    }
    if (c->x != 0x144) mv(s, c, 0x144, c->y, 0);
    a = (Wy*)uiTaskWindowFindById(s, 0xb, 0);
    if (a == NULL) {
        WN* n = newN();
        a = (Wy*)n;
        n->w.id = 0xb;
        n->w.a28 = 8;
        n->a40 = -1;
        uiSlideTaskInsertEntry(s, n);
    }
    if (a->x != 0x149) mv(s, a, 0x149, a->y, 0);
    {
        C4 k = *forgeCardPanelItemBonusData(b);
        messageArgSetString(0, forgeCardPanelItemName(b));
        if (k.r != 0 || k.g != 0 || k.b != 0 || k.a != 0) {
            talkWindowResetForMessage(s->a88->a38);
            { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
        } else {
            talkWindowResetForMessage(s->a88->a3c);
            procScriptGotoState(s, 0x1b);
        }
    }
}
void rectFadeProcSpawnOut(void*, int);
void* spriteCreateActive(void*, void*);
extern u8 lbl_8038F828[], lbl_80390A38[];
struct WR { WF w; int a40; LN l44; int a4c, a50, a54, a58, a5c; u8 a60; s8 a61; u8 p62[6]; u8 a68; u8 p69; s16 a6a, a6c, a6e; };
#if TARGET_PC
struct PR { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33[5]; FE10_P32(void) a38; };
#else
struct PR { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33[5]; void* a38; };
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S11 { u8 p[0x88]; struct S11_a88_t { u8 p[0x30]; FE10_P32(void) a30; u8 p34[0x60]; FE10_P32(const char) a94; }; FE10_P32(S11_a88_t) a88; FE10_P32(void) a8c; };
#else
struct S11 { u8 p[0x88]; struct { u8 p[0x30]; void* a30; u8 p34[0x60]; const char* a94; }* a88; void* a8c; };
#endif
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
#if TARGET_PC
FE10_PROTO f32 eduExpBonusCostFor(void*, p32arg);
#else
f32 eduExpBonusCostFor(void*, int);
#endif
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
#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline XY mk(u32 r) { XY q; q.x = (s16)r; q.y = (s16)(r >> 16); return q; }
#else
static inline XY mk(u32 r) { XY q; q.x = r >> 16; q.y = r; return q; }
#endif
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
void eduSkillSelectUnitUpdate(SS* s) {
/*P*/
    Wy* a;
    Wy* b;
    Wy* c;
    Wy* d;
    void* f;
/*E*/
    a = (Wy*)uiTaskWindowFindById(s, 0x81, 0);
    b = (Wy*)uiTaskWindowFindById(s, 0x82, 0);
    c = (Wy*)uiTaskWindowFindById(s, 0x84, 0);
    d = (Wy*)uiTaskWindowFindById(s, 0x83, 0);
    f = unitListWindowEntryAtCursor(a);
    a->a50 = 1;
    uiTaskWindowUpdateFirst(s);
    if (f != unitListWindowEntryAtCursor(a)) {
        f = unitListWindowEntryAtCursor(a);
        unitPanelModelAttach(c, f);
    }
    ((SV*)b)->v34(f);
#if TARGET_PC
    *(u32*)((u8*)d + 0x50) = fe10_c32((const void*)(f));
#else
    *(void**)((u8*)d + 0x50) = f;
#endif
    if (inputBlocked()) return;
    {
        int k = lbl_804CB5B8->v48();
        if ((k & 0x400) && f != NULL) {
            if (((SV*)a)->v50(f) == 0) {
                msgAt(lbl_80371E1C + 0x2d, s, a);
            } else {
                moveSessionStartForUnitView(lbl_803CA870, f);
                *(int*)(lbl_803CA870 + 0x1c) = (s8)*(s16*)((u8*)a + 0x5a);
                fz(s, a);
                mv6(s, c, 0x17e, c->y, 0);
                b->a60 = 1;
                procScriptGotoState(s, 6);
                soundSfxStart(lbl_80371E1C + 0x40, 0.0f);
            }
        } else if ((k & 0x2000) && f != NULL) {
            procBaseXinfoSpawn(f, s, 1);
            s->a40 = 5;
            procScriptGotoState(s, 0x11);
        } else if ((k & 0x1000) && f != NULL) {
            procBaseUlistSpawn(f, s);
            s->a40 = 5;
            procScriptGotoState(s, 0x12);
        } else if (k & 0x800) {
            procScriptGotoState(s, 0x13);
            soundSfxStart(lbl_80371E1C + 0x50, 0.0f);
        }
    }
}
void eduExpSelectUpdate(SS* s) {
/*P*/
    Wy* a;
    Wy* b;
    Wy* c;
    void* f;
/*E*/
    a = (Wy*)uiTaskWindowFindById(s, 0x81, 0);
    b = (Wy*)uiTaskWindowFindById(s, 0x82, 0);
    c = (Wy*)uiTaskWindowFindById(s, 0x83, 0);
    f = unitListWindowEntryAtCursor(a);
    a->a50 = 1;
    uiTaskWindowUpdateFirst(s);
    if (f != unitListWindowEntryAtCursor(a)) f = unitListWindowEntryAtCursor(a);
    b->a40 = (const char*)f;
    c->a40 = (const char*)f;
    if (inputBlocked()) return;
    {
        int k = lbl_804CB5B8->v48();
        if ((k & 0x400) && f != NULL) {
            if ((u8)unitExpUntilLevelCapClamped(f) == 0) {
                msgAt(lbl_80371CCC + 0x2d, s, a);
            } else {
                f32 need = eduExpBonusCostFor(f, 1);
                if (gameDataBonusExpGet(lbl_803CAB38) < need) {
                    msgAt(lbl_80371CCC + 0x41, s, a);
                } else {
                    moveSessionStartForUnitView(lbl_803CA870, f);
                    *(int*)(lbl_803CA870 + 0x1c) = (s8)*(s16*)((u8*)a + 0x5a);
                    fz(s, a);
                    procScriptGotoState(s, 6);
                    soundSfxStart(lbl_80371CCC + 0x55, 0.0f);
                }
            }
        } else if ((k & 0x2000) && f != NULL) {
            procBaseXinfoSpawn(f, s, 1);
            s->a40 = 5;
            procScriptGotoState(s, 0xe);
        } else if ((k & 0x1000) && f != NULL) {
            procBaseUlistSpawn(f, s);
            s->a40 = 5;
            procScriptGotoState(s, 0xf);
        } else if (k & 0x800) {
            procScriptGotoState(s, 0x10);
            soundSfxStart(lbl_80371CCC + 0x65, 0.0f);
        }
    }
}
#if TARGET_PC
struct WQ2 { WF w; FE10_P32(void) a40; };
#else
struct WQ2 { WF w; void* a40; };
#endif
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
#if TARGET_PC
struct S12 { u8 p[0x58]; FE10_P32(WQ2) a58; };
#else
struct S12 { u8 p[0x58]; WQ2* a58; };
#endif
void eduSkillDropPanelsBuild(S12* s) {
    void* cur;
    Wy* w;
    w = (Wy*)uiTaskWindowFindById(s, 0x81, 0);
    if (w != NULL && w->y != -0x24) mv3(s, w, w->x, -0x24, 0);
    w = (Wy*)uiTaskWindowFindById(s, 0x82, 0);
    if (eduUnitListSelectedSlot(w) != NULL) cur = *eduUnitListSelectedSlot(w);
    else cur = NULL;
    {
        WQ* q = newQ();
        q->w.id = 0x87;
        q->w.a28 = 8;
        q->a40 = cur;
        uiSlideTaskInsertEntry(s, q);
    }
    {
        WQ2* r = newV();
        s->a58 = r;
        if (r != NULL) r->w.rc++;
    }
    s->a58->w.id = 0x88;
    s->a58->w.a28 = 8;
    s->a58->a40 = cur != NULL ? skillGetItem(cur) : NULL;
    uiSlideTaskInsertEntry(s, s->a58);
}
#if TARGET_PC
/* Host: clang requires C++ linkage for templates (the file is inside extern "C") */
extern "C++" {
template <class T> static inline void mvRi(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, 0); }
template <class T> static inline void mvRj(void* s, T*& w, s16 x) { mvRi(s, w, x); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { mvRj(s, w, x); }
/* 32-bit slots (Wii-layout structs) */
template <class T> static inline void mvRj(void* s, ptr32<T>& w, s16 x) { T* t = w; mvRj(s, t, x); }
template <class T> static inline void mvR(void* s, ptr32<T>& w, s16 x) { T* t = w; mvR(s, t, x); }
}
#else
template <class T> static inline void mvRi(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, 0); }
template <class T> static inline void mvRj(void* s, T*& w, s16 x) { mvRi(s, w, x); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { mvRj(s, w, x); }
#endif
int shopRowsWindowCursorSlot(void*);
int helpWindowIsOpen(void*);
#if TARGET_PC
FE10_PROTO void helpWindowShowText(void*, p32arg, f32, f32);
FE10_PROTO void helpWindowOpenFromList(void*, void*, p32arg, f32, f32);
#else
void helpWindowShowText(void*, int, f32, f32);
void helpWindowOpenFromList(void*, void*, int, f32, f32);
#endif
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
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S13 { u8 p[0x40]; u32 a40; u8 p44[0x28]; FE10_P32(LV) a6c; u8 p70[0x11]; u8 a81; f32 a84; struct S13_a88_t { u8 p[0xc]; FE10_P32(void) ac; u8 p10[0x40]; FE10_P32(void) a50; u8 p54[0xc]; FE10_P32(void) a60; u8 p64[0x38]; FE10_P32(const char) a9c; u8 pa0[4]; FE10_P32(const char) aa4; }; FE10_P32(S13_a88_t) a88; };
#else
struct S13 { u8 p[0x40]; u32 a40; u8 p44[0x28]; LV* a6c; u8 p70[0x11]; u8 a81; f32 a84; struct { u8 p[0xc]; void* ac; u8 p10[0x40]; void* a50; u8 p54[0xc]; void* a60; u8 p64[0x38]; const char* a9c; u8 pa0[4]; const char* aa4; }* a88; };
#endif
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
void forgeShopKindListInput(S13* s) {
/*P*/
    LV* a;
    int cur;
    int k;
    WB4* b;
/*E*/
    a = (LV*)uiTaskWindowFindById(s, 0, 0);
    b = (WB4*)uiTaskWindowFindById(s, 4, 0);
    cur = shopRowsWindowCursorSlot(a);
    a->v38(1);
    uiTaskWindowUpdateFirst(s);
    if (cur != shopRowsWindowCursorSlot(a)) {
        cur = shopRowsWindowCursorSlot(a);
        {
                        if (helpWindowIsOpen(&lbl_8041EB20) != 0) shA(a);
        }
    }
    b->a44 = -1;
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        if (a->v60(cur) == 0) {
            sf2(0x24);
            talkWindowResetForMessage(s->a88->a50);
            { void* t = s; const char* h = s->a88->a9c; setHelpR(t, h); }
            s->a81 = 5;
            procScriptGotoState(s, 0x27);
        } else {
            nodeUnblock(s);
            sf2(0x32);
        }
    } else if ((k & 0x2000) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        shB(s, a);
    } else if ((k & 0x2800) && helpWindowIsOpen(&lbl_8041EB20) != 0) {
        helpWindowClose(&lbl_8041EB20);
    } else if ((k & 0x800) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        a->v38(0);
        procScriptGotoState(s, 0x31);
        sf2(0x42);
    }
}
#if TARGET_PC
FE10_PROTO p32ret shopGridCellItem(void*);
#else
u32 shopGridCellItem(void*);
#endif
#if TARGET_PC
FE10_PROTO void itemSlotInit(void*, p32arg);
#else
void itemSlotInit(void*, u32);
#endif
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
void forgeShopTypeGridInput(S13* s) {
/*P*/
    WB4* b;
    u32 cur;
    int k;
/*E*/
    b = (WB4*)uiTaskWindowFindById(s, 4, 0);
    cur = shopGridCellItem(s->a6c);
    s->a6c->v38(1);
    uiTaskWindowUpdateFirst(s);
    if (cur != shopGridCellItem(s->a6c)) {
        setUnit(s, shopGridCellItem(s->a6c));
        {
                        if (helpWindowIsOpen(&lbl_8041EB20) != 0) {
                XY c = mk(s->a6c->v4C());
                f32 x = c.x; f32 y = c.y;
                helpWindowShowItem(&lbl_8041EB20, &s->a40, x, y);
            }
        }
    } else {
        setUnit(s, cur);
    }
    b->a44 = (f32)itemSlotTotalPrice(&s->a40) * s->a84;
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        int need = b->a44;
        if (need > gameDataMoneyGet(lbl_803CAB38)) {
            sf2(0x24);
            talkWindowResetForMessage(s->a88->a60);
            { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
            procScriptGotoState(s, 0x29);
        } else {
            sf2(0x32);
            nodeUnblock(s);
        }
    } else if ((k & 0x2000) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        XY c = mk(s->a6c->v4C());
        f32 x = c.x; f32 y = c.y;
        helpWindowOpenForItem(&lbl_8041EB20, s, &s->a40, x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && helpWindowIsOpen(&lbl_8041EB20) != 0) {
        helpWindowClose(&lbl_8041EB20);
    } else if ((k & 0x800) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        mvR(s, s->a6c, 0x134);
        {
            LV* p = s->a6c;
            if (p) {
                if (--((C0*)p)->rc == 0 && p) p->v08(1);
                s->a6c = 0;
            }
        }
        forgeShopKindListShow(s);
        talkWindowResetForMessage(s->a88->ac);
        procScriptGotoState(s, 6);
        sf2(0x42);
    }
}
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
#if TARGET_PC
struct S14 { u8 p[0x58]; FE10_P32(C0) a58; };
#else
struct S14 { u8 p[0x58]; C0* a58; };
#endif
static inline BOOL canUse(void) {
    if (gameDataHasConvoy(lbl_803CAB38) != 0 && itemListFirstEmptySlot(convoyListForCurrentArmy()) >= 0) return 1;
#if TARGET_PC
    return ((u32)unitFirstFreeItemSlot(((void*)fe10_p32(*(u32*)(lbl_803CA870)))) >> 31) ^ 1;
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
void eduSkillDropSelectUpdate(S14* s) {
    void* a;
    Wy* w;
    It2* cur;
    int k;
    a = uiTaskWindowFindById(s, 0x82, 0);
    w = (Wy*)uiTaskWindowFindById(s, 0x87, 0);
    ((LS*)a)->a4c = 1;
    cur = (It2*)curOf(a);
    uiTaskWindowUpdateFirst(s);
    if (cur != curOf(a)) {
        cur = (It2*)curOf(a);
        if (helpWindowIsOpen(&lbl_8041EB20) != 0) {
            if (cur != NULL) {
                sh1(a, cur);
            } else {
                helpWindowClose(&lbl_8041EB20);
            }
        }
    }
    w->a40 = (const char*)cur;
    ((Wy*)s->a58)->a40 = cur != NULL ? (const char*)skillGetItem(cur) : NULL;
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && cur != NULL && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        if (cur->a20 == 0) {
            msgAt2(lbl_80371E1C + 0x10b, s, a);
        } else if (skillGetItem(cur) != NULL && !canUse()) {
            msgAt2(lbl_80371E1C + 0x11f, s, a);
        } else {
            *(int*)(lbl_803CA870 + 0x18) = cur->a1c;
            soundSfxStart(lbl_80371E1C + 0x40, 0.0f);
            nodeUnblock(s);
        }
    } else if ((k & 0x2000) && helpWindowIsOpen(&lbl_8041EB20) == 0 && cur != NULL) {
        sh2(s, a, cur);
    } else if ((k & 0x2800) && helpWindowIsOpen(&lbl_8041EB20) != 0) {
        helpWindowClose(&lbl_8041EB20);
    } else if ((k & 0x800) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        mv6(s, w, 0x191, w->y, 0);
        mvR(s, s->a58, 0x198);
        {
            C0* p = s->a58;
            if (p) {
                if (--p->rc == 0 && p) ((LI*)p)->v08(1);
                s->a58 = 0;
            }
        }
        soundSfxStart(lbl_80371E1C + 0x50, 0.0f);
        procScriptGotoState(s, 6);
    }
}
extern u8 lbl_8038CE68[], lbl_8038CE30[];
void eduExpCanAssignAny(void* p);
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
struct S15 { u8 p[0x48]; FE10_P32(L84) a48; FE10_P32(K58) a4c; FE10_P32(K50) a50; };
#else
struct S15 { u8 p[0x48]; L84* a48; K58* a4c; K50* a50; };
#endif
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
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = ((u8*)fe10_p32(*(u32*)(u + 0xe8)))) l->v30(u); }
#else
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = *(u8**)(u + 0xe8)) l->v30(u); }
#endif
void eduExpScreenBuild(S15* s) {
    {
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
        s->a48 = o;
        if (o != NULL) o->w.rc++;
    }
    s->a48->w.id = 0x81;
    s->a48->w.a28 = 8;
    s->a48->a50 = 0;
    addAll((Lst*)s->a48, (u8*)lbl_804CB814[0]);
    addAll((Lst*)s->a48, (u8*)lbl_804CB814[0xf]);
    {
        L84* l = s->a48;
        l->a7c = eduExpCanAssignAny;
        l->a80 = 0;
    }
    uiSlideTaskInsertEntry(s, s->a48);
    {
        K58* r = newK58();
        s->a4c = r;
        if (r != NULL) r->w.rc++;
    }
    s->a4c->w.id = 0x82;
    s->a4c->w.a28 = 8;
    s->a4c->a40 = unitListWindowEntryAtCursor(s->a48);
    uiSlideTaskInsertEntry(s, s->a4c);
    {
        K50* r = newK50();
        s->a50 = r;
        if (r != NULL) r->w.rc++;
    }
    s->a50->w.id = 0x83;
    s->a50->w.a28 = 8;
    s->a50->a44 = 1;
    s->a50->a40 = unitListWindowEntryAtCursor(s->a48);
    uiSlideTaskInsertEntry(s, s->a50);
}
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
#if TARGET_PC
struct Bf { u8 p5[5]; u8 b3 : 5; u8 fl : 1; u8 b0 : 2; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Bf { u8 p5[5]; u8 b0 : 2; u8 fl : 1; u8 b3 : 5; };
#endif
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
#if TARGET_PC
FE10_PROTO p32ret baseCharGridCellAtCursor(void*);
#else
u32 baseCharGridCellAtCursor(void*);
#endif
#if TARGET_PC
FE10_PROTO void nameEntryCharPut(void*, p32arg);
#else
void nameEntryCharPut(void*, u32);
#endif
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
void nameEntryKeyboardRun(void* s) {
/*P*/
    FO* a;
    void* b;
    LV* c;
    u32 cur;
    int k;
/*E*/
    a = (FO*)uiTaskWindowFindById(s, 0, 0);
    b = a->v10(0x80, 0);
    c = (LV*)a->v10(0x81, 0);
    cur = baseCharGridCellAtCursor(c);
    a->v28(s);
    if (cur != baseCharGridCellAtCursor(c)) {
        cur = baseCharGridCellAtCursor(c);
        if (helpWindowIsOpen(&lbl_8041EB20) != 0) {
            XY q = mk(c->v4C());
            int v = c->v48();
            f32 x = q.x; f32 y = q.y;
            helpWindowShowText(&lbl_8041EB20, v, x, y);
        }
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        nameEntryCharPut(b, cur);
        nameCursorRight(b, 0);
        soundSfxStart(lbl_80372034 + 5, 0.0f);
    } else if ((k & 0x1000040) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        nameCursorLeft(b, 0);
    } else if ((k & 0x2000100) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        nameCursorRight(b, 0);
    } else if ((k & 0x4000) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        a->v30(3);
        nodeUnblock(s);
        soundSfxStart(lbl_80372034 + 5, 0.0f);
    } else if ((k & 0x2000) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        XY q = mk(c->v4C());
        int v = c->v48();
        f32 x = q.x; f32 y = q.y;
        helpWindowOpenFromList(&lbl_8041EB20, s, v, x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && helpWindowIsOpen(&lbl_8041EB20) != 0) {
        helpWindowClose(&lbl_8041EB20);
    } else if ((k & 0x800) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        nodeUnblock(s);
        soundSfxStart(lbl_80372034 + 0x23, 0.0f);
    }
}
void nameEntryCharDelete(void*);
void nameEntryBufferSet(void*, const char*);
#if TARGET_PC
FE10_PROTO void nameEntryBufferWidthTrim(void*, p32arg);
#else
void nameEntryBufferWidthTrim(void*, int);
#endif
void actionStateSet(void*, int);
#if TARGET_PC
struct S20 { u8 p[0x40]; int a40; int a44; char a48[1]; FE10_P32(const char) a4c; };
#else
struct S20 { u8 p[0x40]; int a40; int a44; char a48[1]; const char* a4c; };
#endif
#if TARGET_PC
struct S21 { u8 p[0x40]; int a40; FE10_BE32 a44; FE10_P32(const char) a48; FE10_P32(const char) a4c; };
#else
struct S21 { u8 p[0x40]; int a40; u32 a44; const char* a48; const char* a4c; };
#endif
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
void nameEntryTabMenuRun(S21* s) {
/*P*/
    FP* a;
    void* b;
    int cur;
    int k;
/*E*/
    a = (FP*)uiTaskWindowFindById(s, 0, 0);
    b = a->v10(0x80, 0);
    a->v38(1);
    cur = a->v34();
    a->v28(s);
    if ((s16)cur != (s16)a->v34()) {
        cur = a->v34();
        if (helpWindowIsOpen(&lbl_8041EB20) != 0) {
            XY q = mk(a->v4C());
            int v = a->v48();
            f32 x = q.x; f32 y = q.y;
            helpWindowShowText(&lbl_8041EB20, v, x, y);
        }
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        {
            int r = -1;
            switch ((s16)a->v34()) { case 0: r = 0; default: break; }
            if (r >= 0) {
                nodeUnblock(s);
            } else {
                switch ((s16)cur) {
                case 1:
                    nameEntryCharDelete(b);
                    break;
                case 2: {
                    const char* n = nm(s);
                    nameEntryBufferSet(((FP*)a)->v10(0x80, 0), n);
                    break;
                }
                case 3: {
                    u32 v2;
                    FP* z = (FP*)uiTaskWindowFindById(s, 0, 0);
                    v2 = s->a40;
                    { void* w = z->v10(0x80, 0); nameEntryBufferWidthTrim(w, v2); }
                    actionStateSet(lbl_803CA870, 0x80);
                    procScriptGotoState(s, 5);
                    break;
                }
                }
            }
        }
        soundSfxStart(lbl_80372034 + 5, 0.0f);
    } else if ((k & 0x1000040) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        nameCursorLeft(b, 0);
    } else if ((k & 0x2000100) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        nameCursorRight(b, 0);
    } else if ((k & 0x4000) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        a->v30(3);
        soundSfxStart(lbl_80372034 + 5, 0.0f);
    } else if ((k & 0x2000) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        XY q = mk(a->v4C());
        int v = a->v48();
        f32 x = q.x; f32 y = q.y;
        helpWindowOpenFromList(&lbl_8041EB20, s, v, x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && helpWindowIsOpen(&lbl_8041EB20) != 0) {
        helpWindowClose(&lbl_8041EB20);
    } else if ((k & 0x800) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        soundSfxStart(lbl_80372034 + 0x15, 0.0f);
    }
}
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S22 { u8 p[0x44]; int a44; u8 p48[0x10]; struct S22_a58_t { FE10_P32(void) vt; int rc; u8 p8[0x40]; int a48; }; FE10_P32(S22_a58_t) a58; };
#else
struct S22 { u8 p[0x44]; int a44; u8 p48[0x10]; struct { void* vt; int rc; u8 p8[0x40]; int a48; }* a58; };
#endif
void eduExpAssignInput(S22* s) {
    int k;
    uiTaskWindowUpdateFirst(s);
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && s->a58->a48 != 0 && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        s->a44 = s->a58->a48;
        nodeUnblock(s);
        soundSfxStart(lbl_80371CCC + 0x55, 0.0f);
    } else if ((k & 0x2000) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        XY q = mk(((LI*)s->a58)->v30());
        f32 x = q.x; f32 y = q.y;
        helpWindowOpenFromList(&lbl_8041EB20, s, (int)(lbl_80371CCC + 0x9d), x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && helpWindowIsOpen(&lbl_8041EB20) != 0) {
        helpWindowClose(&lbl_8041EB20);
    } else if ((k & 0x800) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        uiFadeTaskCreateOut(s, s->a58, 0);
        {
            C0* p = (C0*)s->a58;
            if (p) {
                if (--p->rc == 0 && p) ((LI*)p)->v08(1);
                s->a58 = 0;
            }
        }
        soundSfxStart(lbl_80371CCC + 0x65, 0.0f);
        procScriptGotoState(s, 4);
    }
}
void forgeShopCardListBuild(S11* s) {
    WR* o;
    rectFadeProcSpawnOut(s->a8c, 0xc);
    uiFadeTaskCreateOut(s, uiTaskWindowFindById(s, 5, 0), 0);
    o = newR();
    o->w.id = 0xc;
    o->w.a28 = 8;
    o->a68 = 0;
    o->a60 = 0;
    uiSlideTaskInsertEntry(s, o);
    talkWindowResetForMessage(s->a88->a30);
    { void* t = s; const char* h = s->a88->a94; setHelpR(t, h); }
    uiSlideTaskMoveEntryToEnd(s, o);
    {
        PR* p = (PR*)spriteCreateActive(lbl_80390A38, s);
        p->a30 = 0;
        p->a31 = 0;
        p->a32 = -1;
        p->a38 = o;
        if (p->a31 == -1) p->a31 = p->a32;
    }
}
void* procCreate(void*, void*);
#if TARGET_PC
struct PR2 { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33; FE10_P32(void) a34; FE10_P32(void) a38; };
#else
struct PR2 { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33; void* a34; void* a38; };
#endif
void rectFadeProcSpawnIn(void*, int);

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WR2 { FE10_P32(void) vt; u8 p4[0x48]; int a4c[5]; u8 a60; u8 p61[7]; u8 a68; u8 p69; s16 a6a; };
#else
struct WR2 { void* vt; u8 p4[0x48]; int a4c[5]; u8 a60; u8 p61[7]; u8 a68; u8 p69; s16 a6a; };
#endif
#if TARGET_PC
struct S23 { u8 p[0x8c]; FE10_P32(void) a8c; };
#else
struct S23 { u8 p[0x8c]; void* a8c; };
#endif
static inline int rSel(WR2* a) { return a->a4c[a->a6a]; }
#if TARGET_PC
class FO2 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); } };
#else
class FO2 { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual u32 v34(); };
#endif
void forgeShopCardListInput(S23* s) {
/*P*/
    WR2* a;
    u32 cur;
    int k;
/*E*/
    a = (WR2*)uiTaskWindowFindById(s, 0xc, 0);
    a->a68 = 1;
    a->a60 = 1;
    cur = rSel(a);
    uiTaskWindowUpdateFirst(s);
    if (cur != rSel(a)) {
        if (helpWindowIsOpen(&lbl_8041EB20) != 0) {
            XY q = mk(((FO2*)a)->v34());
            int v = ((FO2*)a)->v30();
            f32 x = q.x; f32 y = q.y;
            helpWindowShowText(&lbl_8041EB20, v, x, y);
        }
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        sf2(0x32);
        nodeUnblock(s);
    } else if ((k & 0x2000) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        XY q = mk(((FO2*)a)->v34());
        int v = ((FO2*)a)->v30();
        f32 x = q.x; f32 y = q.y;
        helpWindowOpenFromList(&lbl_8041EB20, s, v, x, y);
        lbl_8041EB20.fl |= 2;
    } else if ((k & 0x2800) && helpWindowIsOpen(&lbl_8041EB20) != 0) {
        helpWindowClose(&lbl_8041EB20);
    } else if ((k & 0x800) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        a->a68 = 0;
        {
            PR2* p = (PR2*)procCreate(lbl_80390A38, s);
            p->a30 = 1;
            p->a31 = 0;
            p->a32 = -1;
            p->a34 = s;
            p->a38 = a;
            if (p->a31 == -1) p->a31++;
        }
        rectFadeProcSpawnIn(s->a8c, 0xc);
        procScriptGotoState(s, 0x13);
        sf2(0x42);
    }
}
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
#if TARGET_PC
struct S24 { u8 p[0x54]; FE10_P32(Wy) a54; FE10_P32(Wy) a58; };
#else
struct S24 { u8 p[0x54]; Wy* a54; Wy* a58; };
#endif
#if TARGET_PC
/* Host: clang requires C++ linkage for templates (the file is inside extern "C") */
extern "C++" {
template <class T> static inline void mvR1(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, 1); }
template <class T> static inline void mvRa(void* s, T*& w, s16 x) { mvR1(s, w, x); }
template <class T> static inline void mvRa(void* s, ptr32<T>& w, s16 x) { T* t = w; mvRa(s, t, x); }
}
#else
template <class T> static inline void mvR1(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, 1); }
template <class T> static inline void mvRa(void* s, T*& w, s16 x) { mvR1(s, w, x); }
#endif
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
void eduSkillSelectSkillUpdate(S24* s) {
/*P*/
    u8* g;
    It3* cur;
    int k;
/*E*/
    *((u8*)s->a54 + 0x54) = 1;
#if TARGET_PC
    g = ((u8*)fe10_p32(*(u32*)(lbl_803CA870)));
#else
    g = *(u8**)lbl_803CA870;
#endif
    cur = (It3*)eduSkillListSelectedEntry(s->a54);
    uiTaskWindowUpdateFirst(s);
    if (cur != eduSkillListSelectedEntry(s->a54)) {
        cur = (It3*)eduSkillListSelectedEntry(s->a54);
        if (helpWindowIsOpen(&lbl_8041EB20) != 0) {
            if (cur != NULL) sha(s->a54, cur);
            else helpWindowClose(&lbl_8041EB20);
        }
    }
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    s->a58->a40 = cur != NULL ? (const char*)skillGetItem(cur) : NULL;
    if ((k & 0x400) && cur != NULL && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        k = unitSkillCapacityMax(g);
        k -= skillTableCapacityUsed(g + 0x12c);
        if (k < 0) k = 0;
        if (skillTableHasKey(g + 0x12c, cur) != 0) {
            msg3(lbl_80371E1C + 0xa3, s, s->a54);
        } else if (k < cur->a1e) {
            msg3(lbl_80371E1C + 0xb5, s, s->a54);
        } else if (skillIsObtainable(cur, g) == 0) {
            msg3(lbl_80371E1C + 0xcc, s, s->a54);
        } else {
            *(int*)(lbl_803CA870 + 0x18) = cur->a1c;
            mvRj(s, s->a54, 0x191);
            soundSfxStart(lbl_80371E1C + 0x40, 0.0f);
            nodeUnblock(s);
        }
    } else if ((k & 0x2000) && helpWindowIsOpen(&lbl_8041EB20) == 0 && cur != NULL) {
        shb(s, s->a54, cur);
    } else if ((k & 0x2800) && helpWindowIsOpen(&lbl_8041EB20) != 0) {
        helpWindowClose(&lbl_8041EB20);
    } else if ((k & 0x800) && helpWindowIsOpen(&lbl_8041EB20) == 0) {
        mvRa(s, s->a54, 0x191);
#if TARGET_PC
        rel2(fe10_ref(s->a54));
#else
        rel2(s->a54);
#endif
        mvRj(s, s->a58, 0x198);
#if TARGET_PC
        rel2(fe10_ref(s->a58));
#else
        rel2(s->a58);
#endif
        soundSfxStart(lbl_80371E1C + 0x50, 0.0f);
        procScriptGotoState(s, 6);
    }
}
extern u8 lbl_8038FA38[], lbl_8038E160[];
void talkOpenById(void*, void*);
void* menuObjectSpawn(const char*, void*);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct W74 { FE10_P32(void) vt; u8 p[0x6c]; int a70; };
#else
struct W74 { void* vt; u8 p[0x6c]; int a70; };
#endif
struct WH { WF w; int a40; int a44; };
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S27 { u8 p[0x68]; FE10_P32(W74) a68; u8 p6c[0xc]; FE10_P32(WH) a78; u8 p7c[0xc]; struct S27_a88_t { FE10_P32(void) a0; u8 p4[0x9c]; FE10_P32(const char) aa0; }; FE10_P32(S27_a88_t) a88; FE10_P32(void) a8c; };
#else
struct S27 { u8 p[0x68]; W74* a68; u8 p6c[0xc]; WH* a78; u8 p7c[0xc]; struct { void* a0; u8 p4[0x9c]; const char* aa0; }* a88; void* a8c; };
#endif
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
void forgeShopKindListBuild(S27* s) {
    {
        W74* r = newW74();
        s->a68 = r;
        if (r != NULL) ((WF*)r)->rc++;
    }
    ((WF*)s->a68)->id = 0;
    ((WF*)s->a68)->a28 = 8;
    ((FP*)s->a68)->v38(0);
    uiSlideTaskInsertEntry(s, s->a68);
    {
        WH* r = newWH();
        s->a78 = r;
        if (r != NULL) r->w.rc++;
    }
    s->a78->w.id = 4;
    s->a78->w.a28 = 8;
    uiSlideTaskInsertEntry(s, s->a78);
    talkOpenById(s->a88->a0, s);
    s->a8c = menuObjectSpawn(lbl_80372600 + 0xc, s);
    rectFadeProcSpawnIn(s->a8c, 0xc);
    { void* t = s; const char* h = s->a88->aa0; setHelpR(t, h); }
}
#if TARGET_PC
FE10_PROTO char * itemSlotNameText(void*);
#else
u32 itemSlotNameText(void*);
#endif
void procBaseStringEditorSpawn(void*, const char*, int, void*);
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S28 { u8 p[0x70]; struct S28_a70_t { u8 p[0x70]; FE10_P32(void*) a70; }; FE10_P32(S28_a70_t) a70; u8 p74[0x14]; struct S28_a88_t { u8 p[0x40]; FE10_P32(void) a40; FE10_P32(void) a44; u8 p48[0x68]; FE10_P32(const char) ab0; }; FE10_P32(S28_a88_t) a88; };
#else
struct S28 { u8 p[0x70]; struct { u8 p[0x70]; void** a70; }* a70; u8 p74[0x14]; struct { u8 p[0x40]; void* a40; void* a44; u8 p48[0x68]; const char* ab0; }* a88; };
#endif
static inline void pick(S28* s) {
    u16 id;
    void** u;
    const char* n;
    Un* r;
    u = s->a70->a70;
#if TARGET_PC
    r = (Un*)fe10_p32(*(const u32*)u);   /* FSlot item: 32-bit slot */
#else
    r = (Un*)u[0];
#endif
    if (r != NULL) id = r->a16; else id = 0;
    n = itemDisplayName(r);
    procBaseStringEditorSpawn((void*)itemSlotNameText(u), n, (u8)id + 0x81, s);
}
void forgeShopItemNameEditOpen(S28* s) {
    pick(s);
    talkWindowResetForMessage(s->a88->a44);
    { void* t = s; const char* h = s->a88->ab0; setHelpR(t, h); }
}
void forgeShopItemMessageShowAlt(S28* s) {
    pick(s);
    talkWindowResetForMessage(s->a88->a40);
    { void* t = s; const char* h = s->a88->ab0; setHelpR(t, h); }
}
}
