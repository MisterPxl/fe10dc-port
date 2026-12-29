#include "game/names.h"
/* forgeCardPanelLayout: round m1, exact (from equiv/fn_8021D17C.cpp, sched 12 words). The fix: width and height
   through the wW/wH accessors in the setI2 call, and the centre through a setter inline
   setC(w, wW(w) >> 1, wH(w) >> 1) (arguments are evaluated last to first). */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

void fn_80079210(void*);
void uiListWindowDtor(void*, int);
void gSceneDeferredCallAdd(void*, void*);
void shopPreviewModelFree(void*);
void gActorDestroy(void*);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void*);
#endif
void itemSlotDtor(void*, int);
void* uiNodeMapPoint(void*, void*, void*);
void gfxStateBegin(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxStateEnd(void);
extern void* lbl_8038FAA0[];

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct W {
    FE10_P32(void) vt;
    int rc;
    s16 id;
    s16 x0, y0, x1, y1;
    s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c;
    s16 tx, ty;
};
#else
struct W {
    void* vt;
    int rc;
    s16 id;
    s16 x0, y0, x1, y1;
    s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c;
    s16 tx, ty;
};
#endif
static inline s16 wW(W* w) { return w->x1 - w->x0; }
static inline s16 wH(W* w) { return w->y1 - w->y0; }
static inline void setI2(W* w, int a, int b, int c, int d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
static inline void setI(W* w, s16 a, s16 b, s16 c, s16 d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }

#define FREE_FN(name) \
void* name(void* p, int del) { \
    if (p != NULL && del > 0) { \
        fn_80079210(p); \
    } \
    return p; \
}

void shopDetailWindowLayout(W* w);

int shopListWindowGetSelection(u8* o);

u8 shopListWindowGetFocus(u8* o);

int shopListWindowScrollOffset(u8* o);

void shopListWindowViewSet(W* w);

int forgeOptionWindowGetColour(u8* o);

static inline void setC(W* w, s16 a, s16 b) { w->a1a = a; w->a1c = b; }
void forgeCardPanelLayout(W* w) {
    setI2(w, 0, 0, wW(w), wH(w));
    w->tx = 0;
    w->ty = 0;
    setC(w, wW(w) >> 1, wH(w) >> 1);
}
void forgeItemCaptionLayout(W* w);


extern char lbl_8038FB00[];
char* forgeCardListHelpText(void);

void* forgeCardListDtor(void* p, int del);

void forgeCoinPanelLayout(W* w);

int shopListWindowHighlightNone(void);

void* shopListWindowOriginPtr(u8* o);

struct XY { s16 x, y; };
void shopListWindowSetOrigin(u8* o, const XY* p);

void shopListWindowSetSelection(u8* o, s16 v);

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct S6C { FE10_P32(void) vt; u8 p[0x5c]; FE10_P32(void) a60; FE10_P32(void) a64; FE10_P32(void) a68; };
#else
struct S6C { void* vt; u8 p[0x5c]; void* a60; void* a64; void* a68; };
#endif
static inline void s6cBody(S6C* o) {
    o->vt = lbl_8038FAA0;
    if (o->a60 != NULL) gSceneDeferredCallAdd(shopPreviewModelFree, o->a60);
    if (o->a64 != NULL) gSceneDeferredCallAdd(gActorDestroy, o->a64);
    if (o->a68 != NULL) gSceneDeferredCallAdd(fileTableReleaseByHandle, o->a68);
    uiListWindowDtor(o, 0);
}
S6C* shopItemListWindowDtor(S6C* o, int del);

int forgeOptionWindowRowCount(void);

void forgeOptionWindowSetColour(u8* o, s16 v);

S6C* shopGridWindowDtor(S6C* o, int del);

S6C* shopRowsWindowDtor(S6C* o, int del);

struct WX { W w; u8 p[0x5a - sizeof(W)]; };
void eduExpPanelLayout(u8* o);

u32 eduExpPanelCursorPoint(void* o);

void framedPanelDraw(int, int, u32);
void eduSkillDetailFrameDraw(int, int, int, int, int);
void eduSkillIconFrameDraw(int, int, int, int, int);
void eduSkillFrameDraw(int, int, int);
class VW : public VO0N { };
void eduExpPanelDrawFrame(VO0N* o);

void eduSkillDetailPanelDrawFrame(VO0N* o);

void eduSkillIconPanelDrawFrame(VO0N* o);

void eduSkillFramePanelDrawFrame(VO0N* o);

#if TARGET_PC
class V343 { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); }
};
#else
class V343 { public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(int);
};
#endif
void eduSkillFramePanelDraw(V343* o, int a);

