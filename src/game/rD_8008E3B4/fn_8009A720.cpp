#include "game/names.h"
#if TARGET_PC
#include "fe10/vcall.h"
#endif
/* Script commands and procs, 0x8009A720..0x8009CE68. */
#include "game/rD_8008E3B4/script.h"

#if TARGET_PC
class PadObj2 {   /* pad singleton lbl_804CB5B8: MWCC vptr word (FE10_SETVT in rJ fn_8007A528.cpp) */
public:
    uint32_t fe10_vt;
    u32 getTrig() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }
    void setMask(u32 m) { fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C, m); }
    void resetMask(u32 m) { fe10_vcall_vt<void>(this, this->fe10_vt, 0x90, m); }
};
#else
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
#endif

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
#if TARGET_PC
FE10_PROTO int scriptVmLoadByName(void* ctx, void* v);
#else
void scriptVmLoadByName(void* ctx, void* v);
#endif
void nodeDestroy(void* p);
extern u8 lbl_80381940[0x14];
extern u8 lbl_803CAB38[];
u8* gameDataSettingsPtr(void* p);
u32 gameTimeCounterGet(void);
void* itemSlotAttrsPtr(void* item);
void* personRecordByName(void* x);
void bondRecordAdd(void* a, void* b, int k, int v);

ScriptProc* scriptCreateVMCThread2(void* entry, void* a, void* b)
{
    ScriptProc* proc = (ScriptProc*)procCreate(lbl_80381940, eventParentGet());
    void* stack = heapAllocMain(0x100);
    proc->stack = stack;
    scriptVmContextInit(proc->ctx, stack, 0x40);
    proc->self = proc;
    scriptVmPushWord(proc->ctx, a);
    scriptVmPushWord(proc->ctx, b);
    scriptVmLoadByName(proc->ctx, entry);
    if (proc->running == 0) {
        nodeDestroy(proc);
    }
    return proc;
}

#pragma push
#pragma use_lmw_stmw on
ScriptProc* scriptCreateVMCThread3(void* entry, void* a, void* b, void* c)
{
    ScriptProc* proc = (ScriptProc*)procCreate(lbl_80381940, eventParentGet());
    void* stack = heapAllocMain(0x100);
    proc->stack = stack;
    scriptVmContextInit(proc->ctx, stack, 0x40);
    proc->self = proc;
    scriptVmPushWord(proc->ctx, a);
    scriptVmPushWord(proc->ctx, b);
    scriptVmPushWord(proc->ctx, c);
    scriptVmLoadByName(proc->ctx, entry);
    if (proc->running == 0) {
        nodeDestroy(proc);
    }
    return proc;
}

ScriptProc* scriptCreateVMCThread4(void* entry, void* a, void* b, void* c, void* d)
{
    ScriptProc* proc = (ScriptProc*)procCreate(lbl_80381940, eventParentGet());
    void* stack = heapAllocMain(0x100);
    proc->stack = stack;
    scriptVmContextInit(proc->ctx, stack, 0x40);
    proc->self = proc;
    scriptVmPushWord(proc->ctx, a);
    scriptVmPushWord(proc->ctx, b);
    scriptVmPushWord(proc->ctx, c);
    scriptVmPushWord(proc->ctx, d);
    scriptVmLoadByName(proc->ctx, entry);
    if (proc->running == 0) {
        nodeDestroy(proc);
    }
    return proc;
}
#pragma pop

int scriptKillVMCThread(void** p)
{
    if (p == NULL || p == NULL) {
        return 0;
    }
#if TARGET_PC
    if (fe10_p32(*(u32*)p) != (void*)lbl_80381940) {   /* Proc.script: 32-bit slot (lwz) */
#else
    if (*p != lbl_80381940) {
#endif
        return 0;
    }
    nodeDestroy(p);
    return 1;
}

#if TARGET_PC
int scriptCallFunctionByName(void* entry)
{
    u8 ctx[0x28];
    u8 stack[0x100];
    scriptVmContextInit(ctx, stack, 0x40);
    return scriptVmLoadByName(ctx, entry);
}
#else
void scriptCallFunctionByName(void* entry)
{
    u8 ctx[0x28];
    u8 stack[0x100];
    scriptVmContextInit(ctx, stack, 0x40);
    scriptVmLoadByName(ctx, entry);
}
#endif

#if TARGET_PC
struct BF2 { u32 rest : 30; u32 top : 2; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct BF2 { u32 top : 2; u32 rest : 30; };
#endif

int scriptSetConfig(int x, int v)
{
    switch (x) {
    case 0:
        ((BF2*)gameDataSettingsPtr(lbl_803CAB38))->top = v;
        return 1;
    default:
        return 0;
    }
}

int scriptGetConfig(int x)
{
    switch (x) {
    case 0:
        return ((BF2*)gameDataSettingsPtr(lbl_803CAB38))->top;
    default:
        return 0;
    }
}


int scriptRepairAllWeaponsWholeForce(int army)
{
#if TARGET_PC
    u8* u = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + army * 0xc)));
