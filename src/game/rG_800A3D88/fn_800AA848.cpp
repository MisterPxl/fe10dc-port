#include "game/names.h"
#include "game/rG_800A3D88/types.h"

extern "C" {

extern u8 lbl_804CB834;
extern const f32 lbl_804CD330;
extern const f32 lbl_804CD348;
extern const f32 lbl_804CD350;
extern u8 lbl_803821F8[];
extern u8 lbl_803C8E80[];

void fn_80312344(void*, void*);
void matrixCopyWithoutTranslation(void*, void*);
void fn_80312494(void*, void*);
void sceneryModelMatrixUpdate(void*);
void sceneryLightsInit(void*);
void sceneryApplyWeather(void*);
int sceneryLampsLightPercent(void*, int);
void sceneryLampLightingUpdate(void*);
void weatherSpawnHeightShift(void*, f32);
void* battleFootEffectAt(int);
void battleMapActorFieldsInit(void*);
void sceneryFrameUpdate(void*);
void sceneryRootFree();
void gSceneDeferredCallAdd(void (*)(), void*);
void fxSoundCancelLoad(void*);
void* procCreate(void*, void*);
void* procFindByScript(void*);
void nodeUnblock(void*);
void animTimeScaleSet(void*, f32);

struct Vec {
    f32 x, y, z;
};

void fn_80312DB4(f32*, Vec*, Vec*);

struct Sub18 {
    u8 pad[0x30];
    u8 m30;
};

#if TARGET_PC
struct Mdl {
    u8 pad[0x18];
    FE10_P32(Sub18) m18;
    u8 pad1c[0x78 - 0x1C];
    f32 m78;
    u8 pad7c[0xCC - 0x7C];
    u8 cc;
    u8 padcd[3];
    f32 d0;
    Vec d4;
    f32 e0;
    u8 e4[1];
};
#else
struct Mdl {
    u8 pad[0x18];
    Sub18* m18;
    u8 pad1c[0x78 - 0x1C];
    f32 m78;
    u8 pad7c[0xCC - 0x7C];
    u8 cc;
    u8 padcd[3];
    f32 d0;
    Vec d4;
    f32 e0;
    u8 e4[1];
};
#endif

struct Res54 {
    u8 pad[8];
    u8 m8;
    u8 pad9[3];
    u8 mc, md;
};

#if TARGET_PC
struct Ev {
    u8 pad[0x30];
    u8 m30, m31, m32, m33, m34;
    u8 pad35[3];
    Vec m38;
    f32 m44, m48;
    u8 m4c, m4d, m4e;
    u8 pad4f;
    FE10_P32(Mdl) m50;
    FE10_P32(Res54) m54;
    FE10_P32(void) m58;
};
#else
struct Ev {
    u8 pad[0x30];
    u8 m30, m31, m32, m33, m34;
    u8 pad35[3];
    Vec m38;
    f32 m44, m48;
    u8 m4c, m4d, m4e;
    u8 pad4f;
    Mdl* m50;
    Res54* m54;
    void* m58;
};
#endif

static inline void Ev_Sync(Ev* e) {
    if (e->m50 == NULL) {
        return;
    }
    if (e->m4c) {
        e->m50->cc = 1;
    } else {
        e->m50->cc = 0;
    }
    e->m50->e0 = e->m44;
    Vec t = e->m38;
    e->m50->d4 = t;
    e->m50->d0 = e->m48;
    sceneryModelMatrixUpdate(e->m50);
    sceneryLightsInit(e->m50);
}

struct Arg4 {
    u8 pad[0x44];
    Vec v;
};

void battleMapActorFollowMatrix(Ev* e, Arg4* a) {
    f32 m[12];
    if (e->m50 != NULL && a != NULL) {
        fn_80312344(e->m50->e4, m);
        matrixCopyWithoutTranslation(m, m);
        fn_80312494(m, m);
        Vec v = a->v;
        fn_80312DB4(m, &v, &v);
        e->m38 = v;
        Ev_Sync(e);
    }
}

static inline void Ev_SyncF(Ev* e, u8 f) {
    if (e->m50 == NULL) {
        return;
    }
    if (f) {
        e->m50->cc = 1;
    } else {
        e->m50->cc = 0;
    }
    e->m50->e0 = e->m44;
    Vec t = e->m38;
    e->m50->d4 = t;
    e->m50->d0 = e->m48;
    sceneryModelMatrixUpdate(e->m50);
    sceneryLightsInit(e->m50);
}

void battleMapActorToggleFlip(Ev* e) {
    int f = !e->m4c;
    e->m4c = f;
    Ev_SyncF(e, f);
}

void battleMapActorSpinStep(Ev* e) {
    e->m44 += lbl_804CD348;
    Ev_Sync(e);
}

f32 battleMapActorGroundHeight(Ev* e) {
    if (e->m50 == NULL) {
        return lbl_804CD330;
    }
    return e->m50->m78;
}

void battleMapActorSetSceneryKind(Ev* e, u8 v) {
    e->m31 = v;
}

void battleMapActorSetWeather(Ev* e, u8 v) {
    if (e->m50 != NULL) {
        lbl_804CB834 = v;
        sceneryApplyWeather(e->m50);
    }
}

void battleMapActorActivateByPercent(Ev* e, int pct) {
    if (e->m50 != NULL && sceneryLampsLightPercent(e->m50, pct) != 0) {
        sceneryLampLightingUpdate(e->m50);
        sceneryApplyWeather(e->m50);
    }
}

void battleMapActorSetByte4E(Ev* e, u8 v) {
    e->m4e = v;
}

void battleMapActorWeatherHeightShift(Ev* e, f32 v) {
    Mdl* m = e->m50;
    if (m != NULL) {
        Sub18* s = m->m18;
        if (s != NULL) {
            weatherSpawnHeightShift(s, v);
        }
    }
}

void* battleMapActorGetTableEntry(Ev* e) {
    Res54* r = e->m54;
    if (r != NULL) {
        return battleFootEffectAt(r->mc);
    }
    return NULL;
}

u8 battleMapActorGetEntryByteD(Ev* e) {
    Res54* r = e->m54;
    if (r != NULL) {
        return r->md;
    }
    return 0;
}

void battleMapActorShow(Ev* e) {
    Mdl* m = e->m50;
    e->m30 = 1;
    if (m != NULL) {
        Sub18* s = m->m18;
        if (s != NULL) {
            s->m30 = 1;
        }
    }
}

void battleMapActorHide(Ev* e) {
    Mdl* m = e->m50;
    e->m30 = 0;
    if (m != NULL) {
        Sub18* s = m->m18;
        if (s != NULL) {
            s->m30 = 0;
        }
    }
}

BOOL battleMapActorHasFootprints(Ev* e) {
    Res54* r = e->m54;
    if (r != NULL && (r->m8 & 4)) {
        return 1;
    }
    return 0;
}

void procBMapActorInit(Ev* e) {
    battleMapActorFieldsInit(e);
}

void procBMapActorUpdate(Ev* e) {
    Mdl* m = e->m50;
    if (m != NULL && e->m54 != NULL && e->m30 != 0) {
        sceneryFrameUpdate(m);
    }
}

void procBMapActorEnd(Ev* e) {
    e->m30 = 0;
    if (e->m50 != NULL) {
        gSceneDeferredCallAdd(sceneryRootFree, NULL);
        e->m50 = NULL;
    }
    if (e->m54 != NULL) {
        if (e->m4d != 0) {
            fxSoundCancelLoad(e->m54);
        }
        e->m54 = NULL;
    }
    e->m58 = NULL;
}

void* procBMapActorSpawn(void* parent) {
    return procCreate(lbl_803821F8, parent);
}

void* procBMapActorFind() {
    return procFindByScript(lbl_803821F8);
}

struct FadeP {
    u8 pad[0x30];
    s32 i;
    s32 n;
    s32 wait;
    f32 step;
};

void battleSlowMotionInit(FadeP* p) {
    p->i = 0;
}

void battleSlowMotionEnd(FadeP* p) {
    p->i = 0;
    animTimeScaleSet(p, lbl_804CD350);
}

void battleSlowMotionUpdate(FadeP* p) {
    if (p->wait > 0) {
        p->wait--;
    } else {
        animTimeScaleSet(p, p->step);
        p->i++;
        if (p->i >= p->n) {
            nodeUnblock(p);
        }
    }
}

} // extern "C"
