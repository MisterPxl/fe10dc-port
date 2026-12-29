#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
/* Host: SID string in, skill record out; the m2c draft dropped the tail-call result */
void* residentSymbolFind(const char*);

void* skillRecordByName(const char* arg0) {
    return residentSymbolFind(arg0);
}
#else
M2C_UNK residentSymbolFind(s32);

void skillRecordByName(s32 arg0) {
    residentSymbolFind(arg0);
}
#endif
