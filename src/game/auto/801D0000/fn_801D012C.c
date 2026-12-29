#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO char * messageTextResolve(u8*);
FE10_PROTO char * skillGetName(void *);
FE10_PROTO void * battleEventSkillRecordForCode(void *, int);
#else
s32 messageTextResolve(u8*);
s32 skillGetName(s32);
s32 battleEventSkillRecordForCode();
#endif
extern u8 lbl_8036EA40[0x20];
#if TARGET_PC
extern char lbl_80368F70[];
#endif

s32 battleEventCodeHasName(
#if TARGET_PC
void *arg0, s32 arg1
#else
s32 arg0, s32 arg1
#endif
) {
#if TARGET_PC
    void *var_r3;
#else
    s32 var_r3;
#endif

    switch (arg1) {                                 /* irregular */
    case 0x6F:
        var_r3 = messageTextResolve(lbl_8036EA40);
        break;
    case 0x6D:
        var_r3 = messageTextResolve(lbl_8036EA40 + 8);
        break;
    case 0x7E:
        var_r3 = messageTextResolve(lbl_8036EA40 + 0x18);
        break;
    default:
        var_r3 = battleEventSkillRecordForCode(arg0, arg1);
        if (var_r3 != 0) {
#if TARGET_PC
            /* skill record: big-endian file data; skillGetName reads native item records */
            u32 m = fe10_ld32((u8 *)var_r3 + 4);
            var_r3 = m != 0 ? messageTextResolve((u8 *)fe10_p32(m)) : 0;
            if (var_r3 == 0) var_r3 = lbl_80368F70;
#else
            var_r3 = skillGetName(var_r3);
#endif
        } else {
            var_r3 = 0;
        }
        break;
    }
    if (var_r3 != 0) {
        if (arg1 == 0x6F) {
            return 1;
        }
        if (battleEventSkillRecordForCode(arg0, arg1) != 0) {
            return 1;
        }
        goto block_17;
    }
block_17:
    return 0;
}
