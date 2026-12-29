#include "game/names.h"
#include "game/rA_800068A0/types.h"

/* Help/sally screen widgets: virtual dispatch through the UI class hierarchy.
 * Slot names are the vtable offsets. */

struct VB { int x0; };

/* vptr at +4 (behind a plain data base). */
#if TARGET_PC
class VP4 : public VB {
public:
 uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20(void* a0, void* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20, a0, a1); } int v24(void* a0, void* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24, a0, a1); }
 int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } s32 v50() { return fe10_vcall_vt<s32>(this, this->fe10_vt, 0x50); }
 int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); } int v60() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60); } int v64() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x64); } int v68() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x68); } int v6C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x6C); } int v70() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x70); } int v74() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x74); } int v78() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x78); } int v7C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x7C); } int v80() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x80); } int v84() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x84); } int v88() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x88); } int v8C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x8C); } int v90() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x90); }
};
#else
class VP4 : public VB {
public:
 virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(void*, void*); virtual int v24(void*, void*);
 virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual s32 v50();
 virtual int v54(); virtual int v58(); virtual int v5C(); virtual int v60(); virtual int v64(); virtual int v68(); virtual int v6C(); virtual int v70(); virtual int v74(); virtual int v78(); virtual int v7C(); virtual int v80(); virtual int v84(); virtual int v88(); virtual int v8C(); virtual int v90();
};
#endif

/* vptr at +0. */
#if TARGET_PC
class VP0 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    intptr_t v08() { return fe10_vcall_vt<intptr_t>(this, this->fe10_vt, 0x08); }   /* may be a text pointer */
    intptr_t v0C() { return fe10_vcall_vt<intptr_t>(this, this->fe10_vt, 0x0C); }   /* may be a text pointer */
    intptr_t v10() { return fe10_vcall_vt<intptr_t>(this, this->fe10_vt, 0x10); }   /* may be a text pointer */
    int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); }
    int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); }
    int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); }
    int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); }
    int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); }
    int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); }
    int v30(void* a0, void* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30, a0, a1); }
    int v34(void* a0, void* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34, a0, a1); }
    int v38(void* a0, void* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38, a0, a1); }
    int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40(void* a0, void* a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40, a0, a1); }
    int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
    void v50(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50, a0); }
    void v54(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54, a0); }
};
#else
class VP0 {
public:
    virtual int v08();
    virtual int v0C();
    virtual int v10();
    virtual int v14();
    virtual int v18(void*);
    virtual int v1C();
    virtual int v20();
    virtual int v24();
    virtual int v28();
    virtual int v2C();
    virtual int v30(void*, void*);
    virtual int v34(void*, void*);
    virtual int v38(void*, void*);
    virtual int v3C();
    virtual int v40(void*, void*);
    virtual int v44();
    virtual int v48();
    virtual int v4C();
    virtual void v50(void*);
    virtual void v54(void*);
};
#endif

#if TARGET_PC
struct WinA {   /* the menu process (rK menu.h MenuProc): Wii layout */
    u8 pad[0x18];
    struct Sub { u8 pad[0x54]; u8 b54; };
    FE10_P32(Sub) p18;
    u8 pad1C[0x20];
    FE10_P32(VP4) p3C;
    u8 b40[0x66];
    s8 sA6;
};
static_assert(__builtin_offsetof(WinA, p3C) == 0x3C && __builtin_offsetof(WinA, sA6) == 0xA6, "WinA");
#else
struct WinA {
    u8 pad[0x18];
    struct Sub { u8 pad[0x54]; u8 b54; }* p18;
    u8 pad1C[0x20];
    VP4* p3C;
    u8 b40[0x66];
    s8 sA6;
};
#endif

#if TARGET_PC
struct WinB {
    u8 pad[0x32];
    s16 s32;
    FE10_P32(VP0) p34;
    u8 b38, b39, b3A;
};
#else
struct WinB {
    u8 pad[0x32];
    s16 s32;
    VP0* p34;
    u8 b38, b39, b3A;
};
#endif

