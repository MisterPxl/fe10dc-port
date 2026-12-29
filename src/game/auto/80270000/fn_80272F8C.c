#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void messageLogOpen(void *, void *);
#else
void messageLogOpen(int, int);
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CC070;
#else
extern s32 lbl_804CC070;
#endif

void conversationRoomMessageLogOpen(
#if TARGET_PC
void *a
#else
int a
#endif
) {
    messageLogOpen(a, lbl_804CC070);
}
