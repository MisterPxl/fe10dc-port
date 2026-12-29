#ifndef RJ_800799AC_PAD_H
#define RJ_800799AC_PAD_H

#include "game/rJ_800799AC/types.h"

/* Controller base class. Subclass vtables: lbl_80380978, lbl_80380A64,
 * lbl_80380B50, lbl_80380C3C, lbl_80380D28. Each virtual is named after its
 * vtable offset; the real names are not known yet. */
#if TARGET_PC
/* Host: MWCC layout kept (the pad methods controllerReset.. are raw-offset code), virtual
   dispatch through the 32-bit vptr word, docs/port/P3_BOOT.md 3 (fe10/vcall.h). */
#include "fe10/vcall.h"
class Pad {
public:
    u32 vt;      /* 0x00: MWCC vptr (window address of the generated vtable) */
    int f4;      /* 0x04 */
    int f8;      /* 0x08 */
    int chan;    /* 0x0C */
    u32 flags;   /* 0x10 */
    int repDelay; /* 0x14 */
    int repRate;  /* 0x18 */
    int rumble;  /* 0x1C */
    u32 held;    /* 0x20 */
    u32 prev;    /* 0x24 */
    u32 press;   /* 0x28 */
    u32 repeat;  /* 0x2C */
    u32 raw;     /* 0x30 */
    u32 rawPrev; /* 0x34 */
    int f38;     /* 0x38 */
    int f3C;     /* 0x3C */
    int f40;     /* 0x40 */
    s16 axis[8]; /* 0x44: 0..3 at 44..4A, then 4C, 4E, 50, 52 */
    u32 flags2;  /* 0x54 */
    int f58;     /* 0x58 */
    int v08(int a0) { return fe10_vcall<int, Pad, int>(this, 0, 0x08, a0); }
    int v0C(int a0) { return fe10_vcall<int, Pad, int>(this, 0, 0x0C, a0); }
    int v10() { return fe10_vcall<int, Pad>(this, 0, 0x10); }
    int v14() { return fe10_vcall<int, Pad>(this, 0, 0x14); }
    int v18() { return fe10_vcall<int, Pad>(this, 0, 0x18); }
    int v1C() { return fe10_vcall<int, Pad>(this, 0, 0x1C); }
    int v20() { return fe10_vcall<int, Pad>(this, 0, 0x20); }
    int v24() { return fe10_vcall<int, Pad>(this, 0, 0x24); }
    int v28() { return fe10_vcall<int, Pad>(this, 0, 0x28); }
    int v2C() { return fe10_vcall<int, Pad>(this, 0, 0x2C); }
    int v30() { return fe10_vcall<int, Pad>(this, 0, 0x30); }
    int v34() { return fe10_vcall<int, Pad>(this, 0, 0x34); }
    int v38() { return fe10_vcall<int, Pad>(this, 0, 0x38); }
    int v3C() { return fe10_vcall<int, Pad>(this, 0, 0x3C); }
    int v40() { return fe10_vcall<int, Pad>(this, 0, 0x40); }
    int v44() { return fe10_vcall<int, Pad>(this, 0, 0x44); }
    int v48() { return fe10_vcall<int, Pad>(this, 0, 0x48); }
    int v4C() { return fe10_vcall<int, Pad>(this, 0, 0x4C); }
    int v50() { return fe10_vcall<int, Pad>(this, 0, 0x50); }
    int v54() { return fe10_vcall<int, Pad>(this, 0, 0x54); }
    int v58() { return fe10_vcall<int, Pad>(this, 0, 0x58); }
    int v5C() { return fe10_vcall<int, Pad>(this, 0, 0x5C); }
    int v60() { return fe10_vcall<int, Pad>(this, 0, 0x60); }
    int v64() { return fe10_vcall<int, Pad>(this, 0, 0x64); }
    int v68() { return fe10_vcall<int, Pad>(this, 0, 0x68); }
    int v6C() { return fe10_vcall<int, Pad>(this, 0, 0x6C); }
    int v70() { return fe10_vcall<int, Pad>(this, 0, 0x70); }
    int v74() { return fe10_vcall<int, Pad>(this, 0, 0x74); }
    int v78() { return fe10_vcall<int, Pad>(this, 0, 0x78); }
    int v7C() { return fe10_vcall<int, Pad>(this, 0, 0x7C); }
    int v80() { return fe10_vcall<int, Pad>(this, 0, 0x80); }
    int v84() { return fe10_vcall<int, Pad>(this, 0, 0x84); }
    int v88() { return fe10_vcall<int, Pad>(this, 0, 0x88); }
    int v8C() { return fe10_vcall<int, Pad>(this, 0, 0x8C); }
    int v90() { return fe10_vcall<int, Pad>(this, 0, 0x90); }
    int v94(u32 a0) { return fe10_vcall<int, Pad, u32>(this, 0, 0x94, a0); }
    int v98() { return fe10_vcall<int, Pad>(this, 0, 0x98); }
    int v9C() { return fe10_vcall<int, Pad>(this, 0, 0x9C); }
    int vA0() { return fe10_vcall<int, Pad>(this, 0, 0xA0); }
    int vA4() { return fe10_vcall<int, Pad>(this, 0, 0xA4); }
    int vA8() { return fe10_vcall<int, Pad>(this, 0, 0xA8); }
    int vAC() { return fe10_vcall<int, Pad>(this, 0, 0xAC); }
    void vB0(int a0) { return fe10_vcall<void, Pad, int>(this, 0, 0xB0, a0); }
    int vB4() { return fe10_vcall<int, Pad>(this, 0, 0xB4); }
    int vB8() { return fe10_vcall<int, Pad>(this, 0, 0xB8); }
    int vBC() { return fe10_vcall<int, Pad>(this, 0, 0xBC); }
    int vC0() { return fe10_vcall<int, Pad>(this, 0, 0xC0); }
    void vC4(void* a0, void* a1) { return fe10_vcall<void, Pad, void*, void*>(this, 0, 0xC4, a0, a1); }
    int vC8() { return fe10_vcall<int, Pad>(this, 0, 0xC8); }
    int vCC() { return fe10_vcall<int, Pad>(this, 0, 0xCC); }
    void vD0(int a0) { return fe10_vcall<void, Pad, int>(this, 0, 0xD0, a0); }
    void vD4(int a0) { return fe10_vcall<void, Pad, int>(this, 0, 0xD4, a0); }
    int vD8() { return fe10_vcall<int, Pad>(this, 0, 0xD8); }
    int vDC() { return fe10_vcall<int, Pad>(this, 0, 0xDC); }
    int vE0() { return fe10_vcall<int, Pad>(this, 0, 0xE0); }
    int vE4(void* a0) { return fe10_vcall<int, Pad, void*>(this, 0, 0xE4, a0); }
    int vE8() { return fe10_vcall<int, Pad>(this, 0, 0xE8); }
    int vEC() { return fe10_vcall<int, Pad>(this, 0, 0xEC); }
    int vF0() { return fe10_vcall<int, Pad>(this, 0, 0xF0); }
    int vF4() { return fe10_vcall<int, Pad>(this, 0, 0xF4); }
    int vF8() { return fe10_vcall<int, Pad>(this, 0, 0xF8); }
    int vFC() { return fe10_vcall<int, Pad>(this, 0, 0xFC); }
};
static_assert(__builtin_offsetof(Pad, f58) == 0x58, "Pad layout");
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
    virtual int v60();
    virtual int v64();
    virtual int v68();
    virtual int v6C();
    virtual int v70();
    virtual int v74();
    virtual int v78();
    virtual int v7C();
    virtual int v80();
    virtual int v84();
    virtual int v88();
    virtual int v8C();
    virtual int v90();
    virtual int v94(u32);
    virtual int v98();
    virtual int v9C();
    virtual int vA0();
    virtual int vA4();
    virtual int vA8();
    virtual int vAC();
    virtual void vB0(int);
    virtual int vB4();
    virtual int vB8();
    virtual int vBC();
    virtual int vC0();
    virtual void vC4(void*, void*);
    virtual int vC8();
    virtual int vCC();
    virtual void vD0(int);
    virtual void vD4(int);
    virtual int vD8();
    virtual int vDC();
    virtual int vE0();
    virtual int vE4(void*);
    virtual int vE8();
    virtual int vEC();
    virtual int vF0();
    virtual int vF4();
    virtual int vF8();
    virtual int vFC();
    int f4;      /* 0x04 */
    int f8;      /* 0x08 */
    int chan;    /* 0x0C */
    u32 flags;   /* 0x10 */
    int repDelay; /* 0x14 */
    int repRate;  /* 0x18 */
    int rumble;  /* 0x1C */
    u32 held;    /* 0x20 */
    u32 prev;    /* 0x24 */
    u32 press;   /* 0x28 */
    u32 repeat;  /* 0x2C */
    u32 raw;     /* 0x30 */
    u32 rawPrev; /* 0x34 */
    int f38;     /* 0x38 */
    int f3C;     /* 0x3C */
    int f40;     /* 0x40 */
    s16 axis[8]; /* 0x44: 0..3 at 44..4A, then 4C, 4E, 50, 52 */
    u32 flags2;  /* 0x54 */
    int f58;     /* 0x58 */
};
#endif


/* The PADStatus of the Revolution SDK */
struct PadStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerL;
    u8 triggerR;
    u8 analogA;
    u8 analogB;
    s8 err;
    u8 pad;
};

#endif
