#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * messageTextResolve(char *);
#else
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_8037D284[0xd];

void dropSkillConfirmSlot94PostDropText(void) {
    messageTextResolve(lbl_8037D284);
}
