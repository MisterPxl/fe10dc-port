#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
extern "C" {
extern char lbl_8036EFBC[];
extern u8 lbl_803E7290[];
void uiNodeMapPoint(void*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
void gfxStateBegin(void);
void gfxStateEnd(void);
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int);
#else
void gfxStateLoadTexture(int, int);
#endif
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
const char* messageTextResolve(const char*);
int textWidthEscaped(const char*, int, f32);
void textDrawFormattedSimple(s16, s16, int, const char*, ...);
#if TARGET_PC
typedef struct LN { FE10_P32(struct LN) prev; FE10_P32(struct LN) next; int val; } LN;
#else
typedef struct LN { struct LN* prev; struct LN* next; int val; } LN;
#endif
class KB;
#if TARGET_PC
class LV { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(KB* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
    int v50(int* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); } int v54(s16 a0, s16 a1, int a2, int* a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54, a0, a1, a2, a3, a4); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); }
};
#else
class LV { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(KB*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C();
    virtual int v50(int*); virtual int v54(s16, s16, int, int*, int); virtual int v58(); virtual int v5C();
};
#endif
struct FB { u8 pad[0x44]; };
#if TARGET_PC
class FV : public FB { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); } int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); } int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); } int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); } };
#else
class FV : public FB { public: virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C(); virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34(); virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C(); virtual int v50(); };
#endif
#define F16(p, off) (*(s16*)((u8*)(p) + (off)))
#define FP(p, off) (*(f32*)((u8*)(p) + (off)))
static inline LN* adv(LN* it, s16 n) {
    if (n >= 0) {
        for (; n > 0; n--) it = it->next;
    } else {
        for (; n < 0; n++) it = it->prev;
    }
    return it;
}
static inline int sgn(s16 v) { return v < 0 ? -1 : v > 0; }
typedef void (RObj::*MF)(KB*);
#if TARGET_PC
typedef struct FnT { MF f; FE10_P32(KB) arg; } FnT;
#else
typedef struct FnT { MF f; KB* arg; } FnT;
#endif
static inline FnT forEach(LNode* n, LNode* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
    return f;
}
extern MF lbl_8038D058;
extern MF lbl_8038D07C;
extern MF lbl_8038D0D8;
extern MF lbl_8038DD98;
extern char lbl_8036F03C[];
typedef struct Child { u8 pad[0x40]; s16 x40, x42, x44; } Child;
#if TARGET_PC
typedef struct Base { u8 pad[0x12]; s16 x12, x14, x16, x18; u8 p1a[4]; s16 x1e, x20; u8 p22[0x40 - 0x22]; int lsize; FE10_P32(LNode) lprev; FE10_P32(LNode) lnext; FE10_P32(Child) x4c; } Base;
#else
typedef struct Base { u8 pad[0x12]; s16 x12, x14, x16, x18; u8 p1a[4]; s16 x1e, x20; u8 p22[0x40 - 0x22]; int lsize; LNode* lprev; LNode* lnext; Child* x4c; } Base;
#endif
#if TARGET_PC
#define ATS(name, SZ, CU) \
static inline int* name(LV* w, int i) { \
    u8* c; u8* s; \
    c = (u8*)w + i * 2; \
    s = (u8*)w + i * 12; \
    if (*(int*)(s + SZ) == 0) return NULL; \
    { \
        s16 n = *(s16*)(c + CU); \
        LN* it = adv(((LN*)fe10_p32(*(uint32_t*)(s + SZ + 8))), n); \
        return &it->val; \
    } \
}
#else
#define ATS(name, SZ, CU) \
static inline int* name(LV* w, int i) { \
    u8* c; u8* s; \
    c = (u8*)w + i * 2; \
    s = (u8*)w + i * 12; \
    if (*(int*)(s + SZ) == 0) return NULL; \
    { \
        s16 n = *(s16*)(c + CU); \
        LN* it = adv(*(LN**)(s + SZ + 8), n); \
        return &it->val; \
    } \
}
#endif
static inline void setR(Child* k, s16 a, s16 b, s16 c) { k->x40 = a; k->x42 = b; k->x44 = c; }
static inline int cen(int top, int fh) { fh = (0x1c - fh) >> 1; return top + fh; }
static inline void ixs(void* o, int i, u8*& c, u8*& s) { u8* c1; u8* s1; c1 = (u8*)o + i * 2; s1 = (u8*)o + i * 12; c=c1; s=s1; }
static inline void mapP(void* o, void* p) { uiNodeMapPoint(o, p, p); }
static inline int toI(f32 v) { return (int)v; }
typedef struct PX2 { u8 pad[0x80]; f32 x80; } PX2;
typedef struct R8 { s16 a, b, c, d; } R8;
#if TARGET_PC
#define LIST(fn, TBL, XE, XR, XF, XP, SZ, CU, MSG) \
typedef struct P##fn { u8 pad[XF]; f32 f; u8 p84[XE - XF - 4]; R8 r; } P##fn; \
ATS(at##fn, SZ, CU) \
void fn(LV* o, KB* a) { \
    Base* b = (Base*)o; \
    P##fn* q = (P##fn*)o; \
    /*P*/ \
    int i; \
    int t; \
    LN* it; \
    s16 cur; \
    s16 n; \
    s16 rows; \
    s16 sg; \
    s16 x; \
    int yy; \
    s16 y; \
    int top; \
    int rem; \
    LNode* en; \
    int st; \
    s16 last; \
    KB* aa; \
/*E*/ \
    aa = a; \
    o->v5C(); \
    o->v18(aa); \
    { \
        s16 h = b->x18 - b->x14; \
        s16 w = b->x16 - b->x12; \
        q->r.a = 0; \
        q->r.b = 0; \
        q->r.c = w; \
        q->r.d = h; \
    } \
    mapP(o, &q->r.a); \
    mapP(o, &q->r.c); \
    { \
        i = o->v34(); \
        rows = F16(o, XR); \
        cur = *(s16*)((u8*)o + i * 2 + 0x58); \
        n = *(int*)((u8*)o + i * 12 + SZ); \
    } \
    gfxStateBegin(); \
    gfxSetStateCallback(uiWindowApplyScissor, &q->r); \
    gfxDepthAdd(-1.0f); \
    gfxStateEnd(); \
    { \
        t = (int)*(volatile f32*)&q->f; \
        if (q->f < 0.0f) { \
            q->f += 7.0f; \
            if (q->f >= -1.1920929e-07f) q->f = 0.0f; \
        } else if (q->f > 0.0f) { \
            q->f -= 7.0f; \
            if (q->f <= 1.1920929e-07f) q->f = 0.0f; \
        } \
    } \
    sg = sgn(t); \
    if (sg > 0 && cur > 0) cur = cur - 1; \
    it = adv(((LN*)fe10_p32(*(uint32_t*)((u8*)o + i * 12 + SZ + 8))), cur); \
    { \
        x = F16(o, XP) + b->x1e; \
        top = b->x20; \
        y = F16(o, XP + 2) + cen(top, ((FV*)lbl_803E7290)->v50()); \
        st = (sg > 0) ? -1 : 0; \
        last = sg < 0 ? rows + 1 : rows; \
        rem = n - cur; \
        yy = y + st * 0x1c; \
        for (; (s16)st < last; st++, it = it->next, yy += 0x1c) { \
            if ((s16)st >= rem) break; \
            { \
                int e = o->v50(&it->val); \
                o->v54(x, (s16)(t + yy), -1, &it->val, e); \
            } \
        } \
        if (at##fn(o, o->v34()) == NULL) { \
            const char* m = messageTextResolve(MSG); \
            int d = (s16)(b->x16 - b->x12); \
            d = (d - textWidthEscaped(m, -1, 1.0f)) >> 1; \
            gfxStateBegin(); \
            gfxStateLoadTexture(0, 0x13); \
            gfxStateEnd(); \
            textDrawFormattedSimple(d + F16(o, XP), y, 0, m); \
        } \
    } \
    gfxStateBegin(); \
    gfxClearStateCallback(); \
    gfxStateEnd(); \
    { \
        Child* k = b->x4c; \
        FnT g; \
        setR(k, n * 0x1c, rows * 0x1c, *(s16*)((u8*)o + i * 2 + 0x58) * 0x1c - t); \
        g.f = TBL; \
        g.arg = aa; \
        en = (LNode*)&b->lprev; forEach(b->lnext, en, g); \
    } \
}
#else
#define LIST(fn, TBL, XE, XR, XF, XP, SZ, CU, MSG) \
typedef struct P##fn { u8 pad[XF]; f32 f; u8 p84[XE - XF - 4]; R8 r; } P##fn; \
ATS(at##fn, SZ, CU) \
void fn(LV* o, KB* a) { \
    Base* b = (Base*)o; \
    P##fn* q = (P##fn*)o; \
    /*P*/ \
    int i; \
    int t; \
    LN* it; \
    s16 cur; \
    s16 n; \
    s16 rows; \
    s16 sg; \
    s16 x; \
    int yy; \
    s16 y; \
    int top; \
    int rem; \
    LNode* en; \
    int st; \
    s16 last; \
    KB* aa; \
/*E*/ \
    aa = a; \
    o->v5C(); \
    o->v18(aa); \
    { \
        s16 h = b->x18 - b->x14; \
        s16 w = b->x16 - b->x12; \
        q->r.a = 0; \
        q->r.b = 0; \
        q->r.c = w; \
        q->r.d = h; \
    } \
    mapP(o, &q->r.a); \
    mapP(o, &q->r.c); \
    { \
        i = o->v34(); \
        rows = F16(o, XR); \
        cur = *(s16*)((u8*)o + i * 2 + 0x58); \
        n = *(int*)((u8*)o + i * 12 + SZ); \
    } \
    gfxStateBegin(); \
    gfxSetStateCallback(uiWindowApplyScissor, &q->r); \
    gfxDepthAdd(-1.0f); \
    gfxStateEnd(); \
    { \
        t = (int)*(volatile f32*)&q->f; \
        if (q->f < 0.0f) { \
            q->f += 7.0f; \
            if (q->f >= -1.1920929e-07f) q->f = 0.0f; \
        } else if (q->f > 0.0f) { \
            q->f -= 7.0f; \
            if (q->f <= 1.1920929e-07f) q->f = 0.0f; \
        } \
    } \
    sg = sgn(t); \
    if (sg > 0 && cur > 0) cur = cur - 1; \
    it = adv(*(LN**)((u8*)o + i * 12 + SZ + 8), cur); \
    { \
        x = F16(o, XP) + b->x1e; \
        top = b->x20; \
        y = F16(o, XP + 2) + cen(top, ((FV*)lbl_803E7290)->v50()); \
        st = (sg > 0) ? -1 : 0; \
        last = sg < 0 ? rows + 1 : rows; \
        rem = n - cur; \
        yy = y + st * 0x1c; \
        for (; (s16)st < last; st++, it = it->next, yy += 0x1c) { \
            if ((s16)st >= rem) break; \
            { \
                int e = o->v50(&it->val); \
                o->v54(x, (s16)(t + yy), -1, &it->val, e); \
            } \
        } \
        if (at##fn(o, o->v34()) == NULL) { \
            const char* m = messageTextResolve(MSG); \
            int d = (s16)(b->x16 - b->x12); \
            d = (d - textWidthEscaped(m, -1, 1.0f)) >> 1; \
            gfxStateBegin(); \
            gfxStateLoadTexture(0, 0x13); \
            gfxStateEnd(); \
            textDrawFormattedSimple(d + F16(o, XP), y, 0, m); \
        } \
    } \
    gfxStateBegin(); \
    gfxClearStateCallback(); \
    gfxStateEnd(); \
    { \
        Child* k = b->x4c; \
        FnT g; \
        setR(k, n * 0x1c, rows * 0x1c, *(s16*)((u8*)o + i * 2 + 0x58) * 0x1c - t); \
        g.f = TBL; \
        g.arg = aa; \
        en = (LNode*)&b->lprev; forEach(b->lnext, en, g); \
    } \
}
#endif
LIST(fn_801ED290, lbl_8038D058, 0xe8, 0x7e, 0x80, 0x84, 0x88, 0x68, lbl_8036EFBC)
LIST(fn_801EE298, lbl_8038D07C, 0x98, 0x6a, 0x6c, 0x70, 0x74, 0x5e, lbl_8036EFBC)
LIST(fn_801EF2A0, lbl_8038D0D8, 0xc8, 0x76, 0x78, 0x7c, 0x80, 0x64, lbl_8036EFBC)
LIST(fn_801FF064, lbl_8038DD98, 0x128, 0x8e, 0x90, 0x94, 0x98, 0x70, lbl_8036F03C + 0x2a2)
}
