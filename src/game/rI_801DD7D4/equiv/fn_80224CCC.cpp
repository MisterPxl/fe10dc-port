#include "game/names.h"
/* symcheck: r21 review, real but harmless. eduSkillListLayout: (b) block 12: fields 0x14/0xC/0x10/0x18 of `o` are read on
   the other side of the stores to fields 0x62/0x8A of the same object (same base, disjoint offsets). See
   docs/SCHED_REVIEW.md. */
/* eduSkillListLayout: class `sched` (round 19): same instructions per basic block as the original, a few of them
   (independent loads, constants or stores) in another order; checked with tools/equiv/dd.py. */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
#pragma inline_max_size(20000)
#pragma inline_depth(16)
extern "C" {
f32 gameDataBonusExpGet(void*);
extern u8 lbl_803CAB38[];
extern u8 lbl_8038FC08[], lbl_8038CD98[];
struct Col { u8 r, g, b, a; Col() {} Col(u8 x, u8 y, u8 z, u8 w) { r = x; g = y; b = z; a = w; } Col& operator=(const Col& o) { if (this != &o) { r = o.r; g = o.g; b = o.b; a = o.a; } return *this; } };
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct Ea { FE10_P32(void) vt; int a4; int a8; u8 ac, ad; s16 ax, ay, az; s16 a14; u8 p16[2]; f32 a18, a1c; Col c; f32 a24; };
#else
struct Ea { void* vt; int a4; int a8; u8 ac, ad; s16 ax, ay, az; s16 a14; u8 p16[2]; f32 a18, a1c; Col c; f32 a24; };
#endif
static inline void eaBase(Ea* m, int d) {
    m->vt = lbl_8038C294;
    m->a4 = 0;
    m->a8 = d;
    m->ac = 1;
    m->ad = 1;
    m->a14 = 0;
    m->a18 = 1.0f;
    m->a1c = 1.0f;
    m->c.r = 0x80; m->c.g = 0x80; m->c.b = 0x80; m->c.a = 0xff;
    m->a24 = 0.0f;
    ((VO0N*)m)->v0C();
}
static inline void eaArrow(Ea* m, int d, Col& k) {
    eaBase(m, d);
    m->vt = lbl_8038CD98;
    m->ad = 0;
    k.r = 0x40; k.g = 0x40; k.b = 0x80; k.a = 0xff;
    m->c = k;
}
static inline void eaPlain(Ea* m, int d) {
    eaBase(m, d);
    m->vt = lbl_8038C260;
    ((VO0N*)m)->v0C();
}
#if TARGET_PC
struct W114 { WF w; FE10_P32(void) a40; f32 a44; int a48; Ea e[5]; };
#else
struct W114 { WF w; void* a40; f32 a44; int a48; Ea e[5]; };
#endif
#if TARGET_PC
struct S17 { u8 p[0x48]; FE10_P32(void) a48; u8 p4c[0xc]; FE10_P32(W114) a58; };
#else
struct S17 { u8 p[0x48]; void* a48; u8 p4c[0xc]; W114* a58; };
#endif
static inline W114* newW114(void) {
    W114* o = (W114*)fn_80079150(0x114);
    if (o != NULL) {
        Col k0, k1, k2, k3;
        wfInit(&o->w, 0, 0x3b, 0x260, 0xb1, 0x260, 0x76, 0x1f4, 0x10);
        o->w.vt = lbl_8038FC08;
        o->a40 = 0;
        o->a44 = gameDataBonusExpGet(lbl_803CAB38);
        o->a48 = 0;
        { Ea* m = &o->e[0]; eaArrow(m, 2, k0); }
        { Ea* m = &o->e[1]; eaArrow(m, 3, k1); }
        { Ea* m = &o->e[2]; eaArrow(m, 0, k2); }
        { Ea* m = &o->e[3]; eaArrow(m, 1, k3); }
        { Ea* m = &o->e[4]; eaPlain(m, 2); }
        ((VO0N*)o)->v2C();
    }
    return o;
}
void eduExpPanelBuild(S17* s);

void* uiTaskWindowFindById(void*, int, int);
void forgeOptionWindowSetItem(void*, void*);
extern u8 lbl_8038F934[];
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WF2 { FE10_P32(void) vt; u8 p4[0x6c]; u8 a70[4]; s16 a74; u8 p76[2]; Ea e[8]; int a1b8, a1bc; };
#else
struct WF2 { void* vt; u8 p4[0x6c]; u8 a70[4]; s16 a74; u8 p76[2]; Ea e[8]; int a1b8, a1bc; };
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S18 { u8 p[0x40]; u8 a40[0x30]; FE10_P32(WF2) a70; u8 p74[0x14]; struct S18_a88_t { u8 p[0x8c]; FE10_P32(const char) a8c; }; FE10_P32(S18_a88_t) a88; };
#else
struct S18 { u8 p[0x40]; u8 a40[0x30]; WF2* a70; u8 p74[0x14]; struct { u8 p[0x8c]; const char* a8c; }* a88; };
#endif
void* shopListWindowCtor(void*, int, int, int, int, int, int);
static inline WF2* newF2(void) {
    WF2* o = (WF2*)fn_80079150(0x1c0);
    if (o != NULL) {
        Col k4, k5, k6, k7;
        shopListWindowCtor(o, 0x134, 0x66, 0x160, 0xda, 0x46, 1);
        o->vt = lbl_8038F934;
        *(int*)o->a70 = 0;
        o->a74 = 0;
        { Ea* m = &o->e[0]; eaPlain(m, 1); }
        { Ea* m = &o->e[1]; eaPlain(m, 1); }
        { Ea* m = &o->e[2]; eaPlain(m, 1); }
        { Ea* m = &o->e[3]; eaPlain(m, 1); }
        { Ea* m = &o->e[4]; eaArrow(m, 0, k4); }
        { Ea* m = &o->e[5]; eaArrow(m, 1, k5); }
        { Ea* m = &o->e[6]; eaArrow(m, 2, k6); }
        { Ea* m = &o->e[7]; eaArrow(m, 3, k7); }
        o->a1b8 = 0;
        o->a1bc = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
#if TARGET_PC
struct HH { u8 p[0x64]; FE10_P32(const char) a64; };
#else
struct HH { u8 p[0x64]; const char* a64; };
#endif
static inline void setHelpR(void* s, const char* const& str) { HH* h = (HH*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#if TARGET_PC
class FV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0); } };
#else
class FV { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(int); };
#endif
void forgeShopParamEditBuild(S18* s);

extern u8 lbl_8038CD64[], lbl_8038CA88[], lbl_80390468[];
void baseCharGridCtor(void*, int, int, int, s16);
#if TARGET_PC
class HO { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C(void* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
class HO { public: virtual int v08(); virtual int v0C(void*, int); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); };
#endif
struct SB { WF w; s16 a40, a42, a44; u8 a46; u8 p47; int a48, a4c, a50; Ea e0, e1; };
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct HS { FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; };
#else
struct HS { void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; };
#endif
static inline s16 ihW(HS* o) { return o->ix1 - o->ix0; }
static inline s16 ihH(HS* o) { return o->iy1 - o->iy0; }
static inline s16 hW(HS* o) { return o->x1 - o->x0; }
static inline s16 hH(HS* o) { return o->y1 - o->y0; }
static inline void setI(HS* o, int a, int b, int c, int d) { o->ix0 = a; o->iy0 = b; o->ix1 = c; o->iy1 = d; }
static inline void rmc(HO* o, void* c) { if (c != NULL) o->v0C(c, 0); }
static inline void wfInit2(WF* w, int x, int y, int ww, int hh, s16 a) { s16 x1 = (s16)x + ww; s16 y1 = (s16)y + hh; wfInit(w, x, y, x1, y1, ww, hh, a, 0x10); }
static inline void apos(SB* o, s16 cx, s16 r) {
    s16 m = r >> 1;
    o->e0.ax = cx;
    o->e0.ay = -(m + o->w.iy0);
    o->e0.az = 0;
    o->e1.ax = cx;
    o->e1.ay = (s16)((s16)(o->w.y1 - o->w.y0) - o->w.iy1) + (s16)(o->w.iy1 - o->w.iy0) + m;
    o->e1.az = 0;
}
static inline SB* newSB(HS* p) {
    SB* o = (SB*)fn_80079150(0xa4);
    if (o != NULL) {
        Col k1, k0;
        s16 a = p->a26;
        s16 xo = ihW(p) - 0x10;
        s16 h = p->iy1 - p->iy0;
        wfInit2(&o->w, xo, 0, 8, h, a - 5);
        o->w.vt = lbl_8038CD64;
        o->a40 = 0; o->a42 = 0; o->a44 = 0;
        o->a46 = 1;
        o->a48 = 1;
        o->a4c = 0; o->a50 = 0;
        { Ea* m = &o->e0; eaArrow(m, 2, k0); }
        { Ea* m = &o->e1; eaArrow(m, 3, k1); }
        o->w.vt = lbl_8038CA88;
        o->w.iy0 = 0x18;
        o->w.iy1 = (s16)(o->w.y1 - o->w.y0) - 0x18;
        {
            s16 cx = ((s16)(o->w.ix1 - o->w.ix0) + 1) >> 1;
            apos(o, cx, ((VO0N*)&o->e1)->v24());
        }
    }
    return o;
}
#if TARGET_PC
struct HA { HS h; u8 p[0x74 - sizeof(HS)]; FE10_P32(SB) a74; FE10_P32(void) a78; FE10_P32(HS) a7c; };
#else
struct HA { HS h; u8 p[0x74 - sizeof(HS)]; SB* a74; void* a78; HS* a7c; };
#endif
#if TARGET_PC
struct HB { HS h; u8 p[0x4c - sizeof(HS)]; FE10_P32(SB) a4c; };
#else
struct HB { HS h; u8 p[0x4c - sizeof(HS)]; SB* a4c; };
#endif
void eduSkillListLayout(HB* o) {
    setI(&o->h, 3, 6, hW(&o->h) - 3, hH(&o->h) - 6);
    o->h.tx = 0x18;
    o->h.ty = 6;
    rmc((HO*)o, o->a4c);
    {
        SB* b = newSB(&o->h);
        o->a4c = b;
        b->a50 = 1;
        uiWindowAddChild(o, o->a4c);
    }
}
}