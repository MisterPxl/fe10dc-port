#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * messageTextResolve(char *);
#else
M2C_UNK messageTextResolve();
#endif

void
#if TARGET_PC
*
#endif
achieveEntryTextAt(
#if TARGET_PC
s8 *arg0, s32 arg1
#else
s32 arg0, s32 arg1
#endif
) {
#if TARGET_PC
    return messageTextResolve(arg0 + (arg1 << 5));
#else
    messageTextResolve(arg0 + (arg1 << 5));
#endif
}
