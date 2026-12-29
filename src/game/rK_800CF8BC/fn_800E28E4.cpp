#include "game/names.h"
/* effectCameraFramingUpdate: exact (round 25). From equiv/fn_800E28E4.cpp; the camera host is read through the hostOf() accessor both at the call and inside quakeOf, which swaps r30/r31 into place. Caveat: the camera shake copy t is declared before the quake vector and copied as three words through VW3 only to get the original stack order with a word copy; the source most likely has a plain Vec t = v. */
/* Model processes: load and release of the files behind a character model
 * (.cmp, .gs, .g, .ga, .tpl), language suffixes, event hooks in the animation. */
#include "game/rK_800CF8BC/types.h"

#pragma pool_strings on
#pragma readonly_strings on /* the pool is .rodata (lbl_80366F40) */

/* Sets the string pool at lbl_80366F40 in its original order. */
/* (the table is a parameter: a global one would be an unreferenced .bss object in the build) */
void poolOrder(const char** sPool) {
    sPool[0] = "%s%s.cmp";
    sPool[1] = "yme/";
    sPool[2] = "%s%s.gs";
    sPool[3] = "%s%s.g";
    sPool[4] = "%s%s.ga";
    sPool[5] = "%s%s.tpl";
    sPool[6] = "_J";
    sPool[7] = "_E";
    sPool[8] = "_G";
    sPool[9] = "_F";
    sPool[10] = "_S";
    sPool[11] = "_I";
    sPool[12] = "_D";
    sPool[13] = "quake";
    sPool[14] = "";
}

#if TARGET_PC
struct ModelDef {  /* model definition record (FE10Anim/Data file data: big-endian) */
    u8 pad0[4];
    FE10_BP32(const char) name; /* 0x04 */
    FE10_BE16 flags;        /* 0x08 */
    u8 padA[3];
    u8 xD;            /* 0x0D */
    u8 xE;            /* 0x0E */
    u8 xF;            /* 0x0F */
    FE10_BES16 sub10;        /* 0x10 */
    FE10_BES16 sub12;        FE10_BP32(void) snd;        /* 0x14 */
};
#else
struct ModelDef {
    u8 pad0[4];
    const char* name; /* 0x04 */
    u16 flags;        /* 0x08 */
    u8 padA[3];
    u8 xD;            /* 0x0D */
    u8 xE;            /* 0x0E */
    u8 xF;            /* 0x0F */
    s16 sub10;        /* 0x10 */
    s16 sub12;        /* 0x12 */
    void* snd;        /* 0x14 */
};
#endif
#if TARGET_PC
struct SubEntry {  /* FE10Data table record (lbl_804CB7CC, file data: big-endian) */
    u8 pad[4];
    FE10_BP32(const char) name;
};
#else
struct SubEntry {
    u8 pad[4];
    const char* name;
};
#endif
#if TARGET_PC
/* sound player object (32-bit MWCC vptr, tools/port/vconv.py scheme); sd = its sound table
   record, big-endian file data */