extern "C" {

extern s32 textLineHeightScaled(int, f32);
#if TARGET_PC
extern FE10_PROTO s32 textWidthEscaped(p32arg, int, f32);
#else
extern s32 textWidthEscaped(int, int, f32);
#endif
extern void menuLineHighlightIconsDraw(int, int, int);
extern void gfxDrawBegin(int);
extern void gfxSetQuadPos(f32, f32);
extern void gfxTextSetOffsetX(int, f32);
#if TARGET_PC
extern FE10_PROTO void gfxAppendText(p32arg);
#else
extern void gfxAppendText(int);
#endif
extern void gfxDrawEnd(void);

void reinforceMenuRowDraw(VP0* self, WinA* a, WinB* b);

#if TARGET_PC   /* a trivial copy: the callee takes the colour in the register */
struct C4 { u8 r, g, b, a; };
#else
struct C4 { u8 r, g, b, a; C4(const C4& o) : r(o.r), g(o.g), b(o.b), a(o.a) {} };
#endif
extern const C4& textColourGet(int);
extern void gfxSetColourPacked(C4);

void reinforceMenuRowTint(void* s, WinB* b) {
    if (b[0].b39 == 2) {
        gfxSetColourPacked(textColourGet(0));
    } else {
        gfxSetColourPacked(textColourGet(b->b38 != 0));
    }
}

extern VP0* lbl_804CB5B8;
extern volatile u32 lbl_804CB700;
extern u8 lbl_804CB140;
extern u8 lbl_8041EB20[];
extern u8 lbl_803CA870[];
extern int helpWindowIsOpen(void*);
extern void actionStateSet(void*, int);
#if TARGET_PC
struct Fac { u8 pad[0x34]; FE10_P32(VP0) p34; u8 b38, b39, b3A; };
#else
struct Fac { u8 pad[0x34]; VP0* p34; u8 b38, b39, b3A; };
#endif
extern Fac* nodeTableAt(u8);

static inline BOOL inputBlocked(void) {
    u32 a = lbl_804CB700;
    u32 b = lbl_804CB700;
    BOOL r = 0;
    if ((a & 0x10) && !(b & 0x20)) {
        r = 1;
    }
    return r;
}

int reinforceMenuHandleInput(void* s, WinA* w) {
    u32 in;
    Fac* f = nodeTableAt(w->b40[w->sA6]);
    if (inputBlocked()) {
        return f->p34->v40(w, f);
    }
    in = lbl_804CB5B8->v48();
    lbl_804CB140 = f->b3A + 0x80;
    if ((in & 0x400) && helpWindowIsOpen(lbl_8041EB20) == 0) {
        return f->p34->v30(w, f);
    }
    if (in & 0x800) {
        return w->p3C->v20(w, f);
    }
    if (in & 0x1000) {
        return f->p34->v34(w, f);
    }
    if (in & 0x2000) {
        return w->p3C->v24(w, f);
    }
    if (in & 0x10) {
        return f->p34->v38(w, f);
    }
    if ((in & 0x4000) && helpWindowIsOpen(lbl_8041EB20) == 0) {
        w->p18->b54 = 1;
        actionStateSet(lbl_803CA870, 0x87);
        return 5;
    }
    return f->p34->v40(w, f);
}

extern void nodeUnblock(void*);
#if TARGET_PC   /* pad object lbl_804CB5B8: MWCC vptr at +0 */
class VI { public: uint32_t fe10_vt; int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } };
#else
class VI { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); };
#endif

void cardStatusWaitButtonUnblock(void* p) {
    if (((VI*)lbl_804CB5B8)->v34() & 0xC00) {
        nodeUnblock(p);
    }
}

#if TARGET_PC   /* the Wii slots tail-call v90 with r4/r5 intact: pass them on */
int reinforceMenuSlot30CallSlot90(VP4* o, void* a, void* b) { return fe10_vcall<int>(o, 4, 0x90, a, b); }
int reinforceMenuSlot10CallSlot90(VP4* o, void* a, void* b) { return fe10_vcall<int>(o, 4, 0x90, a, b); }
#else
int reinforceMenuSlot30CallSlot90(VP4* o) { return o->v90(); }
int reinforceMenuSlot10CallSlot90(VP4* o) { return o->v90(); }
#endif
#if TARGET_PC   /* forwarders for menu item vtables: the slots return text pointers (Order/Direct name), keep 64 bits */
intptr_t menuNodeSlot1CCallSlot10(VP0* o) { return o->v10(); }
intptr_t menuNodeSlot18CallSlot0C(VP0* o) { return o->v0C(); }
intptr_t menuNodeSlot14CallSlot08(VP0* o) { return o->v08(); }
#else
int menuNodeSlot1CCallSlot10(VP0* o) { return o->v10(); }
int menuNodeSlot18CallSlot0C(VP0* o) { return o->v0C(); }
int menuNodeSlot14CallSlot08(VP0* o) { return o->v08(); }
#endif
int menuNodeSlot58CallSlot50(VP4* o) { return o->v50(); }

} /* extern "C" */
