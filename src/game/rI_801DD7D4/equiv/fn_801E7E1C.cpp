#include "game/names.h"
/* symcheck: r21 review, flag was an artefact. uiItemGridDraw: (a) `__ptmf_scall` is fn_8028C178 (helper name). See
   docs/SCHED_REVIEW.md. */
/* WIP (round 19): by inspection this is `sched` level (one `extsh` one slot late, nothing else), but
   tools/check_regs.py prints `other`: its sched test cannot match the `bl __ptmf_scall` (fn_8028C178,
   not in symbols.txt) against the original call. Tool says: class `other`, 301 of 301 instructions, complete and believed correct. Same body as eduSkillListDraw with the fields 4 bytes earlier and the entry value in a local. Left: one
   `extsh r4,r31` ((s16)rows for the last-row limit) is scheduled one slot later than in the original
   (after the `srawi` of the first-row value instead of before it). About 15 spellings tried. */
/* uiItemGridDraw: draw of a scrolling multi-column list (std::list of entries, `cols` per row): eases the
   scroll offset to 0, advances the iterator to the first visible entry, draws every visible cell through
   v50/v54, updates the scroll bar child and then forwards the draw to every child widget
   (std::for_each with a bound member function). */
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
extern "C" {
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
#if TARGET_PC
FE10_PROTO void gfxSetStateCallback(ptr32<const void>, ptr32<const void>);
#else
void gfxSetStateCallback(void*, void*);
#endif
void gfxClearStateCallback(void);
u32* uiNodeMapPoint(void*, s16*, s16*);
void uiWindowApplyScissor(void* p, void* arg);
}
#if TARGET_PC
typedef struct LN { FE10_P32(struct LN) prev; FE10_P32(struct LN) next; int val; } LN;
#else
typedef struct LN { struct LN* prev; struct LN* next; int val; } LN;
#endif
typedef void (RObj::*MF)(void*);
#if TARGET_PC
typedef struct FnT { MF f; FE10_P32(void) arg; } FnT;
#else
typedef struct FnT { MF f; void* arg; } FnT;
#endif
extern "C" MF lbl_8038CC90;
struct Child { u8 pad[0x40]; s16 x40, x42, x44; };
#if TARGET_PC
class GL { public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18(void* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18, a0); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); } int v48() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x48); } int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
    int v50(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50, a0); } int v54(int a0, int a1, int a2, int a3, int a4) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54, a0, a1, a2, a3, a4); } int v58() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x58); } int v5C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x5C); }
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; FE10_P32(void) parent; int a40; FE10_P32(LNode) a44; FE10_P32(LNode) a48; FE10_P32(Child) a4c; u8 p50[0xa]; s16 top; s16 cols; s16 rowH;
    f32 scroll; s16 sc; s16 r0, r1, r2, r3; u8 p72[2]; u32 count; FE10_P32(LN) lprev; FE10_P32(LN) lnext;
};
#else
class GL { public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(void*); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44(); virtual int v48(); virtual int v4C();
    virtual int v50(int); virtual int v54(int, int, int, int, int); virtual int v58(); virtual int v5C();
    int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26, a28; u8 p2a[2];
    f32 sx, sy, sz; u32 flags; void* parent; int a40; LNode* a44; LNode* a48; Child* a4c; u8 p50[0xa]; s16 top; s16 cols; s16 rowH;
    f32 scroll; s16 sc; s16 r0, r1, r2, r3; u8 p72[2]; u32 count; LN* lprev; LN* lnext;
};
#endif
static inline void setR(GL* o, s16 a, s16 b, s16 c, s16 d) { o->r0 = a; o->r1 = b; o->r2 = c; o->r3 = d; }
static inline void setC(Child* k, s16 a, s16 b, s16 c) { k->x40 = a; k->x42 = b; k->x44 = c; }
static inline LN* adv(LN* it, s16 n) {
    if (n >= 0) {
        for (; n > 0; n--) it = it->next;
    } else {
        for (; n < 0; n++) it = it->prev;
    }
    return it;
}
static inline int sgn(s16 v) { if (v < 0) return -1; return v > 0; }
static inline FnT forEach(LNode*& n, LNode* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
    return f;
}
extern "C" void uiItemGridDraw(GL* o, void* c) {
    int rows;
    s16 cols;
    s16 rowH;
    int t;
    int yo;
    int x;
    LN* it;
    s16 idx;
    s16 row;
    s16 end;
    s16 y;
    s16 col;
    s16 cw;
    s16 s;
    int e;
    int cwi;
    LNode* n;
    LNode* sent;
    o->v5C();
    o->v18(c);
    setR(o, 0, 0, o->ix1 - o->ix0, o->iy1 - o->iy0);
    uiNodeMapPoint(o, &o->r0, &o->r0);
    uiNodeMapPoint(o, &o->r2, &o->r2);
    gfxStateBegin();
    gfxSetStateCallback(uiWindowApplyScissor, &o->r0);
    gfxStateEnd();
    cols = o->cols;
    rows = o->v4C();
    idx = o->top * o->cols;
    cwi = o->v44();
    rowH = o->rowH;
    t = (int)o->scroll;
    o->sc = t;
    if (o->scroll < 0.0f) {
        o->scroll += rowH * 0.25f;
        if (o->scroll >= -1.1920929e-07f) o->scroll = 0.0f;
    } else if (o->scroll > 0.0f) {
        o->scroll -= rowH * 0.25f;
        if (o->scroll <= 1.1920929e-07f) o->scroll = 0.0f;
    }
    s = sgn((s16)t);
    if (s > 0 && idx - cols >= 0) idx = idx - cols;
    it = adv(o->lnext, idx);
    e = (s16)rows;
    row = s > 0 ? -1 : 0;
    if (s < 0) e++;
    yo = row * rowH;
    end = e;
    cw = cwi;
    for (; row < end; row++, yo += rowH) {
        y = o->ty + (t + yo);
        x = 0;
        for (col = 0; col < cols; col++) {
            if ((u32)idx >= o->count) goto done;
            s16 xx = x + o->tx;
            int v = it->val;
            o->v54(xx, y, -1, v, o->v50(v));
            it = it->next;
            x += cw;
            idx++;
        }
    }
done:
    gfxStateBegin();
    gfxClearStateCallback();
    gfxStateEnd();
    gfxStateBegin();
    gfxDepthAdd(-2.0f);
    gfxStateEnd();
    setC(o->a4c, rowH * ((cols + o->count - 1) / cols), rows * rowH, rowH * o->top - t);
    {
        FnT ft;
        ft.f = lbl_8038CC90;
        ft.arg = c;
        sent = (LNode*)&o->a44;
        forEach((n = o->a48), sent, ft);
    }
}
