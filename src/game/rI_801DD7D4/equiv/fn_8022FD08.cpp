/* fn_8022FD08 (0x580): input handler of the shop "confirm" sub-menu (list widget at +0x70). Shows the price
 * (base price * rate + forge surcharge) in widget 4; A on entry 5 buys (or reports "not enough gold"),
 * A on entry 6 closes the sub-menu and returns to the item list, plus the common help-popup handling.
 * Class `sched` (round 20): same instructions and blocks as the original. Moved instruction (read with
 * tools/equiv/dd.py): one `li r5,0` (constant argument of fn_801E5640) is loaded after `li r4,1`
 * instead of before it. Harmless.
 * Self-contained copy of fn_80225DB4.cpp's declarations (other exported functions reduced to prototypes).
 * Caveats: the shC/shD, shG/shH and mvC/mvD/mvE wrapper chains exist only to order the stack slots of the
 * point temporaries; a port should call the innermost helper directly. Names are guesses. */
#include "game/rI_801DD7D4/fn_wf.h"
#pragma auto_inline off
extern "C" {
void* fn_801E5640(void*, int, int);
void fn_801E5734(void*, void*);
void fn_801E518C(void*, void*, int, f32);
void fn_801E4D1C(void*, void*, int);
void fn_801E495C(void*, void*, void*, int);
f32 fn_801E33B4(void*);
f32 fn_801E3468(void*);
void fn_801EA538(void*, void*);
void fn_80083B78(void*);
void fn_80083DC4(void*, int);
void* fn_8010B22C(int);
int fn_8011B8A4(void*);
void* fn_8014C2AC(void*);
extern char lbl_80371E1C[];
extern u8 lbl_803CA870[0x130];
extern u8 lbl_8038FB98[];
#if TARGET_PC
FE10_PROTO void fn_80232864(void* p, ptr32<const void>);
#else
void fn_80232864(void* p, void* arg);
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
static inline void mv(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E459C(s, w, &p, f); }
static inline void mv3(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E495C(s, w, &p, f); }
#if TARGET_PC
struct HH { u8 p[0x64]; FE10_P32(const char) a64; };
#else
struct HH { u8 p[0x64]; const char* a64; };
#endif
static inline void setHelpR(void* s, const char* const& str) { HH* h = (HH*)fn_801E5640(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#define CHAIN(o, fld, fn, v0, v1, v2, v3) { \
    Wy* p; Wy* q; Wy* r; Wy* t; \
    v0 = (o)->fld; p = (o)->parent; \
    if (p) { v1 = p->fld; q = p->parent; if (q) { v2 = q->fld; r = q->parent; if (r) { v3 = r->fld; t = r->parent; if (t) { v3 *= fn(t); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
}
#define FIND(v, id_, fld) v = (Wy*)fn_801E5640(s, id_, 0); if (v == NULL) { v = s->fld; fn_801E5448(s, v); }
#if TARGET_PC
struct S4 { u8 p[0x44]; FE10_P32(Wy) a44; FE10_P32(Wy) a48; FE10_P32(Wy) a4c; FE10_P32(Wy) a50; };
#else
struct S4 { u8 p[0x44]; Wy* a44; Wy* a48; Wy* a4c; Wy* a50; };
#endif
void fn_80225DB4(S4* s);

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S3 { u8 p[0x7c]; FE10_P32(Wy) a7c; u8 p80[8]; struct S3_a88_t { u8 p[0x48]; FE10_P32(void) a48; u8 p4c[0x44]; FE10_P32(const char) a90; }; FE10_P32(S3_a88_t) a88; };
#else
struct S3 { u8 p[0x7c]; Wy* a7c; u8 p80[8]; struct { u8 p[0x48]; void* a48; u8 p4c[0x44]; const char* a90; }* a88; };
#endif
void fn_80233000(S3* s);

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
        void* g = ((void*)fe10_p32(*(uint32_t*)(lbl_803CA870)));
#else
        void* g = *(void**)lbl_803CA870;
#endif
        f32 f;
        o->a44 = g;
        f = g != NULL ? (f32)fn_8011B8A4((u8*)g + 0x12c) : -1.0f;
        o->a40 = f;
    }
    o->a48 = u;
    fn_801E5448(s, o);
    mv(s, (Wy*)o, 0x13d, o->w.y0, 1);
}
void fn_80227528(void* s);


void fn_801E41E4(void*, void*, void*, int);
static inline void mv2(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E41E4(s, w, &p, f); }
s16 fn_802225E8(void*, int);
#if TARGET_PC   /* returns the unit skill slot: its first word is a 32-bit pointer */
FE10_P32(void)* fn_8022291C(void*);
#else
void** fn_8022291C(void*);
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
void fn_801E4F50(void*, void*, int);
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S6 { u8 p[0x88]; struct S6_a88_t { u8 p[0x4c]; FE10_P32(void) a4c; u8 p50[0x28]; FE10_P32(void) a78; }; FE10_P32(S6_a88_t) a88; };
#else
struct S6 { u8 p[0x88]; struct { u8 p[0x4c]; void* a4c; u8 p50[0x28]; void* a78; }* a88; };
#endif
struct W7 { u8 p[0x4e]; u8 a4e; u8 p4f[0x19]; u8 a68; };
void fn_802336E8(S6* s);

void fn_80233944(S6* s);


void fn_801E5954(void*);
void fn_80253EE4(const char*, f32);
extern char lbl_80372600[];
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern u8 lbl_803CAB38[];
int fn_80060754(void*);
int* fn_801059B0(void);
int fn_80105158(int*);
#if TARGET_PC
FE10_PROTO void fn_801E6C44(void*, void*, p32arg);
#else
void fn_801E6C44(void*, void*, int);
#endif
void fn_801E6D50(void*, void*);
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
void fn_80233324(S8* s);


void* fn_802167C8(void*, int, int, int, int, int, int);
void fn_8021A434(void*, void*);
void fn_8021CCF0(void*, int);
void* fn_8021CD4C(void*);
struct C4 { s8 r, g, b, a; };
#if TARGET_PC
FE10_PROTO ptr32<C4> fn_8021CD58(void*);
#else
C4* fn_8021CD58(void*);
#endif
void fn_800D0B38(int, void*);
void* fn_8024BC94(void);
const char* fn_8010F5E0(void*);
#if TARGET_PC
FE10_PROTO p32ret fn_8010F64C(void*, int);
#else
int fn_8010F64C(void*, int);
#endif
void fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
FE10_PROTO p32ret fn_8010B228(void*);
#else
int fn_8010B228(void*);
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
        fn_802167C8(o, 0x198, 0x66, 0x104, 0xda, 0x1e0, 1);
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
        o->a44 = fn_8010B228(lbl_80390B4C);
        o->a48 = 0;
        ((VO0N*)o)->v2C();
    }
    return o;
}
static inline void fmtUnit(char* buf, WN* w) {
    switch (*((s8*)fn_8024BC94() + 0x1bc8)) {
    case 0: {
#if TARGET_PC
        Un* u = (Un*)fe10_p32(w->a44);
#else
        Un* u = (Un*)w->a44;
#endif
        int id = u->a16;
        fn_80290DDC(buf, lbl_80372600 + 0x6b, id + 0x80, 0x22, fn_8010F5E0(u));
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
        n = fn_8010F5E0(u);
        k = fn_8010F64C(u, 0);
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
        fn_80290DDC(buf, lbl_80372600 + 0x6b, id + 0x80, 0x22, fn_8010F5E0(u));
        break;
    }
    }
}
void fn_80230A34(S9* s);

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
void fn_80231DC0(S10* s);

void fn_800D3C30(void*, int);
void* fn_80081194(void*, void*);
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
void fn_800451D4(void*, void*);
void fn_801E6B64(const char*, void*, f32, f32);
int fn_801204E8(void*);
#if TARGET_PC
FE10_PROTO f32 fn_8021DA10(void*, p32arg);
#else
f32 fn_8021DA10(void*, int);
#endif
f32 fn_80062850(void*);
void* fn_8011A158(void*);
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
static inline void popup(const char* m, void* s, XY p) { f32 x = p.x; f32 y = p.y; fn_801E6B64(m, s, x, y); }
#if TARGET_PC   /* r is the {x, y} pair as the host returns it: x in the low half */
static inline XY mk(u32 r) { XY q; q.x = (s16)r; q.y = (s16)(r >> 16); return q; }
#else
static inline XY mk(u32 r) { XY q; q.x = r >> 16; q.y = r; return q; }
#endif
static inline void msgAt(const char* m, void* s, Wy* a) {
    popup(m, s, mk(((SV*)a)->v3C()));
}
static inline void mv6i(void* s, Wy* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; fn_801E495C(s, w, &p, f); }
static inline void mv6j(void* s, Wy* w, s16 x, s16 y, int f) { mv6i(s, w, x, y, f); }
static inline void mv6(void* s, Wy* w, s16 x, s16 y, int f) { mv6j(s, w, x, y, f); }
static inline void fz(void* s, Wy* a) {
    f32 v0, v1, v2, v3;
    Wy* r; Wy* q; Wy* p; Wy* t2;
    v0 = a->a34; p = a->parent;
    if (p) { v1 = p->a34; q = p->parent; if (q) { v2 = q->a34; r = q->parent; if (r) { v3 = r->a34; t2 = r->parent; if (t2) { v3 *= fn_801E3468(t2); } v2 *= v3; } v1 *= v2; } v0 *= v1; }
    if (0.5f != v0) fn_801E518C(s, a, 0, 0.5f);
}
void fn_8022609C(SS* s);

void fn_80220198(SS* s);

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
void fn_80227B2C(S12* s);

#if TARGET_PC
/* Host: clang requires C++ linkage for templates (the file is inside extern "C") */
extern "C++" {
template <class T> static inline void mvRi(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; fn_801E495C(s, w, &p, 0); }
template <class T> static inline void mvRj(void* s, T*& w, s16 x) { mvRi(s, w, x); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { mvRj(s, w, x); }
/* 32-bit slots (Wii-layout structs) */
template <class T> static inline void mvRj(void* s, ptr32<T>& w, s16 x) { T* t = w; mvRj(s, t, x); }
template <class T> static inline void mvR(void* s, ptr32<T>& w, s16 x) { T* t = w; mvR(s, t, x); }
}
#else
template <class T> static inline void mvRi(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; fn_801E495C(s, w, &p, 0); }
template <class T> static inline void mvRj(void* s, T*& w, s16 x) { mvRi(s, w, x); }
template <class T> static inline void mvR(void* s, T*& w, s16 x) { mvRj(s, w, x); }
#endif
int fn_802172F8(void*);
int fn_801A2224(void*);
#if TARGET_PC
FE10_PROTO void fn_801A1DCC(void*, p32arg, f32, f32);
FE10_PROTO void fn_801A1AC4(void*, void*, p32arg, f32, f32);
#else
void fn_801A1DCC(void*, int, f32, f32);
void fn_801A1AC4(void*, void*, int, f32, f32);
#endif
void fn_801A1CFC(void*);
void fn_801A1F64(void*, void*, f32, f32);
void fn_801A1BE0(void*, void*, void*, f32, f32);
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
static inline void sf2(int off) { fn_80253EE4(lbl_80372600 + off, 0.0f); }
static inline void shA(LV* a) {
    XY c = mk(a->v4C());
    int v = a->v48();
    f32 x = c.x; f32 y = c.y;
    fn_801A1DCC(&lbl_8041EB20, v, x, y);
}
static inline void shB(void* s, LV* a) {
    XY c = mk(a->v4C());
    int v = a->v48();
    f32 x = c.x; f32 y = c.y;
    fn_801A1AC4(&lbl_8041EB20, s, v, x, y);
    lbl_8041EB20.fl |= 2;
}
void fn_8022EBB8(S13* s);

#if TARGET_PC
FE10_PROTO p32ret fn_80217ABC(void*);
#else
u32 fn_80217ABC(void*);
#endif
#if TARGET_PC
FE10_PROTO void fn_80110BB4(void*, p32arg);
#else
void fn_80110BB4(void*, u32);
#endif
int fn_80111074(void*);
int fn_800626E0(void*);
void fn_8022E7A0(void*);
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct C0 { FE10_P32(void) vt; int rc; };
#else
struct C0 { void* vt; int rc; };
#endif
static inline void setUnit(S13* s, u32 v) {
    if (s->a40 != v) fn_80110BB4(&s->a40, v);
}
void fn_8022F1A8(S13* s);

void* fn_8011A0A8(void*);
int fn_80105194(void*);
int fn_80129A8C(void*);
struct It2 { u8 p[0x1c]; u8 a1c; u8 p1d[3]; u8 a20; };
#if TARGET_PC
class LI { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } u32 v30() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x30); } };
#else
class LI { public: virtual int v08(int); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual u32 v30(); };
#endif
static inline void* curOf(void* a) { void* r; if (fn_8022291C(a) != NULL) { r = *fn_8022291C(a); } else { r = NULL; } return r; }
#if TARGET_PC
struct S14 { u8 p[0x58]; FE10_P32(C0) a58; };
#else
struct S14 { u8 p[0x58]; C0* a58; };
#endif
static inline BOOL canUse(void) {
    if (fn_80060754(lbl_803CAB38) != 0 && fn_80105194(fn_801059B0()) >= 0) return 1;
#if TARGET_PC
    return ((u32)fn_80129A8C(((void*)fe10_p32(*(uint32_t*)(lbl_803CA870)))) >> 31) ^ 1;
#else
    return ((u32)fn_80129A8C(*(void**)lbl_803CA870) >> 31) ^ 1;
#endif
}
static inline void msgAt2(const char* m, void* s, void* a) {
    popup(m, s, mk(((LI*)a)->v30()));
}
static inline void sh1(void* a, void* cur) {
    XY c = mk(((LI*)a)->v30());
    void* v = fn_8011A0A8(cur);
    f32 x = c.x; f32 y = c.y;
    fn_801A1DCC(&lbl_8041EB20, (int)v, x, y);
}
static inline void sh2(void* s, void* a, void* cur) {
    XY c = mk(((LI*)a)->v30());
    void* v = fn_8011A0A8(cur);
    f32 x = c.x; f32 y = c.y;
    fn_801A1AC4(&lbl_8041EB20, s, (int)v, x, y);
    lbl_8041EB20.fl |= 2;
}
void fn_80228118(S14* s);

