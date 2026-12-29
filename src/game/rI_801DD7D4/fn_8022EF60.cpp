#include "game/names.h"
#include "game/rI_801DD7D4/types.h"
extern "C" {
typedef struct C4 { u8 r, g, b, a; } C4;
void* uiTaskWindowFindById(void*, int, int);
#if TARGET_PC
FE10_PROTO ptr32<const C4> forgeCardPanelItemBonusData(void*);
#else
const C4* forgeCardPanelItemBonusData(void*);
#endif
void* spriteCreateActive(void*, void*);
void* fn_80079150(u32);
void forgeStatChangePopup(void*, u8, int);
void forgeParamUpApply(void*, s8);
void soundSfxStart(const char*, f32);
void procScriptGotoState(void*, int);
#if TARGET_PC
FE10_PROTO ptr32<void> shopRowsWindowCursorSlot(void*);
#else
void* shopRowsWindowCursorSlot(void*);
#endif
void shopListWindowCtor(void*, int, int, int, int, int, int);
void itemSlotClearReturnSelf(void*);
void uiSlideTaskInsertEntry(void*, void*);
extern char lbl_80390AE8[];
extern u8 lbl_80390AB0[], lbl_8038F9A0[];
#if TARGET_PC
struct PS { u8 p[0x30]; s8 x30; u8 x31, x32, x33, x34; u8 p2[3]; FE10_P32(void) x38; FE10_P32(void) x3c; };
#else
struct PS { u8 p[0x30]; s8 x30; u8 x31, x32, x33, x34; u8 p2[3]; void* x38; void* x3c; };
#endif
void* procBaseForgeParamUpSpawn(void* o) {
    void* a = uiTaskWindowFindById(o, 0xe, 0);
    void* b = uiTaskWindowFindById(o, 3, 0);
    void* c = uiTaskWindowFindById(o, 0xb, 0);
    C4 col = *forgeCardPanelItemBonusData(a);
    PS* p = (PS*)spriteCreateActive(lbl_80390AB0, o);
    p->x30 = 0;
    p->x31 = col.r;
    p->x32 = col.g;
    p->x33 = col.b;
    p->x34 = col.a;
    p->x38 = b;
    p->x3c = c;
    return p;
}
#if TARGET_PC
struct V { uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
 void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v38(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a0); } };
#else
struct V { virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38(int); };
#endif
#if TARGET_PC   /* WF-family window: Wii layout (32-bit vptr word and pointer slots) */
struct WA { FE10_P32(void) vt; int rc; s16 x8; u8 p[0x1e]; s16 x28; u8 p2[0x46]; u8 x70[0x28]; FE10_P32(void) x98; int x9c; };
#else
struct WA { void* vt; int rc; s16 x8; u8 p[0x1e]; s16 x28; u8 p2[0x46]; u8 x70[0x28]; void* x98; int x9c; };
#endif
#if TARGET_PC
struct PO { u8 p[0x68]; FE10_P32(void) x68; FE10_P32(WA) x6c; };
#else
struct PO { u8 p[0x68]; void* x68; WA* x6c; };
#endif
void forgeShopTypeGridBuild(PO* o) {
    void* a = o->x68;
    WA* w = (WA*)fn_80079150(0xa0);
    if (w) {
        a = shopRowsWindowCursorSlot(a);
        shopListWindowCtor(w, 0x134, 0x66, 0x160, 0xda, 0x212, 1);
        w->vt = lbl_8038F9A0;
        itemSlotClearReturnSelf(w->x70);
        w->x98 = a;
        w->x9c = 0;
        ((V*)w)->v2c();
    }
    o->x6c = w;
    if (w) w->rc++;
    o->x6c->x8 = 1;
    o->x6c->x28 = 8;
    ((V*)o->x6c)->v38(0);
    uiSlideTaskInsertEntry(o, o->x6c);
}

