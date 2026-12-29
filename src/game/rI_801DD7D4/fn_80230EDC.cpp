#include "game/names.h"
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
#define FINI1(name, off) \
void name(Sm* s) { \
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0)); \
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) { \
        uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, 0, 0)); \
        talkWindowResetForMessage(((void*)fe10_p32(*(uint32_t*)(s->a88 + off)))); \
        soundSfxStart(lbl_80372600 + 0x52, 0.0f); \
        nodeUnblock(s); \
    } \
}
#else
#define FINI1(name, off) \
void name(Sm* s) { \
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0)); \
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) { \
        uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, 0, 0)); \
        talkWindowResetForMessage(*(void**)(s->a88 + off)); \
        soundSfxStart(lbl_80372600 + 0x52, 0.0f); \
        nodeUnblock(s); \
    } \
}
#endif
void itemListAddItem(int*, void*);
void uiSliderTaskCreateModeB(void*, void*, void*, int);
void uiSliderTaskCreateModeC(void*, void*, void*, int);
struct RW { u8 p[0xa]; s16 x0, y0, x1, y1; u8 p12[0x16]; s16 a28; };
#if TARGET_PC
struct Roll { u8 p[0x28]; s16 a28; u8 p2a[6]; u8 a30; s8 a31; s8 a32; u8 p33[5]; FE10_P32(u8) a38; };
#else
struct Roll { u8 p[0x28]; s16 a28; u8 p2a[6]; u8 a30; s8 a31; s8 a32; u8 p33[5]; u8* a38; };
#endif
void uiSliderTaskCreate(void*, void*, void*, int);
extern char lbl_80390B28[];
extern char lbl_80390B14[];
extern char lbl_80390B00[];
void forgeShopCoinConsume(void);
#if TARGET_PC
struct LV { FE10_P32(VO0N) v; };
#else
struct LV { VO0N* v; };
#endif
void forgeStatChangePopup(void*, int, int);
void forgeParamUpApply(void*, int);
extern char lbl_80390AE8[];
#if TARGET_PC
struct Ct { u8 p[0x30]; s8 a30; u8 a31, a32, a33, a34; u8 p35[3]; FE10_P32(void) a38; FE10_P32(void) a3c; };
#else
struct Ct { u8 p[0x30]; s8 a30; u8 a31, a32, a33, a34; u8 p35[3]; void* a38; void* a3c; };
#endif
#if TARGET_PC
FE10_PROTO ptr32<u8> forgeCardPanelItemBonusData(void*);
#else
u8* forgeCardPanelItemBonusData(void*);
#endif
void* spriteCreateActive(void*, void*);
extern u8 lbl_80390AB0[];
struct C4 { u8 a, b, c, d; C4& operator=(const C4& q) { a = q.a; b = q.b; c = q.c; d = q.d; return *this; } };
FINI1(forgeShopNoItemAck, 0x54)
FINI1(forgeShopNoPointAck, 0x5c)
void forgeShopTypeNoMoneyAck(Sm* s) {
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0));
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
        uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, 1, 0));
        soundSfxStart(lbl_80372600 + 0x52, 0.0f);
        nodeUnblock(s);
    }
}
#if TARGET_PC
struct Sm70 { u8 p[0x70]; FE10_P32(void) a70; };
#else
struct Sm70 { u8 p[0x70]; void* a70; };
#endif
void forgeShopParamNoMoneyAck(Sm70* s) {
    int b;
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0));
    b = lbl_804CB5B8->v48();
    if (!inputBlocked() && (b & 0xC00)) {
        uiSlideTaskMoveEntryToEnd(s, s->a70);
        soundSfxStart(lbl_80372600 + 0x52, 0.0f);
        nodeUnblock(s);
    }
}
#if TARGET_PC
#define FINI2(name, off) \
void name(Sm* s) { \
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0)); \
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) { \
        uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, 6, 0)); \
        talkWindowResetForMessage(((void*)fe10_p32(*(uint32_t*)(s->a88 + off)))); \
        setHelpV(s, ((const char*)fe10_p32(*(uint32_t*)(s->a88 + 0x90)))); \
        soundSfxStart(lbl_80372600 + 0x52, 0.0f); \
        nodeUnblock(s); \
    } \
}
#else
#define FINI2(name, off) \
void name(Sm* s) { \
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0)); \
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) { \
        uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, 6, 0)); \
        talkWindowResetForMessage(*(void**)(s->a88 + off)); \
        setHelpV(s, *(const char**)(s->a88 + 0x90)); \
        soundSfxStart(lbl_80372600 + 0x52, 0.0f); \
        nodeUnblock(s); \
    } \
}
#endif
FINI2(forgeShopItemMaxAck, 0x6c)
void forgeShopRosterRefreshAck(Sm* s) {
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0));
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
        uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, 6, 0));
#if TARGET_PC
        setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0x90))));
#else
        setHelpV(s, *(const char**)(s->a88 + 0x90));
