#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO unsigned char * selectedItemSlotAddress(char *);
#else
u8* selectedItemSlotAddress(void*); /* prototyped: read as C++ in the build's merged TU, `T f()` would become variadic (cr6 set) */
#endif
extern u8 lbl_803CA870[0x130];

void actionSelectedItemSlotAddress(void) {
    selectedItemSlotAddress(lbl_803CA870);
}
