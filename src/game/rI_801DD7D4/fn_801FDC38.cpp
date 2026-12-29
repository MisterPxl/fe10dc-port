#include "game/names.h"
/* std::list<T*>::sort with a three-level comparator (u16 key, then a byte, then the pointer).
   Four identical instantiations. The merge step is a separate function in each (see the
   near-miss note in NOTES_round7_a.md). Round 7. */
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off
extern "C" {
void fn_80079210(void*);
typedef struct SKey { u8 pad[0xe]; u16 xe; } SKey;
#if TARGET_PC
typedef struct SVal { FE10_P32(SKey) k; u8 x4; } SVal;
#else
typedef struct SVal { SKey* k; u8 x4; } SVal;
#endif
#if TARGET_PC
typedef struct SN { FE10_P32(struct SN) prev; FE10_P32(struct SN) next; FE10_P32(SVal) val; } SN;
#else
typedef struct SN { struct SN* prev; struct SN* next; SVal* val; } SN;
#endif
#if TARGET_PC
typedef struct SL { unsigned int size; FE10_P32(SN) prev; FE10_P32(SN) next; } SL;
#else
typedef struct SL { unsigned int size; SN* prev; SN* next; } SL;
#endif
struct SCmp { char c; };

static inline BOOL sLess(SVal* a, SVal* b) {
    u16 ae = a->k->xe;
    if (ae == b->k->xe) {
        if (a->x4 != b->x4) return a->x4 < b->x4;
        return b > a;
    }
    return ae < b->k->xe;
}
static inline void swp(SN*& a, SN*& b) { SN* t = a; a = b; b = t; }
#if TARGET_PC
static inline void swp(ptr32<SN>& a, ptr32<SN>& b) { uint32_t t = a.v; a.v = b.v; b.v = t; }
#endif
static inline void adv(SN*& it, unsigned int h) {
    for (unsigned int i = h; i != 0; i--) it = it->next;
}
static inline void sClear(SL* t) {
    SN* f = t->next;
    SN* e = (SN*)&t->prev;
    if (f != e) {
        SN* b = t->prev;
        f->prev->next = b->next;
        b->next->prev = f->prev;
        while (f != e) {
            SN* d = f;
            f = f->next;
            fn_80079210(d);
            t->size--;
        }
    }
}

#define LSORT(fn, merge) \
void merge(SL* l, SL* x, SCmp c); \
void fn(SL* l, SCmp c) { \
    switch (l->size) { \
    case 0: \
    case 1: \
        break; \
    case 2: { \
        SVal* vb; SVal* va; \
        SN* a = l->next; \
        SN* b = a->next; \
        vb = a->val; \
        va = b->val; \
        if (sLess(va, vb)) { \
            swp(a->prev, a->next); \
            swp(b->prev, b->next); \
            swp(l->prev, l->next); \
        } \
        break; \
    } \
    default: { \
        unsigned int h = l->size >> 1; \
        SL t; \
        SN* e; \
        SN* it = l->next; \
        adv(it, h); \
        e = (SN*)&t.prev; \
        t.size = 0; \
        t.next = e; \
        t.prev = e; \
        { \
            unsigned int n = l->size - h; \
            if (n != 0) { \
                if (&t != l) { \
                    l->size -= n; \
                    t.size += n; \
                } \
                SN* last = l->prev; \
                it->prev->next = last->next; \
                last->next->prev = it->prev; \
                t.prev->next = it; \
                it->prev = t.prev; \
                t.prev = last; \
                last->next = e; \
            } \
        } \
        fn(l, c); \
        fn(&t, c); \
        merge(l, &t, c); \
        sClear(&t); \
    } \
    } \
}
LSORT(rowListMergeSort, rowListMerge)
LSORT(sellShopRowListMergeSort, sellShopRowListMergeRuns)
LSORT(shopRowListMergeSort, shopRowListMergeRuns)
LSORT(shopRowListMergeSortSecond, shopRowListMergeRunsSecond)
}
