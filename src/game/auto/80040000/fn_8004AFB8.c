#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void procScriptGotoState(void *, int);
#else
M2C_UNK procScriptGotoState();
#endif
M2C_UNK skillTableCompact();
#if TARGET_PC
FE10_PROTO unsigned char skillTableCountRestricted(void *);
FE10_PROTO int skillTableCapacityUsed(void *);
FE10_PROTO unsigned int unitSkillCapacityMax(void *);
#else
u8 skillTableCountRestricted();
s32 skillTableCapacityUsed();
s32 unitSkillCapacityMax();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB3E0;
#else
extern s32 lbl_804CB3E0;
#endif

#if TARGET_PC
void skillEditCapacityCheck(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void skillEditCapacityCheck(s32 arg0)
#endif
{
    s32 temp_r30;
    s32 temp_r31;

    temp_r30 = lbl_804CB3E0;
    if (skillTableCountRestricted(FE10_I2P(temp_r30 + 0x12C)) <= 6U) {
        temp_r31 = unitSkillCapacityMax(FE10_I2P(temp_r30));
        if ((temp_r31 - skillTableCapacityUsed(FE10_I2P(temp_r30 + 0x12C))) >= 0) {
            skillTableCompact(FE10_I2P(temp_r30 + 0x12C));
            return;
        }
    }
    procScriptGotoState(arg0, 0xA);
}