void eduSkillFramePanelLayout(W* w);

void eduSkillIconPanelLayout(W* w);



f32 unitBonusExpCost(void*, int n);
f32 eduExpBonusCostFor(void* a, void* b);

void eduSkillDetailPanelLayout(W* w);

void eduExpProcNop(void);


void* uiTaskWindowFindById(void*, int, int);
void* messageWindowBuildYesNo(const char*, const char*);
void* menuNodeCreate(void*, void*, int);
void messageArgSetInt(int, int);
void uiFadeTaskCreateOut(void*, void*, int);
void uiTaskWindowRemove(void*, void*, int);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
extern u8 lbl_803CA870[0x130];
extern char lbl_80371CCC[];
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Sc2 { u8 p[0x40]; u8 a40; u8 p41[3]; int a44; FE10_P32(void) a48; FE10_P32(void) a4c; FE10_P32(void) a50; FE10_P32(void) a54; struct Sc2_a58_t { u8 p[0x40]; FE10_P32(void) a40; f32 a44; int a48; }; FE10_P32(Sc2_a58_t) a58; };
#else
struct Sc2 { u8 p[0x40]; u8 a40; u8 p41[3]; int a44; void* a48; void* a4c; void* a50; void* a54; struct { u8 p[0x40]; void* a40; f32 a44; int a48; }* a58; };
#endif
#if TARGET_PC
struct Wi { u8 p[0x40]; FE10_P32(const char) a40; u8 p44[0x20]; FE10_P32(const char) a64; };
#else
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
#endif
static inline void setHelp(void* s, const char* const& str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
void eduExpAssignConfirmOpen(Sc2* s);

void eduExpAssignPanesSlideOut(Sc2* s);

extern char lbl_803CAB38[];
u8* gameDataSettingsPtr(void*);
#if TARGET_PC
FE10_PROTO void unitListWindowCursorToEntry(void*, p32arg);
#else
void unitListWindowCursorToEntry(void*, int);
#endif
#define HLP5(name, off) \
void name(Sc2* s) { \
    void* w = uiTaskWindowFindById(s, 0x81, 0); \
    switch (s->a40) { \
    case 5: \
        if (w != NULL) unitListWindowCursorToEntry(w, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + off)); \
    } \
    procScriptGotoState(s, s->a40); \
}



#if TARGET_PC
FE10_PROTO void* procCreate(void*, p32arg);
FE10_PROTO void* spriteCreateActive(void*, p32arg);
#else
void* procCreate(void*, int);
void* spriteCreateActive(void*, int);
#endif
void uiWindowTaskInit(void*);
extern void* lbl_8038FC40[];
struct P5C { u8 p[0x40]; u8 a40; int b, c, d, e, f, g; };
static inline P5C* mk5C(int x) {
    P5C* o;
    if (x != 0) {
        o = (P5C*)spriteCreateActive(lbl_8038FC40, x);
    } else {
        o = (P5C*)procCreate(lbl_8038FC40, x);
    }
    if (o != NULL) {
        uiWindowTaskInit(o);
        o->a40 = 0; o->b = 0; o->c = 0; o->d = 0; o->e = 0; o->f = 0; o->g = 0;
    }
    return o;
}
P5C* procBaseEduExpSpawn(int x);

P5C* procBaseEduExpSpawnAt(int x);

f32 easeValue(f32, f32, f32, f32, int);
#if TARGET_PC
struct S38 { u8 p[0x30]; FE10_P32(u8) a30; int a34; };
#else
struct S38 { u8 p[0x30]; u8* a30; int a34; };
#endif
void basesUnitSkillListAnimFadeOutStep(S38* o);

int unitExpUntilLevelCap(void*);
f32 gameDataBonusExpGet(void*);
int eduExpCanAssignAny(void* o);

void battleResultsWriteBack(void*);
int sallyProcIsRunning(void);
void classChangeSpawnKind1(void*, void*);
void classChangeSpawnKind3(void*, void*);
extern char lbl_803C8E80[];
void eduExpCommitEffects(void* a);

