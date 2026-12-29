#include "game/names.h"
/* aiPickFreeNeighbourTile: exact (round m1: px before py, u8 Tid() accessor for the team compare). AI: best of the four tiles next to (x, y). Declarations copied from fn_80165B48.cpp (bodies stripped). */
/* symcheck: (b) block 4: operands of an inequality test the other way round (cmplw), tested by bne only (clean with --eqsym). */
/* AI: move range setup, turn order. */
#include "game/rQ_80163178/types.h"
#pragma use_lmw_stmw on
#pragma auto_inline off
#define ABS(a) ((a) < 0 ? -(a) : (a))

#if TARGET_PC
class Filter {   /* Wii-layout object (AI target filters): MWCC vptr at +0 */
public:
    uint32_t fe10_vt;
    int check(Unit* a0) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x08, a0); }
    int at(int a0, int a1, int a2) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x0C, a0, a1, a2); }
};
#else
class Filter {
public:
    virtual int check(Unit*);
    virtual int at(int, int, int);
};
#endif
struct ListHdr { int n; };
#if TARGET_PC
struct Side { FE10_P32(Unit) head; FE10_P32(Unit) tail; int n; };
#else
struct Side { Unit* head; Unit* tail; int n; };
#endif
#if TARGET_PC
struct SkillAct { FE10_P32(char) name; FE10_P32(void) item; FE10_P32(int(Unit*, int, int, int)) func; };
#else
struct SkillAct { char* name; void* item; int (*func)(Unit*, int, int, int); };
#endif

extern "C" Unit* lbl_804CB810;
static inline Unit* UnitGet(int id) {
    id = (u8)id;
    if (id) {
        return &lbl_804CB810[id - 1];
    }
    return 0;
}
extern "C" int armyRelation(void*, void*);
static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)armyRelation(a->team, b->team) == w;
}

