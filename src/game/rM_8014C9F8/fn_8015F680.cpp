#include "game/names.h"
/* procCpSetupOrderRun (0x178): exact (round m23). AI driver proc step: pick the next unit of the active side from the
 * config's unit list (PickUnit), or on an empty list restart the list for the second pass / finish the proc.
 * From equiv/fn_8015F680.cpp. Lever: the list walker as a named local declared first in PickUnit
 * (`Unit*** list = (Unit***)&lbl_804183F0.res[0x85];` before `Unit* u;`, walk `*(*list)++`); this gives the
 * hoisted config base r5 and the side byte r4 like the original. The pass counter in the switch is still read
 * through a volatile cast (original reload). */
/* AI: move bonus commands and the per-unit driver procs, 8015F2DC..80160508. */
#include "game/rM_8014C9F8/ai.h"
#pragma auto_inline off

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

extern "C" {

extern AiCmd* lbl_804CB8B8;
extern int lbl_804CB8B4;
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
    Unit*** list = (Unit***)&lbl_804183F0.res[0x85];
    Unit* u;
    AiAct* act = &lbl_803CA870;
    u8 side = lbl_803CAB38[0x11];
    while ((u = *(*list)++) != NULL) {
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
        *(Unit**)((u8*)u + 0x3C0) = unitFindTeamCommander(u);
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
extern "C" {
/* from fn_8015F2DC.cpp */
void procCpSetupOrderRun(void* p) {
    if (PickUnit() == NULL) {
        switch (*(volatile int*)&lbl_804183F0.res[0x86]) {
        case 0:
            lbl_804183F0.res[0x85] = (int)&lbl_804183F0.res[5];
            lbl_804183F0.res[0x86]++;
            procScriptGotoState(p, 0);
            break;
        default:
            procScriptGotoState(p, 4);
            break;
        }
    }
}


}
