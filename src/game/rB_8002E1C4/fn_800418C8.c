#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

#if TARGET_PC   /* Wii layout (CmdState lbl_803CA870) */
typedef struct RangeState { FE10_P32(void) unit; u32 x4; u8 pad8[0x13 - 8]; u8 x13; u8 x14; u8 pad15[0x130 - 0x15]; } RangeState;
#else
typedef struct RangeState { void* unit; u32 x4; u8 pad8[0x13 - 8]; u8 x13; u8 x14; u8 pad15[0x130 - 0x15]; } RangeState;
#endif
extern RangeState lbl_803CA870;
extern char lbl_80379EF8[0x10];

char* previewStealTargetsSlot30ConfirmSoundName(void)
{
    return lbl_80379EF8;
}
