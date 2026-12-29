#include "game/names.h"
/* WIP (round 18): class `other`, 144 of 145 instructions: same colour-copy puzzle as uiLabelWindowDrawText
   (the original hoists `addi r25,r31,8` out of the line loop and passes it with `mr r3,r25`). */
/* uiLabelWindowDrawTextDirect: draw of a multi-line text label: the string is copied to the stack and split at
   newlines with strtok, one line per row height. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
struct C4 { u8 r, g, b, a; };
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
void gfxDrawBegin(int);
void gfxDrawEnd(void);
void gfxSetQuadPos(f32, f32);
#if TARGET_PC
FE10_PROTO void gfxSetColourPacked(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80080508(a0) gfxSetColourPacked(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
void gfxSetColourPacked(C4*);
#endif
void gfxAppendText(const char*);
void uiNodeMapPoint(void*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
u32 strlen(const char*);
char* strcpy(char*, const char*);
char* fn_8029135C(char*, const char*);
extern char lbl_8036ED78[];
}
struct XY { s16 x, y; };
#if TARGET_PC
class MV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } C4* v34() { return fe10_vcall_vt<C4*>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    const char* v40() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; u8 p40[8]; XY a48; XY a4c;
};
#else
class MV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual C4* v34(); virtual int v38(); virtual int v3C();
    virtual const char* v40(); virtual int v44();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2]; f32 sx, sy, sz; u32 flags; void* parent; u8 p40[8]; XY a48; XY a4c;
};
#endif
static inline void setR(MV* o, s16 a, s16 b, s16 c, s16 d) { o->a48.x = a; o->a48.y = b; o->a4c.x = c; o->a4c.y = d; }
static inline C4* cp(C4* d, const C4* s) { d->r = s->r; d->g = s->g; d->b = s->b; d->a = s->a; return d; }
extern "C" void uiLabelWindowDrawTextDirect(MV* o, void* a) {
    s16 x;
    int y;
    s16 h;
    const char* s;
    o->v18(a);
    x = o->tx;
    y = o->ty;
    h = o->v44();
    y = (s16)(y + ((h - textLineHeightScaled(1.0f, -1)) >> 1));
    s = o->v40();
    if (s != NULL) {
        C4 k;
        char* tok;
        char* buf = (char*)__alloca(strlen(s) + 1);
        strcpy(buf, s);
        setR(o, 0, 0, o->ix1 - o->ix0, o->iy1 - o->iy0);
        uiNodeMapPoint(o, &o->a48, &o->a48);
        uiNodeMapPoint(o, &o->a4c, &o->a4c);
        gfxStateBegin();
        gfxSetStateCallback(uiWindowApplyScissor, &o->a48);
        gfxDepthAdd(-1.0f);
        gfxStateLoadTexture(0, (u16)(o->flags | 3));
        gfxStateEnd();
        for (tok = fn_8029135C(buf, lbl_8036ED78 + 1); tok != NULL; tok = fn_8029135C(NULL, lbl_8036ED78 + 1)) {
            gfxDrawBegin(5);
            gfxSetQuadPos(x, (s16)y);
            gfxSetColourPacked(cp(&k, o->v34()));
            gfxAppendText(tok);
            gfxDrawEnd();
            y += o->v44();
        }
        gfxStateBegin();
        gfxClearStateCallback();
        gfxStateEnd();
    }
}
