#include "game/names.h"
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned long long u64;
typedef float f32;
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#define NULL 0
extern "C" {
extern u32 lbl_804CB700;
extern char lbl_803E7290[];
extern char lbl_803C8E80[];
struct C4 { u8 r, g, b, a; };
int textLineHeightScaled(int, f32);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxTextSetOffsetX(int, f32);
void gfxAppendText(const char*);
void textDrawAligned(int, int, int, const char*);
void scrollListRowFrameDraw(int, int, int, int);
const char* messageTextResolve(const char*);
void textDrawFormattedSized(int x, int y, int a, int b, int c, f32 s, f32 t, const char* f, ...);
void textDrawFormattedSimple(int, int, int, const char*, ...);
C4* textColourGet(int i);
void gfxSetColourPacked(C4);
void textDrawNumberAligned(int, int, int, int, int);
u32* uiNodeMapPoint(void*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
}
struct DB { u8 pad[0x44]; };
#if TARGET_PC
class DV : public DB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18(int a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0, a1, a2); }
    int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
};
#else
class DV : public DB {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14();
    virtual int v18(int, int, int);
    virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48();
    virtual int v4C(); virtual int v50();
};
#endif
#define FONT ((DV*)lbl_803E7290)
#if TARGET_PC
class WV { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
class WV { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34(); };
#endif
static inline void ALPHA(f32 f) { gfxStateBegin(); gfxDepthAdd(f); gfxStateEnd(); }

extern "C" {
extern char lbl_8036F03C[];
extern const f32 lbl_804CFA08;
struct Ps { s16 x, y; };
struct W;
W* uiTaskWindowFindById(void*, int, int);
void uiSlideTaskInsertEntry(void*, W*);
void uiSlideTaskCreateModeB(void*, W*, Ps*, int);
void uiBrightnessTaskCreate(void*, W*, int, f32);
void uiSlideTaskCreateModeC(void*, W*, Ps*, int);
void* unitListWindowEntryAtCursor(void*);
void uiSlideTaskMoveEntryToEnd(void*, W*);
f32 uiWindowChainBrightness(W*);
#if TARGET_PC
struct W { u8 p[0xa]; s16 xa, xc; u8 pe[0x34 - 0xe]; f32 x34; u8 p38[4]; FE10_P32(W) x3c; u8 p40[0xe]; u8 x4e; u8 p4f[2]; u8 x51; u8 p52[0x12]; FE10_P32(const char) x64; u8 x68; u8 p69[0x13]; int x7c, x80; };
#else
struct W { u8 p[0xa]; s16 xa, xc; u8 pe[0x34 - 0xe]; f32 x34; u8 p38[4]; W* x3c; u8 p40[0xe]; u8 x4e; u8 p4f[2]; u8 x51; u8 p52[0x12]; const char* x64; u8 x68; u8 p69[0x13]; int x7c, x80; };
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Sc { u8 p[0x40]; FE10_P32(W) x40; FE10_P32(W) x44; FE10_P32(W) x48; FE10_P32(W) x4c; FE10_P32(W) x50; };
#else
struct Sc { u8 p[0x40]; W* x40, *x44, *x48, *x4c, *x50; };
#endif
static inline void setX(Sc* o, W* w, s16 x, int f) { s16 y = w->xc; Ps t; t.x = x; t.y = y; uiSlideTaskCreateModeB(o, w, &t, f); }
static inline void setY(Sc* o, W* w, s16 y, int f) { Ps t; t.x = w->xa; t.y = y; uiSlideTaskCreateModeB(o, w, &t, f); }
#define FETCH(v, id, d) \
    v = uiTaskWindowFindById(o, id, 0); \
    if (v == 0) { v = o->d; uiSlideTaskInsertEntry(o, v); }
static inline BOOL eq1(f32 k) { return k == 1.0f; }
static inline BOOL nearE(const f32& a, const f32& b) { return a != b; }
#define CHECK CHAIN(k, a, uiWindowChainBrightness, x34); { f32 one = 1.0f; if (one != k) uiBrightnessTaskCreate(o, a, 0, one); }
#define CHAIN(res, W0, FN, F) {     W* w1 = (W0);     v1 = w1->F;     if (w1->x3c) {         W* w2 = w1->x3c;         v2 = w2->F;         if (w2->x3c) {             W* w3 = w2->x3c;             v3 = w3->F;             if (w3->x3c) {                 W* w4 = w3->x3c;                 v4 = w4->F;                 if (w4->x3c) v4 *= FN(w4->x3c);                 v3 *= v4;             }             v2 *= v3;         }         v1 *= v2;     }     res = v1; }
static inline W* fetch(Sc* o, int id, W* const& d) { W* v = uiTaskWindowFindById(o, id, 0); if (v == 0) { v = d; uiSlideTaskInsertEntry(o, v); } return v; }
static inline W* fetchA(Sc* o) { W* v = uiTaskWindowFindById(o, 0x100, 0); if (v == 0) { v = o->x40; uiSlideTaskInsertEntry(o, v); } return v; }
static inline void help(Sc* o, const char* const& s) {
    W* h = uiTaskWindowFindById(o, -0x1000, 0);
    if (h) h->x64 = s;
}
void outfitMainLayoutRestore(Sc* o) {
    /*P*/
    W* a;
    W* b;
    f32 k;
    f32 v4;
    f32 v3;
    f32 v2;
    f32 v1;
/*E*/
    a = fetchA(o);
    if (a->xc != 0x1c) setY(o, a, 0x1c, 0);
    a->x51 = 0;
    a->x7c = 0;
    a->x80 = 0;
    CHECK
    FETCH(b, 0x101, x44);
    if (b->xa != 0x12a) setX(o, b, 0x12a, 0);
    FETCH(b, 0x102, x48);
    if (b->xc != 0x13) setY(o, b, 0x13, 0);
    FETCH(b, 0x103, x4c);
    b->x68 = 0;
    b->x4e = 1;
    uiSlideTaskMoveEntryToEnd(o, a);
    help(o, lbl_8036F03C + 0x18);
}

static inline void setX5(Sc* o, W* w, s16 x, int f) { s16 y = w->xc; Ps t; t.x = x; t.y = y; uiSlideTaskCreateModeC(o, w, &t, f); }
#if TARGET_PC
class VW { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0); } };
#else
class VW { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(void*); };
#endif
void itemTradePartnerModeLayout(Sc* o) {
    /*P*/
    W* a;
    W* b;
    f32 k;
    f32 v4;
    f32 v3;
    f32 v2;
    f32 v1;
/*E*/
    a = fetchA(o);
    if (a->xc != 0x1c) setY(o, a, 0x1c, 1);
    CHECK
    {
    W* c;
    int one = 1;
    a->x51 = one;
    c = o->x4c;
    c->x68 = 0;
    c->x4e = one;
    }
    {
    W* w = uiTaskWindowFindById(o, 0x105, 0);
    if (w) setX5(o, w, 0x189, 0);
    }
    {
    W* w = uiTaskWindowFindById(o, 0x109, 0);
    if (w) setX5(o, w, 0x197, 0);
    }
    FETCH(b, 0x104, x50);
    if (b->xa != 0x138) setX(o, b, 0x138, 0);
    ((VW*)b)->v34(unitListWindowEntryAtCursor(a));
    uiSlideTaskMoveEntryToEnd(o, a);
    help(o, lbl_8036F03C + 0x5e);
}
}
