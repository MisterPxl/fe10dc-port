#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * messageTextResolve(char *);
#else
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_804CA180[0x6];

void dialogMdRa(void) {
    messageTextResolve(lbl_804CA180);
}
