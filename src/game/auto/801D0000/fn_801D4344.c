#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * messageTextResolve(char *);
#else
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_8038C00C[0xd];

void baseMenuCaptionEditSkill(void) {
    messageTextResolve(lbl_8038C00C);
}