extern u8 lbl_8038CE68[], lbl_8038CE30[];
void fn_8021FEC8(void* p);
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
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = ((u8*)fe10_p32(*(uint32_t*)(u + 0xe8)))) l->v30(u); }
#else
static inline void addAll(Lst* l, u8* u) { for (; u != NULL; u = *(u8**)(u + 0xe8)) l->v30(u); }
#endif
void fn_8021FA30(S15* s);

int fn_80112364(void*, int, int, int, int);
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
FE10_PROTO p32ret fn_8022A87C(void*);
#else
u32 fn_8022A87C(void*);
#endif
#if TARGET_PC
FE10_PROTO void fn_8022BC00(void*, p32arg);
#else
void fn_8022BC00(void*, u32);
#endif
void fn_8022BA6C(void*, int);
void fn_8022B9B8(void*, int);
extern char lbl_80372034[];
#if TARGET_PC
class FO { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } void* v10(int a0, int a1) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x10, a0, a1); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28, a0); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0); } };
#else
class FO { public: virtual int v08(); virtual int v0C(); virtual void* v10(int, int); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(void*); virtual int v2C(); virtual int v30(int); };
#endif
void fn_8022D9E0(void* s);

void fn_8022BB24(void*);
void fn_8022B758(void*, const char*);
#if TARGET_PC
FE10_PROTO void fn_8022B880(void*, p32arg);
#else
void fn_8022B880(void*, int);
#endif
void fn_800453B4(void*, int);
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
void fn_8022D508(S21* s);

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct S22 { u8 p[0x44]; int a44; u8 p48[0x10]; struct S22_a58_t { FE10_P32(void) vt; int rc; u8 p8[0x40]; int a48; }; FE10_P32(S22_a58_t) a58; };
#else
struct S22 { u8 p[0x44]; int a44; u8 p48[0x10]; struct { void* vt; int rc; u8 p8[0x40]; int a48; }* a58; };
#endif
void fn_80220B78(S22* s);

