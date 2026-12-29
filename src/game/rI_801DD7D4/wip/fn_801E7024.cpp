#include "game/names.h"
/* wip near misses for fn_801E7024.cpp (whole file kept so declarations stay together):
   shopItemOwnedCheck: 17 of 73 words differ
   shopItemOwnedCount: 19 of 85 words differ
   conversationFlagsRegisterAll: 4 of 57 words differ
   gridCursorToCellScrolling: 14 of 84 words differ
   gridSelectedCellPos: 17 of 38 words differ
*/
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#include "game/rI_801DD7D4/rlist.h"
#pragma auto_inline off

extern "C" {

extern char lbl_803CAB38[];
extern char lbl_8036EE94[];
extern char lbl_8038CC64[];
extern char* lbl_804CB810;
int* gameDataCurrentChapterRecord(void*);
int gameDataHasConvoy(void*);
int fn_80290D04(char*, int, const char*, ...);
u8* residentDataFindByName(const char*);
int messageTextResolve(int);
void armyRelationTableBuild(u8*, int);
s8 unitIndexOfItem(void*, int);
void* convoyListForCurrentArmy(void);
int itemListFindItem(void*, int);
void* saveSystemBlockAddress(void);
void conversationFlagRegister(void*, int);
void* residentSymbolFind(const char*);
void gfxStateBegin(void);
void gfxStateEnd(void);
void gfxDepthAdd(f32);
void gSceneDeferredCallAdd(void*, void*);
extern char gActorDestroy[];
void panelBorderDraw(int, int, int, int, int);
void unitListFrameDraw(int, int, int);
void captionLabelDraw(int, int, int, int, int, int, int);
void uiNodeMapPoint(void*, s16*, s16*);

u8 shopPersonLookup(void) {
    char buf[0x20];
    u8* p;
    u8 r;
    fn_80290D04(buf, 0x20, lbl_8036EE94, *gameDataCurrentChapterRecord(lbl_803CAB38));
    p = residentDataFindByName(buf);
    r = 0;
    if (p[0] != 0) {
        r = p[0];
    } else if (p[1] != 0) {
        r = p[1];
    } else if (p[2] != 0) {
        r = p[2];
    } else if (p[3] != 0) {
        r = p[3];
    }
    return r;
}

u8 shopPersonLookupWeapon(void) {
    char buf[0x20];
    fn_80290D04(buf, 0x20, lbl_8036EE94, *gameDataCurrentChapterRecord(lbl_803CAB38));
    return residentDataFindByName(buf)[0];
}

u8 shopPersonLookupItem(void) {
    char buf[0x20];
    fn_80290D04(buf, 0x20, lbl_8036EE94, *gameDataCurrentChapterRecord(lbl_803CAB38));
    return residentDataFindByName(buf)[1];
}

u8 shopPersonLookupSell(void) {
    char buf[0x20];
    fn_80290D04(buf, 0x20, lbl_8036EE94, *gameDataCurrentChapterRecord(lbl_803CAB38));
    return residentDataFindByName(buf)[2];
}

u8 shopPersonLookupForge(void) {
    char buf[0x20];
    fn_80290D04(buf, 0x20, lbl_8036EE94, *gameDataCurrentChapterRecord(lbl_803CAB38));
    return residentDataFindByName(buf)[3];
}

int shopMessageByKind(u8 i) {
    return messageTextResolve(((int*)lbl_8038CC64)[i]);
}

#if TARGET_PC
typedef struct Item {
    u32 id;
    u8 x4;
    u8 b3 : 5;
    u8 used : 1;
    u8 b0 : 2;
    u8 pad6[0x28 - 6];
} Item;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct Item {
    u32 id;
    u8 x4;
    u8 b0 : 2;
    u8 used : 1;
    u8 b3 : 5;
    u8 pad6[0x28 - 6];
} Item;
#endif
#if TARGET_PC
typedef struct UnitT {
    u8 pad0[0xec];
    int xec;
    u8 padf0[4];
    FE10_P32(u8) xf4;
    u8 padf8[0x1bc - 0xf8];
    Item items[7];
} UnitT;
#else
typedef struct UnitT {
    u8 pad0[0xec];
    int xec;
    u8 padf0[4];
    u8* xf4;
    u8 padf8[0x1bc - 0xf8];
    Item items[7];
} UnitT;
#endif

static inline UnitT* getUnit(u8 id) {
    return id != 0 ? (UnitT*)(lbl_804CB810 + (id - 1) * 0x3F0) : NULL;
}

#pragma use_lmw_stmw on
BOOL shopItemOwnedCheck(int id) {
    u8 mask[4];
    int r;
    UnitT* u;
    int i;
    if (id == 0) {
        return 0;
    }
    r = 0;
    armyRelationTableBuild(mask, 4);
    for (i = 1; i <= 0xfe; i++) {
        u = getUnit(i);
        if (u->xec != 0 && mask[u->xf4[8]] != 0) {
            s8 k = unitIndexOfItem(u, id);
            if (k >= 0 && !u->items[k].used) {
                r = 1;
                break;
            }
        }
    }
    if (r == 0) {
        if (gameDataHasConvoy(lbl_803CAB38) != 0) {
            id = itemListFindItem(convoyListForCurrentArmy(), id);
            if (id >= 0) {
#if TARGET_PC
                Item* it = ((Item*)fe10_p32(*(u32*)((u8*)convoyListForCurrentArmy() + 4)));
#else
                Item* it = *(Item**)((u8*)convoyListForCurrentArmy() + 4);
#endif
                if (!it[id].used) {
                    r = 1;
                }
            }
        }
    }
    return r;
}

static inline int countItem(UnitT* u, u32 id) {
    int c = 0;
    Item* it = u->items;
    int j;
    for (j = 0; j < 7; j++, it++) {
        u32 v;
        if (it == NULL) break;
        v = it->id;
        if (v == 0) break;
        if (!it->used && id == v) c++;
    }
    return c;
}

int shopItemOwnedCount(u32 id) {
    u8 mask[4];
    int r;
    if (id == 0) {
        return 0;
    }
    r = 0;
    armyRelationTableBuild(mask, 4);
    {
        int i;
        for (i = 1; i <= 0xfe; i++) {
            UnitT* u = getUnit(i);
            if (u->xec != 0 && mask[u->xf4[8]] != 0) {
                r += countItem(u, id);
            }
        }
    }
    if (gameDataHasConvoy(lbl_803CAB38) != 0) {
        int j = 0;
        int n = *(int*)convoyListForCurrentArmy();
        int ofs = 0;
        for (; j < n; j++, ofs += 0x28) {
#if TARGET_PC
            Item* it = (Item*)(((u8*)fe10_p32(*(u32*)((u8*)convoyListForCurrentArmy() + 4))) + ofs);
#else
            Item* it = (Item*)(*(u8**)((u8*)convoyListForCurrentArmy() + 4) + ofs);
#endif
            if (it != NULL) {
                u32 v = it->id;
                if (v != 0 && !it->used && id == v) {
                    r++;
                }
            }
        }
    }
    return r;
}
#pragma use_lmw_stmw off

int shopItemOwnedCountOfRow(Item* it) {
    u32 v;
    if (it == NULL || (v = it->id) == 0) {
        return 0;
    }
    if (it->used) {
        return 1;
    }
    return shopItemOwnedCount(v);
}

void conversationFlagsRegisterAll(void) {
    u8* e;
    void* s = saveSystemBlockAddress();
    int* p = (int*)residentSymbolFind(lbl_8036EE94 + 0xf);
    if (p != NULL) {
        u32 n = *p;
        u32 i;
        e = (u8*)(p + 1);
        for (i = 0; i < n; i++, e += 0x30) {
            conversationFlagRegister(s, *(int*)(e + 0xc));
        }
    }
    p = (int*)residentSymbolFind(lbl_8036EE94 + 0x1e);
    if (p != NULL) {
        u32 i = 0;
        u32 n = *p;
        e = (u8*)(p + 1);
        for (; i < n; i++, e += 0x2c) {
            conversationFlagRegister(s, *(int*)(e + 0x20));
            conversationFlagRegister(s, *(int*)(e + 0x24));
            conversationFlagRegister(s, *(int*)(e + 0x28));
        }
    }
}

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
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
typedef struct Menu {
    FE10_P32(void*) vt;
    u8 pad4[6];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x52 - 0x22];
    s16 x52;
    u8 pad54[2];
    s16 x56, x58, x5a, x5c, x5e;
    u8 pad60[0x70 - 0x60];
    HList list;
    FE10_P32(u8(int, void*)) x7c;
    FE10_P32(void) x80;
    FE10_P32(void) x84;
} Menu;
#else
typedef struct Menu {
    void** vt;
    u8 pad4[6];
    s16 xa, xc, xe, x10;
    s16 x12, x14, x16, x18;
    u8 pad1a[4];
    s16 x1e, x20;
    u8 pad22[0x52 - 0x22];
    s16 x52;
    u8 pad54[2];
    s16 x56, x58, x5a, x5c, x5e;
    u8 pad60[0x70 - 0x60];
    HList list;
    u8 (*x7c)(int, void*);
    void* x80;
    void* x84;
} Menu;
#endif

