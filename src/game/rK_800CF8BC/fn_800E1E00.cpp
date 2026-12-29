#include "game/names.h"
/* Model processes: load and release of the files behind a character model
 * (.cmp, .gs, .g, .ga, .tpl), language suffixes, event hooks in the animation. */
#include "game/rK_800CF8BC/types.h"
#if TARGET_PC
#include "fe10/calm.h"   /* decoration at normal tempo in turbo */
#endif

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
#else
void gCameraProjectPoint(int, Vec*, Vec*);
#endif
void mapNormalAtPoint(void*, f32, f32, Mtx34*, int, int);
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
void procSfxWatchEnd(WaitProc* p) {
    /*P*/
    int i;
    Voice* v;
    int j;
    const char* s;
/*E*/
    for (i = 0; i < 16; i++) {
        v = soundSfxSlotGet(i);
        if (v && v->active() && v->sd) {
            s = v->sd->name;
            if (fn_80291480(s, lbl_803842F4) == s) {
                v->stop(0);
            }
        }
    }
    for (j = 0; j < p->n34; j++) {
        soundRequestsFlushOne();
    }
}
#pragma use_lmw_stmw off

void procSfxWatchUpdate(WaitProc* p) {
    /*P*/
    int i;
    Voice* v;
    const char* s;
    int f;
/*E*/
    if (p->n30 <= 0) {
        for (i = 0; i < 16; i++) {
            v = soundSfxSlotGet(i);
            if (v && v->active() && v->sd) {
                s = v->sd->name;
                if (fn_80291480(s, lbl_803842E8) == s) {
                    f = 1;
                    goto done;
                }
            }
        }
        f = 0;
    done:
        if (!f) {
            if ((p->t38 = p->t38 + 1) >= 0x708) {
                nodeUnblock(p);
            }
        }
    }
}

/* lbl_80384218: class of the wait process above (procSfxWatchEnd run, procSfxWatchUpdate
 * update); the TU defines it here, ahead of effectRecordLanguageIndex's jump table. */
extern "C" void procSfxWatchInit(void);
extern char lbl_80366F18[];
#if !TARGET_PC /* the port takes the data objects from the dtk split */
void* lbl_80384218[9] = {
    (void*)0x2003, lbl_80366F18, (void*)0x200F, (void*)procSfxWatchInit,
    (void*)0x2004, (void*)procSfxWatchEnd, (void*)0x201A, (void*)procSfxWatchUpdate, 0,
};
#endif

void* entryFilesLoad(ModelDef* m, void* h) {
    char path[0x40];
    char sub[0x40];
    char name[0x40];
    int mode;
    void* r;
    fn_80290DDC(path, "%s%s.cmp", "yme/", effectFilePathBuild(m, name));
    effectFilePathBuild(m, sub);
    mode = 0;
    {
        u16 fl = m->flags;
        if (fl & 0x400) mode = 0x2040;
        if (fl & 0x200) mode = 0x2080;
        if (fl & 0x800) mode |= 0x200;
    }
    if (fileTableFlagsOfName(path) == 0x40000) {
        return 0;
    }
    r = fileLoadByName(path, mode);
    fn_80290DDC(path, "%s%s.gs", "yme/", sub);
    gActorMaterialsReplaceMode(h, path, mode);
    fn_80290DDC(path, "%s%s.g", "yme/", sub);
    gActorSkeletonReplaceMode(h, path, mode);
    fn_80290DDC(path, "%s%s.ga", "yme/", sub);
    gActorClipSwapMode(h, path, mode);
    fn_80290DDC(path, "%s%s.tpl", "yme/", sub);
    if (fileTableIsLoaded(path)) {
        gActorSheetReplaceWithPaletteIndex(h, path, mode);
    }
    gActorBuffersAllocate(h);
    return r;
}

static inline void cmpPath(char* path, ModelDef* m) {
    char name[0x40];
    fn_80290DDC(path, "%s%s.cmp", "yme/", effectFilePathBuild(m, name));
}

