#include "game/names.h"
// Set one bit in the current unit's 64-bit flags.
extern "C" {
struct UnitFlags {
    unsigned char pad[0x108];
#if TARGET_PC   /* unit flags: native words in Wii order (fe10/endian.h) */
    fe10_wii_u64 flags;
#else
    unsigned long long flags;
#endif
};
#if TARGET_PC
struct UnitContext {
    FE10_P32(UnitFlags) unit;
    unsigned char pad[0x12C];
};
#else
struct UnitContext {
    UnitFlags* unit;
    unsigned char pad[0x12C];
};
#endif
extern UnitContext lbl_803CA870;

void activeUnitFlagUsedItemSet(void) {
    lbl_803CA870.unit->flags |= 0x100000000ULL;
}
}
