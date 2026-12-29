#include "game/names.h"
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
extern "C" {
struct Vec3 { f32 x, y, z; };
struct V3 : Vec3 { V3(const Vec3& o) { x = o.x; y = o.y; z = o.z; } };
struct UQ { u32 x0; u8 p4[0xA]; s8 xE; u8 pF[4]; s8 x13; s8 x14; };
extern u8 lbl_803C8E80[];
extern UQ lbl_803CA870;
extern u8 lbl_803CB770[];
extern u8 lbl_803CAB38[];
extern u8 lbl_803EC898[];
extern char lbl_8036E538[];
#if TARGET_PC
extern FE10_PROTO void battleInitFromTableWithUnit(u8*, p32arg, int);
#else
extern void battleInitFromTableWithUnit(u8*, u32, int);
#endif
extern void battleSequenceInit(u8*, int);
extern void mapObjRemoveAt(u8*, int, int, int);
extern void* selectedItemSlotAddress(UQ*);
extern int itemSlotMight(void*);
extern u8* mapObjFindOrInsert(u8*, int, int, int, u8);
extern void mapObjEffectSpawn(u8*, int);
extern Vec3 mapCellCentrePoint(u8*, int, int);
extern void soundSfxStartAt(const char*, f32, const Vec3&);
int itemUseBarrier(void) {
    battleInitFromTableWithUnit(lbl_803C8E80, lbl_803CA870.x0, -1);
    battleSequenceInit(lbl_803C8E80, (s8)*(u8*)&lbl_803CA870.xE);
    {
    s8 x = lbl_803CA870.x13;
    s8 y = lbl_803CA870.x14;
    mapObjRemoveAt(lbl_803CB770, x, y, 0xC);
    {
    int k = itemSlotMight(selectedItemSlotAddress(&lbl_803CA870));
    u8* r = mapObjFindOrInsert(lbl_803CB770, x, y, 0xC, (u8)k);
    r[4] = lbl_803CAB38[0x11];
    mapObjEffectSpawn(r, 0x1E);
    }
    {
    Vec3 t = mapCellCentrePoint(lbl_803EC898, x, y);
    soundSfxStartAt(lbl_8036E538 + 0x3B, 0.0f, V3(t));
    }
    }
    return 1;
}
}
