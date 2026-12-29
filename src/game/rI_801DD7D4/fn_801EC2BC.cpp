#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {

extern char lbl_8038D138[];
extern char lbl_8038D170[];
extern char lbl_8038D1E0[];
extern char lbl_8038D1C4[];
extern char lbl_8038D1A8[];
extern void* lbl_804CBE3C;
extern void* lbl_804CBE40;
void fn_8028C0D0(void*, void*, int, int);
void* uiListWindowDtor(void*, int);
void* spriteCreateActive(void*, void*);
void uiWindowTaskInit(void*);
void uiSlideTaskInsertEntry(void*, void*);
void captionLabelDraw(int, int, int, int, int, int, int);
void scrollListBorderFrameDraw(int, int, int, int);
void scrollListRowFrameDraw(int, int, int, int);
#if TARGET_PC
FE10_PROTO void itemRowDrawInfoPanel(void*, ptr32<const void>, int, int);
#else
void itemRowDrawInfoPanel(void*, void*, int, int);
#endif
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
u32* uiNodeMapPoint(void*, s16*, s16*);
void* scrollListNodesFreeDtor(RList*, int);
void* tabScrollListNodesFreeDtor(RList*, int);
void* pageScrollListNodesFreeDtor(RList*, int);

void* scrollListDtor(u8* o, int del) {
    if (o != NULL) {
        if (o != NULL) {
            fn_8028C0D0(o + 0x88, scrollListNodesFreeDtor, 0xc, 8);
            uiListWindowDtor(o, 0);
        }
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}

#if TARGET_PC
class Win {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30(void* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30, a0); }
    int v34() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    int v3C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x3C); }
    int v40() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x40); }
    int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    u8 pad4[6];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x50 - 0x22];
    u8 x50;
};
#else
class Win {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30(void*);
    virtual int v34();
    virtual void v38();
    virtual int v3C();
    virtual int v40();
    virtual int v44();
    u8 pad4[6];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x50 - 0x22];
    u8 x50;
};
#endif

typedef struct PTw { u8 pad[0x42]; s16 x42; int x44; int x48; } PTw;

void tabScrollListPageFlipSpawn(Win* o, void* a, int b, int c) {
    if (b != o->v34()) {
        PTw* p = (PTw*)spriteCreateActive(lbl_8038D138, a);
        if (p != NULL) {
            uiWindowTaskInit(p);
        }
        uiSlideTaskInsertEntry(p, o);
        o->x50 = 1;
        p->x42 = 4;
        p->x44 = b;
        p->x48 = c;
    }
}

#if TARGET_PC
void* tabScrollListGetListNumber(u8* o) { return *(void**)(((u8*)fe10_p32(*(u32*)(o + 0xac))) + 0x40); }
#else
void* tabScrollListGetListNumber(u8* o) { return *(void**)(*(u8**)(o + 0xac) + 0x40); }
#endif
void tabScrollListRestoreListNumber(Win* o) { o->v30(lbl_804CBE3C); }
void tabScrollListSetListNumber(u8* o, void* v) {
#if TARGET_PC
    *(u32*)(((u8*)fe10_p32(*(u32*)(o + 0xac))) + 0x40) = fe10_c32((const void*)(v));
#else
    *(void**)(*(u8**)(o + 0xac) + 0x40) = v;
#endif
    lbl_804CBE3C = v;
}
void tabScrollListSetPriceRate(u8* o, f32 v) { *(f32*)(o + 0xa8) = v; }

