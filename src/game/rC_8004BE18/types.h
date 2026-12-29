#include "game/names.h"
#ifndef RC_8004BE18_TYPES_H
#define RC_8004BE18_TYPES_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

/* Item data (static item definition). Only fields seen so far. */
typedef struct ItemData {
    u32 flags0;     /* 0x00 */
    u32 flags4;     /* 0x04 */
    u8 pad8[0x12 - 0x8];
    u8 type;        /* 0x12 */
    u8 pad13[0x1c - 0x13];
    u8 id1c;        /* 0x1C */
} ItemData;

/* Item instance in a unit's inventory (size 0x28). */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct ItemSlot {
    FE10_P32(ItemData) data; /* 0x00 */
    u8 uses;
    u8 f0 : 1;      /* 0x04 */
    u8 f1 : 1;
    u8 f2 : 1;      /* 0x10 */
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;      /* 0x05 bit 0x80 */
    u8 f6 : 1;        /* 0x04 */
    u8 f7 : 1;      /* 0x01 */
    u8 pad6[0x28 - 0x6];
} ItemSlot;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct ItemSlot {
    ItemData* data; /* 0x00 */
    u8 uses;        /* 0x04 */
    u8 f7 : 1;      /* 0x05 bit 0x80 */
    u8 f6 : 1;
    u8 f5 : 1;
    u8 f4 : 1;      /* 0x10 */
    u8 f3 : 1;
    u8 f2 : 1;      /* 0x04 */
    u8 f1 : 1;
    u8 f0 : 1;      /* 0x01 */
    u8 pad6[0x28 - 0x6];
} ItemSlot;
#endif

typedef struct UnitSub {
    u8 pad0[8];
    u8 b8;          /* 0x08 */
} UnitSub;

/* Unit; inventory of 7 slots at 0x1BC. */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Unit {
    u8 pad0[0xf4];
    FE10_P32(struct UnitSub) f4; FE10_P32(void) f8;       /* 0xF8 */
    u8 padfc[0x102 - 0xfc];
    s8 x102;        /* 0x102 */
    s8 y103;        /* 0x103 */
    u8 pad104[0x10c - 0x104];
    u32 flags10c;   /* 0x10C */
    u8 pad110[0x12c - 0x110];
    u8 x12c[0x1bc - 0x12c]; /* 0x12C */
    ItemSlot items[7]; /* 0x1BC */
} Unit;
#else
typedef struct Unit {
    u8 pad0[0xf4];
    struct UnitSub* f4; /* 0xF4 */
    void* f8;       /* 0xF8 */
    u8 padfc[0x102 - 0xfc];
    s8 x102;        /* 0x102 */
    s8 y103;        /* 0x103 */
    u8 pad104[0x10c - 0x104];
    u32 flags10c;   /* 0x10C */
    u8 pad110[0x12c - 0x110];
    u8 x12c[0x1bc - 0x12c]; /* 0x12C */
    ItemSlot items[7]; /* 0x1BC */
} Unit;
#endif

/* Menu entry passed as third argument to the menu callbacks. */
typedef struct MenuEntry {
    u8 pad0[0x30];
    s16 x;          /* 0x30 */
    s16 y;          /* 0x32 */
    u8 pad34[0x39 - 0x34];
    u8 active;      /* 0x39 */
    u8 index;       /* 0x3A */
} MenuEntry;

#define VPAD(n) virtual void _vpad##n();

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct ItemRef {
    FE10_P32(ItemData) data;
    u8 b4;
    u8 b5;
} ItemRef;
#else
typedef struct ItemRef {
    ItemData* data;
    u8 b4;
    u8 b5;
} ItemRef;
#endif

/* First argument of the menu-command callbacks (vptr at 0). */
#if TARGET_PC
class MenuCmd {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void _vpad0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void _vpad1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void _vpad2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void _vpad3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void _vpad4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void _vpad5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void _vpad6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void _vpad7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void _vpad8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void _vpad9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void _vpad10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void _vpad11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void _vpad12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void _vpad13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void _vpad14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void _vpad15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void _vpad16() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void _vpad17() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); }                                
    void _vpad19() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
    ItemRef* v58(void* key, u32 idx) { return fe10_vcall_vt<ItemRef*>(this, this->fe10_vt, 0x58, key, idx); }                   
    ItemRef* v5c(struct MenuEntry* e) { return fe10_vcall_vt<ItemRef*>(this, this->fe10_vt, 0x5C, e); }           
};
#else
class MenuCmd {
public:
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
    VPAD(16) VPAD(17)
    virtual void v50();                      /* 0x50 */
    VPAD(19)
    virtual ItemRef* v58(void* key);         /* 0x58 */
    virtual ItemRef* v5c(struct MenuEntry* e); /* 0x5C */
};
#endif