void fn_802313D0(S11* s);

void* fn_80081050(void*, void*);
#if TARGET_PC
struct PR2 { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33; FE10_P32(void) a34; FE10_P32(void) a38; };
#else
struct PR2 { u8 p[0x30]; u8 a30; s8 a31; s8 a32; u8 p33; void* a34; void* a38; };
#endif
void fn_800D3BCC(void*, int);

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
void fn_802315E8(S23* s);

void* fn_80223998(void*);
#if TARGET_PC
class LV2 { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } };
#else
class LV2 { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual u32 v3C(); };
#endif
int fn_80127A90(void*);
int fn_8011B680(void*, void*);
int fn_80119F24(void*, void*);
struct It3 { u8 p[0x1c]; u8 a1c; u8 p1d; u8 a1e; };
#if TARGET_PC
struct S24 { u8 p[0x54]; FE10_P32(Wy) a54; FE10_P32(Wy) a58; };
#else
struct S24 { u8 p[0x54]; Wy* a54; Wy* a58; };
#endif
#if TARGET_PC
/* Host: clang requires C++ linkage for templates (the file is inside extern "C") */
extern "C++" {
template <class T> static inline void mvR1(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; fn_801E495C(s, w, &p, 1); }
template <class T> static inline void mvRa(void* s, T*& w, s16 x) { mvR1(s, w, x); }
template <class T> static inline void mvRa(void* s, ptr32<T>& w, s16 x) { T* t = w; mvRa(s, t, x); }
}
#else
template <class T> static inline void mvR1(void* s, T*& w, s16 x) { XY p; s16 y = ((Wy*)w)->y; p.x = x; p.y = y; fn_801E495C(s, w, &p, 1); }
template <class T> static inline void mvRa(void* s, T*& w, s16 x) { mvR1(s, w, x); }
#endif
static inline void msg3(const char* m, void* s, void* a) { popup(m, s, mk(((LV2*)a)->v3C())); }
static inline void sha(void* a, void* cur) {
    XY c = mk(((LV2*)a)->v3C());
    void* v = fn_8011A0A8(cur);
    f32 x = c.x; f32 y = c.y;
    fn_801A1DCC(&lbl_8041EB20, (int)v, x, y);
}
static inline void shb(void* s, void* a, void* cur) {
    XY c = mk(((LV2*)a)->v3C());
    void* v = fn_8011A0A8(cur);
    f32 x = c.x; f32 y = c.y;
    fn_801A1AC4(&lbl_8041EB20, s, (int)v, x, y);
    lbl_8041EB20.fl |= 2;
}
static inline void rel2(Wy*& w) {
    C0* p = (C0*)w;
    if (p) {
        if (--p->rc == 0 && p) ((LI*)p)->v08(1);
        w = 0;
    }
}
void fn_80226DF8(S24* s);

