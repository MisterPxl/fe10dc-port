#include "game/names.h"
#include "game/rD_8008E3B4/script.h"
#if TARGET_PC
#include <stdio.h>
#include <stdlib.h>
#endif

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

int scriptSFXPlay(char* name)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (lbl_804CB700 & 3) {
        return 0;
    }
    soundSfxStart(name, 0.0f);
    return 1;
}

int scriptSFXPlay3D(char* name, int x, int y, int z)
{
    Vec pos;
    Vec tmp;
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (lbl_804CB700 & 3) {
        return 0;
    }
    pos.x = 0.5f + x;
    pos.y = 0.5f + y;
    pos.z = z;
    if (z <= -1000) {
        pos.z = mapSurfaceHeightAt(lbl_803EC898, x, y);
    }
    tmp = pos;
    soundSfxStartAt(name, &tmp, 0.0f);
    return 1;
}

int scriptSFXStop(char* name)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    soundSfxStopByName(name, 0.0f);
    return 1;
}


int soundSfxCountPlaying(char* name);
void soundEnvVolumeRamp(int ch, f32 vol, f32 time);

int scriptIsSFXPlay(char* name)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (lbl_804CB700 & 3) {
        return 0;
    }
    return soundSfxCountPlaying(name);
}

#define SE_VOL(name, vol)               \
int name(int t)                         \
{                                       \
    soundEnvVolumeRamp(6, vol, t);             \
    return 1;                           \
}

SE_VOL(scriptENVQuietOn, 0.5f)
SE_VOL(scriptENVQuietOff, 1.0f)

int scriptENVSilentOn(int t)
{
    if (t < 0) {
        t = 0;
    }
    if (lbl_804CB700 & 3) {
        t = 0;
    }
    soundEnvVolumeRamp(6, 0.0f, t);
    return 1;
}

SE_VOL(scriptENVSilentOff, 1.0f)
SE_VOL(scriptENVNoisyOn, 1.2f)
SE_VOL(scriptENVNoisyOff, 1.0f)


s8 soundEnvStart(char* name, f32 v);
s8 soundEnvStartAt(char* name, Vec* pos, f32 v);

int scriptENVPlay(char* name, int v)
{
    if (!IsValidPtr(name)) {
        return -1;
    }
    if (lbl_804CB700 & 1) {
        return -1;
    }
    return soundEnvStart(name, v);
}

int scriptENVPlay3D(char* name, int x, int y, int z, int v)
{
    Vec pos;
    Vec tmp;
    if (!IsValidPtr(name)) {
        return -1;
    }
    if (lbl_804CB700 & 1) {
        return -1;
    }
    pos.x = 0.5f + x;
    pos.y = 0.5f + y;
    pos.z = z;
    if (z <= -1000) {
        pos.z = mapSurfaceHeightAt(lbl_803EC898, x, y);
    }
    tmp = pos;
    return soundEnvStartAt(name, &tmp, v);
}


SndObj* soundEnvSlotGet(s8 ch);

int scriptENVSetVol(int ch, int vol, int time)
{
    SndObj* snd;
    if (ch < 0) {
        return 0;
    }
    snd = soundEnvSlotGet(ch);
    if (snd != NULL && snd->v10() != 0) {
        snd->v38(vol / 100.0f, time);
    }
    return 1;
}

int scriptENVStop(int ch, int t)
{
    SndObj* snd;
    if (ch < 0) {
        return 0;
    }
    snd = soundEnvSlotGet(ch);
    if (snd != NULL && snd->v10() != 0) {
        snd->v24(t);
        return 1;
    }
    return 0;
}


s8 soundVoiceStart(char* name, f32 v);
void soundVoiceStopByName(char* name, f32 v);
void soundVoiceStopAll(f32 v);
int soundVoiceCountPlaying(char* name);

int scriptVOICEPlay(char* name)
{
    if (!IsValidPtr(name)) {
        return -1;
    }
    return soundVoiceStart(name, 0.0f);
}

int scriptVOICEStop(char* name)
{
    if (!IsValidPtr(name)) {
        return -1;
    }
    soundVoiceStopByName(name, 0.0f);
    return 1;
}

int scriptVOICEAllStop(int t)
{
    soundVoiceStopAll(t);
    return 1;
}

int scriptIsVOICEPlay(char* name)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (lbl_804CB700 & 3) {
        return 0;
    }
    return soundVoiceCountPlaying(name);
}


