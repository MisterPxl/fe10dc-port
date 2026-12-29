#include "game/names.h"
/* EXACT (round 23a): uiWindowFindChildById, from equiv/fn_801E31D4.cpp; the widget parameter is const W* (cast back inside), which schedules the list load into the prologue */
/* uiWindowFindChildById (0xF4): find a child widget by id, searching the child list (header at +0x40) back to front;
 * with `deep` set, each child's own find (vtable +0x10) is tried too. uiWindowFindChildById and uiTaskWindowFindById are the
 * same template code for two list offsets (+0x40 and +0x34).
 * Class `sched` (round 20). Moved instructions (read with tools/equiv/dd.py): the load of the list head
 * (`lwz r31,0x48(r3)`-style) and the load of rbegin()'s uninitialised scratch word are scheduled a few
 * instructions later in the prologue; both still precede every store and r3's reuse keeps its order.
 * Harmless.
 * RIt is MSL's reverse_iterator, which carries a scratch iterator (tmp) in front of the wrapped one;
 * operator* does tmp = current; --tmp. The scratch word is copied uninitialised, as in the original.
 * The copies flow outwards through return values (rbegin() temp -> returned temp -> `it`), which is what
 * gives the ascending stack slots. A port should use std::list::reverse_iterator. */
#include "game/rI_801DD7D4/types.h"
struct RObj;
#if TARGET_PC
struct LNode { FE10_P32(LNode) prev; FE10_P32(LNode) next; FE10_P32(RObj) val; };
#else
struct LNode { LNode* prev; LNode* next; RObj* val; };
#endif
#if TARGET_PC
struct RObj {
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    int contains(RObj* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); }
    RObj* find(int a0, int a1) { return fe10_vcall_vt<RObj*>(this, this->fe10_vt, 0x10, a0, a1); }
    int rc; s16 id;
};
#else
struct RObj {
    virtual void destroy(int);
    virtual int contains(RObj*, int);
    virtual RObj* find(int, int);
    int rc; s16 id;
};
#endif
#if TARGET_PC
struct It { FE10_P32(LNode) p; };
#else
struct It { LNode* p; };
#endif
/* MSL reverse_iterator: a scratch iterator in front of the wrapped one. */
struct RIt {
    It tmp; It cur;
    RIt() {}
    explicit RIt(It i) { cur = i; }
    
    
    RObj* operator*() { tmp = cur; tmp.p = tmp.p->prev; return tmp.p->val; }
    RIt& operator++() { cur.p = cur.p->prev; return *this; }
};
static inline bool ne(const RIt& a, const RIt& b) { return a.cur.p != b.cur.p; }
#if TARGET_PC
struct RList { int size; FE10_P32(LNode) prev; FE10_P32(LNode) next; };
#else
struct RList { int size; LNode* prev; LNode* next; };
#endif
struct W { u8 p[0x40]; RList list; };
static inline RIt rbegin(W* w) { It i; i.p = (LNode*)&w->list.prev; return RIt(i); }
static inline RIt rend(W* w) { It i; i.p = w->list.next; return RIt(i); }
extern "C" RObj* uiWindowFindChildById(const W* wc, int id, int deep) { W* w = (W*)wc;
    RObj* r = NULL;
    RIt it = rbegin(w); RIt e = rend(w);
    for (; ne(it, e); ++it) {
        if (id == (*it)->id) { r = *it; break; }
        if (deep) {
            r = (*it)->find(id, deep);
            if (r) break;
        }
    }
    return r;
}
