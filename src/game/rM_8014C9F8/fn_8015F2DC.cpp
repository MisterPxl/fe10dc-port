#include "game/names.h"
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
void aiCmdYield(Unit* u) {
    lbl_804CB8B0 = 1;
    u->w3B4 |= 0x8000;
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

#pragma use_lmw_stmw off
void aiCmdRet(Unit* u) {
    aiCmdBranch(u);
    lbl_804CB8B0 = 1;
}

#pragma use_lmw_stmw off
void aiCmdEnd(Unit* u) {
    aiCmdBranch(u);
    lbl_804CB8B0 = 1;
}

#pragma use_lmw_stmw off
void aiCmdLabel(Unit* u) { unitAiSeqAdvance(u, lbl_804CB8B4); }
#pragma use_lmw_stmw off
void procCpDecideSpawn(void* p) { spriteCreateActive(lbl_80386F88, p); }

#pragma use_lmw_stmw off
void procCpSetupOrderSpawn(void) { procCreate(lbl_80387020, (void*)9); }
#pragma use_lmw_stmw off
BOOL procCpSetupOrderIsRunning(void) { return procFindByScript(lbl_80387020) != NULL; }
#pragma use_lmw_stmw off
void procCpMainSequenceSpawn(void) { procCreate(lbl_80387038, (void*)9); }
#pragma use_lmw_stmw off
BOOL aiMainSequenceIsRunning(void) { return procFindByScript(lbl_80387038) != NULL; }
#pragma use_lmw_stmw off
void procCpTwiceMoveSequenceSpawn(void) { procCreate(lbl_80387060, (void*)9); }
#pragma use_lmw_stmw off
BOOL aiTwiceMoveSequenceIsRunning(void) { return procFindByScript(lbl_80387060) != NULL; }

struct DrvProc : Proc {
    u8 pad[4];
    int next;  /* 0x34 */
};

#pragma use_lmw_stmw off
void procCpGotoStateFromArg(DrvProc* p) { procScriptGotoState(p, (u8)p->next); }

#pragma use_lmw_stmw off
#if TARGET_PC
extern int fe10_everyone_hostile; /* fn_8010DB48.cpp */
#endif
void aiPerformStartIfEnabled(void* p) {
#if TARGET_PC
    fe10_everyone_hostile = 0; /* the choice is made: what the action brings about, such as a victory, knows the sides again */
#endif
    if (lbl_804183F0.done != 0) {
        aiPerformStart(p);
    }
}

#pragma use_lmw_stmw off
void procCpPerformStartOrIdle(void* p) {
    if (lbl_804183F0.done != 0) {
        aiPerformStart(p);
    } else {
        moveSessionCommit(&lbl_803CA870, 0);
    }
}

#pragma use_lmw_stmw off
void aiBuildDangerMapForActive(void) { aiBuildDangerMap(lbl_803CA870.unit); }
#pragma use_lmw_stmw off
void aiMarkActiveEventTiles(void) { mapKind5TilesMark(); }

#pragma use_lmw_stmw off
u8 aiAttackSeqUntilDone(Unit* u) {
    int i;
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    i = 0;
    for (;;) {
        if (aiSeqRunUnitAttack(u) == 1) {
            break;
        }
        if (i > 0xFF) {
            aiSeqRunDefaultAttack(u);
            break;
        }
        i++;
    }
    return lbl_804183F0.done;
}

#pragma use_lmw_stmw off
u8 aiMoveSeqUntilDone(Unit* u) {
    int i;
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    i = 0;
    for (;;) {
        if (aiSeqRunUnitMove(u) == 1) {
            break;
        }
        if (i > 0xFF) {
            aiSeqRunDefaultMove(u);
            break;
        }
        i++;
    }
    return lbl_804183F0.done;
}

#pragma use_lmw_stmw off
u8 aiUtilityItemStep(Unit* u) {
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    aiUseTreasureOrKeyMove(u);
    return lbl_804183F0.done;
}

#pragma use_lmw_stmw off
u8 aiControlModeDispatch(Unit* u) {
    unitPostBiorhythmNop(u);
    aiUpdateLowHpFlag(u);
    switch ((u8)unitControlMode(u->ai)) {
    case 1:
        aiControlMode1Run(u);
        break;
    case 2:
        aiControlMode2Run(u);
        break;
    case 3:
        aiControlMode3Run(u);
        break;
    case 4:
        aiStepMoveToTile(u);
        break;
    case 5:
        aiStepMoveToSafestSquare(u);
        break;
    case 6:
        aiControlMode4Run(u);
        break;
    case 7:
        aiStepMoveToUnit(u);
        break;
    case 0:
        aiControlModeDefaultDone(u);
        break;
    }
    return lbl_804183F0.done;
}

extern void aiStateSave(AiCfg*, Unit*);
extern void aiStateRestore(AiCfg*, Unit*);

#pragma use_lmw_stmw off
void aiOrderPassReset(void) { *(int*)((u8*)&lbl_804183F0 + 0x228) = 0; }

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
u8 aiLowHpRecoveryStep(Unit* u) {
    if (lbl_804183F0.flags & 4) {
        return 0;
    }
    if (unitIsAutoControlled(u) && aiUpdateLowHpFlag(u)) {
        if (aiUseItemOnSelf(u, 0)) {
            return lbl_804183F0.done;
        }
        if (aiTakeHealItemFromUnit(u, 0xFFFF)) {
            return lbl_804183F0.done;
        }
        if (u->w3B4 & 8) {
            if (aiMoveToRetreatTile(u, 0xFFFF)) {
                if (lbl_803CA870.action == 1) {
                    aiTryStealAfterMoveDefault(u);
                }
                return lbl_804183F0.done;
            }
        } else if (aiMoveToHealingTileInRange(u, 0xFFFF)) {
            aiStealOrChooseAction(u);
        } else if (aiMoveToHealingTileAnywhere(u, 0xFFFF)) {
            aiStealOrChooseAction(u);
        } else if (aiMoveToItemHolder(u, 0xFFFF)) {
            aiStealOrChooseAction(u);
        }
    } else if ((u->w3B4 & 8) && aiMoveToRetreatTile(u, 0xFFFF) && lbl_803CA870.action == 1) {
        aiTryStealAfterMoveDefault(u);
    }
    return lbl_804183F0.done;
}

/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off

/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off

/* from fn_8015F2DC.cpp */
#pragma use_lmw_stmw off
void aiCmdRestoreIdo(Unit* u) {
    AiCmd* c = lbl_804CB8B8;
    s8 v;
    lbl_804183F0.res[c->a] = 0;
    v = (s8)*((u8*)u + 0x3BA);
    if (v != 0) {
        if (unitEffectiveMovement(u) - v < 0) {
            v = unitEffectiveMovement(u);
        }
        s8 m = ((s8*)u)[0x116];
        ((s8*)u)[0x3BA] = 0;
        ((s8*)u)[0x116] = m - v;
    }
    lbl_804183F0.res[c->a] = unitEffectiveMovement(u);
    unitAiSeqAdvance(u, lbl_804CB8B4);
}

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
u32 aiCantoAllowed(void) {
    AiAct* act = &lbl_803CA870;
    Unit* u = act->unit;
    if (u->hp == 0 || (u->flags10C & 0x18)) {
        return 0;
    }
    aiUpdateLowHpFlag(u);
    if ((u->w3B4 & 1) && unitIsAutoControlled(u) != 0 && lbl_80386F7C[lbl_804183F0.b0][lbl_804183F0.b1] == (int(*)(Unit*))aiLowHpRecoveryStep) {
        return 0;
    }
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    }
    if (lbl_803CAB38[0x11] != u->team[8]) {
        return 0;
    }
    return moveSessionCantoAvailable(act);
}

#pragma use_lmw_stmw on
void procCpMainSequenceStep(void) {
    AiAct* act = &lbl_803CA870;
    Unit* u = act->unit;
    if (aiTeamIsAutomatic(u) != 0) {
        lbl_804183F0.b0 = 1;
    } else {
        lbl_804183F0.b0 = 0;
    }
    while (lbl_80386F7C[lbl_804183F0.b0][lbl_804183F0.b1] != NULL) {
        lbl_804183F0.op = 0xFFFF;
        u->b3BC = 0;
        if (lbl_80386F7C[lbl_804183F0.b0][lbl_804183F0.b1](u) != 0) {
            break;
        }
        lbl_804183F0.b1++;
    }
    if (lbl_804183F0.done == 0 || (u->w3B4 & 0x400000) ||
        (act->action == 1 && act->x == u->x && act->y == u->y)) {
        if (!(u->w3B4 & 0x8000)) {
            u->w3B4 |= 0x10000;
        }
        u->w3B4 &= ~0x400000;
        moveSessionRestorePosition(act);
        ((DrvProc*)procFindByScript(lbl_80386F88))->next = 1;
    } else {
        ((DrvProc*)procFindByScript(lbl_80386F88))->next = 2;
    }
}
}