static inline void hClear(Menu* o) {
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

void unitListWindowClearEntries(Menu* o) {
    hClear(o);
    o->x52 = 0;
}

#if TARGET_PC
class MenuV {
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
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    int v44() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x44); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    int v4C() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x4C); }
};
#else
class MenuV {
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
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual int v44();
    virtual void v48();
    virtual int v4C();
};
#endif

void gridCursorToCellScrolling(Menu* o, int i) {
    int vis;
    s16 cols, cnt, rows;
    int m;
    if (i == o->x52) {
        return;
    }
    vis = ((MenuV*)o)->v4C();
    cols = o->x5c;
    m = cols - 1;
    cnt = o->list.size;
    rows = (cnt + m) / cols;
    if (i < 0 || cnt <= i) {
        return;
    }
    if ((s16)vis > rows) {
        vis = rows;
    }
    if (i < o->x52) {
        do {
            s16 s = --o->x52;
            if (s > m) {
                s16 r = s / cols;
                if (r - o->x5a == 0) {
                    o->x5a--;
                }
            }
        } while (i < o->x52);
    } else {
        s16 v = vis;
        do {
            if (++o->x52 > cnt - 1) {
                o->x52 = cnt - 1;
            }
            {
                s16 r = o->x52 / cols;
                if (r < rows - 1 && v - 1 == r - o->x5a) {
                    o->x5a++;
                }
            }
        } while (o->x52 < i);
    }
    o->x56 = -0x8000;
    o->x58 = -0x8000;
}

