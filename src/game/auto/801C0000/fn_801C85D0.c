#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void battleInitFromTableWithUnit(void *, void *, char);
FE10_PROTO void battleSequenceInit(void *, char);
FE10_PROTO void mapObjRemoveAt(void *, char, char, unsigned int);
#else
M2C_UNK battleInitFromTableWithUnit();
M2C_UNK battleSequenceInit();
M2C_UNK mapObjRemoveAt();
#endif
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803CB770[0x10];

s32 itemUseFreyrBomb(void) {
#if TARGET_PC
    battleInitFromTableWithUnit(lbl_803C8E80, fe10_p32((u32)M2C_FIELD(lbl_803CA870, s32 *, 0)), -1);
#else
    battleInitFromTableWithUnit(lbl_803C8E80, M2C_FIELD(lbl_803CA870, s32 *, 0), -1);
#endif
    battleSequenceInit(lbl_803C8E80, (s8) M2C_FIELD(lbl_803CA870, u8 *, 0xE));
    mapObjRemoveAt(lbl_803CB770, (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x13), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x14), 0xD);
    return 1;
}
