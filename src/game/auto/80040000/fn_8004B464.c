#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO int gameDataHasConvoy(void *);
FE10_PROTO char * messageTextResolve(char *);
#else
s32 gameDataHasConvoy();
M2C_UNK messageTextResolve();
#endif
extern u8 lbl_8037D2AC[0xd];
extern u8 lbl_8037D2BC[0xd];
extern u8 lbl_803CAB38[0x988];

void convoyPostSendOrDrop(void) {
    if (gameDataHasConvoy(lbl_803CAB38) != 0) {
        messageTextResolve(lbl_8037D2BC);
        return;
    }
    messageTextResolve(lbl_8037D2AC);
}
