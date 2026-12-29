#include "game/names.h"
#ifndef RP_SLOT_H
#define RP_SLOT_H
#include "game/rP_80105B04/rp.h"
/* Item data block pointed to by a slot. +0x38 holds a u64 of item flags. */
struct ItemD {
    u8 pad0[0x16];
    u16 icon;  /* 0x16 */
    u8 pad18[3];
    u8 maxUses; /* 0x1B */
    u8 pad1C[0x38 - 0x1C];
#if TARGET_PC   /* Wii-order words (fe10/endian.h fe10_wii_u64) */
    fe10_wii_u64 flags; /* 0x38 */
#else
    u64 flags; /* 0x38 */
#endif
};
/* Inventory slot: the same layout as Inv (0x28 bytes) at Unit +0x1BC. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct Slot {
    FE10_P32(ItemD) item; /* 0 */
    u8 uses;
    u8 f01 : 1;
    u8 f02 : 1;
    u8 f04 : 1;
    u8 f08 : 1;
    u8 f10 : 1;
    u8 f20 : 1;  /* 5 */
    u8 f40 : 1;     /* 4 */
    u8 f80 : 1;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Slot {
    ItemD* item; /* 0 */
    u8 uses;     /* 4 */
    u8 f80 : 1;  /* 5 */
    u8 f40 : 1;
    u8 f20 : 1;
    u8 f10 : 1;
    u8 f08 : 1;
    u8 f04 : 1;
    u8 f02 : 1;
    u8 f01 : 1;
};
#endif
struct IconBase { u8 d[0x44]; };
/* The icon font object (lbl_803E7290): data base, vptr at +0x44. */
#if TARGET_PC
class IconFont : public IconBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v4(int x, int y, int id) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, x, y, id); }
    void v5(int x, int y, int id, int a, int b, int c) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, x, y, id, a, b, c); }
};
#else
class IconFont : public IconBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(int x, int y, int id);
    virtual void v5(int x, int y, int id, int a, int b, int c);
};
#endif
extern "C" {
extern u8 lbl_803E7290[];
extern u8 lbl_803E72D8[];
#if TARGET_PC   /* Wii-order words (fe10/endian.h fe10_wii_u64) */
fe10_wii_u64* itemSlotAttrsPtr(Slot* s);
#else
u64* itemSlotAttrsPtr(Slot* s);
#endif
char* itemSlotNameText(Slot* s);
u32 itemSlotTotalPrice(Slot* s);
}
#define ICONS ((IconFont*)lbl_803E7290)
#define ICONS2 ((IconFont*)lbl_803E72D8)
#endif
