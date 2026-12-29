#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * residentSymbolFind(char *);
#else
M2C_UNK residentSymbolFind(s32);
#endif

void
#if TARGET_PC
*
#endif
itemRecordByName(
#if TARGET_PC
const char *arg0
#else
s32 arg0
#endif
) {
#if TARGET_PC
    return residentSymbolFind(arg0);
#else
    residentSymbolFind(arg0);
#endif
}
