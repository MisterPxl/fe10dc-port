#include "game/names.h"
#include "game/auto/m2c_prelude.h"
M2C_UNK __register_global_object();
M2C_UNK fn_8028BFD8();
extern u8 slotWrapperInit[0x34];
extern u8 slotWrapperDtor[0x5c];
extern u8 slotWrapperArrayDtor[0x1c];
extern u8 lbl_803CB4C0[0x10];
extern u8 lbl_803CB4D0[0x2a0];

void tradeSlotWrapperArrayStaticInit(void) {
    fn_8028BFD8(lbl_803CB4D0, slotWrapperInit, slotWrapperDtor, 0x30, 0xE);
    __register_global_object(0, slotWrapperArrayDtor, lbl_803CB4C0);
}
