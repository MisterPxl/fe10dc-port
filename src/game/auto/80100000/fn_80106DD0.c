#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int skillTableHasName(void *, void *);
#else
s32 skillTableHasName();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4D8;
#else
extern s32 lbl_804CA4D8;
#endif

void unitEffectiveTeam(u8 *arg0, s8 *arg1) {
    if (skillTableHasName(arg1 + 0x12C, lbl_804CA4D8) != 0) {
        *arg0 = 1;
        return;
    }
#if TARGET_PC
    *arg0 = M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(arg1, u32 *, 0xF4))), u8 *, 8);
#else
    *arg0 = M2C_FIELD(M2C_FIELD(arg1, s8 **, 0xF4), u8 *, 8);
#endif
}
