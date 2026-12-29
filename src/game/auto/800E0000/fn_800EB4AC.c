#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
f32 effectActorUnitFacingAngle(s32*);
#if TARGET_PC
FE10_PROTO void * battleEventSkillEffectName(void *, int);
FE10_PROTO void * effectSpawnByName(char *, s8*);
FE10_PROTO void effectSetAngleYOrRandom(void *, f32);
FE10_PROTO void effectAimAtUnitRecord(void *, char *);
FE10_PROTO int battleEventListFirstSkill(void *);
FE10_PROTO int battleEventCodeIsSkill(void *, int);
#else
s32 battleEventSkillEffectName();
s32 effectSpawnByName(s32, s8*);
void effectSetAngleYOrRandom(s32, f32);
M2C_UNK effectAimAtUnitRecord(s32, s32);
s32 battleEventListFirstSkill();
s32 battleEventCodeIsSkill();
#endif
s32 battleEventCodeFighterSide(s8*, s32);
#if TARGET_PC
FE10_PROTO void * battleFighterSlotAddress(void *, int);
#else
s32 * battleFighterSlotAddress();
#endif

void unitActionEffectSpawnForSkill(s8 *arg0, s32 arg1) {
    s32 *temp_r31;
    s32 temp_r3;
    s32 t;

#if TARGET_PC
    temp_r31 = battleFighterSlotAddress(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), battleEventCodeFighterSide(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), arg1));
#else
    temp_r31 = battleFighterSlotAddress(M2C_FIELD(arg0, s8 **, 0x30), battleEventCodeFighterSide(M2C_FIELD(arg0, s8 **, 0x30), arg1));
#endif
#if TARGET_PC
    if (battleEventCodeIsSkill(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), arg1) != 0)
#else
    if (battleEventCodeIsSkill(M2C_FIELD(arg0, s8 **, 0x30), arg1) != 0)
#endif
    {
#if TARGET_PC
        if ((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), u8 *, 0xB) != 1)
#else
        if ((s32) M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), u8 *, 0xB) != 1)
#endif
        {
            return;
        }
        goto block_5;
    }
#if TARGET_PC
    if ((battleEventListFirstSkill(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)))) == 0) || ((s32) M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), u8 *, 0xB) == 1))
#else
    if ((battleEventListFirstSkill(M2C_FIELD(arg0, s8 **, 0x30)) == 0) || ((s32) M2C_FIELD(M2C_FIELD(arg0, s8 **, 0x30), u8 *, 0xB) == 1))
#endif
    {
block_5:
#if TARGET_PC
        if ((temp_r31 != NULL) && ((t = battleEventSkillEffectName(((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30))), arg1)) != 0))
#else
        if ((temp_r31 != NULL) && ((t = battleEventSkillEffectName(M2C_FIELD(arg0, s8 **, 0x30), arg1)) != 0))
#endif
        {
#if TARGET_PC
            temp_r3 = effectSpawnByName(fe10_i2p(t), arg0);
#else
            temp_r3 = effectSpawnByName(t, arg0);
#endif
            if (temp_r3 != 0) {
#if TARGET_PC
                effectAimAtUnitRecord(fe10_i2p(temp_r3), fe10_i2p(*temp_r31));
#else
                effectAimAtUnitRecord(temp_r3, *temp_r31);
#endif
#if TARGET_PC
                effectSetAngleYOrRandom(fe10_i2p(temp_r3), effectActorUnitFacingAngle(temp_r31));
#else
                effectSetAngleYOrRandom(temp_r3, effectActorUnitFacingAngle(temp_r31));
#endif
            }
        }
    }
}

