#include "game/names.h"
/* wip near misses for fn_801E9270.cpp (whole file kept so declarations stay together):
   unitItemListPrevSlot: 10 of 34 words differ
   unitItemListNextSlot: 10 of 37 words differ
   unitItemListFirstEmptySlot: 33 of 37 words differ
   unitItemListSetUnit: 11 of 34 words differ
*/
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {

extern char lbl_8038C294[];
extern char lbl_8038CEA8[];
extern char lbl_8036EF28[];
extern char lbl_8038D100[];
extern void* lbl_804CBE38;
extern char gActorDestroy[];
void gSceneDeferredCallAdd(void*, void*);
void* uiListWindowDtor(void*, int);
void unitCompactItems(void*);
int unitItemUseGateWithPrecheck(void*, int);
void itemRowDrawInfoPanel(int, int, int, int);
void captionLabelDraw(int, int, int, int, int, int, int);
u32* uiNodeMapPoint(void*, s16*, s16*);
void* gActorCreate(void);
void gActorBuffersAllocate(void*);
int unitAnimFilePathLookupByName(void*, const char*);
int gAnimClipOpenDefault(int);
void panelBorderDrawDepthAdd(int, int, int, int, int, int);
void unitStatListFrameDraw(int, int, int, int, int);
void listFrameDrawWithHp(void*, int, int);
void scrollListBorderFrameDraw(int, int, int, int);
void scrollListFramePiecesDraw(int, int, int, int);
void scrollListRowFrameDraw(int, int, int, int);
void itemRowDrawScrolling(void*, void*, int, int, f32);
void itemRowDrawWithPrice(void*, void*, int, int);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void* spriteCreateActive(void*, void*);
void uiWindowTaskInit(void*);
void uiSlideTaskInsertEntry(void*, void*);

#if TARGET_PC
typedef struct HNode { FE10_P32(struct HNode) prev; FE10_P32(struct HNode) next; FE10_P32(void) val; FE10_P32(void) handle; } HNode;
#else
typedef struct HNode { struct HNode* prev; struct HNode* next; void* val; void* handle; } HNode;
#endif
#if TARGET_PC
typedef struct HList { int size; FE10_P32(HNode) prev; FE10_P32(HNode) next; } HList;
#else
typedef struct HList { int size; HNode* prev; HNode* next; } HList;
#endif

#if TARGET_PC
class MBase {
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
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    void v50() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); }
    void v54() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); }
    void v58() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); }
    void v5C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); }
    void v60() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); }
    void v64() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    f32 v68() { return fe10_vcall_vt<f32>(this, this->fe10_vt, 0x68); }
    u8 pad4[6];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x38 - 0x22];
    u32 x38;
    FE10_P32(u8) x3c_;
    FE10_P32(u8) x40;
    u8 x44;
    u8 pad45[3];
    FE10_P32(void) x48;
    FE10_P32(void) x4c;
    s16 x50;
    u8 pad52[2];
};
#else
class MBase {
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
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual f32 v68();
    u8 pad4[6];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x38 - 0x22];
    u32 x38;
    u8* x3c_;
    u8* x40;
    u8 x44;
    u8 pad45[3];
    void* x48;
    void* x4c;
    s16 x50;
    u8 pad52[2];
};
#endif

typedef struct HMenu {
    u8 pad0[0x70];
    HList list;
} HMenu;

static inline void hFree(HMenu* o) {
    if (&o->list != NULL) {
        if (&o->list != NULL) {
            if (&o->list != NULL) {
                HNode* p = o->list.next;
                HNode* e = (HNode*)&o->list.prev;
                if (p != e) {
                    HNode* last = e->prev;
                    p->prev->next = last->next;
                    last->next->prev = p->prev;
                    while (p != e) {
                        void** h = (void**)&p->val;
                        HNode* t;
                        if (h != NULL) {
                            if (h[1] != NULL) {
                                gSceneDeferredCallAdd(gActorDestroy, h[1]);
                            }
                        }
                        t = p;
                        p = p->next;
                        fn_80079210(t);
                        o->list.size--;
                    }
                }
            }
        }
    }
}

