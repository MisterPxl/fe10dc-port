#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
/* Host: PID string in, person struct out (pointers, not s32) */
void* residentSymbolFind(const char*);

void* personRecordByName(const char* arg0) {
    return residentSymbolFind(arg0);
}
#else
M2C_UNK residentSymbolFind(s32);

s32 personRecordByName(s32 arg0) {
    return residentSymbolFind(arg0);
}
#endif