extern u8 lbl_8038FA38[], lbl_8038E160[];
void fn_8014BED4(void*, void*);
void* fn_800D4188(const char*, void*);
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
        fn_802167C8(o, 0xe0, 0x66, 0x158, 0xda, 0x226, 0);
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
void fn_8022E2D0(S27* s);

#if TARGET_PC
FE10_PROTO char * fn_80110F08(void*);
#else
u32 fn_80110F08(void*);
#endif
void fn_8022DE0C(void*, const char*, int, void*);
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
    r = (Un*)u[0];
    if (r != NULL) id = r->a16; else id = 0;
    n = fn_8010F5E0(r);
    fn_8022DE0C((void*)fn_80110F08(u), n, (u8)id + 0x81, s);
}
void fn_802326F0(S28* s);

void fn_802327A4(S28* s);

}

/* ---- from build/tmp/r20i/frag_FD08.cpp ---- */
extern "C" {
#if TARGET_PC   /* Wii layout: 32-bit vptr word (LS2) and pointer slots */
struct O70 : LS2 { int rc; s16 id; s16 x, y; u8 pe[0x62]; FE10_P32(Bf) a70; };
struct S16b_a88_t { u8 p[0x10]; FE10_P32(void) a10; u8 p14[0x4c]; FE10_P32(void) a60; u8 p64[0x28]; FE10_P32(const char) a8c; u8 p90[0x14]; FE10_P32(const char) aa4; };
struct S16b { u8 p[0x40]; u32 a40; u8 p44[0x28]; FE10_P32(Wy) a6c; FE10_P32(O70) a70; u8 p74[0x10]; f32 a84; FE10_P32(S16b_a88_t) a88; };
#else
struct O70 : LS2 { int rc; s16 id; s16 x, y; u8 pe[0x62]; Bf* a70; };
struct S16b { u8 p[0x40]; u32 a40; u8 p44[0x28]; Wy* a6c; O70* a70; u8 p74[0x10]; f32 a84; struct { u8 p[0x10]; void* a10; u8 p14[0x4c]; void* a60; u8 p64[0x28]; const char* a8c; u8 p90[0x14]; const char* aa4; }* a88; };
#endif
static inline void mvC(void* s, Wy* w, s16 x, s16 y, int f) { mv(s, w, x, y, f); }
static inline void mvD(void* s, Wy* w, s16 x, s16 y, int f) { mvC(s, w, x, y, f); }
static inline void shC(S16b* s) {
        XY q = mk(s->a70->v4C());
        int v = s->a70->v48();
        f32 x = q.x; f32 y = q.y;
        fn_801A1AC4(&lbl_8041EB20, s, v, x, y);
        lbl_8041EB20.fl |= 2;
}
static inline void shD(S16b* s) { shC(s); }
static inline void shE(S16b* s) { shD(s); }
static inline void shF(S16b* s) { shE(s); }
static inline void mvE(void* s, Wy* w, s16 x, s16 y, int f) { mvD(s, w, x, y, f); }
static inline void shG(S16b* s) {
            XY q = mk(s->a70->v4C());
            int v = s->a70->v48();
            f32 x = q.x; f32 y = q.y;
            fn_801A1DCC(&lbl_8041EB20, v, x, y);
}
static inline void shH(S16b* s) { shG(s); }
static inline void shI(S16b* s) { shH(s); }
void fn_8022FD08(S16b* s) {
    WB4* b;
    int cur;
    Bf* it;
    int k;
    int price;
    b = (WB4*)fn_801E5640(s, 4, 0);
    cur = s->a70->v34();
    it = s->a70->a70;
    s->a70->v38(1);
    fn_801E5954(s);
    if ((s16)cur != (s16)s->a70->v34()) {
        s->a70->v34();
        if (fn_801A2224(&lbl_8041EB20) != 0) {
        shH(s);
        }
    }
    price = (int)(s->a84 * (f32)fn_80111074(it));
    price += fn_80112364(it, -1, -1, -1, -1);
    b->a44 = price;
    if (inputBlocked()) return;
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && fn_801A2224(&lbl_8041EB20) == 0) {
        switch ((s16)s->a70->v34()) {
        case 5:
            if (price > fn_800626E0(lbl_803CAB38)) {
                sf2(0x24);
                fn_8014C2AC(s->a88->a60);
                { void* t = s; const char* h = s->a88->aa4; setHelpR(t, h); }
                fn_80083DC4(s, 0x2a);
            } else {
                mvR(s, s->a70, 0x134);
                sf2(0x32);
                fn_80083B78(s);
            }
            break;
        case 6: {
            Wy* c;
            u32 u;
            sf2(0x42);
            mvR(s, s->a70, 0x134);
            {
                O70* p = s->a70;
                if (p) {
                    if (--p->rc == 0 && p) p->v08(1);
                    s->a70 = 0;
                }
            }
            it->fl = 0;
            FIND(c, 1, a6c);
            if (c->x != 0xe0) mvE(s, c, 0xe0, c->y, 1);
            u = fn_80217ABC(c);
            b = (WB4*)fn_801E5640(s, 4, 0);
            if (u != 0) {
                fn_80110BB4(&s->a40, u);
                b->a44 = (f32)fn_80111074(&s->a40) * s->a84;
            }
            fn_801E5734(s, c);
            fn_8014C2AC(s->a88->a10);
            { void* t = s; const char* h = s->a88->a8c; setHelpR(t, h); }
            fn_80083DC4(s, 0xa);
            break;
        }
        }
    } else if ((k & 0x4000) && fn_801A2224(&lbl_8041EB20) == 0) {
        s->a70->v30(5);
        sf2(0x32);
    } else if ((k & 0x2000) && fn_801A2224(&lbl_8041EB20) == 0) {
        shD(s);
    } else if ((k & 0x2800) && fn_801A2224(&lbl_8041EB20) != 0) {
        fn_801A1CFC(&lbl_8041EB20);
    }
}
}
