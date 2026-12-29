#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void saveReadActionRecord(void *, void *);
FE10_PROTO void saveReadGameData(void *, void *);
FE10_PROTO void mapObjTableLoad(void *, void *);
FE10_PROTO void streamReadBytes(char *, int, void *);
FE10_PROTO int streamMatchTag(void *, char *);
FE10_PROTO void itemListRead(void *, void *);
FE10_PROTO void convoyRead(void *);
FE10_PROTO void bondRecordsRead(void *);
FE10_PROTO void supportEntriesRead(void *);
FE10_PROTO void unitsLoadAll(void *);
FE10_PROTO void mapViewSettingsLoad(void *);
FE10_PROTO void saveReadTimestampWord(void *);
FE10_PROTO void saveSlotHeaderRead(void *, void *);
#else
M2C_UNK saveReadActionRecord();
M2C_UNK saveReadGameData();
M2C_UNK mapObjTableLoad();
M2C_UNK streamReadBytes();
M2C_UNK streamMatchTag();
M2C_UNK itemListRead();
M2C_UNK convoyRead();
M2C_UNK bondRecordsRead();
M2C_UNK supportEntriesRead();
M2C_UNK unitsLoadAll();
M2C_UNK mapViewSettingsLoad();
M2C_UNK saveReadTimestampWord();
M2C_UNK saveSlotHeaderRead();
#endif
extern u8 lbl_80372B4C[0x134];
extern u8 lbl_803CA870[0x130];
extern u8 lbl_803CAB38[0x988];
extern u8 lbl_803CB770[0x10];
extern u8 lbl_803E9000[0x288];
extern u8 lbl_803E9288[0x18];
extern u8 lbl_80429400[0x1070];

s32 gameSnapshotRead(
#if TARGET_PC
void *arg0
#else
s32 arg0
#endif
) {
    saveSlotHeaderRead(lbl_80429400, arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xC4);
    saveReadGameData(lbl_803CAB38, arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xC9);
    mapViewSettingsLoad(arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xCE);
    unitsLoadAll(arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xD3);
    convoyRead(arg0);
    itemListRead(lbl_803E9000, arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xD8);
#if TARGET_PC   /* big-endian in the save (fe10/saveio.h) */
    fe10_load_raw(arg0, 0xC, lbl_803E9288, "2");
#else
    streamReadBytes(arg0, 0xC, lbl_803E9288);
#endif
    streamMatchTag(arg0, lbl_80372B4C + 0xDD);
    mapObjTableLoad(lbl_803CB770, arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xE2);
    supportEntriesRead(arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xE7);
    bondRecordsRead(arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xF2);
    saveReadActionRecord(lbl_803CA870, arg0);
    streamMatchTag(arg0, lbl_80372B4C + 0xEC);
    saveReadTimestampWord(arg0);
    return 1;
}
