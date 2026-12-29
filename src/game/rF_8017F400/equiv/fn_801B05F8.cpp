#include "game/names.h"
/* r19: copied from wip/fn_801B05F8.cpp; `sched` level (same instructions per basic block, order differs). */
/* near miss: tutorialMenuInit, 3 words: scheduling of the list store vs lis/addi of __files before the loop. tutorialMenuTearDown in this file is matched in ../fn_801B0850.cpp. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
/* picture list setup and teardown */
#if TARGET_PC
struct LNode { FE10_P32(LNode) prev; FE10_P32(LNode) next; FE10_P32(void) val; };
struct PList { int size; FE10_P32(LNode) last; FE10_P32(LNode) first; };
#else
struct LNode { LNode* prev; LNode* next; void* val; };
struct PList { int size; LNode* last; LNode* first; };
#endif
#if TARGET_PC   /* the sorts (listSortBySignedId..) take Cmp, which has a copy ctor: passed by address on arm64 */
struct E { E() {} E(const E& o) : c(o.c) {} char c; };
#else
struct E { E() {} char c; };
#endif
struct VPad { u8 pad[0x28]; };
#if TARGET_PC
class VWin : public VPad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14, a0); }
};
#else
class VWin : public VPad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10();
    virtual void destroy(int);
};
#endif
#if TARGET_PC
typedef struct LData {
    FE10_P32(void) res; FE10_P32(void) x4; FE10_P32(void) x8; FE10_P32(void) xC; FE10_P32(void) x10; FE10_P32(VWin) x14; FE10_P32(PList) list; int x1C; int x20; int x24;
} LData;
#else
typedef struct LData {
    void* res; void* x4; void* x8; void* xC; void* x10; VWin* x14; PList* list; int x1C; int x20; int x24;
} LData;
#endif
extern void fn_80079210(void*);
#if TARGET_PC
extern "C++" {
template <class L, class N> class Gd {
public:
    L* list;
    N* node;
    ~Gd() { if (node != NULL) fn_80079210(node); }
};
}
#else
template <class L, class N> class Gd {
public:
    L* list;
    N* node;
    ~Gd() { if (node != NULL) fn_80079210(node); }
};
#endif
extern LData* lbl_804CB9BC;
extern void* lbl_804CB9B8;
extern char lbl_8036DCE0[];
extern char lbl_80389464[];
extern char lbl_804CA798[8];
extern char __files[];
extern void* residentDataFindByName(const char*);
extern void* fn_80079150(int);
extern void fn_80079210(void*);
extern int fn_80290B48(void*, const char*, ...);
extern void fn_80291BD0(void);
extern void listSortBySignedId(void* p, E e);
extern void listSortBySlotThenByte3(void* p, E e);
extern void listSortByByteAt3(void* p, E e);
extern void* heapAllocActive(u32, const char*, int);
extern void* scrollbarCtor(void*);
extern void scrollbarSetRect(VWin*, int, int, int);
extern void scrollbarArrowsReplace(VWin*, int);
extern void scrollbarSetTotalRows(VWin*, int);
extern void scrollbarSetPageRows(VWin*, int);
extern void scrollbarSetDepth(VWin*, f32);
extern void procAutoSpawn(void*, void*);
extern void tutorialMenuDraw(void);
extern void residentFileReleaseRef(void*);
extern void tplRelease(void*);

static inline LNode* NewNode(void) {
    LNode* n = (LNode*)fn_80079150(0xC);
    if (n == NULL) {
        fn_80290B48(__files + 0xA0, lbl_80389464);
        fn_80291BD0();
    }
    return n;
}
static inline void Push(PList* l, LNode* const& e, void* const& v, LNode*& n) {
    n = (LNode*)fn_80079150(0xC);
    if (n == NULL) {
        fn_80290B48(__files + 0xA0, lbl_80389464);
        fn_80291BD0();
    }
    Gd<PList, LNode> g;
    g.list = (PList*)&l->last;
    g.node = n;
    {
#if TARGET_PC
        ptr32<void>* p = &g.node->val;
#else
        void** p = &g.node->val;
#endif
        if (p != NULL) *p = v;
    }
    g.node = NULL;
    e->prev->next = n;
    n->prev = e->prev;
    e->prev = n;
    n->next = e;
    l->size++;
}

static inline void S0(PList* l) { E t; listSortBySignedId(l, t); }
static inline void S1(PList* l) { E t; listSortBySlotThenByte3(l, t); }
static inline void S2(PList* l) { E t; listSortByByteAt3(l, t); }
static inline void D1(PList* l) { S1(l); }
static inline void D0(PList* l) { S0(l); }
static inline void D00(PList* l) { D0(l); }
static inline void Sort(void) {
    switch (lbl_804CB9BC->x24) {
    case 0: D00(lbl_804CB9BC->list); break;
    case 1: D1(lbl_804CB9BC->list); break;
    case 2: S2(lbl_804CB9BC->list); break;
    }
}
void tutorialMenuInit(void) {
/*P*/
    PList* l;
    LNode* nd;
    LNode* e;
    u32 i;
    u32 n;
    u8* q;
/*E*/
    lbl_804CB9BC->x8 = residentDataFindByName(lbl_8036DCE0);
    lbl_804CB9BC->xC = residentDataFindByName(lbl_8036DCE0 + 0xC);
    lbl_804CB9BC->x10 = residentDataFindByName(lbl_8036DCE0 + 0x19);
    {
        u32* t = (u32*)residentDataFindByName(lbl_8036DCE0 + 0x25);
#if TARGET_PC
        n = fe10_ld32(t);   /* picture list file: big-endian count */
#else
        n = *t;
#endif
        q = (u8*)(t + 1);
    }
    {
        PList* nl = (PList*)fn_80079150(0xC);
        if (nl != NULL) {
            nl->size = 0;
            { LNode* z = (LNode*)&nl->last; nl->first = z; nl->last = z; }
        }
        lbl_804CB9BC->list = nl;
    }
    for (i = 0; i < n; i++) {
        l = lbl_804CB9BC->list;
        e = (LNode*)&l->last;
        void* v = q;
        Push(l, e, v, nd);
        q += 0x18;
    }
    Sort();
    {
        void* m = heapAllocActive(0x2C, lbl_804CA798, 0);
        if (m) m = scrollbarCtor(m);
        lbl_804CB9BC->x14 = (VWin*)m;
    }
    scrollbarSetRect(lbl_804CB9BC->x14, lbl_804CB9BC->x1C + 0x21E, lbl_804CB9BC->x20 + 0x10, 0x11C);
    scrollbarArrowsReplace(lbl_804CB9BC->x14, 1);
    scrollbarSetTotalRows(lbl_804CB9BC->x14, lbl_804CB9BC->list->size << 5);
    scrollbarSetPageRows(lbl_804CB9BC->x14, 0x100);
    scrollbarSetDepth(lbl_804CB9BC->x14, 145.0f);
    procAutoSpawn((void*)tutorialMenuDraw, lbl_804CB9B8);
}

}
