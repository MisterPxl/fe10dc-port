#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, u32);
#else
void gfxStateLoadTexture(int, u32);
#endif
int textLineHeightScaled(f32, int);
int textCharWidthScaled(f32, const char*, int);
void unitInfoCardFrameDraw(int, int, u32);
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
void gfxSetColourPacked(C4);
void gfxTextSetOffsetX(int, f32);
void gfxAppendText(const char*);
C4* textColourGet(int);
extern u8 lbl_803E7290[];
struct D44 { u8 p[0x44]; };
#if TARGET_PC
struct FontV : D44 { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18(int a0, int a1, void* a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } int v4c() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } };
#else
struct FontV : D44 { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(int, int, void*); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual int v4c(); virtual int v50(); };
#endif
#define FONT ((FontV*)lbl_803E7290)
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14, a0); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; char a40[0x34]; s16 a74; u8 p76[6]; FE10_P32(void) a7c;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(void*); virtual int v18(void*);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* parent; char a40[0x34]; s16 a74; u8 p76[6]; void* a7c;
};
#endif
static inline s16 gx(MV* o) { return o->tx; }
static inline s16 gy(MV* o) { return o->ty; }
void nameEntryTextRowDraw(MV* o, int a) {
/*P*/
    s16 x;
    s16 y;
    s16 t1;
    s16 t2;
    int yy;
    char* s;
    u32 i;
    int d;
/*E*/
    o->v14((void*)a);
    unitInfoCardFrameDraw(0, 0, o->flags);
    o->v18((void*)a);
    gfxStateBegin();
    gfxDepthAdd(-0.1f);
    gfxStateEnd();
    x = gx(o);
    y = gy(o);
    { s16 z = FONT->v4c(); a = z; }
    t1 = (0x1a - FONT->v50()) >> 1;
    t2 = (0x1a - textLineHeightScaled(1.0f, -1)) >> 1;
    if (o->a7c != NULL) FONT->v18(x - a, y + t1, o->a7c);
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    yy = y + t2;
    s = o->a40;
    i = 0;
    while (*(int*)s != 0) {
        d = (0xe - textCharWidthScaled(1.0f, s, -1)) >> 1;
        gfxDrawBegin(5);
        gfxSetQuadPos((s16)x + d, yy);
        gfxSetColourPacked(*textColourGet(i == o->a74 ? 6 : 1));
        gfxTextSetOffsetX(1, 2.0f);
        gfxAppendText(s);
        gfxDrawEnd();
        s += 4;
        x += 0xe;
        i++;
    }
}
}
