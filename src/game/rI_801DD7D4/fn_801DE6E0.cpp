#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#pragma use_lmw_stmw on
struct Ls { u8 p[0x40]; u8 ids[0x64]; s8 n; };
struct Sp { u8 p[0x30]; s16 x, y; };
extern "C" Sp* nodeTableAt(u8);
struct BD { int x0; };
#if TARGET_PC
class G : public BD { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vC() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } int bx() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int by() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } int cw() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int ch() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); } void v68() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v6C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v70() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v74() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v78() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v7C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void v80() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v84() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); } void v88() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); } void v8C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C); } void v90() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90); } void v94() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x94); } int ox() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x98); } int oy() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x9C); } int rows(struct Ls* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0xA0, a0); } int cols() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0xA4); }  };
#else
class G : public BD { public: virtual void v8(); virtual void vC(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual int bx(); virtual int by(); virtual void v50(); virtual void v54(); virtual int cw(); virtual int ch(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual int ox(); virtual int oy(); virtual int rows(struct Ls*); virtual int cols();  };
#endif
extern "C" void rowLayoutIconGrid(G* g, Ls* a) {
/*P*/
    s16 x0;
    s16 y0;
    int r;
    int k;
    int c;
    int cw;
    int ch;
    int nr;
    int nc;
/*E*/
    cw = g->cw();
    ch = g->ch();
    x0 = g->bx() + g->ox();
    y0 = g->by() + g->oy();
    nr = g->rows(a);
    nc = g->cols();
    r = 0;
    k = 0;
    for (; r < (s16)nr && k < a->n; r++) {
        for (c = 0; c < (s16)nc && k < a->n; c++, k++) {
            Sp* s = nodeTableAt(a->ids[k]);
            s->x = x0 + c * (s16)cw;
            s->y = y0 + r * (s16)ch;
        }
    }
}
