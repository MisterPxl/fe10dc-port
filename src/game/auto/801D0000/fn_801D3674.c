#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void fn_80083B78(void *);
FE10_PROTO void fn_800893D4(void *);
FE10_PROTO void fn_801E5890(void *);
#else
M2C_UNK fn_80083B78();
M2C_UNK fn_800893D4();
M2C_UNK fn_801E5890();
#endif
#if TARGET_PC
FE10_PROTO void fe10_scripts_screen(int screen, int open, const char* label);
#endif

void fn_801D3674(s8 *arg0) {
#if TARGET_PC
    fe10_scripts_screen(2, 0, 0); /* weapon shop closed */
#endif
#if TARGET_PC
    fn_800893D4(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x4C)));
#else
    fn_800893D4(M2C_FIELD(arg0, s32 *, 0x4C));
#endif
    fn_801E5890(arg0);
    fn_80083B78(arg0);
}
