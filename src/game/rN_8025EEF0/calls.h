#include "game/names.h"
#ifndef RN_8025EEF0_CALLS_H
#define RN_8025EEF0_CALLS_H
/* Prototypes of functions outside the region, as far as this region's calls tell. */
#include "game/rN_8025EEF0/types.h"
extern "C" {
void procScriptGotoState(void* p, int label);     /* Proc_Goto */
void nodeUnblock(void* p);                /* Proc_Break */
void* procFindByScript(void* cls);             /* Proc_Find */
void* procCreate(void* cls, void* parent);
void* spriteCreateActive(void* cls, void* parent);
void nodeDestroy(void* p);                /* Proc_End */
void nodeTableDestroyByScript(void* cls);
#if TARGET_PC
FE10_PROTO void eventStartFromResident(void* cls, void* parent);
#else
void* eventStartFromResident(void* cls, void* parent);
#endif
void* heapAllocActive(int size, const char* name, int a);  /* alloc */
void gameHeapFree(void* p);                /* free */
void fn_80079210(void* p);                /* operator delete */
u8* saveSystemBlockAddress(void);                    /* current save data */
int widescreenFlagGet(void);                    /* video mode / widescreen */
void filePreloadByName(const char* s, int a);   /* load archive */
int fileTableIsReady(const char* s);           /* archive loaded? */
void tplRelease(void* p);
void* residentFileLoadLinked(const char* s);         /* load file */
void residentFileReleaseRef(void* p);
void sheetHandleRelease(void* p);
#if TARGET_PC
FE10_PROTO void fn_803080DC(int x, int y, int w, int h); /* GX scissor */
#else
int fn_803080DC(int x, int y, int w, int h); /* GX scissor */
#endif
int fn_80291188(const char* a, const char* b); /* strcmp */
int fn_80290DDC(char* b, const char* f, ...);  /* sprintf */
#if TARGET_PC
FE10_PROTO p32ret nodeTableFindByName(const char* s);
#else
int nodeTableFindByName(const char* s);
#endif
const char* messageTextResolve(const char* s);   /* message lookup */
void gameControllerSetWord60(int a);
void* gameDataSettingsPtr(void* p);
void* gameDataCurrentChapterRecord(void* p);
}
#endif