void* tabScrollListDtor(u8* o, int del) {
    if (o != NULL) {
        if (o != NULL) {
            fn_8028C0D0(o + 0x74, tabScrollListNodesFreeDtor, 0xc, 3);
            uiListWindowDtor(o, 0);
        }
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}

void pageScrollListPageFlipSpawn(Win* o, void* a, int b, int c) {
    if (b != o->v34()) {
        PTw* p = (PTw*)spriteCreateActive(lbl_8038D170, a);
        if (p != NULL) {
            uiWindowTaskInit(p);
        }
        uiSlideTaskInsertEntry(p, o);
        o->x50 = 1;
        p->x42 = 4;
        p->x44 = b;
        p->x48 = c;
    }
}

#if TARGET_PC
void* pageScrollListGetListNumber(u8* o) { return *(void**)(((u8*)fe10_p32(*(u32*)(o + 0xdc))) + 0x40); }
#else
void* pageScrollListGetListNumber(u8* o) { return *(void**)(*(u8**)(o + 0xdc) + 0x40); }
#endif
void pageScrollListRestoreListNumber(Win* o) { o->v30(lbl_804CBE40); }
void pageScrollListSetListNumber(u8* o, void* v) {
#if TARGET_PC
    *(u32*)(((u8*)fe10_p32(*(u32*)(o + 0xdc))) + 0x40) = fe10_c32((const void*)(v));
#else
    *(void**)(*(u8**)(o + 0xdc) + 0x40) = v;
#endif
    lbl_804CBE40 = v;
}
void pageScrollListSetPriceRate(u8* o, f32 v) { *(f32*)(o + 0xd8) = v; }

void* pageScrollListDtor(u8* o, int del) {
    if (o != NULL) {
        if (o != NULL) {
            fn_8028C0D0(o + 0x80, pageScrollListNodesFreeDtor, 0xc, 6);
            uiListWindowDtor(o, 0);
        }
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}

static inline void listFree2(RList* l) {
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

#define LIST_DTOR(name) \
void* name(RList* l, int del) { \
    if (l != NULL) { \
        listFree2(l); \
        if (del > 0) { \
            fn_80079210(l); \
        } \
    } \
    return l; \
}

LIST_DTOR(scrollListNodesFreeDtor)

typedef struct IType { u8 pad[0x12]; u8 x12; } IType;
#if TARGET_PC
typedef struct IEnt { FE10_P32(IType) x0; u8 pad[0x26 - 4]; u8 x26; } IEnt;
#else
typedef struct IEnt { IType* x0; u8 pad[0x26 - 4]; u8 x26; } IEnt;
#endif

static inline u8 entType(IEnt* e) {
    return e->x0 ? e->x0->x12 : 0x13;
}

int scrollListEntryListIndex(void* o, IEnt* e) {
    switch (entType(e)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
    case 0xd:
        return 3;
    case 4:
        return 4;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        return 5;
    case 0xb:
        return 6;
    case 0xe:
    case 0xf:
    case 0x10:
        return 7;
    }
    return 9;
}

#if TARGET_PC   /* 1 while a vendor of a campaign is open, which sells tomes too, 2 for a secret shop, which sells everything (port/editor/campaign_shop.cpp) */
int fe10_campaign_shop = 0;
#endif
int tabScrollListEntryListIndex(void* o, IEnt* e) {
    if (e->x26 != 0xff) {
        return 2;
    }
#if TARGET_PC   /* on the page of the staves: the screen has no other for them */
    if (fe10_campaign_shop == 2) return 2; /* on the page of the bargains, together */
    if (fe10_campaign_shop && entType(e) >= 6 && entType(e) <= 10) return 0;
#endif
    switch (entType(e)) {
    case 0xb:
        return 0;
    case 0xe:
    case 0xf:
    case 0x10:
        return 1;
    }
    return 4;
}

int pageScrollListEntryListIndex(void* o, IEnt* e) {
    switch (entType(e)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
    case 0xd:
        return 3;
    case 4:
        return 4;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        return 5;
    }
    return 7;
}

#define MENU_POS(name, off) \
u32 name(Win* o) { \
    s16 q[2]; \
    s16 p[2]; \
    int t = o->v34(); \
    p[0] = o->x1e; \
    p[1] = (s16)(((s16*)((u8*)o + off))[t] - ((s16*)((u8*)o + 0x58))[t]) * 0x1c + o->x20; \
    return *uiNodeMapPoint(o, q, p); \
}


#if TARGET_PC
#define MENU_CB(name, f, a) \
BOOL name(u8* o, void* x) { \
    u8 (*fp)(void*, void*) = ((u8 (*)(void*, void*))fe10_p32(*(uint32_t*)(o + f))); \
    if (fp != NULL) { \
        return fp(x, ((void*)fe10_p32(*(uint32_t*)(o + a)))) != 0; \
    } \
    return 1; \
}
#else
#define MENU_CB(name, f, a) \
BOOL name(u8* o, void* x) { \
    u8 (*fp)(void*, void*) = *(u8 (**)(void*, void*))(o + f); \
    if (fp != NULL) { \
        return fp(x, *(void**)(o + a)) != 0; \
    } \
    return 1; \
}
#endif

MENU_CB(scrollListRowSelectable, 0xf0, 0xf4)

#if TARGET_PC   /* p: a 32-bit slot */
#define MENU_OBJ(p) fe10_p32(*(u32*)(void*)(p))
#else
#define MENU_OBJ(p) *(p)
#endif
#define MENU_DRAW(name) \
void name(Win* o, int x, int y, int d, void** p, void* k) { \
    int w; \
    itemRowDrawInfoPanel(MENU_OBJ(p), k, x, y); \
    gfxStateBegin(); \
    gfxDepthAdd(1.8f); \
    gfxStateEnd(); \
    w = o->x1e; \
    w = (s16)(o->v3C() - w * 2); \
    scrollListRowFrameDraw(x, (s16)(y + o->v40() - 10), w, 0x10); \
    gfxStateBegin(); \
    gfxDepthAdd(-1.8f); \
    gfxStateEnd(); \
}

MENU_DRAW(scrollListAltRowDraw)

void scrollListCursorBarDraw(void* o, int x, int y, int w, int h, int k) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x17, 0x19, 0x4c, k);
}

void scrollListAltBorderDraw(Win* o) {
    o->v14();
    scrollListBorderFrameDraw(0, 0, (s16)(o->xe - o->xa), 0x10);
}

typedef struct FnT { void (RObj::*f)(int); int arg; } FnT;

static inline void forEach(LNode* n, LNode* e, FnT f) {
    while (n != e) {
        (n->val->*f.f)(f.arg);
        n = n->next;
    }
}

#if TARGET_PC
#define MENU_FOREACH(name, tbl) \
void name(Win* o, int arg) { \
    LNode* e; \
    FnT g; \
    o->v24(); \
    e = (LNode*)((u8*)o + 0x44); \
    g.f = tbl; \
    g.arg = arg; \
    forEach(((LNode*)fe10_p32(*(uint32_t*)((u8*)o + 0x48))), e, g); \
}
#else
#define MENU_FOREACH(name, tbl) \
void name(Win* o, int arg) { \
    LNode* e; \
    FnT g; \
    o->v24(); \
    e = (LNode*)((u8*)o + 0x44); \
    g.f = tbl; \
    g.arg = arg; \
    forEach(*(LNode**)((u8*)o + 0x48), e, g); \
}
#endif

extern void (RObj::*lbl_8038D070)(int);
extern void (RObj::*lbl_8038D094)(int);
extern void (RObj::*lbl_8038D0F0)(int);


LIST_DTOR(tabScrollListNodesFreeDtor)


MENU_CB(tabScrollListRowSelectable, 0xa0, 0xa4)

MENU_DRAW(tabScrollListAltRowDraw)

void tabScrollListCursorBarDraw(void* o, int x, int y, int w, int h, int k) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x17, 0x19, 0x4c, k);
}