void effectFileEntryRelease(ModelDef* m, void* h) {
    char path[0x40];
    gActorDestroy(h);
    cmpPath(path, m);
    fileEntryRelease(path);
}

int effectRecordLanguageIndex(ModelDef* m) {
    if (m->flags & 0x1000) {
        int lang;
        char buf[0x40];
        lang = (s8)languageSlotFromSystemConfig();
        strcpy(buf, m->name);
        switch (lang) {
        case 0: fn_80291110(buf, "_J"); break;
        case 1: fn_80291110(buf, "_E"); break;
        case 2: fn_80291110(buf, "_G"); break;
        case 3: fn_80291110(buf, "_F"); break;
        case 4: fn_80291110(buf, "_S"); break;
        case 5: fn_80291110(buf, "_I"); break;
        case 6: fn_80291110(buf, "_D"); break;
        }
        if (residentSymbolFind(buf)) {
            return lang;
        }
    }
    return -1;
}

char* effectFilePathBuild(ModelDef* m, char* buf) {
    strcpy(buf, m->name);
    switch (effectRecordLanguageIndex(m)) {
    case 0: fn_80291110(buf, "_J"); break;
    case 1: fn_80291110(buf, "_E"); break;
    case 2: fn_80291110(buf, "_G"); break;
    case 3: fn_80291110(buf, "_F"); break;
    case 4: fn_80291110(buf, "_S"); break;
    case 5: fn_80291110(buf, "_I"); break;
    case 6: fn_80291110(buf, "_D"); break;
    }
    return buf;
}

