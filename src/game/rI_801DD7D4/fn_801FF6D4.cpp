#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {
extern char lbl_8036F03C[];
extern char lbl_8036EFBC[];
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
void soundSfxStart(const char*, f32);
void uiPagedWindowSetPage(void*, int);

#if TARGET_PC
class LW {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
};
#else
class LW {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
};
#endif
#define F16(p, off) (*(s16*)((u8*)(p) + (off)))
typedef void (RObj::*MF)(int);
typedef struct FnT { MF f; int arg; } FnT;
#if TARGET_PC
struct RL2 { int size; FE10_P32(LNode) prev; FE10_P32(LNode) next; };
#else
struct RL2 { int size; LNode* prev; LNode* next; };
#endif
static inline FnT forEach(LNode* n, LNode* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
    return f;
}
extern MF lbl_8038DDB0;
extern MF lbl_8038D070;
extern MF lbl_8038D094;
extern MF lbl_8038D0F0;
extern MF lbl_8038DDA4;
extern MF lbl_8038D064;
extern MF lbl_8038D088;
extern MF lbl_8038D0E4;
#if TARGET_PC
class MW {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
    int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); } int v58(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58, a0, a1, a2, a3, a4); }
    u8 pad[0x3c];
    RL2 l;
};
#else
class MW {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C();
    virtual int v50(); virtual int v54(); virtual int v58(int, int, int, int, int);
    u8 pad[0x3c];
    RL2 l;
};
#endif
typedef struct KB { u8 pad[0x2d]; u8 x2d; u8 x2e; u8 pad2f[5]; RList l; } KB;
static inline BOOL kbTest(KB* a) { return a->x2d != 0 || a->x2e != 0; }
int fn_8028DB44(int);
int textLineHeightScaled(int, f32);
void cursorArrowBounceDraw(int, int, int);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxSetRgbScale(int);
#define DRAWL(fn, TBL, SZ, CU, px0) \
typedef struct P##fn { u8 pad[0x12]; s16 x12, x14, x16; u8 pad18[6]; s16 x1e, x20; u8 pad22[px0 - 0x22]; s16 p0, px, py; } P##fn; \
void fn(MW* o, KB* a) { \
    P##fn* q = (P##fn*)o; \
    FnT g; \
    u8* c; \
    s16 x; \
    s16 pxv; \
    int sel; \
    s16 n; \
    s16 y; \
    int tt; \
    s16 y2; \
    int i; \
    g.f = TBL; \
    g.arg = (int)a; \
    forEach(o->l.next, (LNode*)&o->l.prev, g); \
    o->v18(a); \
    i = o->v34(); \
    c = (u8*)o + i * 2; \
    n = *(u32*)((u8*)o + i * 12 + SZ); \
    if (n == 0) { \
        F16(c, 0x58) = 0; \
        F16(c, CU) = 0; \
    } \
    { int r = F16(c, CU) - F16(c, 0x58); r = (s16)r * 0x1c; y = r + q->x20; } \
    pxv = q->px; \
    x = q->x1e; \
    if ((pxv == -0x8000 && q->py == -0x8000) || (fn_8028DB44(pxv - x) <= 1 && fn_8028DB44(q->py - y) <= 1)) { \
        q->px = x; \
        q->py = y; \
    } else { \
        q->px = (pxv + x + 1) >> 1; \
        q->py = (y + q->py + 1) >> 1; \
    } \
    if (*((u8*)o + 0x51) != 0) { \
        sel = 0; \
        if (!kbTest(a)) { \
            if ((a->l.size != 0 ? a->l.prev->val : NULL) == (RObj*)o) { \
                sel = 1; \
            } \
        } \
        gfxStateBegin(); \
        gfxDepthAdd(-*(f32*)((u8*)o + 0x54)); \
        gfxStateEnd(); \
        cursorArrowBounceDraw(q->px, q->py + ((0x1c - textLineHeightScaled(-1, 1.0f)) >> 1), sel); \
        { \
            f32 z = *(f32*)((u8*)o + 0x54) - 0.5f; \
            gfxStateBegin(); \
            gfxDepthAdd(z); \
            gfxStateEnd(); \
        } \
        o->v58(0, y, (s16)(q->x16 - q->x12), 0x1c, sel); \
    } \
    if (n != 0 && *((u8*)o + 0x52) != 0) { \
        o->v18(a); \
        gfxStateBegin(); \
        gfxDepthAdd(1.0f + -*(f32*)((u8*)o + 0x54)); \
        gfxStateEnd(); \
        { \
            { int r = q->p0 - F16(c, 0x58); r = (s16)r * 0x1c; y2 = r + q->x20; } \
            tt = (0x1c - textLineHeightScaled(-1, 1.0f)) >> 1; \
            gfxStateBegin(); \
            gfxSetRgbScale(0x40); \
            gfxStateEnd(); \
            cursorArrowBounceDraw(x, y2 + tt, 0); \
        } \
    } \
    gfxStateBegin(); \
    gfxSetRgbScale(0x80); \
    gfxStateEnd(); \
}
#if TARGET_PC   /* mouse pointing (port/rvl-extra/mouse.cpp): the game's draws become *_game, the wrappers below
   put the list cursor on the row under the mouse first */
