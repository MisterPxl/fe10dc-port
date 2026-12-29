#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#if TARGET_PC
#include <string.h>
#endif
#pragma auto_inline off

extern "C" {

extern u32 lbl_803CA870[];
extern char lbl_8036F03C[];
void fn_8028C0D0(void*, void*, int, int);
void uiListWindowDtor(void*, int);
void* outfitScrollListNodesFreeDtor(RList*, int);
u32* uiNodeMapPoint(void*, void*, void*);
#if TARGET_PC
FE10_PROTO void itemRowDrawInfoPanel(p32arg, int, int, int);
#else
void itemRowDrawInfoPanel(u32, int, int, int);
#endif
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void scrollListRowFrameDraw(int, int, int, int);
void iconCellDraw(int, int, int, int, int, int);
void soundSfxStart(const char*, f32);
int fn_8028C148(void*);

typedef struct IT { u8 pad[0x12]; u8 x12; } IT;
#if TARGET_PC
typedef struct IE { FE10_P32(IT) x0; } IE;
#else
typedef struct IE { IT* x0; } IE;
#endif
int outfitScrollListEntryListIndex(void* o, IE* e) {
    u8 t = e->x0 ? e->x0->x12 : 0x13;
    switch (t) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: case 13: return 3;
    case 4: return 4;
    case 6: return 5;
    case 7: return 6;
    case 8: return 7;
    case 9: return 8;
    case 10: return 9;
    case 11: return 10;
    case 14: case 15: case 16: return 11;
    default: return 13;
    }
}

void* outfitScrollListDtor(void* o, int del) {
    if (o != NULL) {
        if (o != NULL) {
            fn_8028C0D0((u8*)o + 0x98, (void*)outfitScrollListNodesFreeDtor, 0xc, 0xc);
            uiListWindowDtor(o, 0);
        }
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}

typedef struct L3 { u32 size; u32 a, b; } L3;
#if TARGET_PC
class LW {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    u8 pad4[0x1a];
    s16 x1e, x20;
    u8 pad22[0x8e - 0x22];
    s16 x8e;
    u8 pad90[8];
    L3 l[1];
};
#else
class LW {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44();
    u8 pad4[0x1a];
    s16 x1e, x20;
    u8 pad22[0x8e - 0x22];
    s16 x8e;
    u8 pad90[8];
    L3 l[1];
};
#endif
typedef struct C2 { u8 pad[0x58]; s16 x58; u8 pad5a[0x70 - 0x5a]; s16 x70; } C2;

#define SETCUR(fn, sz, rows, cu) \
void fn(LW* o, s16 t) { \
    if ((u32)t > *(u32*)((u8*)o + o->v34() * 12 + sz) - 1) { \
        t = *(u32*)((u8*)o + o->v34() * 12 + sz) - 1; \
    } \
    if (t < 0) { \
        t = 0; \
    } \
    { \
        u8* c = (u8*)o + o->v34() * 2; \
        u32 n = *(u32*)((u8*)o + o->v34() * 12 + sz); \
        s16 rw = *(s16*)((u8*)o + rows); \
        if (n <= rw) { \
            *(s16*)(c + cu) = t; \
            *(s16*)(c + 0x58) = 0; \
        } else if (n - t < rw) { \
            *(s16*)(c + cu) = t; \
            *(s16*)(c + 0x58) = n - rw; \
        } else if (*(s16*)(c + 0x58) < t && t - *(s16*)(c + 0x58) < rw - 1) { \
            *(s16*)(c + cu) = t; \
        } else if (t == 0) { \
            *(s16*)(c + 0x58) = t; \
            *(s16*)(c + cu) = t; \
        } else { \
            *(s16*)(c + cu) = t; \
            *(s16*)(c + 0x58) = t - 1; \
        } \
    } \
}
SETCUR(uiPagedListScrollClamp, 0x98, 0x8e, 0x70)
SETCUR(sellShopListCursorSet, 0x88, 0x7e, 0x68)
SETCUR(shopListCursorSet, 0x74, 0x6a, 0x5e)
SETCUR(shopListCursorSetSecond, 0x80, 0x76, 0x64)

typedef struct LWA { u8 pad[0x1e]; s16 x1e, x20; u8 pad22[0x58 - 0x22]; s16 x58[12]; s16 x70[12]; } LWA;

void outfitScrollListRowDraw(LW* o, s16 x, s16 y, void* p3, u32* it, int a) {
    itemRowDrawInfoPanel(*it, a, x, y);
    gfxStateBegin();
    gfxDepthAdd(1.8f);
    gfxStateEnd();
    {
        int m = o->x1e;
        s16 w = o->v3C() - m * 2;
        scrollListRowFrameDraw(x, (s16)(y + o->v40() - 10), w, 0x10);
    }
    gfxStateBegin();
    gfxDepthAdd(-1.8f);
    gfxStateEnd();
}

typedef struct KB { u8 pad[0x2d]; u8 x2d; u8 x2e; u8 pad2f[5]; RList l; } KB;
#if TARGET_PC
class Bt {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); }
    u8 pad4[0x38];
    u32 x3c;
    int x40;
};
#else
class Bt {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18();
    u8 pad4[0x38];
    u32 x3c;
    int x40;
};
#endif



