#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void unitModelSetAlpha(void *, int);
FE10_PROTO void * unitAnimRecordStart(void *, int, int, unsigned short, void *);
#else
M2C_UNK unitModelSetAlpha();
M2C_UNK unitAnimRecordStart();
#endif

void procMuDropEnd(s8 *arg0) {
#if TARGET_PC
    unitAnimRecordStart(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x34)), -1, 0x10, 0, 0);
#else
    unitAnimRecordStart(M2C_FIELD(arg0, s32 *, 0x34), -1, 0x10, 0, 0);
#endif
#if TARGET_PC
    unitModelSetAlpha(fe10_p32((u32)M2C_FIELD(arg0, s32 *, 0x34)), 0xFF);
#else
    unitModelSetAlpha(M2C_FIELD(arg0, s32 *, 0x34), 0xFF);
#endif
}
