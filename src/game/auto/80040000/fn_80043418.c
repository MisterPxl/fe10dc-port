#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
FE10_PROTO void * inputSlotAt(s32);
FE10_PROTO void procPhaseChangeSpawn(void *);
FE10_PROTO void soundBgmStopInSlot(int, float);
#else
s8 * gameDataSettingsPtr();
s32 inputSlotAt(s32);
M2C_UNK procPhaseChangeSpawn();
M2C_UNK soundBgmStopInSlot();
#endif
extern u8 lbl_803CAB38[0x988];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB5B8;
#else
extern s32 lbl_804CB5B8;
#endif
extern f32 lbl_804CCDF8;

#if TARGET_PC
void turnHookRun(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void turnHookRun(s32 arg0)
#endif
{
    u8 temp_r0;

    temp_r0 = M2C_FIELD((lbl_803CAB38 + M2C_FIELD(lbl_803CAB38, u8 *, 0x11)), u8 *, 0x14);
    if ((s32) temp_r0 != 0) {
        if ((temp_r0 == 1) && (((u32) M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u32 *, 4) >> 0x1FU) != 0)) {
            lbl_804CB5B8 = inputSlotAt(M2C_FIELD(lbl_803CAB38, u8 *, 0x11));
        }
        soundBgmStopInSlot(3, lbl_804CCDF8);
        procPhaseChangeSpawn(arg0);
    }
}
