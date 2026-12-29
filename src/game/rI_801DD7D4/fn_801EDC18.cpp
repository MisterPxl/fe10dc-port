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
#if TARGET_PC
#define INP(fn, sz, rows, cu, sm, snd) \
void fn(LW* o) { \
    u8* c; \
    int i = o->v34(); \
    s16 n; \
    c = (u8*)o + i * 2; \
    n = *(u32*)((u8*)o + i * 12 + sz); \
    if (n == 0) { \
        F16(c, 0x58) = 0; \
        F16(c, cu) = 0; \
    } else { \
        s16 rw = F16(o, rows); \
        if (!inputBlocked()) { \
            int k = lbl_804CB5B8->v3C(); \
            int k2 = lbl_804CB5B8->v48(); \
            s16 old = F16(c, cu); \
            if ((s16)(int)*(f32*)((u8*)o + sm) == 0) { \
                if (k & 0x800008) { \
                    if (old == 0) { \
                        if (k == k2) { \
                            F16(c, cu) = n - 1; \
                            F16(c, 0x58) = n > rw ? n - rw : 0; \
                        } \
                    } else { \
                        F16(c, cu) = old - 1; \
                        if (F16(c, cu) > 0 && F16(c, cu) - F16(c, 0x58) == 0) { \
                            F16(c, 0x58)--; \
                            *(f32*)((u8*)o + sm) = -28.0f; \
                        } \
                    } \
                    if (old != F16(c, cu)) { \
                        soundSfxStart(snd, 0.0f); \
                    } \
                } else if (k & 0x400004) { \
                    int last = n - 1; \
                    if (old == last) { \
                        if (k == k2) { \
                            F16(c, cu) = 0; \
                            F16(c, 0x58) = 0; \
                        } \
                    } else { \
                        F16(c, cu) = old + 1; \
                        if (F16(c, cu) < last && rw - 1 == F16(c, cu) - F16(c, 0x58)) { \
                            F16(c, 0x58)++; \
                            *(f32*)((u8*)o + sm) = 28.0f; \
                        } \
                    } \
                    if (old != F16(c, cu)) { \
                        soundSfxStart(snd, 0.0f); \
                    } \
                } \
            } \
        } \
        uiPagedWindowSetPage(((void*)fe10_p32(*(uint32_t*)((u8*)o + 0x4c))), (s16)(F16(c, 0x58) * 0x1c - (int)*(f32*)((u8*)o + sm))); \
    } \
}
#else
#define INP(fn, sz, rows, cu, sm, snd) \
void fn(LW* o) { \
    u8* c; \
    int i = o->v34(); \
    s16 n; \
    c = (u8*)o + i * 2; \
    n = *(u32*)((u8*)o + i * 12 + sz); \
    if (n == 0) { \
        F16(c, 0x58) = 0; \
        F16(c, cu) = 0; \
    } else { \
        s16 rw = F16(o, rows); \
        if (!inputBlocked()) { \
            int k = lbl_804CB5B8->v3C(); \
            int k2 = lbl_804CB5B8->v48(); \
            s16 old = F16(c, cu); \
            if ((s16)(int)*(f32*)((u8*)o + sm) == 0) { \
                if (k & 0x800008) { \
                    if (old == 0) { \
                        if (k == k2) { \
                            F16(c, cu) = n - 1; \
                            F16(c, 0x58) = n > rw ? n - rw : 0; \
                        } \
                    } else { \
                        F16(c, cu) = old - 1; \
                        if (F16(c, cu) > 0 && F16(c, cu) - F16(c, 0x58) == 0) { \
                            F16(c, 0x58)--; \
                            *(f32*)((u8*)o + sm) = -28.0f; \
                        } \
                    } \
                    if (old != F16(c, cu)) { \
                        soundSfxStart(snd, 0.0f); \
                    } \
                } else if (k & 0x400004) { \
                    int last = n - 1; \
                    if (old == last) { \
                        if (k == k2) { \
                            F16(c, cu) = 0; \
                            F16(c, 0x58) = 0; \
                        } \
                    } else { \
                        F16(c, cu) = old + 1; \
                        if (F16(c, cu) < last && rw - 1 == F16(c, cu) - F16(c, 0x58)) { \
                            F16(c, 0x58)++; \
                            *(f32*)((u8*)o + sm) = 28.0f; \
                        } \
                    } \
                    if (old != F16(c, cu)) { \
                        soundSfxStart(snd, 0.0f); \
                    } \
                } \
            } \
        } \
        uiPagedWindowSetPage(*(void**)((u8*)o + 0x4c), (s16)(F16(c, 0x58) * 0x1c - (int)*(f32*)((u8*)o + sm))); \
    } \
}
#endif
INP(outfitScrollListMoveCursor, 0x98, 0x8e, 0x70, 0x90, lbl_8036F03C + 0x2af)
INP(scrollListMoveCursor, 0x88, 0x7e, 0x68, 0x80, lbl_8036EFBC + 0xd)
INP(tabScrollListMoveCursor, 0x74, 0x6a, 0x5e, 0x6c, lbl_8036EFBC + 0xd)
INP(pageScrollListMoveCursor, 0x80, 0x76, 0x64, 0x78, lbl_8036EFBC + 0xd)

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
#define FOREACH(fn, tbl) \
void fn(MW* o, int arg) { \
    FnT g; \
    ((VO0N*)o)->v24(); \
    g.f = tbl; \
    g.arg = arg; \
    forEach(o->l.next, (LNode*)&o->l.prev, g); \
}
FOREACH(childrenUpdateAll, lbl_8038D070)
FOREACH(tabScrollListUpdate, lbl_8038D094)
FOREACH(pageScrollListUpdate, lbl_8038D0F0)
FOREACH(outfitScrollListUpdate, lbl_8038DDB0)

typedef struct KB { u8 pad[0x2d]; u8 x2d; u8 x2e; u8 pad2f[5]; RList l; } KB;
static inline BOOL kbTest(KB* a) { return a->x2d != 0 || a->x2e != 0; }
int fn_8028DB44(int);
int textLineHeightScaled(int, f32);
void cursorArrowBounceDraw(int, int, int);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gfxSetRgbScale(int);
}
