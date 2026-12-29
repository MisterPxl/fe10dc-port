#include "game/names.h"
/* gameControllerModeSwitch: exact since the round 21 regs review (was regs, 10 words). Helpers from fn_800CCF84.cpp (exported bodies removed), body from wip/fn_800CCF84.cpp.
   symcheck: (c) fixed. mapCursorSetTilePos is (SaveData*, f32, f32); the draft declared it (f32, f32) and left a conversion temporary in r3,
   so the callee would have written the cursor position through a wild pointer. wip/fn_800CCF84.cpp still has the old prototype. */
/* Game startup and shutdown: archive load lists, restart/reset state.
 * Sits before the original region start, same TU family as 0x800CD06C.. */
#include "game/rK_800CF8BC/types.h"

#pragma pool_strings on


struct Sub {
    void* vt;
    void* p4;
};
struct LangHost {
    u8 pad[0x1BC8];
    u8 lang;
};
struct GameState {
    u8 pad[0x60];
    int state;  /* 0x60 */
    int next;   /* 0x64 */
};
#if TARGET_PC
struct SaveHdr {
    u32 kind : 2;
    u32 mode : 30;
    u8 pad4[6];
    u8 xA;
};  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct SaveHdr {
    u32 mode : 30;
    u32 kind : 2;
    u8 pad4[6];
    u8 xA;
};
#endif
struct SaveData {
    u8 pad[0xC];
    u8 xC;
    u8 padD[0x9A - 0xD];
    s8 x;
    s8 y;
};
struct ChapReq {
    u8 pad[0x36];
    u8 chapter;
    u8 kind;
};
struct AObjB {
    u8 pad[0x44];
};
#if TARGET_PC
class AObj : public AObjB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    int v20(int a0, int a1, int a2, int* a3) { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x20, a0, a1, a2, a3); }
};
#else
class AObj : public AObjB {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual int v20(int, int, int, int*);
};
#endif

extern u8 lbl_80383024[];
extern u8 lbl_80383108[];
extern u8 lbl_80383118[];
extern u8 lbl_80383130[];
extern u8 lbl_80383140[];
extern u8 lbl_803832E0[];
extern SaveData lbl_803CAB38;
extern SaveData lbl_803CA870;
extern u8 lbl_803CB770[];
extern u8 lbl_803E7290[];
extern u8 lbl_803E72D8[];
extern const char* lbl_80383960[][2];
extern const char* lbl_8037AB10[];
extern char lbl_804CA0C0[8];
extern u8 lbl_804CB6C0[8];
extern void* lbl_804CB704;
extern void* lbl_804CB708;

