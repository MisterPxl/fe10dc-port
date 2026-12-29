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
armyRecordNameText(s8 *arg0) {
#if TARGET_PC
    return messageTextResolve((char *)fe10_p32(fe10_ld32(arg0 + 8)));   /* FE10Data record: big-endian */
#else
    messageTextResolve(M2C_FIELD(arg0, s32 *, 8));
#endif
}
