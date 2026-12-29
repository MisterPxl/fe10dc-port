#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void noticePopupAdd(char *, unsigned char, int, unsigned int);
FE10_PROTO unsigned char * selectedItemSlotAddress(char *);
FE10_PROTO char * itemSlotNameText(void *);
#else
M2C_UNK noticePopupAdd();
M2C_UNK selectedItemSlotAddress();
M2C_UNK itemSlotNameText(M2C_UNK);
#endif
extern u8 lbl_803CA870[0x130];

void itemSlotNoticePopupAdd(void) {
    noticePopupAdd(itemSlotNameText(selectedItemSlotAddress(lbl_803CA870)), 0, 0x28, 0);
}