class Voice {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int active() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void stop(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
    struct Sd { FE10_BP32(const char) name; };
    u8 pad4[8];
    FE10_P32(Sd) sd; /* 0x0C */
};
#else
class Voice {
public:
    virtual void v08();
    virtual void v0C();
    virtual int active();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void stop(int);
#if TARGET_PC
    struct Sd { FE10_P32(const char) name; };
#else
    struct Sd { const char* name; };
#endif
    u8 pad4[8];
    Sd* sd; /* 0x0C */
};
#endif
struct WaitProc {
    u8 pad[0x30];
    int n30; /* 0x30 */
    int n34; /* 0x34 */
    int t38; /* 0x38 */
};
struct Mtx34 {
    f32 m[12];
};
#if TARGET_PC
struct AnimHost {
    u32 f0;
    u8 pad4[0xC];
    Mtx34 o10;
    u8 pad40[4];
    FE10_P32(void) o44;
    u8 pad48[0x10];
    f32 x58;
};
#else
struct AnimHost {
    u32 f0;
    u8 pad4[0xC];
    Mtx34 o10;
    u8 pad40[4];
    void* o44;
    u8 pad48[0x10];
    f32 x58;
};
#endif
struct AnimNode {
    u8 pad[0xC];
    u32 flags;
};
struct Cam {
    u8 pad[0x6C];
};
struct CamB {
    u8 pad[0x6C];
};
#if TARGET_PC
class CamH : public CamB {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08(Vec* a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08, a0); }
};
#else
class CamH : public CamB {
public:
    virtual void v08(Vec*);
};
#endif
struct Colr {
    u8 r, g, b, a;
};
struct ModelProc;
#if TARGET_PC
struct ModelData {
    FE10_P32(AnimHost) h;  /* 0x00 */
    u16 x4;       /* 0x04 */
    u16 x6;       /* 0x06 */
    s16 x8;       /* 0x08 */
    u8 padA;
    u8 xB;        /* 0x0B */
    u8 xC;        /* 0x0C */
    s8 xD;        /* 0x0D */
    u8 xE;        /* 0x0E */
    u8 xF;        /* 0x0F */
    u8 x10;       /* 0x10 */
    u8 x11;       /* 0x11 */
    u8 x12;       /* 0x12 */
    s8 x13;       /* 0x13 */
    u8 pad14[4];
    u32 flags;    /* 0x18 */
    Vec pos;      /* 0x1C */
    f32 v28[3];   /* 0x28 */
    f32 v34[3];   /* 0x34 */
    f32 rx, ry, rz; /* 0x40 */
    Vec scale;    /* 0x4C */
    Vec vel;      /* 0x58 */
    Colr col;     /* 0x64 */
    f32 m68[12];  FE10_P32(void(ModelProc*)) cb98; FE10_P32(void(ModelProc*)) cb9C; /* 0x9C */
    u32 xA0;      /* 0xA0 */
    u32 xA4[8];   FE10_P32(ModelDef) def;/* 0xC4 */
};
#else
struct ModelData {
    AnimHost* h;  /* 0x00 */
    u16 x4;       /* 0x04 */
    u16 x6;       /* 0x06 */
    s16 x8;       /* 0x08 */
    u8 padA;
    u8 xB;        /* 0x0B */
    u8 xC;        /* 0x0C */
    s8 xD;        /* 0x0D */
    u8 xE;        /* 0x0E */
    u8 xF;        /* 0x0F */
    u8 x10;       /* 0x10 */
    u8 x11;       /* 0x11 */
    u8 x12;       /* 0x12 */
    s8 x13;       /* 0x13 */
    u8 pad14[4];
    u32 flags;    /* 0x18 */
    Vec pos;      /* 0x1C */
    f32 v28[3];   /* 0x28 */
    f32 v34[3];   /* 0x34 */
    f32 rx, ry, rz; /* 0x40 */
    Vec scale;    /* 0x4C */
    Vec vel;      /* 0x58 */
    Colr col;     /* 0x64 */
    f32 m68[12];  /* 0x68 */
    void (*cb98)(ModelProc*); /* 0x98 */
    void (*cb9C)(ModelProc*); /* 0x9C */
    u32 xA0;      /* 0xA0 */
    u32 xA4[8];   /* 0xA4 */
    ModelDef* def;/* 0xC4 */
};
#endif
#if TARGET_PC
struct ModelProc {
    FE10_P32(void) cls;
    u8 pad4[0x14];
    FE10_P32(ModelProc) parent; FE10_P32(ModelProc) child;  /* 0x1C */
    u8 pad20[4];
    FE10_P32(ModelProc) next;   /* 0x24 */
    u8 pad28[8];
    FE10_P32(ModelData) d;      /* 0x30 */
};
#else
struct ModelProc {
    void* cls;
    u8 pad4[0x14];
    ModelProc* parent; /* 0x18 */
    ModelProc* child;  /* 0x1C */
    u8 pad20[4];
    ModelProc* next;   /* 0x24 */
    u8 pad28[8];
    ModelData* d;      /* 0x30 */
};
#endif
#if TARGET_PC
struct SndLoad {
    u8 pad[0x10];
    FE10_P32(void) parent;
};
#else
struct SndLoad {
    u8 pad[0x10];
    void* parent;
};
#endif
struct KeyEntry {
    u16 key;
    s16 val;
};
struct KeyList {
    u16 frame;
    u8 pad2;
    u8 n;
    KeyEntry e[1];
};

extern char lbl_803842E8[];
extern char lbl_803842F4[];
extern void* lbl_80384218[]; /* the wait process class (defined in fn_800E1E00.cpp) */
extern u32 lbl_804CB5F4;
extern u8 lbl_80384278[];
extern u8 lbl_803842C8[];
extern u8 lbl_803EC898[];

