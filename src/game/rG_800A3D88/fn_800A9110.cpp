#include "game/names.h"
#include "game/rG_800A3D88/types.h"

extern "C" {

extern u8 lbl_80382188[];
extern char lbl_803653B8[];
extern const f32 lbl_804CD318;
extern const f32 lbl_804CD328;
extern const f32 lbl_804CD32C;
extern const f32 lbl_804CD330;
extern const f32 lbl_804CD334;

void lensFlareDraw(void*);
void heapFreeMainTwin(void*);
void* procCreate(void*, void*);
int fxEntityHasModel(void*);
void sceneryClearEffectHandles(void*);
void sceneryReflectModelsClear(void*);
void sceneryReflectModelAdd(void*, void*);
void* modelChildSlotGet(void*, int);
f32 battleSetupValue(const char*);
void battleSceneLightFogChange(void*, int, int);
void soundBgmVolumeRamp(int, f32, f32);
void gSceneCaptureBufferReleaseDeferred();
void nodeTableDestroyByGroup(int);
void effectsClearUnkept();
void fxDataUnload();
void gSceneDeferredCallAdd(void (*)(), void*);
#if TARGET_PC
FE10_PROTO void gCameraSetScreenSpace(p32arg);
FE10_PROTO void gCameraResetScreenRect(p32arg);
FE10_PROTO void screenRectDrawCornerAlpha(int, int, int, int, p32arg);
#else
void gCameraSetScreenSpace(int);
void gCameraResetScreenRect(int);
void screenRectDrawCornerAlpha(int, int, int, int, int);
#endif
#if TARGET_PC
FE10_PROTO p32ret gSceneCaptureBufferGet(void);
#else
int gSceneCaptureBufferGet();
#endif
#if TARGET_PC
FE10_PROTO void screenCopyToTexture(int, int, int, int, p32arg);
#else
void screenCopyToTexture(int, int, int, int, int);
#endif
void textureRectBlurDraw(int, int, int, int, int, u8*, int, f32);
unsigned long long savedTimestampGetStub(int, int);
void* battleMapDataByName(const char*);
#if TARGET_PC
struct AnimRes { FE10_P32(void) res; };
#else
struct AnimRes { void* res; };
#endif
AnimRes* battleMapDataModelForKind(void*, int);
#if TARGET_PC
FE10_PROTO int zmapPathBuildAndPreload(void*, int, p32arg);
#else
int zmapPathBuildAndPreload(void*, int, int);
#endif

struct IVec {
    u32 x, y, z;
};

struct FVec {
    f32 x, y, z;
};

#if TARGET_PC
struct BgmProc {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    FVec m34;
    FE10_P32(void) m40;
    FE10_P32(void) m44;
    FE10_P32(void) m48;
    u8 m4c;
};
#else
struct BgmProc {
    u8 pad[0x30];
    u8 m30;
    u8 pad31[3];
    FVec m34;
    void* m40;
    void* m44;
    void* m48;
    u8 m4c;
};
#endif

void lensActorInit(BgmProc* p) {
    FVec v;
    *(u32*)&v.x = 0;
    *(u32*)&v.y = 0;
    *(u32*)&v.z = 0;
    p->m44 = NULL;
    p->m30 = 1;
    p->m40 = NULL;
    p->m48 = NULL;
    p->m34 = v;
    p->m4c = 0;
}

void lensActorUpdate(void* p) {
    lensFlareDraw(p);
}

void lensActorEnd(BgmProc* p) {
    p->m30 = 0;
    if (p->m48 != NULL) {
        heapFreeMainTwin(p->m48);
        p->m48 = NULL;
    }
}

void* procBLensActorSpawn(void* parent) {
    return procCreate(lbl_80382188, parent);
}

void battleMainFrontUpdateNop() {
}

#if TARGET_PC
struct Chan {
    u8 pad[0x30];
    FE10_P32(void) m30;
    FE10_P32(void) m34;
    u8 pad38[0x50 - 0x38];
    u32 flags;
    u8 m54;
    s8 m55;
};
#else
struct Chan {
    u8 pad[0x30];
    void* m30;
    void* m34;
    u8 pad38[0x50 - 0x38];
    u32 flags;
    u8 m54;
    s8 m55;
};
#endif

#if TARGET_PC
struct Duo {
    u8 pad[0x30];
    FE10_P32(Chan) a;
    FE10_P32(Chan) b;
    u8 pad38[4];
    FE10_P32(Chan) ch[2];
};
#else
struct Duo {
    u8 pad[0x30];
    Chan* a;
    Chan* b;
    u8 pad38[4];
    Chan* ch[2];
};
#endif

static inline Chan* DuoGet(Duo* d, int i) {
    if (i < 0) {
        return NULL;
    }
    return d->ch[i];
}

Chan* battleSceneCombatantById(Duo* d, int v) {
    for (int i = 0; i < 2; i++) {
        if (fxEntityHasModel(DuoGet(d, i)) != 0 && v == DuoGet(d, i)->m55) {
            return DuoGet(d, i);
        }
    }
    return NULL;
}

#if TARGET_PC
struct Owner50 {
    u8 pad[0x50];
    FE10_P32(void) m50;
};
#else
struct Owner50 {
    u8 pad[0x50];
    void* m50;
};
#endif

#if TARGET_PC
struct Duo2 {
    u8 pad[0x30];
    FE10_P32(Owner50) o;
    FE10_P32(Chan) c;
    u8 pad38[4];
    FE10_P32(Chan) ch[2];
};
#else
struct Duo2 {
    u8 pad[0x30];
    Owner50* o;
    Chan* c;
    u8 pad38[4];
    Chan* ch[2];
};
#endif

void battleSceneSceneryReset(Duo2* d) {
    void* g = d->o->m50;
    if (g != NULL) {
        sceneryClearEffectHandles(g);
        sceneryReflectModelsClear(g);
#if TARGET_PC
        sceneryReflectModelAdd(g, ((void*)fe10_p32(*(u32*)((u8*)d->c + 0x3C))));
#else
        sceneryReflectModelAdd(g, *(void**)((u8*)d->c + 0x3C));
#endif
        for (int i = 0; i < 2; i++) {
            sceneryReflectModelAdd(g, DuoGet((Duo*)d, i)->m30);
            for (int j = 0; j < 2; j++) {
                if (modelChildSlotGet(DuoGet((Duo*)d, i), j) != NULL) {
                    sceneryReflectModelAdd(g, ((Chan*)modelChildSlotGet(DuoGet((Duo*)d, i), j))->m34);
                }
            }
        }
    }
}

static inline void SetFade(void* p, int a, int b) {
    if (a < 0) {
        a = battleSetupValue(lbl_803653B8 + 0x6D);
    }
    if (b < 0) {
        b = battleSetupValue(lbl_803653B8 + 0x1D);
        if (a != 100) {
            b *= 2;
        }
    }
    soundBgmVolumeRamp(3, lbl_804CD328 * a, b * lbl_804CD32C);
}

void battleSceneCleanup(void* p) {
    battleSceneLightFogChange(p, 100, -1);
    SetFade(p, 100, -1);
    gSceneCaptureBufferReleaseDeferred();
    nodeTableDestroyByGroup(100);
    effectsClearUnkept();
    gSceneDeferredCallAdd(fxDataUnload, NULL);
}

void battleSceneBgmVolumeSet(void* p, int a, int b) {
    if (a < 0) {
        a = battleSetupValue(lbl_803653B8 + 0x6D);
    }
    if (b < 0) {
        b = battleSetupValue(lbl_803653B8 + 0x1D);
        if (a != 100) {
            b *= 2;
        }
    }
    soundBgmVolumeRamp(3, lbl_804CD328 * a, b * lbl_804CD32C);
}

void battleSceneCombatantsApply(Duo* d, Chan* c) {
    for (int i = 0; i < 2; i++) {
        if (fxEntityHasModel(DuoGet(d, i)) != 0) {
            DuoGet(d, i)->flags &= ~0x800000;
        }
    }
    if (c != NULL) {
        c->flags |= 0x800000;
    }
}

void screenFadeOutBehindScene(u8 a) {
    u8 col[4];
    if (savedTimestampGetStub(0, 0x80) == 0) {
        col[0] = a;
        col[1] = a;
        col[2] = a;
        col[3] = a;
        int t = gSceneCaptureBufferGet();
        gCameraSetScreenSpace(0);
        screenCopyToTexture(0, 0, 0x260, 0x1C0, t);
        textureRectBlurDraw(0, 0, 0x260, 0x1C0, 1, col, t, lbl_804CD318);
        gCameraResetScreenRect(0);
    }
}

void screenFadeQuadSceneCallback() {
    gCameraSetScreenSpace(0);
    screenRectDrawCornerAlpha(0, 0, 0x260, 0x1C0, 0);
    gCameraResetScreenRect(0);
}

#if TARGET_PC
struct Ev {
    u8 pad[0x30];
    u8 m30, m31, m32, m33, m34;
    u8 pad35[3];
    FVec m38;
    f32 m44, m48;
    u8 m4c, m4d, m4e;
    u8 pad4f;
    FE10_P32(void) m50;
    FE10_P32(void) m54;
    FE10_P32(void) m58;
};
#else
struct Ev {
    u8 pad[0x30];
    u8 m30, m31, m32, m33, m34;
    u8 pad35[3];
    FVec m38;
    f32 m44, m48;
    u8 m4c, m4d, m4e;
    u8 pad4f;
    void* m50;
    void* m54;
    void* m58;
};
#endif

void battleMapActorFieldsInit(Ev* e) {
    e->m30 = 1;
    FVec v;
    *(u32*)&v.x = 0;
    *(u32*)&v.y = 0;
    *(u32*)&v.z = 0;
    e->m50 = NULL;
    e->m58 = NULL;
    e->m54 = NULL;
    e->m33 = 0x32;
    e->m34 = 0x32;
    e->m32 = 0;
    e->m38 = v;
    e->m4d = 0;
    e->m4e = 0;
    e->m4c = 0;
    e->m44 = lbl_804CD330;
    e->m48 = lbl_804CD334;
    e->m31 = 1;
    e->m50 = NULL;
}


BOOL battleMapActorPreloadModel(Ev* e, const char* name, int i) {
    void* a = battleMapDataByName(name);
    if (a == NULL) {
        return 0;
    }
    AnimRes* r = battleMapDataModelForKind(a, i);
    if (zmapPathBuildAndPreload(r->res, e->m31, e->m4e != 0 ? 0x20 : 0x2240) == 0) {
        return 0;
    }
    return 1;
}

} // extern "C"
