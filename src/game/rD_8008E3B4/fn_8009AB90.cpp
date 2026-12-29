#include "game/names.h"
/* Round 23 (r23b), exact: scriptGetTime. From equiv/fn_8009AB90.cpp; the 16.666666f constant (lbl_804CD1FC, .sdata2)
 * is read through an extern and the call result named first, which gives fmuls f0,f1,f0. */
/* Script commands and procs, 0x8009A720..0x8009CE68. */
#include "game/rD_8008E3B4/script.h"

class PadObj2 {
public:
#define VSLOT(n) virtual void v##n();
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07)
    VSLOT(08) VSLOT(09) VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15)
    virtual u32 getTrig();             /* 0x48 */
    VSLOT(17) VSLOT(18) VSLOT(19) VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23)
    VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29) VSLOT(30) VSLOT(31)
    VSLOT(32)
    virtual void setMask(u32 mask);    /* 0x8C */
    virtual void resetMask(u32 mask);  /* 0x90 */
};

extern "C" {

extern PadObj2* lbl_804CB5B8;

#if TARGET_PC
typedef struct ScriptProc {
    u8 pad0[0x30];
    u8 ctx[0xc];   /* 0x30: script context */
    int running;   /* 0x3C */
    u8 pad40[0x10];
    FE10_P32(void) self;    FE10_P32(void) stack;   /* 0x54 */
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
void nodeDestroy(void* p);
extern u8 lbl_80381940[0x14];
extern u8 lbl_803CAB38[];
u8* gameDataSettingsPtr(void* p);
u32 gameTimeCounterGet(void);
void* itemSlotAttrsPtr(void* item);
void* personRecordByName(void* x);
void bondRecordAdd(void* a, void* b, int k, int v);
ScriptProc* scriptCreateVMCThread2(void* entry, void* a, void* b);


#pragma push
#pragma use_lmw_stmw on

ScriptProc* scriptCreateVMCThread3(void* entry, void* a, void* b, void* c);

ScriptProc* scriptCreateVMCThread4(void* entry, void* a, void* b, void* c, void* d);

#pragma pop

int scriptKillVMCThread(void** p);

void scriptCallFunctionByName(void* entry);


#if TARGET_PC
struct BF2 { u32 rest : 30; u32 top : 2; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct BF2 { u32 top : 2; u32 rest : 30; };
#endif
int scriptSetConfig(int x, int v);

int scriptGetConfig(int x);

int scriptRepairAllWeaponsWholeForce(int army);

int scriptAddKizna(void* a, void* b, int v);


#pragma pool_strings on
#if TARGET_PC
typedef struct MovieProc {
    u8 pad0[0x30];
    FE10_P32(u8) model;  FE10_P32(void) res;  /* 0x34 */
    u16 flags;  /* 0x38 */
} MovieProc;
#else
typedef struct MovieProc {
    u8 pad0[0x30];
    u8* model;  /* 0x30 */
    void* res;  /* 0x34 */
    u16 flags;  /* 0x38 */
} MovieProc;
#endif

extern u8 lbl_80364968[];
extern u8 lbl_80381960[];
extern u8 lbl_803819D8[];
extern u8 lbl_80381A18[];
extern u8 lbl_80381A3C[];
extern char lbl_803649D4[];
#if TARGET_PC
FE10_PROTO void eventStartFromResident(void* cls, void* parent);
#else
void* eventStartFromResident(void* cls, void* parent);
#endif
void nodeUnblock(void* proc);
void* procFindByScript(void* cls);
void procEpilogueSpawn(void* p);
void procStaffRollSpawn(void* p);
void warRecordCreate(void* p);
void unitRankingCreate(void* p);
void fn_80312318(void* p);
void gAnimClockAdvance(void* p);
void gActorPoseUpdate(void* p);
#if TARGET_PC
FE10_PROTO void gCameraAnimEvaluate(void* p, p32arg);
FE10_PROTO void gLightAnimEvaluate(void* p, p32arg);
#else
void gCameraAnimEvaluate(void* p, int v);
void gLightAnimEvaluate(void* p, int v);
#endif
int gActorHasAnyEvent(void* p);
void animEventPostEffectSpawn(void* m, void* p);
void animEventCueEffectSpawn(void* m, void* p);
void animEventSoundPlay(void* m, f32 x, f32 y, f32 z);
int gActorHasEventId(void* m, int k);
void* trailCreateFromBones(void* m, const char* a, const char* b, void* p);
void trailTintEventsApply(void* x, void* m);
void procTraceKill(void);
void gActorTrailFree(void* m);
void* sceneryRootGet(void);
void sceneryRootFree(void);
void gAnimClipClose(void* p);
void gActorDestroy(void* p);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void* p);
#endif
void effectsClearUnkept(void);
#if TARGET_PC
FE10_PROTO void bMapHeapNodeSpawn(void* cls, p32arg);
#else
void bMapHeapNodeSpawn(void* cls, int k);
#endif
void fileCachePurgeMem1(void);
int fn_80290DDC(char* buf, const char* fmt, ...);
void* fileLoadByName(char* name, int k);
#if TARGET_PC
FE10_PROTO void filePreloadByName(char* name, int k);
#else
void* filePreloadByName(char* name, int k);
#endif
u8* gActorCreate(void);
void* gModelResourceOpen(char* name);
void* gAnimSkeletonOpenDefault(char* name);
void* sheetLoad(char* name);
void* gAnimClipOpenDefault(char* name);
void gActorBuffersAllocate(void* m);
void sceneryCreate(int k);
void zmapLoadResources(void* p, int a, int b);
void gAnimSetTime(void* m, f32 v);
void talkWindowsTeardown(void);
void* grandFinaleEventRun(void* parent);

void* grandFinaleProcSpawn(void* parent);

void nodeWaitButtonPressAlt(void* proc);

int scriptEpilogue(void);

int scriptStaffRoll(void);


static inline void clr54(u8* p)
{
    *(int*)(p + 0x54) = 0;
}
int scriptFinEffect(void);

int scriptWarRecord(void);

int scriptUnitRanking(void);


/* Fixes the string pool order. */
void rD12_strpool_8009C76C(void)
{
    const char* volatile s;
    s = "ex1"; s = "ex2"; s = "%s%s";
}
void sceneModelUpdate(MovieProc* p);

void sceneModelDestroy(MovieProc* p);

void scriptMovieUnblockIfRunning(void* proc);

int scriptScriptMovieStart(void);


static inline void mkPath(char* buf, const char* name, const char* ext)
{
    fn_80290DDC(buf, "%s%s", name, ext);
}
int scriptScriptMovieReference(char* name);

int scriptScriptMoviePlay(char* name);

int scriptScriptMoviePreLoad(char* name);

int scriptScriptMovieEnd(void);

int scriptSetTalkTick(int v0);


}

/* ---- from build/tmp/r19hpbs/frag_dab90.cpp ---- */
extern "C" {
/* scriptGetTime (from ../fn_8009A720.cpp): 1 of 19 words: want fmuls f0,f1,f0 (same open puzzle as scriptFRAME2MSEC). Needs gameTimeCounterGet. */
extern const f32 lbl_804CD1FC;
int scriptGetTime(void)
{
    f32 v = gameTimeCounterGet();
    return (int)(v * lbl_804CD1FC);
}
}
