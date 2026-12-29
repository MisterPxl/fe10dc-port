#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int animModeIndexByName(char *);
FE10_PROTO void * unitAnimRecordStart(void *, int, int, unsigned short, void *);
#else
s32 animModeIndexByName();
M2C_UNK unitAnimRecordStart();
#endif

void unitAnimRecordStartByName(
#if TARGET_PC
void *arg0, s8 *arg1, s32 arg2, s32 arg3, s32 arg4
#else
s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4
#endif
) {
#if TARGET_PC
    unitAnimRecordStart(arg0, animModeIndexByName(arg1), arg2, arg3, fe10_i2p(arg4));
#else
    unitAnimRecordStart(arg0, animModeIndexByName(arg1), arg2, arg3, arg4);
#endif
}
