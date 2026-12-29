#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procFindByScript(void *);
#else
s32 procFindByScript();
#endif
#if TARGET_PC
FE10_PROTO void * eventParentFind(void);
#else
M2C_UNK eventParentFind();
#endif
extern u8 lbl_80381B80[0x54];

void
#if TARGET_PC
*
#endif
eventParentGet(void) {
#if TARGET_PC
    void *p = procFindByScript(lbl_80381B80);
    if (p == 0) {
        p = eventParentFind();
    }
    return p;
#else
    if (procFindByScript(lbl_80381B80) == 0) {
        eventParentFind();
    }
#endif
}
