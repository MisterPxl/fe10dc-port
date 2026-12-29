#include "game/names.h"
/* Unit stats (base + job + personal, clamped to the job cap), 80122460..80124144. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off

extern "C" {

extern void unitEffectiveTeam(void*, Unit*);
extern int skillTableHasName(void*, void*);
extern void* lbl_804CA4EC;
extern void* lbl_804CA4F4;
extern s8 unitItemModifierMaxHp(Unit*);
extern s8 unitItemModifierStrength(Unit*);
extern s8 unitItemModifierMagic(Unit*);
extern s8 unitItemModifierSkill(Unit*);
extern s8 unitItemModifierSpeed(Unit*);
extern s8 unitItemModifierLuck(Unit*);
extern s8 unitItemModifierDefense(Unit*);
extern s8 unitItemModifierResistance(Unit*);
extern s8 unitItemModifierWeight(Unit*);
#if TARGET_PC   /* the definition returns s8: AArch64 leaves the upper bits of w0 undefined */
extern s8 unitItemModifierMovement(Unit*);
#else
extern int unitItemModifierMovement(Unit*);
#endif
extern int unitMoveStopStatusAny(void*);

void unitTeamRefreshFromBlock(Unit* u) {
    unitEffectiveTeam(u->u390, u);
}

static inline s16 StatClamp(int v, int max) {
    if (v > max) {
        v = max;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

static inline int StatJ(Unit* u, int i) {
    return u->stat[i] + u->job->base[i];
}

static inline s16 StatBaseF(Unit* u, int i) {
    int a = StatJ(u, i); int v = u->person->base[i] + a;
    if (v > u->job->max[i]) {
        v = u->job->max[i];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

#define STAT_BASE(u, i) StatBaseF(u, i)

static inline s16 StatDoubled(Unit* u, int i) {
    int v = STAT_BASE(u, i);
    if (skillTableHasName(u->skills, lbl_804CA4EC)) {
        if (skillTableHasName(u->skills, lbl_804CA4F4) || (u->flags10C & 0x8000000)) {
            v *= 1.5f;
        } else {
            v *= 2;
        }
    }
    if (v > u->job->max[i]) {
        v = u->job->max[i];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

static inline s8 Move(Unit* u) {
    int v = u->u116 + u->job->f5;
    if (v > 20) {
        v = 20;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

s16 unitBaseMaxHp(Unit* u) {
    return STAT_BASE(u, 0);
}

s16 unitBaseStrength(Unit* u) {
    return STAT_BASE(u, 1);
}

s16 unitBaseMagic(Unit* u) {
    return STAT_BASE(u, 2);
}

s16 unitBaseSkill(Unit* u) {
    return STAT_BASE(u, 3);
}

s16 unitBaseSpeed(Unit* u) {
    return STAT_BASE(u, 4);
}

s16 unitBaseLuck(Unit* u) {
    return STAT_BASE(u, 5);
}

s16 unitBaseDefense(Unit* u) {
    return STAT_BASE(u, 6);
}

s16 unitBaseResistance(Unit* u) {
    return STAT_BASE(u, 7);
}

s8 unitBaseMovementClamped(Unit* u) {
    return Move(u);
}

s16 unitLaguzMaxHp(Unit* u) {
    return STAT_BASE(u, 0);
}

s16 unitLaguzStrength(Unit* u) {
    return StatDoubled(u, 1);
}

s16 unitLaguzMagic(Unit* u) {
    return StatDoubled(u, 2);
}

s16 unitLaguzSkill(Unit* u) {
    return StatDoubled(u, 3);
}

s16 unitLaguzSpeed(Unit* u) {
    return StatDoubled(u, 4);
}

s16 unitLaguzLuck(Unit* u) {
    int v = STAT_BASE(u, 5);
    if (v > u->job->max[5]) {
        v = u->job->max[5];
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

s16 unitLaguzDefense(Unit* u) {
    return StatDoubled(u, 6);
}

s16 unitLaguzResistance(Unit* u) {
    return StatDoubled(u, 7);
}

s8 unitMovementClamped(Unit* u) {
    int v = Move(u);
    if (v > 20) {
        v = 20;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

int unitStatBonusByIndex(Unit* u, u32 i) {
    switch (i) {
    case 0:
        return u->stat[0];
    case 1:
        return u->stat[1];
    case 2:
        return u->stat[2];
    case 3:
        return u->stat[3];
    case 4:
        return u->stat[4];
    case 5:
        return u->stat[5];
    case 6:
        return u->stat[6];
    case 7:
        return u->stat[7];
    }
    return -1;
}

static inline s16 StatRoom(Unit* u, int i) {
    int v = u->job->max[i];
    if (u->job->promoted && skillTableHasName(u->skills, lbl_804CA4EC)) {
        v = ((Job*)u->job->promoted)->max[i];
    }
    return v - (u->person->base[i] + u->job->base[i]);
}

s16 unitCapRoomMaxHp(Unit* u) {
    return StatRoom(u, 0);
}

s16 unitCapRoomStrength(Unit* u) {
    return StatRoom(u, 1);
}

s16 unitCapRoomMagic(Unit* u) {
    return StatRoom(u, 2);
}

s16 unitCapRoomSkill(Unit* u) {
    return StatRoom(u, 3);
}

s16 unitCapRoomSpeed(Unit* u) {
    return StatRoom(u, 4);
}

s16 unitCapRoomLuck(Unit* u) {
    return StatRoom(u, 5);
}

s16 unitCapRoomDefense(Unit* u) {
    return StatRoom(u, 6);
}

s16 unitCapRoomResistance(Unit* u) {
    return StatRoom(u, 7);
}

s8 unitCapRoomWeight(Unit* u) {
    int v = 0x63;
    if (u->job->promoted && skillTableHasName(u->skills, lbl_804CA4EC)) {
        v = 0x63;
    }
    return v - (u->person->level1F + u->job->levelF0);
}

s8 unitCapRoomMovement(Unit* u) {
    int v = 0x14;
    if (u->job->promoted && skillTableHasName(u->skills, lbl_804CA4EC)) {
        v = 0x14;
    }
    return v - u->job->f5;
}

s16 unitEffectiveMaxHp(Unit* u) {
    s16 v = STAT_BASE(u, 0);
    return v + unitItemModifierMaxHp(u);
}

s16 unitEffectiveStrength(Unit* u) {
    s16 v = StatDoubled(u, 1);
    s16 r = v + unitItemModifierStrength(u);
    if (r < 0) {
        r = 0;
    }
    return r;
}

s16 unitEffectiveMagic(Unit* u) {
    s16 v = StatDoubled(u, 2);
    s16 r = v + unitItemModifierMagic(u);
    if (r < 0) {
        r = 0;
    }
    return r;
}

s16 unitEffectiveSkill(Unit* u) {
    s16 v = StatDoubled(u, 3);
    s16 r = v + unitItemModifierSkill(u);
    if (r < 0) {
        r = 0;
    }
    return r;
}

s16 unitEffectiveSpeed(Unit* u) {
    s16 v = StatDoubled(u, 4);
    s16 r = v + unitItemModifierSpeed(u);
    if (r < 0) {
        r = 0;
    }
    return r;
}

s16 unitEffectiveLuck(Unit* u) {
    int v = STAT_BASE(u, 5);
    s16 r;
    if (v > u->job->max[5]) {
        v = u->job->max[5];
    }
    if (v < 0) {
        v = 0;
    }
    r = (s16)v + unitItemModifierLuck(u);
    if (r < 0) {
        r = 0;
    }
    return r;
}

s16 unitEffectiveDefense(Unit* u) {
    s16 v = StatDoubled(u, 6);
    s16 r = v + unitItemModifierDefense(u);
    if (r < 0) {
        r = 0;
    }
    return r;
}

s16 unitEffectiveResistance(Unit* u) {
    s16 v = StatDoubled(u, 7);
    s16 r = v + unitItemModifierResistance(u);
    if (r < 0) {
        r = 0;
    }
    return r;
}

s8 unitWeightBase(Unit* u) {
    int v = *(s8*)&u->person->level1F;
    v += u->job->levelF0;
    v += (s8)u->exp115;
    v += unitItemModifierWeight(u);
    if (v > 0x63) {
        v = 0x63;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

s8 unitEffectiveMovement(Unit* u) {
    if (unitMoveStopStatusAny(u->skills110)) {
        return 0;
    }
    {
        int v = Move(u);
        s8 r;
        if (v > 20) {
            v = 20;
        }
        if (v < 0) {
            v = 0;
        }
        r = v + unitItemModifierMovement(u);
        if (r > 20) {
            r = 20;
        }
        if (r < 0) {
            r = 0;
        }
        return r;
    }
}

s8 unitWeightEffective(Unit* u) {
    int v = *(s8*)&u->person->level1F;
    v += u->job->levelF0;
    v += (s8)u->exp115;
    v += unitItemModifierWeight(u);
    if (v > 0x63) {
        v = 0x63;
    }
    if (v < 0) {
        v = 0;
    }
    v = (s8)v + (s8)(u->job->f2 + u->job->f4);
    if (v > 0x63) {
        v = 0x63;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

}
