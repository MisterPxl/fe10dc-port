#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * heapAllocAligned(int, int);
FE10_PROTO void scriptVmSetStatus(void *);
#else
s32 heapAllocAligned();
M2C_UNK scriptVmSetStatus();
#endif

s32 scriptVmStackAlloc(s8 *arg0, s32 arg1) {
    s32 temp_r3;

    scriptVmSetStatus(0);
    temp_r3 = heapAllocAligned(arg1 * 4, 0x40);
    M2C_FIELD(arg0, s32 *, 0) = temp_r3;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    if (temp_r3 == 0) {
        scriptVmSetStatus(4);
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0x18) = temp_r3;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C) = 0;
    M2C_FIELD(arg0, s8 *, 0x1D) = 0;
    return 1;
}