int skillTableCapacityUsed(void*);
void fn_8007E164x(void);
#if TARGET_PC
FE10_PROTO void skillRowDrawEntry(void*, int, int, int, p32arg);
#else
void skillRowDrawEntry(void*, int, int, int, int);
#endif
#if TARGET_PC
struct ItemRef { FE10_P32(void) p; u8 a; bool b; };
#else
struct ItemRef { void* p; u8 a; bool b; };
#endif
#if TARGET_PC
class V3018 { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); }
};
#else
class V3018 { public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*);
};
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WZ { FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c; s16 tx, ty; u8 p22[0x16]; u32 flags; u8 p3c[4]; FE10_P32(void) a40; u8 p44[4]; FE10_P32(void) a48; };
#else
struct WZ { void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c; s16 tx, ty; u8 p22[0x16]; u32 flags; u8 p3c[4]; void* a40; u8 p44[4]; void* a48; };
#endif
static inline int isZ(u8 v) { return v == 0; }
#define DRAWREF(name, fld) \
void name(V3018* o, void* a) { \
    WZ* w = (WZ*)o; \
    ItemRef r; \
    o->v30(); \
    o->v18(a); \
    gfxStateBegin(); \
    gfxStateLoadTexture(0, (u16)(w->flags | 3)); \
    gfxStateEnd(); \
    { int x = w->tx; int y = w->ty; \
    r.p = w->fld; \
    r.a = 2; \
    r.b = 0; \
    if (r.p != NULL) r.b = *((u8*)r.p + 0x20) == 0; \
    skillRowDrawEntry(&r, 1, x, y, 0); } \
    o->v34(a); \
}



static inline f32 uc2(void* a, int b) {
    f32 v = unitBonusExpCost(a, b);
    if (v < 1.0f) v = 1.0f;
    return v;
}
static inline f32 unlockCost(void* a, int b) {
    f32 v;
    if (b == 0) {
        v = 0.0f;
    } else {
        v = uc2(a, b);
    }
    return v;
}
#if TARGET_PC
struct S4C2 { u8 p[0x40]; FE10_P32(void) a40; u8 p44[4]; int a48; };
#else
struct S4C2 { u8 p[0x40]; void* a40; u8 p44[4]; int a48; };
#endif
bool eduExpPanelCostEnough(const S4C2* o);

extern "C" double __fabs(double);
#if TARGET_PC
struct S48 { u8 p[0x40]; f32 a40; FE10_P32(u8) a44; };
#else
struct S48 { u8 p[0x40]; f32 a40; u8* a44; };
#endif
bool eduSkillCapacityGaugeIsMoving(const S48* o);

extern char lbl_80371B80[];
int soundSfxFindByName(const char*);
void soundSfxStopByName(const char*, f32);
void soundSfxStart(const char*, f32);
#if TARGET_PC
FE10_PROTO ptr32<void> unitSkillCapacityMax(void*);
#else
void* unitSkillCapacityMax(void*);
#endif
#if TARGET_PC
FE10_PROTO void capacityRingGaugeDrawThunk(ptr32<const void>, f32, f32, f32);
#else
void capacityRingGaugeDrawThunk(void*, f32, f32, f32);
#endif
static inline void sfxLoop(const char* s) {
    if ((s8)soundSfxFindByName(s) < 0) soundSfxStart(s, 0.0f);
}
void capacityGaugeStep(V3018* o0, void* a);


#if TARGET_PC
FE10_PROTO int skillTableHasKey(void*, p32arg);
FE10_PROTO void skillTableRemoveKey(void*, p32arg);
#else
int skillTableHasKey(void*, int);
void skillTableRemoveKey(void*, int);
#endif
void skillTableCompact(void*);
#if TARGET_PC
FE10_PROTO void skillTableAddRecord(void*, p32arg, int, int);
#else
void skillTableAddRecord(void*, int, int, int);
#endif
u8 skillTableCountRestricted(void*);
void uiListWindowDtor(void*, int);
#if TARGET_PC
struct Pan { u8 p[0x5c]; FE10_P32(u8) a5c; int a60; int a64; s16 a68; u8 p6a[2]; f32 a6c; };
#else
struct Pan { u8 p[0x5c]; u8* a5c; int a60; int a64; s16 a68; u8 p6a[2]; f32 a6c; };
#endif
#if TARGET_PC
struct Tw { u8 p[0x30]; FE10_P32(Pan) a30; int a34; int a38; };
#else
struct Tw { u8 p[0x30]; Pan* a30; int a34; int a38; };
#endif
static inline void twOff(Tw* o) {
    u8* u = o->a30->a5c;
    if (skillTableHasKey(u + 300, o->a38) != 0) {
        skillTableRemoveKey(u + 300, o->a38);
        skillTableCompact(u + 300);
    }
}
static inline void twOn(Tw* o) {
    u8* u = o->a30->a5c;
    if (skillTableHasKey(u + 300, o->a38) == 0) {
        skillTableAddRecord(u + 300, o->a38, 2, 0);
    }
}
void skillAnimRemoveApply(Tw* o);