extern "C" {
Voice* soundSfxSlotGet(s8);
char* fn_80291480(const char*, const char*);
void soundRequestsFlushOne();
void nodeUnblock(void*);
int fn_80290DDC(char*, const char*, ...);
int fileTableFlagsOfName(const char*);
void* fileLoadByName(const char*, int);
void filePreloadByName(const char*, int);
void gActorMaterialsReplaceMode(void*, const char*, int);
void gActorSkeletonReplaceMode(void*, const char*, int);
void gActorClipSwapMode(void*, const char*, int);
void gActorSheetReplaceWithPaletteIndex(void*, const char*, int);
int fileTableIsLoaded(const char*);
int fileTableIsReady(const char*);
void gActorBuffersAllocate(void*);
void gActorDestroy(void*);
void fileEntryRelease(const char*);
s8 languageSlotFromSystemConfig();
char* strcpy(char*, const char*);
void fn_80291110(char*, const char*);
ModelDef* residentSymbolFind(const char*);
int effectRecordLanguageIndex(ModelDef*);
char* effectFilePathBuild(ModelDef*, char*);
void effectRecordPreload(const char*);
int gActorFindBoneByName(void*, const char*);
AnimNode* gActorBoneAt(void*, int);
Vec gActorBoneWorldPosition(void*, int);
void matrixGetTranslation(void*, Vec*);
void fn_80313484(const Vec*, const Vec*, Vec*);
f32 fn_80313508(const Vec*);
SndLoad* sceneryRootGet();
int soundRequestCountGet();
void nodeTableDestroyByScript(void*);
WaitProc* procFindByScript(void*);
void* procCreate(void*, void*);
int soundRequestExistsByName(void*);
void soundRequestAddByName(void*, int);
int soundRequestDoneByName(void*);
SubEntry* effectRecordAt(int);
CamH* cameraGetActive();
void cameraSetZoomTier(void*, int);
int gActorHasAnyEvent(void*);
int gActorHasEventId(void*, int);
int gActorEventSlotValue(void*, int);
void animEventSoundPlay(void*, f32, f32, f32);
void animEventSoundPlayVec(void*, Vec*);
void animEventPostEffectSpawn(void*, void*);
void animEventPointLightSpawn(void*, int, void*);
void animEventLightChange(void*, void*);
void animEventSlotValueCheck(void*);
void* gActorOwnerClip(void*);
int gAnimEventEntriesCopy(void*, KeyList**);
void gAnimSetTime(void*, f32);
void* gActorCreate(void*);
void procScriptGotoState(void*, int);
void gActorSetDrawPriority(void*, int);
void gAnimSetSpeed(void*, f32);
u32 randStir();
void gActorTrailRebuildFlaggedParts(void*, int);
void* spriteCreateActive(void*, void*);
void* heapAllocActive(int, const char*, int);
void effectNodeFieldsInit(ModelData*, const char*);
void waveWaterBuffersAcquire(void*);
void waveWaterSpawn(void*, void*);
void fileTableGetSize(const char*);
void waveWaterBuffersRelease(void*);
void gameHeapFree(void*);
u32 gameTimeCounterGet();
void gAnimClockAdvance(void*);
void gParticleSystemFastForward(void*);
f32 lerpFloat(f32, f32, f32, f32);
void gActorSetRgb(void*, int, int, int);
void gActorSetAlpha(void*, u8);
void gActorTrailRecordPose(void*);
void gActorPoseUpdate(void*);
void effectMatrixBuild(ModelProc*);
void effectAnimStep(ModelProc*);
void waveNormalMapBuild(void*);
void waveWaterDrawQueue(void*);
void fn_80312318(Mtx34*);
void fn_80312344(const Mtx34*, Mtx34*);
void fn_80312378(const Mtx34*, const Mtx34*, Mtx34*);
void fn_8031292C(Mtx34*, f32, f32, f32);
void fn_803128AC(Mtx34*, f32, f32, f32);
void fn_80313460(const Vec*, const Vec*, Vec*);
void fn_803134A8(const Vec*, Vec*, f32);
#if TARGET_PC
FE10_PROTO void gCameraProjectPoint(p32arg, Vec*, Vec*);
FE10_PROTO void mapNormalAtPoint(void*, struct Vec *, void *, Mtx34*, float, float);
#else
void gCameraProjectPoint(int, Vec*, Vec*);
void mapNormalAtPoint(void*, f32, f32, Mtx34*, int, int);
#endif
void matrixFromEulerDegrees(Mtx34*, int, f32, f32, f32);
int menuObjectsAnyBusy();
int widescreenFlagGet();
f32 mapHeightAt(void*, f32, f32);
Vec unitModelCentrePosition(void*);
f32 angleBetween(f32, f32, f32, f32);
f32 pointDistance2d(f32, f32, f32, f32);
int gActorHasEventId(void*, int);
int gAnimChainNextEventTime(void*, int, int);
void* fn_80076F60(const char*);

#pragma use_lmw_stmw on

void procSfxWatchEnd(WaitProc* p);

#pragma use_lmw_stmw off

void procSfxWatchUpdate(WaitProc* p);

void* entryFilesLoad(ModelDef* m, void* h);


static inline void cmpPath(char* path, ModelDef* m) {
    char name[0x40];
    fn_80290DDC(path, "%s%s.cmp", "yme/", effectFilePathBuild(m, name));
}
void effectFileEntryRelease(ModelDef* m, void* h);

int effectRecordLanguageIndex(ModelDef* m);

char* effectFilePathBuild(ModelDef* m, char* buf);

Vec effectQuakeBoneOffset(ModelProc* p);


static inline const char* subName(int k) {
    if (k >= 0) {
        SubEntry* e = effectRecordAt(k);
        if (e) return e->name;
    }
    return 0;
}

#pragma use_lmw_stmw off

int effectRecordIsLoaded(const char* s);


#if TARGET_PC
struct Lst {
    u8 pad[0x40];
    FE10_P32(void) e[1];
};
#else
struct Lst {
    u8 pad[0x40];
    void* e[1];
};
#endif
#if TARGET_PC
struct LstH {
    FE10_P32(Lst) l;
};
#else
struct LstH {
    Lst* l;
};
#endif
static inline void* lstAt(Lst* l, int i) {
    if (l) return l->e[i];
    return 0;
}
void* itemEffectRecordAt(LstH* h, int i);

void effectAnimStep(ModelProc* p);


static inline void setRx(ModelProc* p, f32 v) {
    ModelData* d;
    ModelDef* def;
    d = p->d;
    def = d->def;
    if (def && (def->flags & 0x10)) {
        u32 r = randStir();
        p->d->rx = r % 0x168;
    } else {
        d->rx = v;
    }
}
static inline void setRy(ModelProc* p, f32 v) {
    ModelData* d;
    ModelDef* def;
    d = p->d;
    def = d->def;
    if (def && (def->flags & 0x20)) {
        u32 r = randStir();
        p->d->ry = r % 0x168;
    } else {
        d->ry = v;
    }
}
static inline void setRz(ModelProc* p, f32 v) {
    ModelData* d;
    ModelDef* def;
    d = p->d;
    def = d->def;
    if (def && (def->flags & 0x40)) {
        u32 r = randStir();
        p->d->rz = r % 0x168;
    } else {
        d->rz = v;
    }
}
static inline void setPos(ModelProc* p, Vec v) {
    p->d->pos.x = v.x;
    p->d->pos.y = v.y;
    p->d->pos.z = v.z;
}
static inline void setScale(ModelProc* p, Vec v) {
    p->d->scale = v;
}
static inline void inherit(ModelProc* c, ModelProc* q) {
    c->d->flags |= q->d->flags & 0x80270F7;
    c->d->flags |= 0x20000000;
    setPos(c, q->d->pos);
    setScale(c, q->d->scale);
    setRx(c, q->d->rx);
    setRy(c, q->d->ry);
    setRz(c, q->d->rz);
    c->d->xE = q->d->xE;
    c->d->xF = q->d->xF;
    c->d->x12 = q->d->x12;
    c->d->x11 = q->d->x11;
    c->d->x13 = q->d->x13;
}
static inline void initAll(ModelProc* p, const char* name) {
    p->d = (ModelData*)heapAllocActive(0xC8, "", 0);
    effectNodeFieldsInit(p->d, name);
    setRx(p, 0.0f);
    setRy(p, 0.0f);
    setRz(p, 0.0f);
    p->d->flags |= 0x8000;
    p->d->flags |= 0x80000000;
}
static inline ModelProc* create(const char* name, void* parent) {
    ModelProc* p;
    if (!residentSymbolFind(name)) {
        return 0;
    }
    if (!parent) {
        parent = (void*)4;
    }
    p = (ModelProc*)procCreate(lbl_80384278, parent);
    initAll(p, name);
    return p;
}
static inline ModelProc* create2(const char* name, void* parent) {
    ModelProc* p;
    if (!residentSymbolFind(name)) {
        return 0;
    }
    p = (ModelProc*)spriteCreateActive(lbl_80384278, parent);
    initAll(p, name);
    return p;
}

struct Rng {
    u8 pad[0x14];
    int a;
    int b;
};
void effectSpawnForTask(ModelProc* p);


static inline ModelProc* firstModel(ModelProc* q) {
    ModelProc* c = q->child;
    while (c) {
        if (c->cls == lbl_80384278) {
            return c;
        }
        c = c->next;
    }
    return 0;
}
int procEffectTaskNoNodesLeft(ModelProc* q);

#if TARGET_PC
void effectTaskFreeBuffers(ptr32<AnimHost>* h);
#else
void effectTaskFreeBuffers(AnimHost** h);
#endif

ModelProc* effectNodeCreateByName(const char* name, void* parent);

ModelProc* effectSpawnByName(const char* name, void* parent);

ModelProc* effectNodeCreateByNameOnScreen(const char* name, void* parent);

ModelProc* effectSpawnByNameOnScreen(const char* name, void* parent);

ModelProc* effectNodeCreateByNameFlagged(const char* name, void* parent);

ModelProc* effectNodeCreateByNameKeptOnScreen(const char* name, void* parent);

int effectIsScreenSpace(ModelProc* p);


static inline int kInl(ModelProc* p, int key) {
    while (p) {
        AnimHost* h = p->d->h;
        if (h && gActorHasEventId(h, key)) {
            return 1;
        }
        p = firstModel(p);
    }
    return 0;
}
int effectNodeChainMatchesId(ModelProc* p, int key);


static inline void setCol(ModelData* d, Colr c) {
    d->col.r = c.r;
    d->col.g = c.g;
    d->col.b = c.b;
    d->col.a = c.a;
}
void effectNodeFieldsInit(ModelData* d, const char* name);

void effectSetPositionFromVec(ModelProc* p, const Vec* v);

void effectSetAngleXOrRandom(ModelProc* p, f32 v);

void effectSetAngleYOrRandom(ModelProc* p, f32 v);

void effectSetAngleZOrRandom(ModelProc* p, f32 v);


#if TARGET_PC
class VoiceH {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void kill() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void fade(int a0) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, a0); }
};
#else
class VoiceH {
public:
    virtual void v08();
    virtual void kill();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void fade(int);
};
#endif

