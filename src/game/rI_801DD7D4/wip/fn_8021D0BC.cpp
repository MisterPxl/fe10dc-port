#include "game/names.h"
/* Near misses, snapshot of the batch before pruning:
   forgeCardPanelLayout: 12 of 20 words differ
   eduExpPanelCostEnough: 26 of 42 words differ
   capacityGaugeStep: 68 of 90 words differ
   eduUnitListCursorPoint: 3 of 25 words differ
   Each function also exists in the live file unless listed here. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

void fn_80079210(void*);
void uiListWindowDtor(void*, int);
void gSceneDeferredCallAdd(void*, void*);
void shopPreviewModelFree(void*);
void gActorDestroy(void*);
void fileTableReleaseByHandle(void*);
void itemSlotDtor(void*, int);
void* uiNodeMapPoint(void*, void*, void*);
void gfxStateBegin(void);
void gfxStateLoadTexture(int, u32);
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

void shopDetailWindowLayout(W* w) {
    setI(w, 4, 4, wW(w) - 4, wH(w) - 4);
    w->tx = 0;
    w->ty = 0;
}
int shopListWindowGetSelection(u8* o) { return *(s16*)(o + 0x4e); }
u8 shopListWindowGetFocus(u8* o) { return o[0x4c]; }
int shopListWindowScrollOffset(u8* o) { return *(s16*)(o + 0x56); }
void shopListWindowViewSet(W* w) {
    setI(w, 10, 3, wW(w) - 10, wH(w) - 3);
    w->tx = 6;
    w->ty = 1;
}
int forgeOptionWindowGetColour(u8* o) { return *(s16*)(o + 0x74); }
void forgeCardPanelLayout(W* w) {
    int h = w->y1 - w->y0;
    int ww = w->x1 - w->x0;
    setI2(w, 0, 0, ww, h);
    w->tx = 0;
    w->ty = 0;
    w->a1a = (s16)ww >> 1;
    w->a1c = (s16)h >> 1;
}
void forgeItemCaptionLayout(W* w) {
    setI(w, 3, 3, wW(w) - 3, wH(w) - 3);
    w->tx = 0xc;
    w->ty = 0xe0;
}
FREE_FN(forgeItemCaptionDtor)
extern char lbl_8038FB00[];
char* forgeCardListHelpText(void) { return lbl_8038FB00; }
void* forgeCardListDtor(void* p, int del) {
    if (p != NULL) {
        uiListWindowDtor(p, 0);
        if (del > 0) fn_80079210(p);
    }
    return p;
}
void forgeCoinPanelLayout(W* w) {
    setI2(w, 0, 0, wW(w), wH(w));
    w->tx = 0x20;
    w->ty = 0;
}
FREE_FN(forgeCoinPanelDtor)
int shopListWindowHighlightNone(void) { return 0; }
void* shopListWindowOriginPtr(u8* o) { return o + 0x50; }
struct XY { s16 x, y; };
void shopListWindowSetOrigin(u8* o, const XY* p) { *(XY*)(o + 0x50) = *p; }
void shopListWindowSetSelection(u8* o, s16 v) { *(s16*)(o + 0x4e) = v; }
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
S6C* shopItemListWindowDtor(S6C* o, int del) {
    if (o != NULL) {
        if (o != NULL) s6cBody(o);
        if (del > 0) fn_80079210(o);
    }
    return o;
}
int forgeOptionWindowRowCount(void) { return 7; }
void forgeOptionWindowSetColour(u8* o, s16 v) { *(s16*)(o + 0x74) = v; }
S6C* shopGridWindowDtor(S6C* o, int del) {
    if (o != NULL) {
        itemSlotDtor((u8*)o + 0x70, -1);
        if (o != NULL) {
            s6cBody(o);
        }
        if (del > 0) fn_80079210(o);
    }
    return o;
}
FREE_FN(shopGridWindowFreeDtor)
S6C* shopRowsWindowDtor(S6C* o, int del) {
    if (o != NULL) {
        if (o != NULL) s6cBody(o);
        if (del > 0) fn_80079210(o);
    }
    return o;
}
struct WX { W w; u8 p[0x5a - sizeof(W)]; };
void eduExpPanelLayout(u8* o) {
    W* w = (W*)o;
    setI(w, 0, 0, wW(w), wH(w));
    w->tx = 0x130;
    w->ty = 0x22;
    *(s16*)(o + 0x5a) = 0xc1;
    *(s16*)(o + 0x5c) = 0x1c;
    *(s16*)(o + 0x5e) = 0;
    *(s16*)(o + 0x82) = 0xc1;
    *(s16*)(o + 0x84) = 0x66;
    *(s16*)(o + 0x86) = 0;
    *(s16*)(o + 0xaa) = 0x61;
    *(s16*)(o + 0xac) = 0x41;
    *(s16*)(o + 0xae) = 0;
    *(s16*)(o + 0xd2) = 0x120;
    *(s16*)(o + 0xd4) = 0x41;
    *(s16*)(o + 0xd6) = 0;
    *(s16*)(o + 0xfa) = 0x184;
    *(s16*)(o + 0xfc) = 0x4f;
    *(s16*)(o + 0xfe) = 0;
}
u32 eduExpPanelCursorPoint(void* o) {
    u32 r; XY p;
    p.x = 0xc1;
    p.y = 0x41;
    return *(u32*)uiNodeMapPoint(o, &r, &p);
}
void framedPanelDraw(int, int, u32);
void eduSkillDetailFrameDraw(int, int, int, int, int);
void eduSkillIconFrameDraw(int, int, int, int, int);
void eduSkillFrameDraw(int, int, int);
class VW : public VO0N { };
void eduExpPanelDrawFrame(VO0N* o) {
    o->v14();
    framedPanelDraw(0, 0, *(u32*)((u8*)o + 0x38));
}
void eduSkillDetailPanelDrawFrame(VO0N* o) {
    o->v14();
    eduSkillDetailFrameDraw(0, 0, (s16)(((W*)o)->x1 - ((W*)o)->x0), (s16)(((W*)o)->y1 - ((W*)o)->y0), 0x10);
}
void eduSkillIconPanelDrawFrame(VO0N* o) {
    o->v14();
    eduSkillIconFrameDraw(0, 0, (s16)(((W*)o)->x1 - ((W*)o)->x0), (s16)(((W*)o)->y1 - ((W*)o)->y0), 0x10);
}
void eduSkillFramePanelDrawFrame(VO0N* o) {
    o->v14();
    eduSkillFrameDraw(0, 0, 0x10);
}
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
void eduSkillFramePanelDraw(V343* o, int a) { o->v30(); o->v34(a); }
FREE_FN(eduSkillLabelWindowDtor)
void eduSkillFramePanelLayout(W* w) {
    setI2(w, 0, 0, wW(w), wH(w));
    w->tx = 0x20;
    w->ty = 0;
}
FREE_FN(eduSkillFramePanelDtor)
void eduSkillIconPanelLayout(W* w) {
    setI(w, 3, 3, wW(w) - 3, wH(w) - 3);
    w->tx = 0x18;
    w->ty = 6;
}
FREE_FN(eduSkillIconPanelDtor)

f32 unitBonusExpCost(void*, int n);
f32 eduExpBonusCostFor(void* a, void* b) {
    f32 v;
    if (b == NULL) {
        v = 0.0f;
    } else {
        v = unitBonusExpCost(a, (int)b);
        if (v < 1.0f) v = 1.0f;
    }
    return v;
}

void eduSkillDetailPanelLayout(W* w) {
    setI(w, 3, 3, wW(w) - 3, wH(w) - 3);
    w->tx = 0x18;
    w->ty = 6;
}
FREE_FN(eduSkillDetailPanelDtor)
void eduExpProcNop(void) {}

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
struct Sc2 { u8 p[0x40]; u8 a40; u8 p41[3]; int a44; void* a48; void* a4c; void* a50; void* a54; struct { u8 p[0x40]; void* a40; f32 a44; int a48; }* a58; };
#if TARGET_PC
struct Wi { u8 p[0x40]; FE10_P32(const char) a40; u8 p44[0x20]; FE10_P32(const char) a64; };
#else
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
#endif
static inline void setHelp(void* s, const char* const& str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }

void eduExpAssignConfirmOpen(Sc2* s) {
    Wi* t = (Wi*)uiTaskWindowFindById(s, 0x80, 0);
    messageArgSetInt(0, s->a58->a48);
    t->a40 = lbl_80371CCC + 0xaf;
    {
        u8* m = (u8*)messageWindowBuildYesNo(0, 0);
        *(s16*)(m + 8) = 0x180;
        *(s16*)(m + 0xa) = 0x1b;
        m[0x24] = 1;
        menuNodeCreate(m, s, 0);
    }
    setHelp(s, lbl_80371CCC + 0xcb);
}
void eduExpAssignPanesSlideOut(Sc2* s) {
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        uiFadeTaskCreateOut(s, s->a54, 0);
        uiFadeTaskCreateOut(s, s->a48, 0);
        uiFadeTaskCreateOut(s, s->a4c, 0);
        uiFadeTaskCreateOut(s, s->a50, 0);
        uiFadeTaskCreateOut(s, s->a58, 0);
        {
            void* h = uiTaskWindowFindById(s, -0x1000, 0);
            if (h != NULL) uiTaskWindowRemove(s, h, 0);
        }
        break;
    case 0x80:
        procScriptGotoState(s, 7);
        break;
    }
}
extern char lbl_803CAB38[];
u8* gameDataSettingsPtr(void*);
void unitListWindowCursorToEntry(void*, int);
#define HLP5(name, off) \
void name(Sc2* s) { \
    void* w = uiTaskWindowFindById(s, 0x81, 0); \
    switch (s->a40) { \
    case 5: \
        if (w != NULL) unitListWindowCursorToEntry(w, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + off)); \
    } \
    procScriptGotoState(s, s->a40); \
}
HLP5(eduExpReturnFromUnitInfo, 0x24)
HLP5(eduExpReturnFromUnitList, 0x28)

void* procCreate(void*, int);
void* spriteCreateActive(void*, int);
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
P5C* procBaseEduExpSpawn(int x) { return mk5C(x); }
P5C* procBaseEduExpSpawnAt(int x) {
    P5C* o = mk5C(x);
    procScriptGotoState(o, 0xd);
    return o;
}
f32 easeValue(f32, f32, f32, f32, int);
#if TARGET_PC
struct S38 { u8 p[0x30]; FE10_P32(u8) a30; int a34; };
#else
struct S38 { u8 p[0x30]; u8* a30; int a34; };
#endif
void basesUnitSkillListAnimFadeOutStep(S38* o) {
    int t = ++o->a34;
    if (t >= 0x1e) {
        o->a34 = 0;
        *(int*)(o->a30 + 0x64) = 0;
        nodeUnblock(o);
    } else {
        *(f32*)(o->a30 + 0x6c) = easeValue(1.0f, 0.0f, (f32)t, 30.0f, 5);
    }
}
int unitExpUntilLevelCap(void*);
f32 gameDataBonusExpGet(void*);
int eduExpCanAssignAny(void* o) {
    int r = 0;
    if (unitExpUntilLevelCap(o) > 0) {
        f32 a = eduExpBonusCostFor(o, (void*)1);
        if (gameDataBonusExpGet(lbl_803CAB38) >= a) r = 1;
    }
    return r;
}
void battleResultsWriteBack(void*);
int sallyProcIsRunning(void);
void classChangeSpawnKind1(void*, void*);
void classChangeSpawnKind3(void*, void*);
extern char lbl_803C8E80[];
void eduExpCommitEffects(void* a) {
    battleResultsWriteBack(lbl_803C8E80);
    if (*(u32*)(lbl_803C8E80 + 0x15ec) & 0x10) {
        if (sallyProcIsRunning() != 0) {
#if TARGET_PC
            classChangeSpawnKind3(((void*)fe10_p32(*(u32*)(lbl_803CA870))), a);
#else
            classChangeSpawnKind3(*(void**)lbl_803CA870, a);
#endif
        } else {
#if TARGET_PC
            classChangeSpawnKind1(((void*)fe10_p32(*(u32*)(lbl_803CA870))), a);
#else
            classChangeSpawnKind1(*(void**)lbl_803CA870, a);
#endif
        }
    }
}
int skillTableCapacityUsed(void*);
void fn_8007E164x(void);
void skillRowDrawEntry(void*, int, int, int, int);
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
DRAWREF(eduSkillDetailPanelDraw, a40)
DRAWREF(eduSkillIconPanelDraw, a48)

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
bool eduExpPanelCostEnough(const S4C2* o) {
    int n = o->a48;
    bool r = unitExpUntilLevelCap(o->a40) - n > 0;
    if (r) {
        f32 c = unlockCost(o->a40, n + 1);
        r = gameDataBonusExpGet(lbl_803CAB38) >= c;
    }
    return r;
}
extern "C" double __fabs(double);
#if TARGET_PC
struct S48 { u8 p[0x40]; f32 a40; FE10_P32(u8) a44; };
#else
struct S48 { u8 p[0x40]; f32 a40; u8* a44; };
#endif
bool eduSkillCapacityGaugeIsMoving(const S48* o) {
    int n = skillTableCapacityUsed(o->a44 + 0x12c); f32 a = o->a40; return (f32)__fabs((f32)n - a) >= 1.1920929e-07f;
}
extern char lbl_80371B80[];
int soundSfxFindByName(const char*);
void soundSfxStopByName(const char*, f32);
void soundSfxStart(const char*, f32);
void* unitSkillCapacityMax(void*);
void capacityRingGaugeDrawThunk(void*, f32, f32, f32);
static inline void sfxLoop(const char* s) {
    if ((s8)soundSfxFindByName(s) < 0) soundSfxStart(s, 0.0f);
}
void capacityGaugeStep(V3018* o0, void* a) {
    S48* o = (S48*)o0;
    f32 t;
    o0->v18(a);
    {
    int n = skillTableCapacityUsed(o->a44 + 0x12c);
    f32 c = o->a40;
    t = (f32)n;
    if (c < t) {
        o->a40 += 0.2f;
        if (o->a40 > t) o->a40 = t;
        sfxLoop(lbl_80371B80 + 0xb1);
    } else if (c > t) {
        o->a40 -= 0.2f;
        if (o->a40 < t) o->a40 = t;
        sfxLoop(lbl_80371B80 + 0xb1);
    } else {
        soundSfxStopByName(lbl_80371B80 + 0xb1, 0.0f);
    }
    }
    {
        f32 z = o->a40;
        int x = 0x41; int y = 0x2c;
        capacityRingGaugeDrawThunk(unitSkillCapacityMax(o->a44), x, y, z);
    }
}

int skillTableHasKey(void*, int);
void skillTableRemoveKey(void*, int);
void skillTableCompact(void*);
void skillTableAddRecord(void*, int, int, int);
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
void skillAnimRemoveApply(Tw* o) { twOff(o); }
static inline int twLt(Tw* o) {
    s16 c = o->a30->a68;
    return c < skillTableCountRestricted(o->a30->a5c + 300);
}
int anyLearnedSkillAfterCond(Tw* o) { return twLt(o); }
void skillAnimRemoveStep(Tw* o) {
    int t = ++o->a34;
    if (t >= 0x1e) {
        o->a34 = 0;
        o->a30->a64 = 1;
        o->a30->a6c = 1.0f;
        twOff(o);
        nodeUnblock(o);
    } else {
        o->a30->a6c = easeValue(1.0f, 0.0f, (f32)t, 30.0f, 5);
    }
}
void skillAnimRemoveStart(Tw* o) {
    o->a34 = 0;
    o->a30->a64 = 2;
    o->a30->a6c = 1.0f;
}
void basesUnitSkillListAnimProcDtorRemove(Tw* o) {
    twOff(o);
    o->a30->a64 = 0;
}
void basesUnitSkillListAnimFadeStep(Tw* o) {
    int t = ++o->a34;
    if (t >= 0x1e) {
        o->a34 = 0;
        o->a30->a64 = 0;
        nodeUnblock(o);
    } else {
        o->a30->a6c = easeValue(0.0f, 1.0f, (f32)t, 30.0f, 5);
    }
}
void basesUnitSkillListAnimProcStep(Tw* o) { twOn(o); }
void skillAnimAddStep(Tw* o) {
    int t = ++o->a34;
    if (t >= 0x1e) {
        o->a34 = 0;
        o->a30->a64 = 2;
        o->a30->a6c = 0.0f;
        twOn(o);
        nodeUnblock(o);
    } else {
        o->a30->a6c = easeValue(0.0f, 1.0f, (f32)t, 30.0f, 5);
    }
}
void skillAnimAddStart(Tw* o) {
    o->a34 = 0;
    if (twLt(o)) {
        o->a30->a64 = 1;
    } else {
        o->a30->a64 = 2;
    }
    o->a30->a6c = 0.0f;
}
void basesUnitSkillListAnimProcDtorAdd(Tw* o) {
    twOn(o);
    o->a30->a64 = 0;
}
void* eduUnitListDtor(void* p, int del) {
    if (p != NULL) {
        uiListWindowDtor(p, 0);
        if (del > 0) fn_80079210(p);
    }
    return p;
}
void eduUnitListLayout(W* w) {
    setI(w, 2, 5, wW(w) - 2, wH(w) - 5);
    w->tx = 0x18;
    w->ty = 4;
}
#if TARGET_PC
struct WL { u8 p[0x1e]; s16 tx, ty; u8 p22[0x50 - 0x22]; s16 cur; u8 p52[6]; s16 rowH; u8 p5a[2]; FE10_P32(u8) a5c; };
#else
struct WL { u8 p[0x1e]; s16 tx, ty; u8 p22[0x50 - 0x22]; s16 cur; u8 p52[6]; s16 rowH; u8 p5a[2]; u8* a5c; };
#endif
u32 eduUnitListCursorPoint(const WL* o) {
    u32 r; XY p;
    s16 y, x;
    if (o->cur < 0) {
        y = 0;
        x = 0;
    } else {
        x = o->tx;
        y = o->cur * o->rowH + o->ty;
    }
    p.x = x;
    p.y = y;
    return *(u32*)uiNodeMapPoint((void*)o, &r, &p);
}
void eduUnitSkillListSetUnit(WL* o, u8* u) {
    o->a5c = u;
    { bool z = skillTableCountRestricted(u + 300) == 0; o->cur = -z; }
}
extern void* lbl_8038FDC8[];
void skillAddAnimSpawn(WL* o, int k, int par) {
    Tw* t = (Tw*)spriteCreateActive(lbl_8038FDC8, par);
    *(s16*)((u8*)o + 0x68) = skillTableCountRestricted(o->a5c + 300);
    *(WL**)&t->a30 = o;
    t->a38 = k;
    procScriptGotoState(t, 0);
}
#if TARGET_PC
struct F7C { u8 p[0x78]; FE10_P32(u8(void*, void*)) f; FE10_P32(void) arg; };
#else
struct F7C { u8 p[0x78]; u8 (*f)(void*, void*); void* arg; };
#endif
u32 eduUnitListRowState(F7C* o, void* a) {
    u32 r = 1;
    if (o->f != NULL) {
        r = o->f(a, o->arg) != 0;
    }
    return r;
}
#if TARGET_PC
struct F84 { u8 p[0x80]; FE10_P32(u8(void*, void*)) f; FE10_P32(void) arg; };
#else
struct F84 { u8 p[0x80]; u8 (*f)(void*, void*); void* arg; };
#endif
u32 eduSkillListRowSelectable(F84* o, void* a) {
    u32 r = 1;
    if (o->f != NULL) {
        r = o->f(a, o->arg) != 0;
    }
    return r;
}
void captionLabelDraw(int, int, int, int, int, int, int);
void eduUnitListMarkerDraw(void* o, int x, int y, int w, int h, int c) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x18, 0x19, 0x4c, c);
}
void eduSkillListMarkerDraw(void* o, int x, int y, int w, int h, int c) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x17, 0x19, 0x4c, c);
}
void eduUnitListUpdate(VO0N* o) { o->v24(); }
void eduSkillListUpdate(VO0N* o) { o->v24(); }
void panelBorderDraw(int, int, int, int, u32);
void eduSkillListBorderDraw(VO0N* o) {
    o->v14();
    panelBorderDraw(0, 0, (s16)(((W*)o)->x1 - ((W*)o)->x0), (s16)(((W*)o)->y1 - ((W*)o)->y0), *(u32*)((u8*)o + 0x38));
}
int eduSkillListPageRows(void) { return 5; }
s16 eduSkillListCellWidth(const u8* o) {
    return (s16)(*(s16*)(o + 0x16) - *(s16*)(o + 0x12)) / *(s16*)(o + 0x60);
}
void eduSkillListSetupNop(void) {}
void eduSkillListFinishNop(void) {}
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
void eduSkillListClear(u8* o) {
    lsClear((LS*)(o + 0x74));
    *(s16*)(o + 0x56) = 0;
}
struct LSO { u8 pad[0x74]; LS l; };
void* eduSkillListDtor(u8* o, int del) {
    if (o != NULL) {
        LS* l = (LS*)((u32)o + 0x74);
        if (l != NULL) if (l != NULL) { if (l != NULL) {
            LSO* s = (LSO*)o;
            LN* e;
            LN* p = s->l.next;
            e = (LN*)&s->l.prev;
            if (p != e) {
                LN* last = e->prev;
                p->prev->next = last->next;
                last->next->prev = p->prev;
                while (p != e) {
                    LN* t = p;
                    p = p->next;
                    fn_80079210(t);
                    s->l.size--;
                }
            }
        } }
        uiListWindowDtor(o, 0);
        if (del > 0) fn_80079210(o);
    }
    return o;
}
}
