#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s8 * saveGameBlockAddress();
#if TARGET_PC
FE10_PROTO void fe8DataReaderInit(void **, unsigned char *);
FE10_PROTO unsigned char * fe8DataFindUnitByPid(void *, unsigned char *);
#else
M2C_UNK fe8DataReaderInit();
s8 * fe8DataFindUnitByPid();
#endif

s32 scriptFE8UnitCheckExistsByPID(s32 arg0) {
#if TARGET_PC
    void* sp8[2];   /* host: fe8DataReaderInit fills a {header, items} pair of host pointers (16 bytes, Wii 8) */
#else
    M2C_UNK sp8;
#endif
    s8 *temp_r3;
    s8 *temp_r3_2;

    temp_r3_2 = saveGameBlockAddress();
    if (!(M2C_FIELD(temp_r3_2, s32 *, 0x40) & 1)) {
        return 0;
    }
#if TARGET_PC
    fe8DataReaderInit(sp8, (unsigned char *)(temp_r3_2 + 0x70));
#else
    fe8DataReaderInit(&sp8, temp_r3_2 + 0x70);
#endif
#if TARGET_PC
    temp_r3 = fe8DataFindUnitByPid(sp8, fe10_i2p(arg0));
#else
    temp_r3 = fe8DataFindUnitByPid(&sp8, arg0);
#endif
    if (temp_r3 != NULL) {
        return *temp_r3;
    }
    return 0;
}

