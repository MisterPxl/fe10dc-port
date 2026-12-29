#include "game/names.h"
/* EXACT (round 23a): aiStealFromBestListedUnit, from equiv/fn_8016CDEC.cpp; the stores of the new minimum are written m, t, slot */
/* (older header, kept for history)  aiStealFromBestListedUnit: functionally equal (regs level per tools/check_regs.py; registers differ from the original). AI: steal-type skill action toward the best target. Declarations copied from fn_80174C2C.cpp (bodies stripped). */
/* AI: target searches on the map, whole-army AI runners. */
#include "game/rQ_80163178/common.h"
struct Fk { void* vt; Unit* u; u8 k; };
static inline BOOL SameT(Unit* a, Unit* b, int w) {
    return (u8)armyRelation(a->team, b->team) == w;
}
extern "C" {
extern ListHdr lbl_803E7320[];
extern u8 lbl_803CAB38[];
extern u8 lbl_80387248[];
extern u8 lbl_80387308[];
extern u8 lbl_80387338[];
extern u8 lbl_80387790[];
extern u8 lbl_80387800[];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5C0;
#else
extern u32 lbl_804CA5C0;
#endif
void* memset(void*, int, u32);
void aiHookNop(AiCfg*, Unit*);
void moveSessionStartForUnit(AiAct*, Unit*);
void moveSessionRestorePosition(AiAct*);
void aiBuildDangerMap(Unit*);
#if TARGET_PC
FE10_PROTO int aiRunStaffHandlerKind81(Unit*, ptr32<const void>, ptr32<const void>);
#else
int aiRunStaffHandlerKind81(Unit*, void*, void*);
#endif
#if TARGET_PC
FE10_PROTO int aiRunStaffHandlers(Unit*, ptr32<const void>, ptr32<const void>);
#else
int aiRunStaffHandlers(Unit*, void*, void*);
#endif
#if TARGET_PC
FE10_PROTO int aiRunStaffHandlerKind84(Unit*, ptr32<const void>, ptr32<const void>);
#else
int aiRunStaffHandlerKind84(Unit*, void*, void*);
#endif
int aiSearchAttack(void*, void*, int);
#if TARGET_PC
FE10_PROTO int aiRunStaffHandlerOtherKinds(Unit*, ptr32<const void>, ptr32<const void>);
#else
int aiRunStaffHandlerOtherKinds(Unit*, void*, void*);
#endif
void armyRelationTableBuild(u8*, int);
#if TARGET_PC
FE10_PROTO Unit* unitFindByPersonName(p32arg);
#else
Unit* unitFindByPersonName(int);
#endif
int aiTileClosedToArmy2Unit(Unit*, s8, s8);
void aiBuildMoveRangeAnyArmy(Unit*, int, int);
void aiBuildMoveRangeFromTile(int, int, int, int, int);
int unitIsFasterThan(Unit*, Unit*);
int aiStealItemTableLookup(Unit*, Inv*);
int aiSelectDuelAdvantage(void*, Unit*);
#if TARGET_PC
FE10_PROTO int skillTableHasName(void*, p32arg);
#else
int skillTableHasName(void*, u32);
#endif
void pairListInit(ListHdr*);
void tilesInReachVisit(void*, int);
void* recordListAt(ListHdr*, int);
Unit* armyUnitRecordFromIndex(void* e);
s8 aiStealItemTableLookupAlt(Unit*, Unit*, int*);
void neighbourUnitsOpenVisit(void*, int, int);
int aiMoveLimitHpOrDefault(Unit*);
void aiPickFreeNeighbourTile(Unit*, u16, int, int, void*, s16*, s16*);
void aiStartMove(u8, int, int, Unit*, int, int, int, int, int);
u32 moveSessionCantoAvailable(AiAct*);
int unitLinkChainLength(Side*);
extern Side* lbl_804CB814;
extern u8 lbl_803872F8[];
u8* itemSlotAttrsPtr(Inv*);
void aiBuildMoveRangeOwnArmy(Unit*, int, int);
int aiCountFilteredNeighbourUnits(int, int, Filt*);
void aiFillAndMoveToward(Unit*, int, int, int, u16, int, int, int);

u32 aiMainSeqVsCanAct(void);

int aiDoTeamCommanderMove(Unit* u, s16* ox, s16* oy, u32* res);

int aiFindPersonTile(int id, s16* ox, s16* oy, u32* res);

BOOL aiFindNearestUnitTile(Filter* f, Unit* u, s16* ox, s16* oy);

BOOL aiDoNearestUnitMoveNoCost(Filter* f, Unit* u, s16* ox, s16* oy);

static inline void AiPrep(Unit* v) {
    v->m3D0[0] = 0x40;
    v->b3BC = 0;
    aiHookNop(&lbl_804183F0, v);
    lbl_804183F0.done = 0;
    memset(&lbl_804183F0.res, 0, 0x14);
    moveSessionStartForUnit(&lbl_803CA870, v);
    aiBuildDangerMap(v);
}

u8 aiPickBestHealStaffUnit(void);

u8 aiPickBestAttackUnit(void);

u8 aiPickBestStaffKind84Unit(void);

Unit* aiPickBestHealStaffUnitFromList(ListHdr* l);

Unit* aiPickBestUnitByAttack(ListHdr* l);

u8 aiStealFromBestListedUnit(Unit* u, void* f);
void aiTileCallbackVisitNeighboursIfFree(FF* f, s8 x, s8 y);
void aiTileCallbackAddIfFreeAlt(FF* f, s8 x, s8 y);

u8 aiMoveToItemHolder(Unit* u, u16 item);

static inline BOOL SideOn(int i, int k) {
    BOOL r = 0;
    if (unitLinkChainLength(&lbl_804CB814[i]) > 0 && lbl_803CAB38[k] == 1) {
        r = 1;
    }
    return r;
}
static inline BOOL IsNz(int v) {
    return v != 0;
}
Unit* aiPickUnitSeqStartFromList(ListHdr* l);

u8 aiPickUnitSeqStart(void);

static inline BOOL HasW(Unit* u, Unit* v) {
    int i;
    BOOL any = 0;
    Inv* p = v->inv;
    for (i = 0; i < 7; i++, p++) {
        if (!p || !p->item) break;
        if (aiStealItemTableLookup(u, p)) {
            any = 1;
            break;
        }
    }
    return any;
}
BOOL aiDoAttackableUnitMove(Filter* f, Unit* u, s16* ox, s16* oy);
BOOL aiDoNearestUnitStealMove(Filter* f, Unit* u, s16* ox, s16* oy);
}


