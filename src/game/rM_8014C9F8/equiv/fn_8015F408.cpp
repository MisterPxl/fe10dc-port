#include "game/names.h"
/* Round 20, functionally equal (check_regs.py: sched): aiCmdAdjustTeamIdo. Self-contained. Parent file with its exported fn_ bodies removed plus the fragment from wip/near.cpp, use_lmw_stmw set from the original. Moved (harmless): prologue only, stw r30 and mr r31,r3 swapped. */
/* AI: move bonus commands and the per-unit driver procs, 8015F2DC..80160508. */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

#if TARGET_PC   /* AI script commands: big-endian data (file scripts and the DOL defaults) */
struct AiCmd {
    FE10_BES32 op;
    FE10_BES32 a;
    FE10_BES32 b;
    FE10_BES32 c;
    FE10_BES32 d;
    FE10_BE32 fl;
    FE10_BE32 x;
    FE10_BE32 y;
    FE10_BE32 z;
    FE10_BE32 w;
};
#else
struct AiCmd {
    int op;
    int a;
    int b;
    int c;
    int d;
    u32 fl;
    u32 x;
    u32 y;
    u32 z;
    u32 w;
};
#endif

extern "C" {

extern AiCmd* lbl_804CB8B8;
#if TARGET_PC
FE10_PROTO extern p32ret lbl_804CB8B4;
#else
extern int lbl_804CB8B4;
#endif
extern u8 lbl_804CB8B0;
extern void unitAiSeqAdvance(Unit*, int);
extern void aiCmdBranch(Unit*);
extern u8 aiTeamMinMovement(Unit*);
extern u8 lbl_80386F88[];
extern u8 lbl_80387020[];
extern u8 lbl_80387038[];
extern u8 lbl_80387060[];
extern void procScriptGotoState(void*, int);
extern void aiPerformStart(void*);
extern void mapKind5TilesMark(void);
extern void moveSessionCommit(AiAct*, int);
extern void aiBuildDangerMap(Unit*);
extern u32 aiSeqRunUnitAttack(Unit*);
extern u8 aiSeqRunDefaultAttack(Unit*);
extern u32 aiSeqRunUnitMove(Unit*);
extern u8 aiSeqRunDefaultMove(Unit*);
extern u32 aiSeqRunUnitTwiceMove(Unit*);
extern u8 aiSeqRunDefaultTwiceMove(Unit*);
extern void aiUseTreasureOrKeyMove(Unit*);
extern void unitPostBiorhythmNop(Unit*);
extern int aiUpdateLowHpFlag(Unit*);
extern int unitControlMode(void*);
extern int aiControlModeDefaultDone(Unit*);
extern int aiControlMode1Run(Unit*);
extern int aiControlMode2Run(Unit*);
extern int aiControlMode3Run(Unit*);
extern void aiStepMoveToTile(Unit*);
extern int aiStepMoveToSafestSquare(Unit*);
extern int aiControlMode4Run(Unit*);
extern int aiStepMoveToUnit(Unit*);
extern int aiTeamIsAutomatic(Unit*);
extern void actionStateLockAndClearActed(AiAct*);
extern void moveSessionResetFromUnit(AiAct*);

#pragma use_lmw_stmw off

void aiCmdYield(Unit* u);


#pragma use_lmw_stmw off

void aiCmdRet(Unit* u);


#pragma use_lmw_stmw off

void aiCmdEnd(Unit* u);


#pragma use_lmw_stmw off

void aiCmdLabel(Unit* u);

#pragma use_lmw_stmw off

void procCpDecideSpawn(void* p);


#pragma use_lmw_stmw off

void procCpSetupOrderSpawn(void);

#pragma use_lmw_stmw off

BOOL procCpSetupOrderIsRunning(void);

#pragma use_lmw_stmw off

void procCpMainSequenceSpawn(void);

#pragma use_lmw_stmw off

BOOL aiMainSequenceIsRunning(void);

#pragma use_lmw_stmw off

void procCpTwiceMoveSequenceSpawn(void);

#pragma use_lmw_stmw off

BOOL aiTwiceMoveSequenceIsRunning(void);


struct DrvProc : Proc {
    u8 pad[4];
    int next;  /* 0x34 */
};

#pragma use_lmw_stmw off

void procCpGotoStateFromArg(DrvProc* p);


#pragma use_lmw_stmw off

void aiPerformStartIfEnabled(void* p);


#pragma use_lmw_stmw off

void procCpPerformStartOrIdle(void* p);


#pragma use_lmw_stmw off

void aiBuildDangerMapForActive(void);

#pragma use_lmw_stmw off

void aiMarkActiveEventTiles(void);


#pragma use_lmw_stmw off

u8 aiAttackSeqUntilDone(Unit* u);


#pragma use_lmw_stmw off

u8 aiMoveSeqUntilDone(Unit* u);


#pragma use_lmw_stmw off

u8 aiUtilityItemStep(Unit* u);


#pragma use_lmw_stmw off

u8 aiControlModeDispatch(Unit* u);


extern void aiStateSave(AiCfg*, Unit*);
extern void aiStateRestore(AiCfg*, Unit*);

#pragma use_lmw_stmw off

void aiOrderPassReset(void);


extern void aiStealOrChooseAction(Unit*);
extern int unitIsAutoControlled(Unit*);
extern int aiUseItemOnSelf(Unit*, int);
extern int aiTakeHealItemFromUnit(Unit*, u16);
extern int aiMoveToHealingTileInRange(Unit*, u16);
extern int aiMoveToHealingTileAnywhere(Unit*, u16);
extern int aiMoveToItemHolder(Unit*, u16);
extern int aiMoveToRetreatTile(Unit*, u16);
extern void aiTryStealAfterMoveDefault(Unit*);

#pragma use_lmw_stmw off

u8 aiLowHpRecoveryStep(Unit* u);


/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off

/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off

/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off

void aiCmdRestoreIdo(Unit* u);


/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off

/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off

/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off

extern void moveSessionStartForUnit(AiAct*, Unit*);
extern void aiHookNop(AiCfg*, Unit*);
extern void aiActiveSeqRecordClear(void);
extern Unit* unitFindTeamCommander(Unit*);
extern void aiTargetPairClear(void*);
extern u8 lbl_803CAB38[];
extern int (**lbl_80386F7C[])(Unit*);
extern int unitIsAutoControlled(Unit*);
extern u32 moveSessionCantoAvailable(AiAct*);
extern void moveSessionRestorePosition(AiAct*);
#define CFGLIST (*(Unit***)&lbl_804183F0.res[0x85])
#define CFGPASS (lbl_804183F0.res[0x86])

static inline Unit* PickUnit(void) {
    Unit* u;
    AiAct* act = &lbl_803CA870;
    u8 side = lbl_803CAB38[0x11];
#if TARGET_PC
    while ((u = fe10_cfg_next()) != NULL) {
#else
    while ((u = *(*(Unit***)&lbl_804183F0.res[0x85])++) != NULL) {
#endif
        if (u->team[8] != side) continue;
        if (u->flags10C & 0x9D) continue;
        if (lbl_804183F0.res[0x86] > 0 && !(u->w3B4 & 0x10000)) continue;
        moveSessionStartForUnit(act, u);
        aiHookNop(&lbl_804183F0, u);
        u->w3B4 &= ~0x18000;
        ((u8*)u)[0x3D0] = 0x40;
        u->b3BC = 0;
        lbl_804183F0.b1 = 0;
        memset(&lbl_804183F0.res[0], 0, 0x14);
        aiActiveSeqRecordClear();
        lbl_804183F0.done = 0;
#if TARGET_PC
        *(u32*)((u8*)u + 0x3C0) = fe10_c32((const void*)(unitFindTeamCommander(u)));
#else
        *(Unit**)((u8*)u + 0x3C0) = unitFindTeamCommander(u);
#endif
        if (lbl_804183F0.res[0x86] == 0) {
            aiTargetPairClear((u8*)u + 0x3C4);
        }
        break;
    }
    return u;
}

#pragma use_lmw_stmw off

u32 aiCantoAllowed(void);


#pragma use_lmw_stmw on

void procCpMainSequenceStep(void);

}

#pragma use_lmw_stmw off
/* ---- from build/tmp/r20small/rM/frag_fn_8015F408.cpp ---- */
extern "C" {
/* from fn_8015F2DC.cpp */
void aiCmdAdjustTeamIdo(Unit* u) {
    /*P*/
    AiCmd* c = lbl_804CB8B8;
    int v;
    Unit* o;
    u32 b;
/*E*/
    lbl_804183F0.res[c->a] = 0;
#if TARGET_PC
    o = ((Unit*)fe10_p32(*(u32*)((u8*)u + 0x3C0)));
#else
    o = *(Unit**)((u8*)u + 0x3C0);
#endif
    b = (c->fl >> 7) & 1;
    if (o != NULL && (b != 0 || o == u)) {
        int t;
        v = unitEffectiveMovement(u) - aiTeamMinMovement(u);
        if (v + unitEffectiveMovement(u) < 0) {
            v = unitEffectiveMovement(u);
        }
        {
            int p = (s8)*((u8*)u + 0x3BA);
            int mm = ((u8*)u)[0x116];
            t = p - v;
            ((s8*)u)[0x116] = mm - v;
        }
        if (t > 0x7F) {
            t = 0x7F;
        }
        if (t < -0x80) {
            t = -0x80;
        }
        ((s8*)u)[0x3BA] = t;
    }
    lbl_804183F0.res[c->a] = unitEffectiveMovement(u);
    unitAiSeqAdvance(u, lbl_804CB8B4);
}
}
