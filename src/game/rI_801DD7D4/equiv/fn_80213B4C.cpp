#include "game/names.h"
/* supportHeaderAndHelpBuild: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
/* Near misses, snapshot of the batch before pruning:
   supportHeaderAndHelpBuild: 25 of 182 words differ
   supportTalkAskOpen: 5 of 104 words differ
   procFlipForgeCardDraw: 11 of 35 words differ
   procFlipForgeCardSpawn: 5 of 41 words differ
   Each function also exists in the live file unless listed here. */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

void fn_80079210(void*);
void* fn_80079150(u32);

#if TARGET_PC
class V3x { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C, a0); } };
#else
class V3x { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(int); };
#endif
void supportUnitRowDraw(V3x* o, int a);


void uiLabelWindowDraw(void*, void*);
int unitSupportAtThreshold(void*, int);
u8 unitSupportPartnerCount(void*);
void* unitSupportPartnerAt(void*, int);
void* unitFindSupportTargetUnit(void*);
void gfxStateBegin(void);
void gfxDepthAdd(f32);
void gfxStateLoadTexture(int, u32);
void gfxStateEnd(void);
int textLineHeightScaled(f32, int);
void gfxDrawBegin(int);
void textDrawNumberAligned(int, int, int, int, int);
void gfxDrawEnd(void);
void supportPartnerFaceRuleDraw(int, int, int);
void uiWindowTaskDestroy(void*, int);
void* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void* unitListWindowEntryAtCursor(void*);
int sallyProcIsRunning(void);
int reinforceProcIsRunning(void);

extern void* lbl_8038C294[];
extern char lbl_803712F8[];

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct W {
    FE10_P32(void) vt;
    int rc;
    s16 id;
    s16 x0, y0, x1, y1;
    s16 ix0, iy0, ix1, iy1;
    u8 pad1a[4];
    s16 tx, ty;
    u8 c[4];
    u8 pad26[0x12];
    u32 flags;
};
#else
struct W {
    void* vt;
    int rc;
    s16 id;
    s16 x0, y0, x1, y1;
    s16 ix0, iy0, ix1, iy1;
    u8 pad1a[4];
    s16 tx, ty;
    u8 c[4];
    u8 pad26[0x12];
    u32 flags;
};
#endif

#pragma use_lmw_stmw off
#if TARGET_PC
class V18 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } };
#else
class V18 { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); };
#endif
void supportCountLabelDraw(V18* o, void* a);

void supportPartnerFaceDrawFrame(VO0* o);


#if TARGET_PC
struct P44 { u8 pad[0x44]; FE10_P32(void) vt; };
#else
struct P44 { u8 pad[0x44]; void* vt; };
#endif
static inline void m44dtor(P44* p) {
    VO0N* m = (VO0N*)((u32)p + 0x44);
    if (m != NULL) {
        if (m != NULL) {
            p->vt = lbl_8038C294;
            m->v10();
        }
    }
}
void* supportRowFrameDtor(void* p, int del);

void* supportUnitRowDtor(void* p, int del);


#define FREE_FN(name) \
void* name(void* p, int del) { \
    if (p != NULL && del > 0) { \
        fn_80079210(p); \
    } \
    return p; \
}



static inline s16 wW(W* w) { return w->x1 - w->x0; }
static inline s16 wH(W* w) { return w->y1 - w->y0; }
static inline s16 wH2(W* w) { s16 a = w->y0; s16 b = w->y1; return b - a; }
static inline void setI(W* w, s16 a, s16 b, s16 c, s16 d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
static inline void setI2(W* w, int a, int b, int c, int d) { w->ix0 = a; w->iy0 = b; w->ix1 = c; w->iy1 = d; }
void supportPartnerFaceLayout(W* w);

void supportCountLabelLayout(W* w);


#if TARGET_PC
class RObj2 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } int rc; };
#else
class RObj2 { public: virtual void destroy(int); int rc; };
#endif
#define REL(f) if (o->f != NULL) { RObj2* r = o->f; if (--r->rc == 0) { if (r != NULL) { r->destroy(1); } } o->f = NULL; }
struct S54 { u8 pad[0x44]; RObj2* a, *b, *c, *d, *e; };
void procBaseSupportDtor(S54* o);


