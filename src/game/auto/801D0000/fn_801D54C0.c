#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void menuNodeOpenResetActionState(void);
void* procFindByScript(void*);
u8* uiTaskWindowFindById(void*, int, int);
extern u8 lbl_8038B160[0x508];
extern u8 lbl_8038BDBC[0x13];
void basesSubmenuOnOpen(void) {
    u8 *t;
    menuNodeOpenResetActionState();
    t = uiTaskWindowFindById(procFindByScript(lbl_8038B160), -0x1000, 0);
    if (t != NULL) {
#if TARGET_PC
        *(u32*)(t + 0x64) = fe10_c32((const void*)(lbl_8038BDBC));
#else
        *(void**)(t + 0x64) = lbl_8038BDBC;
#endif
    }
}
