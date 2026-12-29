#include "game/names.h"
/* Near misses, snapshot of the batch before pruning:
   nameEntryCommandListDtor: 34 of 42 words differ
   nameEntryRowCountForKind: 14 of 32 words differ
   nameEntryRowKeyAt: 8 of 31 words differ
   Each function also exists in the live file unless listed here. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

void fn_80079210(void*);
void* uiTaskWindowFindById(void*, int, int);
void* messageWindowBuildYesNo(const char*, const char*);
void* menuNodeCreate(void*, void*, int);
void* messageTextResolve(const char*);
void procScriptGotoState(void*, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiFadeTaskCreateOut(void*, void*, int);
void uiWindowTaskDestroy(void*, int);
void* procCreate(void*, int);
void* spriteCreateActive(void*, int);
void uiWindowTaskInit(void*);
void* uiNodeMapPoint(void*, void*, void*);
extern char lbl_803CAB38[];
u8* gameDataSettingsPtr(void*);
void unitListWindowCursorToEntry(void*, int);
void unitPanelModelAttach(void*, int);
struct XY { s16 x, y; };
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
static inline void setI(W* w, s16 a, s16 b, s16 c, s16 d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
#define FREE_FN(name) \
void* name(void* p, int del) { \
    if (p != NULL && del > 0) { \
        fn_80079210(p); \
    } \
    return p; \
}
int skillIsObtainable(void*, void*);
#if TARGET_PC   /* filter of the skill list (eduSkillPanesBuild): the list hands its entry over as a 32-bit Wii address */
u8 scriptCanObtainSkill(int a, void* b) { return skillIsObtainable(fe10_p32((u32)a), b); }
#else
u8 scriptCanObtainSkill(void* a, void* b) { return skillIsObtainable(a, b); }
#endif
#if TARGET_PC
struct Wi { u8 p[0x40]; FE10_P32(const char) a40; u8 p44[0x20]; FE10_P32(const char) a64; };
#else
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
#endif
static inline void setHelp(void* s, const char* const& str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
extern char lbl_80371E1C[];
void eduSkillDropConfirmOpen(void* s) {
    u8* m = (u8*)messageWindowBuildYesNo(0, 0);
    *(s16*)(m + 8) = 0x180;
    *(s16*)(m + 0xa) = 0x1b;
    m[0x24] = 1;
    menuNodeCreate(m, s, 0);
    { Wi* t = (Wi*)uiTaskWindowFindById(s, 0x80, 0); t->a40 = lbl_80371E1C + 0x135; }
    setHelp(s, lbl_80371E1C + 0xf8);
}
struct Sc3 { u8 p[0x40]; u8 a40; };
#define HLP2(name, off) \
void name(Sc3* s) { \
    void* a = uiTaskWindowFindById(s, 0x81, 0); \
    void* b = uiTaskWindowFindById(s, 0x84, 0); \
    switch (s->a40) { \
    case 5: \
        if (a != NULL) unitListWindowCursorToEntry(a, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + off)); \
        if (b != NULL) unitPanelModelAttach(b, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + off)); \
    } \
    procScriptGotoState(s, s->a40); \
}
HLP2(eduSkillCursorToSavedUnit, 0x24)
HLP2(eduSkillCursorToSavedUnitAlt, 0x28)
extern void* lbl_8038FF24[];
struct P60 { u8 p[0x40]; u8 a40; int b, c, d, e, f, g, h; };
P60* procBaseAssignSkillSpawn(int x) {
    P60* o;
    if (x != 0) {
        o = (P60*)spriteCreateActive(lbl_8038FF24, x);
    } else {
        o = (P60*)procCreate(lbl_8038FF24, x);
    }
    if (o != NULL) {
        uiWindowTaskInit(o);
        o->a40 = 0; o->b = 0; o->c = 0; o->d = 0; o->e = 0; o->f = 0; o->g = 0; o->h = 0;
    }
    return o;
}
extern char lbl_80390210[];
char* skillMenuHelpGetOffSkill(void) { return lbl_80390210; }
extern char lbl_803901FC[];
void* skillMenuCaptionDropSkill(void) { return messageTextResolve(lbl_803901FC); }
extern char lbl_803901A4[];
char* skillMenuHelpGetOnSkill(void) { return lbl_803901A4; }
extern char lbl_80390198[];
void* skillMenuCaptionGetSkill(void) { return messageTextResolve(lbl_80390198); }
extern char lbl_80371F70[];
char* baseCharGridHelpText(void) { return lbl_80371F70; }
void baseCharGridUpdate(VO0N* o) { o->v24(); }
int baseCharGridCellWidth(void) { return 0x24; }
int baseCharGridCellHeight(void) { return 0x24; }
int baseCharGridFirstVisibleRow(u8* o) { return *(s16*)(o + 0x4a); }
int baseCharGridColumnCount(u8* o) { return *(s16*)(o + 0x48); }
int baseCharGridRowCount(u8* o) { return *(s16*)(o + 0x44); }
int baseCharGridVisibleRows(u8* o) { return *(s16*)(o + 0x46); }
FREE_FN(baseCharGridDtor)
void nameEntryTextWindowLayout(W* w) {
    setI(w, 10, 3, wW(w) - 10, wH(w) - 3);
    w->tx = 0x24;
    w->ty = 0;
}
FREE_FN(nameEntryTextWindowDtor)
void shopListWindowDtorBase(void*, int);
extern void* lbl_80390540[];
#if TARGET_PC
class RObj2 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } int rc; };
#else
class RObj2 { public: virtual void destroy(int); int rc; };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct S80 { FE10_P32(void) vt; u8 p[0x78]; FE10_P32(RObj2) a7c; };
#else
struct S80 { void* vt; u8 p[0x78]; RObj2* a7c; };
#endif
S80* nameEntryCommandListDtor(S80* o, int del) {
    if (o != NULL) {
        int z = 0;
        o->vt = lbl_80390540;
        if (o->a7c != NULL) {
            RObj2* r = o->a7c;
            if (--r->rc == 0) { if (r != NULL) r->destroy(1); }
            o->a7c = (RObj2*)z;
        }
        shopListWindowDtorBase(o, z);
        if (del > 0) fn_80079210(o);
    }
    return o;
}
extern void* lbl_80390498[];
#if TARGET_PC
class LS { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } void* v10(int a0, int a1) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x10, a0, a1); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24, a0); } int v28(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28, a0); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } s16 v34() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x34); }
};
#else
class LS { public:
 virtual int v08(); virtual int v0C(); virtual void* v10(int, int); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(void*); virtual int v28(void*); virtual int v2C(); virtual int v30(); virtual s16 v34();
};
#endif
void* nameEntryCommandListHelpText(LS* o) { return lbl_80390498[o->v34()]; }
void colourListFrameDraw(int, int, int, int, int, u32);
void nameEntryCommandListBorderDraw(LS* o) {
    W* w = (W*)o;
    o->v14();
    {
        s16 h = w->y1 - w->y0;
        s16 c = o->v34();
        colourListFrameDraw(0, 0, h, c, 1, *(u32*)((u8*)o + 0x38));
    }
}
void nameEntryTabListUpdate(LS* o, void* a) {
    LS* c = (LS*)o->v10(0x81, 0);
    switch (*(int*)((u8*)o + 0x70)) {
    case 0:
        o->v24(a);
        break;
    case 1:
        if (c != NULL) c->v28(a);
        break;
    }
}
void stringEditorFocusKeyboard(void* s) {
    u8* w = (u8*)uiTaskWindowFindById(s, 0, 0);
    *(int*)(w + 0x70) = 1;
    uiSlideTaskMoveEntryToEnd(s, w);
}
void stringEditorFadeOut(void* s) { uiFadeTaskCreateOut(s, uiTaskWindowFindById(s, 0, 0), 1); }
void procBaseStringEditorDtor(u8* o) {
    if (o != NULL) {
        if ((u8*)((u32)o + 0x44) != NULL && (u32)*(int*)(o + 0x44) >> 31) {
#if TARGET_PC
            fn_80079210(((void*)fe10_p32(*(u32*)(o + 0x4c))));
#else
            fn_80079210(*(void**)(o + 0x4c));
#endif
        }
        uiWindowTaskDestroy(o, 0);
    }
}
int nameEntryTabListTabCount(void) { return 4; }
extern char lbl_803902B0[];
#if TARGET_PC
struct Tb { FE10_P32(const char) p[1]; };
#else
struct Tb { const char* p[1]; };
#endif
static inline const char** tblOf(int k) { const char** t = NULL; switch (k) { case 0: t = (const char**)lbl_803902B0; } return t; }
int nameEntryColumnCount(int k) {
    int n = 0;
    const char** t;
    t = tblOf(k);
    while (**t != '\n') { t++; n++; }
    return n;
}
int nameEntryRowCountForKind(int k) {
    s16 m;
    const char** t;
    int n = 0;
    m = 0;
    t = tblOf(k);
    while (**t != '\n') { t++; m++; }
    t = tblOf(k);
    {
    s16 st = m + 1;
    while (*t != NULL) { t += st; n++; }
    }
    return n;
}
extern char lbl_80371F98[];
const char* nameEntryRowKeyAt(int k, int x, int y) {
    const char** t;
    s16 m = 0;
    t = tblOf(k);
    while (**t != '\n') { t++; m++; }
    t = tblOf(k);
    {
    s16 st = m + 1;
    if (t[x + st * y] == NULL) return lbl_80371F98;
    return t[x + st * y];
    }
}
const char* baseCharGridCellAtCursor(u8* o) { return nameEntryRowKeyAt(*(int*)(o + 0x40), *(s16*)(o + 0x4c), *(s16*)(o + 0x4e)); }
void baseCharGridApplyTransform(VO0N* o) { o->v14(); }

