#include "game/names.h"
/* AI: top-level action selection, 80152274..80152C20. */
#include "game/rM_8014C9F8/ai.h"

extern "C" {

extern int aiSearchAttack(void*, void*, u8);
extern int aiMoveTowardTile(Unit*, s8, s8);
#if TARGET_PC
extern FE10_PROTO int aiRunStaffHandlerKind81(Unit*, ptr32<const void>, ptr32<const void>);
#else
extern int aiRunStaffHandlerKind81(Unit*, void*, void*);
#endif
extern int unitIsAutoControlled(Unit*);
extern int aiUpdateLowHpFlag(Unit*);
extern int aiUseItemOnSelf(Unit*, u16);
extern int aiTakeHealItemFromUnit(Unit*, u16);
extern int aiMoveToHealingTileInRange(Unit*, u16);
extern int aiMoveToHealingTileAnywhere(Unit*, u16);
extern int aiMoveToItemHolder(Unit*, u16);
extern void aiStealOrChooseAction(Unit*);

static inline void AiFinish(Unit* u) {
    if (lbl_803CA870.action == 1) {
        s8 c = aiPickMetamorphoseKind(u);
        if (c >= 0) {
            if (lbl_804183F0.done) {
                actionStateSet(&lbl_803CA870, 0x3D);
            } else {
                int x = u->x;
                int y = u->y;
                aiStartMove(0x3D, x, y, u, x, y, 0, c, 0);
            }
        }
    }
}

#pragma use_lmw_stmw off
int aiStepMoveToUnit(Unit* u) {
    Unit* t = (Unit*)gameDataTeamRecordGetWord0(u->ai);
    if (t->flags10C & 0x98) {
        lbl_804183F0.res[0] = 1;
        return 0;
    }
    if (t->flags10C & 4) {
        lbl_804183F0.res[0] = 4;
    } else {
        lbl_804183F0.res[0] = 0;
    }
    return aiMoveTowardTile(u, t->x, t->y);
}

#pragma use_lmw_stmw off
void aiStepMoveToTile(Unit* u) {
    s8 y = gameDataTeamRecordGetTileRow(u->ai);
    aiMoveTowardTile(u, gameDataTeamRecordGetTileCol(u->ai), y);
}

#pragma use_lmw_stmw off
int aiStepMoveToSafestSquare(Unit* u) {
    s16 x;
    s16 y;
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    }
    if (aiFindNearestSafeTile(u, 0, &x, &y) == 1) {
        aiStartMove(1, (s8)x, (s8)y, NULL, (s8)x, (s8)y, -1, 0, 0);
    }
    return 1;
}

#pragma use_lmw_stmw off
int aiControlModeDefaultDone(void) { return 1; }

/* from fn_80152274.cpp */
static inline void AiFinish2(Unit* u) {
    if (lbl_803CA870.action == 1) {
        s8 c = aiPickMetamorphoseKind(u);
        if (c >= 0) {
            if (lbl_804183F0.done) {
                actionStateSet(&lbl_803CA870, 0x3D);
            } else {
                int x = (s8)*(u8*)&u->x;
                int y = u->y;
                aiStartMove(0x3D, x, y, u, x, y, 0, c, 0);
            }
        }
    }
}
#pragma use_lmw_stmw off
int aiControlMode2Run(Unit* u) {
    s16 x;
    s16 y;
    Fn3 f6;
    Fn3 f5;
    Fn2 f4;
    Fn2 f3;
    Fn2 f2;
    Fn2 f1;
    f3.u = u;
    f3.vt = lbl_80387338;
    f4.u = u;
    f4.vt = lbl_80387308;
    if (aiRunStaffHandlerOtherKinds(u, &f4, &f3) == 0) {
        f2.u = u;
        f2.vt = lbl_80387308;
        if (aiSearchStealTarget(u, &f2) == 0) {
            f1.vt = lbl_80387338;
            f1.u = u;
            f6.u = u;
            f6.vt = lbl_80387248;
            f6.b = 1;
            if (aiSearchAttack(&f6, &f1, 0xF) == 0) {
                f5.u = u;
                f5.vt = lbl_80387248;
                f5.b = 1;
                if (aiFindNearestUnitTile(&f5, u, &x, &y)) {
                    aiFillAndMoveToward(u, x, y, 1, 0xFFFF, 1, 0, -1);
                }
            }
        }
    }
    AiFinish2(u);
    return 1;
}