#define fn_801FF6D4 fn_801FF6D4_game
#define fn_801ED8FC fn_801ED8FC_game
#define fn_801EE904 fn_801EE904_game
#define fn_801EF90C fn_801EF90C_game
#endif
DRAWL(fn_801FF6D4, lbl_8038DDA4, 0x98, 0x70, 0x88)
DRAWL(fn_801ED8FC, lbl_8038D064, 0x88, 0x68, 0x78)
DRAWL(fn_801EE904, lbl_8038D088, 0x74, 0x5e, 0x64)
DRAWL(fn_801EF90C, lbl_8038D0E4, 0x80, 0x64, 0x70)
#if TARGET_PC
#undef fn_801FF6D4
#undef fn_801ED8FC
#undef fn_801EE904
#undef fn_801EF90C
/* tabbed item lists (shop, convoy, ...): tab i = v34(), cursor s16 at +CU + 2i, top row +0x58 + 2i,
   count int at +SZ + 12i, visible rows s16 at +RW, scroll animation f32 at +SM (the input handlers
   outfitScrollListMoveCursor / scrollListMoveCursor / tabScrollListMoveCursor / pageScrollListMoveCursor use the same fields), rows 0x1c high from
   +0x20, gauntlet x +0x1e */
int fe10_mouse_rows(int x0, int y0, int w, int rh, int vis, const float* m60);
void fe10_mouse_other(void);
f32* drawStateMatrixGet(f32*);
static void mouseList(MW* o, KB* a, int SZ, int CU, int RW, int SM, const char* snd) {
    if (!*((u8*)o + 0x51)) return;
    if (kbTest(a) || (a->l.size != 0 ? a->l.prev->val : NULL) != (RObj*)o) {   /* not the focused list (a prompt over it) */
        fe10_mouse_other();
        return;
    }
    int i = o->v34();
    u8* c = (u8*)o + i * 2;
    int n = *(u32*)((u8*)o + i * 12 + SZ);
    int top = F16(c, 0x58), vis = F16(o, RW);
    if (n <= 0 || (s16)(int)*(f32*)((u8*)o + SM) != 0) vis = 0;   /* empty, or scrolling: no row */
    if (vis > n - top) vis = n - top;
    o->v18(a);   /* the list's 2D transform (the draw sets it again) */
    int r = fe10_mouse_rows(F16(o, 0x1e), F16(o, 0x20), (s16)(F16(o, 0x16) - F16(o, 0x12)), 0x1c, vis, drawStateMatrixGet(0));
    if (r < 0 || top + r == F16(c, CU)) return;
    F16(c, CU) = top + r;
    soundSfxStart(snd, 0.0f);
}
#define MOUSEL(fn, SZ, CU, RW, SM, SND) \
void fn(MW* o, KB* a) { mouseList(o, a, SZ, CU, RW, SM, SND); fn##_game(o, a); }
MOUSEL(fn_801FF6D4, 0x98, 0x70, 0x8e, 0x90, lbl_8036F03C + 0x2af)
MOUSEL(fn_801ED8FC, 0x88, 0x68, 0x7e, 0x80, lbl_8036EFBC + 0xd)
MOUSEL(fn_801EE904, 0x74, 0x5e, 0x6a, 0x6c, lbl_8036EFBC + 0xd)
MOUSEL(fn_801EF90C, 0x80, 0x64, 0x76, 0x78, lbl_8036EFBC + 0xd)
#endif
}
