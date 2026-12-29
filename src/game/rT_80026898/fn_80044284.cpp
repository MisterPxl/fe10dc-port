#include "game/names.h"
#include "game/rT_80026898/types.h"
#pragma use_lmw_stmw on
#if TARGET_PC
typedef struct FlagTable {
    u8 pad0[0x11];
    u8 b11;             /* 0x11 */
    u8 pad12[0x9a - 0x12];
    s8 s9a;
    s8 s9b;
    u8 pad9c[0x144 - 0x9c];
    FE10_P32(char) names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#else
typedef struct FlagTable {
    u8 pad0[0x11];
    u8 b11;             /* 0x11 */
    u8 pad12[0x9a - 0x12];
    s8 s9a;
    s8 s9b;
    u8 pad9c[0x144 - 0x9c];
    char* names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#endif
extern "C" {
extern FlagTable lbl_803CAB38;
extern char lbl_80361684[0xbc];
extern char lbl_80379FA8[];
extern char lbl_80379F58[];
extern char lbl_8037A1B0[];
extern char lbl_8037A1E8[];
extern u8 lbl_803CB770[];
extern u8 lbl_803EC898[];
extern void* lbl_804CA5B8;
u32 stringHash(const char*);
int fn_80291188(const char*, const char*);
void soundFinishAllVoices(f32);
void soundBgmVolumeRamp(int, f32, f32);
void soundEnvVolumeRamp(int, f32, f32);
void soundPlayerRampSet0(f32, f32);
void soundPlayerRampSet1(f32, f32);
void mapUnitsAndFogRefresh(void*);
#if TARGET_PC
FE10_PROTO void procMapSightChangedSpawn(p32arg);
#else
void procMapSightChangedSpawn(int);
#endif
void* procFindByScript(void*);
void procScriptGotoState(void*, u8);
void* spriteCreateActive(void*, void*);
void* procCreate(void*, void*);
void gameControllerSetWord60(int);
void mapLoadChapterData(void*, void*);
void saveLoadGameStateFromGlobalStream(void);
void mapCursorSetTilePos(void*, f32, f32);
void cameraSnapFocusAndEye(void);
void hudPresetPlain(void*);
void unitsStartModelsActiveArmies(void);
void unitsRefreshMapPositionsActiveArmies(void);
u8* gameDataCurrentChapterRecord(void*);
#if TARGET_PC
FE10_PROTO ptr32<void> soundChapterGroupDataFind(void*);
#else
void* soundChapterGroupDataFind(void*);
#endif
void soundRequestAddByName(void*, int);
void heapCreate(const char*, int);
void chapterScriptAndMessageLoad(u8);
int fileTableFlagsOfName(const char*);
void residentFileLoadLinkedFlags(const char*, int);
void fileLoadByName(const char*, int);
void unitAnimSystemInit(void);
int heapArenaFreeSize(void);
void heapSelectByName(const char*);
void unitsLoadModelsActiveArmies(void);
void cameraSystemInit(void);
int soundRequestDoneByName(void*);
void fn_80320978(s64);
void sceneryRootReleaseOrSpawn(void*, void*);
char* strcpy(char*, const char*);
void fn_80291110(char*, const char*);
int gameDataFlagBit3Get(void*);
int gameDataFlagBit4Get(void*);
int gameDataFlagBit5Get(void*);
void eventStartFromResident(char*, void*);
void unitsStopModelsAllArmies(void);
void* procChildSpawnByPriority(void*, void*);
void unitAnimRecordStartOrReset(Unit*, int);
Slot* unitEquippedWeaponSlot(Unit*);
#if TARGET_PC
FE10_PROTO char * itemSlotNameText(Slot*);
FE10_PROTO void noticePopupAdd(p32arg, int, int, int);
#else
int itemSlotNameText(Slot*);
void noticePopupAdd(int, int, int, int);
#endif
void* mapObjFindAt(void*, int, int, int);
Slot* sharedItemSlotInit(void*);
Slot* selectedItemSlotAddress(CmdState*);
void itemUseEffectCanUseScript(Unit*, void*, void*);
u8 unitEffectiveMovement(Unit*);
void wordFill(void*, int, int);
int skillTableHasName(void*, void*);
Slot* unitAccessoryItemNone(Unit*);
u32* itemSlotAttrsPtr(Slot*);
int unitMoveStopStatusAny(void*);
void unitSetTilePosition(Unit*, int, int);
void unitMapPositionRefresh(Unit*);

static inline int flagFind(FlagTable* t, const char* name) {
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline bool flagTestBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}
static inline bool flagGetBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}
static inline bool flagGet(FlagTable* t, const char* name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}


#if TARGET_PC
void mapRangeHighlightRefresh(s8 *a) /* host: the running Proc* (process-script callback) */
#else
void mapRangeHighlightRefresh(int a)
#endif
{
    mapUnitsAndFogRefresh(lbl_803EC898);
    procMapSightChangedSpawn(a);
}

void mapMainGoto(int a) {
    procScriptGotoState(procFindByScript(lbl_80379FA8), a);
}

struct Scripts { char a[0x34]; char b[0x1c]; char c[4]; };


static inline void scale(FlagTable* t) {
    mapCursorSetTilePos(t, t->s9a, t->s9b);
}


void mapHeapSetupFromChapter(void) {
    u8* d = gameDataCurrentChapterRecord(&lbl_803CAB38);
    void* h = soundChapterGroupDataFind(d);
    soundRequestAddByName(h, 0x10000);
    heapCreate(lbl_80361684 + 0x59, 0x180000);
    chapterScriptAndMessageLoad(d[0x84]);
    if (fileTableFlagsOfName(lbl_80361684 + 0x62) != 0x40000) {
        residentFileLoadLinkedFlags(lbl_80361684 + 0x62, 0x40);
    }
    fileLoadByName(lbl_80361684 + 0x7b, 0);
    unitAnimSystemInit();
    heapCreate(lbl_80361684 + 0x8b, heapArenaFreeSize());
    heapSelectByName(lbl_80361684 + 0x59);
    unitsLoadModelsActiveArmies();
    cameraSystemInit();
    while (soundRequestDoneByName(h) == 0) {
#if TARGET_PC
        fn_80320978(5LL * (*(u32*)FE10_ABS(0x800000F8) / 4 / 1000));
#else
        fn_80320978(5LL * (*(u32*)0x800000F8 / 4 / 1000));
#endif
    }
}

void mapHeapSetupForConversation(u8* d) {
    void* h = soundChapterGroupDataFind(d);
    soundRequestAddByName(h, 0x10000);
    heapCreate(lbl_80361684 + 0x59, 0x180000);
    chapterScriptAndMessageLoad(d[0x84]);
    if (fileTableFlagsOfName(lbl_80361684 + 0x62) != 0x40000) {
        residentFileLoadLinkedFlags(lbl_80361684 + 0x62, 0x40);
    }
    fileLoadByName(lbl_80361684 + 0x7b, 0);
    unitAnimSystemInit();
    heapCreate(lbl_80361684 + 0x8b, heapArenaFreeSize());
    heapSelectByName(lbl_80361684 + 0x59);
    unitsLoadModelsActiveArmies();
    cameraSystemInit();
    while (soundRequestDoneByName(h) == 0) {
#if TARGET_PC
        fn_80320978(5LL * (*(u32*)FE10_ABS(0x800000F8) / 4 / 1000));
#else
        fn_80320978(5LL * (*(u32*)0x800000F8 / 4 / 1000));
#endif
    }
}

void mapSceneryRelease(void* a) {
    sceneryRootReleaseOrSpawn(&lbl_803CAB38, a);
}

void openingEventStart(void* a) {
    char buf[0x48];
    int* d = (int*)gameDataCurrentChapterRecord(&lbl_803CAB38);
#if TARGET_PC
    int n = (int)fe10_ld32(d);   /* chapter record: big-endian */
#else
    int n = *d;
#endif
    strcpy(buf, lbl_80361684 + 0x95);
#if TARGET_PC
    fn_80291110(buf, (char*)fe10_p32(n) + 1);
#else
    fn_80291110(buf, (char*)n + 1);
#endif
    if (gameDataFlagBit3Get(&lbl_803CAB38)) {
        fn_80291110(buf, lbl_80361684 + 0x9d);
    } else if (gameDataFlagBit4Get(&lbl_803CAB38)) {
        fn_80291110(buf, lbl_80361684 + 0xa0);
    } else if (gameDataFlagBit5Get(&lbl_803CAB38)) {
        fn_80291110(buf, lbl_80361684 + 0xa3);
    }
    eventStartFromResident(buf, a);
}

void mapHeapSwapReleaseScenery(void* a) {
    sceneryRootReleaseOrSpawn(&lbl_803CAB38, a);
    unitsStopModelsAllArmies();
}

void bMapHeapNodeSpawn(void* a, void* b) {
#if TARGET_PC
    *(u32*)((u8*)procChildSpawnByPriority(lbl_8037A1B0, b) + 0x54) = fe10_c32((const void*)(a));
#else
    *(void**)((u8*)procChildSpawnByPriority(lbl_8037A1B0, b) + 0x54) = a;
#endif
}

void soundObjFadeTo(u8* p, f32 a, f32 b) {
    b /= 16.666666f;
    *(int*)(p + 0x10) = 0;
    *(f32*)(p + 0x1c) = *(f32*)(p + 0x18);
    *(f32*)(p + 0x20) = a;
    *(int*)(p + 0x14) = b;
}

void activeUnitDefaultAnimStart(void) {
    unitAnimRecordStartOrReset(lbl_803CA870.unit, -1);
}

void targetUnitDefaultAnimStartIfPresent(void) {
    if (lbl_803CA870.unit2) unitAnimRecordStartOrReset(lbl_803CA870.unit2, -1);
}

void weaponNoticePopupAdd(void) {
    noticePopupAdd(itemSlotNameText(unitEquippedWeaponSlot(lbl_803CA870.unit)), 0, 0x28, 0);
}

void cellItemNoticePopupAdd(void) {
    noticePopupAdd(itemSlotNameText(sharedItemSlotInit(mapObjFindAt(lbl_803CB770, lbl_803CA870.unit->x102, (s8)*(u8*)&lbl_803CA870.unit->y103, 7))), 0, 0x28, 0);
}

void itemUseCanUseScriptRun(void* a) {
    Slot* s = selectedItemSlotAddress(&lbl_803CA870);
    itemUseEffectCanUseScript(lbl_803CA870.unit, s->data, a);
}

void procBMapMenuSeqSpawn(void* a) {
    spriteCreateActive(lbl_8037A1E8, a);
}

void moveSessionStartForUnit(CmdState* s, Unit* u) {
    s->unit = u;
    s->x0 = u->x102;
    s->y0 = u->y103;
    s->f15 = unitEffectiveMovement(u);
    s->unit2 = 0;
    s->action = 0;
    SB(s->item) = -1;
    SB(s->cx) = -1;
    SB(s->cy) = -1;
    SB(s->x) = -1;
    SB(s->y) = -1;
    s->f16 = 0;
    wordFill(&s->f18, 0, 0x10);
    s->f28 = 0;
    (lbl_803EC898 + ((s8)s->x0 + ((s8)s->y0 << 6)))[0xd] = 0;
}

void moveSessionStartForUnitView(CmdState* s, Unit* u) {
    s->unit = u;
    s->x0 = u->x102;
    s->y0 = u->y103;
    s->f15 = unitEffectiveMovement(u);
    s->unit2 = 0;
    s->action = 0;
    SB(s->item) = -1;
    s->cx = u->x102;
    s->cy = u->y103;
    SB(s->x) = -1;
    SB(s->y) = -1;
    s->f16 = 0;
    wordFill(&s->f18, 0, 0x10);
    s->f28 = 0;
}

int moveSessionCantoAvailable(CmdState* s) {
    Unit* u = s->unit;
    if (skillTableHasName(u->x12c, lbl_804CA5B8) == 0) {
        Slot* it = unitAccessoryItemNone(u);
        if (it == 0 || it->data == 0 || !(*itemSlotAttrsPtr(it) & 0x400)) return 0;
    }
    if ((s8)s->f16 != 0) return 0;
    if (s->f15 == 0) return 0;
    switch (s->action) {
    case 1:
    case 0xd:
    case 0xe:
    case 0x25:
    case 0x2a:
    case 0x2d:
    case 0x2e:
        return 0;
    }
    if (u->s114 == 0) return 0;
    if (u->f4[8] != lbl_803CAB38.b11) return 0;
    return unitMoveStopStatusAny(u->x110) == 0;
}

void actionStateLockAndClearActed(CmdState* s) {
    Unit* u = s->unit;
    s->f16 = 1;
    FLAGS(u) &= ~1ULL;
}

void moveSessionResetFromUnit(CmdState* s) {
    s->x0 = s->unit->x102;
    s->y0 = s->unit->y103;
    s->unit2 = 0;
    s->action = 0;
    SB(s->item) = -1;
    SB(s->cx) = -1;
    SB(s->cy) = -1;
    SB(s->x) = -1;
    SB(s->y) = -1;
    s->f16 = 1;
    wordFill(&s->f18, 0, 0x10);
    s->f28 = 0;
    (lbl_803EC898 + ((s8)s->x0 + ((s8)s->y0 << 6)))[0xd] = 0;
}

void moveSessionSetTile(CmdState* s, s8 x, s8 y) {
    unitSetTilePosition(s->unit, x, y);
    unitMapPositionRefresh(s->unit);
    s->cx = x;
    s->cy = y;
    if ((s8)s->f16 == 0) {
#if TARGET_PC
        s->f15 -= (((s16*)fe10_p32(*(u32*)(lbl_803EC898 + 0x15190))))[x + (y << 6)];
#else
        s->f15 -= (*(s16**)(lbl_803EC898 + 0x15190))[x + (y << 6)];
#endif
    }
}

void moveSessionCommit(CmdState* s, int a) {
    if ((s8)s->f16 == 0) s->fd = s->action;
    s->f16 = 0;
    mapUnitsAndFogRefresh(lbl_803EC898);
    procMapSightChangedSpawn(0);
    if (s->unit->s114) {
        s->unit->f388 += (u16)((s8)unitEffectiveMovement(s->unit) - s->f15);
        if (a == 0) FLAGS(s->unit) |= 1ULL;
    }
}
}