Vec effectQuakeBoneOffset(ModelProc* p) {
    Vec r = {0.0f, 0.0f, 0.0f};
    AnimHost* h = p->d->h;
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

static inline const char* subName(int k) {
    if (k >= 0) {
        SubEntry* e = effectRecordAt(k);
        if (e) return e->name;
    }
    return 0;
}

#pragma use_lmw_stmw off

int effectRecordIsLoaded(const char* s) {
    ModelDef* m = residentSymbolFind(s);
    char name[0x40];
    char path[0x40];
    void* snd;
    if (!m) {
        return 1;
    }
    fn_80290DDC(path, "%s%s.cmp", "yme/", effectFilePathBuild(m, name));
    if (!fileTableIsReady(path)) {
        return 0;
    }
    snd = m->snd;
    if (snd && soundRequestExistsByName(snd) && !soundRequestDoneByName(snd)) {
        return 0;
    }
    if (subName(m->sub10) && !effectRecordIsLoaded(subName(m->sub10))) {
        return 0;
    }
    if (subName(m->sub12) && !effectRecordIsLoaded(subName(m->sub12))) {
        return 0;
    }
    return 1;
}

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
void* itemEffectRecordAt(LstH* h, int i) {
    if (h) {
        Lst* l = h->l;
        if (l) return lstAt(l, i);
    }
    return 0;
}

void effectAnimStep(ModelProc* p) {
    AnimHost* h = p->d->h;
    if (gActorHasAnyEvent(h)) {
        ModelData* d = p->d;
        if (d->x12 == 0) {
            if (d->flags & 8) {
                animEventSoundPlay(h, -10000.0f, -10000.0f, -10000.0f);
            } else {
                switch (d->def->flags & 7) {
                case 0: {
                    Vec t = d->pos;
                    animEventSoundPlayVec(h, &t);
                    break;
                }
                default:
                    animEventSoundPlay(h, -10000.0f, -10000.0f, -10000.0f);
                }
            }
        }
        if (gActorHasEventId(h, 0x1C)) {
            lbl_804CB5F4 |= 1;
            p->d->flags |= 0x40000000;
        }
        if (gActorHasEventId(h, 0x1D)) {
            lbl_804CB5F4 &= ~1;
            p->d->flags &= ~0x40000000;
        }
        animEventPostEffectSpawn(h, p);
        animEventPointLightSpawn(h, p->d->xD, p);
        animEventLightChange(h, p);
        animEventSlotValueCheck(h);
        if (gActorHasEventId(h, 0x1E)) {
            int id = gActorEventSlotValue(h, 0x1E);
            KeyList* buf[0x40];
            int n = gAnimEventEntriesCopy(gActorOwnerClip(h), buf);
            KeyList** q = buf;
            int i;
            for (i = 0; i < n; q++, i++) {
                KeyEntry* e;
                KeyList* k;
                int j;
                k = *q;
                e = k->e;
                for (j = 0; j < k->n; j++, e++) {
                    if (e->key == 0x1F && e->val == (s16)id) {
                        gAnimSetTime(h, k->frame);
                        break;
                    }
                }
            }
        }
    }
}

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

void effectSpawnForTask(ModelProc* p) {
    /*P*/
    ModelProc* c;
    void* parent;
    const char* cname;
    WaitProc* w;
    SndLoad* l;
    ModelDef* def;
    void* snd;
    AnimHost* h;
    int ga;
    int gb;
/*E*/
    ModelData* d;
    char name[0x40];
    char path[0x40];
    def = p->d->def;
    h = (AnimHost*)gActorCreate(p);
    p->d->h = h;
    if (!entryFilesLoad(def, h)) {
        procScriptGotoState(p, 1);
        return;
    }
    gActorSetDrawPriority(h, (u8)p->d->x6);
    gAnimSetSpeed(h, 0.01f * p->d->def->xF);
    if (!(p->d->flags & 1)) h->f0 |= 0x10000;
    if (!(p->d->flags & 2)) h->f0 |= 0x20000;
    if (p->d->flags & 4) h->f0 |= 0x18;
    if (p->d->flags & 0x80) h->f0 |= 0x20000000;
    if (p->d->flags & 0x4000) {
        Rng* g = (Rng*)gActorOwnerClip(h);
        if (g) {
            ga = g->a;
            gb = g->b;
            {
                int v = ga + randStir() % (gb - ga);
                gAnimSetTime(h, v);
            }
        }
    }
    if (p->d->flags & 0x20000) {
        gAnimSetTime(h, -1.0f);
    }
    {
        snd = p->d->def->snd;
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
            p->d->flags |= 0x10000000;
        }
    }
    {
        ModelData* e = p->d;
        int k = e->def->xD;
        if (k) {
            e->xB = k;
            gActorTrailRebuildFlaggedParts(h, k);
        }
    }
    if (subName(p->d->def->sub10)) {
        {
            SubEntry* e;
            int k = p->d->def->sub10;
            if (k >= 0) {
                e = effectRecordAt(k);
                if (e) {
                    cname = e->name;
                    goto named;
                }
            }
            cname = 0;
        named:;
        }
        parent = p;
        if (!residentSymbolFind(cname)) {
            c = 0;
        } else {
            if (!parent) {
                parent = (void*)4;
            }
            c = (ModelProc*)procCreate(lbl_80384278, parent);
            initAll(c, cname);
        }
        if (p) {
            inherit(c, p);
        }
    }
    waveWaterBuffersAcquire(h);
    waveWaterSpawn(h, p);
    d = p->d;
    if (d->flags & 0x100000) {
        effectFilePathBuild(d->def, name);
        fn_80290DDC(path, "%s%s.gs", "yme/", name);
        if (fileTableIsLoaded(path)) fileTableGetSize(path);
        fn_80290DDC(path, "%s%s.g", "yme/", name);
        if (fileTableIsLoaded(path)) fileTableGetSize(path);
        fn_80290DDC(path, "%s%s.ga", "yme/", name);
        if (fileTableIsLoaded(path)) fileTableGetSize(path);
        fn_80290DDC(path, "%s%s.tpl", "yme/", name);
        if (fileTableIsLoaded(path)) fileTableGetSize(path);
        d = p->d;
    }
    if (d->cb98) {
        d->cb98(p);
    }
}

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

int procEffectTaskNoNodesLeft(ModelProc* q) {
    if (firstModel(q)) {
        return 0;
    }
    return 1;
}

