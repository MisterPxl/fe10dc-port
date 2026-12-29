#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * residentSymbolFind(char *, ...);
FE10_PROTO void eventStartFromResident(void *, void *);
#else
s32 residentSymbolFind();
M2C_UNK eventStartFromResident();
#endif

s32 nodeOpRunEventIfResident(s8 *arg0) {
    s32 temp_r31;
    s8 *temp_r4;

#if TARGET_PC
    temp_r4 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 4)));
#else
    temp_r4 = M2C_FIELD(arg0, s8 **, 4);
#endif
    temp_r31 = M2C_FIELD(temp_r4, s32 *, 4);
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 4) = fe10_c32((const void*)((s8 *) (temp_r4 + 8)));
#else
    M2C_FIELD(arg0, s8 **, 4) = (s8 *) (temp_r4 + 8);
#endif
#if TARGET_PC
    if (residentSymbolFind(fe10_i2p(temp_r31), temp_r4) == 0) {
#else
    if (residentSymbolFind(temp_r31, temp_r4) == 0) {
#endif
        return 1;
    }
#if TARGET_PC
    eventStartFromResident(fe10_i2p(temp_r31), arg0);
#else
    eventStartFromResident(temp_r31, arg0);
#endif
    return 0;
}
