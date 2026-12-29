#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
extern "C" {
extern char lbl_8038DE28[];
extern char lbl_8038D1E0[];
extern char lbl_8038D1C4[];
extern char lbl_8038D1A8[];
extern char lbl_8038CB48[];
extern char lbl_8038CB68[];
extern char lbl_8038CB88[];
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
f32 easeValue(int, f32, f32, f32, f32);

/* List insert: the guard holds the list and node; the value goes through the guard's node. */
#if TARGET_PC
typedef struct LN2 { FE10_P32(struct LN2) prev; FE10_P32(struct LN2) next; int a, b; } LN2;
#else
typedef struct LN2 { struct LN2* prev; struct LN2* next; int a, b; } LN2;
#endif
#if TARGET_PC
typedef struct RL2 { int size; FE10_P32(LN2) prev; FE10_P32(LN2) next; } RL2;
#else
typedef struct RL2 { int size; LN2* prev; LN2* next; } RL2;
#endif
#if TARGET_PC
/* Host: clang requires C++ linkage for templates (the file is inside extern "C") */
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
/* MWCC emits an out-of-line weak copy of the guard destructor even when every use is inlined, with the
   force_active flag of the place it is instantiated; generated TUs run under force_active on, so MWLD
   would keep that copy (0x60 bytes). Instantiated here under force_active off, the link strips it. */
#pragma push
#pragma force_active off
template class Gd<RL2, LN2>;
template class Gd<RList, LNode>;
#pragma pop
#endif
struct V2 { int a, b; };
#if TARGET_PC
class LW {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    int v08() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08); } int v0C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C); } int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } int v14() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x14); } int v18() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x18); } int v1C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x1C); }
    int v20() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20); } int v24() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x24); } int v28() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x28); } int v2C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x2C); } int v30() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x30); } int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    int v38() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x38); } int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); } int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); } int v44(int a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44, a0); }
};
#else
class LW {
public:
    virtual int v08(); virtual int v0C(); virtual int v10(); virtual int v14(); virtual int v18(); virtual int v1C();
    virtual int v20(); virtual int v24(); virtual int v28(); virtual int v2C(); virtual int v30(); virtual int v34();
    virtual int v38(); virtual int v3C(); virtual int v40(); virtual int v44();
};
#endif
#if TARGET_PC
#define V44(o, a) (o)->v44(a) /* the method reads the item, still in r4 on the Wii */
#else
#define V44(o, a) (o)->v44()
#endif
#define INS2(fn, base, nmax, str) \
typedef struct LW##fn { u8 pad[base]; RL2 l[1]; } LW##fn; \
static inline LN2* al##fn(void) { \
    LN2* n = (LN2*)fn_80079150(0x10); \
    if (n == NULL) { \
        fn_80290B48(__files + 0xa0, str); \
        fn_80291BD0(); \
    } \
    return n; \
} \
static inline void ins##fn(RL2* l, LN2* const& e, const V2& v) { \
    LN2* n = al##fn(); \
    Gd<RL2, LN2> g; \
    g.list = (RL2*)&l->prev; \
    g.node = n; \
    { \
        V2* p = (V2*)&g.node->a; \
        if (p != NULL) { \
            p->a = v.a; \
            p->b = v.b; \
        } \
    } \
    g.node = NULL; \
    e->prev->next = n; \
    n->prev = e->prev; \
    e->prev = n; \
    n->next = e; \
    l->size++; \
} \
void fn(LW* o, int a, int b) { \
    int k; \
    k = V44(o, a); \
    if (k != nmax) { \
        V2 v; \
        RL2* l = &((LW##fn*)o)->l[k]; \
        LN2* e = (LN2*)&l->prev; \
        v.a = a; \
        v.b = b; \
        ins##fn(l, e, v); \
    } \
}
#pragma use_lmw_stmw on
INS2(fn_801ED010, 0x88, 9, lbl_8038D1E0)
INS2(fn_801EE018, 0x74, 4, lbl_8038D1C4)
INS2(fn_801EF020, 0x80, 7, lbl_8038D1A8)
INS2(fn_801FE938, 0x98, 0xd, lbl_8038DE28)
#pragma use_lmw_stmw off

static inline void rPush(RList* l, LNode* const& e, RObj* c) {
    LNode* n = nodeAlloc();
    Gd<RList, LNode> g;
    g.list = (RList*)&l->prev;
    g.node = n;
    {
#if TARGET_PC
        ptr32<RObj>* p = &g.node->val;
#else
        RObj** p = &g.node->val;
#endif
        if (p != NULL) {
            *p = c;
        }
    }
    g.node = NULL;
    e->prev->next = n;
    n->prev = e->prev;
    e->prev = n;
    n->next = e;
    l->size++;
}
static inline void rAdd(RList* l, RObj* c) {
    if (c != NULL) {
        LNode* n = listFind(l, c);
        LNode* e = (LNode*)&l->prev;
        if (n == e) {
            rPush(l, e, c);
            if (c != NULL) {
                c->rc++;
            }
        }
    }
}
typedef struct Seq { u8 pad[0x28]; s16 x28; u8 p2a[6]; u8 x30; u8 p31[3]; RList list; int x40; } Seq;
void uiSlideTaskInsertEntry(Seq* o, RObj* c) {
    rAdd(&o->list, c);
}

void uiSlideTaskMoveEntryToEnd(Seq* o, RObj* c) {
    if (c != NULL) {
        LNode* n = listFind(&o->list, c);
        if (n != (LNode*)&o->list.prev) {
            n->prev->next = n->next;
            n->next->prev = n->prev;
            fn_80079210(n);
            o->list.size--;
            {
                LNode* e = (LNode*)&o->list.prev;
                rPush(&o->list, e, c);
            }
        }
    }
}

#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct WC { FE10_P32(void) vt; int rc; u8 p8[2]; s16 xa, xc; u8 pe[0x1a - 0xe]; s16 x1a, x1c; u8 p1e[0x3c - 0x1e]; FE10_P32(struct WC) x3c; int x40; RList l44; } WC;
#else
typedef struct WC { void* vt; int rc; u8 p8[2]; s16 xa, xc; u8 pe[0x1a - 0xe]; s16 x1a, x1c; u8 p1e[0x3c - 0x1e]; struct WC* x3c; int x40; RList l44; } WC;
#endif
typedef struct PtS { s16 x, y; } PtS;


#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct WT { FE10_P32(void) vt; int rc; u8 p8[2]; s16 xa, xc, xe, x10; u8 p12[0x28 - 0x12]; s16 x28; u8 p2a[6]; f32 x30, x34; } WT;
#else
typedef struct WT { void* vt; int rc; u8 p8[2]; s16 xa, xc, xe, x10; u8 p12[0x28 - 0x12]; s16 x28; u8 p2a[6]; f32 x30, x34; } WT;
#endif
typedef struct Tw {
    u8 pad[0x28];
    s16 x28;
    u8 p2a[6];
    u8 x30;
    u8 p31[3];
    RList list;
    s16 x40, x42;
    u16 x44, x46;
    int x48;
} Tw;
static inline void twInit(Tw* p) {
    if (p != NULL) {
        LNode* e;
        p->x30 = 0;
        e = (LNode*)&p->list.prev;
        p->list.size = 0;
        p->list.next = e;
        p->list.prev = e;
    }
}
static inline WT* twBack(Tw* p) {
    return p->list.size != 0 ? (WT*)p->list.prev->val : NULL;
}
typedef struct Fd {
    u8 pad[0x28];
    s16 x28;
    u8 p2a[6];
    u8 x30;
    u8 p31[3];
    RList list;
    int x40;
} Fd;
#define FADE(fn, cls, mode) \
Fd* fn(void* parent, RObj* w, int block) { \
    Fd* p; \
    f32 r; \
    if (block) { \
        p = (Fd*)spriteCreateActive(cls, parent); \
    } else { \
        p = (Fd*)procCreate(cls, parent); \
    } \
    twInit((Tw*)p); \
    rAdd(&p->list, w); \
    p->x28 = ((WT*)w)->x28; \
    p->x40 = mode; \
    { \
        f32 b; \
        f32 a; \
        a = twBack((Tw*)p)->x28 + 1; \
        b = p->x28 + 1; \
        switch (p->x40) { \
        case 0: \
            r = 1.0f / a * (a - b); \
            break; \
        case 1: \
            r = 1.0f / a * b; \
            break; \
        } \
    } \
    twBack((Tw*)p)->x30 = r; \
    return p; \
}
FADE(uiFadeTaskCreate, lbl_8038CB68, 0)
FADE(uiFadeTaskCreateOut, lbl_8038CB68, 1)
}
