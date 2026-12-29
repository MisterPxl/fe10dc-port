#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Attached effect: (re)load its model files named by the data entry.
extern "C" {
#if TARGET_PC
struct EData { u8 p[8]; FE10_P32(const char) m8; u8 pc[0x21 - 0xC]; u8 m21; };
#else
struct EData { u8 p[8]; const char* m8; u8 pc[0x21 - 0xC]; u8 m21; };
#endif
#if TARGET_PC
struct EffL { u8 p[0x30]; FE10_P32(void) m30; FE10_P32(void) m34; FE10_P32(EData) m38; u8 p3c[0x46 - 0x3C]; u16 m46; };
#else
struct EffL { u8 p[0x30]; void* m30; void* m34; EData* m38; u8 p3c[0x46 - 0x3C]; u16 m46; };
#endif
extern u8 lbl_803825A8[];
extern char lbl_80365B64[];
#define S(a) (lbl_80365B64 + ((a) - 0x80365B64))
void nodeDestroyChildrenWithScript(void*, void*);
void gSceneDeferredCallAdd(void*, void*);
void gActorDestroy(void*);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void*);
#endif
int fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
FE10_PROTO const char* stringConcatShared(const char*, const char*, p32arg);
#else
const char* stringConcatShared(const char*, const char*, int);
#endif
int fileTableFlagsOfName(const char*);
void* fileLoadByName(const char*, int);
void* gActorCreate();
void gActorMaterialsReplaceMode(void*, const char*, int);
void gActorSkeletonReplaceMode(void*, const char*, int);
void gActorSheetReplaceWithPaletteIndex(void*, const char*, int);
void gActorClipSwapMode(void*, const char*, int);
void gActorBuffersAllocate(void*);
void gActorMeshPartsSetFlags(void*, int);
void gActorSetDrawPriority(void*, int);
void gActorLightGroupSet(void*, int);
void fxWeaponFadeIn(EffL*, int);
void fxWeaponFadeOut(EffL*, int);
void gActorSetAltAlpha(void*, int);
void* gActorOwnerMeshData(void*);
#if TARGET_PC
FE10_PROTO void gModelMaterialHookAddByName(void*, const char*, void*, p32arg);
#else
void gModelMaterialHookAddByName(void*, const char*, void*, int);
#endif
void fxAlphaUpdateOnIfFlag2000(void*, void*);
void fxAlphaUpdateOffIfFlag2000(void*, void*);
#pragma use_lmw_stmw on
void fxWeaponModelLoad(EffL* e) {
    char buf[0x40];
    if (e->m38 == NULL) return;
    if (e->m34 != NULL) {
        nodeDestroyChildrenWithScript(e, lbl_803825A8);
        gSceneDeferredCallAdd(gActorDestroy, e->m34);
        if (e->m30 != NULL) gSceneDeferredCallAdd(fileTableReleaseByHandle, e->m30);
        e->m34 = NULL;
        e->m30 = NULL;
        e->m46 = 0;
    }
    if (e->m38->m8 == NULL) return;
#if TARGET_PC
    fn_80290DDC(buf, lbl_80365B64, (const char*)(e->m38->m8), (const char*)(e->m38->m8));
#else
    fn_80290DDC(buf, lbl_80365B64, e->m38->m8, e->m38->m8);
#endif
    if (fileTableFlagsOfName(stringConcatShared(buf, S(0x80365B6E), 0)) == 0x40000) return;
    e->m30 = fileLoadByName(stringConcatShared(buf, S(0x80365B6E), 0), e->m46 & 0x80 ? 0x20 : 0x40);
    e->m34 = gActorCreate();
    gActorMaterialsReplaceMode(e->m34, stringConcatShared(buf, S(0x80365B73), 0), e->m46 & 0x80 ? 0x20 : 0x40);
    gActorSkeletonReplaceMode(e->m34, stringConcatShared(buf, S(0x80365B77), 0), e->m46 & 0x80 ? 0x20 : 0x40);
    gActorSheetReplaceWithPaletteIndex(e->m34, stringConcatShared(buf, S(0x80365B7A), 0), e->m46 & 0x80 ? 0x20 : 0x40);
    if (fileTableFlagsOfName(stringConcatShared(buf, S(0x80365B7F), 0)) != 0x40000) {
        gActorClipSwapMode(e->m34, stringConcatShared(buf, S(0x80365B7F), 0), e->m46 & 0x80 ? 0x20 : 0x40);
    }
    gActorBuffersAllocate(e->m34);
    gActorMeshPartsSetFlags(e->m34, 0x100);
    gActorSetDrawPriority(e->m34, 0x87);
    gActorLightGroupSet(e->m34, 2);
    if (e->m38 != NULL) {
        if (e->m38->m21 & 2) {
            e->m46 &= ~0x10;
            fxWeaponFadeOut(e, 0);
            nodeDestroyChildrenWithScript(e, lbl_803825A8);
        } else {
            e->m46 |= 0x10;
            fxWeaponFadeIn(e, -1);
        }
    }
    gActorSetAltAlpha(e->m34, 0xF0);
    gModelMaterialHookAddByName(gActorOwnerMeshData(e->m34), 0, fxAlphaUpdateOnIfFlag2000, 2);
    gModelMaterialHookAddByName(gActorOwnerMeshData(e->m34), 0, fxAlphaUpdateOffIfFlag2000, 4);
}
}
