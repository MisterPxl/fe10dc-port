#include "game/names.h"
#include "game/rS_8023FD30/types.h"

/* Window/menu condition handlers working on the global at lbl_803CA870. */
struct MenuState {
    s32 unit;
    u8 pad04[0x12];
    s8 s16;
    u8 pad17[0x130 - 0x17];
};

extern "C" {

extern MenuState lbl_803CA870;
extern s32 lbl_803E7320[];

#if TARGET_PC
FE10_PROTO int unitHeronSongIdAtClassMax(p32arg);
FE10_PROTO int unitHeronSongIdAtLevel30(p32arg);
#else
int unitHeronSongIdAtClassMax(s32);
int unitHeronSongIdAtLevel30(s32);
#endif
int unitHeronSorrowEffectId(s32);
int unitHeronBlissEffectId(s32);
#if TARGET_PC
FE10_PROTO int unitHeronSongEffectId(p32arg);
FE10_PROTO int unitHeronSingerAtMaxLevel(p32arg);
FE10_PROTO int unitCanSingValiant(p32arg);
FE10_PROTO int unitHeronSongAvailable(p32arg);
FE10_PROTO int unitHeronSongUnlocked(p32arg);
FE10_PROTO int unitHasHeronSongSkill(p32arg);
FE10_PROTO void adjacentScanFriendlyHurtOrStatus(p32arg);
FE10_PROTO void valiantTargetsScan(p32arg);
FE10_PROTO void adjacentScanHostileNonBossAlt(p32arg);
FE10_PROTO void adjacentDispatchFriendly(p32arg);
FE10_PROTO void adjacentDispatchOwnTeamFlagged(p32arg);
#else
int unitHeronSongEffectId(s32);
int unitHeronSingerAtMaxLevel(s32);
int unitCanSingValiant(s32);
int unitHeronSongAvailable(s32);
int unitHeronSongUnlocked(s32);
int unitHasHeronSongSkill(s32);
void adjacentScanFriendlyHurtOrStatus(s32);
void valiantTargetsScan(s32);
void adjacentScanHostileNonBossAlt(s32);
void adjacentDispatchFriendly(s32);
void adjacentDispatchOwnTeamFlagged(s32);
#endif
void actionStateSet(MenuState*, u8);

#define OPEN(addr, query) \
    int fn_##addr(void) { \
        actionStateSet(&lbl_803CA870, query(lbl_803CA870.unit)); \
        return 6; \
    }

#define COND(addr, test, act) \
    int fn_##addr(void) { \
        int r; \
        if (lbl_803CA870.s16) { \
            return 3; \
        } \
        if (test(lbl_803CA870.unit) == 0) { \
            return 3; \
        } \
        act(lbl_803CA870.unit); \
        r = 3; \
        if (lbl_803E7320[0] != 0) { \
            r = 0; \
        } \
        return r; \
    }

OPEN(8023FD30, fn_801212C0)
COND(8023FD70, fn_80120E0C, fn_8003B244)
OPEN(8023FE00, fn_801211B0)
COND(8023FE40, fn_80120DAC, fn_8003B1F0)
OPEN(8023FED0, fn_80121080)
COND(8023FF10, fn_80120D2C, fn_8003B19C)
OPEN(8023FFA0, fn_80120F50)
COND(8023FFE0, fn_80120CAC, fn_8003B148)
OPEN(80240070, fn_80120E6C)
COND(802400B0, fn_80120CA0, fn_8003B0F4)

int conversationFirstEmptySpeakerSlot(u8* p) {
    s32* q = (s32*)(p + 0x10);
    int i = 0;
    while (*q != 0 && i < 7) {
        q++;
        i++;
    }
    return i;
}

#if TARGET_PC
FE10_PROTO int fn_80291188(p32arg, p32arg);
#else
int fn_80291188(s32, s32);
#endif

int conversationHasSpeakerNamed(u8* p, s32 name) {
    int found = 0;
    int i = 0;
    s32* q = (s32*)(p + 0x10);
    while (*q != 0 && i < 7) {
        if (fn_80291188(*q, name) == 0) {
            found = 1;
            break;
        }
        q++;
        i++;
    }
    return found;
}

}
