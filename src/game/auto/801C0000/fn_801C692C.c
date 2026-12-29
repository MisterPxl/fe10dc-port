#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void battleInitFromTableSingle(void *, void *, char);
FE10_PROTO void faceReleaseAlt(void *);
FE10_PROTO void * portraitCardCreate(char *, unsigned int);
FE10_PROTO int mapSquareInBounds(char *, char, char);
FE10_PROTO char * unitGetFaceId(void *);
FE10_PROTO void unitInfoSkillListCollect(void *);
#else
M2C_UNK battleInitFromTableSingle();
M2C_UNK faceReleaseAlt();
s32 portraitCardCreate();
s32 mapSquareInBounds();
M2C_UNK unitGetFaceId();
M2C_UNK unitInfoSkillListCollect();
#endif
extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803EC898[0x15867];
extern s8 *lbl_804CB814;

void unitInfoWindowStepUnit(s8 *arg0) {
    s32 temp_r0;
    s32 temp_r0_14;
    s32 temp_r0_2;
    s32 temp_r0_5;
    u8 temp_r0_11;
    u8 temp_r0_7;
    s8 **temp_r4;
    s8 **temp_r4_2;
    s8 *temp_r0_10;
    s8 *temp_r0_12;
    s8 *temp_r0_13;
    s8 *temp_r0_15;
    s8 *temp_r0_16;
    s8 *temp_r0_3;
    s8 *temp_r0_4;
    s8 *temp_r0_6;
    s8 *temp_r0_8;
    s8 *temp_r0_9;
    s8 *temp_r31;
    s8 *temp_r3;
    s8 *temp_r3_2;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r5;

#if TARGET_PC
    temp_r31 = ((s8 *)fe10_p32(M2C_FIELD(arg0, u32 *, 0x30)));
#else
    temp_r31 = M2C_FIELD(arg0, s8 **, 0x30);
#endif
    temp_r0 = M2C_FIELD(temp_r31, s32 *, 4);
    switch (temp_r0) {                              /* switch 1; irregular */
        do {
        case 0:                                     /* switch 1 */
loop_7:
            temp_r0_2 = M2C_FIELD(temp_r31, s32 *, 0x10);
            if (temp_r0_2 == 1) {
#if TARGET_PC
                temp_r3 = ((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44)));
#else
                temp_r3 = M2C_FIELD(temp_r31, s8 **, 0x44);
#endif
#if TARGET_PC
                temp_r0_3 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0xE8)));
#else
                temp_r0_3 = M2C_FIELD(temp_r3, s8 **, 0xE8);
#endif
                if (temp_r0_3 != NULL) {
#if TARGET_PC
                    M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_3));
#else
                    M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_3;
#endif
                } else {
#if TARGET_PC
                    M2C_FIELD(temp_r31, u32 *, 0x44) = *(u32 *)fe10_p32(M2C_FIELD(temp_r3, u32 *, 0xF4));   /* army head: 32-bit slot (lwz 0) */
#else
                    M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) *M2C_FIELD(temp_r3, s8 ***, 0xF4);
#endif
                }
            } else if (temp_r0_2 == -1) {
#if TARGET_PC
                temp_r3_2 = ((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44)));
#else
                temp_r3_2 = M2C_FIELD(temp_r31, s8 **, 0x44);
#endif
#if TARGET_PC
                temp_r0_4 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3_2, u32 *, 0xE4)));
#else
                temp_r0_4 = M2C_FIELD(temp_r3_2, s8 **, 0xE4);
#endif
                if (temp_r0_4 != NULL) {
#if TARGET_PC
                    M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_4));
#else
                    M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_4;
#endif
                } else {
#if TARGET_PC
                    M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(((s8 **)fe10_p32(M2C_FIELD(temp_r3_2, u32 *, 0xF4))), u32 *, 4)))));
#else
                    M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(M2C_FIELD(temp_r3_2, s8 ***, 0xF4), s8 **, 4);
#endif
                }
            } else {
#if TARGET_PC
                M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44))), u32 *, 0xF8)))));
#else
                M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(M2C_FIELD(temp_r31, s8 **, 0x44), s8 **, 0xF8);
#endif
            }
#if TARGET_PC
            temp_r5 = ((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44)));
#else
            temp_r5 = M2C_FIELD(temp_r31, s8 **, 0x44);
