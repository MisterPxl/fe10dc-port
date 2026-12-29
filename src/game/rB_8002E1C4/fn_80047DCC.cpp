#include "game/names.h"
/* supportConvoFilesWaitAndLoad: load the two battle-yell sound paths (round 19, exact with
   --symbol-map supportConvoFilesWaitAndLoad.symbols.json: ...bss.0 = lbl_803CA870). */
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
#if TARGET_PC
FE10_PROTO void unitStatusSetSlotA(void*, Unit*, int);
#else
void* unitStatusSetSlotA(void*, Unit*, int);
#endif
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
#if TARGET_PC
FE10_PROTO void unitTurnTowardTile(Unit*, int, int, int, int, p32arg);
#else
void unitTurnTowardTile(Unit*, int, int, int, int, int);
#endif
Unit* armyUnitRecordFromIndex(void*);
#if TARGET_PC
FE10_PROTO void unitTurnTowardUnit(Unit*, Unit*, int, int, p32arg);
#else
void unitTurnTowardUnit(Unit*, Unit*, int, int, int);
#endif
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
    strcpy(lbl_803CA9A0, ((char*)fe10_p32(fe10_ld32(cellY(p, r) + 8)))   /* file data: big-endian */);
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
    strcpy(lbl_803CA9A0, ((char*)fe10_p32(fe10_ld32(cellY(p, r) + 8)))   /* file data: big-endian */);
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



/* The command state lbl_803CA870 (0x130 bytes) as this file sees it: a 0x30-byte record and two
   0x80-byte path buffers, three separate statics addressed off the pooled .bss base. */
#if TARGET_PC
struct CmdHead { FE10_P32(Unit) unit; FE10_P32(Unit) unit2; u8 pad[0x28]; };
#else
struct CmdHead { Unit* unit; Unit* unit2; u8 pad[0x28]; };
#endif
#if TARGET_PC
/* host: the pooled object itself (lbl_803CA870, used by the battle code) */
#define sCmd (*(CmdHead*)&lbl_803CA870)
#define sBuf30 ((char*)&lbl_803CA870 + 0x30)
#define sBufB0 ((char*)&lbl_803CA870 + 0xB0)
#else
static CmdHead sCmd;
static char sBuf30[0x80];
static char sBufB0[0x80];
#endif
static inline void yellPath2(Yell* p, Unit* u, char* out) { yellName(p, u, out); out[0x7f] = 0; }
void supportConvoFilesWaitAndLoad(Yell* p) {
yellPath2(p, sCmd.unit, sBuf30); char* a = sBuf30; yellPath2(p, sCmd.unit2, sBufB0); char* b = sBufB0; if (!fileTableIsReady(a) || !fileTableIsReady(b)) return;
    p->a = residentFileLoadLinkedFlags(a, 0x80);
    p->b = residentFileLoadLinkedFlags(b, 0x80);
    nodeUnblock(p);
}
}
