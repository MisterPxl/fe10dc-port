#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * personRecordByName(char *);
FE10_PROTO void * personFaceImageName(void *);
FE10_PROTO int skillTableHasName(void *, void *);
#else
u32 personRecordByName();
s8 * personFaceImageName();
s32 skillTableHasName();
#endif
extern u8 lbl_80369088[0xe8];
#if TARGET_PC
FE10_PROTO extern void *lbl_804CA4E0;
FE10_PROTO extern void *lbl_804CA4E4;
FE10_PROTO extern void *lbl_804CA5A8;
#else
extern s32 lbl_804CA4E0;
extern s32 lbl_804CA4E4;
extern s32 lbl_804CA5A8;
#endif

#if TARGET_PC   /* unit +0xEC is the person's 32-bit window address: compare against the window address of
   the record (the host pointer never matched: promoted Ike/Micaiah/Sothe/Lucia/Meg kept the default face) */
#define PID_W(s) fe10_c32(personRecordByName(s))
#else
#define PID_W(s) personRecordByName(s)
#endif
s8 *unitPortraitNameByPerson(s8 *arg0) {
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r30_3;
    u32 temp_r30_4;
    u32 temp_r30_5;
    s8 *var_r29;

    var_r29 = NULL;
    temp_r30 = M2C_FIELD(arg0, u32 *, 0xEC);
    if (temp_r30 == PID_W(lbl_80369088 + 0xA)) {
        if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E4) != 0) {
            var_r29 = lbl_80369088 + 0x80;
        } else if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E0) != 0) {
#if TARGET_PC
            var_r29 = personFaceImageName(fe10_p32((u32)M2C_FIELD(arg0, u32 *, 0xEC)));
#else
            var_r29 = personFaceImageName(M2C_FIELD(arg0, u32 *, 0xEC));
#endif
        }
    } else {
        temp_r30_2 = M2C_FIELD(arg0, u32 *, 0xEC);
        if (temp_r30_2 == PID_W(lbl_80369088 + 0x1B)) {
            if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E4) != 0) {
                var_r29 = lbl_80369088 + 0x8B;
            } else if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E0) != 0) {
                var_r29 = lbl_80369088 + 0x9A;
            } else {
#if TARGET_PC
                var_r29 = personFaceImageName(fe10_p32((u32)M2C_FIELD(arg0, u32 *, 0xEC)));
#else
                var_r29 = personFaceImageName(M2C_FIELD(arg0, u32 *, 0xEC));
#endif
            }
        } else {
            temp_r30_3 = M2C_FIELD(arg0, u32 *, 0xEC);
            if (temp_r30_3 == PID_W(lbl_80369088 + 0x41)) {
                if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E4) != 0) {
                    var_r29 = lbl_80369088 + 0xA9;
                } else if (skillTableHasName(arg0 + 0x12C, lbl_804CA4E0) != 0) {
#if TARGET_PC
                    var_r29 = personFaceImageName(fe10_p32((u32)M2C_FIELD(arg0, u32 *, 0xEC)));
#else
                    var_r29 = personFaceImageName(M2C_FIELD(arg0, u32 *, 0xEC));
#endif
                }
            } else {
                temp_r30_4 = M2C_FIELD(arg0, u32 *, 0xEC);
                if (temp_r30_4 == PID_W(lbl_80369088 + 0x56)) {
                    if (skillTableHasName(arg0 + 0x12C, lbl_804CA5A8) != 0) {
                        var_r29 = lbl_80369088 + 0xB6;
                    } else {
#if TARGET_PC
                        var_r29 = personFaceImageName(fe10_p32((u32)M2C_FIELD(arg0, u32 *, 0xEC)));
#else
                        var_r29 = personFaceImageName(M2C_FIELD(arg0, u32 *, 0xEC));
#endif
                    }
                } else {
                    temp_r30_5 = M2C_FIELD(arg0, u32 *, 0xEC);
                    if (temp_r30_5 == PID_W(lbl_80369088 + 0x6F)) {
                        if (skillTableHasName(arg0 + 0x12C, lbl_804CA5A8) != 0) {
                            var_r29 = lbl_80369088 + 0xC5;
                        } else {
#if TARGET_PC
                            var_r29 = personFaceImageName(fe10_p32((u32)M2C_FIELD(arg0, u32 *, 0xEC)));
#else
                            var_r29 = personFaceImageName(M2C_FIELD(arg0, u32 *, 0xEC));
#endif
                        }
                    } else {
#if TARGET_PC
                        var_r29 = personFaceImageName(fe10_p32((u32)M2C_FIELD(arg0, u32 *, 0xEC)));
#else
                        var_r29 = personFaceImageName(M2C_FIELD(arg0, u32 *, 0xEC));
#endif
                    }
                }
            }
        }
    }
    return var_r29;
}
