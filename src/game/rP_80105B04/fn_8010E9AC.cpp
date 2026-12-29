#include "game/names.h"
#include "game/rP_80105B04/rp.h"

/* Difficulty-scaled constants: lbl_803680D8 is the name of a game-data block
   and gameDataSettingsPtr(lbl_803CAB38)->diff (+0x11) is the difficulty. */
struct Game {
    u8 pad0[0x11];
    u8 diff; /* 0x11 */
};
struct Bal {
    s16 w[4][12];
    s16 t60[4];
    u8 b68[4][8];
};
extern "C" {
extern char lbl_803680D8[];
extern u8 lbl_803CAB38[];
Bal* residentSymbolFind(const char* name);
Game* gameDataSettingsPtr(void* p);
}

static inline int DiffIdx() {
    switch (gameDataSettingsPtr(lbl_803CAB38)->diff) {
    case 3: return 0;
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    default: return 0;
    }
}

extern "C" {
s16 difficultyKillExpBase() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x0 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x0))[DiffIdx()];
#endif
}
s16 difficultyFightExpBase() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x8 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x8))[DiffIdx()];
#endif
}
s16 difficultyKillExpPercent() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x10 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x10))[DiffIdx()];
#endif
}
s16 difficultyFightExpPercent() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x18 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x18))[DiffIdx()];
#endif
}
s16 difficultyExpLevelBonusLower() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x20 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x20))[DiffIdx()];
#endif
}
s16 difficultyExpLevelBonusUpper() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x28 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x28))[DiffIdx()];
#endif
}
s16 difficultyFightExpAnimalizeBonus() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x30 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x30))[DiffIdx()];
#endif
}
s16 difficultyBossKillExp() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x38 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x38))[DiffIdx()];
#endif
}
s16 difficultyStealKillExp() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x40 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x40))[DiffIdx()];
#endif
}
s16 difficultyWeaponExpPercent() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x48 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x48))[DiffIdx()];
#endif
}
s16 difficultyCritRiseBonus() {
    Bal* p = residentSymbolFind(lbl_803680D8);
#if TARGET_PC   /* balance block: big-endian file data */
    return (s16)fe10_ld16((u8*)p + 0x60 + DiffIdx() * 2);
#else
    return ((s16*)((u8*)p + 0x60))[DiffIdx()];
#endif
}
u8 difficultyYuneBlessingMaxHp() {
    Bal* p = residentSymbolFind(lbl_803680D8);
    return p->b68[DiffIdx()][0x68 - 0x68];
}
u8 difficultyYuneBlessingStrength() {
    Bal* p = residentSymbolFind(lbl_803680D8);
    return p->b68[DiffIdx()][0x69 - 0x68];
}
u8 difficultyYuneBlessingMagic() {
    Bal* p = residentSymbolFind(lbl_803680D8);
    return p->b68[DiffIdx()][0x6a - 0x68];
}
u8 difficultyYuneBlessingSkill() {
    Bal* p = residentSymbolFind(lbl_803680D8);
    return p->b68[DiffIdx()][0x6b - 0x68];
}
u8 difficultyYuneBlessingSpeed() {
    Bal* p = residentSymbolFind(lbl_803680D8);
    return p->b68[DiffIdx()][0x6c - 0x68];
}
u8 difficultyYuneBlessingLuck() {
    Bal* p = residentSymbolFind(lbl_803680D8);
    return p->b68[DiffIdx()][0x6d - 0x68];
}
u8 difficultyYuneBlessingDefense() {
    Bal* p = residentSymbolFind(lbl_803680D8);
    return p->b68[DiffIdx()][0x6e - 0x68];
}
u8 difficultyYuneBlessingResistance() {
    Bal* p = residentSymbolFind(lbl_803680D8);
    return p->b68[DiffIdx()][0x6f - 0x68];
}
}
