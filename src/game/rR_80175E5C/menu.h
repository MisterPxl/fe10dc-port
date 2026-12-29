/* Copied from rK_800CF8BC/menu.h and types.h. */
#ifndef RR_MENU_H
#define RR_MENU_H
#include "game/rR_80175E5C/types.h"

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
    int v0C(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); }
    int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); }
    int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); }
    int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); }
    int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); }
    int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); }
    int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); }
    int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
    int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
    int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); }
    int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); }
    int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); }
};
#else
class Pad {
public:
    virtual int v08(int);
    virtual int v0C(int);
    virtual int v10();
    virtual int v14();
    virtual int v18();
    virtual int v1C();
    virtual int v20();
    virtual int v24();
    virtual int v28();
    virtual int v2C();
    virtual int v30();
    virtual int v34();
    virtual int v38();
    virtual int v3C();
    virtual int v40();
    virtual int v44();
    virtual int v48();
    virtual int v4C();
    virtual int v50();
    virtual int v54();
    virtual int v58();
    virtual int v5C();
};
#endif


struct MenuProc;
struct ItemProc;

/* One entry of a menu. vptr at +0. Slots named by vtable offset. */
#if TARGET_PC
class MenuItem {
public:
    uint32_t fe10_vt; /* MWCC vptr at +0 (fe10/vcall.h): the items are Wii-layout statics */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); }
    int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    const char* v1C(ItemProc* a0) { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x1C, a0); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); }
    int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); }
    int v28(MenuItem* a0, u8 a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28, a0, a1); }
    void v2C(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, a0, a1); }
    u8 v30(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x30, a0, a1); }
    u8 v34(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x34, a0, a1); }
    u8 v38(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x38, a0, a1); }
    void v3C(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C, a0, a1); }
    u8 v40(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x40, a0, a1); }
    void v44(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44, a0, a1); }
    void v48(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48, a0, a1); }
    const char* v4C(ItemProc* a0) { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x4C, a0); }
};
#else
class MenuItem {
public:
    virtual int v08();
    virtual int v0C();
    virtual int v10();
    virtual int v14();
    virtual int v18();
    virtual const char* v1C(ItemProc*);
    virtual int v20();
    virtual int v24();
    virtual int v28(MenuItem*, u8);
    virtual void v2C(MenuProc*, ItemProc*);
    virtual u8 v30(MenuProc*, ItemProc*);
    virtual u8 v34(MenuProc*, ItemProc*);
    virtual u8 v38(MenuProc*, ItemProc*);
    virtual void v3C(MenuProc*, ItemProc*);
    virtual u8 v40(MenuProc*, ItemProc*);
    virtual void v44(MenuProc*, ItemProc*);
    virtual void v48(MenuProc*, ItemProc*);
    virtual const char* v4C(ItemProc*);
};
#endif

struct MenuDefB {
    int x0;
};

