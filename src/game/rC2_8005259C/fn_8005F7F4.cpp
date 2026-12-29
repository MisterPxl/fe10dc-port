#include "game/names.h"
#include "game/rC2_8005259C/base.h"
class ME;
struct MO;
#if TARGET_PC
class Ops { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    int v30(MO* a0, ME* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0, a1); } int v34(MO* a0, ME* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0, a1); } int v38(MO* a0, ME* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0, a1); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } int v40(MO* a0, ME* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40, a0, a1); }
};
#else
class Ops { public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void v24(); virtual void v28(); virtual void v2C();
    virtual int v30(MO*, ME*); virtual int v34(MO*, ME*); virtual int v38(MO*, ME*); virtual void v3C(); virtual int v40(MO*, ME*);
};
#endif
#if TARGET_PC
struct ME { u8 pad[0x34]; FE10_P32(Ops) ops; };
#else
struct ME { u8 pad[0x34]; Ops* ops; };
#endif
struct Own { int a0; };
#if TARGET_PC
class OwnV { public:
    int a0;
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    int v20(MO* a0, ME* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20, a0, a1); } int v24(MO* a0, ME* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24, a0, a1); }
};
#else
class OwnV { public:
    int a0;
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual int v20(MO*, ME*); virtual int v24(MO*, ME*);
};
#endif
struct Pr { u8 pad[0x50]; u8 b50; };
#if TARGET_PC
struct MO { u8 pad[0x18]; FE10_P32(Pr) p18; u8 p1c[0x20]; FE10_P32(OwnV) o3c; u8 at40[0x66]; s8 cur; };
#else
struct MO { u8 pad[0x18]; Pr* p18; u8 p1c[0x20]; OwnV* o3c; u8 at40[0x66]; s8 cur; };
#endif
#if TARGET_PC
class Pad { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } u32 v48() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
};
#else
class Pad { public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual u32 v48();
};
#endif
extern "C" {
extern u32 lbl_804CB700;
extern Pad* lbl_804CB5B8;
extern u8 lbl_8041EB20[];
extern u8 lbl_803CA870[];
ME* nodeTableAt(u8);
int helpWindowIsOpen(void*);
void actionStateSet(void*, int);
}
static inline int inputBlocked(void) {
    u32 f1 = *(volatile u32*)&lbl_804CB700;
    u32 f2 = *(volatile u32*)&lbl_804CB700;
    int b = 0;
    if ((f1 & 0x10) && !(f2 & 0x20)) {
        b = 1;
    }
    return b;
}

extern "C" int menuNodeBHandleInput(void* a, MO* m) {
    ME* e = nodeTableAt(m->at40[m->cur]);
    u32 k;
    if (inputBlocked()) {
        return e->ops->v40(m, e);
    }
    k = lbl_804CB5B8->v48();
    if ((k & 0x400) && !helpWindowIsOpen(lbl_8041EB20)) {
        return e->ops->v30(m, e);
    }
    if (k & 0x800) {
        return m->o3c->v20(m, e);
    }
    if (k & 0x1000) {
        return e->ops->v34(m, e);
    }
    if (k & 0x2000) {
        return m->o3c->v24(m, e);
    }
    if (k & 0x10) {
        return e->ops->v38(m, e);
    }
    if ((k & 0x4000) && !helpWindowIsOpen(lbl_8041EB20)) {
        m->p18->b50 = 1;
        actionStateSet(lbl_803CA870, 0x9a);
        return 5;
    }
    return e->ops->v40(m, e);
}