void* sceneryRootGet(void);
#if TARGET_PC
FE10_PROTO void scenerySoundsPause(void* p, p32arg);
FE10_PROTO void scenerySoundsResume(void* p, p32arg);
#else
void scenerySoundsPause(void* p, int v);
void scenerySoundsResume(void* p, int v);
#endif

int scriptMapEnvPause(int v)
{
    void* p = sceneryRootGet();
    if (p == NULL) {
        return 0;
    }
    scenerySoundsPause(p, v);
    return 1;
}

int scriptMapEnvResume(int v)
{
    void* p = sceneryRootGet();
    if (p == NULL) {
        return 0;
    }
    scenerySoundsResume(p, v);
    return 1;
}

typedef struct GameState {
    u8 pad0[0xe];
    u8 b0e;     /* 0x0E */
    u8 pad0f[2];
    u8 mode;    /* 0x11: difficulty */
} GameState;

extern u8 lbl_803CAB38[];
GameState* gameDataSettingsPtr(void* t);

u8 scriptGetRank(void)
{
    return gameDataSettingsPtr(lbl_803CAB38)->mode;
}

BOOL scriptEasy(void)
{
    return gameDataSettingsPtr(lbl_803CAB38)->mode == 3;
}

BOOL scriptNormal(void)
{
    return gameDataSettingsPtr(lbl_803CAB38)->mode == 0;
}

BOOL scriptHard(void)
{
    return gameDataSettingsPtr(lbl_803CAB38)->mode == 1;
}

BOOL scriptManiac(void)
{
    return gameDataSettingsPtr(lbl_803CAB38)->mode == 2;
}

/* Milliseconds to frames. */
int scriptMStoF(int ms)
{
    return ms / 16.666666f;
}

void moviePlayWithCaptions(void* p, int a, int b);

void procMoviePlayWithCaptions(u8* p)
{
    moviePlayWithCaptions(p + 0x30, 0, 1);
}


int movieProcIsActive(void);
extern u8 lbl_803818A8[0x14];
char* strcpy(char* dst, const char* src);

void movieWaitUpdate(void* proc)
{
    if (movieProcIsActive() == 0 || (lbl_804CB700 & 1)) {
        nodeUnblock(proc);
    }
}

