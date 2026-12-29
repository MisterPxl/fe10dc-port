#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 held() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } /* +0x48 */
};
#else
class Pad {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual u32 held(); /* +0x48 */
};
#endif

#if TARGET_PC
class Snd {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int isOk() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void fade(f32 a, f32 b) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, a, b); } /* +0x38 */
};
#else
class Snd {
public:
    virtual void v08(); virtual void v0C();
    virtual int isOk(); /* +0x10 */
    virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20();
    virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30();
    virtual void v34();
    virtual void fade(f32 a, f32 b); /* +0x38 */
};
#endif

/* class change / level up screen: per-unit stat display, 0x14C bytes */
#if TARGET_PC
typedef struct UData {
    u32 x0, x4, x8, xC; /* 0x00 */
    u32 mode;      FE10_P32(u8) unit;      FE10_P32(void) res;     /* 0x18 */
    u8 stat[11];   /* 0x1C */
    u8 diff[10];   /* 0x27 */
    u8 pad31[3];
    f32 scale[10]; /* 0x34 */
    u32 x5C, x60, x64;
    u8 x68;
    u8 pad69[3];
    u32 x6C;       /* 0x6C */
    u8 buf[0xC8];  /* 0x70 */
    f32 x138;      /* 0x138 */
    u32 x13C;      /* 0x13C */
    u8 x140;       /* 0x140 */
    u8 pad141[3];
    FE10_P32(void) x144;    FE10_P32(void) x148;    /* 0x148 */
} UData;
#else
typedef struct UData {
    u32 x0, x4, x8, xC; /* 0x00 */
    u32 mode;      /* 0x10 */
    u8* unit;      /* 0x14 */
    void* res;     /* 0x18 */
    u8 stat[11];   /* 0x1C */
    u8 diff[10];   /* 0x27 */
    u8 pad31[3];
    f32 scale[10]; /* 0x34 */
    u32 x5C, x60, x64;
    u8 x68;
    u8 pad69[3];
    u32 x6C;       /* 0x6C */
    u8 buf[0xC8];  /* 0x70 */
    f32 x138;      /* 0x138 */
    u32 x13C;      /* 0x13C */
    u8 x140;       /* 0x140 */
    u8 pad141[3];
    void* x144;    /* 0x144 */
    void* x148;    /* 0x148 */
} UData;
#endif

#if TARGET_PC
typedef struct UProc {
    u8 pad[0x30];
    FE10_P32(UData) d; /* 0x30 */
} UProc;
#else
typedef struct UProc {
    u8 pad[0x30];
    UData* d; /* 0x30 */
} UProc;
#endif

typedef struct BsDiff {
    u8 pad[0xC];
    u8 v[10];
    u8 pad16[2];
} BsDiff;

#if TARGET_PC
typedef struct UNode {
    u8 pad[8];
    s16 x8;
    u8 padA[0x9C - 0xA];
    FE10_P32(void) cb; /* 0x9C */
} UNode;
#else
typedef struct UNode {
    u8 pad[8];
    s16 x8;
    u8 padA[0x9C - 0xA];
    void* cb; /* 0x9C */
} UNode;
#endif

#if TARGET_PC
typedef struct UModel {
    u8 pad[0x30];
    FE10_P32(UNode) node;
} UModel;
#else
typedef struct UModel {
    u8 pad[0x30];
    UNode* node;
} UModel;
#endif