#if TARGET_PC
/* port: aiTileCallbackVisitNeighboursIfFree writes FF::x/y past the 3 pointers (see F3 in fn_8016D070.cpp) */
struct F3b { void* vt; void* a; void* b; s8 x; s8 y; F3b(void* v, void* x, void* y) { b = y; vt = v; a = x; } };
#else
struct F3b { void* vt; void* a; void* b; F3b(void* v, void* x, void* y) { b = y; vt = v; a = x; } };
#endif
/* ---- aiStealFromBestListedUnit ---- */
/* from fn_80174C2C.cpp */
u8 aiStealFromBestListedUnit(Unit* u, void* f) {
    int r;
    s8 slot;
    int m = 0x7FFFFFFF;
    Unit* t;
    int n;
    if (!skillTableHasName(u->skills, lbl_804CA5C0)) {
        return 0;
    }
    {
        F3b g(lbl_80387790, u, f);
        pairListInit(lbl_803E7320);
        tilesInReachVisit(&g, 0);
    }
    for (n = 0; n < lbl_803E7320->n; n++) {
        Unit* v;
        v = armyUnitRecordFromIndex(recordListAt(lbl_803E7320, n));
        if (unitIsFasterThan(u, v)) {
            s8 s = aiStealItemTableLookupAlt(u, v, &r);
            if (s >= 0 && m > r) {
                m = r;
                t = v;
                slot = s;
            }
        }
    }
    if (m != 0x7FFFFFFF) {
        int tx = t->x;
        int ty = t->y;
        Filt g;
        s16 x, y;
        g.vt = lbl_80387338;
        g.u = u;
        aiPickFreeNeighbourTile(u, aiMoveLimitHpOrDefault(u), tx, ty, &g, &x, &y);
        *(u16*)((u8*)u + 0x3B8) += 1;
        aiStartMove(0x11, (s8)x, (s8)y, t, tx, ty, slot, 0, 0);
    }
    return lbl_804183F0.done;
}
