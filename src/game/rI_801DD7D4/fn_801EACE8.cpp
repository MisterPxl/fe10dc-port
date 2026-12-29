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
extern char lbl_8036EF28[];
int textWidthEscaped(f32, const char*, int);
void unitParamNumberDraw(int, int, int, int);
void unitParamGaugeDraw(int, int, int, int, int, int, u32);
}
struct WE { u8 p[0x38]; u32 x38; u8 p3c[8]; u8 x44; };
#define TX3(x, y, c, b, s, ...) textDrawFormattedSized(x, y, c, b, 0, 1.0f, 0.0f, s, ##__VA_ARGS__)
#if TARGET_PC   /* called through v38 with int stack arguments: Apple arm64 packs s16 stack arguments to 2 bytes,
                   so s16 parameters here read the halves of the caller's ints (p1 came out 0) */
extern "C" void unitParamRowDraw(WE* o, int a, int x, int y, int w, int h, const char* name, int v, int p0_, int p1_, int p2_) {
    s16 p0 = (s16)p0_, p1 = (s16)p1_, p2 = (s16)p2_;
#else
extern "C" void unitParamRowDraw(WE* o, int a, int x, int y, int w, int h, const char* name, int v, s16 p0, s16 p1, s16 p2) {
#endif
    /*P*/
    int dy;
    int yy;
    s16 z1;
    s16 z2;
    s16 z3;
    int ty;
    int xr;
    int xr2;
    const char* base;
    s16 sh;
/*E*/
    dy = (h - textLineHeightScaled(-1, 1.0f)) >> 1;
    gfxStateBegin();
    gfxStateLoadTexture(0, (u16)(o->x38 | 3));
    gfxStateEnd();
    yy = y + dy;
    textDrawFormattedSized(x, (s16)yy, 0x1d, 1, 0, 1.0f, 0.0f, messageTextResolve(name));
    if (v < p0) {
        f32 s = 0.7f;
        sh = textLineHeightScaled(-1, s);
        {
        int d;
        s16 sw;
        int col;
        sw = textWidthEscaped(s, lbl_8036EF28 + 0x18, -1);
        d = (h - sh) >> 1;
        col = 1;
        if (v >= p2) col = 0x27;
        xr = x + w;
        base = lbl_8036EF28;
        ty = y + d;
        textDrawFormattedSized((s16)(xr - 0x3e - sw), (s16)ty, col, 1, 0, s, 0.0f, base + 5, v);
        textDrawFormattedSized((s16)(xr - 0x3a), (s16)ty, 1, 0, 0, s, 0.0f, base + 0x1b);
        }
    }
    gfxDrawBegin(5);
    {
        int ci = 1;
        if (p0 >= p2) ci = 0x27;
        gfxSetColourPacked(*textColourGet(ci));
    }
    gfxTextSetOffsetX(1, 2.0f);
    xr2 = x + w;
    textDrawNumberAligned(xr2 - 0x10, yy, 0, 0, p0);
    gfxDrawEnd();
    ALPHA(-1.0f);
    {
        s16 d = p1 - p0;
        if (d != 0 && o->x44 != 1) {
            unitParamNumberDraw((s16)(xr2 - 0xe), (s16)yy, d, 0x10);
        }
    }
    ALPHA(1.5f);
    unitParamGaugeDraw(x, (s16)(y + h - 0xc - dy), w, p0, p2, 0x32, o->x38);
    ALPHA(-0.5f);
}
