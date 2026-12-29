#include "game/names.h"
/* wip near misses for fn_801F4148.cpp (whole file kept so declarations stay together):
   useItemConfirmAnswer: 2 wrong reference(s); 10 of 55 words differ
   useItemListClose: 20 of 56 words differ
*/
#include "game/rI_801DD7D4/types.h"
#include "game/rI_801DD7D4/vobj.h"
#pragma auto_inline off

extern "C" {

#if TARGET_PC
typedef struct RangeState {
    FE10_P32(void) x0;
    FE10_P32(void) x4;
    u8 pad8[4];
    u8 xc;
    u8 pad_d;
    u8 xe;
    u8 padf[0x1c - 0xf];
    int x1c;
    u8 pad20[0x130 - 0x20];
} RangeState;
#else
typedef struct RangeState {
    void* x0;
    void* x4;
    u8 pad8[4];
    u8 xc;
    u8 pad_d;
    u8 xe;
    u8 padf[0x1c - 0xf];
    int x1c;
    u8 pad20[0x130 - 0x20];
} RangeState;
#endif
extern RangeState lbl_803CA870;
extern char lbl_804CA990[8];
extern char lbl_804CA988[8];
extern char lbl_8036F03C[];
void unitAnimRecordStartByName(void*, const char*, int, int, int);
void unitPanelModelAttach(void*, void*);
void procScriptGotoState(void*, int);
void uiSlideTaskMoveEntryToEnd(void*, void*);
void* uiTaskWindowFindById(void*, int, int);
int unitItemListFirstEmptySlot(void*);
int unitItemListNextSlot(void*, int);
void* unitItemListSelectedSlot(void*);
void uiSlideTaskCreateModeC(void*, void*, void*, int);
void actionStateSet(void*, int);
void actionExecuteMain(void*, void*);
int unitCanUseWeaponOrStaff(void*, int);
int itemUseEffectUsableNow(void*, int);
void procChildCountInc(void*);

#if TARGET_PC
typedef struct Sub { u8 pad[0x40]; FE10_P32(void) x40; } Sub;
#else
typedef struct Sub { u8 pad[0x40]; void* x40; } Sub;
#endif
#if TARGET_PC
typedef struct Proc {
    u8 pad[0x44];
    FE10_P32(Sub) x44;
    u8 pad48[4];
    FE10_P32(struct LM) x4c;
    u8 pad50[4];
    FE10_P32(void) x54;
    u8 pad58[4];
    FE10_P32(void) x5c;
} Proc;
#else
typedef struct Proc {
    u8 pad[0x44];
    Sub* x44;
    u8 pad48[4];
    struct LM* x4c;
    u8 pad50[4];
    void* x54;
    u8 pad58[4];
    void* x5c;
} Proc;
#endif
#if TARGET_PC
typedef struct LM {
    u8 pad[0xa];
    s16 xa, xc;
    u8 pade[0x4c - 0xe];
    u8 x4c;
    u8 pad4d[3];
    s16 x50;
    u8 pad52[2];
    s16 x54, x56;
    u8 pad58[0x60 - 0x58];
    int x60;
    FE10_P32(const char) x64;
    u8 pad68[0x74 - 0x68];
    FE10_P32(void) x74;
    FE10_P32(void) x78;
} LM;
#else
typedef struct LM {
    u8 pad[0xa];
    s16 xa, xc;
    u8 pade[0x4c - 0xe];
    u8 x4c;
    u8 pad4d[3];
    s16 x50;
    u8 pad52[2];
    s16 x54, x56;
    u8 pad58[0x60 - 0x58];
    int x60;
    const char* x64;
    u8 pad68[0x74 - 0x68];
    void* x74;
    void* x78;
} LM;
#endif

static inline void lmFilter(LM* m, void* f, void* a) {
    m->x74 = f;
    m->x78 = a;
}

void tradePartnerAnimsStopAndLeave(Proc* o) {
    if (lbl_803CA870.x0 != NULL) {
        unitAnimRecordStartByName(lbl_803CA870.x0, lbl_804CA990, 4, 0, 0);
    }
    if (lbl_803CA870.x4 != NULL) {
        unitAnimRecordStartByName(lbl_803CA870.x4, lbl_804CA988, 4, 0, 0);
    }
    if (o->x44 != NULL && o->x44->x40 != NULL) {
        unitPanelModelAttach(o->x44, o->x44->x40);
    }
    procScriptGotoState(o, 0xb);
}

void outfitProcNopTrade(void) {}

void animsStopAndLeaveState(Proc* o) {
    if (lbl_803CA870.x0 != NULL) {
        unitAnimRecordStartByName(lbl_803CA870.x0, lbl_804CA990, 4, 0, 0);
    }
    if (lbl_803CA870.x4 != NULL) {
        unitAnimRecordStartByName(lbl_803CA870.x4, lbl_804CA988, 4, 0, 0);
    }
    if (o->x44 != NULL && o->x44->x40 != NULL) {
        unitPanelModelAttach(o->x44, o->x44->x40);
    }
    procScriptGotoState(o, 0xf);
}

#if TARGET_PC
typedef struct Slot { u32 id; u8 x4; u8 pad : 7; u8 b7 : 1; } Slot;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct Slot { u32 id; u8 x4; u8 b7 : 1; u8 pad : 7; } Slot;
#endif

u8 itemSlotUsableBy(Slot* s, void* a) {
    if (s == NULL || s->id == 0) {
        return 0;
    }
    return unitCanUseWeaponOrStaff(a, s->id);
}

void outfitMenuPauseForEquip(Proc* o) { procChildCountInc(o->x5c); }

void equipItemListOpen(Proc* o) {
    LM* m = o->x4c;
    const char* s;
    LM* p;
    m->x4c = 1;
    lmFilter(m, itemSlotUsableBy, lbl_803CA870.x0);
    m->x50 = unitItemListNextSlot(m, 0);
    uiSlideTaskMoveEntryToEnd(o, m);
    s = lbl_8036F03C + 0x101;
    p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
    if (p != NULL) {
        p->x64 = s;
    }
}

BOOL itemSlotIsEquipped(Slot* s) {
    if (s == NULL || s->id == 0) {
        return 0;
    }
    return s->b7 != 0;
}

void outfitMenuPauseForUnequip(Proc* o) { procChildCountInc(o->x5c); }

void unequipItemListOpen(Proc* o) {
    LM* m = o->x4c;
    const char* s;
    LM* p;
    m->x4c = 1;
    lmFilter(m, itemSlotIsEquipped, lbl_803CA870.x0);
    m->x50 = unitItemListNextSlot(m, 0);
    uiSlideTaskMoveEntryToEnd(o, m);
    s = lbl_8036F03C + 0x12d;
    p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
    if (p != NULL) {
        p->x64 = s;
    }
}

u8 useItemHolderItemUsableCheck(Slot* s, void* a) {
    if (s == NULL || s->id == 0) {
        return 0;
    }
    return itemUseEffectUsableNow(a, s->id);
}

void useItemConfirmAnswer(Proc* o) {
    RangeState* r = &lbl_803CA870;
    switch (r->xc) {
    case 0x81: {
        LM* m = o->x4c;
        if (unitItemListSelectedSlot(m) != NULL) {
            r->x4 = lbl_803CA870.x0;
            actionStateSet(r, 4);
            r->xe = m->x50;
            r->x1c = m->x50;
            actionExecuteMain(r, o);
        }
        break;
    }
    case 0x80:
        procScriptGotoState(o, 0x1a);
        break;
    }
    {
        const char* s = lbl_8036F03C + 0x15b;
        LM* p = (LM*)uiTaskWindowFindById(o, -0x1000, 0);
        if (p != NULL) {
            p->x64 = s;
        }
    }
}

static inline void lmMove(Proc* o, LM* p, s16 x, int f) {
    if (p->xa != x) {
        s16 q[2];
        q[0] = x;
        q[1] = p->xc;
        uiSlideTaskCreateModeC(o, p, q, f);
    }
}

void useItemListClose(Proc* o) {
    LM* m = o->x4c;
    m->x4c = 0;
    lmFilter(m, NULL, NULL);
    m->x50 = unitItemListNextSlot(m, 0);
    lmMove(o, (LM*)uiTaskWindowFindById(o, 0x107, 0), 0x191, 1);
    lmMove(o, (LM*)uiTaskWindowFindById(o, 0x108, 0), 0x185, 0);
    uiSlideTaskMoveEntryToEnd(o, m);
}

}
