#include "game/names.h"
/* wip near misses for fn_801E2E00.cpp (whole file kept so declarations stay together):
   uiPointAdd: size 0x40, want 0x38; 12 of 14 words differ
   procBaseWindowFadeBrightnessDraw: 19 of 49 words differ
   procBaseWindowFadeBrightnessDtor: 19 of 109 words differ
*/
#include "game/rI_801DD7D4/types.h"
#pragma auto_inline off

extern "C" {

void fn_80079210(void*);
void* fn_80079150(int);
extern char lbl_8038CAF0[];
extern char lbl_80389464[];
extern char __files[];
int fn_80290B48(void*, const char*, ...);
void fn_80291BD0(void);
f32 easeValue(int, f32, f32, f32, f32);

/* Reference counted UI node with a virtual destructor at +8 */
#if TARGET_PC
class RObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void destroy(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
    int contains(RObj* a0, int a1) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1); }
    RObj* find(int a0, int a1) { return fe10_vcall_vt<RObj*>(this, this->fe10_vt, 0x10, a0, a1); }
    int rc;
};
#else
class RObj {
public:
    virtual void destroy(int);
    virtual int contains(RObj*, int);
    virtual RObj* find(int, int);
    int rc;
};
#endif
#if TARGET_PC
typedef struct LNode {
    FE10_P32(struct LNode) prev;
    FE10_P32(struct LNode) next;
    FE10_P32(RObj) val;
} LNode;
#else
typedef struct LNode {
    struct LNode* prev;
    struct LNode* next;
    RObj* val;
} LNode;
#endif
/* std::list-style container: size + sentinel */
#if TARGET_PC
typedef struct RList {
    int size;
    FE10_P32(LNode) prev;
    FE10_P32(LNode) next;
} RList;
#else
typedef struct RList {
    int size;
    LNode* prev;
    LNode* next;
} RList;
#endif

static inline void rRelease(RObj* o) {
    if (o != NULL) {
        if (--o->rc == 0) {
            if (o != NULL) {
                o->destroy(1);
            }
        }
    }
}

static inline void listPopBack(RList* l) {
    LNode* n = l->prev;
    n->prev->next = n->next;
    n->next->prev = n->prev;
    fn_80079210(n);
    l->size--;
}

static inline void listClear(RList* l) {
    while (l->size != 0) {
        rRelease(l->prev->val);
        listPopBack(l);
    }
}

static inline void listFreeAll(RList* l) {
    if (l != NULL) {
        if (l != NULL) {
            if (l != NULL) {
                LNode* p = l->next;
                LNode* e = (LNode*)&l->prev;
                if (p != e) {
                    LNode* last = e->prev;
                    p->prev->next = last->next;
                    last->next->prev = p->prev;
                    while (p != e) {
                        LNode* t = p;
                        p = p->next;
                        fn_80079210(t);
                        l->size--;
                    }
                }
            }
        }
    }
}

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct Group {
    FE10_P32(void) vt;
    u8 pad4[0x3c - 4];
    FE10_P32(struct Group) parent;
    RList list;
} Group;
#else
typedef struct Group {
    void* vt;
    u8 pad4[0x3c - 4];
    struct Group* parent;
    RList list;
} Group;
#endif