#pragma pool_strings on
const char* dummy1(int i) {
    switch (i) {
    case 0: return "";
    case 1: return "MJID_FSHOP";
    case 2: return "RID_BASE_SHOP_TALK_CHIP";
    case 3: return "SFX_SYS_MISS1";
    case 4: return "SFX_SYS_SELECT1";
    case 5: return "SFX_SYS_CANCEL1";
    case 6: return "SFX_SYS_MSG_OK1";
    }
    return 0;
}
void* itemRecordByName(const char*);
#if TARGET_PC   /* team array (rH Team: head/tail/n, 12 bytes): 32-bit slots */
extern ptr32<void>* lbl_804CB814;
#else
extern void** lbl_804CB814;
#endif
extern u8 lbl_803CAB38[];
#if TARGET_PC
FE10_PROTO int unitRemoveFirstMatchingItem(void*, ptr32<const void>);
#else
int unitRemoveFirstMatchingItem(void*, void*);
#endif
int gameDataHasConvoy(void*);
#if TARGET_PC
struct Cv { int n; FE10_P32(struct It) a; };
#else
struct Cv { int n; struct It* a; };
#endif
Cv* convoyListForCurrentArmy(void);
void* itemSlotClear(void*);
#if TARGET_PC
struct It { FE10_P32(void) x0; u8 p[1]; u8 x5c : 5; u8 x5b : 1; u8 x5a : 2; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct It { void* x0; u8 p[1]; u8 x5a : 2; u8 x5b : 1; u8 x5c : 5; };
#endif
#if TARGET_PC
struct Un { u8 p[0xe8]; FE10_P32(Un) next; };
#else
struct Un { u8 p[0xe8]; Un* next; };
#endif
void forgeShopCoinConsume(void) {
        Un* nx;
    int off;
    void* k;
    int i;
    Un* u;
    k = itemRecordByName("IID_COIN");
    for (u = (Un*)lbl_804CB814[0]; u; u = nx) {
        nx = u->next;
        if (unitRemoveFirstMatchingItem(u, k)) return;
    }
    for (u = (Un*)lbl_804CB814[0xf]; u; u = nx) {
        nx = u->next;
        if (unitRemoveFirstMatchingItem(u, k)) return;
    }
    if (gameDataHasConvoy(lbl_803CAB38)) {
        i = 0;
        off = 0;
        for (; i < convoyListForCurrentArmy()->n; i++) {
            It* e = (It*)((u8*)convoyListForCurrentArmy()->a + off);
            if (e && e->x0 && !e->x5b && k == e->x0) {
                itemSlotClear(e);
                return;
            }
            off += 0x28;
        }
    }
}
struct W2 { u8 p[0x8]; s16 x8; s16 xa, xc, xe, x10; u8 p2[0x16]; s16 x28; };
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct P2 { u8 p[0x28]; s16 x28; u8 p2[6]; u8 x30; u8 x31; u8 x32; u8 p3[5]; struct P2_x38_t { u8 p[0x4c]; FE10_P32(W2) x4c[1]; }; FE10_P32(P2_x38_t) x38; };
#else
struct P2 { u8 p[0x28]; s16 x28; u8 p2[6]; u8 x30; u8 x31; u8 x32; u8 p3[5]; struct { u8 p[0x4c]; W2* x4c[1]; }* x38; };
#endif
void uiSliderTaskCreateModeB(void*, W2*, s16*, int);
void uiSliderTaskCreateModeC(void*, W2*, s16*, int);
void slideRowStep(P2* o) {
    W2* c = o->x38->x4c[(s8)o->x31];
    switch ((s8)o->x30) {
    case 0: {
        s16 p[2];
        int y = c->xc;
        int x = c->xa;
        s16 ny = y - 0x40;
        p[0] = x;
        p[1] = y;
        c->xe = x + (s16)(c->xe - c->xa);
        c->xa = x;
        c->x10 = ny + (s16)(c->x10 - c->xc);
        c->xc = ny;
        uiSliderTaskCreateModeB(o, c, p, 0);
        break;
    }
    case 1: {
        s16 p[2];
        int y = c->xc;
        int x = c->xa;
        int s = y + 0x40;
        p[0] = x;
        p[1] = s;
        uiSliderTaskCreateModeC(o, c, p, 0);
        break;
    }
    }
    o->x28 = 4;
    if (++*(s8*)&o->x31 == (s8)o->x32) {
        ++*(s8*)&o->x31;
    }
    if ((s8)o->x31 >= 5) {
        o->x28 = c->x28;
        int m = o->x30;
        if (m == 1) {
            procScriptGotoState(o, 4);
        } else {
            procScriptGotoState(o, 1);
        }
    }
}
}