#else
    u8* u = *(u8**)(lbl_804CB814 + army * 0xc);
#endif
    while (u != NULL) {
#if TARGET_PC
        u8* next = ((u8*)fe10_p32(*(u32*)(u + 0xe8)));
#else
        u8* next = *(u8**)(u + 0xe8);
#endif
        u8* it = u + 0x1bc;
        int i;
        for (i = 0; i < 7; i++, it += 0x28) {
#if TARGET_PC
            if (it == NULL || ((void*)fe10_p32(*(u32*)(it))) == NULL)
#else
            if (it == NULL || *(void**)it == NULL)
#endif
            {
                break;
            }
            if (*(u32*)((u8*)itemSlotAttrsPtr(it) + 4) & 0x11) {
#if TARGET_PC
                u8* d = ((u8*)fe10_p32(*(u32*)(it)));
#else
                u8* d = *(u8**)it;
#endif
                it[4] = d != NULL ? d[0x1b] : 0;
            }
        }
        u = next;
    }
    return 1;
}

int scriptAddKizna(void* a, void* b, int v)
{
    void* x = personRecordByName(a);
    void* y = personRecordByName(b);
    if (x == NULL) {
        return 0;
    }
    if (y == NULL) {
        return 0;
    }
    if (v > 0x7f) {
        v = 0x7f;
    }
    if (v < -0x80) {
        v = -0x80;
    }
    bondRecordAdd(x, y, 1, (s8)v);
    return 1;
}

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
void* eventStartFromResident(void* cls, void* parent);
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
void* filePreloadByName(char* name, int k);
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

void* grandFinaleEventRun(void* parent)
{
    return eventStartFromResident(lbl_80364968, parent);
}

void* grandFinaleProcSpawn(void* parent)
{
    return spriteCreateActive(lbl_80381960, parent);
}

void nodeWaitButtonPressAlt(void* proc)
{
    if (lbl_804CB5B8->getTrig() & 0xFFF0) {
        nodeUnblock(proc);
    }
}