void talkWindowResetForMessage(void*);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void nodeUnblock(void*);
void soundSfxStart(const char*, f32);
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern u8 lbl_803CA870[0x130];
void rectFadeProcSpawnOut(void*, int);
void* unitListWindowEntryAtCursor(void*);
#if TARGET_PC
struct Sm { u8 p[0x88]; FE10_P32(u8) a88; };
#else
struct Sm { u8 p[0x88]; u8* a88; };
#endif
static inline void setHelpV(void* s, const char* str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#if TARGET_PC
#define ASKDLG(name) \
void name(Sm* s) { \
    u8* m = (u8*)messageWindowBuildYesNo(0, 0); \
    *(s16*)(m + 8) = 0x180; \
    *(s16*)(m + 0xa) = 0x1b; \
    m[0x24] = 1; \
    menuNodeCreate(m, s, 0); \
    setHelpV(s, ((const char*)fe10_p32(*(uint32_t*)(s->a88 + 0xac)))); \
}
#else
#define ASKDLG(name) \
void name(Sm* s) { \
    u8* m = (u8*)messageWindowBuildYesNo(0, 0); \
    *(s16*)(m + 8) = 0x180; \
    *(s16*)(m + 0xa) = 0x1b; \
    m[0x24] = 1; \
    menuNodeCreate(m, s, 0); \
    setHelpV(s, *(const char**)(s->a88 + 0xac)); \
}
#endif
ASKDLG(forgeShopKindAskOpen)
ASKDLG(forgeShopBaseAskOpen)
ASKDLG(forgeShopConfirmAskOpen)
ASKDLG(forgeShopCoinAskOpen)
ASKDLG(forgeShopCardAskOpen)
ASKDLG(forgeShopWhomAskOpen)
ASKDLG(forgeShopWarehouseAskOpen)
void forgeShopThanksAbortOnNo(Sm* s) {
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        break;
    case 0x80:
#if TARGET_PC
        talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x84))));