void* uiListWindowDtor(Group* o, int del) {
    if (o != NULL) {
        o->vt = lbl_8038CAF0;
        listClear(&o->list);
        listFreeAll(&o->list);
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}

#pragma use_lmw_stmw on
int uiWindowRemoveChild(Group* o, RObj* child, int rec) {
    LNode* n;
    LNode* e;
    int found;
    if (child == NULL) {
        return 1;
    }
    n = o->list.next;
    e = (LNode*)&o->list.prev;
    found = 0;
    for (; n != e; n = n->next) {
        RObj* c = n->val;
        if (c == child) {
            ((Group*)child)->parent = NULL;
            n->prev->next = n->next;
            n->next->prev = n->prev;
            fn_80079210(n);
            o->list.size--;
            rRelease(child);
            found = 1;
            break;
        }
        if (rec != 0 && c->contains(child, rec)) {
            found = 1;
            break;
        }
    }
    return found;
}
#pragma use_lmw_stmw off

typedef struct Pt { s16 x, y; } Pt;

typedef struct UPt { u16 x, y; } UPt;
u32 uiPointAdd(UPt* a, Pt* b) {
    Pt t;
    UPt c = *a;
    t.x = (s16)c.x + b->x;
    t.y = (s16)c.y + b->y;
    return *(u32*)&t;
}

#if TARGET_PC
typedef struct Node { u8 pad[0x2c]; f32 x2c, x30, x34; u8 pad38[4]; FE10_P32(struct Node) parent; } Node;
#else
typedef struct Node { u8 pad[0x2c]; f32 x2c, x30, x34; u8 pad38[4]; struct Node* parent; } Node;
#endif

#pragma push
#pragma inline_depth(3)
#pragma auto_inline on
f32 uiWindowChainScaleX(Node* o) {
    f32 v = o->x2c;
    if (o->parent != NULL) {
        v *= uiWindowChainScaleX(o->parent);
    }
    return v;
}
f32 uiWindowChainAlpha(Node* o) {
    f32 v = o->x30;
    if (o->parent != NULL) {
        v *= uiWindowChainAlpha(o->parent);
    }
    return v;
}
f32 uiWindowChainBrightness(Node* o) {
    f32 v = o->x34;
    if (o->parent != NULL) {
        v *= uiWindowChainBrightness(o->parent);
    }
    return v;
}
#pragma pop

typedef struct Target { u8 pad[0x28]; s16 x28; u8 pad2a[6]; f32 x30; f32 x34; } Target;
#if TARGET_PC
typedef struct TNode { FE10_P32(struct TNode) prev; FE10_P32(struct TNode) next; FE10_P32(Target) val; } TNode;
#else
typedef struct TNode { struct TNode* prev; struct TNode* next; Target* val; } TNode;
#endif
typedef struct Anim {
    u8 pad[0x28];
    s16 x28;
    u8 pad2a[6];
    u8 x30;
    u8 pad31[3];
    RList list;
    union { int mode; f32 from; };
    f32 to;
} Anim;

static inline Target* animBack(Anim* o) {
    return o->list.size != 0 ? (Target*)o->list.prev->val : NULL;
}

void procBaseWindowFadeUpdate(Anim* o) {
    f32 t, m, n;
    n = animBack(o)->x28 + 1;
    m = o->x28 + 1;
    switch (o->mode) {
    case 0:
        t = (1.0f / n) * (n - m);
        break;
    case 1:
        t = (1.0f / n) * m;
        break;
    }
    animBack(o)->x30 = t;
}

static inline f32 animT(Anim* o) {
    f32 n, m;
    n = animBack(o)->x28 + 1;
    m = o->x28 + 1;
    return easeValue(0, o->from, o->to, (1.0f / n) * (n - m), 1.0f);
}

void procBaseWindowFadeBrightnessDraw(Anim* o) {
    f32 t = animT(o);
    animBack(o)->x34 = t;
}

static inline void animClear(Anim* o) {
    listClear(&o->list);
    listFreeAll(&o->list);
}

void procBaseWindowFadeBrightnessDtor(Anim* o) {
    f32 t = animT(o);
    animBack(o)->x34 = t;
    if (o != NULL) {
        if (o != NULL) {
            animClear(o);
        }
    }
}

void uiWindowTaskInit(Anim* o) {
    LNode* e = (LNode*)&o->list.prev;
    o->x30 = 0;
    o->list.size = 0;
    o->list.next = e;
    o->list.prev = e;
}

void* uiWindowTaskDestroy(Anim* o, int del) {
    if (o != NULL) {
        animClear(o);
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}

}