#if TARGET_PC
struct Bf110 { u8 pad[0x110]; u16 : 4; u16 s : 3; u16 a : 9; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Bf110 { u8 pad[0x110]; u16 a : 9; u16 s : 3; };
#endif
#if TARGET_PC
class Pad5B8 {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v8() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void vc() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2c() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
};
#else
class Pad5B8 {
public:
    virtual void v8(); virtual void vc(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual u32 v34();
};
#endif
struct Filt {
    void* vt;
    Unit* u;
};
#if TARGET_PC
struct Tb { FE10_P32(void) n; FE10_P32(void(Unit*, int)) f; };
#else
struct Tb { void* n; void (*f)(Unit*, int); };
#endif
#if TARGET_PC
struct Cmp { FE10_P32(int(u32, u32)) f; };
#else
struct Cmp { int (*f)(u32, u32); };
#endif
extern "C" {
extern Side* lbl_804CB814;
extern Pad5B8* lbl_804CB5B8;
extern Tb lbl_80387768[];
extern u8 lbl_80387338[];
void mapCursorAnimateAndPlace(void);
void actionExecuteMain(AiAct*, void*);
int skillTableHasKey(void*, u8* skill);
void* skillRecordByName(void*);
void aiSearchAttack(Unit*, void*, int);
int unitStatusBlocksAttack(void*);
int aiTeamIsAutomatic(Unit*);
u8 unitControlMode(void*);
void aiBuildThreatMap(Side*);
int turnOrderLess(Unit*, Unit*);
void sortWordRangeByFunction(Unit**, Unit**, int (*)(Unit*, Unit*));
extern u8 lbl_803CAB38[];
extern u8 lbl_804CB830;
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
FE10_PROTO extern void *lbl_804CA5C4;
#else
extern u32 lbl_804CA5C0;
extern u32 lbl_804CA5C4;
#endif
extern int lbl_804CA7B0;
extern SkillAct lbl_80387690[];
extern u8 lbl_80387468[];
extern s16 lbl_8036B218[];
void* itemRecordByName(char*);
u8* terrainRecordById(u8);
void mapPlaneSelect(Map*, int);
void mapMoveCostGridBuildForUnit(Map*, Unit*);
void mapMoveCostArmyFlagsSet(Map*, void*);
void mapMoveCostSetEntry(Map*, int, int);
void mapMoveRangeFloodFill(Map*, int, int, u16);
void mapPlaneFill(Map*, int, int);
void mapRangeFillFrom(Map*, int, int, u8, u8);
#if TARGET_PC
FE10_PROTO void mapRangeFillThroughObjects(Map*, int, int, p32arg, p32arg);
#else
void mapRangeFillThroughObjects(Map*, int, int, u8, u8);
#endif
s8 unitEffectiveMovement(Unit*);
int unitCanUseWeaponFlagItem(Unit*, u8*);
u8 itemMaxRangeWithSkill(u8*, Unit*);
u16 aiThreatValueAtTile(int, int);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
Unit* unitFindTeamCommander(Unit*);
int unitCanUseStaffItem(Unit*, void*);
void fn_80081194_(void);
void bgmMuteFlagClearThunk(void);
int aiTileScoreWithSurroundings(Unit*, int, int);
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
void procScriptGotoState(void*, int);
void mapCursorSetTilePos(u8*, f32, f32);
#if TARGET_PC
FE10_PROTO void unitTurnTowardTile(Unit*, int, int, int, int, p32arg);
#else
void unitTurnTowardTile(Unit*, int, int, int, int, void*);
#endif

}
static inline BOOL MapOutU(Map* m, Unit* v) {
    s8 x = v->x;
    s8 y = v->y;
    BOOL r = 0;
    if (x < m->x0 || m->x1 - 1 < x || y < m->y0 || m->y1 - 1 < y) {
        r = 1;
    }
    return r;
}
extern "C" int turnOrderLess(Unit*, Unit*);
extern "C" void sortWordRangeByFunction(Unit**, Unit**, int (*)(Unit*, Unit*));
static inline void Sort(Unit** const& b, int n) {
    sortWordRangeByFunction(b, b + n, turnOrderLess);
}
static inline Tb* FindTb(Unit* u, u8* s, int k) {
    if (skillTableHasKey(u->skills, s)) {
        Tb* t;
        for (t = lbl_80387768; t->f; t++) {
            if (k == ((u8*)skillRecordByName(t->n))[0x1C] && t->f) {
                return t;
            }
        }
    }
    return 0;
}
static inline SkillAct* FindAct(Unit* u, u8* it) {
    if (unitCanUseStaffItem(u, it)) {
        SkillAct* e;
        for (e = lbl_80387690; e->name; e++) {
            if (it == e->item && e->func) {
                return e;
            }
        }
    }
    return 0;
}
extern "C" {

void aiBuildMoveRangeFromTileAnyArmy(s8 x, s8 y, Unit* u, int k, int range);

void aiBuildMoveRangeFromTileOwnArmy(s8 x, s8 y, Unit* u, int k, int range);

void aiBuildMoveRangeAnyArmy(Unit* u, int k, int range);

void aiBuildMoveRangeOwnArmy(Unit* u, int k, int range);

void aiBuildMoveRangeBlockedTerrain(Unit* u, int k, int range);

void overlayStampAlongPath(int x, int y, u8* s, int k, u16 v);

void aiMarkAttackDiamond(int x, int y, int a, int r, int k);

void aiMarkAttackDiamondBounds(int x, int y, int a, int r, int k);

u32 aiUnitOrderBase(Unit* u);

int aiUnitOrderKey(Unit* u);

void aiItemIdTableResolveNames(void);

void aiPerformStart(void* parent);

void fn_80168A90_unused(void);
void procCpPutCursorStart(f32* p);

void procCpPutCursorStep(f32* p);

int aiCountHurtAlliesOnMap(Unit* u);

BOOL aiPickFreeNeighbourTile(Unit* u, u16 lim, s16 x, s16 y, Filter* f, s16* ox, s16* oy);

void moveTableClearRejectedTiles(Unit* u, Filter* f);

void procCpPutCorsorUpdate(u8* p);
void procCpPerformEnd(u8* p);
u8 aiRunStaffHandlerKind81(Unit* u, int a, int b);
u8 aiRunStaffHandlerKind84(Unit* u, int a, int b);
u8 aiRunStaffHandlerOtherKinds(Unit* u, int a, int b);
#pragma use_lmw_stmw off
int aiRunSkillHandler(Unit* u, u8* s, int a);
#pragma use_lmw_stmw on
#pragma auto_inline off
void aiSkillGambleSearch(Unit* a, Unit* u);
void sortWordMedianOfThree(u32* a, u32* b, u32* c, Cmp* f);
int aiBuildUnitOrder(void);
void procCpSetupOrderStep(void);
}


/* ---- aiPickFreeNeighbourTile ---- */
extern "C" {
static inline u8 Tid(Unit* u) { return u->tid; }
BOOL aiPickFreeNeighbourTile(Unit* u, u16 lim, s16 x, s16 y, Filter* f, s16* ox, s16* oy) {
/*P*/
    s16* d = lbl_8036B218;
    Map* m = &lbl_803EC898;
    s16 px;
    s16 py;
    int best = 0x80000000;
    int i;
    int s;
/*E*/
    for (i = 0; i < 4; i++, d += 2) {
        px = x + d[0];
        py = y + d[1];
        if (m->curS[(s8)px + (s8)py * 0x40] >= 0 && m->b5S[(s8)px + (s8)py * 0x40] == 0) {
            if ((m->ter[0][(s8)px + (s8)py * 0x40] == 0 || m->ter[0][(s8)px + (s8)py * 0x40] == Tid(u)) && f->at(0, px, py) && lim >= aiThreatValueAtTile((s8)px, (s8)py)) {
                s = aiTileScoreWithSurroundings(u, px, py);
                if (best < s) {
                    *ox = px;
                    best = s;
                    *oy = py;
                }
            }
        }
    }
    return best != 0x80000000;
}
}
