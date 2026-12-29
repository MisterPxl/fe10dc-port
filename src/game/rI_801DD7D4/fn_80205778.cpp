#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off
extern "C" {
extern char lbl_8038EEB0[];
extern char lbl_8038F110[], lbl_8038F194[], lbl_8038F218[], lbl_8038F29C[], lbl_8038F320[], lbl_8038F3A4[];
extern char lbl_8038F478[];
extern char lbl_803711D0[], lbl_80371188[], lbl_8036FD70[], lbl_8036FD08[];
extern char lbl_8038E938[], lbl_8038EB98[], lbl_8038EC1C[], lbl_8038ECA0[], lbl_8038ED24[], lbl_8038EDA8[], lbl_8038EE2C[];
int shopPersonLookupWeapon(void);
int shopPersonLookupItem(void);
extern char lbl_803CAB38[];
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void uiWindowTaskInit(void*);
int shopPersonLookupWeapon(void);
void* residentSymbolFind(void*);
typedef struct It { u8 pad[0x26]; u8 x26; u8 p27[0x28 - 0x27]; } It;
void itemSlotClearReturnSelf(It*);
void itemSlotInitByName(It*, const char*);
void itemSlotCopyFull(void*, const It*);
void itemSlotDtor(void*, int);
#if TARGET_PC
typedef struct ILN { FE10_P32(struct ILN) prev; FE10_P32(struct ILN) next; It v; } ILN;
#else
typedef struct ILN { struct ILN* prev; struct ILN* next; It v; } ILN;
#endif
#if TARGET_PC
typedef struct IL { int size; FE10_P32(ILN) prev; FE10_P32(ILN) next; } IL;
#else
typedef struct IL { int size; ILN* prev; ILN* next; } IL;
#endif
#if TARGET_PC
/* Shop entries come from the shop data file (big-endian name pointer) or from the DOL default
   tables (wii_data.txt: native 32-bit pointer); the slot tells them apart by its own address. */
struct EntName {
    u32 raw;
    operator const char*() const {
        u32 a = (u32)(uintptr_t)this;   /* window offset = Wii address */
        u32 v = a < 0x80430000u ? raw : fe10_ld32(&raw);
        return v ? (const char*)fe10_p32(v) : (const char*)0;
    }
};
typedef struct Ent { EntName name; u8 x4; u8 x5; } Ent;
#else
typedef struct Ent { const char* name; u8 x4; u8 x5; } Ent;
#endif
#if TARGET_PC
typedef struct Pr {
    u8 pad[0x40];
    IL l;
    int x4c, x50, x54, x58;
    u8 x5c, x5d, x5e;
    f32 x60;
    FE10_P32(void) x64;
    int x68;
} Pr;
#else
typedef struct Pr {
    u8 pad[0x40];
    IL l;
    int x4c, x50, x54, x58;
    u8 x5c, x5d, x5e;
    f32 x60;
    void* x64;
    int x68;
} Pr;
#endif
#if TARGET_PC
class Gd {
public:
    FE10_P32(IL) list;
    FE10_P32(ILN) node;
    ~Gd() { if (node != NULL) fn_80079210(node); }
};
#else
class Gd {
public:
    IL* list;
    ILN* node;
    ~Gd() { if (node != NULL) fn_80079210(node); }
};
#endif
static inline void listAdd(IL* l, const It& v, ILN*& e, ILN*& n) {
    e = (ILN*)&l->prev;
    n = (ILN*)fn_80079150(0x30);
    if (n == NULL) {
        fn_80290B48(__files + 0xa0, lbl_8038F478);
        fn_80291BD0();
    }
    {
        Gd g;
        g.list = (IL*)&l->prev;
        g.node = n;
        {
            It* p = &g.node->v;
            if (p != NULL) itemSlotCopyFull(p, &v);
        }
        n = g.node;
        g.node = NULL;
        e->prev->next = n;
        n->prev = e->prev;
        e->prev = n;
        n->next = e;
        l->size++;
    }
}
static inline BOOL bitTest(u32* p, u32 v) {
    for (; v >= 0x20; v -= 0x20, p++) {}
    return (*p & (1 << v)) != 0;
}
static inline void ilClear(IL* l, ILN*& z) { ILN* n;
    n = l->next;
    z = (ILN*)&l->prev;
    if (n != z) {
        ILN* b = z->prev;
        n->prev->next = b->next;
        b->next->prev = n->prev;
        while (n != z) {
            ILN* d;
            itemSlotDtor(&n->v, -1);
            d = n;
            n = n->next;
            fn_80079210(d);
            l->size--;
        }
    }
}
static inline void ilInit(IL* l) {
    int z = 0; ILN* e = (ILN*)&l->prev;
    l->size = z;
    l->next = e;
    l->prev = e;
}
#define MK(FN, CLS, KIND, GET, A1, A2, A3, A4, A5, A6, D1, D0) \
Pr* FN(void* parent, void* data) { \
    ILN* ln; \
    ILN* z; \
    ILN* le; \
    Pr* p; \
    Ent* e; \
    if (parent != NULL) { \
        p = (Pr*)spriteCreateActive(CLS, parent); \
    } else { \
        p = (Pr*)procCreate(CLS, parent); \
    } \
    if (p != NULL) { \
        uiWindowTaskInit(p); \
        ilInit(&p->l); \
        p->x4c = 0; \
        p->x50 = 0; \
        p->x54 = 0; \
        p->x58 = 0; \
        p->x5c = 0; \
        p->x5d = 0; \
        p->x5e = 0; \
        p->x60 = 1.0f; \
        p->x64 = 0; \
        p->x68 = 0; \
    } \
    p->x5c = KIND; \
    p->x5d = GET(); \
    switch (p->x5d) { \
    case 1: p->x64 = A1; break; \
    case 2: p->x64 = A2; break; \
    case 3: p->x64 = A3; break; \
    case 4: p->x64 = A4; break; \
    case 5: p->x64 = A5; break; \
    case 6: p->x64 = A6; break; \
    } \
    e = (Ent*)residentSymbolFind(data); \
    if (data == NULL || e == NULL || e->name == NULL) { \
        e = (Ent*)D1; \
        if (p->x5c == 0) e = (Ent*)D0; \
    } \
    ilClear(&p->l, z); \
    { \
        It t; \
        itemSlotClearReturnSelf(&t); \
        for (; e->name != NULL; e++) { \
            itemSlotInitByName(&t, e->name); \
            if (e->x4 != 0) { \
                if (bitTest((u32*)(lbl_803CAB38 + 0x104), e->x5)) continue; \
                t.x26 = e->x5; \
            } \
            listAdd(&p->l, t, le, ln); \
        } \
        itemSlotDtor(&t, -1); \
    } \
    return p; \
}
MK(procBaseWeaponShopSpawn, lbl_8038EEB0, 0, shopPersonLookupWeapon, lbl_8038F110, lbl_8038F194, lbl_8038F218, lbl_8038F29C, lbl_8038F320, lbl_8038F3A4, lbl_803711D0, lbl_80371188)
MK(procBaseItemShopSpawn, lbl_8038E938, 1, shopPersonLookupItem, lbl_8038EB98, lbl_8038EC1C, lbl_8038ECA0, lbl_8038ED24, lbl_8038EDA8, lbl_8038EE2C, lbl_8036FD70, lbl_8036FD08)
}
