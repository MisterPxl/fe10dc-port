#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * procCreate(void *, void *);
#else
M2C_UNK procCreate();
#endif
extern u8 lbl_80387810[0x50];

void procCpMainSeqVSSpawn(void) {
    procCreate(lbl_80387810, 9);
}