#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern char lbl_8036FBC0[];
extern char lbl_803711E8[];
class T;
typedef void (T::*PFn)(void*, int, int);
#if TARGET_PC
/* x44: the 12-byte MWCC member-function-pointer slot of a Wii-layout window. The setters
   (outfitIconPanelCallbackSet and co., T3 by value) receive the host form {function or thunk, 2*delta} from
   their callers and keep its first 12 bytes: 8-byte function, low word of the adjustment. */
typedef struct Bp { u8 pad[0x3c]; FE10_P32(T) x3c; int x40; u8 x44[12]; } Bp;
static inline PFn fe10_pm12(const u8* p) {
    struct { void* f; long long adj; } r;
    int32_t a;
    PFn m;
    memcpy(&r.f, p, 8);
    memcpy(&a, p + 8, 4);
    r.adj = a;
    memcpy((void*)&m, &r, sizeof m);
    return m;
}
#define FE10_PM_SET(pm) (*(const uint64_t*)(const void*)(pm) != 0)
#define FE10_PM_CALL(o, pm, ...) (((T*)(o))->*fe10_pm12(pm))(__VA_ARGS__)
#else
typedef struct Bp { u8 pad[0x3c]; T* x3c; int x40; PFn x44; } Bp;
#define FE10_PM_SET(pm) pm != NULL
#define FE10_PM_CALL(o, pm, ...) (o->*pm)(__VA_ARGS__)
#endif
#define SEL(fn, mx, snd) \
void fn(Bp* o, void* a) { \
    u32 k; \
    int cur; \
    int n; \
    if (inputBlocked()) { \
        return; \
    } \
    k = lbl_804CB5B8->v3C(); \
    lbl_804CB5B8->v48(); \
    cur = o->x40; \
    if (k & 0x100001) { \
        n = cur - 1; \
        if (cur == 0) { \
            n = mx; \
        } \
        if (cur != n) { \
            if (o->x3c != NULL && FE10_PM_SET(o->x44)) { \
                FE10_PM_CALL(o->x3c, o->x44, a, n, 1); \
            } \
            soundSfxStart(snd, 0.0f); \
        } \
    } else if (k & 0x200002) { \
        n = cur + 1; \
        if (cur == mx) { \
            n = 0; \
        } \
        if (cur != n) { \
            if (o->x3c != NULL && FE10_PM_SET(o->x44)) { \
                FE10_PM_CALL(o->x3c, o->x44, a, n, 2); \
            } \
            soundSfxStart(snd, 0.0f); \
        } \
    } \
}
SEL(outfitIconPanelMoveCursor, 0xb, lbl_8036F03C + 0x2cb)
SEL(iconButtonsMoveCursor, 7, lbl_8036FBC0 + 0xa5)
SEL(iconButtons3MoveCursor, 2, lbl_803711E8 + 0x29)
SEL(iconButtons6MoveCursor, 5, lbl_803711E8 + 0x29)

#if TARGET_PC
typedef struct LN { FE10_P32(struct LN) prev; FE10_P32(struct LN) next; FE10_P32(RObj) val; } LN;
#else
typedef struct LN { struct LN* prev; struct LN* next; RObj* val; } LN;
#endif
typedef void (RObj::*MF)(int);
typedef struct FnT { MF f; int arg; } FnT;
static inline void forEach(LN* n, LN* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
}
extern MF lbl_8038DDB0;

}