/* from fn_80152274.cpp */
#pragma use_lmw_stmw off
int aiMoveTowardTile(Unit* u, s8 x, s8 y) {
    if ((lbl_804183F0.flags & 2) || (u->w3B4 & 0x7000000)) {
        return 0;
    }
    aiFillAndMoveToward(u, x, y, 1, 0xFFFF, 1, 0, -1);
    if (lbl_804183F0.done == 0 ||
        (x != u->x && u->x == lbl_803CA870.x && y != u->y && u->y == lbl_803CA870.y)) {
        aiFillAndMoveTowardFlood(u, x, y, 1, 0xFFFF, 1, 0, -1);
    }
    if (lbl_804183F0.done != 0) {
        s8 ax = lbl_803CA870.x;
        int ar = gameDataTeamRecordGetTileCol(u->ai);
        if (ar == ax) {
            s8 ay = lbl_803CA870.y;
            int br = gameDataTeamRecordGetTileRow(u->ai);
            if (br == ay && kind5NodeExists(0xE, lbl_803CA870.x, (s8)*(u8*)&lbl_803CA870.y)) {
                actionStateSet(&lbl_803CA870, 0xE);
            }
        }
    }
    return 1;
}

/* from fn_80152274.cpp */
#pragma use_lmw_stmw off
int aiControlMode4Run(Unit* u) {
    Fn2 f1;
    Fn2 f2;
    if (lbl_804183F0.flags & 4) {
        return 1;
    }
    f2.u = u;
    f2.vt = lbl_80387338;
    f1.u = u;
    f1.vt = lbl_80387308;
    if (aiRunStaffHandlerKind81(u, &f1, &f2) == 0 && unitIsAutoControlled(u) != 0 && aiUpdateLowHpFlag(u) != 0) {
        int k = 0x10000;
        if (aiUseItemOnSelf(u, k - 1)) {
            return 1;
        }
        if (aiTakeHealItemFromUnit(u, k - 1)) {
            return 1;
        }
        if (aiMoveToHealingTileInRange(u, k - 1)) {
            aiStealOrChooseAction(u);
        } else if (aiMoveToHealingTileAnywhere(u, k - 1)) {
            aiStealOrChooseAction(u);
        } else if (aiMoveToItemHolder(u, k - 1)) {
            aiStealOrChooseAction(u);
        }
    }
    return 1;
}

#pragma use_lmw_stmw off
int aiControlMode3Run(Unit* u) {
    s16 x;
    s16 y;
    Fn3 f4;
    Fn3 f2;
    Fn3 f6;
    Fn3 f5;
    Fn2 f3;
    Fn2 f1;
    f3.vt = lbl_80387338;
    f3.u = u;
    f4.u = u;
    f4.vt = lbl_80387228;
    f4.b = 1;
    if (aiRunStaffHandlerOtherKinds(u, &f4, &f3) == 0) {
        f2.u = u;
        f2.vt = lbl_80387228;
        f2.b = 1;
        if (aiSearchStealTarget(u, &f2) == 0) {
            f1.vt = lbl_80387338;
            f1.u = u;
            f6.u = u;
            f6.vt = lbl_80387228;
            f6.b = 1;
            if (aiSearchAttack(&f6, &f1, 0xF) == 0) {
                f5.u = u;
                f5.vt = lbl_80387228;
                f5.b = 1;
                if (aiFindNearestUnitTile(&f5, u, &x, &y)) {
                    aiFillAndMoveToward(u, x, y, 1, 0xFFFF, 1, 0, -1);
                }
            }
        }
    }
    AiFinish2(u);
    return 1;
}

#pragma use_lmw_stmw off
int aiControlMode1Run(Unit* u) {
    s16 x;
    s16 y;
    Unit* a = (Unit*)gameDataTeamRecordGetWord0(u->ai);
    if (a->flags10C & 0x98) {
        lbl_804183F0.res[0] = 1;
        return 0;
    }
    if (a->flags10C & 4) {
        lbl_804183F0.res[0] = 4;
        return 0;
    }
    {
    Fn3 f4;
    Fn3 f2;
    Fn3 f6;
    Fn3 f5;
    Fn2 f3;
    Fn2 f1;
    f3.vt = lbl_80387338;
    f3.u = u;
    f4.u = u;
    f4.vt = lbl_80387238;
    f4.b = 1;
    if (aiRunStaffHandlerOtherKinds(u, &f4, &f3) == 0) {
        f2.u = u;
        f2.vt = lbl_80387238;
        f2.b = 1;
        if (aiSearchStealTarget(u, &f2) == 0) {
            f1.vt = lbl_80387338;
            f1.u = u;
            f6.u = u;
            f6.vt = lbl_80387238;
            f6.b = 1;
            if (aiSearchAttack(&f6, &f1, 0xF) == 0) {
                f5.u = u;
                f5.vt = lbl_80387238;
                f5.b = 1;
                if (aiFindNearestUnitTile(&f5, u, &x, &y)) {
                    aiFillAndMoveToward(u, x, y, 1, 0xFFFF, 1, 0, -1);
                }
            }
        }
    }
    }
    AiFinish2(u);
    lbl_804183F0.res[0] = 0;
    return 1;
}
}
