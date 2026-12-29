#include "game/names.h"
/* unitStatListDraw (round 22, agent r22b): class `sched`, 1 masked word differs.
 * Unit status window panel: three labelled stat rows (unitWeightBase, unitWeightEffective,
 * unitEffectiveMovement) and up to four non-zero entries out of 12 (unitWeaponRankFor) drawn in a 2x2 grid
 * with an icon (font glyph buttonKindToGlyphIndex(i)) and the value text (weaponRankTextFromExp), coloured 0x27
 * when the entry reaches the cap in u->xf0->a[i], else colour 1.
 *
 * Rebuilt from the round-13 fragment (wip/r13a/fn_801EB490.cpp, which included a lost
 * hdr.h) with the declarations of the exact sibling fn_801EAF64.cpp; prototypes of
 * textDrawFormattedSized and textLineHeightScaled follow docs/signatures/CATALOG.tsv (floats first; the old
 * fragment put them later, which uses the same registers). unitWeaponRankFor is declared as
 * returning int: its code tail-calls unitWeaponRankAdjust and the value is used here, although the
 * CATALOG lists the rH definition as void.
 *
 * Differences: register allocation throughout (about 40 words), and the scheduler puts
 * `mr r19,r4` before `lwz r23,0x40(r3)` in the prologue and swaps a clrlwi/mullw pair in
 * the grid-position block. symcheck --anon --xargs: 70 blocks, 0 differ.
 */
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
int textLineHeightScaled(f32 f, int idx);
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
void textDrawFormattedSized(f32 a, f32 b, int x, int y, int col, int k1, int k2, const char* fmt, ...);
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
void gfxSetColourPacked(C4);
}
extern "C" {
extern char lbl_8036EF28[];
extern C4 lbl_804CF9CC;
s8 unitWeightBase(void*);
s8 unitWeightEffective(void*);
s8 unitEffectiveMovement(void*);
int unitWeaponRankFor(void*, u8);
int buttonKindToGlyphIndex(u8);
const char* weaponRankTextFromExp(s16);
}
struct UF { u8 p[0xd0]; s16 a[12]; };
#if TARGET_PC
struct UO { u8 p[0xf0]; FE10_P32(UF) xf0; };
#else
struct UO { u8 p[0xf0]; UF* xf0; };
#endif
#if TARGET_PC
class WO { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
  u32 x4; u8 p8[0xa]; s16 x12, x14, x16, x18; u8 p1a[4]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; FE10_P32(UO) x40; u8 p44[2]; s16 x46, x48, x4a, x4c; };
#else
class WO { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(void*); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual int v30(); virtual int v34();
  u32 x4; u8 p8[0xa]; s16 x12, x14, x16, x18; u8 p1a[4]; s16 x1e, x20; u8 p22[0x38 - 0x22]; u32 x38; u8 p3c[4]; UO* x40; u8 p44[2]; s16 x46, x48, x4a, x4c; };
#endif
static inline void ZS(WO* o) { gfxStateBegin(); gfxStateLoadTexture(0, (u16)(o->x38 | 3)); gfxStateEnd(); }
#define TXT(x, y, s) textDrawFormattedSized(1.0f, 0.0f, (s16)(x), (s16)(y), 0x1d, 1, 0, messageTextResolve(s))
static inline void row(s16 x, int y0, const char* s, s8 (*f)(void*), UO* u) {
    int y = y0 - 2;
    TXT(x + 0x8e, y, s);
    gfxDrawBegin(5);
    gfxTextSetOffsetX(1, 2.0f);
    textDrawNumberAligned(x + 0xee, y, 0, 0, f(u));
    gfxDrawEnd();
}
extern "C" void unitStatListDraw(WO* o, void* a) {
/*P*/
    int yb;
    int w;
    int dy2;
    int dy;
    UO* u;
    s16 x;
    int i;
    int yy;
    int h;
    int n;
    int e;
    int y1;
    int rx;
    int ry;
    const char* base;
/*E*/
    u = o->x40;
    o->v34();
    o->v18(a);
    {
    s16 hh = o->x18 - o->x14;
    s16 ww = o->x16 - o->x12;
    o->x46 = 0;
    o->x48 = 0;
    o->x4a = ww;
    o->x4c = hh;
    }
    uiNodeMapPoint(o, &o->x46, &o->x46);
    uiNodeMapPoint(o, &o->x4a, &o->x4a);
    gfxStateBegin();
    gfxSetStateCallback(uiWindowApplyScissor, &o->x46);
    gfxStateEnd();
    ALPHA(-1.0f);
    x = o->x1e;
    yb = o->x20;
    h = o->v30();
    dy = ((s16)h - textLineHeightScaled(1.0f, -1)) >> 1;
    dy2 = ((s16)h - FONT->v50()) >> 1;
    ZS(o);
    gfxDrawBegin(5);
    y1 = yb + dy;
    gfxSetQuadPos(x, y1);
    gfxSetColourPacked(lbl_804CF9CC);
    gfxTextSetOffsetX(1, 2.0f);
    base = lbl_8036EF28;
    gfxAppendText(messageTextResolve(base + 0x55));
    gfxDrawEnd();
    row(x, y1, base + 0x5e, unitWeightBase, u);
    yy = yb + h;
    row(x, (s16)yy + dy, base + 0x67, unitWeightEffective, u);
    yy += h;
    row(x, (s16)yy + dy, base + 0x6e, unitEffectiveMovement, u);
    yy = (s16)(h + o->x20);
    n = 0;
    for (i = 0; i < 12; i++) {
        w = unitWeaponRankFor(u, i);
        if ((s16)w == 0) continue;
        if (n >= 4) break;
        ry = (s16)(yy + h * (n >> 1));
        rx = (s16)(x + (n & 1) * 0x39);
        e = u->xf0->a[(u8)i];
        FONT->v18(rx + 4, ry + dy2, (u16)buttonKindToGlyphIndex(i));
        ZS(o);
        gfxDrawBegin(5);
        gfxTextSetOffsetX(1, 2.0f);
        {
            int ci = 1;
            if (e <= (s16)w) ci = 0x27;
            gfxSetColourPacked(*textColourGet(ci));
        }
        textDrawAligned(rx + 0x2c, ry + dy, 2, weaponRankTextFromExp(w));
        gfxDrawEnd();
        n++;
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}
