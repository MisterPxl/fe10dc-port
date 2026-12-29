#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
M2C_UNK DCInvalidateRange();
#if TARGET_PC
FE10_PROTO void * heapAllocAlignedTail(unsigned int, unsigned int);
FE10_PROTO void * procCreate(void *, void *);
#else
s32 heapAllocAlignedTail();
s8 * procCreate();
#endif
s32 fn_8030585C();
#if TARGET_PC
FE10_PROTO void fn_80305A40(void *, void *, unsigned short, unsigned short, int, int, int, unsigned char);
FE10_PROTO void fn_80305C94(void *, int, int, float, float, float, unsigned char, unsigned char, int);
#else
M2C_UNK fn_80305A40();
M2C_UNK fn_80305C94();
#endif
extern u8 lbl_803829A0[0x28];
extern f32 lbl_804CD5A0;
extern f32 lbl_804CD5D8;
extern f32 lbl_804CD5FC;

void pauseCaptureBufferAlloc(s8 *arg0) {
    s32 temp_r31;
    f32 fb;
    f32 fa;

    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    temp_r31 = fn_8030585C(0x260, 0x1C0, 4, 0, 0);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) == 0) {
        M2C_FIELD(arg0, s32 *, 0x48) = heapAllocAlignedTail(temp_r31, 0x40);
    }
    DCInvalidateRange(M2C_FIELD(arg0, s32 *, 0x48), temp_r31);
#if TARGET_PC
    fn_80305A40(arg0 + 0x4C, fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x48)), 0x260, 0x1C0, 4, 0, 0, 0);
#else
    fn_80305A40(arg0 + 0x4C, M2C_FIELD(arg0, s32 *, 0x48), 0x260, 0x1C0, 4, 0, 0, 0);
#endif
#if TARGET_PC   /* GXInitTexObjLOD(obj, min, mag, min_lod, max_lod, bias, clamp, edge, aniso): floats were r6-r8 ints */
    fn_80305C94(arg0 + 0x4C, 0, 0, lbl_804CD5A0, lbl_804CD5A0, lbl_804CD5A0, 0, 0, 0);
#else
    fn_80305C94(arg0 + 0x4C, 0, 0, 0, 0, 0, lbl_804CD5A0, lbl_804CD5A0, lbl_804CD5A0);
#endif
#if TARGET_PC
    M2C_FIELD(procCreate(lbl_803829A0, 6), u32 *, 0x54) = fe10_c32((const void*)(arg0));
#else
    M2C_FIELD(procCreate(lbl_803829A0, 6), s8 **, 0x54) = arg0;
#endif
    fa = lbl_804CD5D8;
    fb = lbl_804CD5FC;
    M2C_FIELD(arg0, f32 *, 0x38) = fa;
    M2C_FIELD(arg0, f32 *, 0x3C) = fb;
    M2C_FIELD(arg0, s16 *, 0x34) = 0;
    M2C_FIELD(arg0, s8 *, 0x30) = 0;
}

