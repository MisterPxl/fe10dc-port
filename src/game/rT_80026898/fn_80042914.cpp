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
#if TARGET_PC   /* the definition (rS fn_80245104.cpp): EABI passed the u64 id in r5/r6 (r4 = padding) */
void saveEntryAddRecord(void* s, u64 id, int type, int sub, u16 v, u32 a, u64 x);
#else
void saveEntryAddRecord(u8*, u8*, u32, u32, int, u8, u16, int, s64);
#endif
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



void forecastTargetSelectAlt(void* unused, u8* p) {
    void* c;
    Unit* u;
    unitTurnTowardTile(lbl_803CA870.unit, *(s8*)(p + 0x3e), *(s8*)(p + 0x3f), 8, 0, 0);
#if TARGET_PC
    c = ((void*)fe10_p32(*(u32*)(p + 0x40)));
#else
    c = *(void**)(p + 0x40);
#endif
    if (c && armyUnitRecordFromIndex(c)) {
        unitTurnTowardUnit(armyUnitRecordFromIndex(c), lbl_803CA870.unit, 8, 0, 0);
        u = lbl_803CA870.unit;
        battleInitDuelFromTemplates(lbl_803C8E80, u, armyUnitRecordFromIndex(c));
        battleUnitWeaponSlotSetAndClear(lbl_803C8E80, (s8)lbl_803CA870.item);
        battleSequenceRunWithVantageRoll(lbl_803C8E80, 0xf);
    }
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

#if TARGET_PC   /* the side lists (lbl_804CB814) hold 32-bit head slots */
#define FE10_HEAD(...) ((Unit*)fe10_p32(*(u32*)lbl_804CB814))
#else
#define FE10_HEAD(...) __VA_ARGS__
#endif
void mapMainStartSetup(void) {
    u8 m[0x10];
    int i;
    Unit* u;
    if (gameDataAnyFlagBit3To5(&lbl_803CAB38) == 0) armyAwardSupportPointsAllPairs(lbl_804CB814);
    gameDataPhaseFieldsReset(&lbl_803CAB38);
    u8 t[8] = {0, 5, 6, 7, 8, 9, 0xa, 0xff};
    memset(m, (u8)lbl_804CA0A0, 0xb);
    markAll(m, t);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            FLAGS(u) &= ~0x4400ULL;
            if (skillTableHasName(u->x12c, lbl_804CA58C)) {
                skillTableRemoveByName(u->x12c, lbl_804CA58C);
                skillTableCompact(u->x12c);
            }
        }
    }
    {
        Unit* n;
        Unit* v;
        for (v = FE10_HEAD(*lbl_804CB814); v;) {
            n = v->next;
            v->f38f++;
            v->f10c |= 0x400;
            v = n;
        }
    }
    unitsStartModelsActiveArmies();
    bgmMuteFlagClear();
}


#if TARGET_PC
extern int fe10_everyone_hostile; /* fn_8010DB48.cpp */
#endif
void turnStateSpriteCreate(void* a) {
#if TARGET_PC
    fe10_everyone_hostile = 0; /* after a reset of the game in the middle of the computer's turn */
#endif
    if (lbl_803CAB38.sideOn[lbl_803CAB38.side] == 1) {
        spriteCreateActive(lbl_8037DB60, a);
    }
}

#if TARGET_PC
struct Group { FE10_P32(Unit) head; u8 pad[8]; };
#else
struct Group { Unit* head; u8 pad[8]; };
#endif




void chapterWarRecordsAccumulate(void) {
    int total = 0;
    s64 sum = 0;
    int n = warRecordFirstFreeSlot(lbl_803CAB38.x554);
    int i;
    struct { u8 a[2]; u16 b; u32 c; } e;
    u16 v;
    void* s;
    u8* g;
    u8* f;
    for (i = 0; i < n; i++) {
        warRecordEntryGet(lbl_803CAB38.x554, i, e.a, &e.b, &e.c);
        total += e.b;
        sum += e.c;
    }
    s = unitMostWinsPersonGet();
    v = s ? *(u16*)((u8*)s + 0x1c) : 0;
    g = saveSystemBlockAddress();
    f = saveGameBlockAddress();
#if TARGET_PC
    saveEntryAddRecord(g, *(u64*)(f + 0x10), (s8)f[0x35], f[0x34], v, total, sum);   /* the header keeps the id as a native u64 */
#else
    saveEntryAddRecord(g, f, *(u32*)(f + 0x10), *(u32*)(f + 0x14), (s8)f[0x35], f[0x34], v, total, sum);
#endif
}


