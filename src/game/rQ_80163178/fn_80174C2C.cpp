#include "game/names.h"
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

u32 aiMainSeqVsCanAct(void) {
    AiAct* a = &lbl_803CA870;
    Unit* u = a->unit;
    if (lbl_804183F0.flags & 2 || u->w3B4 & 0x7000000) {
        return 0;
    }
    if (u->hp == 0 || (u->flags10C & 0x18)) {
        return 0;
    }
    if (lbl_803CAB38[0x11] != u->team[8]) {
        return 0;
    }
    return moveSessionCantoAvailable(a);
}

int aiDoTeamCommanderMove(Unit* u, s16* ox, s16* oy, u32* res) {
    u32 v, w;
    int r = 1;
    if (!u || !u->person) {
        if (res) {
            *res = 9;
        }
        return 0;
    }
    w = u->flags10C;
    v = u->flags108;
    if (w & 0x18) {
        if (res) *res = 1;
        r = 0;
    } else if (w & 4) {
        if (res) *res = 4;
        r = 1;
    } else if (v & 4) {
        if (res) *res = 5;
        r = 1;
    } else if (w & 0x40) {
        if (res) *res = 6;
        r = 1;
    } else if (w & 0x80) {
        if (res) *res = 7;
        r = 0;
    } else {
        if (res) *res = 0;
    }
    if (r) {
        *ox = u->x;
        *oy = u->y;
    }
    return r;
}

int aiFindPersonTile(int id, s16* ox, s16* oy, u32* res) {
    Unit* u = unitFindByPersonName(id);
    u32 v, w;
    int r = 1;
    if (!u || !u->person) {
        if (res) {
            *res = 9;
        }
        return 0;
    }
    w = u->flags10C;
    v = u->flags108;
    if (w & 0x18) {
        if (res) *res = 1;
        r = 0;
    } else if (w & 4) {
        if (res) *res = 4;
        r = 1;
    } else if (v & 4) {
        if (res) *res = 5;
        r = 1;
    } else if (w & 0x40) {
        if (res) *res = 6;
        r = 1;
    } else if (w & 0x80) {
        if (res) *res = 7;
        r = 0;
    } else {
        if (res) *res = 0;
    }
    if (r) {
        *ox = u->x;
        *oy = u->y;
    }
    return r;
}

BOOL aiFindNearestUnitTile(Filter* f, Unit* u, s16* ox, s16* oy) {
    s16 best = 0x7FFF;
    s16 bx, by;
    int y;
    aiBuildMoveRangeAnyArmy(u, 6, lbl_803EC898.w * lbl_803EC898.h);
    for (y = lbl_803EC898.y0; y <= lbl_803EC898.y1 - 1; y++) {
        int x;
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] >= 0 && lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(0, (s8)x, (s8)y) && lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40] && f->check(UnitGet(lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40])) && lbl_803EC898.costS[(s8)x + (s8)y * 0x40] < best) {
                {
                    bx = x;
                    by = y;
                    best = lbl_803EC898.costS[(s8)x + (s8)y * 0x40];
                }
            }
        }
    }
    if (best != 0x7FFF) {
        *ox = bx;
        *oy = by;
        return 1;
    }
    return 0;
}

BOOL aiDoNearestUnitMoveNoCost(Filter* f, Unit* u, s16* ox, s16* oy) {
    s16 best = 0x7FFF;
    s16 bx, by;
    int y;
    aiBuildMoveRangeFromTile(u->x, u->y, 0, 6, lbl_803EC898.w * lbl_803EC898.h);
    for (y = lbl_803EC898.y0; y <= lbl_803EC898.y1 - 1; y++) {
        int x;
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] >= 0 && lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(0, (s8)x, (s8)y) && lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40] && f->check(UnitGet(lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40])) && lbl_803EC898.costS[(s8)x + (s8)y * 0x40] < best) {
                {
                    bx = x;
                    by = y;
                    best = lbl_803EC898.costS[(s8)x + (s8)y * 0x40];
                }
            }
        }
    }
    if (best != 0x7FFF) {
        *ox = bx;
        *oy = by;
        return 1;
    }
    return 0;
}

static inline void AiPrep(Unit* v) {
    v->m3D0[0] = 0x40;
    v->b3BC = 0;
    aiHookNop(&lbl_804183F0, v);
    lbl_804183F0.done = 0;
    memset(&lbl_804183F0.res, 0, 0x14);
    moveSessionStartForUnit(&lbl_803CA870, v);
    aiBuildDangerMap(v);
}

