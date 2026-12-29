#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void copyWords(unsigned int *, unsigned int *, unsigned int);
FE10_PROTO void copyDoubleWords(unsigned int *, unsigned int *, unsigned int);
#else
M2C_UNK copyWords();
M2C_UNK copyDoubleWords();
#endif

#if TARGET_PC
/* host: arg1/arg3 are 32-bit window addresses (the callers pass ptr32) */
#define P32(x) ((unsigned int *)fe10_p32((u32)(x)))
void gAnimBoneRestChannelsCopy(s8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 & 8) {
        copyWords(P32(arg3), P32(arg1 + 0x40), 0xC);
        if (arg2 & 0x100) {
            copyWords(P32(arg3 + 0x3C), P32(arg1 + 0x7C), 0xC);
            if (arg2 & 0x400) {
                copyWords(P32(arg3 + 0x54), P32(arg1 + 0x94), 0xC);
            }
        }
    }
    if (arg2 & 0x20) {
        copyWords(P32(arg3 + 0x18), P32(arg1 + 0x58), 0xC);
    }
    if (arg2 & 0x10) {
        copyWords(P32(arg3 + 0xC), P32(arg1 + 0x4C), 0xC);
        if (arg2 & 0x40) {
            copyWords(P32(arg3 + 0x24), P32(arg1 + 0x64), 0xC);
        }
        if (arg2 & 0x800) {
            copyWords(P32(arg3 + 0x60), P32(arg1 + 0xA0), 0xC);
        }
        if (arg2 & 0x80) {
            copyWords(P32(arg3 + 0x30), P32(arg1 + 0x70), 0xC);
            if (arg2 & 0x200) {
                copyWords(P32(arg3 + 0x48), P32(arg1 + 0x88), 0xC);
            }
        }
        if ((arg0 != NULL) && (M2C_FIELD(arg0, s32 *, 0xC) & 2)) {
            copyDoubleWords(P32(arg3 + 0x6C), P32(arg1 + 0xAC), 0x10);
        }
    }
}
#else
void gAnimBoneRestChannelsCopy(s8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 & 8) {
        copyWords(arg3, arg1 + 0x40, 0xC);
        if (arg2 & 0x100) {
            copyWords(arg3 + 0x3C, arg1 + 0x7C, 0xC);
            if (arg2 & 0x400) {
                copyWords(arg3 + 0x54, arg1 + 0x94, 0xC);
            }
        }
    }
    if (arg2 & 0x20) {
        copyWords(arg3 + 0x18, arg1 + 0x58, 0xC);
    }
    if (arg2 & 0x10) {
        copyWords(arg3 + 0xC, arg1 + 0x4C, 0xC);
        if (arg2 & 0x40) {
            copyWords(arg3 + 0x24, arg1 + 0x64, 0xC);
        }
        if (arg2 & 0x800) {
            copyWords(arg3 + 0x60, arg1 + 0xA0, 0xC);
        }
        if (arg2 & 0x80) {
            copyWords(arg3 + 0x30, arg1 + 0x70, 0xC);
            if (arg2 & 0x200) {
                copyWords(arg3 + 0x48, arg1 + 0x88, 0xC);
            }
        }
        if ((arg0 != NULL) && (M2C_FIELD(arg0, s32 *, 0xC) & 2)) {
            copyDoubleWords(arg3 + 0x6C, arg1 + 0xAC, 0x10);
        }
    }
}
#endif
