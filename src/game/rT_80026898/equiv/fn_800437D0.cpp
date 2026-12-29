#include "game/names.h"
/* chapterAdvance: end-of-phase clean-up of the map units (names guessed). Level:
   regs (the saved registers of the last list walks are assigned differently;
   20 words). From wip/fn_800437D0.cpp with three corrections:
   - REAL BUG in the draft: the first team list was {0,5,6,7,8,9,0xff}; the
     original constant (0x804CCE08) is {0,5,7,8,9,10,0xff};
   - lbl_804CA0A4 is a 7-byte .sdata string (addressed with li ...@sda21);
   - the final name test is an inline that takes the pointer and dereferences
     it inside (`mr r4,r3; li r3; lwz r4,0(r4)`), returning bool.
   The file also holds the matched unitsRestoreAllForRestart. */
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
void chapterWarRecordsAccumulate(void);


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


void* procCreate(void*, void*);
void gameControllerSetWord60(int);
extern u8 lbl_80379F58[];
void unitsRefreshMapPositionsActiveArmies(void);
void cameraSnapFocusAndEye(void);
void unitChangeArmy(Unit*, int);
void unitRemoveTemporaryItems(Unit*);
void unitsResetForChapter(void);
Unit* unitFindByPersonName(const char*);
void chapterAdvanceToNext(void);
char** gameDataCurrentChapterRecord(void*);
int fn_80291188(const char*, const char*);
u8* fn_8024BCA0x(void);
extern void* lbl_804CA4D8;
extern char lbl_80361684[];
extern char lbl_804CA0A4[7];
#if TARGET_PC
/* chapter record: big-endian name pointer */
static inline bool streq(const char* a, const char* const* b) { return fn_80291188(a, (const char*)fe10_p32(fe10_ld32(b))) == 0; }
#else
static inline bool streq(const char* a, const char* const* b) { return fn_80291188(a, *b) == 0; }
#endif
extern char lbl_80361684[];
#if TARGET_PC
struct G2 { FE10_P32(Unit) head; FE10_P32(Unit) tail; u8 pad[4]; };
#else
struct G2 { Unit* head; Unit* tail; u8 pad[4]; };
#endif
#pragma use_lmw_stmw on
#pragma push
#pragma opt_common_subs off
void unitsRestoreAllForRestart(void) {
    u8 m[0x10];
    int i;
    Unit* u;
    u8 t[7] = {0, 5, 7, 8, 9, 0xa, 0xff};
    memset(m, (u8)lbl_804CA0A0, 0xb);
    markAll(m, t);
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            if ((u->f10c & 2) && !(u->f10c & 0x100000)) {
                unitDropCarriedPartner(u, u->x102, (s8)*(u8*)&u->y103, 0);
            }
            FLAGS(u) &= 0xFFFFFF92E688C53EULL;
            unitStatusTimersClearAll(u->x110);
            unitSetHp(u, unitEffectiveMaxHp(u));
            unitTransformUpdate(u, 0);
            unitInitTransformGauge(u);
        }
    }
    warRecordAppend(lbl_803CAB38.x554, lbl_803CAB38.f9c);
    lbl_803CAB38.f12 = 1;
    lbl_803CAB38.side = 0;
}
#pragma pop
#pragma push
#pragma opt_common_subs off
void chapterAdvance(void) {
    u8 m[0xC];
    u8 m2[0xC];
    Unit* u;
    Unit* q;
    int i;
    int s;
    int o;
    Unit* p;
    Unit* e;
    int i2;
    Unit* u2;
    u8* b;
    Unit* h;
    Unit* w;
    Unit* nx;
    b = saveGameBlockAddress();
    *(u32*)(b + 0x40) &= ~0x38;
    if ((*gameDataSettingsPtr(&lbl_803CAB38) & 3) == 1) {
        gameControllerSetWord60(0x24);
        return;
    }
    w = ((G2*)lbl_804CB814)[5].tail;
#if TARGET_PC
    w = ((Unit*)fe10_p32(*(u32*)((u8*)lbl_804CB814 + 0x40)));
#else
    w = *(Unit**)((u8*)lbl_804CB814 + 0x40);
#endif
    while (w) {
#if TARGET_PC
        nx = ((Unit*)fe10_p32(*(u32*)((u8*)w + 0xE4)));
#else
        nx = *(Unit**)((u8*)w + 0xE4);
#endif
        if ((w->f10c & 0x4000) && (w->f10c & 0x10000)) unitChangeArmy(w, 0);
        w = nx;
    }
    {
        u8 t[7] = {0, 5, 7, 8, 9, 0xa, 0xff};
        memset(m, (u8)lbl_804CA0A0, 0xb);
        markAll(m, t);
    }
    for (i = 1; i <= 0xfe; i++) {
        u = unitAt(i);
        if (u->ec && m[u->f4[8]]) {
            if ((u->f10c & 2) && !(u->f10c & 0x100000)) {
                unitDropCarriedPartner(u, u->x102, (s8)*(u8*)&u->y103, 0);
            }
            FLAGS(u) &= 0xFFFFFF92E688C53EULL;
            unitStatusTimersClearAll(u->x110);
            unitSetHp(u, unitEffectiveMaxHp(u));
            unitTransformUpdate(u, 0);
            unitInitTransformGauge(u);
        }
    }
    {
        u8 t2[8] = {0, 5, 6, 7, 8, 9, 0xa, 0xff};
        memset(m2, (u8)lbl_804CA0A0, 0xb);
        markAll(m2, t2);
    }
    for (i2 = 1; i2 <= 0xfe; i2++) {
        u2 = unitAt(i2);
        if (u2->ec && m2[u2->f4[8]]) unitRemoveTemporaryItems(u2);
    }
    unitsResetForChapter();
    for (s = 0, o = 0; s < 0xB; s++, o += 0xC) {
        switch (s) {
        default:
#if TARGET_PC
            e = ((Unit*)fe10_p32(*(u32*)((u8*)lbl_804CB814 + o)));  /* was (o + (int)lbl_804CB814): truncated the host pointer */
#else
            e = *(Unit**)(o + (int)lbl_804CB814);
#endif
#if TARGET_PC
            q = ((Unit*)fe10_p32(*(u32*)((u8*)lbl_804CB814 + o + 4)));
#else
            q = *(Unit**)((u8*)lbl_804CB814 + o + 4);
#endif
            while (q) {
#if TARGET_PC
                p = ((Unit*)fe10_p32(*(u32*)((u8*)q + 0xE4)));
#else
                p = *(Unit**)((u8*)q + 0xE4);
#endif
                if (q->f10c & 0x400) unitChangeArmy(q, s);
                if (q == e) break;
                q = p;
            }
#if TARGET_PC
            e = ((Unit*)fe10_p32(*(u32*)((u8*)lbl_804CB814 + o)));  /* was (o + (int)lbl_804CB814): truncated the host pointer */
#else
            e = *(Unit**)(o + (int)lbl_804CB814);
#endif
#if TARGET_PC
            q = ((Unit*)fe10_p32(*(u32*)((u8*)lbl_804CB814 + o + 4)));
#else
            q = *(Unit**)((u8*)lbl_804CB814 + o + 4);
#endif
            while (q) {
#if TARGET_PC
                p = ((Unit*)fe10_p32(*(u32*)((u8*)q + 0xE4)));
#else
                p = *(Unit**)((u8*)q + 0xE4);
#endif
                if (skillTableHasName(q->x12c, lbl_804CA4D8)) unitChangeArmy(q, s);
                if (q == e) break;
                q = p;
            }
            break;
        case 0: case 1: case 2: case 3: case 4: case 6:
            break;
        }
    }

    {
        Unit* z = unitFindByPersonName(lbl_80361684);
        if (z) unitChangeArmy(z, z->f4[8]);
    }
    warRecordAppend(lbl_803CAB38.x554, 0);
    chapterAdvanceToNext();
    if (streq(lbl_804CA0A4, gameDataCurrentChapterRecord(&lbl_803CAB38))) chapterWarRecordsAccumulate();
}
#pragma pop
}