#if TARGET_PC
struct Wi { u8 p[0xa]; s16 x, y; u8 p2[0x32]; FE10_P32(void) a40; u8 p3[0xc]; u8 b50; u8 p4[3]; FE10_P32(void) a54; u8 p5[0xc]; FE10_P32(void) a64; };
#else
struct Wi { u8 p[0xa]; s16 x, y; u8 p2[0x32]; void* a40; u8 p3[0xc]; u8 b50; u8 p4[3]; void* a54; u8 p5[0xc]; void* a64; };
#endif
struct Sc { u8 p[0x40]; int a40; Wi* a44, *a48, *a4c, *a50, *a54; };
struct Pt { s16 x, y; };

static inline void mv(Sc* s, Wi* w, s16 x, s16 y, int f) { Pt p; p.x = x; p.y = y; uiSlideTaskCreateModeB(s, w, &p, f); }
static inline void setHelp(Sc* s, char* const& str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }


#define FIND(res, id, fld) res = (Wi*)uiTaskWindowFindById(s, id, 0); if (res == NULL) { res = s->fld; uiSlideTaskInsertEntry(s, res); }

static inline Wi* findOr(Sc* s, int id, Wi*& w0) { Wi* r = (Wi*)uiTaskWindowFindById(s, id, 0); if (r == NULL) { r = w0; uiSlideTaskInsertEntry(s, r); } return r; }
void supportSidePanelsDoneAndCaption(Sc* s);

int unitHasSupportAvailable(void* u);

void supportSidePanelsReturn(Sc* s);


extern void* lbl_8038CB1C[]; extern void* lbl_8038CA50[]; extern void* lbl_8038CA18[]; extern void* lbl_8038C1C0[];
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WF {
    FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; f32 sx, sy, sz; u32 flags; FE10_P32(void) a3c;
};
#else
struct WF {
    void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1;
    s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; f32 sx, sy, sz; u32 flags; void* a3c;
};
#endif
static inline void wfInit(WF* w, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    w->rc = 0;
    w->vt = lbl_8038CB1C;
    w->id = -1;
    w->x0 = x0; w->y0 = y0; w->x1 = x1; w->y1 = y1;
    w->ix0 = 0; w->iy0 = 0; w->ix1 = ix1; w->iy1 = iy1;
    w->a1a = 0; w->a1c = 0; w->tx = 0; w->ty = 0;
    w->c[0] = 0xff; w->c[1] = 0xff; w->c[2] = 0xff; w->c[3] = 0xff;
    w->a26 = a26; w->a28 = 0;
    w->sx = 1.0f; w->sy = 1.0f; w->sz = 1.0f;
    w->flags = fl; w->a3c = 0;
}
#if TARGET_PC
struct WA { WF w; FE10_P32(void) a40; s16 a44; u8 a46; };
#else
struct WA { WF w; void* a40; s16 a44; u8 a46; };
#endif
#if TARGET_PC
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; FE10_P32(void) a64; };
#else
struct WB { WF w; int a40, a44, a48, a4c; u8 a50; f32 a54; s16 a58, a5a, a5c, a5e; int a60; void* a64; };
#endif
static inline void wbInit(WB* b, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
        wfInit(&b->w, x0, y0, x1, y1, ix1, iy1, a26, fl);
        b->a40 = 0; b->a44 = 0; b->a48 = 0; b->a4c = 0;
        b->a50 = 1;
        b->a5a = 0; b->a5e = 0;
        b->w.vt = lbl_8038C1C0;
        b->a60 = 0; b->a64 = 0;
        b->a58 = iy1; b->a5c = iy1;
        b->a54 = 0.75f;
}
void supportHeaderAndHelpBuild(Sc* s) {
    WA* a = (WA*)fn_80079150(0x50);
    WB* b;
    if (a != NULL) {
        wfInit(&a->w, 0x10, 0x13, 0x250, 0x3b, 0x240, 0x28, 0x1c2, 0x10);
        a->w.vt = lbl_8038CA50;
        a->a40 = 0;
        a->a44 = 0x20;
        a->a46 = 0;
        ((VO0N*)a)->v2C();
        a->w.vt = lbl_8038CA18;
        ((VO0N*)a)->v2C();
    }
    a->w.id = 0x80;
    a->a40 = lbl_803712F8;
    uiSlideTaskInsertEntry(s, a);
    b = (WB*)fn_80079150(0x68);
    if (b != NULL) {
        wbInit(b, 0, 400, 0x260, 0x1c0, 0x260, 0x30, 0x78, 0x10);
    }
    b->w.id = -0x1000;
    b->a4c = 1;
    b->a64 = lbl_803712F8 + 0x19;
    b->w.flags |= 0x10;
    b->a60 = 0;
    b->w.a28 = 8;
    uiSlideTaskInsertEntry(s, b);
    if (sallyProcIsRunning() != 0 && reinforceProcIsRunning() != 0) {
        WB* h = (WB*)uiTaskWindowFindById(s, -0x1000, 0);
        if (h != NULL) h->a60 = 1;
    }
    setHelp(s, lbl_803712F8 + 0x1a);
}