extern char lbl_8036D360[];
extern Pad* lbl_804CB5B8;
extern u8 lbl_80388F9C[];
extern u8 lbl_80388FD8[];
extern void memset(void* p, int v, u32 n);
extern void pathBuildLanguage(const char* a, const char* b, char* out);
extern void filePreloadByName(const char* path, int a);
extern u8 unitBaseMaxHp(void* u);
extern u8 unitBaseStrength(void* u);
extern u8 unitBaseMagic(void* u);
extern u8 unitBaseSkill(void* u);
extern u8 unitBaseSpeed(void* u);
extern u8 unitBaseLuck(void* u);
extern u8 unitBaseDefense(void* u);
extern u8 unitBaseResistance(void* u);
extern u8 unitWeightBase(void* u);
extern u8 unitBaseMovementClamped(void* u);
extern void levelUpInfoFill(BsDiff* out);
extern void* battleFindPlayerSideUnit(void);
extern void* unitPortraitNameByPerson(void* u);
extern void* faceIdDummy(void* a);
extern void faceFilePreloadForKey(void* a, int b);
extern int battleSeqProcExists(void);
extern int fileTableIsReady(const char* path);
extern int faceImageNameBuild(void* a);
extern void tplLoadAndBind(void* res, const char* path);
extern void* portraitCardCreate(void* a, int b);
extern void nodeUnblock(void* p);
extern void effectRecordPreload(const char* s);
extern void effectFadeOutStart(void* p, int a);
extern UModel* effectSpawnByNameOnScreen(const char* s, void* parent);
extern void effectSetPosition(UModel* m, f32 x, f32 y, f32 z);
extern void soundSfxStart(const char* s, f32 v);
extern Snd* soundBgmSlotGet(int id);
extern void levelUpWindowUpdate(UProc* p);
extern void faceReleaseAlt(void* p);
extern void tplRelease(void* p);
extern void gameHeapFree(void* p);
extern void* heapAllocActive(u32 size, const char* tag, int arg);
extern UProc* spriteCreateActive(void* cls, void* parent);
extern void fn_803080DC(int a, int b, int c, int d);

void levelUpWindowCreate(UData* d) {
    char path[0x60];
    BsDiff diff;
    u8* unit = d->unit;
    d->x0 = 0;
    d->x4 = 0;
    d->x8 = 0;
    d->xC = 0;
    d->x68 = 0;
    d->x13C = *(u32*)(unit + 0xF0);
    d->x138 = 1.0f;
    d->x6C = 0;
    memset(d->buf, 0, 0xC8);
    pathBuildLanguage(lbl_8036D360, lbl_8036D360 + 0x13, path);
    filePreloadByName(path, 0);
    d->stat[0] = unit[0xFE];
    d->stat[1] = unitBaseMaxHp(unit);
    d->stat[2] = unitBaseStrength(unit);
    d->stat[3] = unitBaseMagic(unit);
    d->stat[4] = unitBaseSkill(unit);
    d->stat[5] = unitBaseSpeed(unit);
    d->stat[6] = unitBaseLuck(unit);
    d->stat[7] = unitBaseDefense(unit);
    d->stat[8] = unitBaseResistance(unit);
    d->stat[9] = unitWeightBase(unit);
    d->stat[10] = unitBaseMovementClamped(unit);
    levelUpInfoFill(&diff);
    d->diff[0] = diff.v[0];
    d->diff[1] = diff.v[1];
    d->diff[2] = diff.v[2];
    d->diff[3] = diff.v[3];
    d->diff[4] = diff.v[4];
    d->diff[5] = diff.v[5];
    d->diff[6] = diff.v[6];
    d->diff[7] = diff.v[7];
    d->diff[8] = diff.v[8];
    d->diff[9] = diff.v[9];
    d->scale[0] = 1.0f;
    d->scale[1] = 1.0f;
    d->scale[2] = 1.0f;
    d->scale[3] = 1.0f;
    d->scale[4] = 1.0f;
    d->scale[5] = 1.0f;
    d->scale[6] = 1.0f;
    d->scale[7] = 1.0f;
    d->scale[8] = 1.0f;
    d->scale[9] = 1.0f;
    d->x5C = 0;
    d->x60 = 0;
    d->x64 = 0;
    if (battleFindPlayerSideUnit() != NULL) {
        d->x144 = unitPortraitNameByPerson(battleFindPlayerSideUnit());
    } else {
        d->x144 = unitPortraitNameByPerson(d->unit);
    }
    faceFilePreloadForKey(faceIdDummy(d->x144), 0);
    if (battleSeqProcExists() != 0) {
        d->x140 = 3;
    } else {
        d->x140 = 0;
    }
}

