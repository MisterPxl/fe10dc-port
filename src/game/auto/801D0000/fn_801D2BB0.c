#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO void * gameDataSettingsPtr(void *);
#else
s8 * gameDataSettingsPtr();
#endif
#if TARGET_PC
FE10_PROTO int * basesRectFileNameByLanguage(void);
#else
s32 basesRectFileNameByLanguage();
#endif
M2C_UNK baseCardSheetsPreload();
#if TARGET_PC
FE10_PROTO void filePreloadByName(char *, int);
#else
M2C_UNK filePreloadByName();
#endif
M2C_UNK strcpy();
extern u8 lbl_8038C088[0x14];
extern u8 lbl_8038C09C[0x14];
extern u8 lbl_8038C0B0[0x14];
extern u8 lbl_803CAB38[0x988];

void shopLoadItemTableAlt(void) {
    u8 sp8[0x44];
    u8 temp_r0;

    baseCardSheetsPreload();
    filePreloadByName(basesRectFileNameByLanguage(), 0x80);
    temp_r0 = M2C_FIELD(gameDataSettingsPtr(lbl_803CAB38), u8 *, 0x11);
    switch ((s32) temp_r0) {                        /* irregular */
    case 3:
    case 0:
        strcpy(sp8, lbl_8038C0B0);
        break;
    case 1:
        strcpy(sp8, lbl_8038C09C);
        break;
    case 2:
        strcpy(sp8, lbl_8038C088);
        break;
    }
    filePreloadByName(sp8, 0x80);
}