#if TARGET_PC
void effectTaskFreeBuffers(ptr32<AnimHost>* h) { /* host: the object's first word is a 32-bit slot */
#else
void effectTaskFreeBuffers(AnimHost** h) {
#endif
    if (*h) {
        waveWaterBuffersRelease(*h);
        effectFileEntryRelease(((ModelData*)h)->def, *h);
    }
    gameHeapFree(h);
}

ModelProc* effectNodeCreateByName(const char* name, void* parent) {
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

ModelProc* effectSpawnByName(const char* name, void* parent) {
    ModelProc* p;
    if (!residentSymbolFind(name)) {
        return 0;
    }
    p = (ModelProc*)spriteCreateActive(lbl_80384278, parent);
    initAll(p, name);
    return p;
}

ModelProc* effectNodeCreateByNameOnScreen(const char* name, void* parent) {
    ModelProc* p;
    if (!residentSymbolFind(name)) {
        return 0;
    }
    p = create(name, parent);
    p->d->x8 = 0xC8;
    p->d->flags |= 8;
    return p;
}

ModelProc* effectSpawnByNameOnScreen(const char* name, void* parent) {
    ModelProc* p;
    if (!residentSymbolFind(name)) {
        return 0;
    }
    p = create2(name, parent);
    p->d->x8 = 0xC8;
    p->d->flags |= 8;
    return p;
}

ModelProc* effectNodeCreateByNameFlagged(const char* name, void* parent) {
    ModelProc* p = create(name, parent);
    if (p) {
        p->d->flags |= 0x08000000;
    }
    return p;
}

ModelProc* effectNodeCreateByNameKeptOnScreen(const char* name, void* parent) {
    ModelProc* p = effectNodeCreateByNameFlagged(name, parent);
    if (p) {
        p->d->x8 = 0xC8;
        p->d->flags |= 8;
    }
    return p;
}

int effectIsScreenSpace(ModelProc* p) {
    ModelDef* def;
    ModelData* d;
    d = p->d;
    def = d->def;
    if (def) {
        if (d->flags & 8) {
            return 1;
        }
        switch (def->flags & 7) {
        case 3:
        case 4:
        case 5:
        case 6:
            return 1;
        }
    }
    return 0;
}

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
int effectNodeChainMatchesId(ModelProc* p, int key) { return kInl(p, key); }

static inline void setCol(ModelData* d, Colr c) {
    d->col.r = c.r;
    d->col.g = c.g;
    d->col.b = c.b;
    d->col.a = c.a;
}

void effectNodeFieldsInit(ModelData* d, const char* name) {
    d->pos.x = 0.0f;
    d->pos.y = 0.0f;
    d->pos.z = 0.0f;
    d->v28[0] = 0.0f;
    d->v28[1] = 0.0f;
    d->v28[2] = 0.0f;
    d->v34[0] = 0.0f;
    d->v34[1] = 0.0f;
    d->v34[2] = 0.0f;
    d->rx = 0.0f;
    d->ry = 0.0f;
    d->rz = 0.0f;
    d->xE = 1;
    d->scale.x = 1.0f;
    d->scale.y = 1.0f;
    d->scale.z = 1.0f;
    d->vel.x = 0.0f;
    d->vel.y = 0.0f;
    d->vel.z = 0.0f;
    d->xB = 0;
    d->x4 = 0;
    d->x12 = 0;
    d->x11 = 0;
    d->x13 = 0;
    d->cb98 = 0;
    d->cb9C = 0;
    d->xA0 = 0;
    d->h = 0;
    d->x10 = 0xFF;
    d->xF = 0x64;
    { Colr c0 = {0x80, 0x80, 0x80, 0xFF}; setCol(d, c0); } /* template lbl_804CD8F8 */
    d->def = residentSymbolFind(name);
    d->flags = 0;
    d->x8 = 0x320;
    d->x6 = 0x98;
    d->xD = 2;
    fn_80312318((Mtx34*)d->m68);
    d->xA4[0] = 0;
    d->xA4[1] = 0;
    d->xA4[2] = 0;
    d->xA4[3] = 0;
    d->xA4[4] = 0;
    d->xA4[5] = 0;
    d->xA4[6] = 0;
    d->xA4[7] = 0;
    d->xC = 0;
}

void effectSetPositionFromVec(ModelProc* p, const Vec* v) {
    p->d->pos.x = v->x;
    p->d->pos.y = v->y;
    p->d->pos.z = v->z;
}

void effectSetAngleXOrRandom(ModelProc* p, f32 v) {
    setRx(p, v);
}

void effectSetAngleYOrRandom(ModelProc* p, f32 v) {
    setRy(p, v);
}

void effectSetAngleZOrRandom(ModelProc* p, f32 v) {
    setRz(p, v);
}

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
void effectFadeOutStart(ModelProc* p, int n) {
    /*P*/
    int c;
    KeyList** q;
    int ofs;
    int i;
    int j;
    VoiceH* v;
/*E*/
    if (n < 0) {
        n = 0x3C;
    }
    {
        AnimHost* h = p->d->h;
        p->d->x12 = n;
        p->d->x11 = n;
        p->d->x13 = -1;
        if (h) {
            KeyList* buf[0x40];
            c = gAnimEventEntriesCopy(h->o44, buf);
            q = buf;
            for (i = 0; i < c; q++, i++) {
                j = 0;
                ofs = 0;
                for (; j < (*q)->n; ofs += 4, j++) {
                    int s = animEventTagResolve(*(u16*)((u8*)*q + ofs + 4));
                    if (s) {
                        v = soundSfxObjectByName(s);
                        if (v) {
                            v->fade(1000);
                            v->kill();
                        }
                    }
                }
            }
        }
    }
}
#pragma use_lmw_stmw off

/* 94.0f, negated at run time (lfs + fneg): a variable, not a literal (as a
 * literal the compiler folds -94.0f). The typedef keeps the build's literal
 * rewrite (rw=) away from it. */
typedef f32 f32_var;
extern f32_var lbl_804CD91C;

void effectMatrixBuild(ModelProc* p) {
    Mtx34 ms;
    Mtx34 mr;
    Mtx34 mt;
    Mtx34 mo;
    Mtx34 mq;
    Vec pos = p->d->pos;
    Vec vel = p->d->vel;
    AnimHost* h = p->d->h;
    Vec sc = p->d->scale;
    Vec rot = {0.0f, 0.0f, 0.0f};
    if (p->d->flags & 0x10000) {
        fn_80312344((Mtx34*)p->d->m68, &h->o10);
        return;
    }
    if (fn_80313508(&vel) > 0.0f) {
        fn_80313460(&pos, &vel, &pos);
        setPos(p, pos);
    }
    fn_80312318(&mr);
    fn_80312318(&mo);
    if (p->d->flags & 8) {
        sc.x *= 152.0f;
        sc.y *= -149.33333f;
        pos.z = p->d->x8;
        rot.z = p->d->rz;
    } else {
        switch (p->d->def->flags & 7) {
        case 1:
        case 2:
            sc.x *= 152.0f;
            sc.y *= -149.33333f;
            gCameraProjectPoint(0, &pos, &pos);
            pos.z = p->d->x8;
            rot.z = p->d->rz;
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            sc.x *= 152.0f;
            sc.y *= -149.33333f;
            pos.x = 304.0f;
            pos.y = 224.0f;
            pos.z = p->d->x8;
            rot.z = p->d->rz;
            break;
        case 0: {
            struct Cm { u8 pad[0xB1]; u8 xB1; u8 padB2[0x32]; Mtx34 mE4; };
            Cm* c = (Cm*)sceneryRootGet();
            if (c) {
                switch (c->xB1) {
                case 0:
                    fn_80312344(&c->mE4, &mo);
                    fn_803134A8(&sc, &sc, 0.1f);
                    if (p->d->flags & 0x40) {
                        mapNormalAtPoint(lbl_803EC898, pos.x, pos.y, &mr, 1, 0);
                        fn_80312378(&mr, &mo, &mo);
                    }
                }
            }
            {
                ModelData* d = p->d;
                f32 a, b, c;
                a = d->rx;
                b = d->ry;
                c = d->rz;
                rot.x = a;
                rot.y = b;
                rot.z = c;
            }
            break;
        }
        }
    }
    fn_803134A8(&sc, &sc, 0.01f * p->d->def->xE);
    fn_8031292C(&ms, sc.x, sc.y, sc.z);
    matrixFromEulerDegrees(&mr, p->d->xE, rot.x, rot.y, rot.z);
    fn_803128AC(&mt, pos.x, pos.y, pos.z);
    if (widescreenFlagGet()) {
        switch (p->d->def->flags & 7) {
        case 2:
        case 5:
            fn_8031292C(&mo, 0.75000006f, 1.0f, 1.0f);
            break;
        case 4:
            fn_803128AC(&mq, 304.0f, 0.0f, 0.0f);
            fn_8031292C(&mo, 0.75000006f, 1.0f, 1.0f);
            fn_80312378(&mo, &mq, &mo);
            fn_803128AC(&mq, -304.0f, 0.0f, 0.0f);
            fn_80312378(&mq, &mo, &mo);
            if (menuObjectsAnyBusy()) {
                fn_803128AC(&mq, lbl_804CD91C, 0.0f, 0.0f);
                fn_80312378(&mq, &mo, &mo);
            }
            break;
        case 6:
            fn_803128AC(&mq, -304.0f, 0.0f, 0.0f);
            fn_8031292C(&mo, 0.75000006f, 1.0f, 1.0f);
            fn_80312378(&mo, &mq, &mo);
            fn_803128AC(&mq, 304.0f, 0.0f, 0.0f);
            fn_80312378(&mq, &mo, &mo);
            if (menuObjectsAnyBusy()) {
                fn_803128AC(&mq, -lbl_804CD91C, 0.0f, 0.0f);
                fn_80312378(&mq, &mo, &mo);
            }
            break;
        }
    }
    fn_80312378((Mtx34*)p->d->m68, &ms, &mq);
    fn_80312378(&mr, &mq, &mq);
    fn_80312378(&mo, &mq, &mq);
    fn_80312378(&mt, &mq, &h->o10);
}

/* defined here: after effectMatrixBuild's literals, before effectUpdate's */
#if !TARGET_PC /* the port takes the data objects from the dtk split */
__declspec(section ".sdata2") f32_var lbl_804CD91C = 94.0f;
#endif

void effectUpdate(ModelProc* p) {
    /*P*/
    ModelProc* q;
    AnimHost* h;
    int n;
    int cur;
    int dt;
    int die;
    Rng* g;
/*E*/
    h = p->d->h;
    die = 0;
    if (h) {
        ModelData* d = p->d;
        int s = d->xF;
        if (s != 100) {
            gAnimSetSpeed(h, 0.01f * d->def->xF * s / 100.0f);
        }
        if (((const ModelData*)p->d)->flags & 0x1000) {
            g = (Rng*)gActorOwnerClip(h);
            int m = g->b - g->a;
#if TARGET_PC
            int v = g->a + (u32)fe10_calm_frames() % m;
#else
            int v = g->a + gameTimeCounterGet() % m;
#endif
            gAnimSetTime(h, v);
        }
        {
            u32 f = p->d->flags;
            if ((f & 0x80000800) == 0) {
#if TARGET_PC
                if (f & 4) fe10_calm_step(h);   /* runs until it is removed (menu orb, glows), nothing waits for its end */
                else gAnimClockAdvance(h);
#else
                gAnimClockAdvance(h);
#endif
            }
        }
        if (p->d->cb9C) {
            p->d->cb9C(p);
        }
        if (((const ModelData*)p->d)->flags & 0x20000000) {
            q = p->parent;
            if (q) {
                inherit(p, q);
            }
        }
        effectMatrixBuild(p);
        {
            u32 f = p->d->flags;
            if ((f & 0x2000) && (f & 0x80000000)) {
                gParticleSystemFastForward(h);
            }
        }
        {
            ModelData* e = p->d;
            int a;
            n = e->x12;
            a = e->x10;
            if (n) {
                dt = e->x13;
                cur = e->x11;
                cur += dt;
                e->x11 = cur;
                if (dt < 0 && cur <= 0) {
                    die = 1;
                }
                if (dt > 0 && cur >= n) {
                    p->d->x12 = 0;
                }
                a = lerpFloat(0.0f, a, n, cur);
            }
            {
                Colr c = p->d->col;
                gActorSetRgb(h, c.r, c.g, c.b);
                gActorSetAlpha(h, c.a * a / 255);
            }
        }
        gActorTrailRecordPose(h);
        gActorPoseUpdate(h);
        effectAnimStep(p);
        waveNormalMapBuild(h);
        waveWaterDrawQueue(h);
        if (h->f0 & 2) {
            ModelData* e = p->d;
            if (!(e->flags & 0x804)) {
                if ((s8)e->xB > 0) {
                    e->xB--;
                } else {
                    die = 1;
                }
            }
        }
        p->d->flags &= 0x7FFFFFFF;
        if (die) {
            ModelData* e = p->d;
            if (((const ModelData*)e)->flags & 0x40000) {
                e->flags |= 0x10;
                gAnimSetTime(h, 0.0f);
            } else {
                nodeUnblock(p);
            }
        }
    }
}

void effectSetPositionOnGround(ModelProc* p, int x, int y) {
    f32 z = mapHeightAt(lbl_803EC898, x, y);
    p->d->pos.x = 0.5f + x;
    p->d->pos.y = 0.5f + y;
    p->d->pos.z = z;
}

extern void effectAimComputeAngles(ModelProc*, Vec*, Vec*);

struct PosHolder {
    u8 pad[4];
    Vec pos;
};

static inline Vec holderPos(PosHolder* a) {
    return a->pos;
}

void effectAimAtPair(ModelProc* p, PosHolder* a, PosHolder* b) {
    Vec* pa = 0;
    Vec* pb = 0;
    Vec va;
    Vec vb;
    if (a) {
        if (p->d->def->flags & 0x80) {
            va = holderPos(a);
        } else {
            va = unitModelCentrePosition(a);
        }
        pa = &va;
    }
    if (b) {
        if (p->d->def->flags & 0x80) {
            vb = holderPos(b);
        } else {
            vb = unitModelCentrePosition(b);
        }
        pb = &vb;
    }
    effectAimComputeAngles(p, pa, pb);
}

void effectAimComputeAngles(ModelProc* p, Vec* a, Vec* b) {
    Vec* q = b;
    switch (p->d->def->flags & 8) {
    case 0:
        if (b) {
            q = b;
        }
        break;
    case 8:
        if (a) {
            q = a;
        }
        break;
    }
    if (q) {
        f32 x, y, z;
        z = q->z;
        y = q->y;
        x = q->x;
        p->d->pos.x = x;
        p->d->pos.y = y;
        p->d->pos.z = z;
    }
    if (a && b) {
        setRy(p, angleBetween(a->x, a->y, b->x, b->y));
        if (p->d->def->flags & 0x100) {
            setRx(p, angleBetween(a->z, 0.0f, b->z, pointDistance2d(a->x, a->y, b->x, b->y)));
        }
    }
}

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

void effectSlideStep(RotProc* e) {
    f32 x;
    f32 y;
    f32 z;
    e->t50 += 1.0f;
    x = lerpFloat(e->ax, e->bx, e->t4C, e->t50);
    y = lerpFloat(e->ay, e->by, e->t4C, e->t50);
    z = lerpFloat(e->az, e->bz, e->t4C, e->t50);
    {
        ModelProc* m = e->m;
        m->d->pos.x = x;
        m->d->pos.y = y;
        m->d->pos.z = z;
    }
    if (e->t50 >= e->t4C) {
        nodeUnblock(e);
    }
}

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

void effectEventTimeUpdate(ModelProc* p) {
    AnimHost* h = p->d->h;
    if (h) {
        int k = gAnimChainNextEventTime(h, (int)h->x58, 0x13);
        if (k >= 0) {
            spawnRot(p, (f32)k - h->x58, *(Vec*)p->d->v28, *(Vec*)p->d->v34);
        }
    }
}
}
