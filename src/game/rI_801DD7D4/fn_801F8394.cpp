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
void* unitItemListSelectedSlot(void*);
u8* saveSystemBlockAddress(void);
const char* itemSlotNameText(void*);
const char* itemSlotNameArticle(void*, int);
int fn_80290D04(char*, int, const char*, ...);
void messageArgSetString(int, const char*);
void* askWindowBuildMultiLine(const char*);
void* menuNodeCreate(void*, void*, int);
#if TARGET_PC
struct HW { u8 p[0x64]; FE10_P32(const char) x64; };
#else
struct HW { u8 p[0x64]; const char* x64; };
#endif
HW* uiTaskWindowFindById(void*, int, int);
struct It { u8 p[0x16]; u16 x16; };
#if TARGET_PC
struct IU { FE10_P32(It) x0; };
#else
struct IU { It* x0; };
#endif
#if TARGET_PC
struct OF { u8 p[0x4c]; FE10_P32(void) x4c; };
#else
struct OF { u8 p[0x4c]; void* x4c; };
#endif
void outfitItemUseConfirmOpen(OF* o) {
    char buf[0x80];
    /*P*/
    const char* base;
    const char* hs;
    const char* n;
    u32 ic;
    u32 ic2;
    IU* u;
/*E*/
    u = (IU*)unitItemListSelectedSlot(o->x4c);
    switch (saveSystemBlockAddress()[0x1bc8]) {
    case 1:
        if (u->x0) ic = u->x0->x16; else ic = 0;
        n = itemSlotNameText(u);
        fn_80290D04(buf, 0x80, lbl_8036F03C + 0x17f, itemSlotNameArticle(u, 0), n, (u8)ic + 0x80);
        break;
    default:
        { const char* z; if (u->x0) ic2 = u->x0->x16; else ic2 = 0; }
        fn_80290D04(buf, 0x80, lbl_8036F03C + 0x18a, (u8)ic2 + 0x80, itemSlotNameText(u));
        break;
    }
    messageArgSetString(1, buf);
    base = lbl_8036F03C;
    menuNodeCreate(askWindowBuildMultiLine(base + 0x193), o, 0);
    hs = base + 0x1a8;
    {
    HW* h = uiTaskWindowFindById(o, -0x1000, 0);
    if (h) h->x64 = hs;
    }
}

extern char lbl_8036EEE0[];
int affinityIconIndex(int);
const char* personDisplayName(void*);
#if TARGET_PC
struct C7 { u8 p[0xec]; FE10_P32(void) xec; u8 pf0[0x118 - 0xf0]; u8 x118; };
#else
struct C7 { u8 p[0xec]; void* xec; u8 pf0[0x118 - 0xf0]; u8 x118; };
#endif


}
static inline u8 clsOf(C7* t) { u8 v = t->x118; if ((s8)v == -1) return ((u8*)t->xec)[0xe1]; return v; }
#if TARGET_PC
class WK { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    u8 p4[0x1a]; s16 x1e; u8 p20[0x18]; u32 x38; u8 p3c[0x22]; s16 x5e; };
#else
class WK { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual int v44();
    u8 p4[0x1a]; s16 x1e; u8 p20[0x18]; u32 x38; u8 p3c[0x22]; s16 x5e; };
#endif
#if TARGET_PC   /* list entry draw (uiItemGridDraw v54): the entry comes as a 32-bit Wii address in an int */
extern "C" void unitListWindowRowDraw(WK* o, int x, int y, void* a, int t_, int e) {
    C7* t = (C7*)fe10_p32((u32)t_);
#else
extern "C" void unitListWindowRowDraw(WK* o, int x, int y, void* a, C7* t, int e) {
#endif
    /*P*/
    int v;
    int dy2;
    int dy;
    const char* nm;
    s16 h;
    s16 h2;
    s16 h3;
    s16 h4;
/*E*/
    v = e != 0;
    nm = personDisplayName(t->xec);
    h = o->x5e;
    dy = (h - FONT->v50()) >> 1;
    h2 = o->x5e;
    dy2 = (h2 - textLineHeightScaled(-1, 1.0f)) >> 1;
    FONT->v18(x, y + dy, affinityIconIndex(clsOf(t)));
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->x38 | 3));
    gfxStateEnd();
    textDrawFormattedSimple((s16)(x + FONT->v4C() + 2), (s16)(y + dy2), v, lbl_8036EEE0 + 5, nm);
    ALPHA(1.8f);
    h3 = o->x1e;
    h4 = o->x5e;
    scrollListRowFrameDraw(x, (s16)(y + h4 - 8), (s16)(o->v44() - h3 * 2), 0x10);
    ALPHA(-1.8f);
}

extern "C" {
struct PD { u8 p[0x30]; s16 x30, x32; };
PD* nodeTableAt(int);
void gfxSetRgbScale(int);
void cursorArrowBounceDraw(int, int, int);
void captionLabelDraw(int, int, int, int, int, int, int);
}
#if TARGET_PC
class AV { public: u32 x0; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
  int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); } void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); } void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); } void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); } void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); } int v98() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x98); } };
#else
class AV { public: u32 x0; virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
  virtual int v58(); virtual int v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual int v98(); };
#endif
struct BV { u8 p[0x2d]; u8 x2d, x2e; u8 p2f[9]; s16 x38, x3a; u8 p3c[4]; u8 x40[0x66]; s8 xa6; };
static inline int cx(s16 w, int x, s16 k) { return (w >> 1) + (x - k); }
static inline PD* pdOf(BV* b) { return nodeTableAt(b->x40[b->xa6]); }
static inline BOOL busy(BV* b) { BOOL r = 0; if (b->x2d != 0 || b->x2e != 0) r = 1; return r; }
static inline BOOL idle(BV* b) { BOOL r = 0; if (b->x2d == 0 && b->x2e == 0) r = 1; return r; }
extern "C" void menuNodeDrawCursor(AV* a, BV* b) {
    /*P*/
    int h;
    int w;
    s16 x;
    s16 y;
    BV* bb;
    AV* aa;
    BOOL id;
    /*E*/
#if TARGET_PC   /* the Wii code leaves the caller's r4 in place: the method draws with it */
    fe10_vcall_vt<int>(a, a->fe10_vt, 0x94, b);
#else
    a->v94();
#endif
    x = pdOf(b)->x30;
    y = pdOf(b)->x32;
    w = a->v58();
    h = a->v5C();
    if (b->x3a < 0) {
        b->x38 = x;
        b->x3a = y;
    } else {
        int yy = y + b->x3a + 1;
        int xx = x + b->x38 + 1;
        b->x38 = xx / 2;
        b->x3a = yy / 2;
    }
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    { BOOL bz = busy(b); int c = 0x40; if (!bz) c = 0x80; gfxSetRgbScale(c); }
    gfxStateEnd();
    cursorArrowBounceDraw(b->x38, b->x3a, idle(b));
    ALPHA(2.0f);
    id = idle(b);
    {
    captionLabelDraw(((s16)w >> 1) + (x - (s16)a->v98()), y + ((s16)h >> 1), (s16)w, 0x17, 0x19, 0x4c, id);
    }
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}

