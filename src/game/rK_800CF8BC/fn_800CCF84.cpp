#include "game/names.h"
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
extern char lbl_80366184[]; /* the TU's string pool (first-use order) */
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
void mapCursorSetTilePos(void* t, f32, f32);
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

Sub* tileSprite24Dtor(Sub* p, int f) {
    if (p) {
        if (p) {
            p->vt = lbl_80383024;
            if (p->p4) {
                tplRelease(&p->p4);
            }
        }
        if (f > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

Sub* tileSprite32Dtor(Sub* p, int f) {
    if (p) {
        if (p) {
            p->vt = lbl_80383024;
            if (p->p4) {
                tplRelease(&p->p4);
            }
        }
        if (f > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

#define SetState(v)                             \
    {                                           \
        GameState* g = procFindByScript(lbl_803832E0); \
        g->state = (v);                         \
    }

void* tileSprite32FileName() {
    return widescreenFlagGet() ? lbl_80383118 : lbl_80383108;
}

void* tileSprite24FileName() {
    return widescreenFlagGet() ? lbl_80383140 : lbl_80383130;
}

void
#if TARGET_PC
*
#endif
gameControllerSetWord60(int s) {
#if TARGET_PC
    GameState* g = procFindByScript(lbl_803832E0);
    g->state = s;
    return g;
#else
    procFindByScript(lbl_803832E0)->state = s;
#endif
}

void gameControllerSetStartChapter(int s) {
    procFindByScript(lbl_803832E0)->next = s;
}

void sideTripAskDestroy() {
    switch (lbl_803CA870.xC) {
    case 0:
        chapterAdvanceToNext();
        SetState(0xB);
        break;
    default:
        break;
    }
}

int resetIsSoftRestart() {
    if ((OSGetResetCode() >> 31) == 0) {
        return 0;
    }
    return !(OSGetResetCode() & 0x10000);
}

void languageResourceLoad() {
    s8 lang = saveSystemBlockAddress()->lang;
    lbl_804CB704 = residentFileLoadLinkedFlags(lbl_80383960[lang][widescreenFlagGet()], 0xC20);
    lbl_804CB708 = residentFileLoadLinkedFlags(lbl_80366184 + 0x1E, 0xC20);
}

static inline const char* langDir() {
    s8 l = saveSystemBlockAddress()->lang;
    return l >= 0 ? lbl_8037AB10[l] : lbl_804CA0C0;
}

void startupFilesPreload() {
    char buf[0x40];
    startupScriptPreload();
    filePreloadByName(lbl_80366184 + 0x29, 0xC20);
    filePreloadByName(lbl_80366184 + 0x36, 0xC20);
    filePreloadByName(lbl_80366184 + 0x43, 0xC20);
    aiDataPreload();
    faceFilePreloadResident(lbl_804CB6C0);
    fontFilesPreload();
    windowRouteFilesPreload();
    ((AObj*)lbl_803E7290)->v08();
    ((AObj*)lbl_803E72D8)->v08();
    {
        s8 lang = saveSystemBlockAddress()->lang;
        filePreloadByName(lbl_80383960[lang][widescreenFlagGet()], 0xC20);
    }
    filePreloadByName(lbl_80366184 + 0x1E, 0xC20);
    filePreloadByName(lbl_80366184 + 0x52, 0xC00);
    filePreloadByName(lbl_80366184 + 0x62, 0xCA0);
    filePreloadByName(lbl_80366184 + 0x9, 0xCA0);
    fn_80290D04(buf, 0x40, lbl_80366184 + 0x71, langDir(), lbl_80366184 + 0x7B);
    filePreloadByName(buf, 0xC00);
}

void gameInitSubsystems() {
    char buf[0x40];
    unitsInit();
    scriptSystemInit();
    talkSubsystemInitNop();
    gCameraCreate(0x400);
    gLightsResetAll();
    gFogClearMode();
    gameDatabaseLoad(lbl_80366184 + 0x29, lbl_80366184 + 0x36, lbl_80366184 + 0x43, lbl_80366184 + 0x62);
    aiDataOpen();
    itemUseEffectsRegisterConsumables();
    itemUseEffectsRegisterStaves();
    faceResidentFilesLoad(lbl_804CB6C0);
    facesClearSlots();
    faceSystemInit();
    fontTplsLoad();
    languageTplLoad();
    ((AObj*)lbl_803E7290)->v0C();
    ((AObj*)lbl_803E72D8)->v0C();
    {
        s8 lang = saveSystemBlockAddress()->lang;
        lbl_804CB704 = residentFileLoadLinkedFlags(lbl_80383960[lang][widescreenFlagGet()], 0xC20);
    }
    lbl_804CB708 = residentFileLoadLinkedFlags(lbl_80366184 + 0x1E, 0xC20);
    glossaryLoadDictionaryFlags();
    fn_80290D04(buf, 0x40, lbl_80366184 + 0x71, langDir(), lbl_80366184 + 0x7B);
    residentFileLoadLinked(buf);
    mapObjTableInit(lbl_803CB770);
    bgmMuteFlagClear();
    gameDataSettingsPtr(&lbl_803CAB38)->xA = 0x40;
}

void soundSilenceAll() {
    int i;
    soundFinishAllVoices(0.0f);
    soundPlayerRampSet0(0.0f, 0.0f);
    soundPlayerRampSet1(0.0f, 0.0f);
    for (i = 0; i < 8; i++) {
        soundBgmVolumeRamp(i, 1.0f, 0.0f);
        soundEnvVolumeRamp(i, 1.0f, 0.0f);
        soundSfxVolumeRamp(i, 1.0f, 0.0f);
        soundVoiceVolumeRamp(i, 1.0f, 0.0f);
    }
    soundStartCallbackSwap(soundMarkHeard);
}
}
