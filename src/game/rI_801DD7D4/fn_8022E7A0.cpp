#include "game/names.h"
#if TARGET_PC
#include "fe10/vcall.h"
#endif
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
void fn_80079210(void*);
void* uiTaskWindowFindById(void*, int, int);
void procScriptGotoState(void*, int);
void nodeUnblock(void*);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void talkWindowResetForMessage(void*);
void soundSfxStart(const char*, f32);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void uiBrightnessTaskCreate(void*, void*, int, f32);
void uiFadeTaskCreateOut(void*, void*, int);
#if TARGET_PC
extern VO0NW* lbl_804CB5B8;
#else
extern VO0N* lbl_804CB5B8;
#endif
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803CAB38[0x988];
extern char lbl_80372600[];
struct XY { s16 x, y; };
#if TARGET_PC
struct Wi { u8 p[0x40]; FE10_P32(const char) a40; u8 p44[0x20]; FE10_P32(const char) a64; };
#else
struct Wi { u8 p[0x40]; const char* a40; u8 p44[0x20]; const char* a64; };
#endif
struct WY { u8 p[0xa]; s16 x, y; };
#if TARGET_PC
struct Sm { u8 p[0x88]; FE10_P32(u8) a88; };
#else
struct Sm { u8 p[0x88]; u8* a88; };
#endif
static inline void mvx(void* s, WY* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeC(s, w, &p, f); }
static inline void setHelpV(void* s, const char* str) { Wi* h = (Wi*)uiTaskWindowFindById(s, -0x1000, 0); if (h != NULL) h->a64 = str; }
#if TARGET_PC
class V38 { public: uint32_t fe10_vt; void v38(int a) { fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a); } };   /* rI window objects: 32-bit MWCC vptr */
class V382 { public: uint32_t fe10_vt; void v38(int a, int b) { fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a, b); } };
#else
#define SL12 virtual int s08(); virtual int s0C(); virtual int s10(); virtual int s14(); virtual int s18(); virtual int s1C(); virtual int s20(); virtual int s24(); virtual int s28(); virtual int s2C(); virtual int s30(); virtual int s34();
class V38 { public: SL12 virtual void v38(int); };
class V382 { public: SL12 virtual void v38(int, int); };
#endif
void uiSlideTaskInsertEntry(void*, void*);
void uiSlideTaskCreateModeB(void*, void*, void*, int);
void uiFadeTaskCreate(void*, void*, int);
void* fn_80079150(int);
#if TARGET_PC
struct Node { u8 pad[0x2c]; f32 x2c, x30, x34; u8 pad38[4]; FE10_P32(Node) parent; };
#else
struct Node { u8 pad[0x2c]; f32 x2c, x30, x34; u8 pad38[4]; Node* parent; };
#endif
f32 uiWindowChainAlpha(Node*);
#define animY(s, a, k) { \
    f32 v3; f32 v2; f32 v1; f32 v0; Node* p; Node* q; Node* r; Node* o; \
    v0 = a->x30; p = a->parent; \
    if (p) { v1 = p->x30; q = p->parent; if (q) { v2 = q->x30; r = q->parent; if (r) { v3 = r->x30; o = r->parent; if (o) { v3 *= uiWindowChainAlpha(o); } v2 *= v3; } v1 *= v2; } v0 *= v1; } \
    if (k != v0) uiFadeTaskCreate(s, a, 0); \
}
#if TARGET_PC
struct SM { u8 p[0x40]; u8 a40[0x28]; FE10_P32(void) a68; FE10_P32(void) a6c; FE10_P32(void) a70; FE10_P32(void) a74; FE10_P32(void) a78; u8 p7c[8]; f32 a84; FE10_P32(u8) a88; };
#else
struct SM { u8 p[0x40]; u8 a40[0x28]; void* a68; void* a6c; void* a70; void* a74; void* a78; u8 p7c[8]; f32 a84; u8* a88; };
#endif
static inline void mv(void* s, WY* w, s16 x, s16 y, int f) { XY p; p.x = x; p.y = y; uiSlideTaskCreateModeB(s, w, &p, f); }
#if TARGET_PC
FE10_PROTO ptr32<void> shopRowsWindowCursorSlot(void*);
#else
void* shopRowsWindowCursorSlot(void*);
#endif
void* shopListWindowCtor(void*, int, int, int, int, int, int);
void itemSlotClearReturnSelf(void*);
extern u8 lbl_8038F9A0[];
extern u8 lbl_8038F8D0[];
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct LW { FE10_P32(void) vt; int rc; s16 id; u8 p[0x1e]; s16 a28; };
#else
struct LW { void* vt; int rc; s16 id; u8 p[0x1e]; s16 a28; };
#endif
void forgeShopKindListShow(SM* s) {
    WY* a = (WY*)uiTaskWindowFindById(s, 0, 0);
    if (a == NULL) {
        a = (WY*)s->a68;
        uiSlideTaskInsertEntry(s, a);
    }
    if (a->x != 0xe0) mv(s, a, 0xe0, a->y, 0);
    {
        WY* b = (WY*)uiTaskWindowFindById(s, 4, 0);
        if (b == NULL) {
            b = (WY*)s->a78;
            uiSlideTaskInsertEntry(s, b);
        }
        if (b->x != 0x14e) mv(s, b, 0x14e, b->y, 0);
        *(int*)((u8*)b + 0x44) = -1;
    }
    {
        Node* c = (Node*)uiTaskWindowFindById(s, 5, 0);
        if (c == NULL) {
            c = (Node*)s->a74;
            uiSlideTaskInsertEntry(s, c);
        }
        animY(s, c, 1.0f);
    }
    uiSlideTaskMoveEntryToEnd(s, a);
#if TARGET_PC
    setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0x8c))));
