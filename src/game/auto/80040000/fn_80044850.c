#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#pragma use_lmw_stmw on
s32 fileTableFlagsOfName(void*);
s32 conversationRoomProcExists();
void fileEntryReleaseInternal(void*);
void displayCloseReleaseResources();
void fileEntryRelease(void*);
void soundBgmStopInSlot(int, f32);
void soundRequestsFlushOne();
extern u8 lbl_80361684[0xbc];
extern f32 lbl_804CCDF8;
void displayClose(void) {
    if ((u32)fileTableFlagsOfName(lbl_80361684 + 0x62) != 0x40000U) {
        fileEntryReleaseInternal(lbl_80361684 + 0x62);
    }
    displayCloseReleaseResources();
    fileEntryRelease(lbl_80361684 + 0x7B);
    if (conversationRoomProcExists() == 0) {
        soundBgmStopInSlot(3, lbl_804CCDF8);
    }
    soundRequestsFlushOne();
}
