#include "game/names.h"
/* menuItemWidgetDraw: draws one menu entry: optional icon, then its label centred in the menu width. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
int textLineHeightScaled(f32, int);
int textWidthEscaped(f32, const char*, int);
void gfxDrawBegin(int);
void gfxSetQuadPos(f32, f32);
void gfxAppendText(const char*);
void gfxDrawEnd(void);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxSetRgbScale(int);
}
struct Ent;
#if TARGET_PC
class EntI { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } const char* v18(Ent* a0) { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } };
#else
class EntI { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual const char* v18(Ent*); virtual int v1C(); virtual int v20(); };
#endif
#if TARGET_PC
struct Ent { u8 p[0x30]; s16 x30, x32; FE10_P32(EntI) x34; };
#else
struct Ent { u8 p[0x30]; s16 x30, x32; EntI* x34; };
#endif
#if TARGET_PC
struct Met { int a0; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } };
#else
struct Met { int a0; virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(); virtual int v5C(); };
#endif
#if TARGET_PC
struct Menu { u8 p[0x3c]; FE10_P32(Met) x3c; };
#else
struct Menu { u8 p[0x3c]; Met* x3c; };
#endif
#if TARGET_PC
struct Icons { u8 p[0x44]; uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } void v18(int a0, int a1, int a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0, a1, a2); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } };
#else
struct Icons { u8 p[0x44]; virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual void v18(int, int, int); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); };
#endif
extern "C" Icons lbl_803E7290;
static inline Icons* icons() { return &lbl_803E7290; }
#if TARGET_PC
class Dr { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54(Menu* a0, Ent* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54, a0, a1); } };
#else
class Dr { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(Menu*, Ent*); };
#endif
extern "C" void menuItemWidgetDraw(Dr* o, Menu* a, Ent* b) {
    int iw;
    int dy;
    int iy;
    s16 h;
    s16 tw;
    f32 x, y;
#if TARGET_PC   /* the Wii code leaves the caller's r4 in place: the method draws with it */
    fe10_vcall_vt<int>(o, o->fe10_vt, 0x50, a);
#else
    o->v50();
#endif
    if (b->x34->v20()) iw = icons()->v4C(); else iw = 0;
    h = a->x3c->v5C();
    dy = (h - textLineHeightScaled(1.0f, -1)) >> 1;
    h = a->x3c->v5C();
    iy = (h - icons()->v4C()) >> 1;
    tw = textWidthEscaped(1.0f, b->x34->v18(b), -1);
    x = b->x30 + (((s16)a->x3c->v58() - (tw + iw)) >> 1);
    y = b->x32;
    gfxDrawBegin(5);
    gfxSetQuadPos(x + iw, y + dy);
    o->v54(a, b);
    gfxAppendText(b->x34->v18(b));
    gfxDrawEnd();
    if (b->x34->v20()) {
        icons()->v18((int)x, (int)(y + iy), b->x34->v20());
    }
    gfxStateBegin();
    gfxSetRgbScale(0x80);
    gfxStateEnd();
}