#else
        talkWindowResetForMessage(*(void**)(s->a88 + 0x84));
#endif
#if TARGET_PC
        setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0xa8))));
#else
        setHelpV(s, *(const char**)(s->a88 + 0xa8));
#endif
        procScriptGotoState(s, 0x32);
        break;
    }
}
#if TARGET_PC
void forgeShopAskBaseShow(Sm* s) { talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x14)))); }
#else
void forgeShopAskBaseShow(Sm* s) { talkWindowResetForMessage(*(void**)(s->a88 + 0x14)); }
#endif
#if TARGET_PC
void forgeShopAskCardConfirm(Sm* s) { talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x34)))); }
#else
void forgeShopAskCardConfirm(Sm* s) { talkWindowResetForMessage(*(void**)(s->a88 + 0x34)); }
#endif
void forgeShopGoodbyeShow(Sm* s) {
#if TARGET_PC
    talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x84))));
#else
    talkWindowResetForMessage(*(void**)(s->a88 + 0x84));
#endif
#if TARGET_PC
    setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0xa8))));
#else
    setHelpV(s, *(const char**)(s->a88 + 0xa8));
#endif
}
void forgeShopMessageShowB(Sm* s) {
#if TARGET_PC
    talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 8))));
#else
    talkWindowResetForMessage(*(void**)(s->a88 + 8));
#endif
#if TARGET_PC
    setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0xa8))));
#else
    setHelpV(s, *(const char**)(s->a88 + 0xa8));
