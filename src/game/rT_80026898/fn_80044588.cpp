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
FE10_PROTO ptr32<void> soundChapterGroupDataFind(void* chap);
#else
void* soundChapterGroupDataFind(void* chap);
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

static inline int flagFind(FlagTable* t, const char* const& name) {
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
static inline bool flagGet(FlagTable* t, const char* const& name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}


struct Scripts { char a[0x34]; char b[0x1c]; char c[4]; };


static inline void scale(FlagTable* t) {
    mapCursorSetTilePos(t, t->s9a, t->s9b);
}



#if TARGET_PC
void fe10_rewind_map_start(int resume);   /* port/rvl-extra/rewind.cpp: map resumed from a suspend */
#endif
void mapMainResumeFromSuspend(void* a) {
    void* p = spriteCreateActive(lbl_80379FA8, a);
    procScriptGotoState(p, 4);
    procCreate(lbl_80379F58, p);
    gameControllerSetWord60(0x13);
    mapLoadChapterData(&lbl_803CAB38, (u8*)&lbl_803CAB38 + 0x914);
    saveLoadGameStateFromGlobalStream();
    mapCursorSetTilePos(&lbl_803CAB38, lbl_803CAB38.s9a, lbl_803CAB38.s9b);
    cameraSnapFocusAndEye();
    hudPresetPlain(&lbl_803CAB38);
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
    cameraSnapFocusAndEye();
#if TARGET_PC
    fe10_rewind_map_start(1);
#endif
}
}
