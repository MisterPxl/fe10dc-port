#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
#if TARGET_PC
FE10_PROTO int * basesRectFileNameByLanguage(void);
FE10_PROTO void filePreloadByName(char *, int);
#else
int basesRectFileNameByLanguage();
void filePreloadByName(int, int);
#endif
void baseCardSheetsPreload();
void reinforceProcStep(void) {
    filePreloadByName(basesRectFileNameByLanguage(), 0x80);
    baseCardSheetsPreload();
}
