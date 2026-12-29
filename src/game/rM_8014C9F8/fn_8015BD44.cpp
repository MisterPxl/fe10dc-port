#include "game/names.h"
/* AI: move to the free cell in range with the best random roll (aiCmdRandomMove). Declarations shared with fn_80158C8C.cpp; the cost is read as (u16) of the call like the aiSearchBestShootTileByReach sibling's `int cost`. */
/* AI script: per-command handlers, table at lbl_804CB8B8. 80158C8C.. */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

struct AiCmd {
    int op;      /* 0x00 */
    int a;       /* 0x04: often percent chance */
    int b;       /* 0x08 */
    int c;       /* 0x0C */
    int d;       /* 0x10 */
    u32 fl;      /* 0x14 */
    u32 x;       /* 0x18 */
    u32 y;       /* 0x1C */
    u32 z;       /* 0x20 */
    u32 w;       /* 0x24 */
};

struct Fn4 {
    void* vt;
    Unit* u;
    u32 x;
    u8 k;
};

static inline void Fn2Set(Fn2* f, void* vt, Unit* u) {
    f->u = u;
    f->vt = vt;
}
static inline void Fn4Set(Fn4* f, void* vt, Unit* u, u32 x, u8 k) {
    f->u = u;
    f->vt = vt;
    f->x = x;
    f->k = k;
}

