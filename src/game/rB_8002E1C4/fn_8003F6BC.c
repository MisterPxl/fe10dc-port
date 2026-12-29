#include "game/names.h"
#include "game/rB_8002E1C4/statefn.h"

void** unitEquippedWeaponSlot(MapUnit* u);
void weaponRangeTilesVisit(MapUnit* u, void* t);
void weaponRangeUnitsVisit(MapUnit* u, void* t);
extern u8 lbl_803CA7C0[];

void actionEnterWeaponRangeVisit(void* a)
{
#if TARGET_PC   /* the item slot's data pointer is a 32-bit word */
    if (((u8*)&lbl_803CA870)[0xc] == 0x28)
        weaponRangeTilesVisit(lbl_803CA870.unit, fe10_p32(*(u32*)unitEquippedWeaponSlot(lbl_803CA870.unit)));
    else
        weaponRangeUnitsVisit(lbl_803CA870.unit, fe10_p32(*(u32*)unitEquippedWeaponSlot(lbl_803CA870.unit)));
#else
    if (((u8*)&lbl_803CA870)[0xc] == 0x28)
        weaponRangeTilesVisit(lbl_803CA870.unit, *unitEquippedWeaponSlot(lbl_803CA870.unit));
    else
        weaponRangeUnitsVisit(lbl_803CA870.unit, *unitEquippedWeaponSlot(lbl_803CA870.unit));
#endif
    cursorProcSpawn(lbl_803CA7C0, a);
}
