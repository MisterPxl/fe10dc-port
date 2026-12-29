#include "game/names.h"
/* EXACT (round 23a): introAdvanceToNextEntry, from equiv/fn_8026AB7C.cpp. introFind now takes the count and the row offset by reference from the caller (introFindR), with the caller declaring `int id; s16 n; int i; int ofs;` in that order. */
/* (older header) functionally equal (renamed). Helpers from ../fn_8026A724.cpp, body from wip/fn_8026A9D4.cpp */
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





void introMultiLanguageMaterialTextureBind(void*, void*, UnitAnimCmd* c);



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



#if TARGET_PC
struct ScriptObj { u8 pad[0x30]; FE10_P32(u8) d; };
#else
struct ScriptObj { u8 pad[0x30]; u8* d; };
#endif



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







static inline int introFindR(int i, int id, s16& n, int& ofs) {
    void* h;
    u8* t;
    h = residentDataFindByName(INTRO_NAME);
    n = (s16)bufReadBE16(&h);
    ofs = i * 0x40;
    for (; i < n; ofs += 0x40, i++) {
        t = residentDataFindByName(INTRO_NAME) + 4;
        if (id == t[ofs]) {
            return i;
        }
    }
    return -1;
}

#pragma push
#pragma use_lmw_stmw off

#pragma pop

void introAdvanceToNextEntry(u8* q) {
    int id;
    s16 n;
    int i;
    int ofs;
    i = *(s16*)(q + 0x5E) + 1;
    id = *(u16*)(q + 0x5C);
    i = introFindR(i, id, n, ofs);
    *(s16*)(q + 0x5E) = i;
    if ((s16)i < 0) {
        procScriptGotoState(q, 4);
    }
}


}
