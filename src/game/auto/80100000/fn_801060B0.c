#include "game/names.h"
#include "game/auto/m2c_prelude.h"
s32 cardErrorJump(void *);
M2C_UNK saveCardImageValidate();
#if TARGET_PC
FE10_PROTO extern u8 lbl_804CB778[];   /* the bank object; rP reads its first word as a host pointer */
#else
extern u8 lbl_804CB778[0x8];
#endif

void openSeqStep2(s8 *arg0) {
    if (cardErrorJump(arg0) == 0) {
        saveCardImageValidate(lbl_804CB778, M2C_FIELD(arg0, s32 *, 0x60) != 0);
    }
}