#else
    setHelpV(s, *(const char**)(s->a88 + 0x8c));
#endif
}
void forgeShopKindListSlideIn(SM* s) {
    WY* a = (WY*)uiTaskWindowFindById(s, 0, 0);
    if (a == NULL) {
        a = (WY*)s->a68;
        uiSlideTaskInsertEntry(s, a);
    }
    if (a->x != 0xe0) mv(s, a, 0xe0, a->y, 0);
    ((V38*)a)->v38(0);
    {
        WY* b = (WY*)uiTaskWindowFindById(s, 4, 0);
        if (b == NULL) {
            b = (WY*)s->a78;
            uiSlideTaskInsertEntry(s, b);
        }
        if (b->x != 0x14e) mv(s, b, 0x14e, b->y, 0);
        *(int*)((u8*)b + 0x44) = -1;
    }
    {
        Node* c = (Node*)uiTaskWindowFindById(s, 5, 0);
        if (c == NULL) {
            c = (Node*)s->a74;
            uiSlideTaskInsertEntry(s, c);
        }
        animY(s, c, 1.0f);
    }
    uiSlideTaskMoveEntryToEnd(s, a);
#if TARGET_PC
    setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0x8c))));
#else
    setHelpV(s, *(const char**)(s->a88 + 0x8c));
#endif
}
void* shopGridCellItem(void*);
void itemSlotInit(void*, void*);
int itemSlotTotalPrice(void*);
void forgeShopTypeGridShow(SM* s) {
    WY* a = (WY*)uiTaskWindowFindById(s, 1, 0);
    if (a == NULL) {
        a = (WY*)s->a6c;
        uiSlideTaskInsertEntry(s, a);
    }
    if (a->x != 0xe0) mv(s, a, 0xe0, a->y, 1);
    {
        void* it = shopGridCellItem(a);
        u8* w = (u8*)uiTaskWindowFindById(s, 4, 0);
        if (it != NULL) {
            itemSlotInit(s->a40, it);
            *(int*)(w + 0x44) = s->a84 * (f32)itemSlotTotalPrice(s->a40);
        }
    }
    uiSlideTaskMoveEntryToEnd(s, a);
#if TARGET_PC
    talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x10))));
#else
    talkWindowResetForMessage(*(void**)(s->a88 + 0x10));
#endif
#if TARGET_PC
    setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0x8c))));
#else
    setHelpV(s, *(const char**)(s->a88 + 0x8c));
#endif
}
void forgeShopParamEditShow(SM* s) {
    WY* a = (WY*)uiTaskWindowFindById(s, 2, 0);
    if (a == NULL) {
        a = (WY*)s->a70;
        uiSlideTaskInsertEntry(s, a);
    }
    if (a->x != 0xe0) mv(s, a, 0xe0, a->y, 0);
    uiSlideTaskMoveEntryToEnd(s, a);
#if TARGET_PC
    talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x18))));
#else
    talkWindowResetForMessage(*(void**)(s->a88 + 0x18));
#endif
#if TARGET_PC
    setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0x98))));
#else
    setHelpV(s, *(const char**)(s->a88 + 0x98));
#endif
}
void gameDataMoneySet(void*, int);
int gameDataMoneyGet(void*);
void forgeShopConfirmAnswer(SM* s) {
    int n;
    V38* l = (V38*)s->a70;
    WY* a = (WY*)uiTaskWindowFindById(s, 3, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
#if TARGET_PC
        talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x20))));
#else
        talkWindowResetForMessage(*(void**)(s->a88 + 0x20));
#endif
#if TARGET_PC
        setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0xa4))));
#else
        setHelpV(s, *(const char**)(s->a88 + 0xa4));
