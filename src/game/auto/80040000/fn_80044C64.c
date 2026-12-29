#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void noticePopupAdd(char *, unsigned char, int, unsigned int);
FE10_PROTO void * mapCellTerrainRecord(void *, char, char);
FE10_PROTO char * personDisplayName(void *);
FE10_PROTO char * terrainRecordNameText(void *);
#else
M2C_UNK noticePopupAdd();
s32 mapCellTerrainRecord();
M2C_UNK personDisplayName();
M2C_UNK terrainRecordNameText(s32);
#endif
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803EC898[0x15867];

void cellInfoNoticePopupAdd(void) {
    s32 temp_r3;

#if TARGET_PC
    if ((s8 *) ((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))) != NULL)
#else
    if ((s8 *) M2C_FIELD(lbl_803CA870, s8 **, 4) != NULL)
#endif
    {
#if TARGET_PC
        noticePopupAdd(personDisplayName(fe10_i2p(M2C_FIELD(((s8 *)fe10_p32(M2C_FIELD(lbl_803CA870, u32 *, 4))), s32 *, 0xEC))), 0, 0x28, 0);
#else
        noticePopupAdd(personDisplayName(M2C_FIELD(M2C_FIELD(lbl_803CA870, s8 **, 4), s32 *, 0xEC)), 0, 0x28, 0);
#endif
        return;
    }
    temp_r3 = mapCellTerrainRecord(lbl_803EC898, (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x13), (s8) M2C_FIELD(lbl_803CA870, u8 *, 0x14));
    if (temp_r3 != 0) {
#if TARGET_PC
        noticePopupAdd(terrainRecordNameText(fe10_i2p(temp_r3)), 0, 0x28, 0);
#else
        noticePopupAdd(terrainRecordNameText(temp_r3), 0, 0x28, 0);
#endif
    }
}