static inline int twLt(Tw* o) {
    s16 c = o->a30->a68;
    return c < skillTableCountRestricted(o->a30->a5c + 300);
}
int anyLearnedSkillAfterCond(Tw* o);

void skillAnimRemoveStep(Tw* o);

void skillAnimRemoveStart(Tw* o);

void basesUnitSkillListAnimProcDtorRemove(Tw* o);

void basesUnitSkillListAnimFadeStep(Tw* o);

void basesUnitSkillListAnimProcStep(Tw* o);

void skillAnimAddStep(Tw* o);

void skillAnimAddStart(Tw* o);

void basesUnitSkillListAnimProcDtorAdd(Tw* o);

void* eduUnitListDtor(void* p, int del);

void eduUnitListLayout(W* w);

#if TARGET_PC
struct WL { u8 p[0x1e]; s16 tx, ty; u8 p22[0x50 - 0x22]; s16 cur; u8 p52[6]; s16 rowH; u8 p5a[2]; FE10_P32(u8) a5c; };
#else
struct WL { u8 p[0x1e]; s16 tx, ty; u8 p22[0x50 - 0x22]; s16 cur; u8 p52[6]; s16 rowH; u8 p5a[2]; u8* a5c; };
#endif
u32 eduUnitListCursorPoint(const WL* o);

void eduUnitSkillListSetUnit(WL* o, u8* u);

extern void* lbl_8038FDC8[];
void skillAddAnimSpawn(WL* o, int k, int par);

#if TARGET_PC
struct F7C { u8 p[0x78]; FE10_P32(u8(void*, void*)) f; FE10_P32(void) arg; };
#else
struct F7C { u8 p[0x78]; u8 (*f)(void*, void*); void* arg; };
#endif
u32 eduUnitListRowState(F7C* o, void* a);

#if TARGET_PC
struct F84 { u8 p[0x80]; FE10_P32(u8(void*, void*)) f; FE10_P32(void) arg; };
#else
struct F84 { u8 p[0x80]; u8 (*f)(void*, void*); void* arg; };
#endif
u32 eduSkillListRowSelectable(F84* o, void* a);

void captionLabelDraw(int, int, int, int, int, int, int);
void eduUnitListMarkerDraw(void* o, int x, int y, int w, int h, int c);

void eduSkillListMarkerDraw(void* o, int x, int y, int w, int h, int c);

void eduUnitListUpdate(VO0N* o);

void eduSkillListUpdate(VO0N* o);

void panelBorderDraw(int, int, int, int, u32);
void eduSkillListBorderDraw(VO0N* o);

int eduSkillListPageRows(void);

s16 eduSkillListCellWidth(const u8* o);

void eduSkillListSetupNop(void);

void eduSkillListFinishNop(void);

#if TARGET_PC
struct LN { FE10_P32(LN) prev; FE10_P32(LN) next; FE10_P32(void) val; };
#else
struct LN { LN* prev; LN* next; void* val; };
#endif
#if TARGET_PC
struct LS { int size; FE10_P32(LN) prev; FE10_P32(LN) next; };
#else
struct LS { int size; LN* prev; LN* next; };
#endif
static inline void lsClear(LS* l) {
    LN* p = l->next;
    LN* e = (LN*)&l->prev;
    if (p != e) {
        LN* last = e->prev;
        p->prev->next = last->next;
        last->next->prev = p->prev;
        while (p != e) {
            LN* t = p;
            p = p->next;
            fn_80079210(t);
            l->size--;
        }
    }
}
void eduSkillListClear(u8* o);

struct LSO { u8 pad[0x74]; LS l; };
void* eduSkillListDtor(u8* o, int del);

}