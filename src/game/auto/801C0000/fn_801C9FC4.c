#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void gActorReset(void *);
FE10_PROTO void gActorBuffersAllocate(void *);
FE10_PROTO void gActorBonesShiftStateSet(void *, int);
FE10_PROTO void gActorClipSwap(void *, void *);
FE10_PROTO void * gAnimSkeletonOpenDefault(void *);
FE10_PROTO void * gModelResourceOpen(void *);
#else
M2C_UNK gActorReset();
M2C_UNK gActorBuffersAllocate();
M2C_UNK gActorBonesShiftStateSet();
M2C_UNK gActorClipSwap();
s32 gAnimSkeletonOpenDefault(s32);
s32 gModelResourceOpen(s32);
#endif
#if TARGET_PC
FE10_PROTO int * sheetLoad(char *);
#else
s32 sheetLoad(s32);
#endif
#if TARGET_PC
FE10_PROTO unsigned char bufReadU8(unsigned char **);
FE10_PROTO unsigned short bufReadBE16(unsigned char **);
FE10_PROTO unsigned int bufReadBE32Unchecked(unsigned char **);
FE10_PROTO unsigned int bufReadBE32(unsigned char **);
FE10_PROTO float bufReadF32(unsigned char **);
FE10_PROTO int * stringConcatShared(char *, char *, char *);
#else
s8 bufReadU8();
M2C_UNK bufReadBE16();
s32 bufReadBE32Unchecked();
s8 * bufReadBE32();
f32 bufReadF32();
s32 stringConcatShared();
#endif
#if TARGET_PC
FE10_PROTO s32 fileTableIsLoaded(char *);
#else
s32 fileTableIsLoaded(s32);
#endif
extern u8 lbl_8036E9AC[0x3c];

s32
#if TARGET_PC
*
#endif
sceneryEntryLoadFromBuffer(
#if TARGET_PC
s8 *arg0, u8 *arg1, s8 *arg2
#else
s8 *arg0, s32 arg1, s32 arg2
#endif
) {
#if TARGET_PC
    u8 *sp8;
#else
    s32 sp8;
#endif
    s8 *temp_r30;
    s8 *temp_r3;

    sp8 = arg1;
    M2C_FIELD(arg0, f32 *, 0xA0) = bufReadF32(&sp8);
    M2C_FIELD(arg0, f32 *, 0xA4) = bufReadF32(&sp8);
    M2C_FIELD(arg0, f32 *, 0xA8) = bufReadF32(&sp8);
    M2C_FIELD(arg0, f32 *, 0xAC) = bufReadF32(&sp8);
    M2C_FIELD(arg0, f32 *, 0xB0) = bufReadF32(&sp8);
    M2C_FIELD(arg0, f32 *, 0xB4) = bufReadF32(&sp8);
    M2C_FIELD(arg0, s32 *, 0xB8) = bufReadBE32Unchecked(&sp8);
#if TARGET_PC
    temp_r3 = (s8 *)fe10_p32(bufReadBE32(&sp8));   /* BE relocated Wii address */
#else
    temp_r3 = bufReadBE32(&sp8);
#endif
#if TARGET_PC
    M2C_FIELD(arg0, u32 *, 0) = fe10_c32((const void*)(temp_r3));
#else
    M2C_FIELD(arg0, s8 **, 0) = temp_r3;
#endif
    M2C_FIELD(arg0, s8 *, 0xBC) = bufReadU8(&sp8);
    M2C_FIELD(arg0, s8 *, 0xBD) = bufReadU8(&sp8);
    bufReadBE16(&sp8);
    temp_r30 = arg0 + 4;
    gActorReset(temp_r30);
    M2C_FIELD(temp_r30, s32 *, 0x40) = gAnimSkeletonOpenDefault(stringConcatShared(arg2, temp_r3, lbl_8036E9AC));
    M2C_FIELD(temp_r30, s32 *, 0x48) = gModelResourceOpen(stringConcatShared(arg2, temp_r3, lbl_8036E9AC + 3));
    if (fileTableIsLoaded(stringConcatShared(arg2, lbl_8036E9AC + 7, lbl_8036E9AC + 0xF)) != 0) {
        M2C_FIELD(temp_r30, s32 *, 0x4C) = sheetLoad(stringConcatShared(arg2, lbl_8036E9AC + 7, lbl_8036E9AC + 0xF));
    }
    if (M2C_FIELD(arg0, s32 *, 0xB8) & 0x200) {
        gActorClipSwap(temp_r30, stringConcatShared(arg2, temp_r3, lbl_8036E9AC + 0x14));
    }
    gActorBuffersAllocate(temp_r30);
    gActorBonesShiftStateSet(temp_r30, 1);
    return sp8;
}
