#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * streamReadStringPtr(void *, int);
FE10_PROTO void nameRegistryPushPid(void *, void **);
FE10_PROTO void nameRegistryPushJid(void *, void **);
FE10_PROTO void nameRegistryPushIid(void *, void **);
FE10_PROTO void nameRegistryPushSid(void *, void **);
FE10_PROTO void nameRegistryPushAtkSeq(void *, void **);
FE10_PROTO void nameRegistryPushMoveSeq(void *, void **);
FE10_PROTO void nameRegistryPushHealSeq(void *, void **);
FE10_PROTO void nameRegistryPushMoveType(void *, void **);
FE10_PROTO int streamReadU32IntoOut(int, int *);
FE10_PROTO void u32VectorReserve(void *, unsigned int);
#else
s32 streamReadStringPtr();
M2C_UNK nameRegistryPushPid();
M2C_UNK nameRegistryPushJid();
M2C_UNK nameRegistryPushIid();
M2C_UNK nameRegistryPushSid();
M2C_UNK nameRegistryPushAtkSeq();
M2C_UNK nameRegistryPushMoveSeq();
M2C_UNK nameRegistryPushHealSeq();
M2C_UNK nameRegistryPushMoveType();
M2C_UNK streamReadU32IntoOut();
M2C_UNK u32VectorReserve();
#endif

#if TARGET_PC
/* host: the eight id lists of the save data (VecSet at arg0, MemStream arg1). The count read is
   streamReadU32IntoOut's body (a MemStream u32, which the Wii code reads through that helper); the
   strings are host pointers pushed by reference. */
FE10_PROTO u32 streamReadU32Be(void *);
s32 nameRegistryLoad(s8 *arg0, void *arg1) {
    typedef void (*Push)(void *, void **);
    static Push const push[8] = {(Push)nameRegistryPushPid, (Push)nameRegistryPushJid, (Push)nameRegistryPushIid, (Push)nameRegistryPushSid,
                                 (Push)nameRegistryPushAtkSeq, (Push)nameRegistryPushMoveSeq, (Push)nameRegistryPushHealSeq, (Push)nameRegistryPushMoveType};
    int k, i;
    for (k = 0; k < 8; k++) {
        u32 n = streamReadU32Be(arg1);
        u32VectorReserve(arg0 + 0xC * k, n);
        for (i = 0; i < (int)n; i++) {
            void *s = streamReadStringPtr(arg1, -1);
            push[k](arg0, &s);
        }
    }
    return 1;
}
#else
s32 nameRegistryLoad(s32 arg0, s32 arg1) {
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r29_3;
    s32 var_r29_4;
    s32 var_r29_5;
    s32 var_r29_6;
    s32 var_r29_7;
    s32 var_r29_8;

    streamReadU32IntoOut(arg1, &sp44);
    u32VectorReserve(arg0, sp44);
    var_r29 = 0;
    goto loop_2;
block_1:
    sp24 = streamReadStringPtr(arg1, -1);
    nameRegistryPushPid(arg0, &sp24);
    var_r29 += 1;
loop_2:
    if (var_r29 < sp44) {
        goto block_1;
    }
    streamReadU32IntoOut(arg1, &sp40);
    u32VectorReserve(arg0 + 0xC, sp40);
    var_r29_2 = 0;
    goto loop_5;
block_4:
    sp20 = streamReadStringPtr(arg1, -1);
    nameRegistryPushJid(arg0, &sp20);
    var_r29_2 += 1;
loop_5:
    if (var_r29_2 < sp40) {
        goto block_4;
    }
    streamReadU32IntoOut(arg1, &sp3C);
    u32VectorReserve(arg0 + 0x18, sp3C);
    var_r29_3 = 0;
    goto loop_8;
block_7:
    sp1C = streamReadStringPtr(arg1, -1);
    nameRegistryPushIid(arg0, &sp1C);
    var_r29_3 += 1;
loop_8:
    if (var_r29_3 < sp3C) {
        goto block_7;
    }
    streamReadU32IntoOut(arg1, &sp38);
    u32VectorReserve(arg0 + 0x24, sp38);
    var_r29_4 = 0;
    goto loop_11;
block_10:
    sp18 = streamReadStringPtr(arg1, -1);
    nameRegistryPushSid(arg0, &sp18);
    var_r29_4 += 1;
loop_11:
    if (var_r29_4 < sp38) {
        goto block_10;
    }
    streamReadU32IntoOut(arg1, &sp34);
    u32VectorReserve(arg0 + 0x30, sp34);
    var_r29_5 = 0;
    goto loop_14;
block_13:
    sp14 = streamReadStringPtr(arg1, -1);
    nameRegistryPushAtkSeq(arg0, &sp14);
    var_r29_5 += 1;
loop_14:
    if (var_r29_5 < sp34) {
        goto block_13;
    }
    streamReadU32IntoOut(arg1, &sp30);
    u32VectorReserve(arg0 + 0x3C, sp30);
    var_r29_6 = 0;
    goto loop_17;
block_16:
    sp10 = streamReadStringPtr(arg1, -1);
    nameRegistryPushMoveSeq(arg0, &sp10);
    var_r29_6 += 1;
loop_17:
    if (var_r29_6 < sp30) {
        goto block_16;
    }
    streamReadU32IntoOut(arg1, &sp2C);
    u32VectorReserve(arg0 + 0x48, sp2C);
    var_r29_7 = 0;
    goto loop_20;
block_19:
    spC = streamReadStringPtr(arg1, -1);
    nameRegistryPushHealSeq(arg0, &spC);
    var_r29_7 += 1;
loop_20:
    if (var_r29_7 < sp2C) {
        goto block_19;
    }
    streamReadU32IntoOut(arg1, &sp28);
    u32VectorReserve(arg0 + 0x54, sp28);
    var_r29_8 = 0;
    goto loop_23;
block_22:
    sp8 = streamReadStringPtr(arg1, -1);
    nameRegistryPushMoveType(arg0, &sp8);
    var_r29_8 += 1;
loop_23:
    if (var_r29_8 < sp28) {
        goto block_22;
    }
    return 1;
}
#endif
