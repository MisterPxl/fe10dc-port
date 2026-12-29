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
void gfxSetRgbScale(int);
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
extern u8 lbl_8041EB20[0x100];
struct IC;
#if TARGET_PC
struct PD { u8 p[0x30]; s16 x30, x32; FE10_P32(IC) x34; };
#else
struct PD { u8 p[0x30]; s16 x30, x32; IC* x34; };
#endif
PD* nodeTableAt(int);
int helpWindowIsOpen(void*);
void helpWindowShowText(void*, void*, f32, f32);
void helpWindowShowItem(void*, void*, f32, f32);
void soundSfxStart(const char*, f32);
}
struct BV;
#if TARGET_PC
struct IC { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void* v10() { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44(BV* a0, PD* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44, a0, a1); } void v48(BV* a0, PD* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48, a0, a1); } void* v4C(PD* a0) { return fe10_vcall_vt<void*>(this, this->fe10_vt, 0x4C, a0); } };
#else
struct IC { virtual void v08(); virtual void v0C(); virtual void* v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(BV*, PD*); virtual void v48(BV*, PD*); virtual void* v4C(PD*); };
#endif
struct BV { u8 p[0x30]; s16 x30, x32; u8 p34[0xc]; u8 x40[0x64]; s8 xa4; u8 pa5; s8 xa6, xa7; };
#if TARGET_PC
class IN { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } u32 v3C() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } };
#else
class IN { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual u32 v3C(); virtual void v40(); virtual void v44(); virtual u32 v48(); };
#endif
extern "C" IN* lbl_804CB5B8;
static inline BOOL blk(void) {
    u32 f1 = *(volatile u32*)&lbl_804CB700;
    u32 f2 = *(volatile u32*)&lbl_804CB700;
    BOOL b = FALSE;
    if ((f1 & 0x10) && !(f2 & 0x20)) b = TRUE;
    return b;
}
#if TARGET_PC
class OV { public: u32 x0; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v8() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int vC() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } int v60() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60); } int v64() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x64); } int v68() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x68); } int v6C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x6C); } int v70() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x70); } int v74() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x74); } int v78() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x78); } int v7C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x7C); } int v80() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x80); } int v84() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x84); } const char* v88() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x88); } int v8C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x8C); } int v90() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x90); } int v94() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x94); } int v98() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x98); } int v9C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x9C); } int vA0(BV* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0xA0, a0); } int vA4() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0xA4); } };
#else
class OV { public: u32 x0; virtual int v8(); virtual int vC(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(); virtual int v64(); virtual int v68(); virtual int v6C(); virtual int v70(); virtual int v74(); virtual int v78(); virtual int v7C(); virtual int v80(); virtual int v84(); virtual const char* v88(); virtual int v8C(); virtual int v90(); virtual int v94(); virtual int v98(); virtual int v9C(); virtual int vA0(BV*); virtual int vA4(); };
#endif
static inline int flg(u32 k, u32 m) { return k & m; }
extern "C" void menuGridCursorInput(OV* o, BV* b) {
    /*P*/
    u32 pr;
    int rows;
    int n;
    int cols;
    s16 col;
    s16 row;
    u32 tr;
/*E*/
    f32 x;
    f32 y;
    n = b->xa4;
    rows = o->vA0(b);
    cols = o->vA4();
    row = b->xa6 / (s16)cols;
    col = b->xa6 % (s16)cols;
    if (blk()) return;
    pr = lbl_804CB5B8->v3C();
    tr = lbl_804CB5B8->v48();
    b->xa7 = b->xa6;
    if ((s16)cols > 1) {
        int lim = (s16)(n - row * cols);
        if (lim > (s16)cols) lim = cols;
        if (flg(pr, 0x100001)) {
            if (col > 0) b->xa6 -= 1;
            else if (pr == tr) b->xa6 += lim - 1;
        } else if (flg(pr, 0x200002)) {
            int m = (s16)lim - 1;
            if (col < m) b->xa6 += 1;
            else if (pr == tr) b->xa6 -= m;
        }
    }
    if (flg(pr, 0x800008)) {
        if (row == 0) {
            if (pr == tr) {
                int k = (rows - 1) * cols;
                int mx = n - 1;
                b->xa6 += k;
                if (b->xa6 > mx) b->xa6 = mx;
            }
        } else {
            b->xa6 -= cols;
        }
    } else if (flg(pr, 0x400004)) {
        int m = (s16)rows - 1;
        if (row == m) {
            if (pr == tr) b->xa6 -= m * cols;
        } else {
            int mx = n - 1;
            b->xa6 += cols;
            if (b->xa6 > mx) b->xa6 = mx;
        }
    }
    if (b->xa6 != b->xa7) {
        PD* p = nodeTableAt(b->x40[b->xa7]);
        p->x34->v48(b, p);
        p = nodeTableAt(b->x40[b->xa6]);
        p->x34->v44(b, p);
        if (helpWindowIsOpen(lbl_8041EB20)) {
            { PD* q = nodeTableAt(b->x40[b->xa6]); x = b->x30 + q->x30; }
            { PD* q = nodeTableAt(b->x40[b->xa6]); y = b->x32 + q->x32; }
            {
            void* s = nodeTableAt(b->x40[b->xa6])->x34->v10();
            if (s) {
                helpWindowShowText(lbl_8041EB20, s, x, y);
            } else {
                PD* q = nodeTableAt(b->x40[b->xa6]);
                helpWindowShowItem(lbl_8041EB20, q->x34->v4C(q), x, y);
            }
            }
        }
        if (o->v88()) soundSfxStart(o->v88(), 0.0f);
    }
}