int scriptEpilogue(void)
{
    procEpilogueSpawn(eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptStaffRoll(void)
{
    procStaffRollSpawn(eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

static inline void clr54(u8* p)
{
    *(int*)(p + 0x54) = 0;
}

int scriptFinEffect(void)
{
    clr54((u8*)spriteCreateActive(lbl_803819D8, eventParentGet()));
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptWarRecord(void)
{
    warRecordCreate(eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptUnitRanking(void)
{
    unitRankingCreate(eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

/* Fixes the string pool order. */
void rD12_strpool_8009C76C(void)
{
    const char* volatile s;
    s = "ex1"; s = "ex2"; s = "%s%s";
}

void sceneModelUpdate(MovieProc* p)
{
    void* x;
    u8* a;
#if TARGET_PC
    if (p->model == NULL || ((void*)fe10_p32(*(u32*)(p->model + 0x44))) == NULL)
#else
    if (p->model == NULL || *(void**)(p->model + 0x44) == NULL)
#endif
    {
        return;
    }
    fn_80312318(p->model + 0x10);
    gAnimClockAdvance(p->model);
    gActorPoseUpdate(p->model);
    gCameraAnimEvaluate(p->model, 0);
    gLightAnimEvaluate(p->model, 0);
    p->flags &= ~1;
#if TARGET_PC
    a = ((u8*)fe10_p32(*(u32*)(p->model + 0x44)));
#else
    a = *(u8**)(p->model + 0x44);
#endif
    if (a != NULL && *(f32*)(p->model + 0x58) >= (f32)*(int*)(a + 0x18)) {
        p->flags |= 1;
    }
    if (gActorHasAnyEvent(p->model)) {
        animEventPostEffectSpawn(p->model, p);
        animEventCueEffectSpawn(p->model, p);
        animEventSoundPlay(p->model, -10000.0f, -10000.0f, -10000.0f);
        x = NULL;
        if (gActorHasEventId(p->model, 0x50)) {
            x = trailCreateFromBones(p->model, "ex1", "ex2", p);
        }
        if (x != NULL) {
            trailTintEventsApply(x, p->model);
        }
        if (gActorHasEventId(p->model, 0x51)) {
            procTraceKill();
            gActorTrailFree(p->model);
        }
    }
    if (lbl_804CB5B8->getTrig() & 0x10) {
        p->flags ^= 2;
    }
}

void sceneModelDestroy(MovieProc* p)
{
    if (sceneryRootGet()) {
        sceneryRootFree();
    }
#if TARGET_PC
    if (p->model != NULL && ((void*)fe10_p32(*(uint32_t*)(p->model + 0x44))) != NULL)
#else
    if (p->model != NULL && *(void**)(p->model + 0x44) != NULL)
#endif
    {
#if TARGET_PC
        gAnimClipClose(((void*)fe10_p32(*(u32*)(p->model + 0x44))));
#else
        gAnimClipClose(*(void**)(p->model + 0x44));
#endif
#if TARGET_PC
        *(u32*)(p->model + 0x44) = fe10_c32((const void*)(NULL));
#else
        *(void**)(p->model + 0x44) = NULL;
#endif
    }
    if (p->model != NULL) {
        gActorDestroy(p->model);
    }
    if (p->res != NULL) {
        fileTableReleaseByHandle(p->res);
    }
    p->res = NULL;
    p->model = NULL;
    p->flags = 0;
    effectsClearUnkept();
}

void scriptMovieUnblockIfRunning(void* proc)
{
    if (procFindByScript(lbl_80381A18)) {
        nodeUnblock(proc);
    }
}

int scriptScriptMovieStart(void)
{
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    lbl_804CB5B8->setMask(0xBFE0);
    lbl_804CB700 |= 0x4000;
    bMapHeapNodeSpawn(lbl_80381A18, 3);
    spriteCreateActive(lbl_80381A3C, eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

static inline void mkPath(char* buf, const char* name, const char* ext)
{
    fn_80290DDC(buf, "%s%s", name, ext);
}

int scriptScriptMovieReference(char* name)
{
    char buf[0x40];
    MovieProc* p;
    u8* q;
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    p = (MovieProc*)procFindByScript(lbl_80381A18);
    if (p != NULL) {
        fileCachePurgeMem1();
        mkPath(buf, name, ".cmp");
        p->res = fileLoadByName(buf, 0);
        p->model = gActorCreate();
        mkPath(buf, name, ".gs");
#if TARGET_PC
        *(u32*)(p->model + 0x48) = fe10_c32((const void*)(gModelResourceOpen(buf)));
#else
        *(void**)(p->model + 0x48) = gModelResourceOpen(buf);
#endif
        mkPath(buf, name, ".g");
#if TARGET_PC
        *(u32*)(p->model + 0x40) = fe10_c32((const void*)(gAnimSkeletonOpenDefault(buf)));
#else
        *(void**)(p->model + 0x40) = gAnimSkeletonOpenDefault(buf);
#endif
        mkPath(buf, name, ".tpl");
#if TARGET_PC
        *(u32*)(p->model + 0x4c) = fe10_c32((const void*)(sheetLoad(buf)));
#else
        *(void**)(p->model + 0x4c) = sheetLoad(buf);
#endif
        gActorBuffersAllocate(p->model);
        *(u32*)p->model |= 0x20;
        sceneryCreate(4);
        q = (u8*)sceneryRootGet();
        zmapLoadResources(q, 0, 0);
#if TARGET_PC
        *(u32*)(((u8*)fe10_p32(*(u32*)(q + 0x18))) + 0x7c) = fe10_c32((const void*)(p->model));
#else
        *(void**)(*(u8**)(q + 0x18) + 0x7c) = p->model;
#endif
    }
    return 1;
}

int scriptScriptMoviePlay(char* name)
{
    char buf[0x40];
    MovieProc* p;
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    p = (MovieProc*)procFindByScript(lbl_80381A18);
    if (p != NULL && p->model != NULL) {
#if TARGET_PC
        if (p->model != NULL && ((void*)fe10_p32(*(uint32_t*)(p->model + 0x44))) != NULL)
#else
        if (p->model != NULL && *(void**)(p->model + 0x44) != NULL)
#endif
        {
#if TARGET_PC
            gAnimClipClose(((void*)fe10_p32(*(u32*)(p->model + 0x44))));
#else
            gAnimClipClose(*(void**)(p->model + 0x44));
#endif
#if TARGET_PC
            *(u32*)(p->model + 0x44) = fe10_c32((const void*)(NULL));
#else
            *(void**)(p->model + 0x44) = NULL;
#endif
        }
        mkPath(buf, name, ".ga");
#if TARGET_PC
        *(u32*)(p->model + 0x44) = fe10_c32((const void*)(gAnimClipOpenDefault(buf)));
#else
        *(void**)(p->model + 0x44) = gAnimClipOpenDefault(buf);
#endif
        gAnimSetTime(p->model, 0.0f);
        fileCachePurgeMem1();
    }
    return 1;
}

int scriptScriptMoviePreLoad(char* name)
{
    char buf[0x40];
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    if (procFindByScript(lbl_80381A18)) {
        mkPath(buf, name, ".ga");
        filePreloadByName(buf, 0);
    }
    return 1;
}

int scriptScriptMovieEnd(void)
{
    void* p;
    talkWindowsTeardown();
    p = procFindByScript(lbl_80381A18);
    if (p != NULL) {
        nodeDestroy(p);
        setFlag1C(scriptVmGetCurrent());
    }
    lbl_804CB5B8->resetMask(0xFFF0);
    lbl_804CB700 &= ~0x4000;
    return 1;
}

int scriptSetTalkTick(int v0)
{
    s8 v = v0;
    *(s8*)(gameDataSettingsPtr(lbl_803CAB38) + 0x23) = v;
    return 1;
}

}
