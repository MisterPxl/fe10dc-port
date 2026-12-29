#include "game/names.h"
/* scriptAllPush (0xF4): exact (round m7, bonus) with scriptAllPush.symbols.json. Lever: the memory stream is a real class
   pair (MB with constructor `owned = 0` and the freeing destructor, MB2 : MB), see rF_8017F400/fn_801959A0.cpp. */
/* EQUIVALENT (register-only, round 19): scriptAllPush at regs level (5 words, r4/r5 swap); wip fragment made self-contained. */
#include "game/rD_8008E3B4/script.h"

#define VSLOT(n) virtual void v##n();
#if TARGET_PC
class PadObj {   /* host: the pad object has the 32-bit MWCC vptr (fe10/vcall.h) */
public:
    uint32_t fe10_vt;
    u32 getTrig() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
    void setMask(u32 mask) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C, mask); }
    void resetMask(u32 mask) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90, mask); }
};
#else
class PadObj {
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07)
    VSLOT(08) VSLOT(09) VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15)
    virtual u32 getTrig();             /* 0x48 */
    VSLOT(17) VSLOT(18) VSLOT(19) VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23)
    VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29) VSLOT(30) VSLOT(31)
    VSLOT(32)
    virtual void setMask(u32 mask);    /* 0x8C */
    virtual void resetMask(u32 mask);  /* 0x90 */
};
#endif

#if TARGET_PC
class SndObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24(int v) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, v); }
    void v28(int v) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, v); }
    void v2C(int v) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, v); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38(f32 vol, f32 time) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, vol, time); }
};
#else
class SndObj {
public:
    virtual void v08();
    virtual void v0C();
    virtual int v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(int v);
    virtual void v28(int v);
    virtual void v2C(int v);
    virtual void v30();
    virtual void v34();
    virtual void v38(f32 vol, f32 time);
};
#endif

