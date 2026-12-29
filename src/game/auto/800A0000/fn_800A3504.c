#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
void* gameDataSettingsPtr(void*);
void optionsApplyAll(void*);
extern u8 lbl_803CAB38[0x988];
void scriptConfigTutSetsfxvol(int arg0) {
    u8 v = (u8)arg0;
    ((u8*)gameDataSettingsPtr(lbl_803CAB38))[0xE] = v;
    optionsApplyAll(gameDataSettingsPtr(lbl_803CAB38));
}