#endif
}
struct WY { u8 p[0xa]; s16 x, y; };
static inline void mvx(void* s, WY* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }
void forgeShopKindListSlideAside(void* s) {
    WY* w = (WY*)uiTaskWindowFindById(s, 0, 0);
    mvx(s, w, 0x134, w->y, 0);
}
void forgeShopTypeGridSlideAside(void* s) {
    WY* w = (WY*)uiTaskWindowFindById(s, 1, 0);
    mvx(s, w, 0x134, w->y, 0);
}
void forgeShopWeaponConfirmAnswer(void* s) {
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        break;
    case 0x80:
        procScriptGotoState(s, 9);
        break;
    }
}
extern char lbl_80372600[];
#define OKCLOSE(name) \
void name(void* s) { \
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) { \
        soundSfxStart(lbl_80372600 + 0x52, 0.0f); \
        nodeUnblock(s); \
    } \
}
OKCLOSE(forgeShopWaitAck)
OKCLOSE(forgeShopWaitAckAlt)
OKCLOSE(forgeShopCloseWaitAck)
#if TARGET_PC
struct S3C { u8 p[0x38]; FE10_P32(u8) a38; FE10_P32(u8) a3c; };
#else
struct S3C { u8 p[0x38]; u8* a38; u8* a3c; };
#endif
void procForgeParamUpEndCheck(S3C* o) {
    if (o->a38[0x74] == 0 && o->a3c[0x48] == 0) nodeUnblock(o);
}
void procForgeParamUpEndCheckAlt(S3C* o) {
    if (o->a38[0x74] == 0 && o->a3c[0x48] == 0) nodeUnblock(o);
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) nodeUnblock(o);
}
void forgeShopNamePanelHide(u8* s) {
#if TARGET_PC
    rectFadeProcSpawnOut(((void*)fe10_p32(*(u32*)(s + 0x8c))), 0xc);
#else
    rectFadeProcSpawnOut(*(void**)(s + 0x8c), 0xc);
#endif
    uiFadeTaskCreateOut(s, uiTaskWindowFindById(s, 5, 0), 0);
}
void forgeShopHookNop(void) {}
void forgeShopGotoRecipientScreen(void* s) { procScriptGotoState(s, 0x21); }
void forgeShopJumpToSavedLabel(u8* s) { procScriptGotoState(s, s[0x81]); }
extern int lbl_804CBF28; extern int lbl_804CBF38;
int displayRenderModeGet(void) { return lbl_804CBF28; }
int displayFrameBufferGet(void) { return lbl_804CBF38; }
void fn_8031D284(void*, void*, int);
extern char lbl_804203A8[]; extern char lbl_80420660[];
void movieAudioBufferFree(void* a) { fn_8031D284(lbl_804203A8, a, 0); }
void movieStartResultSend(void* a) { fn_8031D284(lbl_80420660, a, 1); }
extern int lbl_804CBF48; extern char lbl_8041F090[];
void fn_803202B0(void*); void fn_8031FF98(void*);
void movieAudioDecodeThreadResume(void) { if (lbl_804CBF48 != 0) fn_803202B0(lbl_8041F090); }
void movieAudioDecodeThreadCancel(void) {
    if (lbl_804CBF48 != 0) {
        fn_8031FF98(lbl_8041F090);
        lbl_804CBF48 = 0;
    }
}
int fn_8031D34C(void*, void*, int);
extern char lbl_804203C8[];
u32 moviePopDecodedAudioBuffer(int a) {
    u32 r;
    if (fn_8031D34C(lbl_804203C8, &r, a) == 1) return r;
    return 0;
}
extern char lbl_80420420[0x100];
u8 moviePlayerGetState(void) { return lbl_80420420[0xa4]; }
void memcpy(void*, const void*, u32);
bool moviePlayerGetVideoInfo(void* d) {
    if (*(int*)(lbl_80420420 + 0xa0) != 0) {
        memcpy(d, lbl_80420420 + 0x80, 0xc);
        return 1;
    }
    return 0;
}
bool moviePlayerGetAudioInfo(void* d) {
    if (*(int*)(lbl_80420420 + 0xa0) != 0) {
        memcpy(d, lbl_80420420 + 0x8c, 0x10);
        return 1;
    }
    return 0;
}
#if TARGET_PC
class V34 { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0); }
};
#else
class V34 { public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(void*);
};
#endif
void forgeShopReturnFromUnitInfo(void* s) {
    void* a = uiTaskWindowFindById(s, 6, 0);
    V34* b = (V34*)uiTaskWindowFindById(s, 7, 0);
    unitListWindowCursorToEntry(a, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + 0x24));
    b->v34(unitListWindowEntryAtCursor(a));
}
}
