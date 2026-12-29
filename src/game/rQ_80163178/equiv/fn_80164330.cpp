#include "game/names.h"
/* aiMoveToItemHolder: functionally equal (regs level per tools/check_regs.py; registers differ from the original). AI: move toward a unit carrying a healing staff. Declarations copied from fn_80174C2C.cpp (bodies stripped). */
/* symcheck: (b) block 42: the two bytes of an equality test are compared the other way round (cmplw a,b / cmplw b,a), tested by beq only (clean with --eqsym). */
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
FE10_PROTO int aiRunStaffHandlers(Unit*, ptr32<const void>, ptr32<const void>);
FE10_PROTO int aiRunStaffHandlerKind84(Unit*, ptr32<const void>, ptr32<const void>);
#else
int aiRunStaffHandlerKind81(Unit*, void*, void*);
int aiRunStaffHandlers(Unit*, void*, void*);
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


/* ---- aiMoveToItemHolder ---- */
extern "C" {
u8 aiMoveToItemHolder(Unit* u, u16 item) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    } else {
/*P*/
        Map* m = &lbl_803EC898;
        int cb = 0x7FFFFFFF;
        int best = 0xFF;
        int bx;
        int by;
        int y;
        int x;
        Unit* v;
        int k;
        int j;
        Inv* p;
/*E*/
        Filt g;
        aiBuildMoveRangeOwnArmy(u, 6, lbl_803EC898.w * m->h);
        for (y = m->y0; y <= m->y1 - 1; y++) {
            for (x = m->x0; x <= m->x1 - 1; x++) {
                if (m->costS[(s8)x + (s8)y * 0x40] >= 0 && m->b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(0, (s8)x, (s8)y) && m->ter[0][(s8)x + (s8)y * 0x40]) {
                    v = UnitGet(m->ter[0][(s8)x + (s8)y * 0x40]);
                    if (u != v && !SameT(u, v, 1)) {
                        p = v->inv;
                        k = -1;
                        for (j = 0; j < 7; j++, p++) {
                            if (!p || !p->item) break;
                            if (!(*(u32*)(itemSlotAttrsPtr(p) + 4) & 0x20) && (u8)(p->item ? p->item[0x12] : 0x13) == 0xE && (u8)(p->item ? p->item[0x14] : 0x13) == 0x81) {
                                k = j;
                                break;
                            }
                        }
                        if ((s8)k >= 0) {
                            int c;
                            g.u = u;
                            g.vt = lbl_80387308;
                            c = aiCountFilteredNeighbourUnits((s16)x, (s16)y, &g);
                            if (c <= cb && m->curS[(s8)x + (s8)y * 0x40] < best) {
                                cb = c;
                                best = (u8)m->curS[(s8)x + (s8)y * 0x40];
                                bx = (s16)x;
                                by = (s16)y;
                            }
                        }
                    }
                }
            }
        }
        if (cb != 0x7FFFFFFF && m->ter[0][(s8)bx + (s8)by * 0x40] != u->tid) {
            aiFillAndMoveToward(u, bx, by, 1, item, 0, 0, -1);
        }
        return lbl_804183F0.done;
    }
}
}