#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiTaskWindowUpdateFirst(void*);
void procBasePopupHelpSpawn(const char*, void*, f32, f32);
void procBaseXinfoSpawn(void*, void*, int);
void procBaseUlistSpawn(void*, void*);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void soundSfxStart(const char*, f32);
int helpWindowIsOpen(void*);
extern char lbl_8041EB20[];
#if TARGET_PC
class WV { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }
 int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); }
};
#else
class WV { public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual u32 v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*);
};
#endif
static inline void mv2(Sc* s, Wi* w, s16 x, s16 y, int f) { Pt p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }

#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline Pt wpos(WV* a) { u32 r = a->v3C(); Pt p0; p0.x = (s16)r; p0.y = (s16)(r >> 16); return p0; }
#else
static inline Pt wpos(WV* a) { u32 r = a->v3C(); Pt p0; p0.x = r >> 16; p0.y = r; return p0; }
#endif
static inline void msgAt(const char* m, void* s, s16 x, s16 y) { f32 fx = x; f32 fy = y; procBasePopupHelpSpawn(m, s, fx, fy); }
static inline void msgAt2(const char* const& m, void* s, f32 x, f32 y) { procBasePopupHelpSpawn(m, s, x, y); }
void supportRosterRun(Sc* s);


#if TARGET_PC
struct SP { u8 p[0x3c]; FE10_P32(struct SP) parent; u8 p40[0]; };
#else
struct SP { u8 p[0x3c]; struct SP* parent; u8 p40[0]; };
#endif
#if TARGET_PC
struct N34 { u8 p[0x34]; f32 z; u32 p38; FE10_P32(struct N34) parent; };
#else
struct N34 { u8 p[0x34]; f32 z; u32 p38; struct N34* parent; };
#endif
f32 uiWindowChainBrightness(N34*);
static inline f32 z3(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= uiWindowChainBrightness(o->parent); } return v; }
static inline f32 z2(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z3(o->parent); } return v; }
static inline f32 z1(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z2(o->parent); } return v; }
static inline f32 z0(N34* o) { f32 v = o->z; if (o->parent != NULL) { v *= z1(o->parent); } return v; }