void chapterChangeUnitFlagsReset(void) {
    u8 m[0x10];
    int i;
    Unit* u;
    lbl_803CAB38.fb4 = 0;
    lbl_803CAB38.fb0 = 0;
    lbl_803CAB38.fb8 = 0;
    lbl_803CAB38.fba = 0;
    lbl_803CAB38.fbc = 0;
    u8 t[8] = {0, 5, 6, 7, 8, 9, 0xa, 0xff};
    memset(m, (u8)lbl_804CA0A0, 0xb);
    markAll(m, t);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            FLAGS(u) &= ~0x88000ULL;
            u->f386 = 0;
        }
    }
}


void soundFadeOutMapAudio(void) {
    soundFinishAllVoices(500.0f);
    soundBgmVolumeRamp(0, 1.0f, 500.0f);
    soundEnvVolumeRamp(0, 1.0f, 500.0f);
    soundPlayerRampSet0(0.0f, 500.0f);
    soundPlayerRampSet1(0.0f, 500.0f);
    soundBgmVolumeRamp(6, 1.0f, 250.0f);
    soundEnvVolumeRamp(6, 1.0f, 250.0f);
}

void chapterConvoyItemsCarryOver(void) {
    if (convoyListForCurrentArmy() && itemListOccupiedCount(lbl_803E9000) > 0) {
        int o;
        int i;
        for (i = 0, o = 0; i < itemListOccupiedCount(lbl_803E9000); i++) {
#if TARGET_PC
            itemListStoreDiscardingCheapest(convoyListForCurrentArmy(), ((u8*)fe10_p32(*(u32*)(lbl_803E9000 + 4))) + o);
#else
            itemListStoreDiscardingCheapest(convoyListForCurrentArmy(), *(u8**)(lbl_803E9000 + 4) + o);
#endif
            o += 0x28;
        }
    }
    itemListClear(lbl_803E9000);
}

static inline u8* section(int i) {
    switch (i) {
    case 0: return lbl_803C8E80;
    case 1: return lbl_803C8E80 + 0x4a0;
    case 2: return lbl_803C8E80 + 0x940;
    }
    return 0;
}

void battleSideMarkCellOwner(void* p) {
    int i;
    for (i = 0; i < 2; i++) {
        Unit* u = ((Unit*)section(i))->u3f0;
        if (u) (lbl_803EC898 + (u->x102 + ((s8)*(u8*)&u->y103 << 6)))[0xd] = u->fc;
    }
    if (*(u32*)(lbl_803C8E80 + 0x15ec) & 0x20000000) {
        procScriptGotoState(p, 1);
    } else {
        procScriptGotoState(p, 0);
    }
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

void previewDispatchHpPanel(u8* o, u8* p) {
    int x, y;
    u32 c;
#if TARGET_PC
    if (((void*)fe10_p32(*(u32*)(p + 0x40))))
#else
    if (*(void**)(p + 0x40))
#endif
    {
        ((Obj*)o)->get(&x, &y, &c);
        gfxStateBegin();
        transformSetTranslateScale(x + 0x20, y + 0x30, 120.0f, 1.0f);
        gfxSetAlphaScale(c);
        gfxStateEnd();
#if TARGET_PC
        unitInfoCardHpPanelDraw(armyUnitRecordFromIndex(((void*)fe10_p32(*(u32*)(p + 0x40)))));
#else
        unitInfoCardHpPanelDraw(armyUnitRecordFromIndex(*(void**)(p + 0x40)));
#endif
        gfxStateBegin();
        gfxSetAlphaScale(0xff);
        gfxStateEnd();
    }
}
}
