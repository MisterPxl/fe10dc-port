#include "game/names.h"
/*
 * scriptAllPush: 5 of 61 words differ, all a swap of r4/r5 (want vtable r4, zero r5). All 120
 * store orders in MemWriterInit were tried, and no order fixes this function while keeping the
 * others. Real C++ classes were much further off. Needs MemStream helpers from
 * ../fn_80098AB8.cpp.
 */
int scriptAllPush(void)
{
    MemStream s;
    u8* buf = (u8*)heapAllocAlignedTail(0x18000, 0x40);
    lbl_804CB618 = buf;
    MemWriterInit(&s, buf, 0x18000);
    gameSnapshotWrite(&s);
    unitsStopModelsAllArmies();
    battleFieldsResetAll(lbl_803C8E80);
    armiesInit();
    mapUnitsAndFogRefresh(lbl_803EC898);
    gameDataFlagArraysClear(lbl_803CAB38 + 0x144);
    mapObjTableClear(lbl_803CB770);
    if (gameDataHasConvoy(lbl_803CAB38) != 0) {
        itemListClear(convoyListForCurrentArmy());
    }
    mapUnitsAndFogRefresh(lbl_803EC898);
    MemStreamDtor(&s);
    return 1;
}

/*
 * scriptIntr: 2 of 24 words differ. Want `lbz r0; extsb r31, r0`; ours is `lbz r31; extsb
 * r31, r31`. Five spellings tried. Needs declarations from ../fn_80098AB8.cpp.
 */
int scriptIntr(void)
{
    u8* sys = saveSystemBlockAddress();
    int v;
    if (saveSystemHeaderIsValid() != 0) {
        v = *(s8*)(sys + 0x1bc9);
        saveStartWriteSuspend(v, eventParentGet());
    }
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

/*
 * scriptFRAME2MSEC: 1 of 15 words differs. Want `fmuls f0, f1, f0`; ours is `fmuls f0, f0, f1` with
 * either operand order, a float temp, or a static const.
 */
int scriptFRAME2MSEC(int frames)
{
    f32 f = frames;
    return f * 16.666666f;
}

