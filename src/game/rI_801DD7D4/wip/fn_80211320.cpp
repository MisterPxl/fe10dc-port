#include "game/names.h"
/* wip near misses for fn_80211320.cpp (whole file kept so declarations stay together):
   iconButtons3CallbackSet: 5 of 7 words differ
   iconButtons6CallbackSet: 5 of 7 words differ
*/
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

void fn_80079210(void*);
void* convoyListForCurrentArmy(void);
int itemListOccupiedCount(void* m);
void messageArgSetInt(int, int);
void uiLabelWindowDrawTextDirect(void*, void*);
void panelBorderDrawDepthAdd(int, int, int, int, int, int);
void supportUnitRowFrameDraw(int, int, int, int, int);

void convoyFreeSlotsLabelDraw(void* o, void* a) {
    int* p = (int*)convoyListForCurrentArmy();
    messageArgSetInt(0, *p - itemListOccupiedCount(p));
    uiLabelWindowDrawTextDirect(o, a);
}

typedef struct Tri { int a, b, c; } Tri;

void iconButtons3CallbackSet(u8* o, Tri* t) {
    int a = t->a;
    int b = t->b;
    int c = t->c;
    Tri* d = (Tri*)(o + 0x44);
    d->a = a;
    d->b = b;
    d->c = c;
}

void iconButtons6CallbackSet(u8* o, Tri* t) {
    int a = t->a;
    int b = t->b;
    int c = t->c;
    Tri* d = (Tri*)(o + 0x44);
    d->a = a;
    d->b = b;
    d->c = c;
}

#define FREE_FN(name) \
void* name(void* p, int del) { \
    if (p != NULL && del > 0) { \
        fn_80079210(p); \
    } \
    return p; \
}

FREE_FN(iconButtons3AltDtor)
FREE_FN(iconButtons6AltDtor)
FREE_FN(iconButtons3Dtor)
FREE_FN(iconButtons6Dtor)

void iconButtons3DrawCursor(VO0* o) { o->v18(); }
void iconButtons3Update(VO0* o) { o->v24(); }
void iconButtons6DrawCursor(VO0* o) { o->v18(); }
void iconButtons6Update(VO0* o) { o->v24(); }

FREE_FN(uiImageLabelWindowDtor)

#if TARGET_PC
typedef struct Grid {
    u8 pad[0xa];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x40 - 0x22];
    FE10_P32(u8) x40;
    u8 pad44[0x52 - 0x44];
    s16 x52, x54, x56;
} Grid;
#else
typedef struct Grid {
    u8 pad[0xa];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x40 - 0x22];
    u8* x40;
    u8 pad44[0x52 - 0x44];
    s16 x52, x54, x56;
} Grid;
#endif

#if TARGET_PC
class GridV {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0); }
    void v38(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a0); }
};
#else
class GridV {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34(int);
    virtual void v38(int);
};
#endif

void supportRowFrameDrawFrame(Grid* o) {
    ((GridV*)o)->v14();
#if TARGET_PC
    panelBorderDrawDepthAdd(0, 0, (s16)(o->xe - o->xa), (s16)(o->x10 - o->xc), (((u8*)fe10_p32(*(u32*)(o->x40 + 0xf4))))[8], 0x10);
#else
    panelBorderDrawDepthAdd(0, 0, (s16)(o->xe - o->xa), (s16)(o->x10 - o->xc), (*(u8**)(o->x40 + 0xf4))[8], 0x10);
#endif
}

void supportRowFrameDraw(GridV* o, int a) {
    o->v34(a);
    o->v38(a);
}

void supportUnitRowDrawFrame(Grid* o) {
    ((GridV*)o)->v14();
    supportUnitRowFrameDraw(0, 0, (s16)(o->xe - o->xa), (s16)(o->x10 - o->xc), 0x10);
}

}