#endif
            if (M2C_FIELD(temp_r5, s32 *, 0x10C) & 0x100000D8) {
                goto loop_7;
            }
        } while (mapSquareInBounds(lbl_803EC898, (s8) M2C_FIELD(temp_r5, u8 *, 0x102), (s8) M2C_FIELD(temp_r5, u8 *, 0x103)) == 0);
        break;
    case 1:                                         /* switch 1 */
        temp_r0_5 = M2C_FIELD(temp_r31, s32 *, 0x10);
        if (temp_r0_5 == 1) {
#if TARGET_PC
            temp_r3_3 = ((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44)));
#else
            temp_r3_3 = M2C_FIELD(temp_r31, s8 **, 0x44);
#endif
#if TARGET_PC
            temp_r0_6 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3_3, u32 *, 0xE8)));
#else
            temp_r0_6 = M2C_FIELD(temp_r3_3, s8 **, 0xE8);
#endif
            if (temp_r0_6 != NULL) {
#if TARGET_PC
                M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_6));
#else
                M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_6;
#endif
            } else {
#if TARGET_PC
                temp_r4 = ((s8 **)fe10_p32(M2C_FIELD(temp_r3_3, u32 *, 0xF4)));
#else
                temp_r4 = M2C_FIELD(temp_r3_3, s8 ***, 0xF4);
#endif
                temp_r0_7 = M2C_FIELD(temp_r4, u8 *, 8);
                switch ((s32) temp_r0_7) {          /* switch 2; irregular */
                case 0:                             /* switch 2 */
#if TARGET_PC
                    temp_r0_8 = ((s8 *)fe10_p32(M2C_FIELD(lbl_804CB814, u32 *, 0x3C)));
#else
                    temp_r0_8 = M2C_FIELD(lbl_804CB814, s8 **, 0x3C);
#endif
                    if (temp_r0_8 != NULL) {
#if TARGET_PC
                        M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_8));
#else
                        M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_8;
#endif
                    } else {
#if TARGET_PC
                        M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(temp_r4, u32 *, 0)))));
#else
                        M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(temp_r4, s8 **, 0);
#endif
                    }
                    break;
                case 5:                             /* switch 2 */
#if TARGET_PC
                    temp_r0_9 = ((s8 *)fe10_p32(M2C_FIELD(lbl_804CB814, u32 *, 0)));
#else
                    temp_r0_9 = M2C_FIELD(lbl_804CB814, s8 **, 0);
#endif
                    if (temp_r0_9 != NULL) {
#if TARGET_PC
                        M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_9));
#else
                        M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_9;
#endif
                    } else {
#if TARGET_PC
                        M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(temp_r4, u32 *, 0)))));
#else
                        M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(temp_r4, s8 **, 0);
#endif
                    }
                    break;
                default:                            /* switch 2 */
#if TARGET_PC
                    M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(temp_r4, u32 *, 0)))));
#else
                    M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(temp_r4, s8 **, 0);
#endif
                    break;
                }
            }
        } else if (temp_r0_5 == -1) {
#if TARGET_PC
            temp_r3_4 = ((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44)));
#else
            temp_r3_4 = M2C_FIELD(temp_r31, s8 **, 0x44);
#endif
#if TARGET_PC
            temp_r0_10 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3_4, u32 *, 0xE4)));
#else
            temp_r0_10 = M2C_FIELD(temp_r3_4, s8 **, 0xE4);
#endif
            if (temp_r0_10 != NULL) {
#if TARGET_PC
                M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_10));
#else
                M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_10;
#endif
            } else {
#if TARGET_PC
                temp_r4_2 = ((s8 **)fe10_p32(M2C_FIELD(temp_r3_4, u32 *, 0xF4)));
#else
                temp_r4_2 = M2C_FIELD(temp_r3_4, s8 ***, 0xF4);
#endif
                temp_r0_11 = M2C_FIELD(temp_r4_2, u8 *, 8);
                switch ((s32) temp_r0_11) {         /* switch 3; irregular */
                case 0:                             /* switch 3 */
#if TARGET_PC
                    temp_r0_12 = ((s8 *)fe10_p32(M2C_FIELD(lbl_804CB814, u32 *, 0x40)));
#else
                    temp_r0_12 = M2C_FIELD(lbl_804CB814, s8 **, 0x40);
#endif
                    if (temp_r0_12 != NULL) {
#if TARGET_PC
                        M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_12));
#else
                        M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_12;
#endif
                    } else {
#if TARGET_PC
                        M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(temp_r4_2, u32 *, 4)))));
#else
                        M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(temp_r4_2, s8 **, 4);
#endif
                    }
                    break;
                case 5:                             /* switch 3 */
#if TARGET_PC
                    temp_r0_13 = ((s8 *)fe10_p32(M2C_FIELD(lbl_804CB814, u32 *, 4)));