extern "C" {

void soundSfxStart(char* name, f32 v);
void soundSfxStartAt(char* name, Vec* pos, f32 v);
void soundSfxStopByName(char* name, f32 v);
f32 mapSurfaceHeightAt(void* map, f32 x, f32 y);
int scriptSFXPlay(char* name);

int scriptSFXPlay3D(char* name, int x, int y, int z);

int scriptSFXStop(char* name);



int soundSfxCountPlaying(char* name);
void soundEnvVolumeRamp(int ch, f32 vol, f32 time);
int scriptIsSFXPlay(char* name);


#define SE_VOL(name, vol)               \
int name(int t)                         \
{                                       \
    soundEnvVolumeRamp(6, vol, t);             \
    return 1;                           \
}

int scriptENVSilentOn(int t);







s8 soundEnvStart(char* name, f32 v);
s8 soundEnvStartAt(char* name, Vec* pos, f32 v);
int scriptENVPlay(char* name, int v);

int scriptENVPlay3D(char* name, int x, int y, int z, int v);



SndObj* soundEnvSlotGet(s8 ch);
int scriptENVSetVol(int ch, int vol, int time);

int scriptENVStop(int ch, int t);



s8 soundVoiceStart(char* name, f32 v);
void soundVoiceStopByName(char* name, f32 v);
void soundVoiceStopAll(f32 v);
int soundVoiceCountPlaying(char* name);
int scriptVOICEPlay(char* name);

int scriptVOICEStop(char* name);

int scriptVOICEAllStop(int t);

int scriptIsVOICEPlay(char* name);



void* sceneryRootGet(void);
void scenerySoundsPause(void* p, int v);
void scenerySoundsResume(void* p, int v);
int scriptMapEnvPause(int v);

int scriptMapEnvResume(int v);


typedef struct GameState {
    u8 pad0[0xe];
    u8 b0e;     /* 0x0E */
    u8 pad0f[2];
    u8 mode;    /* 0x11: difficulty */
} GameState;

extern u8 lbl_803CAB38[];
GameState* gameDataSettingsPtr(void* t);
u8 scriptGetRank(void);

BOOL scriptEasy(void);

BOOL scriptNormal(void);

BOOL scriptHard(void);

BOOL scriptManiac(void);

int scriptMStoF(int ms);


void moviePlayWithCaptions(void* p, int a, int b);
void procMoviePlayWithCaptions(u8* p);



int movieProcIsActive(void);
extern u8 lbl_803818A8[0x14];
char* strcpy(char* dst, const char* src);
void movieWaitUpdate(void* proc);

int scriptMoviePlay(char* name);


void* movieFileNameForAspect(void* buf, const char* path);
void moviePlayWithCaptionsVolume(void* p, u8 mode, int a, int b);
void chapterNamePlayStart(void* p);
void chapterMovieStartStep(u8* proc);



int movieIsPlaying(void);
extern u8 lbl_803818E0[0x14];
void nodeWaitMovieDone(void* proc);

void procEndNop(void);

int scriptChapterMoviePlay(void* p);



/* Memory stream used for the temporary save buffer. The vtable pointer sits after the
 * data members (MWCC layout); ctor/dtor are written out by hand. */
typedef struct MemStream {
    u8* base;     /* 0x00 */
    u8* cur;      /* 0x04 */
    u32 size;     /* 0x08 */
    u8 owned;     /* 0x0C */
    void* vtbl;   /* 0x10 */
} MemStream;

extern u8 lbl_80380928[];  /* MemWriter vtable */
extern u8 lbl_80380940[];  /* MemStream vtable */
extern u8* lbl_804CB618;   /* save buffer */

void* heapAllocAlignedTail(u32 size, int align);
void heapFreeAligned(void* p);
void gameHeapFree(void* p);
void unitsSaveAll(MemStream* s);
void armiesInit(void);
void unitsStopModelsAllArmies(void);
void streamInitRead(MemStream* s, void* buf);
void unitsLoadAll(MemStream* s);
void scriptMapStep(void);
void unitsStartModelsActiveArmies(void);
void unitsRefreshMapPositionsActiveArmies(void);

static inline void MemWriterInit(MemStream* s, u8* buf, u32 size)
{
    s->vtbl = lbl_80380928;
    s->owned = 0;
    s->base = buf;
    s->cur = buf;
    s->size = size;
}

static inline void MemStreamDtor(MemStream* s)
{
    s->vtbl = lbl_80380940;
    if (s->owned) {
        gameHeapFree(s->base);
        s->base = NULL;
        s->owned = 0;
    }
}
int scriptUnitsPush(void);

int scriptUnitsPushUninitialize(void);

int scriptUnitsPop(void);

int scriptUnitsPopWithoutMap(void);



extern u8 lbl_803C8E80[0x1648];
extern u8 lbl_803CB770[];
void gameSnapshotWrite(MemStream* s);
void gameSnapshotRead(MemStream* s);
void battleFieldsResetAll(void* battle);
void mapUnitsAndFogRefresh(void* map);
void gameDataFlagArraysClear(void* p);
void mapObjTableClear(void* p);
int gameDataHasConvoy(void* p);
void* convoyListForCurrentArmy(void);
void itemListClear(void* p);
void optionsApplyAll(void* p);
int scriptAllPop(void);

int scriptUnitDispReload(void);

int scriptUnitsInitialize(void);


extern u8 lbl_803E50B0[];
u8 scriptCheck(void);



int aiHasAttackableTarget(void* unit);
void disposJoinSpawn(void* p, s8 v);
void disposModelsPreload(void* p);
void unitModelFilesPreload(void* unit, int v);
void unitModelStart(void* unit, int v);
void unitModelStop(void* unit, int v);
void sallyProcStart(void* parent);
int scriptCheckAttackable(int id);

int scriptJoin(void* p, int v);


#define ARMY_EACH(name, func)                         \
int name(int army)                                    \
{                                                     \
    u8* u = *(u8**)(lbl_804CB814 + army * 0xc);       \
    u8* next;                                         \
    while (u != NULL) {                               \
        next = *(u8**)(u + 0xe8);                     \
        func(u, 0);                                   \
        u = next;                                     \
    }                                                 \
    return 1;                                         \
}

int scriptSelectSally(void);



void sallyProcCreateIfAllowed(int v, void* parent);
void reinforceSelectCreate(char* s, void* parent);
char* disposRankNameForKind(void* x, u8 mode);
int scriptSelectSallyEx(int v);

int scriptSelectAuxiliary(char* s);

int scriptSelectAuxiliaryRank(void* x);



void fileMenuSpawnSave(void* parent);
void procDivForceSpawn(void* parent);
u8* saveSystemBlockAddress(void);
int saveSystemHeaderIsValid(void* sys);
void saveStartWriteSuspend(s8 v, void* parent);
f32 easeValue(int mode, f32 from, f32 to, f32 t, f32 d);
int scriptSaveMenu(void);

int scriptDivideForce(void);

int scriptIntplGetValue(int mode, int from, int to, int t, int d);



#if TARGET_PC
typedef struct SysFlags {
    u8 pad0[0x40];
    u32 rest : 3;
    u32 f08 : 1;
    u32 f10 : 1;
    u32 f20 : 1;
    u32 pad40 : 26;
} SysFlags;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct SysFlags {
    u8 pad0[0x40];
    u32 pad40 : 26;
    u32 f20 : 1;
    u32 f10 : 1;
    u32 f08 : 1;
    u32 rest : 3;
} SysFlags;
#endif

SysFlags* saveGameBlockAddress(void);
void mapMainGoto(int v);
void nodeTableDestroyByName(char* s);
void nodeTableDestroyByScript(void* p);
extern u8 lbl_803873C8[];
int scriptCompleteSubChapter(int mode);

u8 scriptSallyGetSurplus(void);


void deploySquaresSetByPos(void* p, s8 a, s8 b);
void deploySquaresSetFromTable(void* p, char* v);
int scriptSallySetByPos(int a, int b);

int scriptSallySetByGroup(char* v);



void deploySquaresAddByPos(void* p, s8 a, s8 b);
void deploySquaresAddFromTable(void* p, char* v);
void OSReport(const char* fmt, ...);
int scriptSallySetByGroupRank(void* x);

int scriptSallyAddByPos(int a, int b);

int scriptSallyAddByGroup(char* v);

int scriptSallyAddByGroupRank(void* x);

int scriptReport(char* s);



extern PadObj* lbl_804CB5B8;
extern u8 lbl_8038192C[0x14];
void nodeWaitButtonPress(void* proc);

int scriptWaitPressAnyKey(void);

int scriptMSEC2FRAME(int ms);

int scriptBeginFinale(void);

int scriptEndFinale(void);



#define RET_CONST(name, v) \
int name(void)             \
{                          \
    return v;              \
}









int saveHeaderIsValid(void* sys);
u32 scriptIsInheritFE8Data(void);

int scriptSetAvailableGrandOpening(void);




void scriptVmRunAndPop(void* p);
int scriptVmStatus(void);
void nodeDestroy(void* proc);
void vmcThreadUpdate(u8* proc);



#if TARGET_PC   /* a process object: Wii layout (layoutdiff.py; wstruct skips MemStream files) */
typedef struct ScriptProc {
    u8 pad0[0x30];
    u8 ctx[0xc];   /* 0x30: script context */
    int running;   /* 0x3C */
    u8 pad40[0x10];
    FE10_P32(void) self;    /* 0x50 */
    FE10_P32(void) stack;   /* 0x54 */
} ScriptProc;
#else
typedef struct ScriptProc {
    u8 pad0[0x30];
    u8 ctx[0xc];   /* 0x30: script context */
    int running;   /* 0x3C */
    u8 pad40[0x10];
    void* self;    /* 0x50 */
    void* stack;   /* 0x54 */
} ScriptProc;
#endif

void heapFreeMainTwin(void* p);
void* heapAllocMain(u32 size);
void scriptVmContextInit(void* ctx, void* stack, int n);
void scriptVmPushWord(void* ctx, void* v);
void scriptVmLoadByName(void* ctx, void* v);
extern u8 lbl_80381940[0x14];
void vmcThreadDestroy(ScriptProc* proc);

ScriptProc* scriptCreateVMCThread(void* entry);

ScriptProc* scriptCreateVMCThread1(void* entry, void* arg);


}

/* ---- from rD_8008E3B4/wip/fn_8009999C.cpp ---- */
extern "C" {
/*
 * scriptAllPush: 5 of 61 words differ, all a swap of r4/r5 (want vtable r4, zero r5). All 120
 * store orders in MemWriterInit were tried, and no order fixes this function while keeping the
 * others. Real C++ classes were much further off. Needs MemStream helpers from
 * ../fn_80098AB8.cpp.
 */
}
class MB { public: u8* base; u8* cur; u32 size; u8 owned; virtual void v0(); MB() { owned = 0; } ~MB() { if (owned) { gameHeapFree(base); base = 0; owned = 0; } } };
class MB2 : public MB { public: virtual void v0(); MB2(u8* b, u32 n) { owned = 0; base = b; cur = b; size = n; } ~MB2() {} };
extern "C" {
int scriptAllPush(void)
{
    u8* buf = (u8*)heapAllocAlignedTail(0x18000, 0x40);
    lbl_804CB618 = buf;
    MB2 s(buf, 0x18000);
    gameSnapshotWrite((MemStream*)&s);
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
    return 1;
}
}