void uiBrightnessTaskCreate(void*, void*, int, f32);
static inline void animTo(void* s, N34* w, f32 v) { if (v != z0(w)) uiBrightnessTaskCreate(s, w, 0, v); }
#define animB(s, a, k) { \
    f32 v3; f32 v2; f32 v1; f32 v0; N34* p; N34* q; N34* r; N34* o; \
    v0 = a->z; p = a->parent; \
    if (p) { v1 = p->z; q = p->parent; if (q) { v2 = q->z; r = q->parent; if (r) { v3 = r->z; o = r->parent; if (o) { v3 *= uiWindowChainBrightness(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    if (k != v0) uiBrightnessTaskCreate(s, a, 0, k); \
}
#define animA(s, a, k) { \
    f32 v0; f32 v1; f32 v2; f32 v3; N34* p; N34* q; N34* r; N34* o; \
    v0 = a->z; p = a->parent; \
    if (p) { v1 = p->z; q = p->parent; if (q) { v2 = q->z; r = q->parent; if (r) { v3 = r->z; o = r->parent; if (o) { v3 *= uiWindowChainBrightness(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    if (k != v0) uiBrightnessTaskCreate(s, a, 0, k); \
}
extern u8 lbl_803CA870[0x130];
void supportConfirmAnswer(Sc* s);


void* askWindowBuildMultiLine(const char*);
void* messageWindowBuildYesNo(const char*, const char*);
void* menuNodeCreate(void*, void*, int);
void menuNodeRebuildRows(void*);
s8 unitSupportIndexOfUnit(void*, void*);
s8 unitSupportIndexOfPerson(void*, void*);
u8 unitSupportRankAt(void*, int);
void unitClearSupportPoints(void*, int);
void unitAddSupportPoint(void*, int);
void* unitGetSupportTarget(void*);
void unitSetSupportTarget(void*, int);
void unitSetSupportPartner(void*, void*);
void* nodeTableAt(u8);
void* messageTextResolve(const char*);
void procReportSpawn(void*, const char*, void*, int);
extern u32 lbl_804CB728;

static inline void mv48(Sc* s) { s16 y2 = s->a48->y; Pt p2; p2.x = 0x18c; p2.y = y2; uiSlideTaskCreateModeC(s, s->a48, &p2, 0); }
void supportPartnerListRun(Sc* s);


static inline u8* dlg2(const char* no, const char* yes) { return (u8*)messageWindowBuildYesNo(yes, no); }
#pragma use_lmw_stmw on

void supportTalkAskOpen(Sc* s);


#pragma use_lmw_stmw off

void supportTalkAskAnswer(Sc* s);

void supportTalkConfirmOpen(Sc* s);


static inline void bl1(void* u, void* v) {
}
#if TARGET_PC
#define UNLINK(x, y) if (unitGetSupportTarget(x) != NULL) { void* e = ((void*)fe10_p32(*(uint32_t*)((u8*)y + 0xec))); if (unitGetSupportTarget(x) != e) { \
    int k = unitSupportIndexOfPerson(x, unitGetSupportTarget(x)); \
    unitClearSupportPoints(x, k); \
    { void* o = unitFindSupportTargetUnit(x); if (o != NULL) { k = unitSupportIndexOfPerson(o, ((void*)fe10_p32(*(uint32_t*)((u8*)x + 0xec)))); unitClearSupportPoints(o, k); } } } \
}
#else
#define UNLINK(x, y) if (unitGetSupportTarget(x) != NULL) { void* e = *(void**)((u8*)y + 0xec); if (unitGetSupportTarget(x) != e) { \
    int k = unitSupportIndexOfPerson(x, unitGetSupportTarget(x)); \
    unitClearSupportPoints(x, k); \
    { void* o = unitFindSupportTargetUnit(x); if (o != NULL) { k = unitSupportIndexOfPerson(o, *(void**)((u8*)x + 0xec)); unitClearSupportPoints(o, k); } } } \
}
#endif
#if TARGET_PC
#define UNLINK2(x, y) if (unitGetSupportTarget(x) != NULL) { void* e = ((void*)fe10_p32(*(uint32_t*)((u8*)y + 0xec))); if (unitGetSupportTarget(x) != e) { \
    unitSetSupportTarget(unitFindSupportTargetUnit(x), 0); } \
}
#else
#define UNLINK2(x, y) if (unitGetSupportTarget(x) != NULL) { void* e = *(void**)((u8*)y + 0xec); if (unitGetSupportTarget(x) != e) { \
    unitSetSupportTarget(unitFindSupportTargetUnit(x), 0); } \
}
#endif

void unitPairLink(Sc* s);

void supportTalkFinish(Sc* s);

void unitPairUnlink(Sc* s);

void supportPanelsSlideBack(Sc* s);


extern char lbl_803CAB38[];
u8* gameDataSettingsPtr(void*);
void unitListWindowCursorToEntry(void*, int);
#define HLP(name, off) \
void name(Sc* s) { \
    switch (s->a40) { \
    case 6: { void* w = uiTaskWindowFindById(s, 0x81, 0); if (w != NULL) unitListWindowCursorToEntry(w, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + off)); break; } \
    case 9: { void* w = uiTaskWindowFindById(s, 0x82, 0); if (w != NULL) unitListWindowCursorToEntry(w, *(int*)(gameDataSettingsPtr(lbl_803CAB38) + off)); break; } \
    } \
    procScriptGotoState(s, (u8)s->a40); \
}



void* procCreate(void*, int);
void* spriteCreateActive(void*, int);
void uiWindowTaskInit(void*);
extern void* lbl_8038F5C8[];
struct P58 { u8 p[0x40]; int a, b, c, d, e, f; };
P58* procBaseSupportSpawn(int x);


void captionLabelDraw(int, int, int, int, int, int, int);
void shopListWindowMarkerDraw(void* o, int x, int y, int w, int h, int c);