extern "C" {

extern u8 lbl_803872B8[];
extern u8 lbl_803872C8[];
extern AiCmd* lbl_804CB8B8;
extern int lbl_804CB8B4;
extern u8 lbl_804CB8B0;
extern int scriptGetRnd(int);
extern void unitAiSeqAdvance(Unit*, int);
extern int aiSearchAttack(void*, void*, u8);

#pragma use_lmw_stmw off
void aiActiveSeqRecordClear(void);
#pragma use_lmw_stmw off
u8* aiActiveSeqRecordGet(void);

extern u8 lbl_8036A128[];
extern u8 lbl_8036A178[];
extern u8 lbl_8036A1C8[];
extern u8 lbl_8036A780[];
extern u8 unitAiSeqGetPos(Unit*, int);
extern AiCmd* residentSymbolFind(u32);
extern void* residentDataFindByName(u32);
extern void unitSetAiAttackSeq(Unit*, u32);
extern void unitSetAiMoveSeq(Unit*, u32);
extern void unitSetAiTwiceMoveSeq(Unit*, u32);
extern void unitSetAiHealSeq(Unit*, u32);
extern void unitAiSeqSetPos(Unit*, int, u8);
extern int aiEventNodeAtOrAround(int, int, u32, u32);
extern char* recordListCurrent(void*);
extern u8 lbl_803E7320[];
extern void aiStartAction(u8, Unit*, int, int, int, int, int);
extern int aiRunStaffHandlers(Unit*, void*, void*);
extern int aiSearchRockTile(void*, void*, u8);
extern int aiPickRockToPush(u32, u8);
extern int aiSearchTackleTarget(void*, void*, u8);
extern int aiRunSkillHandler(Unit*, void*, void*);
extern int aiSearchBestShootTileByReach(void*, void*, u8);
extern int aiSearchBestShootTile(void*, void*, u8);
extern int aiSearchAttackNear(void*, void*, u8);
extern int aiSearchAttackFar(void*, void*, u8);
extern u32 aiPersonUnitTargetable(u32);
extern u8* unitFindByPersonName(u32);
extern u8 lbl_803872D8[];
extern u8 lbl_803872E8[];
extern u8 lbl_80387298[];
extern u8 lbl_803872A8[];
extern char lbl_804CE320[4];
extern void aiCmdBranch(Unit*);

struct Entry {
    int key;
    void (*fn)(Unit*);
    int pad;
};

static inline Entry* FindOp(AiCmd* c) {
    int n;
    int key;
    int h;
    Entry* m;
    Entry* e;
    e = (Entry*)lbl_8036A780;
    n = 0x52;
    key = c->op;
    while (n > 0) {
        h = n / 2;
        m = e + h;
        if (e[h].key < key) {
            e = m + 1;
            n -= h + 1;
        } else {
            n = h;
        }
    }
    return e;
}

static inline void RunCmd(Unit* u) {
    Entry* e;
    u32 old;
    e = FindOp(lbl_804CB8B8);
    old = *(volatile u32*)&u->w3B4;
    if (lbl_804CB8B8->fl & 0x20) {
        u->w3B4 |= 0x80000;
    }
    e->fn(u);
    if (old & 0x80000) {
        u->w3B4 |= 0x80000;
    } else {
        u->w3B4 &= ~0x80000;
    }
}

#pragma use_lmw_stmw off
void aiCmdName(Unit* u);
#pragma use_lmw_stmw off
void aiCmdIndex(Unit* u);

#pragma use_lmw_stmw off
void aiCmdIf(Unit* u);

#pragma use_lmw_stmw off
void aiCmdCall(Unit* u);

#pragma use_lmw_stmw off
void aiCmdChange(Unit* u);

#pragma use_lmw_stmw off
void aiCmdBranch(Unit* u);

#pragma use_lmw_stmw off
void aiCmdIfDone(Unit* u);

#pragma use_lmw_stmw off
void aiCmdCancel(Unit* u);

#pragma use_lmw_stmw off
void aiCmdIfMoved(Unit* u);

#pragma use_lmw_stmw off
void aiCmdPersonAtk(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitAtk(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNoAttack(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNoMoveAtk(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllJobAtk(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitRod(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNoMoveRod(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNoMoveSteal(Unit* u);

#pragma use_lmw_stmw off
void aiCmdParamAttack(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitSkill(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNoMoveSkill(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitShoot(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitRock(Unit* u);

#pragma use_lmw_stmw off
void aiCmdForceRock(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitTackle(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkDirect(Unit* u);

extern u8 lbl_80387218[];
extern u8 lbl_80387208[];
extern u8 lbl_803871F8[];
extern u8 lbl_80387318[];
extern void aiTargetPairFromScript(void*, void*);
extern void aiTargetPairClear(void*);
extern int itemRecordByName(u32);
extern int aiSearchAttackWithRange(void*, void*, u32, u8);
extern int aiRescueSearchBestMove(void*, void*, u8);
extern int aiForceRescueSearchBestMove(void*, void*, u8);
extern int aiFindPersonTile(u32, s16*, s16*, int*);
extern int tileSideOpen(int, int, int, int);
extern int aiMoveLimitHpOrDefault(Unit*);
extern u32 aiDoNearestUnitMoveNoCost(void*, Unit*, s16*, s16*);
extern int aiLooterSelectMove(Unit*);
extern char* lbl_804CA508;
extern int skillTableHasName(void*, void*);
extern int aiFindLooterMoveTile(Unit*, int, s16*, s16*);
extern int aiFindEventMoveTileForKey(Unit*, int, u32, s16*, s16*);
extern int aiFindEventMoveTile(Unit*, int, u32, s16*, s16*);
extern void aiStealOrChooseActionByCode(Unit*, u32);
extern int aiMoveToRetreatTile(Unit*, u16);
extern void aiTryStealAfterMoveDefault(Unit*);

struct Fn3x {
    void* vt;
    Unit* u;
    int v;
};

static inline void Fn3Set(Fn3x* f, void* vt, Unit* u, int v) {
    f->u = u;
    f->vt = vt;
    f->v = v;
}

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkTeamMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkFlying(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkOnDst(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitRodOnDst(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitAtkNetuzo(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitRescue(Unit* u);

#pragma use_lmw_stmw off
void aiCmdAllUnitForceRescue(Unit* u);

#pragma use_lmw_stmw on
void aiCmdPersonMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNoMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdSafetyMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNearestUnitMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNearestUnitMoveNoCost(Unit* u);

#pragma use_lmw_stmw off
void aiCmdRunawayMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdEventMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdEscapeMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdTerrainMove(Unit* u);
#pragma use_lmw_stmw off
void aiCmdTerrainGroupMove(Unit* u);

extern u32 aiDoAttackableUnitMove(void*, Unit*, s16*, s16*);
extern u32 aiDoNearestUnitRescueMove(void*, Unit*, s16*, s16*);
extern u32 aiDoNearestUnitForceRescueMove(void*, Unit*, s16*, s16*);
extern u32 aiDoNearestUnitStealMove(void*, Unit*, s16*, s16*);
extern u8* recordListFindByPair(void*, int, int);
extern int kind8NodePairExists(void);
extern void aiTalkNeighboursCollect(Unit*, int, int);
extern void aiMoveTowardTileScored(Unit*, int, int, int, u16, int, int, int);
extern char* recordListAt(void*, int);
extern u32 aiFindNearestTorchTile(Unit*, int, int, s16*, s16*);
extern s8 unitIndexOfItem(Unit*, u8*);
extern int itemUseEffectUsableNow(Unit*, u8*);
extern s16 unitEffectiveMaxHp(Unit*);
extern s8 unitGetTransformGauge(Unit*);
extern char* lbl_804CA4EC;
extern char* lbl_804CA4E8;
extern char* lbl_804CA5E0;
extern char* lbl_804CA650;
extern char* lbl_804CA4F0;
extern char* lbl_804CA4F4;
extern void aiTrapNeighboursCollect(Unit*, int, int, int);

#pragma use_lmw_stmw off
void aiCmdAttackableUnitMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNearestUnitRescueMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNearestUnitForceRescueMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdNearestUnitStealMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdCheckLycanthrope(Unit* u);

#pragma use_lmw_stmw off
void aiCmdCheckReadyToLycanthrope(Unit* u);

#pragma use_lmw_stmw off
void aiCmdCheckBeastPoint(Unit* u);

#pragma use_lmw_stmw off
void aiCmdMetamorphose(Unit* u);

extern int aiDoDetachUnitMove(Unit*, int, int, void*, u8, int, u16, int, int, int);

#pragma use_lmw_stmw on
void aiCmdLooterMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdTalkNoMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdDetachUnitMove(Unit* u);

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
static inline void ActAt(int v, Unit* u, s8 x, s8 y) {
    aiStartAction(v, u, x, y, -1, 0, 0);
}
#pragma use_lmw_stmw on

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off
void aiCmdAllUnitSteal(Unit* u);

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw on

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off
void aiCmdUseItem(Unit* u);

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw off
void aiCmdNearestJobMove(Unit* u);

/* from fn_80158C8C.cpp */

static inline s8 ActFlag16(void) { return ((s8*)&lbl_803CA870)[0x16]; }

#pragma use_lmw_stmw on

/* from fn_80158C8C.cpp */
#pragma use_lmw_stmw on

extern int aiTileClosedToArmy2Unit(Unit*, s8, s8);
extern int aiDoBreakMove(Unit*, int, s16*, s16*);
extern int aiBreakMoveFindBestTarget(Unit*, int, int, s16*, s16*, s8*);
extern int aiBreakMoveFindBestTargetAlt(Unit*, int, int, s16*, s16*, s8*);

#pragma use_lmw_stmw on
void aiCmdBreakMove(Unit* u);

#pragma use_lmw_stmw on
void aiCmdTalkMove(Unit* u);

extern void pairListInit(void*);

#pragma use_lmw_stmw on
void aiCmdUseTrapItem(Unit* u);
#ifndef ABS
#define ABS(a) ((a) < 0 ? -(a) : (a))
#endif
extern u32 aiThreatValueAtTile(int,int);
extern void aiBuildMoveRangeAnyArmy(Unit*, int, int);
#pragma use_lmw_stmw on

extern int aiDoTeamCommanderMove(Unit*, s16*, s16*, int);
extern int aiCheckInvadeWithMoveScale(void*, Unit*, u32, u32, BOOL, f32);
extern int aiDoCheckInvade(void*, Unit*, int, u32, u32, BOOL);
class FilterV { public: virtual int check(void*); };
#pragma use_lmw_stmw off
void aiCmdTeamCommanderMove(Unit* u);

#pragma use_lmw_stmw off
void aiCmdCheckInvade(Unit* u);

#pragma use_lmw_stmw off
void aiCmdCheckLinkUnit(Unit* u);

#pragma use_lmw_stmw on

extern void aiDoRouteMove(int, int, Unit*, int, int, int, u16, int, int, int);
extern void mapGridAddDiamond(Map*, int, int, int, int);
extern u8* mapPathDownhillWalk(Map*, void*, int, int, int);
extern int itemMinRangeBase(u8*, Unit*);
static inline int InvRange(Unit* u, Inv* v) {
    if (v->item != NULL) {
        return (u8)itemMinRangeBase(v->item, u);
    }
    return 0;
}
#pragma use_lmw_stmw on

static inline void ActS(u8 a, s8 x, s8 y) { aiStartMove(a, x, y, NULL, x, y, -1, 0, 0); }
#pragma use_lmw_stmw on

}

extern "C" {
/* from fn_80158C8C.cpp */
void aiCmdRandomMove(Unit* u) {
    if (!(lbl_804183F0.flags & 2) && !(u->w3B4 & 0x7000000)) {
        s16 bx;
        s16 by;
        s16 best;
        int x0;
        int cx;
        int cy;
        int r;
        int y;
        int x1;
        int y1;
        int y0;
        int x;
        aiBuildMoveRangeOwnArmy(u, 6, -1);
        best = -1;
        cx = u->x;
        cy = u->y;
        r = unitEffectiveMovement(u);
        x0 = cx - r;
        if (x0 < lbl_803EC898.x0) {
            x0 = lbl_803EC898.x0;
        }
        y0 = cy - r;
        if (y0 < lbl_803EC898.y0) {
            y0 = lbl_803EC898.y0;
        }
        x1 = cx + r;
        if (x1 > lbl_803EC898.x1 - 1) {
            x1 = lbl_803EC898.x1 - 1;
        }
        y1 = cy + r;
        if (y1 > lbl_803EC898.y1 - 1) {
            y1 = lbl_803EC898.y1 - 1;
        }
        for (y = y0; y <= y1; y++) {
            for (x = x0; x <= x1; x++) {
                if (r >= ABS(cx - x) + ABS(cy - y)) {
                    if (lbl_803EC898.costS[(s8)x + (s8)y * 0x40] >= 0 &&
                        lbl_803EC898.b5S[(s8)x + (s8)y * 0x40] == 0 &&
                        aiTileClosedToArmy2Unit(u, x, y) == 0 &&
                        lbl_803EC898.ter[0][(s8)x + (s8)y * 0x40] == 0) {
                        int cost = (u16)aiThreatValueAtTile((s8)x, (s8)y);
                        if (aiMoveLimitHpOrDefault(u) >= cost) {
                            s16 v = scriptGetRnd(0x7FFF);
                            if (v >= best) {
                                bx = x;
                                by = y;
                                best = v;
                            }
                        }
                    }
                }
            }
        }
        if (best != -1) {
            aiStartMove(1, (s8)bx, (s8)by, NULL, (s8)bx, (s8)by, -1, 0, 0);
        }
    }
    unitAiSeqAdvance(u, lbl_804CB8B4);
}


}
