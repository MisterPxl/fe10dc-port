#include "game/names.h"
/* Title-screen intro movies (FE10Intro.bin): procs that play character intro scenes. */
#include "game/rN_8025EEF0/types.h"

#pragma use_lmw_stmw on

extern "C" {

void* procFindByScript(void* cls);
#if TARGET_PC
FE10_PROTO ptr32<void> gMaterialTexMapLastTaken(void);
#else
void* gMaterialTexMapLastTaken(void);
#endif
void* gMaterialTextureObjectLoad(void* a, void* b);
#if TARGET_PC
FE10_PROTO void gfxLoadTextureObjectCached(void* a, ptr32<const void>);
#else
void gfxLoadTextureObjectCached(void* a, void* b);
#endif
void* gActorOwnerMeshData(void* a);
#if TARGET_PC
FE10_PROTO void gModelMaterialHookAddByName(void* a, const char* name, void* fn, p32arg);
#else
void gModelMaterialHookAddByName(void* a, const char* name, void* fn, int n);
#endif
u8 languageSlotFromSystemConfig(void);
void* effectNodeCreateByName(const char* s, void* parent);
int effectTasksAnyActive(void);
void nodeUnblock(void* p);
void procScriptGotoState(void* p, int label);
void gameControllerSetWord60(int a);
#if TARGET_PC
FE10_PROTO void* procBMapActorSpawn(p32arg);
#else
void* procBMapActorSpawn(int a);
#endif
void battleMapActorSetSceneryKind(void* a, int b);
void battleMapActorSetByte4E(void* a, int b);
#if TARGET_PC
FE10_PROTO void battleMapActorPreloadModel(void* a, p32arg, int c);
#else
void battleMapActorPreloadModel(void* a, int b, int c);
#endif
void nodeDestroy(void* a);
void battleSceneCleanup(void* scene);
void talkWindowsTeardown(void);
void sheetHandleRelease(void* p);
void residentFileReleaseRef(void* p);
void fileEntryReleaseInternal(const char* s);
void fxDataUnload(void);
void soundBgmStopByName(const char* s, f32 v);
void soundEnvVolumeRamp(int a, f32 b, f32 c);
void soundSfxVolumeRamp(int a, f32 b, f32 c);
void fxEntityWeaponCopiesByEvent(void* p);
void fxEntityWeaponThrowStep(void* p);

extern u8 lbl_80391E80[];
extern char lbl_8037307C[];

#if TARGET_PC
struct UnitAnimCmd {
    u8 pad[0x14];
    FE10_P32(u8) u;  /* 0x14 */
};
#else
struct UnitAnimCmd {
    u8 pad[0x14];
    u8* u;  /* 0x14 */
};
#endif

static inline void* unitOf(void) {
    u8* p = (u8*)procFindByScript(lbl_80391E80);
    if (p != 0) {
#if TARGET_PC
        return fe10_p32(*(u32*)(p + 0x70));
#else
        return *(void**)(p + 0x70);
#endif
    }
    return 0;
}

void introJapaneseMaterialTextureBind(void*, void*, UnitAnimCmd* c) {
    void* obj;
    u16 old;
    void* m;
    u8* u;
    obj = unitOf();
    u = c->u;
    if (obj != 0 && u != 0) {
        m = gMaterialTexMapLastTaken();
        old = *(u16*)(u + 4);
        *(u16*)(u + 4) = 0;
        gfxLoadTextureObjectCached(gMaterialTextureObjectLoad(obj, u), m);
        *(u16*)(u + 4) = old;
    }
}

void introEnglishMaterialTextureBind(void*, void*, UnitAnimCmd* c) {
    void* obj;
    u16 old;
    void* m;
    u8* u;
    obj = unitOf();
    u = c->u;
    if (obj != 0 && u != 0) {
        m = gMaterialTexMapLastTaken();
        old = *(u16*)(u + 4);
        *(u16*)(u + 4) = 1;
        gfxLoadTextureObjectCached(gMaterialTextureObjectLoad(obj, u), m);
        *(u16*)(u + 4) = old;
    }
}

void introMultiLanguageMaterialTextureBind(void*, void*, UnitAnimCmd* c);

void introEffectHooksRegister(void** p) {
#if TARGET_PC
    void* o = gActorOwnerMeshData(fe10_p32(*(u32*)fe10_p32(((u32*)p)[12])));  /* host: 32-bit slots (proc +0x30, then +0) */
#else
    void* o = gActorOwnerMeshData(*(void**)p[12]);
#endif
    gModelMaterialHookAddByName(o, lbl_8037307C + 4, (void*)introJapaneseMaterialTextureBind, 2);
    gModelMaterialHookAddByName(o, lbl_8037307C + 0xB, (void*)introEnglishMaterialTextureBind, 2);
    gModelMaterialHookAddByName(o, lbl_8037307C + 0x12, (void*)introMultiLanguageMaterialTextureBind, 2);
}

#if TARGET_PC
struct IntroProc {
    u8 pad[0x54];
    u8 skip;     /* 0x54 */
    u8 m55;
    u8 m56;      /* 0x56 */
    u8 pad57[0x60 - 0x57];
    s16 t;       /* 0x60 */
    s16 dur;     /* 0x62 */
    u8 pad64[0x6C - 0x64];
    FE10_P32(void) m6C;   FE10_P32(void) m70;   FE10_P32(u8) m74;     FE10_P32(void) m78;   /* 0x78 */
};
#else
struct IntroProc {
    u8 pad[0x54];
    u8 skip;     /* 0x54 */
    u8 m55;
    u8 m56;      /* 0x56 */
    u8 pad57[0x60 - 0x57];
    s16 t;       /* 0x60 */
    s16 dur;     /* 0x62 */
    u8 pad64[0x6C - 0x64];
    void* m6C;   /* 0x6C */
    void* m70;   /* 0x70 */
    u8* m74;     /* 0x74 */
    void* m78;   /* 0x78 */
};
#endif

void introEnd(IntroProc* p) {
    residentFileReleaseRef(p->m78);
    sheetHandleRelease(p->m6C);
    fileEntryReleaseInternal(lbl_8037307C + 0x19);
    fxDataUnload();
    soundBgmStopByName(lbl_8037307C + 0x49, 2000.0f);
    soundEnvVolumeRamp(0, 1.0f, 0.0f);
    soundSfxVolumeRamp(0, 1.0f, 0.0f);
}

#if TARGET_PC
struct ScriptObj { u8 pad[0x30]; FE10_P32(u8) d; };
#else
struct ScriptObj { u8 pad[0x30]; u8* d; };
#endif

void introProfileEffectStart(void* parent) {
    ScriptObj* o = (ScriptObj*)effectNodeCreateByName(lbl_8037307C + 0x54, parent);
    if (o != 0) {
        *(s16*)(o->d + 8) = 200;
#if TARGET_PC
        *(u32*)(o->d + 0x98) = fe10_c32((const void*)((void*)introEffectHooksRegister));
#else
        *(void**)(o->d + 0x98) = (void*)introEffectHooksRegister;
#endif
        *(u32*)(o->d + 0x18) &= ~0x8000;
    }
}

static inline void introSkip(IntroProc* p) {
    if ((lbl_804CB5B8->v48() & 0xFFF0) != 0) {
        p->skip = 1;
        nodeUnblock(p);
        if ((lbl_804CB5B8->v48() & 0x800) != 0) {
            gameControllerSetWord60(4);
        } else {
            gameControllerSetWord60(5);
        }
    }
}

void introEffectWaitUpdate(IntroProc* p) {
    if (effectTasksAnyActive() == 0) {
        nodeUnblock(p);
    } else {
        introSkip(p);
    }
}

void introJumpToEndIfSkipped(IntroProc* p) {
    if (p->skip != 0) {
        procScriptGotoState(p, 4);
    }
}

void introEntryEffectWaitUpdate(IntroProc* p) {
    if (effectTasksAnyActive() == 0) {
        nodeUnblock(p);
    } else {
        introSkip(p);
    }
}

void introEntryJumpToEndIfSkipped(IntroProc* p) {
    if (p->skip != 0) {
        procScriptGotoState(p, 4);
    }
}

void introEntryModelPreload(IntroProc* p) {
    void* a = procBMapActorSpawn(4);
    battleMapActorSetSceneryKind(a, 3);
    battleMapActorSetByte4E(a, 1);
#if TARGET_PC
    battleMapActorPreloadModel(a, fe10_ld32(p->m74 + 0xC), p->m56);
#else
    battleMapActorPreloadModel(a, *(int*)(p->m74 + 0xC), p->m56);
#endif
    nodeDestroy(a);
}

void introEntryCleanup(IntroProc* p) {
    battleSceneCleanup(p);
    lbl_804CB878 &= ~0x2000;
    talkWindowsTeardown();
    sheetHandleRelease(p->m70);
    if (p->skip != 0) {
        procScriptGotoState(p, 4);
    }
}

void introEntryUpdate(u8* q) {
    IntroProc* p = (IntroProc*)q;
#if TARGET_PC
    fxEntityWeaponCopiesByEvent(((void*)fe10_p32(*(u32*)(q + 0x40))));
#else
    fxEntityWeaponCopiesByEvent(*(void**)(q + 0x40));
#endif
#if TARGET_PC
    fxEntityWeaponThrowStep(((void*)fe10_p32(*(u32*)(q + 0x40))));
#else
    fxEntityWeaponThrowStep(*(void**)(q + 0x40));
#endif
    if (++p->t >= p->dur) {
        nodeUnblock(p);
    } else {
        introSkip(p);
    }
}


void* residentFileLoadLinked(const char* s);
void* sheetLoad(const char* s);
const char* messageFilePathBuild(const char* s);
void* procChildSpawn(void* p);
void fxDataLoadTables(void);
u8* residentDataFindByName(const char* s);
int bufReadBE16(void* p);
void* gameDataSettingsPtr(void* p);
void optionsDefaultsFromSound(void* p);
void optionsApplyAll(void* p);
#if TARGET_PC
FE10_PROTO int battleDistanceKindByName(p32arg);
#else
int battleDistanceKindByName(int a);
#endif
int fn_80290DDC(char* b, const char* f, ...);
void battleSceneSpawnActors(void* scene);
extern u8 lbl_803CAB38[];
extern u8 lbl_804CC038;

#if TARGET_PC
struct GameCfg { u32 rest : 27; u32 mode : 2; u32 f0 : 3; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct GameCfg { u32 f0 : 3; u32 mode : 2; u32 rest : 27; };
#endif

struct IntroEnt { u8 id; u8 pad[0x3F]; };
#define INTRO_NAME (lbl_8037307C + 0x3F)

void introLoadSheet(u8* q) {
    char buf[0x48];
    IntroProc* p = (IntroProc*)q;
    int i = *(s16*)(q + 0x5E);
    u8* b = residentDataFindByName(lbl_8037307C + 0x3F) + 4;
    p->m74 = b + i * 0x40;
#if TARGET_PC
    p->m56 = battleDistanceKindByName(fe10_ld32(p->m74 + 0x14)); /* intro table: file data, big-endian */
#else
    p->m56 = battleDistanceKindByName(*(int*)(p->m74 + 0x14));
#endif
#if TARGET_PC
    fn_80290DDC(buf, lbl_8037307C + 0x65, (const char*)fe10_p32(fe10_ld32(p->m74 + 0x18)));
#else
    fn_80290DDC(buf, lbl_8037307C + 0x65, *(int*)(p->m74 + 0x18));
#endif
    p->m70 = sheetLoad(buf);
    ScriptObj* o = (ScriptObj*)effectNodeCreateByName(lbl_8037307C + 0x72, p);
    if (o != 0) {
        *(s16*)(o->d + 8) = 200;
#if TARGET_PC
        *(u32*)(o->d + 0x98) = fe10_c32((const void*)((void*)introEffectHooksRegister));
#else
        *(void**)(o->d + 0x98) = (void*)introEffectHooksRegister;
#endif
        *(u32*)(o->d + 0x18) &= ~0x8000;
    }
}



}