/* Object at Menu+0x3C (vptr at 4). */
#if TARGET_PC
class MenuOwner {
public:
    u32 f0;                                            
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void _vpad0() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void _vpad1() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void _vpad2() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void _vpad3() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void _vpad4() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void _vpad5() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void _vpad6() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void _vpad7() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void _vpad8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void _vpad9() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void _vpad10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void _vpad11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void _vpad12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void _vpad13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void _vpad14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void _vpad15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void _vpad16() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void _vpad17() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    s16 v50() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x50); }                                 
    s16 v54() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x54); }                                 
    void _vpad20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void _vpad21() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); }
    s16 v60() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x60); }                                 
    s16 v64() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x64); }                                 
    FE10_P32(Unit) unit;   /* 0x08, 32-bit slot */
};
#else
class MenuOwner {
public:
    u32 f0;                                  /* 0x00 */
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    VPAD(8) VPAD(9) VPAD(10) VPAD(11) VPAD(12) VPAD(13) VPAD(14) VPAD(15)
    VPAD(16) VPAD(17)
    virtual s16 v50();                       /* 0x50 */
    virtual s16 v54();                       /* 0x54 */
    VPAD(20) VPAD(21)
    virtual s16 v60();                       /* 0x60 */
    virtual s16 v64();                       /* 0x64 */
    Unit* unit;                              /* 0x08 */
};
#endif

/* Object at Menu+0x18 */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct CursorRef {
    FE10_P32(void) w0;
    u8 b4;
    u8 b5;
    s8 x;
    s8 y;
} CursorRef;
#else
typedef struct CursorRef {
    void* w0;
    u8 b4;
    u8 b5;
    s8 x;
    s8 y;
} CursorRef;
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct MenuProc {
    u8 pad0[0x18];
    FE10_P32(struct MenuProc) f18; /* 0x18 */
    u8 pad1c[0x30 - 0x1c];
    FE10_P32(CursorRef) cursor;    /* 0x30 */
    CursorRef saved;      /* 0x34 */
    u8 pad3c[0xa6 - 0x3c];
    u8 a6;          /* 0xA6 */
} MenuProc;
#else
typedef struct MenuProc {
    u8 pad0[0x18];
    struct MenuProc* f18; /* 0x18 */
    u8 pad1c[0x30 - 0x1c];
    CursorRef* cursor;    /* 0x30 */
    CursorRef saved;      /* 0x34 */
    u8 pad3c[0xa6 - 0x3c];
    u8 a6;          /* 0xA6 */
} MenuProc;
#endif

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct Menu {
    u8 pad0[0x18];
    FE10_P32(MenuProc) proc; /* 0x18 */
    u8 pad1c[0x3c - 0x1c];
    FE10_P32(MenuOwner) owner; /* 0x3C */
} Menu;
#else
typedef struct Menu {
    u8 pad0[0x18];
    MenuProc* proc; /* 0x18 */
    u8 pad1c[0x3c - 0x1c];
    MenuOwner* owner; /* 0x3C */
} Menu;
#endif

typedef struct Pos8 {
    u8 x;
    u8 y;
} Pos8;

/* Main battle-map unit-command state (lbl_803CA870, size 0x130). */
#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
typedef struct UnitCmdState {
    FE10_P32(Unit) unit;     FE10_P32(Unit) unit2;    /* 0x04 */
    u8 pad8[0xc - 0x8];
    u8 b0c;         /* 0x0C */
    u8 padd;
    s8 itemIdx;     /* 0x0E */
    u8 padf[0x11 - 0xf];
    s8 x11;         /* 0x11 */
    s8 y12;         /* 0x12 */
    struct Pos8 pos13; /* 0x13 */
    u8 pad15;
    s8 b16;         /* 0x16 */
    u8 pad17;
    int i18;        /* 0x18 */
    u8 pad1c[0x28 - 0x1c];
    u8 b28;         /* 0x28 */
    u8 pad29[0x130 - 0x29];
} UnitCmdState;
#else
typedef struct UnitCmdState {
    Unit* unit;     /* 0x00 active unit */
    Unit* unit2;    /* 0x04 */
    u8 pad8[0xc - 0x8];
    u8 b0c;         /* 0x0C */
    u8 padd;
    s8 itemIdx;     /* 0x0E */
    u8 padf[0x11 - 0xf];
    s8 x11;         /* 0x11 */
    s8 y12;         /* 0x12 */
    struct Pos8 pos13; /* 0x13 */
    u8 pad15;
    s8 b16;         /* 0x16 */
    u8 pad17;
    int i18;        /* 0x18 */
    u8 pad1c[0x28 - 0x1c];
    u8 b28;         /* 0x28 */
    u8 pad29[0x130 - 0x29];
} UnitCmdState;
#endif

extern UnitCmdState lbl_803CA870;

extern "C" ItemData* itemSlotAttrsPtr(ItemSlot* slot);
extern "C" ItemSlot* selectedItemSlotAddress(UnitCmdState* st);
extern "C" void actionStateSet(UnitCmdState* st, int arg);
extern "C" void* menuNodeCreate(void* proc, void* parent, int arg);
extern "C" const char* messageTextResolve(const char* key);
extern "C" void helpWindowOpenForMessage(int x, int y, const char* str, Menu* m);
extern "C" void soundSfxStart(const char* name, f32 vol);

static inline u32 dataFlagA(ItemSlot* s) { return itemSlotAttrsPtr(s)->flags0 & 0x01000000; }
static inline u32 dataFlagB(ItemSlot* s) { return itemSlotAttrsPtr(s)->flags0 & 0x20000; }
static inline bool slotF2(ItemSlot* s) { return s->f2; }
static inline bool slotF4(ItemSlot* s) { return s->f4; }
static inline bool slotF7(ItemSlot* s) { return s->f7; }
static inline bool isUnusableA(ItemSlot* s) { return dataFlagA(s) || slotF2(s); }
static inline bool isUnusableB(ItemSlot* s) { return dataFlagB(s) || slotF4(s); }

#endif
