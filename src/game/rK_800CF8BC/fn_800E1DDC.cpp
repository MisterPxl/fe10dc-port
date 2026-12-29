#include "game/names.h"
/* Startup initializer; original .ctors entry points here. */
extern "C" {
extern unsigned char lbl_803E8F78[0x20];
void mapCameraSaveFlagStaticInit() { lbl_803E8F78[0] = 0; }
}