void gSceneDeferredCallAdd(void*, void*); extern void* lbl_8038FAA0[];
void shopPreviewModelFree(void*);
void gActorDestroy(void*);
void fileTableReleaseByHandle(void*);
void uiListWindowDtor(void*, int);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct S6C { FE10_P32(void) vt; u8 p[0x5c]; FE10_P32(void) a60; FE10_P32(void) a64; FE10_P32(void) a68; };
#else
struct S6C { void* vt; u8 p[0x5c]; void* a60; void* a64; void* a68; };
#endif
S6C* shopListWindowDtorBase(S6C* o, int del);


#if TARGET_PC
class LW { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C(void* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } s16 v34() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
 int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); } s16 v54() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x54); } int v58(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58, a0, a1, a2, a3, a4); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } int v60(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60, a0); }
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; u8 p26[0x12]; u32 flags; u8 p3c[0x4e - 0x3c];
 s16 cur; s16 a50, a52, rowH; u8 p56[0x6c-0x56]; FE10_P32(struct Slot) tbl; int a70; u8 p74[0x24]; int page; FE10_P32(void) a9c;
};
#else
class LW { public:
 virtual int v08(); virtual int v0C(void*, int); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual s16 v34(); virtual int v38(); virtual int v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*); virtual s16 v54(); virtual int v58(int, int, int, int, int); virtual int v5C(); virtual int v60(int);
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; u8 p26[0x12]; u32 flags; u8 p3c[0x4e - 0x3c];
 s16 cur; s16 a50, a52, rowH; u8 p56[0x6c-0x56]; struct Slot* tbl; int a70; u8 p74[0x24]; int page; void* a9c;
};
#endif
typedef struct XY { s16 x, y; } XY;
void* uiNodeMapPoint(void*, void*, void*);
static inline void* mp(void* o, void* r, s16 x, s16 y) { XY p; p.x = x; p.y = y; return uiNodeMapPoint(o, r, &p); }
u32 shopListWindowCursorPoint(const LW* o);

u32 shopGridWindowCursorPoint(const LW* o);


extern char lbl_80371974[];
void shopListWindowMoveCursor(LW* o, void* a);

void shopListWindowUpdate(LW* o);

void shopRowsFrameDraw(int, int, int, int);
void shopRowsWindowBorderDraw(LW* o);

int shopRowsWindowCursorSlot(LW* o);

extern void* lbl_8038F758[];
void* shopRowsWindowHelpText(LW* o);

void shopRowsWindowUpdate(LW* o);

void unitInfoCardFrameDraw(int, int, u32);
void unitInfoCardWindowDraw(LW* o);

#if TARGET_PC
struct Slot { u32 a, b; FE10_P32(void) p; };
#else
struct Slot { u32 a, b; void* p; };
#endif
int shopRowsWindowRowFilled(LW* o, int i);

s16 shopGridWindowRowCount(LW* o);

void* itemRecordByName(void*);
void shopGridCellItem(const LW* o);

void listPanelDraw(int, int, int, int, int, u32);
void shopGridWindowBorderDraw(LW* o);

void itemRowDrawInfoPanel(void*, int, int, int);
void shopGridWindowDrawFrame(LW* o, void* a);


int fn_8028DB44(int);
void cursorArrowBounceDraw(int, int, int);
void gfxSetRgbScale(int);
struct Ctx { u8 p[0x2d]; u8 a2d; u8 a2e; u8 p2f[5]; int a34; struct { u8 p[8]; void* a8; }* a38; };
static inline BOOL ctxBusy(Ctx* c) { BOOL b = FALSE; if (c->a2d != 0 || c->a2e != 0) b = TRUE; return b; }
static inline void* ctxTop(Ctx* c) { return c->a34 != 0 ? c->a38->a8 : NULL; }
static inline int ctxSel(Ctx* c, void* o) { int sel = 0; if (!ctxBusy(c)) { if (ctxTop(c) == o) sel = 1; } return sel; }
void shopListWindowDrawCursor(LW* o, Ctx* c);

void shopGridWindowDrawCursor(LW* o, Ctx* c);


void textDrawFormattedSized(f32, f32, int, int, int, int, int, void*, ...);
void gfxTextSetOffsetX(f32, int);
void scrollListRowFrameDraw(int, int, int, int);
void shopGridWindowStatRowDraw(LW* o, int x, int y, const char* msg, int n);


