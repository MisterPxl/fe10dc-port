#include "game/names.h"
#include "game/auto/m2c_prelude.h"
#if TARGET_PC
FE10_PROTO void useSceneDetoxDrug(void *, void (*)(void *));
FE10_PROTO void useSceneHolyWater(void *, void (*)(void *));
FE10_PROTO void useSceneVulnerary(void *, void (*)(void *));
FE10_PROTO void useSceneElixir(void *, void (*)(void *));
FE10_PROTO void useSceneJackLight(void *, void (*)(void *));
FE10_PROTO void useSceneTorch(void *, void (*)(void *));
FE10_PROTO void useSceneLive(void *, void (*)(void *));
FE10_PROTO void useSceneRelive(void *, void (*)(void *));
FE10_PROTO void useSceneRecover(void *, void (*)(void *));
FE10_PROTO void useSceneReblow(void *, void (*)(void *));
FE10_PROTO void useSceneReserve(void *, void (*)(void *));
FE10_PROTO void useSceneRest(void *, void (*)(void *));
FE10_PROTO void useSceneSilence(void *, void (*)(void *));
FE10_PROTO void useSceneElSilence(void *, void (*)(void *));
FE10_PROTO void useSceneSleep(void *, void (*)(void *));
FE10_PROTO void useSceneElSleep(void *, void (*)(void *));
FE10_PROTO void useSceneHammerne(void *, void (*)(void *));
FE10_PROTO void useSceneMShield(void *, void (*)(void *));
FE10_PROTO void * itemRecordByName(char *);
/* fn_8010F4F0.c: a campaign's staff is a copy */
FE10_PROTO extern void *(*fe10_item_original)(void *);
#else
M2C_UNK useSceneDetoxDrug();
M2C_UNK useSceneHolyWater();
M2C_UNK useSceneVulnerary();
M2C_UNK useSceneElixir();
M2C_UNK useSceneJackLight();
M2C_UNK useSceneTorch();
M2C_UNK useSceneLive();
M2C_UNK useSceneRelive();
M2C_UNK useSceneRecover();
M2C_UNK useSceneReblow();
M2C_UNK useSceneReserve();
M2C_UNK useSceneRest();
M2C_UNK useSceneSilence();
M2C_UNK useSceneElSilence();
M2C_UNK useSceneSleep();
M2C_UNK useSceneElSleep();
M2C_UNK useSceneHammerne();
M2C_UNK useSceneMShield();
u32 itemRecordByName();
#endif
extern u8 lbl_8036E6D8[0x258];

void itemApplyUseEffect(
#if TARGET_PC
void *arg0, void *arg1, s32 arg2
#else
u32 arg0, s32 arg1, s32 arg2
#endif
) {
#if TARGET_PC
    if (fe10_item_original) arg0 = fe10_item_original(arg0);
#endif
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x66)) {
        useSceneVulnerary(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x98)) {
        useSceneDetoxDrug(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0xA6)) {
        useSceneHolyWater(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x83)) {
        useSceneElixir(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0xB4)) {
        useSceneJackLight(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8)) {
        useSceneLive(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 9)) {
        useSceneRelive(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x14)) {
        useSceneRecover(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x20)) {
        useSceneReblow(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x2B)) {
        useSceneReserve(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0xC2)) {
#if TARGET_PC
        useSceneRest(arg1, fe10_i2p(arg2));
#else
        useSceneRest(arg1, arg2);
#endif
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0xCB)) {
        useSceneSilence(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0xD7)) {
        useSceneElSilence(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0xE5)) {
        useSceneSleep(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0xEF)) {
        useSceneElSleep(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0xFB)) {
        useSceneHammerne(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x108)) {
        useSceneMShield(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x114)) {
        useSceneTorch(arg1, 0);
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x37)) {
#if TARGET_PC
        useSceneReserve(arg1, fe10_i2p(arg2));
#else
        useSceneReserve(arg1, arg2);
#endif
        return;
    }
    if (arg0 == itemRecordByName(lbl_8036E6D8 + 0x51)) {
        useSceneReblow(arg1, 0);
    }
}
