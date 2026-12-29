#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * messageTextResolve(char *);
#else
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_80390ED0[0xa];

void menuCaptionChant(void) {
    messageTextResolve(lbl_80390ED0);
}