int scriptMoviePlay(char* name)
{
    u8* proc;
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (lbl_804CB700 & 1) {
        return 0;
    }
    proc = (u8*)spriteCreateActive(lbl_803818A8, eventParentGet());
    strcpy((char*)(proc + 0x30), name);
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

void* movieFileNameForAspect(void* buf, const char* path);
void moviePlayWithCaptionsVolume(void* p, u8 mode, int a, int b);
void chapterNamePlayStart(void* p);

void chapterMovieStartStep(u8* proc)
{
    u8 buf[0x80];
    u8 mode = gameDataSettingsPtr(lbl_803CAB38)->b0e;
    moviePlayWithCaptionsVolume(movieFileNameForAspect(buf, lbl_80363B74 + 0x2e), mode, 0, 0); /* "Movie/chapter.thp" */
#if TARGET_PC
    chapterNamePlayStart(fe10_p32(*(u32*)(proc + 0x54)));   /* proc +0x54: 32-bit slot (lwz) */
#else
    chapterNamePlayStart(*(void**)(proc + 0x54));
#endif
}


int movieIsPlaying(void);
extern u8 lbl_803818E0[0x14];

void nodeWaitMovieDone(void* proc)
{
    if (movieIsPlaying() == 0 || (lbl_804CB700 & 1)) {
        nodeUnblock(proc);
    }
}

void procEndNop(void)
{
}

int scriptChapterMoviePlay(void* p)
{
    u8* proc;
    if (!IsValidPtr(p)) {
        return 0;
    }
    if (lbl_804CB700 & 1) {
        return 0;
    }
    proc = (u8*)spriteCreateActive(lbl_803818E0, eventParentGet());
#if TARGET_PC
    *(u32*)(proc + 0x54) = fe10_c32(p);   /* proc +0x54: 32-bit slot (stw) */
#else
    *(void**)(proc + 0x54) = p;
#endif
    setFlag1C(scriptVmGetCurrent());
    return 1;
}


/* Memory stream used for the temporary save buffer. The vtable pointer sits after the
 * data members (MWCC layout); ctor/dtor are written out by hand. */
#if TARGET_PC
typedef struct MemStream {   /* host layout of rD fn_80089AA8.cpp (memory-stream family) */
    u8* base;     /* 0x00 */
    u8* cur;      /* 0x08 */
    u32 size;     /* 0x10 */
    u32 sizeHi;   /* 0x14 */
    u8 owned;     /* 0x18 */
    void* vtbl;   /* 0x20 */
} MemStream;
#else
typedef struct MemStream {
    u8* base;     /* 0x00 */
    u8* cur;      /* 0x04 */
    u32 size;     /* 0x08 */
    u8 owned;     /* 0x0C */
    void* vtbl;   /* 0x10 */
} MemStream;
#endif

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

int scriptUnitsPush(void)
{
    MemStream s;
    u8* buf = (u8*)heapAllocAlignedTail(0x18000, 0x40);
    lbl_804CB618 = buf;
    MemWriterInit(&s, buf, 0x18000);
    unitsSaveAll(&s);
    armiesInit();
    MemStreamDtor(&s);
    return 1;
}

int scriptUnitsPushUninitialize(void)
{
    MemStream s;
    u8* buf = (u8*)heapAllocAlignedTail(0x18000, 0x40);
    lbl_804CB618 = buf;
    MemWriterInit(&s, buf, 0x18000);
    unitsSaveAll(&s);
    MemStreamDtor(&s);
    return 1;
}

int scriptUnitsPop(void)
{
    MemStream s;
    unitsStopModelsAllArmies();
    streamInitRead(&s, lbl_804CB618);
    unitsLoadAll(&s);
    scriptMapStep();
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
    heapFreeAligned(lbl_804CB618);
    lbl_804CB618 = NULL;
    MemStreamDtor(&s);
    return 1;
}

int scriptUnitsPopWithoutMap(void)
{
    MemStream s;
    unitsStopModelsAllArmies();
    streamInitRead(&s, lbl_804CB618);
    unitsLoadAll(&s);
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
    heapFreeAligned(lbl_804CB618);
    lbl_804CB618 = NULL;
    MemStreamDtor(&s);
    return 1;
}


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


int scriptAllPop(void)
{
    MemStream s;
    gameDataFlagArraysClear(lbl_803CAB38 + 0x144);
    unitsStopModelsAllArmies();
    streamInitRead(&s, lbl_804CB618);
    gameSnapshotRead(&s);
    optionsApplyAll(gameDataSettingsPtr(lbl_803CAB38));
    heapFreeAligned(lbl_804CB618);
    lbl_804CB618 = NULL;
    MemStreamDtor(&s);
    return 1;
}

int scriptUnitDispReload(void)
{
    unitsStopModelsAllArmies();
    unitsStartModelsActiveArmies();
    unitsRefreshMapPositionsActiveArmies();
    return 1;
}

int scriptUnitsInitialize(void)
{
    unitsStopModelsAllArmies();
    battleFieldsResetAll(lbl_803C8E80);
    armiesInit();
    mapUnitsAndFogRefresh(lbl_803EC898);
    return 1;
}

extern u8 lbl_803E50B0[];

u8 scriptCheck(void)
{
    return lbl_803E50B0[0xa];
}


int aiHasAttackableTarget(void* unit);
void disposJoinSpawn(void* p, s8 v);
void disposModelsPreload(void* p);
void unitModelFilesPreload(void* unit, int v);
void unitModelStart(void* unit, int v);
void unitModelStop(void* unit, int v);
void sallyProcStart(void* parent);

int scriptCheckAttackable(int id)
{
    u8* unit = GetUnit(id);
#if TARGET_PC
    if (unit == NULL || *(u32*)(unit + 0xec) == 0) {   /* unit +0xEC: 32-bit slot */
#else
    if (unit == NULL || *(void**)(unit + 0xec) == NULL) {
#endif
        return 0;
    }
    return aiHasAttackableTarget(unit);
}

int scriptJoin(void* p, int v)
{
#if TARGET_PC
    if (getenv("FE10_TRACE_DISPOS")) fprintf(stderr, "fe10: Join %p %d valid %d\n", p, v, (int)IsValidPtr(p));
#endif
    if (!IsValidPtr(p)) {
        return 0;
    }
    disposJoinSpawn(p, v);
    disposModelsPreload(p);
    return 1;
}

#if TARGET_PC
/* host: the army list head (+0 of the 0xC-byte entry) and the unit's next link (+0xE8) are
   32-bit slots (lwz/lwzx) */
#define ARMY_EACH(name, func)                         \
int name(int army)                                    \
{                                                     \
    u8* u = (u8*)fe10_p32(*(u32*)(lbl_804CB814 + army * 0xc)); \
    u8* next;                                         \
    while (u != NULL) {                               \
        next = (u8*)fe10_p32(*(u32*)(u + 0xe8));      \
        func(u, 0);                                   \
        u = next;                                     \
    }                                                 \
    return 1;                                         \
}
#else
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
#endif

ARMY_EACH(scriptDispPreLoadWholeForce, unitModelFilesPreload)
ARMY_EACH(scriptDispLoadWholeForce, unitModelStart)
ARMY_EACH(scriptDispFreeWholeForce, unitModelStop)

int scriptSelectSally(void)
{
    sallyProcStart(eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}


void sallyProcCreateIfAllowed(int v, void* parent);
void reinforceSelectCreate(char* s, void* parent);
char* disposRankNameForKind(void* x, u8 mode);

int scriptSelectSallyEx(int v)
{
    sallyProcCreateIfAllowed(v, eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptSelectAuxiliary(char* s)
{
    if (!IsValidPtr(s)) {
        return 0;
    }
    reinforceSelectCreate(s, eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptSelectAuxiliaryRank(void* x)
{
    return scriptSelectAuxiliary(disposRankNameForKind(x, gameDataSettingsPtr(lbl_803CAB38)->mode));
}


void fileMenuSpawnSave(void* parent);
void procDivForceSpawn(void* parent);
u8* saveSystemBlockAddress(void);
int saveSystemHeaderIsValid(void* sys);
void saveStartWriteSuspend(s8 v, void* parent);
f32 easeValue(int mode, f32 from, f32 to, f32 t, f32 d);

int scriptSaveMenu(void)
{
    fileMenuSpawnSave(eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptDivideForce(void)
{
    procDivForceSpawn(eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}


/* intplGetValue */
int scriptIntplGetValue(int mode, int from, int to, int t, int d)
{
    return easeValue(mode, from, to, t, d);
}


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

int scriptCompleteSubChapter(int mode)
{
    SysFlags* sf = saveGameBlockAddress();
    u8 v = 0;
    switch (mode) {
    case 1:
        v = 5;
        sf->f08 = 1;
        sf->f10 = 0;
        sf->f20 = 0;
        break;
    case 2:
        v = 6;
        sf->f08 = 0;
        sf->f10 = 1;
        sf->f20 = 0;
        break;
    case 3:
        v = 7;
        sf->f08 = 0;
        sf->f10 = 0;
        sf->f20 = 1;
        break;
    default:
        sf->f08 = 0;
        sf->f10 = 0;
        sf->f20 = 0;
        break;
    }
    lbl_803CAB38[0x9c] = v;
    mapMainGoto(2);
    nodeTableDestroyByName(lbl_80363B74 + 0x40); /* "E_BMapPlph" */
    nodeTableDestroyByScript(lbl_803873C8);
    return 1;
}

u8 scriptSallyGetSurplus(void)
{
    return lbl_803CAB38[0x9e];
}

void deploySquaresSetByPos(void* p, s8 a, s8 b);
void deploySquaresSetFromTable(void* p, char* v);

int scriptSallySetByPos(int a, int b)
{
    deploySquaresSetByPos(lbl_803CAB38, a, b);
    return 1;
}

int scriptSallySetByGroup(char* v)
{
    deploySquaresSetFromTable(lbl_803CAB38, v);
    return 1;
}


void deploySquaresAddByPos(void* p, s8 a, s8 b);
void deploySquaresAddFromTable(void* p, char* v);
void OSReport(const char* fmt, ...);

int scriptSallySetByGroupRank(void* x)
{
    deploySquaresSetFromTable(lbl_803CAB38, disposRankNameForKind(x, gameDataSettingsPtr(lbl_803CAB38)->mode));
    return 1;
}

int scriptSallyAddByPos(int a, int b)
{
    deploySquaresAddByPos(lbl_803CAB38, a, b);
    return 1;
}

int scriptSallyAddByGroup(char* v)
{
    deploySquaresAddFromTable(lbl_803CAB38, v);
    return 1;
}

int scriptSallyAddByGroupRank(void* x)
{
    deploySquaresAddFromTable(lbl_803CAB38, disposRankNameForKind(x, gameDataSettingsPtr(lbl_803CAB38)->mode));
    return 1;
}

int scriptReport(char* s)
{
    if (!IsValidPtr(s)) {
        return 0;
    }
    OSReport(s);
    return 1;
}


extern PadObj* lbl_804CB5B8;
extern u8 lbl_8038192C[0x14];

void nodeWaitButtonPress(void* proc)
{
    if (lbl_804CB5B8->getTrig() & 0xfff0) {
        nodeUnblock(proc);
    }
}

int scriptWaitPressAnyKey(void)
{
    spriteCreateActive(lbl_8038192C, eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptMSEC2FRAME(int ms)
{
    return ms / 16.666666f;
}


int scriptBeginFinale(void)
{
    lbl_804CB5B8->setMask(0xfff0);
    lbl_804CB700 |= 0x2000;
    return 1;
}

int scriptEndFinale(void)
{
    lbl_804CB5B8->resetMask(0xfff0);
    lbl_804CB700 &= ~0x2000;
    return 1;
}


#define RET_CONST(name, v) \
int name(void)             \
{                          \
    return v;              \
}

RET_CONST(scriptIsE3Version, 0)
RET_CONST(scriptIsPrivateViewVersion, 0)
RET_CONST(scriptIsShowVersion, 0)
RET_CONST(scriptIsFinalVersion, 1)
RET_CONST(scriptIsJPVersion, 0)
RET_CONST(scriptIsNOAVersion, 1)
RET_CONST(scriptIsNOEVersion, 0)

int saveHeaderIsValid(void* sys);

u32 scriptIsInheritFE8Data(void)
{
    u8* sf = (u8*)saveGameBlockAddress();
    if (saveHeaderIsValid(sf) != 0) {
        return *(u32*)(sf + 0x40) & 1;
    }
    return 0;
}

int scriptSetAvailableGrandOpening(void)
{
    *(u32*)(saveSystemBlockAddress() + 0x20) |= 0x20;
    return 1;
}

RET_CONST(scriptIsExtraTutoIn, 0)

void scriptVmRunAndPop(void* p);
#if TARGET_PC
FE10_PROTO void * scriptVmStatus(void);
#else
int scriptVmStatus(void);
#endif
void nodeDestroy(void* proc);

void vmcThreadUpdate(u8* proc)
{
    scriptVmRunAndPop(proc + 0x30);
    if (*(int*)(proc + 0x3c) == 0 || scriptVmStatus() == 0) {
        nodeDestroy(proc);
    }
}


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
#if TARGET_PC
FE10_PROTO void scriptVmContextInit(void* ctx, ptr32<const void>, p32arg);
#else
void scriptVmContextInit(void* ctx, void* stack, int n);
#endif
void scriptVmPushWord(void* ctx, void* v);
void scriptVmLoadByName(void* ctx, void* v);
extern u8 lbl_80381940[0x14];

void vmcThreadDestroy(ScriptProc* proc)
{
    if (proc->stack != NULL) {
        heapFreeMainTwin(proc->stack);
        proc->stack = NULL;
    }
}

ScriptProc* scriptCreateVMCThread(void* entry)
{
    ScriptProc* proc = (ScriptProc*)procCreate(lbl_80381940, eventParentGet());
    void* stack = heapAllocMain(0x100);
    proc->stack = stack;
    scriptVmContextInit(proc->ctx, stack, 0x40);
    proc->self = proc;
    scriptVmLoadByName(proc->ctx, entry);
    if (proc->running == 0) {
        nodeDestroy(proc);
    }
    return proc;
}

ScriptProc* scriptCreateVMCThread1(void* entry, void* arg)
{
    ScriptProc* proc = (ScriptProc*)procCreate(lbl_80381940, eventParentGet());
    void* stack = heapAllocMain(0x100);
    proc->stack = stack;
    scriptVmContextInit(proc->ctx, stack, 0x40);
    proc->self = proc;
    scriptVmPushWord(proc->ctx, arg);
    scriptVmLoadByName(proc->ctx, entry);
    if (proc->running == 0) {
        nodeDestroy(proc);
    }
    return proc;
}

}
