#include "game/names.h"
/* actionShoveLandingApply (round 19, exact). Parent declarations from rT_80026898/fn_80047164.cpp. */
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
#if TARGET_PC
FE10_PROTO void unitStatusSetSlotA(void*, Unit*, int);
#else
void* unitStatusSetSlotA(void*, Unit*, int);
#endif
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
void getoffPitfallBuildAndEndTurn(void* a);

int battleDroppedItemTake(void* a);




static inline bool mode1(u8 m) { return m == 1; }
static inline bool mode2(u8 m) { return m == 2; }
static inline bool modeIs(u8 m) { return mode1(m) || mode2(m); }
static inline Slot* cmdItem() { return &lbl_803CA870.unit2->items[(s8)lbl_803CA870.item]; }
void itemTakeFromTargetToActor(void);

void rodSeqUseItemEffectStart(u8* p);

void rodSeqUseItemEffectFinish(u8* p);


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

/* ---- from build/tmp/r19hpbs/frag_7164.cpp ---- */
extern "C" {
/* Finish a rescue/shove-type action: move the target, drain its counter n times, then clean up. */
void actionShoveLandingApply(Act* q, void* proc) {
    u8 x, y;
    int n = q->f18;
    int i;
    unitTilePastTarget(q->u1, q->u2, n, &x, &y);
    unitSetTilePosition(q->u2, (s8)x, (s8)y);
    unitMapPositionRefresh(q->u2);
    if (n > 0 && unitN(q->u2) != 0) {
        for (i = 0; i < n && ((Hp*)((u8*)q->u2 + 0x110))->n != 0; i++) {
unitStatusSetSlotByIndex(&q->u2->h, 2, unitN(q->u2) - 1);
        }
        if (unitStatusCountActiveSlots(&q->u2->h) == 0 && (q->u2->f10c & 0x10000dc) == 0) {
            battleInitFromTableWithUnit(lbl_803C8E80, q->u2, -1);
            badStatusCancelEffect(proc, 0);
        }
    }
    switch (q->action) {
    case 0x13:
        supportPointsAwardPairAlt(q->u1, q->u2, 4);
        break;
    case 0x14:
        supportPointsAwardPairAlt(q->u1, q->u2, 5);
        break;
    }
}
}