void* itemSlotInit(void*, void*);
void shopGridWindowMoveCursor(LW* o, void* a);


extern void* lbl_8038F788[];
void* forgeOptionWindowHelpText(LW* o);

void windowNinePatchDraw(int, int, int, u32);
void forgeOptionWindowBorderDraw(LW* o);

void shopItemListFrameDraw(int, int, int, u32);
void shopItemListWindowBorderDraw(LW* o);

void uiWindowAddChild(void*, void*);
extern void* lbl_8038FA04[];
#if TARGET_PC
class LX { public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C(void* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
 int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
 int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); }
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; s16 a26; u8 p28[0x54-0x28];
 s16 rowH; u8 p56[0x88-0x56]; FE10_P32(void) a88;
};
#else
class LX { public:
 virtual int v08(); virtual int v0C(void*, int); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
 virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(int); virtual int v3C();
 virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(void*);
 u32 rc;
 s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; u8 p1a[4]; s16 tx, ty; u8 c[4]; s16 a26; u8 p28[0x54-0x28];
 s16 rowH; u8 p56[0x88-0x56]; void* a88;
};
#endif
#if TARGET_PC
struct WD { WF w; FE10_P32(void) a40; };
#else
struct WD { WF w; void* a40; };
#endif
void shopItemListWindowLayout(LX* o);

void shopItemListWindowSetSelected(LW* o, void* a);

u32 forgeOptionWindowCursorPoint(const LW* o);


void itemSlotNameTruncate(void*, void*);
void* itemSlotNameText(void*);
struct C4 { u8 r, g, b, a; };
struct It { u8 p[5]; u8 fl; u8 p6[0x18]; s8 a1e, a1f, a20, a21; u8 a22[4]; };
extern const C4 lbl_804CFBDC;
#define COLK 0x80,0x80,0x80,0xff

void forgeOptionWindowSetItem(LW* o, It* it);


void forgeCoinFrameDraw(int, int, int);
void forgeCoinPanelDrawFrame(LW* o);

void forgeCardListUpdate(LW* o);

void forgeItemCaptionFrameDraw(int, int, int, int, u32);
void forgeItemCaptionDrawFrame(LW* o);

void* forgeCardPanelItemName(u8* o);

u32 forgeCardPanelItemBonusData(u8* o);

void* residentDataFindByName(void*);
struct Ent12 { u32 a, b, c; };
struct H12 { u32 n; Ent12 e[1]; };
void forgeCardPanelItemSet(u8* o, s8 k);

void memcpy(void*, const void*, u32);
void forgeCardListCommitRandomState(u8* o);

#if TARGET_PC
class V3C { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C(void* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); } };
#else
class V3C { public: virtual int v08(); virtual int v0C(void*, int); };
#endif
void forgeCardListRemoveCard(V3C* o, int i);

u32 forgeCardListCursorPoint(const u8* o);

void forgeCardListMoveCursor(u8* o);

extern void* lbl_8038F868[];
void forgeCardPanelFree(void*);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct S4C { FE10_P32(void) vt; u8 p[0x44]; FE10_P32(void*) a48; };
#else
struct S4C { void* vt; u8 p[0x44]; void** a48; };
#endif
S4C* forgeCardPanelDtor(S4C* o, int del);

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
void forgeCoinPanelDraw(V343* o, int a);

f64 fn_80295A9C(f64, f64);
#define MODK 360.0
#define ADDK 180.0f
struct A44 { u8 p[0x44]; f32 a44; };
#if TARGET_PC
struct S44 { u8 p[0x28]; s16 a28; u8 p2a[6]; s8 a30; int a34; f32 a38, a3c; FE10_P32(A44) a40; };
#else
struct S44 { u8 p[0x28]; s16 a28; u8 p2a[6]; s8 a30; int a34; f32 a38, a3c; A44* a40; };
#endif
void procFlipForgeCardDtor(S44* o);

f32 easeValue(f32, f32, f32, f32, int);
void procFlipForgeCardDraw(S44* o);

extern void* lbl_8038F7BC[];
void procFlipForgeCardSpawn(u8* t, s8 k, int n, void* par, int mode);

int textWidthEscaped(f32, const void*, int);
void fn_80290D04(void*, int, const char*, ...);
void forgeItemCaptionDrawContent(LW* o, s16 x, s16 y, const char* m, int k);

}