#endif
        soundSfxStart(lbl_80372600 + 0x52, 0.0f);
        nodeUnblock(s);
    }
}
FINI2(forgeShopWarehouseFullAck, 0x80)
void forgeShopRosterRefreshStep(Sm* s) {
    uiSlideTaskMoveEntryToEnd(s, uiTaskWindowFindById(s, -0x1000, 0));
    if (!inputBlocked() && (lbl_804CB5B8->v48() & 0xC00)) {
#if TARGET_PC
        talkWindowResetForMessage(((void*)fe10_p32(*(u32*)(s->a88 + 0x74))));
#else
        talkWindowResetForMessage(*(void**)(s->a88 + 0x74));
#endif
        soundSfxStart(lbl_80372600 + 0x52, 0.0f);
#if TARGET_PC
        setHelpV(s, ((const char*)fe10_p32(*(u32*)(s->a88 + 0xa8))));
#else
        setHelpV(s, *(const char**)(s->a88 + 0xa8));
#endif
        nodeUnblock(s);
    }
}
void forgeShopCoinAnswer(void* s) {
    WY* a = (WY*)uiTaskWindowFindById(s, 3, 0);
    WY* b = (WY*)uiTaskWindowFindById(s, 0xb, 0);
    mvx(s, a, 0x198, a->y, 0);
    mvx(s, b, 0x19d, b->y, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        break;
    case 0x80:
        procScriptGotoState(s, 0x1c);
        break;
    }
}
struct WF { u8 p[0xa]; s16 x, y; u8 pe[0x1a]; s16 a28; };
void forgeShopPanesSlideOut(void* s) {
    WF* a = (WF*)uiTaskWindowFindById(s, 0xd, 0);
    WF* b = (WF*)uiTaskWindowFindById(s, 0xe, 0);
    WF* c = (WF*)uiTaskWindowFindById(s, 3, 0);
    WF* d = (WF*)uiTaskWindowFindById(s, 0xb, 0);
    a->a28 = 8;
    mvx(s, (WY*)a, 0x14, a->y, 0);
    mvx(s, (WY*)b, -0x2c, b->y, 0);
    mvx(s, (WY*)c, 0x198, c->y, 0);
    mvx(s, (WY*)d, 0x19d, d->y, 0);
}
int gameDataHasConvoy(void*);
int* convoyListForCurrentArmy(void);
int itemListOccupiedCount(int*);
int unitCountItems(void*);
int warehouseRecipientCanReceiveItem(void* u, int n) {
    u8 t;
    int r;
    if (gameDataHasConvoy(lbl_803CAB38) != 0) {
        int* p = convoyListForCurrentArmy();
        n -= *p - itemListOccupiedCount(p);
        if (n < 0) n = 0;
    }
    t = 7 - unitCountItems(u);
    r = 0;
    if (t != 0 && n <= t) r = 1;
    return r;
}
void* unitListWindowEntryAtCursor(void*);
void unitAddItemAndEquip(void*, void*);
void forgeGiveItemToUnitAnswer(void* s) {
    void* w = uiTaskWindowFindById(s, 8, 0);
    switch (lbl_803CA870[0xc]) {
    case 0x81:
        unitAddItemAndEquip(unitListWindowEntryAtCursor(uiTaskWindowFindById(s, 6, 0)), (u8*)s + 0x40);
        if (w != NULL) uiSlideTaskMoveEntryToEnd(s, w);
        break;
    case 0x80:
        procScriptGotoState(s, 0x22);
        break;
    }
}
void* gameDataSettingsPtr(void*);
#if TARGET_PC
FE10_PROTO void unitListWindowCursorToEntry(void*, p32arg);
#else
void unitListWindowCursorToEntry(void*, int);
#endif
struct S81 { u8 p[0x81]; u8 a81; };
void forgeShopUnitListCursorSyncGoto(S81* s) {
    VO0N* a = (VO0N*)uiTaskWindowFindById(s, 6, 0);
    VO0N* b = (VO0N*)uiTaskWindowFindById(s, 7, 0);
    unitListWindowCursorToEntry(a, *(int*)((u8*)gameDataSettingsPtr(lbl_803CAB38) + 0x28));
    ((VO0*)b)->v34((int)unitListWindowEntryAtCursor(a));
    procScriptGotoState(s, s->a81);
}
void itemSlotClear(void*);
void unitCompactItems(void*);
struct Ite { u32 id; u8 a4; u8 a5; u8 p[0x22]; };
int unitRemoveFirstMatchingItem(u8* u, u32 id) {
    int r = 0;
    Ite* it = (Ite*)(u + 0x1bc);
    int i;
    for (i = 0; i < 7; i++, it++) {
        if (it == NULL) break;
        if (it->id == 0) break;
        if (!((it->a5 >> 5) & 1) && id == it->id) {
            itemSlotClear(it);
            unitCompactItems(u);
            r = 1;
            break;
        }
    }
    return r;
}
void forgeCardCloseStart(Roll* o) {
    u8* t = o->a38;
    int i;
    for (i = 0; i < 5; i++, t += 4) {
#if TARGET_PC
        RW* w = ((RW*)fe10_p32(*(u32*)(t + 0x4c)));
#else
        RW* w = *(RW**)(t + 0x4c);
#endif
        if (i != o->a32) {
            XY p;
            w->a28 = 0x1e;
            p.x = 0xf0;
            p.y = 0;
            uiSliderTaskCreate(o, w, &p, 0);
        }
    }
    soundSfxStart(lbl_80390B14, 0.0f);
    o->a28 = 0x1e;
}
void procFlipForgeCardSpawn(void*, int, int, void*, int);
void forgeCardTurnStart(Roll* o) {
    u8* t = o->a38;
    int i;
    for (i = 0; i < 5; i++, t += 4) {
#if TARGET_PC
        RW* w = ((RW*)fe10_p32(*(u32*)(t + 0x4c)));
#else
        RW* w = *(RW**)(t + 0x4c);
#endif
        if (i != o->a32) {
            w->a28 = 0x1e;
            procFlipForgeCardSpawn(w, 0, 0x1e, o, 0);
        }
    }
    soundSfxStart(lbl_80390B00, 0.0f);
    o->a28 = 0x1e;
}
}
