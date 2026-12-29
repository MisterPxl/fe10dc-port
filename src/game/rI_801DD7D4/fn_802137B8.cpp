#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
void fn_80079210(void*);
void* uiTaskWindowFindById(void*, int, int);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void talkWindowResetForMessage(void*);
void soundSfxStart(const char*, f32);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiBrightnessTaskCreate(void*, void*, int, f32);
void uiFadeTaskCreateOut(void*, void*, int);
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803CAB38[0x988];
extern char lbl_80372600[];
struct XY { s16 x, y; };
#if TARGET_PC
struct Wi { u8 p[0x40]; FE10_P32(const char) a40; u8 p44[0x20]; FE10_P32(const char) a64; };
#else
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
#endif
struct WY { u8 p[0xa]; s16 x, y; };
#if TARGET_PC
struct Sm { u8 p[0x88]; FE10_P32(u8) a88; };
#else
struct Sm { u8 p[0x88]; u8* a88; };
#endif
static inline void mvx(void* s, WY* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }
static inline void setHelpV(void* s, const char* str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#define SL12 virtual int s08(); virtual int s0C(); virtual int s10(); virtual int s14(); virtual int s18(); virtual int s1C(); virtual int s20(); virtual int s24(); virtual int s28(); virtual int s2C(); virtual int s30(); virtual int s34();
class V38 { public: SL12 virtual void v38(int); };
class V382 { public: SL12 virtual void v38(int, int); };
void uiSlideTaskInsertEntry(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void* fn_80079150(int);
void* uiNodeMapPoint(void*, void*, void*);
#if TARGET_PC
class V18 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int s08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int s0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int s10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int s14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } void v18(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } };
#else
class V18 { public: virtual int s08(); virtual int s0C(); virtual int s10(); virtual int s14(); virtual void v18(int); };
#endif
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
void uiWindowApplyScissor(void* p, void* arg);
void* unitGetFaceId(void*);
void* portraitCardCreate(void*, int);
void faceDrawWithMouthAndEyes(int, int, int, void*);
void faceReleaseAlt(void*);
void* unitFindSupportTargetUnit(void*);
struct D4 { s16 a, b; };
#if TARGET_PC
struct Dw { u8 p[0x40]; FE10_P32(void) a40; D4 a44, a48, a4c, a50; };
#else
struct Dw { u8 p[0x40]; void* a40; D4 a44, a48, a4c, a50; };
#endif
struct UM { u8 p[0x48]; u8 a48; };
void supportPartnerFaceDraw(Dw* o, int a) {
    void* u;
    ((VO0N*)o)->v30();
    ((V18*)o)->v18(a);
    u = o->a40;
    if (u != NULL) {
        o->a44.a = 6;
        o->a44.b = 6;
        o->a48.a = 0x86;
        o->a48.b = 0x86;
        uiNodeMapPoint(o, &o->a44, &o->a44);
        uiNodeMapPoint(o, &o->a48, &o->a48);
        gfxStateBegin();
        gfxSetStateCallback((void*)uiWindowApplyScissor, &o->a44);
        gfxStateEnd();
        {
            u32* m = (u32*)portraitCardCreate(unitGetFaceId(u), 0x200);
            m[0x48 / 4] = (m[0x48 / 4] & ~1) | 1;
            faceDrawWithMouthAndEyes(0x46, 0x86, 0xff, m);
            faceReleaseAlt(m);
        }
        gfxStateBegin();
        gfxClearStateCallback();
        gfxStateEnd();
        {
            void* v = unitFindSupportTargetUnit(u);
            if (v != NULL) {
                o->a4c.a = 0x96;
                o->a4c.b = 6;
                o->a50.a = 0x116;
                o->a50.b = 0x86;
                uiNodeMapPoint(o, &o->a4c, &o->a4c);
                uiNodeMapPoint(o, &o->a50, &o->a50);
                gfxStateBegin();
                gfxSetStateCallback((void*)uiWindowApplyScissor, &o->a4c);
                gfxStateEnd();
                {
                    u32* m = (u32*)portraitCardCreate(unitGetFaceId(v), 0x200);
                    m[0x48 / 4] = m[0x48 / 4] & ~1;
                    faceDrawWithMouthAndEyes(0xd6, 0x86, 0xff, m);
                    faceReleaseAlt(m);
                }
                gfxStateBegin();
                gfxClearStateCallback();
                gfxStateEnd();
            }
        }
    }
}
#if TARGET_PC
struct Node { u8 pad[0x2c]; f32 x2c, x30, x34; u8 pad38[4]; FE10_P32(Node) parent; };
#else
struct Node { u8 pad[0x2c]; f32 x2c, x30, x34; u8 pad38[4]; Node* parent; };
#endif
f32 uiWindowChainAlpha(Node*);
#define chainY(a, k) { \
    f32 v3; f32 v2; f32 v1; f32 v0; Node* p; Node* q; Node* r; Node* o; \
    v0 = a->x30; p = a->parent; \
    if (p) { v1 = p->x30; q = p->parent; if (q) { v2 = q->x30; r = q->parent; if (r) { v3 = r->x30; o = r->parent; if (o) { v3 *= uiWindowChainAlpha(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    gfxSetAlphaScale(k * v0); \
}
#define chainZ(a, k) { \
    f32 v0; f32 v1; f32 v2; f32 v3; Node* p; Node* q; Node* r; Node* o; \
    v0 = a->x30; p = a->parent; \
    if (p) { v1 = p->x30; q = p->parent; if (q) { v2 = q->x30; r = q->parent; if (r) { v3 = r->x30; o = r->parent; if (o) { v3 *= uiWindowChainAlpha(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    gfxSetAlphaScale((u8)(int)(k * v0)); \
}
void gfxSetAlphaScale(u8);
#if TARGET_PC
FE10_PROTO void skillRowDrawEntry(p32arg, int, int, int, p32arg);
#else
void skillRowDrawEntry(int, int, int, int, int);
#endif
void eduUnitListRowDraw(Node* w, int a, int b, int, u32 c, int d, int e) {
    gfxStateBegin();
    chainY(w, (f32)c);
    gfxStateEnd();
    skillRowDrawEntry(d, e, a, b, 0);
    gfxStateBegin();
    chainZ(w, 255.99f);
    gfxStateEnd();
}
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WF { FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26; s16 a28; u8 p2a[2]; f32 sx, sy, sz; int flags; int a3c; };
#else
struct WF { void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26; s16 a28; u8 p2a[2]; f32 sx, sy, sz; int flags; int a3c; };
#endif
extern u8 lbl_8038CB1C[];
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
extern u8 lbl_8038FAA0[];
#if TARGET_PC
struct GW { WF w; int a40; FE10_P32(void) a44; FE10_P32(void) a48; u8 a4c; s16 a4e, a50, a52, a54, a56; u8 p58[8]; FE10_P32(void) a60; int a64, a68; FE10_P32(const char) a6c; };
#else
struct GW { WF w; int a40; void* a44; void* a48; u8 a4c; s16 a4e, a50, a52, a54, a56; u8 p58[8]; void* a60; int a64, a68; const char* a6c; };
#endif
void gSceneDeferredCallAdd(void*, void*);
void shopPreviewModelFree(void*);
void gActorDestroy(void*);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void*);
#endif
void uiListWindowDtor(void*, int);
extern u8 lbl_8038C294[];
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct MB { FE10_P32(void) vt; u8 p[0x24]; };
#else
struct MB { void* vt; u8 p[0x24]; };
#endif
struct GX { GW g; u8 p70[8]; MB m[8]; };
#define MEMD(o, i) { MB* m = &o->m[i]; if (m != NULL) { if (m != NULL) { o->m[i].vt = lbl_8038C294; ((VO0N*)m)->v10(); } } }
GX* forgeOptionWindowDtor(GX* o, int del) {
    if (o != NULL) {
        MEMD(o, 7)
        MEMD(o, 6)
        MEMD(o, 5)
        MEMD(o, 4)
        MEMD(o, 3)
        MEMD(o, 2)
        MEMD(o, 1)
        MEMD(o, 0)
        if (o != NULL) {
            o->g.w.vt = lbl_8038FAA0;
            if (o->g.a60 != NULL) gSceneDeferredCallAdd(shopPreviewModelFree, o->g.a60);
            if (o->g.a64 != 0) gSceneDeferredCallAdd(gActorDestroy, (void*)o->g.a64);
            if (o->g.a68 != 0) gSceneDeferredCallAdd(fileTableReleaseByHandle, (void*)o->g.a68);
            uiListWindowDtor(o, 0);
        }
        if (del > 0) fn_80079210(o);
    }
    return o;
}
void gameDataBonusExpSet(void*, f32);
#if TARGET_PC
FE10_PROTO int unitExpUntilLevelCapClamped(p32arg);
FE10_PROTO void unitExperienceAwardWithGrowth(void*, p32arg, u8, void*, int);
#else
int unitExpUntilLevelCapClamped(int);
void unitExperienceAwardWithGrowth(void*, int, u8, void*, int);
#endif
extern u8 lbl_803C8E80[];
struct Tu { u8 p[0x40]; int a40; f32 a44; };
#if TARGET_PC
struct Sf { u8 p[0x44]; int a44; u8 p48[0x10]; FE10_P32(Tu) a58; };
#else
struct Sf { u8 p[0x44]; int a44; u8 p48[0x10]; Tu* a58; };
#endif
static inline const int& imin(const int& a, const int& b) { return a < b ? a : b; }
void eduExpCommit(Sf* s) {
    Tu* u = s->a58;
    f32 f = u->a44;
    int k = u->a40;
    gameDataBonusExpSet(lbl_803CAB38, f);
    {
        int n = (u8)unitExpUntilLevelCapClamped(k);
        int m = imin(s->a44, n);
        s->a44 -= m;
        unitExperienceAwardWithGrowth(lbl_803C8E80, k, (u8)m, s, 0);
    }
    *(s16*)(lbl_803CAB38 + 0xb8) = 0;
}
struct GY { u8 p[0x4c]; MB m[5]; };
GY* eduExpPanelDtor(GY* o, int del) {
    if (o != NULL) {
        MEMD(o, 4)
        MEMD(o, 3)
        MEMD(o, 2)
        MEMD(o, 1)
        MEMD(o, 0)
        if (del > 0) fn_80079210(o);
    }
    return o;
}
void uiWindowTaskDestroy(void*, int);
#if TARGET_PC
class RO { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); } int rc; };
#else
class RO { public: virtual void destroy(int); int rc; };
#endif
#define REL(o, f) { RO* p = o->f; if (p != NULL) { if (--p->rc == 0 && p != NULL) p->destroy(1); o->f = NULL; } }
#if TARGET_PC
struct Rs { u8 p[0x48]; FE10_P32(RO) a48; FE10_P32(RO) a4c; FE10_P32(RO) a50; FE10_P32(RO) a54; FE10_P32(RO) a58; };
#else
struct Rs { u8 p[0x48]; RO* a48; RO* a4c; RO* a50; RO* a54; RO* a58; };
#endif
void procBaseAssignExpDtor(Rs* o) {
    if (o != NULL) {
        REL(o, a54)
        REL(o, a48)
        REL(o, a4c)
        REL(o, a50)
        REL(o, a58)
        uiWindowTaskDestroy(o, 0);
    }
}
}