#else
                    temp_r0_13 = M2C_FIELD(lbl_804CB814, s8 **, 4);
#endif
                    if (temp_r0_13 != NULL) {
#if TARGET_PC
                        M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_13));
#else
                        M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_13;
#endif
                    } else {
#if TARGET_PC
                        M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(temp_r4_2, u32 *, 4)))));
#else
                        M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(temp_r4_2, s8 **, 4);
#endif
                    }
                    break;
                default:                            /* switch 3 */
#if TARGET_PC
                    M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(temp_r4_2, u32 *, 4)))));
#else
                    M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(temp_r4_2, s8 **, 4);
#endif
                    break;
                }
            }
        } else {
#if TARGET_PC
            M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44))), u32 *, 0xF8)))));
#else
            M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(M2C_FIELD(temp_r31, s8 **, 0x44), s8 **, 0xF8);
#endif
        }
        break;
    case 2:                                         /* switch 1 */
        temp_r0_14 = M2C_FIELD(temp_r31, s32 *, 0x10);
        if (temp_r0_14 == 1) {
#if TARGET_PC
            temp_r3_5 = ((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44)));
#else
            temp_r3_5 = M2C_FIELD(temp_r31, s8 **, 0x44);
#endif
#if TARGET_PC
            temp_r0_15 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3_5, u32 *, 0xE8)));
#else
            temp_r0_15 = M2C_FIELD(temp_r3_5, s8 **, 0xE8);
#endif
            if (temp_r0_15 != NULL) {
#if TARGET_PC
                M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_15));
#else
                M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_15;
#endif
            } else {
#if TARGET_PC
                M2C_FIELD(temp_r31, u32 *, 0x44) = *(u32 *)fe10_p32(M2C_FIELD(temp_r3_5, u32 *, 0xF4));   /* army head: 32-bit slot (lwz 0) */
#else
                M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) *M2C_FIELD(temp_r3_5, s8 ***, 0xF4);
#endif
            }
        } else if (temp_r0_14 == -1) {
#if TARGET_PC
            temp_r3_6 = ((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44)));
#else
            temp_r3_6 = M2C_FIELD(temp_r31, s8 **, 0x44);
#endif
#if TARGET_PC
            temp_r0_16 = ((s8 *)fe10_p32(M2C_FIELD(temp_r3_6, u32 *, 0xE4)));
#else
            temp_r0_16 = M2C_FIELD(temp_r3_6, s8 **, 0xE4);
#endif
            if (temp_r0_16 != NULL) {
#if TARGET_PC
                M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)(temp_r0_16));
#else
                M2C_FIELD(temp_r31, s8 **, 0x44) = temp_r0_16;
#endif
            } else {
#if TARGET_PC
                M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(((s8 **)fe10_p32(M2C_FIELD(temp_r3_6, u32 *, 0xF4))), u32 *, 4)))));
#else
                M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(M2C_FIELD(temp_r3_6, s8 ***, 0xF4), s8 **, 4);
#endif
            }
        } else {
#if TARGET_PC
            M2C_FIELD(temp_r31, u32 *, 0x44) = fe10_c32((const void*)((s8 *) ((s8 *)fe10_p32(M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44))), u32 *, 0xF8)))));
#else
            M2C_FIELD(temp_r31, s8 **, 0x44) = (s8 *) M2C_FIELD(M2C_FIELD(temp_r31, s8 **, 0x44), s8 **, 0xF8);
#endif
        }
        break;
    }
    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x48) != 0) {
#if TARGET_PC
        faceReleaseAlt(fe10_p32((u32)M2C_FIELD(temp_r31, s32 *, 0x48)));
#else
        faceReleaseAlt(M2C_FIELD(temp_r31, s32 *, 0x48));
#endif
    }
#if TARGET_PC
    M2C_FIELD(temp_r31, s32 *, 0x48) = portraitCardCreate(unitGetFaceId(((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44)))), 0);
#else
    M2C_FIELD(temp_r31, s32 *, 0x48) = portraitCardCreate(unitGetFaceId(M2C_FIELD(temp_r31, s8 **, 0x44)), 0);
#endif
#if TARGET_PC
    battleInitFromTableSingle(lbl_803C8E80, ((s8 *)fe10_p32(M2C_FIELD(temp_r31, u32 *, 0x44))), -1);
#else
    battleInitFromTableSingle(lbl_803C8E80, M2C_FIELD(temp_r31, s8 **, 0x44), -1);
#endif
    unitInfoSkillListCollect(temp_r31);
    M2C_FIELD(temp_r31, s16 *, 8) = 7;
}

