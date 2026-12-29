#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void getSkillNotice(void *, void *, void *);
#else
M2C_UNK getSkillNotice();
#endif
#if TARGET_PC
FE10_PROTO extern void *lbl_804CB3E0;
FE10_PROTO extern void *lbl_804CB3E8;
#else
extern s32 lbl_804CB3E0;
extern u8 lbl_804CB3E8[0x8];
#endif

#if TARGET_PC
void getSkillNoticeOpen(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void getSkillNoticeOpen(s32 arg0)
#endif
{
#if TARGET_PC
    getSkillNotice(&lbl_804CB3E8, arg0, lbl_804CB3E0); /* the item reference itself, not the item */
#else
    getSkillNotice(lbl_804CB3E8, arg0, lbl_804CB3E0);
#endif
}
