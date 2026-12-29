#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
int fn_8028DB44(int);
int timeCycleMs(int, int);
double fn_80295940(double);
void panelBorderCornersDraw(s16, s16, s16, s16, u32, const C4&);
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Ctx { u8 p[0x34]; int a34; struct Ctx_a38_t { u8 p[8]; FE10_P32(void) a8; }; FE10_P32(Ctx_a38_t) a38; };
#else
struct Ctx { u8 p[0x34]; int a34; struct { u8 p[8]; void* a8; }* a38; };
#endif
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14, a0); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(void) a3c; u8 p40[0x34]; s16 a74, a76, a78;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(void*); virtual int v18(void*);
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* a3c; u8 p40[0x34]; s16 a74, a76, a78;
};
#endif
void nameEntryTextWindowDrawCursor(MV* o, Ctx* c) {
/*P*/
    s16 cur;
    s16 v78;
    s16 x;
    s16 y;
    s16 t;
    s16 x2;
    s16 y2;
    void* cu;
    void* me;
    f32 f;
/*E*/
    o->v18(c);
    gfxStateBegin();
    gfxDepthAdd(-0.2f);
    gfxStateEnd();
    t = o->a74 * 0xe;
    cur = o->a76;
    if (cur == -0x8000 || (v78 = o->a78) == -0x8000 || (fn_8028DB44(cur - t) <= 1 && fn_8028DB44(v78) <= 1)) {
        o->a76 = t;
        o->a78 = 0;
    } else {
        o->a76 = (cur + t) >> 1;
        o->a78 = o->a78 >> 1;
    }
    x = o->a76;
    y = o->a78;
    gfxStateBegin();
    gfxDepthAdd(0.1f);
    gfxStateEnd();
    me = o->a3c;
    if (c->a34 != 0) cu = c->a38->a8;
    else cu = NULL;
    f = timeCycleMs(0, 0x1f4) / 500.0f;
    if (cu == me) f = 0.5f * (f32)fn_80295940(6.2831855f * f) + 0.5f;
    else f = 1.0f;
    {
        C4 k;
        k.r = 0x9c;
        k.g = 0x80;
        k.b = 0x12;
        k.a = 255.9f * f;
        x2 = x + o->tx;
        y2 = (s16)(y + o->ty) + 0x19;
        panelBorderCornersDraw(x2, y2 - 1, x2 + 0xe, y2 - 1, o->flags, k);
        panelBorderCornersDraw(x2, y2, x2 + 0xe, y2, o->flags, k);
    }
}
}