/* A menu definition. vptr at +4. */
#if TARGET_PC
class MenuDef : public MenuDefB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14(MenuProc* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, a0); }
    void v18(MenuProc* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); }
    void v1C(MenuProc* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, a0); }
    u8 v20(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x20, a0, a1); }
    u8 v24(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x24, a0, a1); }
    u8 v28(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x28, a0, a1); }
    u8 v2C(MenuProc* a0, ItemProc* a1) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x2C, a0, a1); }
    void v30(MenuProc* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30, a0); }
    void v34(MenuProc* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0); }
    void v38(MenuProc* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a0); }
    void v3C(MenuProc* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C, a0); }
    u8 v40(MenuProc* a0) { return fe10_vcall_vt<u8>(this, this->fe10_vt, 0x40, a0); }
    MenuItem* v44(int a0) { return fe10_vcall_vt<MenuItem*>(this, this->fe10_vt, 0x44, a0); }   /* menuNodeSlot44EntryAt returns a u32 element: fe10_vcall_vt maps it */
    int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
    int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
    int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); }
    int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); }
    int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); }
    int v60() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60); }
    int v64() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x64); }
    int v68() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x68); }
    int v6C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x6C); }
    f32 v70() { return fe10_vcall_vt<f32>(this, this->fe10_vt, 0x70); }
    const char* v74() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x74); }
    const char* v78() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x78); }
    const char* v7C() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x7C); }
    const char* v80() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x80); }
    const char* v84() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x84); }
    const char* v88() { return fe10_vcall_vt<const char*>(this, this->fe10_vt, 0x88); }
    int v8C(MenuProc* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x8C, a0); }
};
#else
class MenuDef : public MenuDefB {
public:
    virtual void v08();
    virtual int v0C();
    virtual void v10();
    virtual void v14(MenuProc*);
    virtual void v18(MenuProc*);
    virtual void v1C(MenuProc*);
    virtual u8 v20(MenuProc*, ItemProc*);
    virtual u8 v24(MenuProc*, ItemProc*);
    virtual u8 v28(MenuProc*, ItemProc*);
    virtual u8 v2C(MenuProc*, ItemProc*);
    virtual void v30(MenuProc*);
    virtual void v34(MenuProc*);
    virtual void v38(MenuProc*);
    virtual void v3C(MenuProc*);
    virtual u8 v40(MenuProc*);
    virtual MenuItem* v44(int);
    virtual int v48();
    virtual int v4C();
    virtual int v50();
    virtual int v54();
    virtual int v58();
    virtual int v5C();
    virtual int v60();
    virtual int v64();
    virtual int v68();
    virtual int v6C();
    virtual f32 v70();
    virtual const char* v74();
    virtual const char* v78();
    virtual const char* v7C();
    virtual const char* v80();
    virtual const char* v84();
    virtual const char* v88();
    virtual int v8C(MenuProc*);
};
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct ItemProc {
    u8 proc[0x30];
    s16 x;       /* 0x30 */
    s16 y;       FE10_P32(MenuItem) item; /* 0x34 */
    s8 sel;      /* 0x38 */
    u8 state;    /* 0x39 */
    u8 idx;      /* 0x3A */
    u8 vis;      /* 0x3B */
    int o3C;     /* 0x3C */
};
#else
struct ItemProc {
    u8 proc[0x30];
    s16 x;       /* 0x30 */
    s16 y;       /* 0x32 */
    MenuItem* item; /* 0x34 */
    s8 sel;      /* 0x38 */
    u8 state;    /* 0x39 */
    u8 idx;      /* 0x3A */
    u8 vis;      /* 0x3B */
    int o3C;     /* 0x3C */
};
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct MenuProc {
    u8 proc0[0x18];
    FE10_P32(MenuProc) parent; /* 0x18 */
    u8 pad1C[0xC];
    s16 sleep;   /* 0x28 */
    u8 mark;     /* 0x2A */
    u8 layer;    /* 0x2B */
    u8 flags;    /* 0x2C */
    u8 lockCnt;  /* 0x2D */
    u8 pause;    /* 0x2E */
    u8 pad2F;
    s16 x;       /* 0x30 */
    s16 y;       /* 0x32 */
    s16 w;       /* 0x34 */
    s16 h;       /* 0x36 */
    s16 a38;     /* 0x38 */
    s16 curY;    FE10_P32(MenuDef) def; /* 0x3C */
    u8 items[0x64]; /* 0x40 */
    s8 n;        /* 0xA4 */
    u8 state;    /* 0xA5 */
    s8 cur;      /* 0xA6 */
    s8 prev;     /* 0xA7 */
    u8 vis;      /* 0xA8 */
};
#else
struct MenuProc {
    u8 proc0[0x18];
    MenuProc* parent; /* 0x18 */
    u8 pad1C[0xC];
    s16 sleep;   /* 0x28 */
    u8 mark;     /* 0x2A */
    u8 layer;    /* 0x2B */
    u8 flags;    /* 0x2C */
    u8 lockCnt;  /* 0x2D */
    u8 pause;    /* 0x2E */
    u8 pad2F;
    s16 x;       /* 0x30 */
    s16 y;       /* 0x32 */
    s16 w;       /* 0x34 */
    s16 h;       /* 0x36 */
    s16 a38;     /* 0x38 */
    s16 curY;    /* 0x3A */
    MenuDef* def; /* 0x3C */
    u8 items[0x64]; /* 0x40 */
    s8 n;        /* 0xA4 */
    u8 state;    /* 0xA5 */
    s8 cur;      /* 0xA6 */
    s8 prev;     /* 0xA7 */
    u8 vis;      /* 0xA8 */
};
#endif

#endif
