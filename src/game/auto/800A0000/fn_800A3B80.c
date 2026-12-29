#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void * residentSymbolFind(char *);
FE10_PROTO void * procCreate(void *, void *);
FE10_PROTO void nodeTableDestroyByName(char *);
FE10_PROTO void scriptVmFrameInit(void *);
#else
s32 residentSymbolFind();
s8 * procCreate();
M2C_UNK nodeTableDestroyByName();
M2C_UNK scriptVmFrameInit();
#endif
#if TARGET_PC
FE10_PROTO char * fn_802910CC(char *, char *, unsigned int);
#else
M2C_UNK fn_802910CC();
#endif
extern u8 lbl_80364C1C[0x424];
extern u8 lbl_80381BF0[0x2c];
extern u8 lbl_803E5064[0x24];
extern u8 lbl_803E5088[0x28];

#if TARGET_PC
void tutorialEventRelaunch(s8 *arg0) /* host: the running Proc* (process-script callback) */
#else
void tutorialEventRelaunch(s32 arg0)
#endif
{
    s8 *temp_r3;

    scriptVmFrameInit(lbl_803E5064);
    scriptVmFrameInit(lbl_803E5088);
    nodeTableDestroyByName(lbl_80364C1C + 5);
    if (residentSymbolFind(arg0 + 0x30) != 0) {
        temp_r3 = procCreate(lbl_80381BF0, 2);
        fn_802910CC(temp_r3 + 0x30, arg0 + 0x30, 0x1F);
        M2C_FIELD(temp_r3, s8 *, 0x4F) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x50) = residentSymbolFind(temp_r3 + 0x30);
        M2C_FIELD(temp_r3, s8 *, 0x58) = 1;
#if TARGET_PC
        M2C_FIELD(temp_r3, u32 *, 0x54) = fe10_c32((const void*)(lbl_803E5064));
#else
        M2C_FIELD(temp_r3, M2C_UNK **, 0x54) = lbl_803E5064;
#endif
    }
}