extern int animEventTagResolve(int);
#if TARGET_PC
extern FE10_PROTO VoiceH* soundSfxObjectByName(p32arg);
#else
extern VoiceH* soundSfxObjectByName(int);
#endif

#pragma use_lmw_stmw on

void effectFadeOutStart(ModelProc* p, int n);

#pragma use_lmw_stmw off

typedef f32 f32_var; /* see fn_800E1E00.cpp: not a literal (fneg at run time) */
extern f32_var lbl_804CD91C;
void effectMatrixBuild(ModelProc* p);

void effectUpdate(ModelProc* p);

void effectSetPositionOnGround(ModelProc* p, int x, int y);


extern void effectAimComputeAngles(ModelProc*, Vec*, Vec*);

struct PosHolder {
    u8 pad[4];
    Vec pos;
};

static inline Vec holderPos(PosHolder* a) {
    return a->pos;
}
void effectAimAtPair(ModelProc* p, PosHolder* a, PosHolder* b);

void effectAimComputeAngles(ModelProc* p, Vec* a, Vec* b);


#if TARGET_PC
struct RotProc {
    u8 pad[0x30];
    FE10_P32(ModelProc) m;
    f32 ax, ay, az;
    f32 bx, by, bz;
    f32 t4C;
    f32 t50;
};
#else
struct RotProc {
    u8 pad[0x30];
    ModelProc* m;
    f32 ax, ay, az;
    f32 bx, by, bz;
    f32 t4C;
    f32 t50;
};
#endif
void effectSlideStep(RotProc* e);


