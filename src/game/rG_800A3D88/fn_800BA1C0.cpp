#include "game/names.h"
#include "game/rG_800A3D88/chr.h"

#pragma auto_inline off

extern "C" {

extern char lbl_803657E8[];
extern char lbl_80365B64[];
extern u8 lbl_80382508[];
extern u8 lbl_80382580[];
extern u8 lbl_803825A8[];
extern void* lbl_80382650[];
extern u8 lbl_80382778[];
extern u8 lbl_80382790[];
extern u8 lbl_804CD45C[4];
extern const f32 lbl_804CD3B8;
extern const f32 lbl_804CD460;
extern const f32 lbl_804CD470;
extern const f32 lbl_804CD4B0;
extern const f32 lbl_804CD4B8;

void effectSetSlotAlt(void*, int, void*);
int gActorFindBoneByName(void*, const char*);
int fxEntityJointPosition(Chr*, int, Vec*, int, int);
void effectSetPosition(void*, f32, f32, f32);
f32 battleSetupValue(const char*);
void* procCreate(void*, void*);
void* spriteCreateActive(void*, void*);
void gModelQueueShadowDraw(void*);
void gModelFlatGreyLayerQueue(void*);
void nodeDestroyChildrenWithScript(void*, void*);
void gActorDestroy(void*);
void fileTableReleaseByHandle(void*);
void gSceneDeferredCallAdd(void (*)(void*), void*);
int fxKindForMode(void*, int);
void gActorSetAlpha(void*, u8);
void gActorSetRgb(void*, u8, u8, u8);
void* battleWeaponAt(int);
void cc0TextureRecord(void*, void*);
void trailProcStop(void*);

/* Effect attached to a battle character */
#if TARGET_PC
struct EffData {
    u8 pad[0xC];
    FE10_P32(void) mc;
    FE10_P32(void) m10;
    FE10_P32(void) m14;
    FE10_P32(void) m18;
    u8 pad1c[0x21 - 0x1C];
    u8 m21;
};
#else
struct EffData {
    u8 pad[0xC];
    void* mc;
    void* m10;
    void* m14;
    void* m18;
    u8 pad1c[0x21 - 0x1C];
    u8 m21;
};
#endif

struct EffMdl {
    u8 pad[0xB];
    u8 mb;
};

#if TARGET_PC
struct Eff {
    FE10_P32(void) pad0[0x30 / 4];
    FE10_P32(void) m30;
    FE10_P32(EffMdl) m34;
    FE10_P32(EffData) m38;
    FE10_P32(Chr) m3c;
    FE10_P32(void) m40;
    s16 m44;
    u16 m46;
    Vec m48;
    f32 m54;
    u8 pad58[0x5C - 0x58];
    s16 m5c;
    u8 pad5e[0x6C - 0x5E];
    f32 m6c;
    u8 pad70[0x9C - 0x70];
    f32 m9c;
    f32 ma0;
    u16 ma4;
    s16 ma6;
};
#else
struct Eff {
    void* pad0[0x30 / 4];
    void* m30;
    EffMdl* m34;
    EffData* m38;
    Chr* m3c;
    void* m40;
    s16 m44;
    u16 m46;
    Vec m48;
    f32 m54;
    u8 pad58[0x5C - 0x58];
    s16 m5c;
    u8 pad5e[0x6C - 0x5E];
    f32 m6c;
    u8 pad70[0x9C - 0x70];
    f32 m9c;
    f32 ma0;
    u16 ma4;
    s16 ma6;
};
#endif


#if TARGET_PC
struct Ctx {
    u8 pad[0x18];
    u32 m18;
    Vec m1c;
    u8 pad28[0x9C - 0x28];
    int m9c;
    FE10_P32(Chr) a4;
    u8 pada8[0xB0 - 0xA8];
    FE10_P32(AnimState) b0;
};
#else
struct Ctx {
    u8 pad[0x18];
    u32 m18;
    Vec m1c;
    u8 pad28[0x9C - 0x28];
    int m9c;
    Chr* a4;
    u8 pada8[0xB0 - 0xA8];
    AnimState* b0;
};
#endif

#if TARGET_PC
struct View {
    u8 pad[0x30];
    FE10_P32(Ctx) ctx;
};
#else
struct View {
    u8 pad[0x30];
    Ctx* ctx;
};
#endif



#if TARGET_PC
struct ChrE {
    u8 pad[0x30];
    FE10_P32(void) mdl;
    u8 pad34[0x3C - 0x34];
    FE10_P32(Eff) e[2];
    u8 pad44[0x50 - 0x44];
    u32 flags;
};
#else
struct ChrE {
    u8 pad[0x30];
    void* mdl;
    u8 pad34[0x3C - 0x34];
    Eff* e[2];
    u8 pad44[0x50 - 0x44];
    u32 flags;
};
#endif

void modelChildShadowQueue(Eff*);
void modelChildFlatGreyQueue(Eff*);

void fxEntityFlatGreyDraw(ChrE* c) {
    if (c->mdl != NULL && !(c->flags & 1)) {
        gModelFlatGreyLayerQueue(c->mdl);
        for (int i = 0; i < 2; i++) {
            if (c->e[i] != NULL) {
                modelChildFlatGreyQueue(c->e[i]);
            }
        }
    }
}

void* procBUnitActorSpawn(void* parent) {
    return procCreate(lbl_80382580, parent);
}

u32 fxEntityGetFlagsMasked(Chr* c, u32 m) {
    return c->flags & m;
}

struct S56 {
    u8 pad[0x56];
    u8 m56;
};

void fxEntityAttackAnimUsedClear(S56* s) {
    s->m56 = 0;
}

struct Small {
    u8 pad[2];
    s16 m2;
    u8 pad4[4];
    u8 m8;
    u8 pad9[0x14 - 9];
    u32 m14;
};

s16 battleEventRecordCode(Small* s) {
    return s->m2;
}

u8 battleEventRecordIsFinishing(Small* s) {
    return s->m8;
}

u32 fxEntityGetFlagBit14(Small* s, int b) {
    return s->m14 & (1 << b);
}

struct S48 {
    u8 pad[0x48];
    u8 m48;
};

void soundObjSetPriorityOverride(S48* s, u8 v) {
    s->m48 = v;
}

void procBWeaponActorEnd(Eff* e) {
    e->m46 |= 1;
    if (e->m34 != NULL) {
        nodeDestroyChildrenWithScript(e, lbl_803825A8);
        gSceneDeferredCallAdd(gActorDestroy, e->m34);
        if (e->m30 != NULL) {
            gSceneDeferredCallAdd(fileTableReleaseByHandle, e->m30);
        }
        e->m34 = NULL;
        e->m30 = NULL;
        e->m46 = 0;
    }
}

void* procBWeaponActorSpawn(void* parent) {
    return procCreate(lbl_803825A8, parent);
}

void fxWeaponFadeOut(Eff*, int);
void fxWeaponFadeIn(Eff*, int);
void fxWeaponChildrenRebuild(Eff*, int, int);

void fxWeaponChildrenReset(Eff* e, int n) {
    if (e->m38 != NULL) {
        if (e->m38->m21 & 2) {
            e->m46 &= ~0x10;
            fxWeaponFadeOut(e, 0);
            nodeDestroyChildrenWithScript(e, lbl_803825A8);
        } else {
            e->m46 |= 0x10;
            fxWeaponFadeIn(e, -1);
            if (n > 1) {
                fxWeaponChildrenRebuild(e, n - 1, -1);
            }
        }
    }
}

void actorBoneAttach(Eff* e, Chr* c, const char* name) {
    int i = gActorFindBoneByName(c->mdl, name);
    e->m3c = c;
    e->m44 = i;
}

void fxWeaponSpinStart(Eff* e) {
    e->m6c = lbl_804CD470;
    e->m46 |= 0x40;
    if (e->m40 != NULL) {
        trailProcStop(e->m40);
        e->m40 = NULL;
    }
}

u8 fxWeaponKindForMode(Eff* e, int i) {
    if (e->m38 == NULL) {
        return 0;
    }
    return fxKindForMode(e->m38, i);
}

void* fxWeaponHitEffectName(Eff* e) {
    EffData* d = e->m38;
    if (d == NULL) {
        return NULL;
    }
    return d->mc;
}

void* fxWeaponCritEffectName(Eff* e) {
    EffData* d = e->m38;
    if (d == NULL) {
        return NULL;
    }
    return d->m10;
}

void* fxWeaponAttackEffectName(Eff* e) {
    EffData* d = e->m38;
    if (d == NULL) {
        return NULL;
    }
    return d->m14;
}

void* fxWeaponExtraEffectName(Eff* e) {
    EffData* d = e->m38;
    if (d == NULL) {
        return NULL;
    }
    return d->m18;
}

static inline u16 EffFlag(Eff* e, u16 m) {
    return e->m46 & m;
}

BOOL fxWeaponInFlight(Eff* e) {
    return EffFlag(e, 2) != 0;
}

void modelChildShadowQueue(Eff* e) {
    if (e->m34 != NULL && (e->m46 & 0x10)) {
        gModelQueueShadowDraw(e->m34);
    }
}

void modelChildFlatGreyQueue(Eff* e) {
    if (e->m34 != NULL && (e->m46 & 0x10)) {
        gModelFlatGreyLayerQueue(e->m34);
    }
}

void fxWeaponFadeIn(Eff* e, int t) {
    if (e->m34 != NULL) {
        if (t < 0) {
            t = battleSetupValue(lbl_80365B64 + 0xC7);
        }
        if (e->m38->m21 & 8) {
            if (e->ma4 != 0 && lbl_804CD4B0 == e->ma0) {
                return;
            }
            e->m9c = e->m34->mb;
            e->ma0 = lbl_804CD4B0;
            if (t == 0) {
                gActorSetAlpha(e->m34, lbl_804CD4B0);
            }
        } else {
            if (e->ma4 != 0 && lbl_804CD460 == e->ma0) {
                return;
            }
            e->m9c = e->m54;
            e->ma0 = lbl_804CD460;
            if (t == 0) {
                e->m54 = lbl_804CD460;
            }
        }
        e->ma4 = t;
        e->ma6 = 0;
    }
}

void fxWeaponFadeOut(Eff* e, int t) {
    if (e->m34 != NULL) {
        if (t < 0) {
            t = battleSetupValue(lbl_80365B64 + 0xC7);
        }
        if (e->m38->m21 & 8) {
            if (e->ma4 != 0 && lbl_804CD470 == e->ma0) {
                return;
            }
            e->m9c = e->m34->mb;
            e->ma0 = lbl_804CD470;
            if (t == 0) {
                gActorSetAlpha(e->m34, lbl_804CD470);
            }
        } else {
            if (e->ma4 != 0 && lbl_804CD470 == e->ma0) {
                return;
            }
            e->m9c = e->m54;
            e->ma0 = lbl_804CD470;
            if (t == 0) {
                e->m54 = lbl_804CD470;
            }
        }
        e->ma4 = t;
        e->ma6 = 0;
    }
}

void fxWeaponSetEntryByIndex(Eff* e, int i) {
    e->m38 = (EffData*)battleWeaponAt(i);
}

void fxWeaponSetRgb(Eff* e, u8* c) {
    if (e->m34 != NULL) {
        gActorSetRgb(e->m34, c[0], c[1], c[2]);
        gActorSetAlpha(e->m34, c[3]);
    }
}

void fxWeaponSetTextureRecord(Eff* e, void* p) {
    cc0TextureRecord(e->m34, p);
}

void fn_80079210(void*);
void* fn_80079150(u32);
void fxEntityRelease(Chr*);
void effectStateReset(Chr*);

struct Blend {
    u32 mode;
    f32 a, b, c, d, e;
};

#if TARGET_PC
struct ChrB {
    u8 pad[0x30];
    FE10_P32(void) m30;
    FE10_P32(void) m34;
    FE10_P32(void) m38;
    FE10_P32(void) m3c;
    FE10_P32(void) m40;
    u8 pad44[0x50 - 0x44];
    u32 flags;
    s8 m54, m55;
    u8 pad56;
    s8 m57;
    u8 pad58[0x78 - 0x58];
    FE10_P32(void) m78;
    FE10_P32(void) m7c;
    FE10_P32(void) m80;
    u8 pad84[0x8C - 0x84];
    FE10_P32(Blend) m8c;
    FE10_P32(Blend) m90;
    FE10_P32(Blend) m94;
    FE10_P32(void) m98;
};
#else
struct ChrB {
    u8 pad[0x30];
    void* m30;
    void* m34;
    void* m38;
    void* m3c;
    void* m40;
    u8 pad44[0x50 - 0x44];
    u32 flags;
    s8 m54, m55;
    u8 pad56;
    s8 m57;
    u8 pad58[0x78 - 0x58];
    void* m78;
    void* m7c;
    void* m80;
    u8 pad84[0x8C - 0x84];
    Blend* m8c;
    Blend* m90;
    Blend* m94;
    void* m98;
};
#endif

static inline Blend* NewBlend(u32 mode) {
    Blend* b = (Blend*)fn_80079150(0x18);
    if (b != NULL) {
        b->a = lbl_804CD3B8;
        b->b = lbl_804CD3B8;
        b->c = lbl_804CD3B8;
        b->d = lbl_804CD3B8;
        b->e = lbl_804CD3B8;
        b->mode = mode;
    }
    return b;
}

void fxEntityDestroy(ChrB* c) {
    c->flags |= 1;
    fxEntityRelease((Chr*)c);
    if (c->m8c != NULL) {
        fn_80079210(c->m8c);
        c->m8c = NULL;
    }
    if (c->m90 != NULL) {
        fn_80079210(c->m90);
        c->m90 = NULL;
    }
    if (c->m94 != NULL) {
        fn_80079210(c->m94);
        c->m94 = NULL;
    }
}

void fxEntityInit(ChrB* c);

void procBUnitActorInit(ChrB* c) {
    fxEntityInit(c);
}

void procBUnitActorUpdateNop() {
}

void procBUnitActorEnd(ChrB* c) {
    c->flags |= 1;
    fxEntityRelease((Chr*)c);
    if (c->m8c != NULL) {
        fn_80079210(c->m8c);
        c->m8c = NULL;
    }
    if (c->m90 != NULL) {
        fn_80079210(c->m90);
        c->m90 = NULL;
    }
    if (c->m94 != NULL) {
        fn_80079210(c->m94);
        c->m94 = NULL;
    }
}

void* effectNodeCreateByNameFlagged(void*, void*);
void fxEntityEffectPositionUpdate(void*);

#if TARGET_PC
struct Spawned {
    u8 pad[0x30];
    FE10_P32(struct SpawnedSub) s;
};
#else
struct Spawned {
    u8 pad[0x30];
    struct SpawnedSub* s;
};
#endif

#if TARGET_PC
struct SpawnedSub {
    u8 pad[0x18];
    u32 flags;
    u8 pad1c[0x9C - 0x1C];
    FE10_P32(void(void*)) cb;
};
#else
struct SpawnedSub {
    u8 pad[0x18];
    u32 flags;
    u8 pad1c[0x9C - 0x1C];
    void (*cb)(void*);
};
#endif

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
struct ChrSpawn_m78 { u8 pad[0xC]; FE10_P32(void) mc; };
struct ChrSpawn {
    u8 pad[0x78];
    FE10_P32(ChrSpawn_m78) m78;
    u8 pad7c[0x98 - 0x7C];
    FE10_P32(Spawned) m98;
};
#else
struct ChrSpawn {
    u8 pad[0x78];
    struct { u8 pad[0xC]; void* mc; }* m78;
    u8 pad7c[0x98 - 0x7C];
    Spawned* m98;
};
#endif

void nodeDestroy(void*);

void fxEntityEffectReplace(ChrSpawn* c) {
    if (c->m78 != NULL) {
        if (c->m98 != NULL) {
            nodeDestroy(c->m98);
            c->m98 = NULL;
        }
        if (c->m78->mc != NULL) {
            Spawned* s = (Spawned*)effectNodeCreateByNameFlagged(c->m78->mc, c);
            c->m98 = s;
            s->s->cb = fxEntityEffectPositionUpdate;
            effectSetSlotAlt(c->m98, 0, c);
            c->m98->s->flags |= 0x2004;
            c->m98->s->flags &= ~0x8000;
        }
    }
}

void procBWeaponActorInit(Eff* e) {
    Vec v;
    *(u32*)&v.x = 0;
    *(u32*)&v.y = 0;
    *(u32*)&v.z = 0;
    e->m34 = NULL;
    e->m30 = NULL;
    e->m3c = NULL;
    e->m38 = NULL;
    e->m40 = NULL;
    e->m44 = -1;
    e->m46 = 0;
    e->m5c = 0;
    e->ma4 = 0;
    e->m54 = lbl_804CD460;
    e->m48 = v;
}

struct EffD2 {
    u8 pad[0x21];
    u8 m21;
};

} // extern "C"