#endif
        {
            n = *(int*)((u8*)uiTaskWindowFindById(s, 4, 0) + 0x44);
            gameDataMoneySet(lbl_803CAB38, gameDataMoneyGet(lbl_803CAB38) - n);
        }
        l->v38(0);
        break;
    case 0x80:
        mvx(s, a, 0x198, a->y, 0);
        procScriptGotoState(s, 0xe);
        break;
    }
}
#if TARGET_PC
FE10_PROTO p32ret itemRecordByName(const char*);
#else
int itemRecordByName(const char*);
#endif
int shopItemOwnedCount(int);
void forgeShopCoinOwnedBranch(void* s) {
    WY* a = (WY*)uiTaskWindowFindById(s, 3, 0);
    WY* b = (WY*)uiTaskWindowFindById(s, 4, 0);
    if (shopItemOwnedCount(itemRecordByName(lbl_80372600 + 0x62)) > 0) {
        procScriptGotoState(s, 0x11);
    } else {
        mvx(s, a, 0x198, a->y, 0);
        procScriptGotoState(s, 0x1c);
    }
    mvx(s, b, 0x1a2, b->y, 0);
}
void shopItemListWindowSetSelected(void*, void*);
void messageArgSetInt(int, int);
void forgeShopAskConfirm(SM* s) {
    u8* n = (u8*)uiTaskWindowFindById(s, 4, 0);
    u8* o = (u8*)fn_80079150(0x8c);
    if (o != NULL) {
        shopListWindowCtor(o, 0x198, 0x66, 0x104, 0xda, 0x1e0, 1);
#if TARGET_PC
        *(uint32_t*)(o) = fe10_c32((const void*)(lbl_8038F8D0));
#else
        *(void**)o = lbl_8038F8D0;
#endif
        o[0x74] = 0;
        *(int*)(o + 0x88) = 0;
        ((VO0N*)o)->v2C();
    }
    ((LW*)o)->id = 3;
    ((LW*)o)->a28 = 8;
#if TARGET_PC
    shopItemListWindowSetSelected(o, ((void*)fe10_p32(*(u32*)((u8*)s->a70 + 0x70))));
#else
    shopItemListWindowSetSelected(o, *(void**)((u8*)s->a70 + 0x70));
#endif
    uiSlideTaskInsertEntry(s, o);
    mv(s, (WY*)o, 0x144, ((WY*)o)->y, 1);
    messageArgSetInt(0, *(int*)(n + 0x44));
#if TARGET_PC
    talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x1c))));
#else
    talkWindowResetForMessage(*(void**)(s->a88 + 0x1c));
#endif
}
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WF { FE10_P32(void) vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26; s16 a28; u8 p2a[2]; f32 sx, sy, sz; int flags; int a3c; };
#else
struct WF { void* vt; int rc; s16 id; s16 x0, y0, x1, y1; s16 ix0, iy0, ix1, iy1; s16 a1a, a1c, tx, ty; u8 c[4]; s16 a26; s16 a28; u8 p2a[2]; f32 sx, sy, sz; int flags; int a3c; };
#endif
extern u8 lbl_8038CB1C[];
static inline void wfInit(WF* w, s16 x0, s16 y0, s16 x1, s16 y1, s16 ix1, s16 iy1, s16 a26, int fl) {
    w->rc = 0;
    w->vt = lbl_8038CB1C;
    w->id = -1;
    w->x0 = x0; w->y0 = y0; w->x1 = x1; w->y1 = y1;
    w->ix0 = 0; w->iy0 = 0; w->ix1 = ix1; w->iy1 = iy1;
    w->a1a = 0; w->a1c = 0; w->tx = 0; w->ty = 0;
    w->c[0] = 0xff; w->c[1] = 0xff; w->c[2] = 0xff; w->c[3] = 0xff;
    w->a26 = a26; w->a28 = 0;
    w->sx = 1.0f; w->sy = 1.0f; w->sz = 1.0f;
    w->flags = fl; w->a3c = 0;
}
extern u8 lbl_8038F898[];
extern char lbl_80390B4C[];
struct G1 { WF w; s8 a40; int a44; u8 a48; };
void forgeShopCoinPanelBuild(SM* s) {
    G1* o = (G1*)fn_80079150(0x50);
    if (o != NULL) {
        wfInit(&o->w, 0x19d, 0x13c, 0x293, 0x19c, 0xf6, 0x60, 0x1c2, 0x10);
        o->w.vt = lbl_8038F898;
        o->a40 = -1;
        o->a44 = itemRecordByName(lbl_80390B4C);
        o->a48 = 0;
        ((VO0N*)o)->v2C();
    }
    o->w.id = 0xb;
    o->w.a28 = 8;
    o->a40 = 1;
    uiSlideTaskInsertEntry(s, o);
#if TARGET_PC
    setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0xa4))));
#else
    setHelpV(s, *(const char**)(s->a88 + 0xa4));
#endif
}
}
