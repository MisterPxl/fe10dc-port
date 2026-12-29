#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void listDrawRows(void *);
#else
M2C_UNK listDrawRows(s32);
#endif

void procBaseSecondhandShopDraw(s32 arg0) {
#if TARGET_PC
    listDrawRows(fe10_i2p(arg0));
#else
    listDrawRows(arg0);
#endif
}
