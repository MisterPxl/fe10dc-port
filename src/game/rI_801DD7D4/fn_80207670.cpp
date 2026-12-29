#include "game/names.h"
// shopQuantityPanelBuild and neighbours: the shop buy flow. fn_802xxxxx pairs differ only in the list slot and callbacks.
#pragma auto_inline off
#pragma inline_max_size(20000)
extern "C" {
#include "game/rI_801DD7D4/fn_shop.h"
#ifndef FE10_SLOT   /* MWCC: the plain slot read (fe10/endian.h has the host one) */
#define FE10_SLOT(T, lv) *(T**)&lv
#endif
extern u8 lbl_8038E0E0[], lbl_8038C294[], lbl_8038CD98[];
extern s16 lbl_804CAA0C[1];
void* armyRelationTableBuild(void*, int);
struct Col { u8 r, g, b, a; Col& operator=(const Col& o) { if (this != &o) { r = o.r; g = o.g; b = o.b; a = o.a; } return *this; } };
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct Eff { FE10_P32(void) vt; int a4; int a8; u8 ac, ad; u8 pe[6]; s16 a14; u8 p16[2]; f32 a18, a1c; Col c; f32 a24; };
#else
struct Eff { void* vt; int a4; int a8; u8 ac, ad; u8 pe[6]; s16 a14; u8 p16[2]; f32 a18, a1c; Col c; f32 a24; };
#endif
struct LA0 { WF w; int a40, a44; s16 a48, a4a; u8 a4c; u8 p4d[3]; Eff m1; Eff m2; };
static inline void effB(Eff* m, int a8) {
    m->vt = lbl_8038C294;
    m->a4 = 0;
    m->a8 = a8;
    m->ac = 1;
    m->ad = 1;
    m->a14 = 0;
    m->a18 = 1.0f;
    m->a1c = 1.0f;
    m->c.r = 0x80; m->c.g = 0x80; m->c.b = 0x80; m->c.a = 0xff;
    m->a24 = 0.0f;
    ((VO0N*)m)->v0C();
}
static inline void effD(Eff* m) {
    m->vt = lbl_8038CD98;
    m->ad = 0;
    {
        Col k;
        k.r = 0x40; k.g = 0x40; k.b = 0x80; k.a = 0xff;
        m->c = k;
    }
}
static inline void effC(Eff* m, int a8) {
    m->vt = lbl_8038C294;
    m->a4 = 0;
    m->a8 = a8;
    m->ac = 1;
    m->ad = 1;
    m->a14 = 0;
    m->a18 = 1.0f;
    m->a1c = 1.0f;
    m->c.r = 0x80; m->c.g = 0x80; m->c.b = 0x80; m->c.a = 0xff;
    m->a24 = 0.0f;
}
static inline void effX(Eff* m, int a8) { effB(m, a8); effD(m); }
static inline LA0* newA() {
    Eff* m1; LA0* o = (LA0*)fn_80079150(0xa0);
    if (o != NULL) {
        wfInit(&o->w, 0x15c, 0x13, 0x23c, 0x3b, 0xe0, 0x28, 100, 0x10);
        o->w.vt = lbl_8038E0E0;
        o->a40 = 0;
        o->a44 = 0;
        o->a48 = 1;
        o->a4a = 0x63;
        o->a4c = 1;
m1 = &o->m1; effX(m1, 2);
{ Eff* m = &o->m2; effC(m, 3); ((VO0N*)m)->v0C(); effD(m); }
        ((Lst*)o)->v2C();
    }
    return o;
}
static inline const s16& minS(const s16& a, const s16& b) { if (b < a) return b; return a; }
extern u8* lbl_804CB810;
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct Un { u8 p[0xec]; int xec; u8 p2[4]; struct Un_xf4_t { u8 p[8]; u8 x8; }; FE10_P32(Un_xf4_t) xf4; };
#else
struct Un { u8 p[0xec]; int xec; u8 p2[4]; struct { u8 p[8]; u8 x8; }* xf4; };
#endif
static inline Un* unitAt(u8 id) { if (id != 0) return (Un*)(lbl_804CB810 + (id - 1) * 0x3f0); return NULL; }
static inline void give(int u, Item* it, s16& n) {
    while (n > 0 && (u8)unitCountItems(u) < 7) {
        unitAddItemByName(u, it->x0 != NULL ? *it->x0 : 0);
        n--;
    }
}
#if TARGET_PC   /* the list node holds a 32-bit item pointer */
#define SEL_ITEM(p) ((Item*)(void*)*(p))
#else
#define SEL_ITEM(p) *(Item**)p
#endif
struct SWa { u8 p[0x5e]; s16 cur[3]; };
struct SWb { u8 p[0x64]; s16 cur[6]; };
#define BODY_fn_80207670(FN, AT) \
void FN(Sc* o) { \
    int j; \
    int it; \
    int i; \
    int pr; \
    u8* bp; \
    VL* w; \
    s16 n; \
    u8 buf[0x10]; \
    w = FE10_SLOT(VL, o->x4c); \
    it = (int)*AT(w, w->v34()); \
    { \
        LA0* a = newA(); \
        o->x58 = (RO*)a; \
        if (a != NULL) a->w.rc++; \
    } \
    ((LA0*)o->x58)->w.id = 7; \
    ((LA0*)o->x58)->w.a28 = 4; \
    ((LA0*)o->x58)->a40 = 1; \
    ((LA0*)o->x58)->a4c = 0; \
    ((LA0*)o->x58)->w.sy = 0.0f; \
    ((LA0*)o->x58)->a44 = it; \
    pr = PRICE(o, it); \
    n = gameDataMoneyGet(lbl_803CAB38) / pr; \
    j = 0; \
    armyRelationTableBuild(buf, 4); \
    bp = buf; \
    for (i = 1; i <= 0xfe; i++) { \
        Un* u = unitAt(i); \
        if (u->xec != 0 && bp[u->xf4->x8] != 0) { \
            int k = 7 - (u8)unitCountItems((int)u); \
            if (j < k) j = k; \
        } \
    } \
    if (gameDataHasConvoy(lbl_803CAB38) != 0) { \
        j += avail2(); \
    } \
    { \
        s16 b = j; \
        s16 c = minS(n, b); \
        LA0* q = (LA0*)o->x58; \
        q->a4a = minS(c, *lbl_804CAA0C); \
    } \
    uiSlideTaskInsertEntry(o, w); \
    talkWindowResetForMessage(o->x64->x14); \
}
BODY_fn_80207670(shopQuantityPanelBuild, atA)
BODY_fn_80207670(shopQuantityPanelBuildSecond, atB)
#define BODY_fn_80208388(FN, AT) \
void FN(Sc* o) { \
    int it; \
    { \
        VL* w = FE10_SLOT(VL, o->x4c); \
        it = (int)*AT(w, w->v34()); \
    } \
    { \
        LA0* a = newA(); \
        o->x58 = (RO*)a; \
        if (a != NULL) a->w.rc++; \
    } \
    ((LA0*)o->x58)->w.id = 7; \
    ((LA0*)o->x58)->w.a28 = 4; \
    ((LA0*)o->x58)->a40 = 0; \
    ((LA0*)o->x58)->a4c = 0; \
    ((LA0*)o->x58)->w.sy = 0.0f; \
    ((LA0*)o->x58)->a44 = it; \
    ((LA0*)o->x58)->a48 = 1; \
    { \
        s16 one = 1; \
        LA0* q = (LA0*)o->x58; q->a4a = minS(one, *lbl_804CAA0C); \
    } \
}
BODY_fn_80208388(shopSingleCountPanelBuild, atA)
BODY_fn_80208388(shopSingleCountPanelBuildSecond, atB)
void shopQuantityPanelShow(void*);
void shopListPanesSlideInRefresh(void*);
void shopQuantityPanelShowSecond(void*);
void shopListPanesSlideInRefreshSecond(void*);
void shopListCursorSetSecond(void*, int);
#define MV(w, xv, yv) {     s16 y = yv;     Pt p;     p.x = xv;     p.y = y;     uiSlideTaskCreateModeC(o, w, &p, 0); }
#define BODY_fn_80209768(FN, NM, CN) \
void FN(Sc* o) { \
W* a; \
W* b; \
W* c; \
W* d; \
int* m; \
u32 cur; \
int k; \
     a = uiTaskWindowFindById(o, 3, 0);     b = uiTaskWindowFindById(o, 4, 0);     c = uiTaskWindowFindById(o, 6, 0);     d = uiTaskWindowFindById(o, 5, 0);     cur = unitListWindowEntryAtCursor(a);     uiTaskWindowUpdateFirst(o);     if (cur != unitListWindowEntryAtCursor(a)) {         cur = unitListWindowEntryAtCursor(a);         ((VS*)b)->v34(cur);         unitPanelModelAttach(d, cur);     }     if (!inputBlocked()) {         k = ((VS*)lbl_804CB5B8)->v48();         if ((k & 0x400) && cur != 0) {             SND(0x82);             if (((VS*)a)->v50(cur) == 0) {                 talkWindowResetForMessage(o->x64->x40);                 { m = (int*)o->x64->x74; W* p = uiTaskWindowFindById(o, -0x1000, 0); if (p != NULL) { p->x64 = (const char*)m; } }                 procScriptGotoState(o, 0x14);             } else {                 procScriptGotoState(o, 0x11);             }         } else if ((k & 0x4000) && gameDataHasConvoy(lbl_803CAB38) != 0) {             SND(0x82);             m = convoyListForCurrentArmy(); if (*m - itemListOccupiedCount(m) < ((W*)o->x58)->x48) {                 talkWindowResetForMessage(o->x64->x4c);                 { m = (int*)o->x64->x74; W* p = uiTaskWindowFindById(o, -0x1000, 0); if (p != NULL) { p->x64 = (const char*)m; } }                 procScriptGotoState(o, 0x16);             } else {                 procScriptGotoState(o, 0x12);             }         } else if ((k & 0x2000) && cur != 0) {             procBaseXinfoSpawn(cur, o, 1);             o->x5e = 0xf;             procScriptGotoState(o, 0x18);         } else if ((k & 0x1000) && cur != 0) {             procBaseUlistSpawn(cur, o);             o->x5e = 0xf;             procScriptGotoState(o, 0x19);         } else if (k & 0x800) {             if (((W*)o->x58)->x44p->x26 == 0xff) {                 MV(a, a->xa, -(s16)(a->x10 - a->xc) >> 2);                 MV(b, -0x34, b->xc);                 if (c != NULL) {                     MV(c, 0x1a4, c->xc);                 }                 MV(d, 0x17e, d->xc);                 NM(o);                 talkWindowResetForMessage(o->x64->x18);                 rectFadeProcSpawnIn(o->x68, 0xc);                 procScriptGotoState(o, 9);             } else {                 MV(a, a->xa, -(s16)(a->x10 - a->xc) >> 2);                 MV(b, -0x34, b->xc);                 if (c != NULL) {                     MV(c, 0x1a4, c->xc);                 }                 MV(d, 0x17e, d->xc);                 uiFadeTaskCreateOut(o, o->x58, 0);                 RELEASE(o);                 CN(o);                 talkWindowResetForMessage(o->x64->x10);                 rectFadeProcSpawnIn(o->x68, 0xc);                 { m = (int*)o->x64->x7c; W* p = uiTaskWindowFindById(o, -0x1000, 0); if (p != NULL) { p->x64 = (const char*)m; } }                 procScriptGotoState(o, 5);             }             SND(0x92);         }     } }
BODY_fn_80209768(shopRecipientInput, shopQuantityPanelShow, shopListPanesSlideInRefresh)
BODY_fn_80209768(shopRecipientInputSecond, shopQuantityPanelShowSecond, shopListPanesSlideInRefreshSecond)
#define BODY_fn_80209E28(FN, AT, SLOT, CNT, SW, CU, SETF) \
void FN(Sc* o) { \
    W* sel; \
    VL* w; \
    W* b; \
    Item* it; \
    Slot* l; \
    s16 count; \
    W* h; \
    int j; \
    s16 n2; \
    s16 n; \
    int pr; \
    int id; \
    int id2; \
    h = uiTaskWindowFindById(o, 5, 0); \
    switch (lbl_803CA870[0xc]) { \
    case 0x81: { \
        b = uiTaskWindowFindById(o, 3, 0); \
        w = FE10_SLOT(VL, o->x4c); \
        sel = (W*)o->x58; \
        it = SEL_ITEM(AT(w, w->v34())); \
        { \
            n = sel->x48; \
            pr = PRICE(o, (int)it); \
            gameDataMoneySet(lbl_803CAB38, gameDataMoneyGet(lbl_803CAB38) - pr * n); \
        } \
        { \
            n2 = sel->x48; \
            count = 0; \
            give(unitListWindowEntryAtCursor(b), (Item*)it, n2); \
            if (n2 > 0 && gameDataHasConvoy(lbl_803CAB38) != 0) { \
                while (n2 > 0 && avail2() > 0) { \
                    if (it->x0 != NULL) id2 = *it->x0; else id2 = 0; \
                    itemListAddItemByName(convoyListForCurrentArmy(), id2); \
                    n2--; \
                    count++; \
                } \
            } \
        } \
        { \
            u32* p; u32 v; \
            v = it->x26; \
            if (v != 0xff) { \
                p = (u32*)(lbl_803CAB38 + 0x104); \
                for (; v >= 0x20; v -= 0x20, p++) {} \
                *p |= 1 << v; \
                { \
                    l = (Slot*)((u8*)w + SLOT); \
                    for (j = 0; j < CNT; l++, j++) { \
                        LS* f = findIf(l->next, (LS*)&l->prev, B2(it)); \
                        if (f != (LS*)&l->prev) { \
                            f->prev->next = f->next; \
                            f->next->prev = f->prev; \
                            fn_80079210(f); \
                            { \
                                u32 sz = --l->size; \
                                s16& c = ((SW*)w)->cur[j]; \
                                if (c >= sz) c = sz - 1; \
                            } \
                            break; \
                        } \
                    } \
                } \
            } \
        } \
        { \
            int q = w->v34(); \
            SETF(w, *(s16*)((u8*)w + q * 2 + CU)); \
        } \
        if (count > 0) talkWindowResetForMessage(o->x64->x30); \
        if (h != NULL) uiSlideTaskMoveEntryToEnd(o, h); \
        break; \
    } \
    case 0x80: \
        talkWindowResetForMessage(o->x64->x24); \
        procScriptGotoState(o, 0xe); \
        break; \
    } \
}
BODY_fn_80209E28(shopWhomConfirmAnswer, atA, 0x74, 3, SWa, 0x5e, shopListCursorSet)
BODY_fn_80209E28(shopWhomConfirmAnswerSecond, atB, 0x80, 6, SWb, 0x64, shopListCursorSetSecond)
#define BODY_fn_8020A4C4(FN, AT, SLOT, CNT, SW, CU, SETF) \
void FN(Sc* o) { \
    W* sel; \
    VL* w; \
    Item* it; \
    W* h; \
    Slot* l; \
    int j; \
    s16 n; \
    int pr; \
    int id; \
    h = uiTaskWindowFindById(o, 5, 0); \
    switch (lbl_803CA870[0xc]) { \
    case 0x81: { \
        uiTaskWindowFindById(o, 3, 0); \
        w = FE10_SLOT(VL, o->x4c); \
        sel = (W*)o->x58; \
        it = SEL_ITEM(AT(w, w->v34())); \
        { \
            n = sel->x48; \
            pr = PRICE(o, (int)it); \
            gameDataMoneySet(lbl_803CAB38, gameDataMoneyGet(lbl_803CAB38) - pr * n); \
        } \
        { \
            s16 n2 = sel->x48; \
            if (n2 > 0 && gameDataHasConvoy(lbl_803CAB38) != 0) { \
                while (n2 > 0 && avail2() > 0) { \
                    int id2; \
                    if (it->x0 != NULL) id2 = *it->x0; else id2 = 0; \
                    itemListAddItemByName(convoyListForCurrentArmy(), id2); \
                    n2--; \
                } \
            } \
        } \
        { \
            u32* p; u32 v; \
            v = it->x26; \
            if (v != 0xff) { \
                p = (u32*)(lbl_803CAB38 + 0x104); \
                for (; v >= 0x20; v -= 0x20, p++) {} \
                *p |= 1 << v; \
                { \
                    l = (Slot*)((u8*)w + SLOT); \
                    for (j = 0; j < CNT; l++, j++) { \
                        LS* f = findIf(l->next, (LS*)&l->prev, B2(it)); \
                        if (f != (LS*)&l->prev) { \
                            f->prev->next = f->next; \
                            f->next->prev = f->prev; \
                            fn_80079210(f); \
                            { \
                                u32 sz = --l->size; \
                                s16& c = ((SW*)w)->cur[j]; \
                                if (c >= sz) c = sz - 1; \
                            } \
                            break; \
                        } \
                    } \
                } \
            } \
        } \
        { \
            int q = w->v34(); \
            SETF(w, *(s16*)((u8*)w + q * 2 + CU)); \
        } \
        if (h != NULL) uiSlideTaskMoveEntryToEnd(o, h); \
        break; \
    } \
    case 0x80: \
        talkWindowResetForMessage(o->x64->x24); \
        procScriptGotoState(o, 0xe); \
        break; \
    } \
}
BODY_fn_8020A4C4(shopWarehouseAnswer, atA, 0x74, 3, SWa, 0x5e, shopListCursorSet)
BODY_fn_8020A4C4(shopWarehouseAnswerSecond, atB, 0x80, 6, SWb, 0x64, shopListCursorSetSecond)
}
