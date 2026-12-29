#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {

/* std::list<T*>::sort and merge, one copy per comparison (key byte in the pointed-to struct). */
#if TARGET_PC
typedef struct LNode { FE10_P32(struct LNode) prev; FE10_P32(struct LNode) next; FE10_P32(s8) val; } LNode;
#else
typedef struct LNode { struct LNode* prev; struct LNode* next; s8* val; } LNode;
#endif
#if TARGET_PC
typedef struct LList { u32 n; FE10_P32(LNode) last; FE10_P32(LNode) first; } LList;
#else
typedef struct LList { u32 n; LNode* last; LNode* first; } LList;
#endif
struct Cmp { Cmp() {} Cmp(const Cmp& o) : c(o.c) {} char c; };
extern void fn_80079210(void*);
extern void listMergeBySignedId(LList* a, LList* b, Cmp c);
extern void listSortBySignedId(LList* l, Cmp c);
extern void listSortBySlotThenByte3(LList* l, Cmp c);
extern void listMergeBySlotThenByte3(LList* a, LList* b, Cmp c);
extern void listSortByByteAt3(LList* l, Cmp c);
extern void listMergeByByteAt3(LList* a, LList* b, Cmp c);

static inline void Sw(LNode*& x, LNode*& y) { LNode* t = x; x = y; y = t; }
static inline LNode* End(LList* l) { return (LNode*)&l->last; }

#define KEYA(p) ((p)[0])
#define LT1(a, b) (KEYA(a) < KEYA(b))
#define LT3(a, b) ((a)[3] < (b)[3])
static inline BOOL LT2(s8* a, s8* b) { if (a[1] == b[1]) return a[3] < b[3]; return a[1] < b[1]; }
void listSortBySignedId(LList* l, Cmp c) {
    switch (l->n) {
    case 0: case 1: goto done;
    case 2: {
        LNode* a = l->first;
        LNode* b = a->next;
        if (LT1(b->val, a->val)) {
#if TARGET_PC
            Sw(fe10_ref(a->prev), fe10_ref(a->next));
#else
            Sw(a->prev, a->next);
#endif
#if TARGET_PC
            Sw(fe10_ref(b->prev), fe10_ref(b->next));
#else
            Sw(b->prev, b->next);
#endif
#if TARGET_PC
            Sw(fe10_ref(l->last), fe10_ref(l->first));
#else
            Sw(l->last, l->first);
#endif
        }
        return;
    }
    }
    {
    u32 half;
    LNode* s;
    LNode* m;
    u32 i;
    u32 rest;
    LList t;
    half = l->n >> 1;
    m = l->first;
    for (i = half; i != 0; i--) m = m->next;
    s = End(&t);
    t.n = 0;
    t.first = s;
    t.last = s;
    rest = l->n - half;
    if (rest != 0) {
        if (&t != l) {
            l->n -= rest;
            t.n += rest;
        }
        {
        LNode* e = l->last;
        m->prev->next = e->next;
        e->next->prev = m->prev;
        t.last->next = m;
        m->prev = t.last;
        t.last = e;
        e->next = s;
        }
    }
    listSortBySignedId(l, c);
    listSortBySignedId(&t, c);
    listMergeBySignedId(l, &t, c);
    {
    LNode* e;
    LNode* q = t.first;
    e = End(&t);
    if (q != e) {
        LNode* l1 = t.last;
        q->prev->next = l1->next;
        l1->next->prev = q->prev;
        while (q != e) {
            LNode* x = q;
            q = q->next;
            fn_80079210(x);
            t.n--;
        }
    }
    }
    }
done: ;
}

void listSortByByteAt3(LList* l, Cmp c) {
    switch (l->n) {
    case 0: case 1: goto done;
    case 2: {
        LNode* a = l->first;
        LNode* b = a->next;
        if (LT3(b->val, a->val)) {
#if TARGET_PC
            Sw(fe10_ref(a->prev), fe10_ref(a->next));
#else
            Sw(a->prev, a->next);
#endif
#if TARGET_PC
            Sw(fe10_ref(b->prev), fe10_ref(b->next));
#else
            Sw(b->prev, b->next);
#endif
#if TARGET_PC
            Sw(fe10_ref(l->last), fe10_ref(l->first));
#else
            Sw(l->last, l->first);
#endif
        }
        return;
    }
    }
    {
    u32 half;
    LNode* s;
    LNode* m;
    u32 i;
    u32 rest;
    LList t;
    half = l->n >> 1;
    m = l->first;
    for (i = half; i != 0; i--) m = m->next;
    s = End(&t);
    t.n = 0;
    t.first = s;
    t.last = s;
    rest = l->n - half;
    if (rest != 0) {
        if (&t != l) {
            l->n -= rest;
            t.n += rest;
        }
        {
        LNode* e = l->last;
        m->prev->next = e->next;
        e->next->prev = m->prev;
        t.last->next = m;
        m->prev = t.last;
        t.last = e;
        e->next = s;
        }
    }
    listSortByByteAt3(l, c);
    listSortByByteAt3(&t, c);
    listMergeByByteAt3(l, &t, c);
    {
    LNode* e;
    LNode* q = t.first;
    e = End(&t);
    if (q != e) {
        LNode* l1 = t.last;
        q->prev->next = l1->next;
        l1->next->prev = q->prev;
        while (q != e) {
            LNode* x = q;
            q = q->next;
            fn_80079210(x);
            t.n--;
        }
    }
    }
    }
done: ;
}

void listSortBySlotThenByte3(LList* l, Cmp c) {
    switch (l->n) {
    case 0: case 1: goto done;
    case 2: {
        LNode* a = l->first;
        LNode* b = a->next;
        if (LT2((s8*)b->val, (s8*)a->val)) {
#if TARGET_PC
            Sw(fe10_ref(a->prev), fe10_ref(a->next));
#else
            Sw(a->prev, a->next);
#endif
#if TARGET_PC
            Sw(fe10_ref(b->prev), fe10_ref(b->next));
#else
            Sw(b->prev, b->next);
#endif
#if TARGET_PC
            Sw(fe10_ref(l->last), fe10_ref(l->first));
#else
            Sw(l->last, l->first);
#endif
        }
        return;
    }
    }
    {
    u32 half;
    LNode* s;
    LNode* m;
    u32 i;
    u32 rest;
    LList t;
    half = l->n >> 1;
    m = l->first;
    for (i = half; i != 0; i--) m = m->next;
    s = End(&t);
    t.n = 0;
    t.first = s;
    t.last = s;
    rest = l->n - half;
    if (rest != 0) {
        if (&t != l) {
            l->n -= rest;
            t.n += rest;
        }
        {
        LNode* e = l->last;
        m->prev->next = e->next;
        e->next->prev = m->prev;
        t.last->next = m;
        m->prev = t.last;
        t.last = e;
        e->next = s;
        }
    }
    listSortBySlotThenByte3(l, c);
    listSortBySlotThenByte3(&t, c);
    listMergeBySlotThenByte3(l, &t, c);
    {
    LNode* e;
    LNode* q = t.first;
    e = End(&t);
    if (q != e) {
        LNode* l1 = t.last;
        q->prev->next = l1->next;
        l1->next->prev = q->prev;
        while (q != e) {
            LNode* x = q;
            q = q->next;
            fn_80079210(x);
            t.n--;
        }
    }
    }
    }
done: ;
}

}