u8 aiPickBestHealStaffUnit(void) {
    AiAct* act = &lbl_803CA870;
    u8 tbl[0xB];
    int m = 0x80000000;
    Unit* best = 0;
    int id;
    Unit* v;
    armyRelationTableBuild(tbl, 0);
    for (id = 1; id <= 0xFE; id++) {
        v = UnitGet(id);
        if (v->person) {
            if (tbl[v->team[8]] && !(v->flags10C & 0x9D)) {
                Filt a;
                Filt b;
                v->m3D0[0] = 0x40;
                v->b3BC = 0;
                aiHookNop(&lbl_804183F0, v);
                lbl_804183F0.done = 0;
                memset(lbl_804183F0.res, 0, 0x14);
                moveSessionStartForUnit(act, v);
                aiBuildDangerMap(v);
                b.vt = lbl_80387338;
                b.u = v;
                a.u = v;
                a.vt = lbl_80387308;
                if (aiRunStaffHandlerKind81(v, &a, &b) && v->h3BE > m) {
                    m = v->h3BE;
                    best = v;
                }
                lbl_804183F0.done = 0;
                moveSessionRestorePosition(act);
            }
        }
    }
    if (best) {
        Filt a;
        Filt b;
        best->m3D0[0] = 0x40;
        best->b3BC = 0;
        aiHookNop(&lbl_804183F0, best);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, best);
        aiBuildDangerMap(best);
        b.vt = lbl_80387338;
        b.u = best;
        a.u = best;
        a.vt = lbl_80387308;
        aiRunStaffHandlerKind81(best, &a, &b);
    }
    return lbl_804183F0.done;
}

u8 aiPickBestAttackUnit(void) {
    AiAct* act = &lbl_803CA870;
    u8 tbl[0xB];
    int m = 0x80000000;
    Unit* best = 0;
    int id;
    Unit* v;
    armyRelationTableBuild(tbl, 0);
    for (id = 1; id <= 0xFE; id++) {
        v = UnitGet(id);
        if (v->person) {
            if (tbl[v->team[8]] && !(v->flags10C & 0x9D)) {
                Filt a;
                Filt b;
                v->m3D0[0] = 0x40;
                v->b3BC = 0;
                aiHookNop(&lbl_804183F0, v);
                lbl_804183F0.done = 0;
                memset(lbl_804183F0.res, 0, 0x14);
                moveSessionStartForUnit(act, v);
                aiBuildDangerMap(v);
                b.vt = lbl_80387338;
                b.u = v;
                a.u = v;
                a.vt = lbl_80387308;
                if (aiSearchAttack(&a, &b, 0xF) && v->h3BE > m) {
                    m = v->h3BE;
                    best = v;
                }
                lbl_804183F0.done = 0;
                moveSessionRestorePosition(act);
            }
        }
    }
    if (best) {
        Filt a;
        Filt b;
        best->m3D0[0] = 0x40;
        best->b3BC = 0;
        aiHookNop(&lbl_804183F0, best);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, best);
        aiBuildDangerMap(best);
        b.vt = lbl_80387338;
        b.u = best;
        a.u = best;
        a.vt = lbl_80387308;
        aiSearchAttack(&a, &b, 0xF);
    }
    return lbl_804183F0.done;
}

u8 aiPickBestStaffKind84Unit(void) {
    AiAct* act = &lbl_803CA870;
    u8 tbl[0xB];
    int m = 0x80000000;
    Unit* best = 0;
    int id;
    Unit* v;
    armyRelationTableBuild(tbl, 0);
    for (id = 1; id <= 0xFE; id++) {
        v = UnitGet(id);
        if (v->person) {
            if (tbl[v->team[8]] && !(v->flags10C & 0x9D)) {
                Filt a;
                Filt b;
                v->m3D0[0] = 0x40;
                v->b3BC = 0;
                aiHookNop(&lbl_804183F0, v);
                lbl_804183F0.done = 0;
                memset(lbl_804183F0.res, 0, 0x14);
                moveSessionStartForUnit(act, v);
                aiBuildDangerMap(v);
                b.vt = lbl_80387338;
                b.u = v;
                a.u = v;
                a.vt = lbl_80387308;
                if (aiRunStaffHandlerKind84(v, &a, &b) && v->h3BE > m) {
                    m = v->h3BE;
                    best = v;
                }
                lbl_804183F0.done = 0;
                moveSessionRestorePosition(act);
            }
        }
    }
    if (best) {
        Filt a;
        Filt b;
        best->m3D0[0] = 0x40;
        best->b3BC = 0;
        aiHookNop(&lbl_804183F0, best);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, best);
        aiBuildDangerMap(best);
        b.vt = lbl_80387338;
        b.u = best;
        a.u = best;
        a.vt = lbl_80387308;
        aiRunStaffHandlerKind84(best, &a, &b);
    }
    return lbl_804183F0.done;
}

