#include "game/names.h"
/* WIP (round 18): class `other`, 418 of 418 instructions, 10 masked diff lines, all in the third
   colour clamp before gActorSetRgb: the original keeps the min/max pointer in r3 and loads o->a4c
   after the last dereference; ours puts the pointer in r6 and loads o->a4c one instruction early
   (and so swaps the lo/hi stores). Everything else, including stack slots, is identical. */
/* unitInfoPanelDraw: draw of the unit summary box (name, class, level/exp, HP) with the 3-D unit
   portrait model placed and tinted by the widget's inherited scale/alpha chain. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void unitInfoPanelFrameDraw(int, int, int);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxDepthAdd(f32);
void gfxClearStateCallback(void);
void gfxSetAlphaScale(int);
const char* personDisplayName(void*);
const char* jobNameRubyText(void*);
const char* recordDisplayName(void*);
int textWidthEscaped(f32, const char*, int);
void uiTextDrawColour(int, int, int, const char*, ...);
void uiTextDrawColourMode(int, int, int, int, const char*, ...);
u8* saveSystemBlockAddress(void);
int unitGetExperience(void*);
int unitEffectiveMaxHp(void*);
void fn_80312654(f32*, int, f32);
void fn_80312378(f32*, f32*, f32*);
void fn_80312954(f32*, f32*, f32, f32, f32);
void fn_803128E0(f32*, void*, f32, f32, f32);
f32 uiWindowChainAlpha(void*);
f32 uiWindowChainBrightness(void*);
void gActorSetRgb(void*, int, int, int);
void gActorSetAlpha(void*, int);
void gActorSetAltAlpha(void*, int);
void gAnimClockAdvance(void*);
void gActorPoseUpdate(void*);
void unitModelHideListedParts(void*, void*);
void modelGlowRender(int);
void gfxDrawBegin(int);
#if TARGET_PC
void drawStateCallbackSet(const void*, const void*);   /* host definition takes pointers (rJ fn_8007DEE4.cpp) */
#else
void drawStateCallbackSet(void*, void*);
#endif
void gfxDrawEnd(void);
void gModelDrawAllLayers(void* p);
void screenAlphaClear(void);
extern char lbl_8036EF28[];
}
struct Vec { f32 x, y, z; };
#if TARGET_PC
struct Unit { u8 p[0xec]; FE10_P32(void) xec; FE10_P32(void) xf0; u8 pf4[0xa]; s8 xfe; u8 pff[0x15]; s8 x114; };
#else
struct Unit { u8 p[0xec]; void* xec; void* xf0; u8 pf4[0xa]; s8 xfe; u8 pff[0x15]; s8 x114; };
#endif
extern "C" Vec unitModelCardOffset(Unit*, f32);
#if TARGET_PC
struct N3 { u8 p[0x30]; f32 sy, sz; u8 p38[4]; FE10_P32(N3) parent; };
#else
struct N3 { u8 p[0x30]; f32 sy, sz; u8 p38[4]; N3* parent; };
#endif
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(N3) parent; FE10_P32(Unit) a40; u8 p44[8]; FE10_P32(u8) a4c;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; N3* parent; Unit* a40; u8 p44[8]; u8* a4c;
};
#endif
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    N3* p; N3* q; N3* r; N3* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
static inline const int& Max(const int& a, const int& b) { return a < b ? b : a; }
static inline const int& Min(const int& a, const int& b) { return a < b ? a : b; }
static inline int clampC(u8 c, f32 k) {
    int v = (int)(c * k);
    int hi = 0xff;
    int lo = 0;
    return Min(Max(lo, v), hi);
}
struct C3 { u8 r, g, b; C3(u8 r_, u8 g_, u8 b_) : r(r_), g(g_), b(b_) {} };
#if TARGET_PC
extern "C" int fe10_prep_portrait(void* unit, void* widget, int w, int h);   /* gameplay.cpp */
#endif
extern "C" void unitInfoPanelDraw(MV* o, void* c) {
    f32 a, b, d, e;
    Unit* u;
    const char* s;
    f32 x, y;
    o->v14();
    unitInfoPanelFrameDraw(0, 0, 0x10);
    o->v18(c);
    u = o->a40;
    if (u == NULL) return;
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    s = personDisplayName(u->xec);
    uiTextDrawColour((0xbc - (s16)textWidthEscaped(1.0f, s, -1)) >> 1, -0x14, 0x1f, s);
    if ((s8)saveSystemBlockAddress()[0x1bc8] == 0) {
        s = jobNameRubyText(u->xf0);
        if (s != NULL) {
            uiTextDrawColourMode(9, (s16)(0xc0 - ((s16)textWidthEscaped(1.0f, s, 5) >> 1)), 4, 0x1f, s);
        }
    }
    s = recordDisplayName(u->xf0);
    uiTextDrawColour((s16)(0xc0 - ((s16)textWidthEscaped(1.0f, s, -1) >> 1)), 0x18, 0x1f, s);
    uiTextDrawColour(0x9c, 0x36, 0x1f, lbl_8036EF28 + 5, u->xfe);
    if ((u8)unitGetExperience(u) != 0xff) {
        uiTextDrawColour(0xea, 0x36, 0x1f, lbl_8036EF28 + 5, (u8)unitGetExperience(u));
    } else {
        uiTextDrawColour(0xea, 0x36, 0x1f, lbl_8036EF28 + 9);
    }
    uiTextDrawColour(0x9c, 0x52, 0x1f, lbl_8036EF28 + 0xe, u->x114);
    uiTextDrawColour(0xd6, 0x52, 0xc, lbl_8036EF28 + 0x14, (s16)unitEffectiveMaxHp(u));
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
#if TARGET_PC
    /* mod option ui.prep_portraits (default on, 2026-11-25): the unit's portrait in place
       of the turning 3D map model (Items / Skills / Award Exp unit panels) */
    if (fe10_prep_portrait(u, o, o->ix1 - o->ix0, o->iy1 - o->iy0)) return;
#endif
    {
        f32 m1[12];
        f32 m2[12];
        x = 64.0f + o->x0;
        y = 70.0f + o->y0;
        Vec v = unitModelCardOffset(u, 1.0f);
        x += v.x;
        y += v.y;
        fn_80312654(m1, 'y', -0.5235988f);
        fn_80312654(m2, 'x', 3.6651914f);
        fn_80312378(m2, m1, m2);
        fn_80312954(m2, m2, 3.5f, 3.5f, 3.5f);
        fn_803128E0(m2, o->a4c + 0x10, x, y, o->a26);
    }
    CHAIN(o, sz, uiWindowChainBrightness, a, b, d, e)
    {
        C3 k(0x80, 0x80, 0x80);
        u8 cr = clampC(k.r, a);
        u8 cg = clampC(k.g, a);
        int cb = clampC(k.b, a);
        gActorSetRgb(o->a4c, cr, cg, (u8)cb);
    }
    CHAIN(o, sy, uiWindowChainAlpha, a, b, d, e)
    gActorSetAlpha(o->a4c, (u8)(255.99f * a));
    gActorSetAltAlpha(o->a4c, 0xff);
    gAnimClockAdvance(o->a4c);
    gActorPoseUpdate(o->a4c);
    unitModelHideListedParts(u, o->a4c);
    modelGlowRender(o->a26 - 2);
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->flags | 0x400));
    gfxDepthAdd(1.0f);
    CHAIN(o, sy, uiWindowChainAlpha, a, b, d, e)
    gfxSetAlphaScale((u8)(255.99f * a));
    gfxStateEnd();
    gfxDrawBegin(0xb);
    drawStateCallbackSet(gModelDrawAllLayers, o->a4c);
    gfxDrawEnd();
    gfxStateBegin();
    gfxDepthAdd(1.0f);
    gfxStateEnd();
    gfxDrawBegin(0xb);
    drawStateCallbackSet(screenAlphaClear, 0);
    gfxDrawEnd();
}
