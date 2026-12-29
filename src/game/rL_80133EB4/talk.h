#include "game/names.h"
/* Talk/event text system: state at lbl_804181AC and shared externs. */
#ifndef RL_TALK_H
#define RL_TALK_H
#include "game/rL_80133EB4/map3d.h"

extern "C" {

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct Talk {
    FE10_P32(void) proc;        /* 0x000 */
    FE10_BE32 str0;          /* 0x004 */
    u32 str1;          FE10_P32(char) strp;        FE10_P32(char) cur;         FE10_P32(void) x14;         FE10_P32(void) x18;         /* 0x018 */
    u8 slots[0x19C - 0x1C]; /* 0x01C: 16 of 0x18 bytes */
    s8 x19c[0x28];
    FE10_P32(void) x1c4[8];     FE10_P32(void) x1e4;        /* 0x1E4 */
    u8 x1e8;           /* 0x1E8 */
    u8 x1e9;           /* 0x1E9 */
    u8 x1ea;
    u8 x1eb;
    s16 x1ec;
    s16 x1ee;
    s16 x1f0;
    u8 x1f2;           /* 0x1F2 */
    u8 x1f3;
    u32 x1f4;
    u32 x1f8;
    u32 x1fc;
    s8 cur200;         /* 0x200 */
    s8 x201;
    s8 x202;
    s8 x203;
    s16 x204;
    s16 x206;
    FE10_P32(u8) actor[5];      FE10_P32(void) x21c[9];     FE10_P32(void) x240;        /* 0x240 */
};
#else
struct Talk {
    void* proc;        /* 0x000 */
    u32 str0;          /* 0x004 */
    u32 str1;          /* 0x008 */
    char* strp;        /* 0x00C */
    char* cur;         /* 0x010 */
    void* x14;         /* 0x014 */
    void* x18;         /* 0x018 */
    u8 slots[0x19C - 0x1C]; /* 0x01C: 16 of 0x18 bytes */
    s8 x19c[0x28];
    void* x1c4[8];     /* 0x1C4 */
    void* x1e4;        /* 0x1E4 */
    u8 x1e8;           /* 0x1E8 */
    u8 x1e9;           /* 0x1E9 */
    u8 x1ea;
    u8 x1eb;
    s16 x1ec;
    s16 x1ee;
    s16 x1f0;
    u8 x1f2;           /* 0x1F2 */
    u8 x1f3;
    u32 x1f4;
    u32 x1f8;
    u32 x1fc;
    s8 cur200;         /* 0x200 */
    s8 x201;
    s8 x202;
    s8 x203;
    s16 x204;
    s16 x206;
    u8* actor[5];      /* 0x208 */
    void* x21c[9];     /* 0x21C */
    void* x240;        /* 0x240 */
};
#endif

extern Talk lbl_804181AC;
extern u32 lbl_804CB878;
extern u32 lbl_804CB700;
extern u8 lbl_80418160[];
extern u8 lbl_80386A98[];
extern u8 lbl_80386C30[];
extern char lbl_804CA788[8];
extern char lbl_804CA790[8];

extern void* procFindByScript(void*);
extern void nodeUnblock(void*);
extern void procScriptGotoState(void*, int);
extern void nodeHoldParent(void*);
extern void nodeDestroy(void*);
extern void* stringConcatShared(const char*, const char*, const char*);
extern void* menuObjectSpawn(void*, void*);
extern void rectFadeProcSpawnIn(void*, int);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(void*);
#else
extern int residentSymbolFind(void*);
#endif
extern void talkStateFlagsClearBits130(u32*);
extern void messageSkipReadyUpdate(u32*);
extern u8* scriptVmGetCurrent(void);
extern void talkMessageScriptRun(void*);
extern u8 rectPortraitBrightness(void*);
extern void faceFadeOut(void*, void*);
extern void talkWindowFadeOut(void*, void*);
extern void faceNameClose(void);
extern void* rectNodeFindByName(void*);
extern void* procChildSpawnByPriority(void*, void*);
extern void rectFadeOut(void*, int);
extern void forceFadeStart(int, int);
extern u32 fadeOverlayGetStateBits(void);
extern void fadeOverlayStartMapped(int, int);
extern int mapVisualizeIsUnheld(void);
extern void mapVisualizeHoldCountInc(void);
extern void talkWindowDraw(void*);
extern void faceFadeOutAndRelease(void*, void*);
extern void faceRelease(void*);
extern int faceNameShowsPortrait(void*);

#if TARGET_PC && defined(__cplusplus)   /* C includers keep the original */
struct PT { u8 pad0[0x30]; FE10_P32(Talk) t; };
#else
struct PT { u8 pad0[0x30]; Talk* t; };
#endif

struct Empty { Empty() {} char c; };
extern const char* messageTextResolve(const void*);
extern u32 strlen(const char*);
#if TARGET_PC   /* str0 is be32 (fe10/msl_str.h) */
extern void stringReplaceRange(void*, int, u32, const char*, const char*, Empty);
#else
extern void stringReplaceRange(u32*, int, u32, const char*, const char*, Empty);
#endif
extern void talkLinesFree(void*);
extern void tplRelease(void*);
extern void rectNodeUnlinkNamed(void*);
extern void faceNameRemoveNow(void);
extern void mapVisualizeHoldDrop(void);
extern void talkStateWordClear(u32*);
#if TARGET_PC
extern FE10_PROTO void scriptEffectDelete(ptr32<const void>);
#else
extern void scriptEffectDelete(void*);
#endif
extern void* lbl_804CB880;


extern void talkStateFlagsReset(u32*);
extern void messageLogResetAndCloseLine(void*);
extern u8 lbl_80413F10[];
}
#endif
