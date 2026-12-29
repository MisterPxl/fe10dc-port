#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO int * heapAllocActive(int, ...);
FE10_PROTO int mapPlaneByteSize(void *, unsigned int);
#else
s32 heapAllocActive();
s32 mapPlaneByteSize();
#endif
M2C_UNK aiRecomputeFlagsAll();
M2C_UNK memset();
extern u8 lbl_8036B0D0[0xf];
extern u8 lbl_803EC898[0x15867];
extern u8 lbl_804183F0[0x250];
extern s32 lbl_804CB8C4;

void aiStateInit(void) {
    M2C_FIELD(lbl_804183F0, s32 *, 8) = 0xFFFF;
    M2C_FIELD(lbl_804183F0, s8 *, 0xC) = 2;
    aiRecomputeFlagsAll(0xFFFF);
    memset(lbl_804183F0 + 0x10, 0, 0x14);
    lbl_804CB8C4 = heapAllocActive(mapPlaneByteSize(lbl_803EC898, 6), lbl_8036B0D0 + 0xF, 0);
}

