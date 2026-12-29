#include "game/names.h"
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
extern "C" {
void unitTilePastTarget(Unit*, Unit*, int, u8*, u8*);
void unitSetTilePosition(Unit*, int, int);
void unitMapPositionRefresh(Unit*);
void unitStatusSetSlotByIndex(void*, int, int);
int unitStatusCountActiveSlots(void*);
void battleInitFromTableWithUnit(void*, Unit*, int);
#if TARGET_PC
FE10_PROTO void badStatusCancelEffect(void*, p32arg);
#else
void badStatusCancelEffect(void*, int);
#endif
void supportPointsAwardPairAlt(Unit*, Unit*, int);
void procBuildPitFallSpawn(int, int, void*);
void* unitStatusSetSlotA(void*, Unit*, int);
Unit* battleSurvivorCombatant(void*);
Unit* battleDownedCombatant(void*);
void itemSlotCopyFull(Item*, Slot*);
void itemSlotDtor(Item*, int);
void unitItemAddWithFlags(Unit*, Item*, void*);
void itemListStoreDiscardingCheapestFlagged(Item*, void*);
Slot* battleUnitSecondSlotPtr(Unit*);
#if TARGET_PC
FE10_PROTO char * itemSlotNameText(Slot*);
FE10_PROTO char * itemSlotNameArticle(Slot*, int);
#else
int itemSlotNameText(Slot*);
int itemSlotNameArticle(Slot*, int);
#endif
int fn_80290D04(char*, int, const char*, ...);
void messageArgSetString(int, const void*);
int skillTableHasName(void*, void*);
void* messageTextResolveFormatted(const char*, int);
#if TARGET_PC
FE10_PROTO void procReportSpawn(void*, ptr32<const void>, void*, int);
#else
void procReportSpawn(void*, const char*, void*, int);
#endif
extern void* lbl_804CA4DC;
void unitFindDropTile(Unit*, u8*, u8*);
void muThrowSpawn(Unit*, int, int, int, int, void*);
void unitDropCarriedPartner(Unit*, int, int, int);
extern u8 lbl_804CB830;
extern u8 lbl_803EC898[];
void tradeItemNotice(Slot*, void*, void* unit);
void unitAddItemAndEquip(Unit*, Slot*);
int unitFindItemSlotById(Unit*, void*);
void unitRemoveItemSlot(Unit*, int);
void itemUseEffectApplyScript(Unit*, void*, void*);
void itemUseEffectFinishScript(Unit*, void*, void*);
void unitAnimModeRefresh(Unit*);
int unitSupportIndexOfUnit(Unit*, Unit*);
u8 unitSupportRankAt(Unit*, int);
char* strcpy(char*, const char*);
void fn_80291110(char*, const char*);
void* personDisplayName(void*);
void talkOpenById(char*, void*);
void talkWindowResetForMessage(char*);
extern char lbl_804CCE88[];
extern char lbl_804CCE8C[];
extern char lbl_804CCE90[];
extern char lbl_804CCE94[];

static inline int hpN(Hp* h) { return h->n; }
static inline int unitN(Unit* u) { return hpN(&u->h); }


void getoffPitfallBuildAndEndTurn(void* a) {
    Unit* u = lbl_803CA870.unit2;
    procBuildPitFallSpawn(u->x102, u->y103, a);
    unitStatusSetSlotA(lbl_803CA870.unit2->x110, lbl_803CA870.unit2, 1);
}

int battleDroppedItemTake(void* a) {
    Unit* s;
    Slot* it;
    int i;
    if (*(u32*)(lbl_803C8E80 + 0x15ec) & 0x100) return 0;
    s = battleSurvivorCombatant(lbl_803C8E80);
    if (s == 0) return 0;
    if (s->f4[8] == 1) return 0;
    it = battleDownedCombatant(lbl_803C8E80)->items;
    for (i = 0; i < 7; i++, it++) {
        if (it && it->data && it->f40) {
            if (s->f4[8] == 0) {
                Item t;
                itemSlotCopyFull(&t, it);
                unitItemAddWithFlags(s->u3f0, &t, a);
                itemSlotDtor(&t, -1);
            } else {
                Item t;
                itemSlotCopyFull(&t, it);
                itemListStoreDiscardingCheapestFlagged(&t, a);
                itemSlotDtor(&t, -1);
            }
            return 1;
        }
    }
    return 0;
}



static inline bool mode1(u8 m) { return m == 1; }
static inline bool mode2(u8 m) { return m == 2; }
static inline bool modeIs(u8 m) { return mode1(m) || mode2(m); }
static inline Slot* cmdItem() { return &lbl_803CA870.unit2->items[(s8)lbl_803CA870.item]; }


void itemTakeFromTargetToActor(void) {
    Slot* s = &lbl_803CA870.unit2->items[(s8)lbl_803CA870.item];
    s8 n;
    unitAddItemAndEquip(lbl_803CA870.unit, s);
    n = unitFindItemSlotById(lbl_803CA870.unit, s->data);
    unitRemoveItemSlot(lbl_803CA870.unit2, (s8)lbl_803CA870.item);
    lbl_803CA870.item = n;
}

void rodSeqUseItemEffectStart(u8* p) {
    void* d = lbl_803CA870.unit->items[(s8)lbl_803CA870.item].data;
#if TARGET_PC
    *(u32*)(p + 0x54) = fe10_c32((const void*)(d));
#else
    *(void**)(p + 0x54) = d;
#endif
    itemUseEffectApplyScript(lbl_803CA870.unit, d, p);
}

void rodSeqUseItemEffectFinish(u8* p) {
#if TARGET_PC
    itemUseEffectFinishScript(lbl_803CA870.unit, ((void*)fe10_p32(*(u32*)(p + 0x54))), p);
#else
    itemUseEffectFinishScript(lbl_803CA870.unit, *(void**)(p + 0x54), p);
#endif
    unitAnimModeRefresh(lbl_803CA870.unit);
}

struct Seq { u8 pad[0xc]; };
#if TARGET_PC
struct SeqTbl {
    u8 pad[0x38];
    FE10_P32(u8) base;
    int n;
};
#else
struct SeqTbl {
    u8 pad[0x38];
    u8* base;
    int n;
};
#endif


}
