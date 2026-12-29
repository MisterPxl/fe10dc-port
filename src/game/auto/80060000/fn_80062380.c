#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
M2C_UNK procBMapVisualizeSpawn();
u8 chapterAffinityIndex(s8 *);
#if TARGET_PC
FE10_PROTO void * chapterDataFind(int);
FE10_PROTO void mapGridInitFromScenery(void *);
FE10_PROTO void mapUnitsAndFogRefresh(void *);
#else
s8 * chapterDataFind();
M2C_UNK mapGridInitFromScenery();
M2C_UNK mapUnitsAndFogRefresh();
#endif
M2C_UNK zmapLoadResources();
#if TARGET_PC
FE10_PROTO void * sceneryCreate(unsigned char);
FE10_PROTO void * sceneryRootGet(void);
#else
s8 * sceneryCreate();
s32 sceneryRootGet();
#endif
M2C_UNK strcpy();
extern u8 lbl_803EC898[0x15867];

void mapLoadChapterData(
#if TARGET_PC
s8 *arg0, s8 *arg1
#else
s8 *arg0, s32 arg1
#endif
) {
#if TARGET_PC
    s8 *var_r30;
#else
    s32 var_r30;
#endif
    u8 temp_r3;
    s8 *temp_r31;

    var_r30 = arg1;
    if (sceneryRootGet() == 0) {
        if (var_r30 == 0) {
#if TARGET_PC   /* name pointer of the record */
            var_r30 = (s8 *)fe10_p32(fe10_ld32((u8 *)chapterDataFind(M2C_FIELD(arg0, u8 *, 0x10)) + 8));   /* big-endian file record */
#else
            var_r30 = M2C_FIELD(chapterDataFind(M2C_FIELD(arg0, u8 *, 0x10)), s32 *, 8);
#endif
        }
        if (var_r30 == 0) {
            M2C_FIELD(arg0, s8 *, 0x914) = 0;
        } else {
            strcpy(arg0 + 0x914, var_r30);
        }
        temp_r31 = sceneryCreate(0);
        zmapLoadResources(temp_r31, var_r30, 0);
        temp_r3 = M2C_FIELD(temp_r31, u8 *, 0x4E);
        if ((s8) temp_r3 != -1) {
            M2C_FIELD(arg0, u8 *, 0x92) = temp_r3;
        } else {
            M2C_FIELD(arg0, u8 *, 0x92) = chapterAffinityIndex(chapterDataFind(M2C_FIELD(arg0, u8 *, 0x10)));
        }
        mapGridInitFromScenery(lbl_803EC898);
        mapUnitsAndFogRefresh(lbl_803EC898);
        procBMapVisualizeSpawn();
    }
}

