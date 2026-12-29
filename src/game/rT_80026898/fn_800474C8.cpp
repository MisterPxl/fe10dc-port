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
FE10_PROTO p32ret itemSlotNameText(Slot*);
FE10_PROTO p32ret itemSlotNameArticle(Slot*, int);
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
void unitFindDropTile(Unit*, s8*, s8*);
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


static inline bool mode1(u8 m) { return m == 1; }
static inline bool mode2(u8 m) { return m == 2; }
static inline bool modeIs(u8 m) { return mode1(m) || mode2(m); }
static inline Slot* cmdItem() { return &lbl_803CA870.unit2->items[(s8)lbl_803CA870.item]; }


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




int battleDownedDropCarried(void* a) {
    Unit* u = battleDownedCombatant(lbl_803C8E80);
    Unit* v;
    s8 b, c;
    if (u == 0) return 0;
    if (!(u->f10c & 2)) return 0;
    v = u->u3f0;
    unitFindDropTile(v, &b, &c);
    muThrowSpawn(v->f8, v->f8->x102, v->f8->y103, b, c, a);
    unitDropCarriedPartner(v, b, (s8)*(u8*)&c, 1);
    return 1;
}
static inline bool ModeOk() { bool r = 1; u8 m = lbl_804CB830; if (m != 1 && m != 2) r = 0; return r; }
int activePlayerBrokenItemShow(void* proc) {
    char buf[0x80];
    Unit* s0;
    Unit* s1;
    int v;
    Slot* it;
    u8* d;
    u16 m;
    Unit* s;
    int w;
    s0 = (Unit*)lbl_803C8E80;
    s1 = (Unit*)(lbl_803C8E80 + 0x4a0);
    s = 0;
    if (s0->f4[8] == 0) s = s0;
    if ((*(u32*)(lbl_803C8E80 + 0x15ec) & 5) == 0 && s1->f4[8] == 0) s = s1;
    if (s == 0 || s->s114 == 0 || ((u8*)s)[0x47b] == 0) return 0;
    it = battleUnitSecondSlotPtr(s);
    if (it == 0 || (d = it->data) == 0) return 0;
    if ((u8)(d ? d[0x12] : 0x13) == 0x10) return 0;
    if (d) m = *(u16*)(d + 0x16); else m = 0;
    v = itemSlotNameText(it);
    w = itemSlotNameArticle(it, 1);
#if TARGET_PC
    fn_80290D04(buf, 0x80, lbl_803619D0 + 0x6f, w, (const char*)fe10_p32((u32)(v)), (u8)m + 0x80);
#else
    fn_80290D04(buf, 0x80, lbl_803619D0 + 0x6f, w, v, (u8)m + 0x80);
#endif
    messageArgSetString(0, buf);
    procReportSpawn(messageTextResolveFormatted(lbl_803619D0 + 0x7a, skillTableHasName(s->x12c, lbl_804CA4DC)), lbl_803619D0 + 0x85, proc, 1);
    return 1;
}
}
