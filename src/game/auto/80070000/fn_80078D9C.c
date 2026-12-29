#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * heapAllocBestFit(void *, s32);
#else
s32 heapAllocBestFit(s32, s32);
#endif
s32 fileGroupGet();
#if TARGET_PC
FE10_PROTO void fn_8031DD44(void *);
FE10_PROTO void fn_8031DE20(void *);
#else
M2C_UNK fn_8031DD44();
M2C_UNK fn_8031DE20();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_803CD868[16];
#else
extern u8 lbl_803CD868[0x40];
#endif
extern u8 lbl_803CD8A8[0x38];
#if TARGET_PC
void fe10_report_heap(int i, void* h, int size, void* ra);   /* gx_aurora.cpp: diagnostics */
void fe10_heapcheck(int frame);   /* heapcheck.cpp: FE10_HEAPCHECK */
#endif

s32
#if TARGET_PC
*
#endif
heapAllocFileCacheMode(s32 arg0) {
#if TARGET_PC
    u8 *temp_r31;
#else
    s32 temp_r31;
#endif
    s32 temp_r31_2;

    fn_8031DD44(lbl_803CD8A8 + 4);
    temp_r31_2 = fileGroupGet();
    fn_8031DD44(lbl_803CD8A8 + 4);
#if TARGET_PC
    if ((unsigned)temp_r31_2 >= 16 || (uintptr_t)lbl_803CD868[temp_r31_2] - fe10_win < 0x10000 || (uintptr_t)lbl_803CD868[temp_r31_2] - fe10_win >= 0x100000000ull)
        fe10_report_heap(temp_r31_2, lbl_803CD868[(unsigned)temp_r31_2 & 15], arg0, __builtin_return_address(0));
    fe10_heapcheck(-5);
    temp_r31 = heapAllocBestFit(lbl_803CD868[temp_r31_2], arg0);
#else
    temp_r31 = heapAllocBestFit(*(s32*)(lbl_803CD868 + (temp_r31_2 * 4)), arg0);
#endif
    fn_8031DE20(lbl_803CD8A8 + 4);
    fn_8031DE20(lbl_803CD8A8 + 4);
    return temp_r31 + 0x20;
}

