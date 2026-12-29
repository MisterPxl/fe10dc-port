#include "game/names.h"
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
void unitSetTilePosition(Unit*, s8, s8);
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
void* gameDataArmyOrders(void*, u8);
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

static inline void yellPath(Yell* p, Unit* u, char* out) {
    char* c;
    int k = (s8)unitSupportIndexOfUnit(u, u) * 0xc;
#if TARGET_PC
    strcpy(lbl_803CA9A0, ((char*)fe10_p32(*(u32*)(p->base + k * (p->n + 1) + 8))));
#else
    strcpy(lbl_803CA9A0, *(char**)(p->base + k * (p->n + 1) + 8));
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



static inline Unit* unitAt(u8 id) {
    return id ? (Unit*)(lbl_804CB810 + (id - 1) * 0x3f0) : 0;
}

static inline void markAll(u8* m, u8* q) {
    u8 c;
    while ((c = *q) != 0xff) {
        m[c] = 1;
        q++;
    }
}

#if TARGET_PC
struct Group { FE10_P32(Unit) head; u8 pad[8]; };
#else
struct Group { Unit* head; u8 pad[8]; };
#endif




static inline u8* section(int i) {
    switch (i) {
    case 0: return lbl_803C8E80;
    case 1: return lbl_803C8E80 + 0x4a0;
    case 2: return lbl_803C8E80 + 0x940;
    }
    return 0;
}

struct ObjBase { int x; };
#if TARGET_PC
class Obj : public ObjBase {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void get(int* a0, int* a1, u32* a2) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0, a1, a2); }
};
#else
class Obj : public ObjBase {
public:
    virtual void get(int*, int*, u32*);
};
#endif
void gfxStateBegin(void);
void gfxStateEnd(void);
void transformSetTranslateScale(f32, f32, f32, f32);
void gfxSetAlphaScale(u8);
void unitInfoCardHpPanelDraw(Unit*);


void tackleAttackStartSpawn(u8* p) {
    unitSetTilePosition(lbl_803CA870.unit2, *(f32*)(p + 0x30), *(f32*)(p + 0x34));
    muTackleSpawn(lbl_803CA870.unit, lbl_803CA870.unit2, *(f32*)(p + 0x30), *(f32*)(p + 0x34), p);
}

void aiPhaseMainStartForTurn(void* a) {
    GameState* t = &lbl_803CAB38;
    if (t->sideOn[t->side]) {
        u8* c = (u8*)gameDataArmyOrders(t, t->side);
        switch (*gameDataSettingsPtr(t) & 3) {
        case 0:
        case 1:
            switch (t->side) {
            case 0:
                aiPhaseMainStartMode8(a);
                break;
            case 3:
                if (c) {
                    if (c[4] == 1) aiPhaseMainStartMode1(a);
                    else aiPhaseMainStartMode8(a);
                }
                break;
            case 1:
            case 2:
                if (t->sideOn[t->side] == 2) aiPhaseMainStartMode1(a);
                break;
            }
            break;
        case 2:
            if (((gameDataSettingsPtr(t)[1] >> 28) & 3) == 0) {
                switch (t->sideOn[t->side]) {
                case 1:
                    if (c) {
                        if (c[4] == 1) aiPhaseMainStartMode1(a);
                        else aiPhaseMainStartMode8(a);
                    }
                    break;
                case 2:
                    aiPhaseMainStartMode1(a);
                    break;
                }
            } else {
                switch (t->sideOn[t->side]) {
                case 2:
                    aiPhaseMainStartMode10(a);
                    break;
                case 0:
                case 1:
                default:
                    break;
                }
            }
            break;
        }
    }
}
}
