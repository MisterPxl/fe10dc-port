#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * residentSymbolFind(char *);
#else
s8 * residentSymbolFind();
#endif
s32 aiVersusModeActive();
#if TARGET_PC
FE10_PROTO unsigned int aiTeamIsAutomatic(void *);
#else
s32 aiTeamIsAutomatic();
#endif

s32 unitIsAutoControlled(s8 *arg0) {
    if ((aiVersusModeActive() != 0) || (aiTeamIsAutomatic(arg0) != 0)) {
        return 1;
    }
#if TARGET_PC
    return M2C_FIELD(residentSymbolFind(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x3A0))), u8 *, 7) != 0;
#else
    return M2C_FIELD(residentSymbolFind(M2C_FIELD(arg0, s32 *, 0x3A0)), u8 *, 7) != 0;
#endif
}
