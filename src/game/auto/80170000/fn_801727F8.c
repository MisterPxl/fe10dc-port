#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * mapObjFindAt(void *, char, char, unsigned int);
FE10_PROTO void * recordListAppendInit(void *, char, char, unsigned char, void *);
FE10_PROTO short mapTileMoveCostForUnit(void *, char, char);
#else
s32 mapObjFindAt();
M2C_UNK recordListAppendInit();
s16 mapTileMoveCostForUnit();
#endif
extern u8 lbl_803CB770[0x10];
extern u8 lbl_803E7320[0x1208];
extern u8 lbl_803EC898[0x15867];

#if TARGET_PC
/* host: the functor is clang layout (8-byte vptr at 0); builder: aiTrapNeighboursCollect {void* vt; Unit* u; u8 k}, k at +0x10 */
#define K7F8(a) M2C_FIELD(a, u8 *, 0x10)
#else
#define K7F8(a) M2C_FIELD(a, u8 *, 8)
#endif
void aiAddFreeTileCandidate(s8 *arg0, s8 arg1, s8 arg2) {
    s32 temp_r30;
    s8 *temp_r3;

    temp_r30 = arg1 + (arg2 << 6);
    temp_r3 = lbl_803EC898 + temp_r30;
    if (((s32) M2C_FIELD(temp_r3, u8 *, 0xD) == 0) && !(M2C_FIELD(temp_r3, u8 *, 0x300D) & 1) && (mapTileMoveCostForUnit(lbl_803EC898, arg1, arg2) <= 0x7530) && (mapObjFindAt(lbl_803CB770, arg1, arg2, K7F8(arg0)) == 0) && ((s8) M2C_FIELD((lbl_803EC898 + 0x10000 + temp_r30), u8 *, -0xE72) == 0)) {
#if TARGET_PC
        recordListAppendInit(lbl_803E7320, arg1, arg2, 0, fe10_i2p(K7F8(arg0)));
#else
        recordListAppendInit(lbl_803E7320, arg1, arg2, 0, M2C_FIELD(arg0, u8 *, 8));
#endif
    }
}
