#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void shopListWindowMoveCursor(void *, void *);
#else
M2C_UNK shopListWindowMoveCursor(s32);
#endif

void forgeOptionWindowMoveCursor(
#if TARGET_PC
void *arg0, void *arg1
#else
s32 arg0
#endif
) {
#if TARGET_PC
    shopListWindowMoveCursor(arg0, arg1);
#else
    shopListWindowMoveCursor(arg0);
#endif
}