extern "C" {
void tplRelease(void*);
void fn_80079210(void*);
int widescreenFlagGet();
GameState* procFindByScript(void*);
void chapterAdvanceToNext();
u32 OSGetResetCode();
LangHost* saveSystemBlockAddress();
void* residentFileLoadLinkedFlags(const char*, int);
void filePreloadByName(const char*, int);
void startupScriptPreload();
void aiDataPreload();
void faceFilePreloadResident(void*);
void fontFilesPreload();
void windowRouteFilesPreload();
void fn_80290D04(char*, int, const char*, ...);
void unitsInit();
void scriptSystemInit();
void talkSubsystemInitNop();
void gCameraCreate(int);
void gLightsResetAll();
void gFogClearMode();
void gameDatabaseLoad(const char*, const char*, const char*, const char*);
void aiDataOpen();
void itemUseEffectsRegisterConsumables();
void itemUseEffectsRegisterStaves();
void faceResidentFilesLoad(void*);
void facesClearSlots();
void faceSystemInit();
void fontTplsLoad();
void languageTplLoad();
void glossaryLoadDictionaryFlags();
void residentFileLoadLinked(const char*);
void mapObjTableInit(void*);
void bgmMuteFlagClear();
SaveHdr* gameDataSettingsPtr(SaveData*);
ChapReq* saveGameBlockAddress();
void fileCachePurgeMem2();
void messageLogClear();
void gameDataChapterSet(SaveData*, int);
void unitsChapterResultsReset(SaveData*);
void mapHeapSetupFromChapter();
void chapterStartInitForGameData();
void saveLoadGameStateFromGlobalStream();
int basesVisitFlagGet();
void unitsResetForChapter();
void mapCursorSetTilePos(SaveData*, f32, f32);
void cameraSnapFocusAndEye();
void armiesInit();
void optionsApplyAll(SaveHdr*);
void soundFinishAllVoices(f32);
void soundPlayerRampSet0(f32, f32);
void soundPlayerRampSet1(f32, f32);
void soundBgmVolumeRamp(s8, f32, f32);
void soundEnvVolumeRamp(s8, f32, f32);
void soundSfxVolumeRamp(s8, f32, f32);
void soundVoiceVolumeRamp(s8, f32, f32);
void soundStartCallbackSwap(void*);
int soundMarkHeard(void*);
Sub* tileSprite24Dtor(Sub* p, int f);

Sub* tileSprite32Dtor(Sub* p, int f);


#define SetState(v)                             \
    {                                           \
        GameState* g = procFindByScript(lbl_803832E0); \
        g->state = (v);                         \
    }

void* tileSprite32FileName();

void* tileSprite24FileName();

void gameControllerSetWord60(int s);

void gameControllerSetStartChapter(int s);

void sideTripAskDestroy();

int resetIsSoftRestart();

void languageResourceLoad();


static inline const char* langDir() {
    s8 l = saveSystemBlockAddress()->lang;
    return l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0;
}
void startupFilesPreload();

void gameInitSubsystems();

void soundSilenceAll();

}

/* ---- from rK_800CF8BC/wip/fn_800CCF84.cpp ---- */
extern "C" {
/* Near miss from fn_800CCF84.cpp, same declarations.
 * gameControllerModeSwitch: the old "r3/r4 swap" in the mapCursorSetTilePos argument block was the missing first argument. */
static inline SaveData* XY(SaveData* s) { return s; }
#if TARGET_PC
void fe10_restart_dispatch(void);   /* port/rvl-extra/restart.cpp */
#endif
void gameControllerModeSwitch() {
#if TARGET_PC
    fe10_restart_dispatch();
#endif
    ChapReq* r = saveGameBlockAddress();
    fileCachePurgeMem2();
    messageLogClear();
    switch (r->kind) {
    case 0:
        break;
    case 10:
        gameDataSettingsPtr(&lbl_803CAB38)->kind = 1;
        gameDataChapterSet(&lbl_803CAB38, r->chapter);
        unitsChapterResultsReset(&lbl_803CAB38);
    case 4:
    case 9:
        SetState(0xB);
        break;
    case 11:
        mapHeapSetupFromChapter();
        chapterStartInitForGameData();
        saveLoadGameStateFromGlobalStream();
        SetState(0xE);
        break;
    case 5:
    case 6:
    case 7:
        mapHeapSetupFromChapter();
        chapterStartInitForGameData();
        saveLoadGameStateFromGlobalStream();
        SetState(0x14);
        break;
    case 1:
    case 12:
        mapHeapSetupFromChapter();
        chapterStartInitForGameData();
        saveLoadGameStateFromGlobalStream();
        if (basesVisitFlagGet() == 0) {
            unitsResetForChapter();
            SetState(0x11);
        } else {
            mapCursorSetTilePos(&lbl_803CAB38, lbl_803CAB38.x, lbl_803CAB38.y);
            cameraSnapFocusAndEye();
            SetState(0x18);
        }
        break;
    case 2:
    case 13:
        mapHeapSetupFromChapter();
        chapterStartInitForGameData();
        saveLoadGameStateFromGlobalStream();
        SetState(0x19);
        break;
    case 3:
        r->kind = 4;
        armiesInit();
        SetState(0xB);
        break;
    case 8:
        SetState(0x15);
        break;
    }
    optionsApplyAll(gameDataSettingsPtr(&lbl_803CAB38));
}
}
