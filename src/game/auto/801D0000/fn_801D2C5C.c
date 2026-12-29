#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void nodeUnblock(void *);
FE10_PROTO void procHoldCountDec(void *);
FE10_PROTO void rectFloatSet(void *, unsigned char, float);
FE10_PROTO void * menuObjectSpawn(char *, void *);
FE10_PROTO void * rectNodeFindByName(char *);
FE10_PROTO void rectNodeUnlinkNamed(char *);
FE10_PROTO void procLockDec(void *);
#else
M2C_UNK nodeUnblock();
M2C_UNK procHoldCountDec(s32);
M2C_UNK rectFloatSet();
s8 * menuObjectSpawn();
s32 rectNodeFindByName();
M2C_UNK rectNodeUnlinkNamed();
M2C_UNK procLockDec();
#endif
extern u8 lbl_8036EA88[0x10];
extern f32 lbl_804CF780;
extern f32 lbl_804CF784;

void procBaseSaveLeaveRelease(s8 *arg0) {
    M2C_UNK *temp_r31;
    M2C_UNK *t;
    s8 *temp_r31_2;
    s32 temp_r3;

#if TARGET_PC
    procHoldCountDec(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x4C)));
#else
    procHoldCountDec(M2C_FIELD(arg0, s32 *, 0x4C));
#endif
#if TARGET_PC
    t = ((M2C_UNK *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x40)));
#else
    t = M2C_FIELD(arg0, M2C_UNK **, 0x40);
#endif
    if (t != NULL) {
        temp_r3 = rectNodeFindByName(t);
        if (temp_r3 == 0) {
#if TARGET_PC
            temp_r31 = ((M2C_UNK *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x40)));
#else
            temp_r31 = M2C_FIELD(arg0, M2C_UNK **, 0x40);
#endif
            if (temp_r31 != NULL) {
                rectNodeUnlinkNamed(temp_r31);
            }
            if (temp_r31 != NULL) {
#if TARGET_PC
                M2C_FIELD(arg0, u32 *, 0x40) = fe10_c32((const void*)(temp_r31));
#else
                M2C_FIELD(arg0, M2C_UNK **, 0x40) = temp_r31;
#endif
                rectFloatSet(temp_r31_2 = menuObjectSpawn(temp_r31, arg0), 2, lbl_804CF780);
                rectFloatSet(menuObjectSpawn(lbl_8036EA88, temp_r31_2), 2, lbl_804CF784);
            }
        } else {
#if TARGET_PC
            procHoldCountDec(fe10_i2p(temp_r3));
#else
            procHoldCountDec(temp_r3);
#endif
        }
    }
    procLockDec(arg0);
    nodeUnblock(arg0);
}