#pragma use_lmw_stmw on
void* partnerListWindowDtor(HMenu* o, int del) {
    if (o != NULL) {
        if (o != NULL) {
            hFree(o);
            uiListWindowDtor(o, 0);
        }
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}

void* unitListWindowDtor(HMenu* o, int del) {
    if (o != NULL) {
        hFree(o);
        uiListWindowDtor(o, 0);
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}
#pragma use_lmw_stmw off

void* arrowSpriteTintedDtor(void* p, int del) {
    if (p != NULL) {
        if (p != NULL) {
#if TARGET_PC
            *(uint32_t*)(p) = fe10_c32((const void*)(lbl_8038C294));
#else
            *(void**)p = lbl_8038C294;
#endif
            ((VO0*)p)->v10();
        }
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

int arrowSpriteTintedFrameHeight(void) { return 8; }
int arrowSpriteTintedFrameWidth(void) { return 0x10; }
f32 arrowSpriteTintedScale(void) { return 0.025f; }

void* unitItemListDtor(void* p, int del) {
    if (p != NULL) {
        uiListWindowDtor(p, 0);
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

typedef struct Slot { u32 id; u8 pad[0x24]; } Slot;
typedef struct UnitS { u8 pad[0x1bc]; Slot items[7]; } UnitS;
typedef struct Rect8 { s16 x12, x14, x16, x18; u8 pad[4]; s16 x1e, x20; } Rect8;
#if TARGET_PC
typedef struct LMenu {
    u8 pad0[0xa];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x50 - 0x22];
    s16 x50;
    u8 pad52[0x58 - 0x52];
    s16 x58;
    u8 pad5a[2];
    FE10_P32(UnitS) x5c;
    int x60;
    u8 pad64[0x74 - 0x64];
    FE10_P32(u8(void*, void*)) x74;
    FE10_P32(void) x78;
} LMenu;
#else
typedef struct LMenu {
    u8 pad0[0xa];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x50 - 0x22];
    s16 x50;
    u8 pad52[0x58 - 0x52];
    s16 x58;
    u8 pad5a[2];
    UnitS* x5c;
    int x60;
    u8 pad64[0x74 - 0x64];
    u8 (*x74)(void*, void*);
    void* x78;
} LMenu;
#endif

static inline s16 lmW(LMenu* o) { return o->xe - o->xa; }
static inline s16 lmH(LMenu* o) { return o->x10 - o->xc; }
static inline void lmSet(LMenu* o, s16 a, s16 b, s16 c, s16 d, s16 e, s16 f) {
    o->x12 = a;
    o->x14 = b;
    o->x16 = c;
    o->x18 = d;
    o->x1e = e;
    o->x20 = f;
}

void unitItemListLayout(LMenu* o) {
    lmSet(o, 2, 5, lmW(o) - 2, lmH(o) - 5, 0x15, 7);
}

static inline BOOL slotOk(LMenu* o, int i) {
    BOOL r;
    Slot* s;
    s = o->x5c->items;
    r = 0;
    if (s[i].id == 0) {
        if (o->x60 == 1) {
            int k = (s16)i;
            if (k == 0 || *(u32*)((u8*)s + (k - 1) * 0x28) != 0) {
                r = 1;
            }
        }
    } else {
        r = 1;
    }
    return r;
}

int unitItemListPrevSlot(LMenu* o, int i) {
    int r = -1;
    for (; i >= 0; i--) {
        if (slotOk(o, i)) {
            r = i;
            break;
        }
    }
    return r;
}

int unitItemListNextSlot(LMenu* o, int i) {
    int r = -1;
    if (i < 0) {
        i = 0;
    }
    for (; i < 7; i++) {
        if (slotOk(o, i)) {
            r = i;
            break;
        }
    }
    return r;
}

int unitItemListFirstEmptySlot(LMenu* o) {
    int r;
    UnitS* u = o->x5c;
    r = -1;
    if (u->items[0].id == 0) return 0;
    if (u->items[1].id == 0) return 1;
    if (u->items[2].id == 0) return 2;
    if (u->items[3].id == 0) return 3;
    if (u->items[4].id == 0) return 4;
    if (u->items[5].id == 0) return 5;
    if (u->items[6].id == 0) return 6;
    return r;
}

u32 unitItemListCursorPoint(const LMenu* o) {
    s16 q[2];
    s16 p[2];
    int s = o->x50;
    int y;
    if (s < 0) {
        y = 0;
        s = 0;
    } else {
        int t = s * o->x58;
        y = (s16)(t + o->x20);
        s = o->x1e;
    }
    p[0] = s;
    p[1] = y;
    return *uiNodeMapPoint((void*)o, q, p);
}

Slot* unitItemListSelectedSlot(LMenu* o) {
    int s = o->x50;
    if (s < 0 || s > 6) {
        return NULL;
    }
    return &o->x5c->items[s];
}

void unitItemListSetUnit(LMenu* o, UnitS* u) {
    int i;
    int r;
    o->x5c = u;
    i = 0;
    r = -1;
    for (; i < 7; i++) {
        if (slotOk(o, i)) {
            r = i;
            break;
        }
    }
    o->x50 = r;
}

void unitItemListCompact(LMenu* o) {
    if (o->x5c != NULL) {
        unitCompactItems(o->x5c);
    }
}

Slot* unitItemListSlotAt(LMenu* o, int i) {
    return &o->x5c->items[i];
}

int unitItemListSlotIsUsable(LMenu* o, int* a) {
    if (o->x74 != NULL) {
        return o->x74(a, o->x78) != 0;
    }
    return unitItemUseGateWithPrecheck(o->x5c, *a);
}

void unitItemListRowDraw(void* o, int a, int b, int c, int d, int e) {
    itemRowDrawInfoPanel(d, e, a, b);
}

void unitItemListMarkerDraw(void* o, int x, int y, int w, int h, int k) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x18, 0x19, 0x4c, k);
}

void unitItemListUpdate(VO0* o) { o->v24(); }

void* unitInfoPanelDtor(MBase* o, int del) {
    if (o != NULL) {
#if TARGET_PC
        *(uint32_t*)(o) = fe10_c32((const void*)(lbl_8038CEA8));
#else
        *(void**)o = lbl_8038CEA8;
#endif
        if (o->x4c != NULL) {
            gSceneDeferredCallAdd(gActorDestroy, o->x4c);
            o->x4c = NULL;
        }
        if (del > 0) {
            fn_80079210(o);
        }
    }
    return o;
}

void unitInfoPanelLayout(MBase* o) {
    o->x12 = 0;
    o->x14 = 0;
    o->x16 = 0x128;
    o->x18 = 0x70;
}

#if TARGET_PC
typedef struct TexH { u32 flags; FE10_P32(u8) x4; u8 pad8[0x44 - 8]; int x44; } TexH;
#else
typedef struct TexH { u32 flags; u8* x4; u8 pad8[0x44 - 8]; int x44; } TexH;
#endif

void unitPanelModelAttach(MBase* o, u8* a) {
    o->x40 = a;
    if (o->x4c != NULL) {
        gSceneDeferredCallAdd(gActorDestroy, o->x4c);
        o->x4c = NULL;
    }
    if (a != NULL) {
        o->x4c = gActorCreate();
        ((TexH*)o->x4c)->x4 = a + 0x28;
        ((TexH*)o->x4c)->flags |= 0xE021A000;
        ((TexH*)o->x4c)->x44 = gAnimClipOpenDefault(unitAnimFilePathLookupByName(a, lbl_8036EF28));
        gActorBuffersAllocate(o->x4c);
    }
}

void unitParamListDrawFrame(MBase* o) {
    u8* u = o->x40;
    o->v14();
#if TARGET_PC
    panelBorderDrawDepthAdd(0, 0, (s16)(o->xe - o->xa), (s16)(o->x10 - o->xc), (((u8*)fe10_p32(*(u32*)(u + 0xf4))))[8], o->x38);
#else
    panelBorderDrawDepthAdd(0, 0, (s16)(o->xe - o->xa), (s16)(o->x10 - o->xc), (*(u8**)(u + 0xf4))[8], o->x38);
#endif
}

void unitStatListDrawFrame(MBase* o) {
    u8* u = o->x40;
    o->v14();
#if TARGET_PC
    panelBorderDrawDepthAdd(0, 0, (s16)(o->xe - o->xa), (s16)(o->x10 - o->xc), (((u8*)fe10_p32(*(u32*)(u + 0xf4))))[8], o->x38);
#else
    panelBorderDrawDepthAdd(0, 0, (s16)(o->xe - o->xa), (s16)(o->x10 - o->xc), (*(u8**)(u + 0xf4))[8], o->x38);
#endif
    unitStatListFrameDraw(0x8f, 0xb, 0x78, 0x58, o->x38);
    switch (o->x44) {
    case 1:
        listFrameDrawWithHp(u, -6, -0x68);
        break;
    }
}

int unitParamListRowHeight(void) { return 0x1c; }
int unitStatListRowHeight(void) { return 0x1c; }

void unitStatListLayout(LMenu* o) {
    lmSet(o, 5, 2, lmW(o) - 5, lmH(o) - 2, 8, 0xe);
}

void* unitStatListDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void unitParamListLayout(LMenu* o) {
    lmSet(o, 5, 2, lmW(o) - 5, lmH(o) - 2, 0x17, 0xa);
}

void* unitParamListDtor(void* p, int del) {
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

void pageScrollListBorderDraw(MBase* o) {
    o->v14();
    scrollListBorderFrameDraw(0, 0, (s16)(o->xe - o->xa), 0x10);
}

void pageScrollListRowDraw(MBase* o, int x, int y, int d, void** p, void* k) {
    void* v = *p;
    int w;
    itemRowDrawScrolling(v, k, x, y, o->v68());
    gfxStateBegin();
    gfxDepthAdd(1.8f);
    gfxStateEnd();
    w = o->x1e;
    w = (s16)(o->v3C() - w * 2);
    scrollListRowFrameDraw(x, (s16)(y + o->v40() - 10), w, 0x10);
    gfxStateBegin();
    gfxDepthAdd(-1.8f);
    gfxStateEnd();
}

void tabScrollListBorderDraw(MBase* o) {
    o->v14();
    scrollListBorderFrameDraw(0, 0, (s16)(o->xe - o->xa), 0x10);
}

void tabScrollListRowDraw(MBase* o, int x, int y, int d, void** p, void* k) {
    void* v = *p;
    int w;
    itemRowDrawScrolling(v, k, x, y, o->v68());
    gfxStateBegin();
    gfxDepthAdd(1.8f);
    gfxStateEnd();
    w = o->x1e;
    w = (s16)(o->v3C() - w * 2);
    scrollListRowFrameDraw(x, (s16)(y + o->v40() - 10), w, 0x10);
    gfxStateBegin();
    gfxDepthAdd(-1.8f);
    gfxStateEnd();
}

void scrollListBorderDraw(MBase* o) {
    o->v14();
    scrollListFramePiecesDraw(0, 0, (s16)(o->xe - o->xa), 0x10);
}

void scrollListRowDraw(MBase* o, int x, int y, int d, void** p, void* k) {
    int w;
    itemRowDrawWithPrice(*p, k, x, y);
    gfxStateBegin();
    gfxDepthAdd(1.8f);
    gfxStateEnd();
    w = o->x1e;
    w = (s16)(o->v3C() - w * 2);
    scrollListRowFrameDraw(x, (s16)(y + o->v40() - 10), w, 0x10);
    gfxStateBegin();
    gfxDepthAdd(-1.8f);
    gfxStateEnd();
}

f32 pageScrollListPriceRate(u8* o) { return *(f32*)(o + 0xd8); }
int pageScrollListRowHeight(void) { return 0x1c; }
s16 pageScrollListInnerWidth(MBase* o) { return o->x16 - o->x12; }
f32 tabScrollListPriceRate(u8* o) { return *(f32*)(o + 0xa8); }
int tabScrollListRowHeight(void) { return 0x1c; }
s16 tabScrollListInnerWidth(MBase* o) { return o->x16 - o->x12; }
int scrollListRowHeight(void) { return 0x1c; }
s16 scrollListInnerWidth(MBase* o) { return o->x16 - o->x12; }

typedef struct PTw { u8 pad[0x42]; s16 x42; int x44; int x48; } PTw;

void procBaseItemListPageFlipSpawn(MBase* o, void* a, int b, int c) {
    if (b != o->v34()) {
        PTw* p = (PTw*)spriteCreateActive(lbl_8038D100, a);
        if (p != NULL) {
            uiWindowTaskInit(p);
        }
        uiSlideTaskInsertEntry(p, o);
        *((u8*)o + 0x50) = 1;
        p->x42 = 4;
        p->x44 = b;
        p->x48 = c;
    }
}

#if TARGET_PC
void* scrollListGetListNumber(u8* o) { return *(void**)(((u8*)fe10_p32(*(u32*)(o + 0xf8))) + 0x40); }
#else
void* scrollListGetListNumber(u8* o) { return *(void**)(*(u8**)(o + 0xf8) + 0x40); }
#endif

void scrollListRestoreListNumber(MBase* o) { o->v30(lbl_804CBE38); }

void scrollListSetListNumber(u8* o, void* v) {
#if TARGET_PC
    *(u32*)(((u8*)fe10_p32(*(u32*)(o + 0xf8))) + 0x40) = fe10_c32((const void*)(v));
#else
    *(void**)(*(u8**)(o + 0xf8) + 0x40) = v;
#endif
    lbl_804CBE38 = v;
}

}