void unitListWindowCursorToEntry(Menu* o, void* c) {
    HNode* n;
    HNode* first = o->list.next;
    n = first;
    while (n != (HNode*)&o->list.prev && n->val != c) {
        n = n->next;
    }
    if (n != (HNode*)&o->list.prev) {
        int k = 0;
        for (; first != n; first = first->next) {
            k++;
        }
        gridCursorToCellScrolling(o, (s16)k);
    }
}

u32 gridSelectedCellPos(Menu* o) {
    s16 q[2];
    s16 p[2];
    int w = ((MenuV*)o)->v44();
    int cols = o->x5c;
    int sel = o->x52;
    int top = o->x5a;
    int row = sel / cols;
    int h = o->x5e;
    int ox = o->x1e;
    int oy = o->x20;
    p[0] = w * (s16)(sel - row * cols) + ox;
    p[1] = h * (s16)((s16)row - top) + oy;
    uiNodeMapPoint(o, q, p);
    return *(u32*)q;
}

BOOL unitListWindowRowSelectable(Menu* o, int a) {
    BOOL r = 1;
    if (o->x7c != NULL) {
        r = o->x7c(a, o->x80) != 0;
    }
    return r;
}

void unitListWindowMarkerDraw(void* o, int x, int y, int w, int h, int k) {
    captionLabelDraw(x + (w >> 1), y + (h >> 1), w, 0x17, 0x19, 0x4c, k);
}

void unitListWindowBorderDraw(VO0* o) {
    o->v14();
    gfxStateBegin();
    gfxDepthAdd(3.0f);
    gfxStateEnd();
    unitListFrameDraw(0, 0, 0x10);
}

void unitListWindowUpdate(VO0* o) { o->v24(); }

void* unitFindSupportTargetUnit(void*);
s8 unitSupportIndexOfUnit(void*, void*);
int unitSupportAtThreshold(void*, int);

int partnerListWindowRowSelectable(Menu* o, void* a) {
    if (o->x7c != NULL) {
        return o->x7c((int)a, o->x80) != 0;
    }
    if (unitFindSupportTargetUnit(o->x84) == a) {
        return 1;
    }
    {
        s8 k = unitSupportIndexOfUnit(o->x84, a);
        if (k >= 0) {
            return unitSupportAtThreshold(o->x84, k);
        }
    }
    return 0;
}

void partnerListWindowBorderDraw(Menu* o) {
    ((VO0*)o)->v14();
    panelBorderDraw(0, 0, (s16)(o->xe - o->xa), (s16)(o->x10 - o->xc), 0x10);
}

int unitListWindowVisibleRows(void) { return 4; }

s16 unitListWindowCellWidth(Menu* o) {
    return (s16)(o->x16 - o->x12) / o->x5c;
}

void unitListWindowFinishNop(void) {}
void unitListWindowSetupNop(void) {}
int partnerListWindowVisibleRows(void) { return 10; }

}