Unit* aiPickBestHealStaffUnitFromList(ListHdr* l) {
    AiAct* act = &lbl_803CA870;
    int m = 0x80000000;
    Unit* best = 0;
    int n;
    Unit* v;
    for (n = 0; n < l->n; n++) {
        Filt a;
        Filt b;
        v = armyUnitRecordFromIndex(recordListAt(l, n));
        v->m3D0[0] = 0x40;
        v->b3BC = 0;
        aiHookNop(&lbl_804183F0, v);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, v);
        aiBuildDangerMap(v);
        b.vt = lbl_80387338;
        b.u = v;
        a.u = v;
        a.vt = lbl_80387308;
        if (aiRunStaffHandlerKind81(v, &a, &b) && v->h3BE > m) {
            m = v->h3BE;
            best = v;
        }
        lbl_804183F0.done = 0;
        moveSessionRestorePosition(act);
    }
    return best;
}

Unit* aiPickBestUnitByAttack(ListHdr* l) {
    AiAct* act = &lbl_803CA870;
    int m = 0x80000000;
    Unit* best = 0;
    int n;
    Unit* v;
    for (n = 0; n < l->n; n++) {
        Filt a;
        Filt b;
        v = armyUnitRecordFromIndex(recordListAt(l, n));
        v->m3D0[0] = 0x40;
        v->b3BC = 0;
        aiHookNop(&lbl_804183F0, v);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, v);
        aiBuildDangerMap(v);
        b.vt = lbl_80387338;
        b.u = v;
        a.u = v;
        a.vt = lbl_80387308;
        if (aiSearchAttack(&a, &b, 0xF) && v->h3BE > m) {
            m = v->h3BE;
            best = v;
        }
        lbl_804183F0.done = 0;
        moveSessionRestorePosition(act);
    }
    return best;
}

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
Unit* aiPickUnitSeqStartFromList(ListHdr* l) {
    AiAct* act = &lbl_803CA870;
    bool y;
    bool x = IsNz(SideOn(0, 0x14));
    int m;
    Unit* best;
    int n;
    Unit* v;
    x = x | SideOn(3, 0x17);
    x = x | SideOn(1, 0x15);
    x = x | SideOn(2, 0x16);
    y = !x;
    m = 0x80000000;
    best = 0;
    for (n = 0; n < l->n; n++) {
        Filt a;
        Filt c;
        Filt b;
        v = armyUnitRecordFromIndex(recordListAt(l, n));
        v->m3D0[0] = 0x40;
        v->b3BC = 0;
        aiHookNop(&lbl_804183F0, v);
        lbl_804183F0.done = 0;
        memset(lbl_804183F0.res, 0, 0x14);
        moveSessionStartForUnit(act, v);
        aiBuildDangerMap(v);
        {
            Filt* s;
            a.u = v;
            a.vt = lbl_80387308;
            c.u = v;
            c.vt = lbl_803872F8;
            s = &c;
            if (y) {
                s = &a;
            }
            b.vt = lbl_80387338;
            b.u = v;
            if (aiSearchAttack(s, &b, 0xF) && (v->b3BC & 2) && v->h3BE > m) {
                m = v->h3BE;
                best = v;
            }
        }
        lbl_804183F0.done = 0;
        moveSessionRestorePosition(act);
    }
    return best;
}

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
BOOL aiDoAttackableUnitMove(Filter* f, Unit* u, s16* ox, s16* oy) {
    s16 best = 0x7FFF;
    s16 bx, by;
    int y;
    aiBuildMoveRangeAnyArmy(u, 6, lbl_803EC898.w * lbl_803EC898.h);
    for (y = lbl_803EC898.y0; y <= lbl_803EC898.y1 - 1; y++) {
        int x;
        for (x = lbl_803EC898.x0; x <= lbl_803EC898.x1 - 1; x++) {
            if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] >= 0 && lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 && !aiTileClosedToArmy2Unit(0, (s8)x, (s8)y) && lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40]) {
                Unit* v = UnitGet(lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40]);
                if (f->check(v)) {
                    Fk g;
                    g.u = u;
                    g.vt = lbl_80387248;
                    g.k = 1;
                    if (((Filter*)&g)->check(v) && lbl_803EC898.costS[(s8)x + (s8)y * 0x40] < best) {
                        bx = x;
                        by = y;
                        best = lbl_803EC898.costS[(s8)x + (s8)y * 0x40];
                    }
                }
            }
        }
    }
    if (best != 0x7FFF) {
        *ox = bx;
        *oy = by;
        return 1;
    }
    return 0;
}
BOOL aiDoNearestUnitStealMove(Filter* f, Unit* u, s16* ox, s16* oy);
}
