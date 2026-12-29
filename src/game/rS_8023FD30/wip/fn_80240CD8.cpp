#include "game/names.h"
#include "game/rS_8023FD30/types.h"
/* List window draw. */
#if TARGET_PC
class Obj { public: uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C, a0); } };
#else
class Obj { public: virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(void*); };
#endif
#if TARGET_PC
struct LN { FE10_P32(LN) prev; FE10_P32(LN) next; FE10_P32(Obj) val; };
#else
struct LN { LN* prev; LN* next; Obj* val; };
#endif
typedef void (Obj::*MF)(void*);
struct Fn { MF f; void* arg; Fn(MF m, void* a) { f = m; arg = a; } };
struct RectS { s16 a, b, c, d; };
struct Scr { u8 pad[0x40]; s16 a40, a42, a44; };
struct LW;
#if TARGET_PC
class LWV {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18, a0); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34(int a0, s16 a1, void* a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34, a0, a1, a2); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
};
#else
class LWV {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(void*); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(int, s16, void*); virtual void v38();
};
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct LW {
    FE10_P32(void) vt;
    u8 pad04[0x12 - 4];
    s16 v12, v14, v16, v18;
    u8 pad1A[4];
    s16 x, y;
    u8 pad22[0x44 - 0x22];
    FE10_P32(LN) cprev;
    FE10_P32(LN) cnext;
    u8 pad4C[4];
    FE10_P32(Scr) scr;
    u8 v54;
    u8 pad55;
    s16 cursor;
    s16 bx, by;
    s16 top;
    u8 pad5E[2];
    f32 scroll;
    RectS rect;
    u32 count;
    FE10_P32(LN) last;
    FE10_P32(LN) first;
};
#else
struct LW {
    void* vt;
    u8 pad04[0x12 - 4];
    s16 v12, v14, v16, v18;
    u8 pad1A[4];
    s16 x, y;
    u8 pad22[0x44 - 0x22];
    LN* cprev;
    LN* cnext;
    u8 pad4C[4];
    Scr* scr;
    u8 v54;
    u8 pad55;
    s16 cursor;
    s16 bx, by;
    s16 top;
    u8 pad5E[2];
    f32 scroll;
    RectS rect;
    u32 count;
    LN* last;
    LN* first;
};
#endif
extern "C" {
void uiNodeMapPoint(LW*, void*, void*);
void uiWindowApplyScissor(void* p, void* arg);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void (*)(void*, void*), void*);
#endif
void gfxClearStateCallback(void);
}
static inline LN* adv(LN* it, const int& n) { s16 k = n; if ((s16)n >= 0) { for (; k > 0; k--) it = it->next; } else { for (; k < 0; k++) it = it->prev; } return it; }
static inline int gtop(LW* w) { return w->top; }
static inline void setR(Scr* s, s16 a, s16 b, s16 c) { s->a40 = a; s->a42 = b; s->a44 = c; }
static inline int sgn(s16 v) { return v < 0 ? -1 : v > 0; }
#if TARGET_PC
typedef struct FnT { MF f; FE10_P32(void) arg; } FnT;
#else
typedef struct FnT { MF f; void* arg; } FnT;
#endif
static inline FnT forEach(LN* n, LN* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
    return f;
}
extern MF lbl_80390EE8;
extern "C" {
void conversationListDraw(LW* w, void* in) {
    /*P*/
    int off;
    LN* it;
    int i;
    int yy;
    int x;
    int top;
    int end;
/*E*/
    ((LWV*)w)->v38();
    ((LWV*)w)->v18(in);
    s16 hh = w->v18 - w->v14;
    s16 ww = w->v16 - w->v12;
    w->rect.a = 0;
    w->rect.b = 0;
    w->rect.c = ww;
    w->rect.d = hh;
    uiNodeMapPoint(w, &w->rect, &w->rect);
    uiNodeMapPoint(w, &w->rect.c, &w->rect.c);
    gfxStateBegin();
    gfxDepthAdd(-1.0f);
    gfxSetStateCallback(uiWindowApplyScissor, &w->rect);
    gfxStateEnd();
    off = (int)((const LW*)w)->scroll;
    top = gtop(w);
    if (w->scroll < 0.0f) {
        w->scroll += 7.5f;
        if (w->scroll >= -0.00000011920929f) w->scroll = 0.0f;
    } else if (w->scroll > 0.0f) {
        w->scroll -= 7.5f;
        if (w->scroll <= 0.00000011920929f) w->scroll = 0.0f;
    }
    s16 sg = sgn(off); if (sg > 0 && top >= 0) top = (s16)(top - 1);
    it = adv(w->first, (s16)top);
    i = (-sg & ~sg) >> 31; end = (s16)(7 + ((u32)sg >> 31));
    x = w->x;
    yy = (s16)off + i * 0x1E;
    for (; (s16)i < end; i++) {
        if ((s16)top >= w->count) break;
        ((LWV*)w)->v34(x, yy + w->y, it->val);
        it = it->next;
        yy += 0x1E;
        top++;
    }
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    setR(w->scr, w->count * 0x1E, 0xD2, w->top * 0x1E - off);
    {
        FnT f;
        f.f = lbl_80390EE8;
        f.arg = in;
        forEach(w->cnext, (LN*)&w->cprev, f);
    }
}
}
