#include "game/names.h"
#include "game/rC2_8005259C/more.h"
#pragma use_lmw_stmw on
extern "C" {
void* unitEquippedWeaponSlot(void* u);
int unitStatusAnyActive(void* p);
void unitStatusSetSlotByIndex(void* p, int a, int b);
void unitStatusClearKeepItemTimers(void* p);
}
extern u8 lbl_8037DF4C[];
#if TARGET_PC
typedef struct SkB { u16 pad1 : 4; u16 b4 : 3; u16 b7 : 3; u16 pad0 : 6; } SkB;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct SkB { u16 pad0 : 6; u16 b7 : 3; u16 b4 : 3; u16 pad1 : 4; } SkB;
#endif
#if TARGET_PC
typedef struct U6 { u8 pad[0xec]; FE10_P32(void) ec; u8 padf0[4]; FE10_P32(UnitSub) f4; u8 padf8[4]; u8 fc; u8 padfd[5]; s8 x; s8 y; u8 pad104[8]; u32 flags; SkB sk; } U6;
#else
typedef struct U6 { u8 pad[0xec]; void* ec; u8 padf0[4]; UnitSub* f4; u8 padf8[4]; u8 fc; u8 padfd[5]; s8 x; s8 y; u8 pad104[8]; u32 flags; SkB sk; } U6;
#endif
extern "C" void equipStaffStatusCureApply(void) {
    U6* u = (U6*)armyUnitRecordFromIndex(recordListCurrent(&lbl_803E7320));
    if (unitEquippedWeaponSlot(u) && (itemSlotAttrsPtr((ItemSlot*)unitEquippedWeaponSlot(u))->flags4 & 0x10)) {
    } else { return; }
    {
            ItemSlot* it = (ItemSlot*)unitEquippedWeaponSlot(u);
            SkB* s = &u->sk;
            if (itemSlotAttrsPtr(it)->flags0 & 0x80000) {
                unitStatusClearKeepItemTimers(s);
            } else {
                if (itemSlotAttrsPtr(it)->flags0 & 0x100000) unitStatusSetSlotByIndex(s, 3, 0);
                if (itemSlotAttrsPtr(it)->flags0 & 0x200000) unitStatusSetSlotByIndex(s, 2, 0);
            }
    }
}
extern "C" int equipStaffCureTargetsCollect(void* parent) {
    u8 buf[24];
        U6* u;
    SkB* s;
    ItemSlot* it;
    int i;

    pairListInit(&lbl_803E7320);
    armyRelationTableBuild(buf, 0);
    for (i = 1; i <= 0xfe; i++) {
        u = (U6*)GetU(i);
        if (u->ec == 0) continue;
        if (!buf[u->f4->b8]) continue;
        if (!unitEquippedWeaponSlot(u)) continue;
        if (!(itemSlotAttrsPtr((ItemSlot*)unitEquippedWeaponSlot(u))->flags4 & 0x10)) continue;
        {
            it = (ItemSlot*)unitEquippedWeaponSlot(u);
            s = &u->sk;
            if (!unitStatusAnyActive(s)) continue;
            if ((itemSlotAttrsPtr(it)->flags0 & 0x80000) || ((itemSlotAttrsPtr(it)->flags0 & 0x100000) && s->b4) || ((itemSlotAttrsPtr(it)->flags0 & 0x200000) && s->b7)) {
                recordListAppendInit(&lbl_803E7320, u->x, u->y, u->fc, 0);
            }
        }
    }
    if (lbl_803E7320.i0 == 0) {
        return 0;
    }
    spriteCreateActive(lbl_8037DF4C, parent);
    return 1;
}
