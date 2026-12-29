#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int unitStatusAnyActiveAlt(unsigned short *);
FE10_PROTO int skillTableHasName(void *, void *);
#else
s32 unitStatusAnyActiveAlt();
s32 skillTableHasName();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA5A8;
#else
extern s32 lbl_804CA5A8;
#endif

void fxEntityFlagsFromSkills(s8 *arg0, s8 *arg1) {
    s32 var_r3;
    u8 temp_r0;

    if (arg1 != NULL) {
        if (skillTableHasName(arg1 + 0x12C, lbl_804CA5A8) != 0) {
            M2C_FIELD(arg0, s32 *, 0x50) = (s32) (M2C_FIELD(arg0, s32 *, 0x50) | 0x20000);
        }
        if (unitStatusAnyActiveAlt(arg1 + 0x110) != 0) {
            M2C_FIELD(arg0, s32 *, 0x50) = (s32) (M2C_FIELD(arg0, s32 *, 0x50) | 0x40000);
        }
        temp_r0 = M2C_FIELD(arg1, u8 *, 0xFE);
        var_r3 = 0;
        if (((s8) temp_r0 >= 0xF) && ((s8) temp_r0 < 0x1E)) {
            var_r3 = 1;
        }
        if (var_r3 != 0) {
            M2C_FIELD(arg0, s32 *, 0x50) = (s32) (M2C_FIELD(arg0, s32 *, 0x50) | 0x10000);
        }
        if ((s8) M2C_FIELD(arg1, u8 *, 0xFE) >= 0x1E) {
            M2C_FIELD(arg0, s32 *, 0x50) = (s32) (M2C_FIELD(arg0, s32 *, 0x50) | 0x10000);
        }
    }
}
