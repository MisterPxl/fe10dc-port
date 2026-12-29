#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * messageTextResolve(char *);
#else
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_80378DD0[0x11];

void menuCaptionChooseReinforcements(void) {
    messageTextResolve(lbl_80378DD0);
}
