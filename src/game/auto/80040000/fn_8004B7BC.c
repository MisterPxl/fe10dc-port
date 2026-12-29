#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * messageTextResolve(char *);
#else
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_804CA1B0[0x6];

void dialogMdA2Alt(void) {
    messageTextResolve(lbl_804CA1B0);
}