static inline void spawnRot(ModelProc* p, int n, Vec b, Vec a) {
    if (n >= 0) {
        RotProc* w = (RotProc*)procCreate(lbl_803842C8, p);
        w->ax = b.x;
        w->ay = b.y;
        w->az = b.z;
        w->bx = a.x;
        w->by = a.y;
        w->bz = a.z;
        w->t4C = n;
        w->m = p;
    }
}
void effectEventTimeUpdate(ModelProc* p);

}

/* ---- from rK_800CF8BC/wip/fn_800E1E00.cpp ---- */
extern "C" {
/* Near misses from fn_800E1E00.cpp. Same declarations as that file.
 * effectRecordPreload: 17 words with the body written in place (see below it is the
 *   wrapper form, 31 words). Only m/mode/snd/base registers rotate: m should sit
 *   in r29 below the lis base (r31), but always lands in r31.
 * effectCameraFramingUpdate: 11 words in plain form, 19 with this wrapper. Outer h should be
 *   r30 and the inlined quakeOf h r29; they come out swapped. Writing quakeOf in
 *   place fixes the registers but mirrors the stack slots. */
static inline int openFile(const char* path, int mode) {
    if (fileTableFlagsOfName(path) == 0x40000) {
        return 0;
    }
    filePreloadByName(path, mode);
    return 1;
}

static inline void loadChain(ModelDef* m) {
    /*P*/
    SndLoad* l;
    WaitProc* w;
    void* snd;
    int mode;
/*E*/
    char name[0x40];
    char path[0x40];
    fn_80290DDC(path, "%s%s.cmp", "yme/", effectFilePathBuild(m, name));
    mode = 0;
    {
        u16 fl = m->flags;
        if (fl & 0x400) mode = 0x2040;
        if (fl & 0x200) mode = 0x2080;
        if (fl & 0x800) mode |= 0x200;
    }
    if (openFile(path, mode)) {
        snd = m->snd;
        if (snd) {
            l = sceneryRootGet();
            if (l && l->parent) {
                if (soundRequestCountGet() >= 0x18) {
                    nodeTableDestroyByScript(lbl_80384218);
                }
                w = procFindByScript(lbl_80384218);
                if (!w) {
                    w = (WaitProc*)procCreate(lbl_80384218, l->parent);
                }
                if (!soundRequestExistsByName(snd)) {
                    soundRequestAddByName(snd, 0x10000);
                    w->n34++;
                }
                w->n30++;
                w->t38 = 0;
            }
            {
                WaitProc* w2 = procFindByScript(lbl_80384218);
                if (w2) {
                    w2->n30--;
                    w2->t38 = 0;
                }
            }
        }
        if (subName(m->sub10)) {
            effectRecordPreload(subName(m->sub10));
        }
        if (subName(m->sub12)) {
            effectRecordPreload(subName(m->sub12));
        }
    }
}

#pragma use_lmw_stmw on
#pragma push
#pragma auto_inline off

#pragma pop
#pragma use_lmw_stmw off

static inline AnimHost* hostOf(ModelProc* p) { return p->d->h; }
static inline Vec quakeOf(ModelProc* p) {
    Vec r = {0.0f, 0.0f, 0.0f};
    AnimHost* h = hostOf(p);
    if (h) {
        int i = gActorFindBoneByName(h, "quake");
        if (i >= 0) {
            Vec a;
            Vec b;
            gActorBoneAt(h, i)->flags |= 0x08000000;
            a = gActorBoneWorldPosition(h, i);
            matrixGetTranslation(&h->o10, &b);
            fn_80313484(&a, &b, &r);
        }
    }
    return r;
}

struct VW3 { u32 a, b, c; };
static inline void quakeTick(ModelProc* p, AnimHost* h) {
    if (h) {
        Vec t;
        Vec v = quakeOf(p);
        if (fn_80313508(&v) > 0.0f) {
            CamH* c = cameraGetActive();
            if (c) {
                *(VW3*)&t = *(VW3*)&v;
                c->v08(&t);
            }
        }
        if (gActorHasAnyEvent(h)) {
            if (gActorHasEventId(h, 0xF)) {
                cameraSetZoomTier(cameraGetActive(), 0);
            }
            if (gActorHasEventId(h, 0x10)) {
                cameraSetZoomTier(cameraGetActive(), 2);
            }
        }
    }
}

void effectCameraFramingUpdate(ModelProc* p) {
    quakeTick(p, hostOf(p));
}
}