void tabScrollListAltBorderDraw(Win* o) {
    o->v14();
    scrollListBorderFrameDraw(0, 0, (s16)(o->xe - o->xa), 0x10);
}


LIST_DTOR(pageScrollListNodesFreeDtor)


MENU_CB(pageScrollListRowSelectable, 0xd0, 0xd4)

MENU_DRAW(pageScrollListAltRowDraw)

void pageScrollListCursorBarDraw(void* o, int x, int y, int w, int h, int k) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x17, 0x19, 0x4c, k);
}

void pageScrollListAltBorderDraw(Win* o) {
    o->v14();
    scrollListBorderFrameDraw(0, 0, (s16)(o->xe - o->xa), 0x10);
}


typedef struct Tgt { u8 pad[0x50]; u8 x50; u8 pad51[0x84 - 0x51]; s16 x84, x86; } Tgt;
typedef struct Seq { u8 pad[0x34]; RList list; } Seq;

void* uiWindowTaskDestroy(void*, int);

void procBaseItemListPageFlipDtor(Seq* o) {
    Tgt* t = o->list.size != 0 ? (Tgt*)o->list.prev->val : NULL;
    t->x50 = 0;
    t->x84 = 0;
    t->x86 = 0;
    if (o != NULL) {
        uiWindowTaskDestroy(o, 0);
    }
}

void procBaseItemListPageFlipReset(u8* o) { *(s16*)(o + 0x40) = 0; }

}
