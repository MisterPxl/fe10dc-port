#include "game/names.h"
/* supportConvoFilesWaitAndLoad (round 17 near miss, 103 of 168 by position): structure right except the original never folds
 * s->buf30[0x7f] into a 0xaf(r31) store and keeps 'addi r3,r31,0' before reading s->pair.unit2; ours folds both and
 * reads s->unit through lbl@l(r4). Reference parameters, accessors and opt pragmas did not change it. */
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
extern "C" {
extern GameState lbl_803CAB38;
extern u8 lbl_803EC898[];
extern u8 lbl_803CB770[];
extern u8* lbl_804CB810;
extern Unit** lbl_804CB814;
extern int lbl_804CA0A0;
extern void* lbl_804CA500;
extern void* lbl_804CA58C;
extern char lbl_8037AE18[];
extern char lbl_8037DB60[];
extern char lbl_803CA9A0[];
extern char lbl_804CA0B0[8];
extern char lbl_804CA0B8[8];
extern char lbl_804CA0C0[8];
extern char* lbl_8037AB10[];
extern u8 lbl_803E9000[];
void* memset(void*, int, int);
char* strcpy(char*, const char*);
void unitSetTilePosition(Unit*, int, int);
void muTackleSpawn(Unit*, Unit*, int, int, void*);
void unitMapPositionRefresh(Unit*);
void* unitStatusSetSlotA(void*, Unit*, int);
int skillTableHasName(void*, void*);
void unitTilePastTarget(Unit*, Unit*, int, void*, void*);
void* mapObjFindAt(void*, int, int, int);
void* spriteCreateActive(void*, void*);
int* residentDataFindByName(const char*);
int unitSupportIndexOfUnit(Unit*, Unit*);
char* fn_80291314(const char*, int);
u8* saveSystemBlockAddress(void);
u8* saveGameBlockAddress(void);
int fn_80290D04(char*, int, const char*, ...);
void filePreloadByName(char*, int);
void soundBgmVolumeRamp(int, f32, f32);
int fileTableIsReady(char*);
void* residentFileLoadLinkedFlags(const char*, int);
void nodeUnblock(void*);
void unitTurnTowardTile(Unit*, int, int, int, int, int);
Unit* armyUnitRecordFromIndex(void*);
void unitTurnTowardUnit(Unit*, Unit*, int, int, int);
void battleInitDuelFromTemplates(void*, Unit*, Unit*);
void battleUnitWeaponSlotSetAndClear(void*, int);
void battleSequenceRunWithVantageRoll(void*, int);
int gameDataAnyFlagBit3To5(void*);
void armyAwardSupportPointsAllPairs(Unit**);
void gameDataPhaseFieldsReset(void*);
void skillTableRemoveByName(void*, void*);
void skillTableCompact(void*);
void unitsStartModelsActiveArmies(void);
void bgmMuteFlagClear(void);
void armyRelationTableBuild(char*, int);
void unitTeamRefreshFromBlock(Unit*);
void* gameDataArmyOrders(void*, u32 k);
u32* gameDataSettingsPtr(void*);
void aiPhaseMainStartMode8(void*);
void aiPhaseMainStartMode1(void*);
void aiPhaseMainStartMode10(void*);
void procScriptGotoState(void*, int);
int mapSquareInBounds(void*, int, int);
Unit* armyFindHeroUnit(int k);
Unit* armyGetFirstUnit(u8);
void mapCursorSetTilePos(f32, f32, void*);
int warRecordFirstFreeSlot(void*);
void warRecordEntryGet(void*, int, u8*, u16*, u32*);
void* unitMostWinsPersonGet(void);
void saveEntryAddRecord(u8*, u8*, u32, u32, int, u8, u16, int, s64);
void* convoyListForCurrentArmy(void);
int itemListOccupiedCount(void*);
void itemListStoreDiscardingCheapest(void*, u8*);
void itemListClear(void*);
void unitDropCarriedPartner(Unit*, int, int, int);
void unitStatusTimersClearAll(void*);
s16 unitEffectiveMaxHp(Unit*);
void unitSetHp(Unit*, int);
void unitTransformUpdate(Unit*, int);
void unitInitTransformGauge(Unit*);
void warRecordAppend(void*, u8);
void soundFinishAllVoices(f32);
void soundEnvVolumeRamp(int, f32, f32);
void soundPlayerRampSet0(f32, f32);
void soundPlayerRampSet1(f32, f32);


void fallSeqPlaceUnitAndEndTurn(void) {
    unitMapPositionRefresh(lbl_803CA870.unit2);
    lbl_803CA870.action = 1;
    if ((s8)lbl_803CA870.f16 == 0) {
        lbl_803CA870.fd = 1;
    }
    unitStatusSetSlotA(lbl_803CA870.unit2->x110, lbl_803CA870.unit2, 1);
}

void actionShoveSetup(Act* q, void* proc, int n) {
    s8 x, y;
    u8* s;
    q->f18 = n;
    if (skillTableHasName(q->u2->x12c, lbl_804CA500) == 0) {
        if (n >= 1) {
            unitTilePastTarget(q->u1, q->u2, 1, &x, &y);
            if (mapObjFindAt(lbl_803CB770, x, (s8)*(u8*)&y, 9)) goto found;
        }
        if (n >= 2) {
            unitTilePastTarget(q->u1, q->u2, 2, &x, &y);
            if (mapObjFindAt(lbl_803CB770, x, (s8)*(u8*)&y, 9)) goto found;
        }
    }
    unitTilePastTarget(q->u1, q->u2, n, &x, &y);
    muTackleSpawn(q->u1, q->u2, x, y, proc);
    return;
found:
    s = (u8*)spriteCreateActive(lbl_8037AE18, proc);
    *(f32*)(s + 0x30) = x;
    *(f32*)(s + 0x34) = y;
}

#if TARGET_PC
struct Yell {
    u8 pad[0x30];
    FE10_P32(void) a;
    FE10_P32(void) b;
    FE10_P32(u8) base;
    int n;
};
#else
struct Yell {
    u8 pad[0x30];
    void* a;
    void* b;
    u8* base;
    int n;
};
#endif

static inline u8* cellY(Yell* p, s8 row) { int rr = row * 0xc; u8* r = p->base + rr * (p->n + 1); return r; }
static inline void yellPath(Yell* p, Unit* u, char* out) {
    char* c;
    s8 r = unitSupportIndexOfUnit(u, u);
#if TARGET_PC
    strcpy(lbl_803CA9A0, ((char*)fe10_p32(*(u32*)(cellY(p, r) + 8))));
#else
    strcpy(lbl_803CA9A0, *(char**)(cellY(p, r) + 8));
#endif
    c = fn_80291314(lbl_803CA9A0, 0x2f);
    if (c == 0) c = fn_80291314(lbl_803CA9A0, 0x5c);
    if (c == 0) {
        s8 l = saveSystemBlockAddress()[0x1bc8];
        fn_80290D04(out, 0x7f, lbl_804CA0B8, l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0, lbl_803CA9A0);
    } else {
        s8 l;
        *c++ = 0;
        l = saveSystemBlockAddress()[0x1bc8];
        fn_80290D04(out, 0x7f, lbl_804CA0B0, lbl_803CA9A0, l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0, c);
    }
    out[0x7f] = 0;
}
static inline void yellName(Yell* p, Unit* u, char* out) {
    char* c;
    s8 r = unitSupportIndexOfUnit(u, u);
#if TARGET_PC
    strcpy(lbl_803CA9A0, ((char*)fe10_p32(*(u32*)(cellY(p, r) + 8))));
#else
    strcpy(lbl_803CA9A0, *(char**)(cellY(p, r) + 8));
#endif
    c = fn_80291314(lbl_803CA9A0, 0x2f);
    if (c == 0) c = fn_80291314(lbl_803CA9A0, 0x5c);
    if (c == 0) {
        s8 l = saveSystemBlockAddress()[0x1bc8];
        fn_80290D04(out, 0x7f, lbl_804CA0B8, l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0, lbl_803CA9A0);
    } else {
        s8 l;
        *c++ = 0;
        l = saveSystemBlockAddress()[0x1bc8];
        fn_80290D04(out, 0x7f, lbl_804CA0B0, lbl_803CA9A0, l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0, c);
    }
}



void supportConvoFilesPreload(Yell* p) {
    char buf[0x80];
    int* d;
    p->a = 0;
    p->b = 0;
    d = residentDataFindByName(lbl_803619D0 + 0x97);
    p->base = (u8*)d;
    p->n = *d;
    p->base = (u8*)(d + 1);
    yellPath(p, lbl_803CA870.unit, buf);
    filePreloadByName(buf, 0x80);
    yellPath(p, lbl_803CA870.unit2, buf);
    filePreloadByName(buf, 0x80);
    soundBgmVolumeRamp(6, 0.5f, 500.0f);
}

static inline void term(char* a) { a[0x7f] = 0; }
static inline void term2(char* const& a) { a[0x7f] = 0; }
static inline void yellPath2(Yell* p, Unit* u, char* out) { yellName(p, u, out); out[0x7f] = 0; }
static inline void yellPath3(Yell* p, Unit* u, char* const& out) { yellName(p, u, out); out[0x7f] = 0; }
#if TARGET_PC
struct UPair { FE10_P32(Unit) unit; FE10_P32(Unit) unit2; };
#else
struct UPair { Unit* unit; Unit* unit2; };
#endif
static inline UPair* pairOf(CmdState* s) { return (UPair*)&s->pair; }
static inline UPair& pairOf2(CmdState* s) { return *(UPair*)&s->pair; }
static inline CmdState* cmd() { return &lbl_803CA870; }
void supportConvoFilesWaitAndLoad(Yell* p) {
    CmdState* s = &lbl_803CA870;
    yellPath2(p, s->unit, s->buf30);
    char* a = s->buf30;
    yellPath2(p, s->pair.unit2, s->bufB0);
    char* b = s->bufB0;
    if (!fileTableIsReady(a) || !fileTableIsReady(b)) return;
    p->a = residentFileLoadLinkedFlags(a, 0x80);
    p->b = residentFileLoadLinkedFlags(b, 0x80);
    nodeUnblock(p);
}
}
