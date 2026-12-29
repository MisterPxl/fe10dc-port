#include "game/names.h"
/* aiUnitCanReachTarget (0xD4): functionally equal at `sched` level (tools/check_regs.py, round 20). AI: is `v` within
 * reach of `u` with weapon `p` (distance <= weapon range + both units' reach bonus; names guessed).
 * The declarations are those of fn_8016D070.cpp (bodies stripped by tools/equiv/mkself.py). Writing the function
 * as three inlines (Dist, Rng, Reach) gave the original's four saved registers; the plain form in wip/near.cpp
 * uses five. Moved instructions (dd.py): `mr r31,r4` one slot later in the prologue; in the tail one `add` of the
 * commutative sum and the `srwi` of the signed compare idiom are interleaved differently with the register restores.
 */
/* AI: small predicates and map helpers. */
#include "game/rQ_80163178/types.h"
#pragma use_lmw_stmw on
#define ABS(a) ((a) < 0 ? -(a) : (a))

#if TARGET_PC
class Filter {   /* Wii-layout object (AI target filters): MWCC vptr at +0 */
public:
    uint32_t fe10_vt;
    int check(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
};
#else
class Filter {
public:
    virtual int check(Unit*);
};
#endif

struct ListHdr { int n; };
#if TARGET_PC
struct Side { FE10_P32(Unit) head; FE10_P32(Unit) tail; int n; };
#else
struct Side { Unit* head; Unit* tail; int n; };
#endif
struct B0 { int x; };
#if TARGET_PC
class Cls : public B0 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vc() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); } s16 v48() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x48); } void v4c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } s16 v50() { return fe10_vcall_vt<s16>(this, this->fe10_vt, 0x50); }
};
#else
class Cls : public B0 {
public:
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual s16 v48(); virtual void v4c(); virtual s16 v50();
};
#endif
struct FF {
    void* vt;
    Unit* u;
    Filter* f;
    u8 x;
    u8 y;
};
struct F3 {
    void* vt;
    void* a;
    void* b;
    F3(void* v, void* x, void* y) {
        b = y;
        a = x;
        vt = v;
    }
};

