#include "game/names.h"
/* messageWindowBuildYesNo (round 20, exact): prompt window with caller-supplied labels (defaults M_ASK_Y / M_ASK_N), width 0xc8, 50.0f spacing.
 * The two key-label objects are real function-local statics (guard byte + inline constructor); check with
 *   python3 -I tools/check_func.py <this file> --strict-references -v --symbol-map <this file>.symbols.json
 * KB/KA/KC stand in for a small class hierarchy with virtual functions (vtables by label). */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

void* fn_80079150(int);

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct KeyStr { FE10_P32(void) vt; u8 x4; u8 pad5[3]; FE10_P32(const char) x8; u8 xc; u8 xd; u8 pade[2]; } KeyStr;
#else
typedef struct KeyStr { void* vt; u8 x4; u8 pad5[3]; const char* x8; u8 xc; u8 xd; u8 pade[2]; } KeyStr;
#endif
extern KeyStr lbl_8041EFB0;
extern KeyStr lbl_8041EFC0;
extern KeyStr lbl_8041EFD0;
extern KeyStr lbl_8041EFE0;
extern KeyStr lbl_8041EFF0;
extern KeyStr lbl_8041F000;
extern KeyStr lbl_8041F010;
extern KeyStr lbl_8041F020;
extern s8 lbl_804CBE18;
extern s8 lbl_804CBE19;
extern s8 lbl_804CBE1A;
extern s8 lbl_804CBE1B;
extern s8 lbl_804CBE1C;
extern s8 lbl_804CBE1D;
extern s8 lbl_804CBE1E;
extern s8 lbl_804CBE1F;
extern char lbl_8038C830[];
extern char lbl_8038C7B8[];
extern char lbl_8038C740[];
extern char lbl_8036ED60[];
extern char lbl_8038C8A8[];
extern char lbl_8038C2C8[];
extern char lbl_8038C668[], lbl_8038C2D4[], lbl_8038C594[], lbl_8038C2E0[], lbl_8038C4C0[], lbl_8038C448[], lbl_8038C3D0[], lbl_8038C2EC[], lbl_8038C2F8[];
extern char lbl_804CA930[8], lbl_804CA938[8];

#if TARGET_PC
typedef struct Win {
    FE10_P32(void) vt0;
    FE10_P32(void) vt4;
    s16 x8, xa, xc, xe;
    s16 x10, x12, x14, x16;
    f32 x18;
    s16 x1c, x1e;
    FE10_P32(void) x20;
    u8 x24, x25, x26;
} Win;
#else
typedef struct Win {
    void* vt0;
    void* vt4;
    s16 x8, xa, xc, xe;
    s16 x10, x12, x14, x16;
    f32 x18;
    s16 x1c, x1e;
    void* x20;
    u8 x24, x25, x26;
} Win;
#endif

class KB {
public:
    void* vt;
    u8 x4;
    const char* x8;
    u8 xc;
    u8 xd;
    KB(const char* s, u8 a, u8 b) {
        vt = lbl_8038C830;
        x4 = 0;
        x8 = s;
        xc = a;
        xd = b;
    }
};
class KA : public KB {
public:
    KA(const char* s) : KB(s, 0x1f, 4) { vt = lbl_8038C7B8; }
};
#if TARGET_PC
inline void* operator new(__SIZE_TYPE__, void* p) { return p; }
#else
inline void* operator new(unsigned long, void* p) { return p; }
#endif


class KC : public KB {
public:
    KC(const char* s) : KB(s, 0x1f, 4) { vt = lbl_8038C740; }
};

class KD : public KB {
public:
    KD(const char* s) : KB(s, 0x1f, 4) { vt = lbl_8038C448; }
};
class KE : public KB {
public:
    KE(const char* s) : KB(s, 0x1f, 4) { vt = lbl_8038C3D0; }
};
#if TARGET_PC
class VK { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58, a0); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); }
    int v60(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x60, a0); } int v64() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x64); } int v68(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x68, a0); } int v6C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x6C); } int v70() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x70); } int v74(const char* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x74, a0); } };
#else
class VK { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C();
    virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); virtual int v54(); virtual int v58(int); virtual int v5C();
    virtual int v60(int); virtual int v64(); virtual int v68(int); virtual int v6C(); virtual int v70(); virtual int v74(const char*); };
#endif
#if TARGET_PC
/* Host: the two items are the window statics the Wii item table points at (Wii layout,
   4-byte vptr), not host function statics */
struct KBw { uint32_t vt; u8 x4; u8 p5[3]; FE10_P32(const char) x8; u8 xc, xd; u8 pe[2]; };
static inline KBw* kbInit(KBw* o, char* vt, const char* s) {
    if (o->vt == 0) { FE10_SETVT(o, vt); o->x4 = 0; o->x8 = s; o->xc = 0x1f; o->xd = 4; }
    return o;
}
extern "C++" { template <class... A> static inline int kbCall(KBw* o, unsigned slot, A... a) { return fe10_vcall_vt<int>((void*)o, o->vt, slot, a...); } }
#endif
#if TARGET_PC
extern "C" KBw kbw_a FE10_ASM_SYM("lbl_8041F010"); extern "C" KBw kbw_b FE10_ASM_SYM("lbl_8041F020");
#endif
Win* messageWindowBuildYesNo(const char* s1, const char* s2) {
    Win* w;
#if TARGET_PC
    KBw* pa = kbInit(&kbw_a, lbl_8038C448, lbl_804CA930);
    KBw* pc = kbInit(&kbw_b, lbl_8038C3D0, lbl_804CA938);
    kbCall(pa, 0x58, 0);
    kbCall(pc, 0x58, 0);
    kbCall(pa, 0x74, fe10_c32(s1 ? s1 : lbl_8036ED60));
    kbCall(pc, 0x74, fe10_c32(s2 ? s2 : lbl_8036ED60 + 8));
    kbCall(pa, 0x60, 0x1f);
    kbCall(pc, 0x60, 0x1f);
    kbCall(pa, 0x68, 4);
    kbCall(pc, 0x68, 4);
#else
    static KD sa(lbl_804CA930);
    static KE sc(lbl_804CA938);
    ((VK*)&sa)->v58(0);
    ((VK*)&sc)->v58(0);
    ((VK*)&sa)->v74(s1 ? s1 : lbl_8036ED60);
    ((VK*)&sc)->v74(s2 ? s2 : lbl_8036ED60 + 8);
    ((VK*)&sa)->v60(0x1f);
    ((VK*)&sc)->v60(0x1f);
    ((VK*)&sa)->v68(4);
    ((VK*)&sc)->v68(4);
#endif
    w = (Win*)fn_80079150(0x28);
    if (w != NULL) {
        w->vt0 = lbl_8038C2EC;
        w->vt4 = lbl_8038C8A8;
        w->x8 = 0x80;
        w->xa = 0x9c;
        w->xc = 0x160;
        w->xe = 0x88;
        w->x10 = 0;
        w->x12 = 0;
        w->x14 = 0;
        w->x16 = 0;
        w->x18 = 10.0f;
        w->x1c = 0x20;
        w->x1e = 4;
        w->x20 = 0;
        w->x24 = 0;
        w->x25 = 0x1f;
        w->x26 = 4;
        w->vt4 = lbl_8038C2F8;
        w->xe = 0x20;
    }
    w->xc = 0xc8;
    w->x18 = 50.0f;
    w->x10 = 0;
    w->x12 = 0;
    return w;
}
}
