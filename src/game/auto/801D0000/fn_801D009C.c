#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO char * messageTextResolve(u8*);
FE10_PROTO char * skillGetName(void *);
FE10_PROTO void * battleEventSkillRecordForCode(void *, s32);
#else
s32 messageTextResolve(u8*);
s32 skillGetName(s32);
s32 battleEventSkillRecordForCode(s32, s32);
#endif
extern u8 lbl_8036EA40[0x20];

s32
#if TARGET_PC
*
#endif
battleEventNameHandleForId(
#if TARGET_PC
void *arg0, s32 arg1
#else
s32 arg0, s32 arg1
#endif
) {
#if TARGET_PC
    void *temp_r3;
#else
    s32 temp_r3;
#endif

    switch (arg1) {                                 /* irregular */
    case 0x6F:
        return messageTextResolve(lbl_8036EA40);
    case 0x6D:
        return messageTextResolve(lbl_8036EA40 + 8);
    case 0x7E:
        return messageTextResolve(lbl_8036EA40 + 0x18);
    default:
        temp_r3 = battleEventSkillRecordForCode(arg0, arg1);
        if (temp_r3 != 0) {
            return skillGetName(temp_r3);
        }
        return 0;
    }
}