extern "C" Unit* lbl_804CB810;
static inline Unit* UnitGet(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
extern "C" int armyRelation(void*, void*);
static inline BOOL Same0(Unit* a, Unit* b) {
    return (u8)armyRelation(a->team, b->team) == 0;
}
extern "C" {
extern ListHdr lbl_803E7320[];
extern Side* lbl_804CB814;
extern s16 lbl_8036B278[];
extern u8 lbl_80387790[];
extern u8 lbl_803CB770[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA500;
FE10_PROTO extern void *lbl_804CA520;
#else
extern u32 lbl_804CA500;
extern u32 lbl_804CA520;
#endif
u8* mapObjFindAt(u8*, int, int, int);
u8** residentDataFindByName(u8*);
int unitCanStealItem(Unit*, Inv*);
int fn_80291188(const char*, u8*);
void mapPathDownhillWalkFrom(Map*, int, int);
int mapPathFindBest(Map*, s8*, s8*, int, u8*);
extern Unit* lbl_804CB810;
extern u8 lbl_803CAB38[];
extern u8 lbl_8036B268[];
extern u8 lbl_80387800[];
extern u8 lbl_803877C0[];
extern u8 lbl_803877B0[];
extern u8 lbl_803877A0[];
extern u8 lbl_80387878[];
extern u8 lbl_80387928[];
extern u8 lbl_803879D4[];
extern void* lbl_803878F0[][2];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
#else
extern u32 lbl_804CA5C0;
#endif
int kind5NodeExists(int, int, int);
void pairListInit(ListHdr*);
void neighboursTilesVisitAll(void*, int, int);
void tilesInReachVisit(void*, int);
void neighbourUnitsOpenVisit(void*, int, int);
void neighboursTilesOpenVisit(void*, int, int);
#if TARGET_PC
FE10_PROTO void recordListAppendInit(ListHdr*, int, int, u8, p32arg);
FE10_PROTO struct TileEntry * recordListFindByPair(ListHdr*, int, int);
#else
void recordListAppendInit(ListHdr*, int, int, u8, int);
int recordListFindByPair(ListHdr*, int, int);
#endif
int unitCanUseWeaponItem(Unit*, void*);
u8 itemSlotMight(Inv*);
int armyRelation(void*, void*);
int fn_8028DB44(int);
u8 itemMaxRangeWithSkill(u8*, Unit*);
u8 itemMinRangeBase(u8*, Unit*);
u8 itemMinRangeByte(u8*, Unit*);
u8 itemMaxRange(u8*, Unit*);
s8 unitEffectiveMovement(Unit*);
void aiMarkThreatRangeWithSkills(Unit*, u8, u8);
void aiMarkThreatRangeNoSkills(Unit*, u8, u8);
int unitCanUseStaffItem(Unit*, void*);
void mapMoveCostGridBuildForUnit(Map*, Unit*);
int widescreenFlagGet(void);
s8 languageSlotIndex(void);
void filePreloadByName(void*, int);
int fileTableIsReady(void*);
#if TARGET_PC
FE10_PROTO void aiPerformStart(void* p);
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int aiPerformStart(void* p);
int skillTableHasName(void*, u32);
#endif
void mapPlaneSelect(Map*, int);
void mapPlaneFill(Map*, int, int);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
u32 aiStealFromBestListedUnit(Unit*, void*);
u32 aiModeFlag1Set(void);

u32 aiVersusModeActive(void);

u32 aiTeamIsAutomatic(Unit* u);

int aiMoveLimitHpOrDefault(Unit* u);

int aiBestWeaponSlot(Unit* u);

u32 aiEventNodeAtOrAround(s8 x, s8 y, int k, int a);

int mapDistanceWithin(int x, int y, int x2, int y2, int r);

void aiMarkItemThreatRangeWithSkills(Unit* u, Inv* p);

void aiMarkItemThreatRangeNoSkills(Unit* u, Inv* p);

int aiUpdateStaffFlags(Unit* u);

int aiUpdateWeaponRangeFlags(Unit* u);

void aiSmiteTargetsInReachCollect(void* a, void* b);


void fn_8016CD04_(void);
void activeUnitMarkActedFlagAlt(void);

void procCpVersusSpawn(void* parent);

void openingLogoPreloadFile(void);

void openingLogoUnblockWhenReady(void* p);

void procOpeningLogoWaitUpdate(void* p);

void openingLogoStart(void* p);

u32 aiSearchStealTarget(Unit* u, void* f);


u32 fn_80172494_(void);
void aiFillTargetListInReach(void* a, void* b);

static inline void fn_8017244C_(void* p, void* vt, Unit* u) {
    struct G { void* vt; Unit* u; };
    ((G*)p)->vt = vt;
    ((G*)p)->u = u;
}
void aiTalkNeighboursCollect(Unit* u, int x, int y);
void aiTrapNeighboursCollect(Unit* u, u8 k, s8 x, s8 y);

#pragma use_lmw_stmw off
int aiUnitCanReachTarget(Unit* u, Unit* v, Inv* p);
#pragma use_lmw_stmw on

u16 tileSideOpen(int x, int y, int x2, int y2);

int aiCountFilteredNeighbourUnits(s16 x, s16 y, Filter* f);

int aiTeamMinMovement(Unit* u);

s32 aiResolveMoveEndTile(Unit* u, s8* ox, s8* oy);

void aiTileCallbackAddMapObjKind4(void* a, s8 x, s8 y);

void aiUnitCallbackAddIfAccepted(FF* f, Unit* v);

void aiVersusCallbackAddSameArmyUnit(FF* f, Unit* v);

static inline int TblFind(Unit* u, Inv* p) {
    u8** t = residentDataFindByName(lbl_8036B268);
    int i;
    if (!unitCanStealItem(u, p)) {
        return -1;
    }
    for (i = 0; *t; t++, i++) {
        char* s = p->item ? *(char**)p->item : 0;
        if (!fn_80291188(s, *t)) {
            return i;
        }
    }
    return -1;
}
BOOL aiStealItemTableLookup(Unit* u, Inv* p);

int aiStealItemTableLookupAlt(Unit* u, Unit* v, int* out);

s16 askWindowColumnWidth(Cls* c);

}

/* ---- from rQ_80163178/wip/near.cpp ---- */
extern "C" {


#pragma use_lmw_stmw off
static inline int Dist(Unit* u, Unit* v) { int dy = fn_8028DB44(u->y - v->y); return fn_8028DB44(u->x - v->x) + dy; }
static inline int Rng(Inv* p, Unit* u) { return p->item ? itemMaxRangeWithSkill(p->item, u) : 0; }
static inline int Reach(Unit* u, Unit* v, int r) { int b = unitEffectiveMovement(v); return r + (unitEffectiveMovement(u) + b); }
int aiUnitCanReachTarget(Unit* u, Unit* v, Inv* p) {
    int d = Dist(u, v);
    return d <= Reach(u, v, Rng(p, u));
}
}
