#include "game/names.h"
#include "game/rG_800A3D88/types.h"

// Background model: load the files of one scene entry.
extern "C" {
struct BgM { u32 flags; u8 p4[0x5C - 4]; f32 m5c; };
#if TARGET_PC
struct Bg { u8 p[0x34]; f32 m34; FE10_P32(void) m38; FE10_P32(BgM) m3c; FE10_P32(void) m40; };
#else
struct Bg { u8 p[0x34]; f32 m34; void* m38; BgM* m3c; void* m40; };
#endif
#if TARGET_PC
struct BgE { u8 p[4]; FE10_P32(const char) m4; };
#else
struct BgE { u8 p[4]; const char* m4; };
#endif
extern char lbl_803656F8[];
#define S(a) (lbl_803656F8 + ((a) - 0x803656F8))
long long OSGetTime();
void gSceneDeferredCallAdd(void*, void*);
void gActorDestroy(void*);
#if TARGET_PC
FE10_PROTO void fileTableReleaseByHandle(ptr32<const void>);
#else
void fileTableReleaseByHandle(void*);
#endif
void nodeDestroy(void*);
BgE* battleSkyAt(int);
int fn_80290DDC(char*, const char*, ...);
#if TARGET_PC
FE10_PROTO const char* stringConcatShared(const char*, const char*, p32arg);
#else
const char* stringConcatShared(const char*, const char*, int);
#endif
int fileTableFlagsOfName(const char*);
void* fileLoadByName(const char*, int);
BgM* gActorCreate();
void gActorMaterialsReplaceMode(BgM*, const char*, int);
void gActorSkeletonReplaceMode(BgM*, const char*, int);
void gActorSheetReplaceWithPaletteIndex(BgM*, const char*, int);
void gActorClipSwapMode(BgM*, const char*, int);
void* gActorOwnerClip(BgM*);
int gAnimEventCount(void*, int, u16*);
void gActorBuffersAllocate(BgM*);
void gActorSetDrawPriority(BgM*, int);
void gActorLightGroupSet(BgM*, int);
void* gAnimAncestorFindEntry(BgM*, const char*);
void* procBLensActorSpawn(Bg*);
void lensFlareBonesBind(void*, BgM*);
f32 battleSetupValue(const char*);
int battleSkyLoadByIndex(Bg* b, int k) {
    struct { u16 c; u8 p[2]; char buf[0x40]; } f;
    OSGetTime();
    if (k < 0) return 0;
    if (b->m3c != NULL) {
        gSceneDeferredCallAdd(gActorDestroy, b->m3c);
        if (b->m38 != NULL) gSceneDeferredCallAdd(fileTableReleaseByHandle, b->m38);
        b->m3c = NULL;
        b->m38 = NULL;
        if (b->m40 != NULL) {
            nodeDestroy(b->m40);
            b->m40 = NULL;
        }
    }
    const char* n = battleSkyAt(k)->m4;
    if (n == NULL) return 0;
    fn_80290DDC(f.buf, lbl_803656F8, n, n);
    if (fileTableFlagsOfName(stringConcatShared(f.buf, S(0x80365702), 0)) == 0x40000) return 0;
    b->m38 = fileLoadByName(stringConcatShared(f.buf, S(0x80365702), 0), 0x2040);
    b->m3c = gActorCreate();
    gActorMaterialsReplaceMode(b->m3c, stringConcatShared(f.buf, S(0x80365707), 0), 0x2040);
    gActorSkeletonReplaceMode(b->m3c, stringConcatShared(f.buf, S(0x8036570B), 0), 0x2040);
    gActorSheetReplaceWithPaletteIndex(b->m3c, stringConcatShared(f.buf, S(0x8036570E), 0), 0x2040);
    if (fileTableFlagsOfName(stringConcatShared(f.buf, S(0x80365713), 0)) != 0x40000) {
        gActorClipSwapMode(b->m3c, stringConcatShared(f.buf, S(0x80365713), 0), 0x2040);
        if (gAnimEventCount(gActorOwnerClip(b->m3c), 0x19, &f.c)) {
            b->m3c->m5c = (f32)f.c / 100.0f;
        }
    }
    gActorBuffersAllocate(b->m3c);
    b->m3c->flags |= 0x20000;
    gActorSetDrawPriority(b->m3c, 0x8C);
    gActorLightGroupSet(b->m3c, 3);
    if (gAnimAncestorFindEntry(b->m3c, S(0x80365717))) {
        b->m40 = procBLensActorSpawn(b);
        lensFlareBonesBind(b->m40, b->m3c);
    } else {
        b->m40 = NULL;
    }
    b->m34 = battleSetupValue(S(0x8036571E));
    OSGetTime();
    return 1;
}
}
