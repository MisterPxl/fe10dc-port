#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
extern "C" {
#if TARGET_PC   /* a trivial copy: the callee takes the colour in the register */
struct C4 { u8 r, g, b, a; };
#else
struct C4 { u8 r, g, b, a; C4(const C4& o) { r = o.r; g = o.g; b = o.b; a = o.a; } };
#endif
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void (*)(void*, void*), void*);
#endif
void gfxClearStateCallback(void);
int textLineHeightScaled(f32, int);
const char* messageTextResolve(const char*);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxSetColourPacked(C4);
void gfxAppendText(const char*);
int unitSkillCapacityMax(void*);
int skillTableCapacityUsed(void*);
void fn_80290D04(char*, int, const char*, ...);
void uiNodeMapPoint(void*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
extern char lbl_80371B80[];
struct XY { s16 x, y; };
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } C4* v34() { return fe10_vcall_vt<C4*>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; u8 p40[8]; XY a48; XY a4c; FE10_P32(u8) a50;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual C4* v34(); virtual int v38(); virtual int v3C();
    virtual int v40(); virtual int v44();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* parent; u8 p40[8]; XY a48; XY a4c; u8* a50;
};
#endif
static inline void col(C4 c) { gfxSetColourPacked(c); }
static inline void col2(const C4& c) { gfxSetColourPacked(c); }
static inline void setR(MV* o, s16 a, s16 b, s16 c, s16 d) { o->a48.x = a; o->a48.y = b; o->a4c.x = c; o->a4c.y = d; }
void eduSkillLabelWindowDrawText(MV* o, void* a) {
    char buf[0x80];
/*P*/
    int n;
    int x;
    int yy;
    int m;
    int y;
    int h;
/*E*/
    m = unitSkillCapacityMax(o->a50);
    n = skillTableCapacityUsed(o->a50 + 0x12c);
    fn_80290D04(buf, 0x80, lbl_80371B80 + 0x109, 0x1d, messageTextResolve(lbl_80371B80 + 0x129), n, 0xc, m);
    o->v18(a);
    x = o->tx;
    y = o->ty;
    h = (s16)o->v44();
    yy = (y + (h - textLineHeightScaled(1.0f, -1))) >> 1;
    setR(o, 0, 0, o->ix1 - o->ix0, o->iy1 - o->iy0);
    uiNodeMapPoint(o, &o->a48, &o->a48);
    uiNodeMapPoint(o, &o->a4c, &o->a4c);
    gfxStateBegin();
    gfxSetStateCallback(uiWindowApplyScissor, &o->a48);
    gfxDepthAdd(-1.0f);
    gfxStateLoadTexture(0, (u16)(o->flags | 3));
    gfxStateEnd();
    gfxDrawBegin(5);
    gfxSetQuadPos(x, yy);
    gfxSetColourPacked(*o->v34());
    gfxAppendText(buf);
    gfxDrawEnd();
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
}
}