void levelUpWindowLoadSheet(UProc* p) {
    UData* d = p->d;
    char path[0x60];
    pathBuildLanguage(lbl_8036D360, lbl_8036D360 + 0x13, path);
    if (fileTableIsReady(path) != 0) {
        if (faceImageNameBuild(faceIdDummy(d->x144)) != 0) {
            tplLoadAndBind(&d->res, path);
            d->x148 = portraitCardCreate(d->x144, 0);
            nodeUnblock(p);
        }
    }
}

void levelUpEffectsPreload(void) {
    char* s = lbl_8036D360;
    effectRecordPreload(s + 0x6C);
    effectRecordPreload(s + 0x3D);
    effectRecordPreload(s + 0x5E);
}

void levelUpEffectsFadeOutOnInput(UProc* m) {
    if (lbl_804CB5B8->held() & 0xFFF0) {
        effectFadeOutStart(m, -1);
        ((UNode*)m->d)->cb = NULL;
    }
}

void procLevelUpStart(UProc* p) {
    UData* d = p->d;
    UModel* m;
    levelUpWindowCreate(d);
    m = effectSpawnByNameOnScreen(lbl_8036D360 + 0x6C, p);
    effectSetPosition(m, 304.0f, 224.0f, 0.0f);
    m->node->x8 = 10;
    m->node->cb = (void*)levelUpEffectsFadeOutOnInput;
    soundSfxStart(lbl_8036D360 + 0x78, 0.0f);
    {
        Snd* snd = soundBgmSlotGet((s8)d->x140);
        if (snd != NULL && snd->isOk() != 0) {
            snd->fade(0.5f, 50.0f);
        }
    }
    d->res = NULL;
}

void procLevelUpUpdate(UProc* p) {
    levelUpWindowUpdate(p);
}

void procLevelUpDtor(UProc* p) {
    UData* d = p->d;
    Snd* snd = soundBgmSlotGet((s8)d->x140);
    if (snd != NULL && snd->isOk() != 0) {
        snd->fade(1.0f, 1000.0f);
    }
    if (d->x148 != NULL) {
        faceReleaseAlt(d->x148);
    }
    if (d->res != NULL) {
        tplRelease(&d->res);
    }
    gameHeapFree(d);
}

void procClsChgStep(UProc* p) {
    UData* d = p->d;
    levelUpWindowCreate(d);
    d->res = NULL;
}

void procClsChgUpdate(UProc* p) {
    levelUpWindowUpdate(p);
}

void procClsChgDtor(UProc* p) {
    UData* d = p->d;
    if (d->x148 != NULL) {
        faceReleaseAlt(d->x148);
    }
    if (d->res != NULL) {
        tplRelease(&d->res);
    }
    gameHeapFree(d);
}

void levelUpNodeCreate(void* unit, void* parent) {
    UProc* p = spriteCreateActive(lbl_80388F9C, parent);
    p->d = (UData*)heapAllocActive(0x14C, lbl_8036D360 + 0x89, 0);
    p->d->unit = (u8*)unit;
    p->d->mode = 0;
}

void classChangeNodeCreateKind1(void* unit, void* parent) {
    UProc* p = spriteCreateActive(lbl_80388FD8, parent);
    p->d = (UData*)heapAllocActive(0x14C, lbl_8036D360 + 0x89, 0);
    p->d->unit = (u8*)unit;
    p->d->mode = 1;
}

void classChangeNodeCreateKind2(void* unit, void* parent) {
    UProc* p = spriteCreateActive(lbl_80388FD8, parent);
    p->d = (UData*)heapAllocActive(0x14C, lbl_8036D360 + 0x89, 0);
    p->d->unit = (u8*)unit;
    p->d->mode = 2;
}

void movieRoomScissorSetRect(void* unused, s16* r) {
    fn_803080DC(r[0], r[1], r[2], r[3]);
}

}
