#include "game/names.h"
/* EXACT (round 23a): illustRoomLoadSheet alone, from wip/fn_801A2F14.cpp (illustRoomEnterListMode and illustRoomLoadPicture stay there); the shared zero is an s16 local. */
#include "game/rF_8017F400/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
extern "C" {
/* illustration room (MIR_*) mode setup; global at lbl_804CB94C, same object as fn_801A3068.cpp */
typedef struct C4 { u8 r, g, b, a; } C4;
#if TARGET_PC
typedef struct IEnt { FE10_P32(const char) a; FE10_P32(const char) b; } IEnt;
#else
typedef struct IEnt { const char* a; const char* b; } IEnt;
#endif
#if TARGET_PC
typedef struct IG {
    FE10_P32(void) res0; FE10_P32(void) res4; FE10_P32(void) res8; int xC;
    s16 x10, x12, x14, x16, x18, x1A, x1C, x1E;
    u8 x20; u8 pad21; u16 x22; f32 x24; s16 x28, x2A, x2C; u8 pad2E[2];
    FE10_P32(IEnt) x30; char x34[0x60]; FE10_P32(void) x94;
} IG;
#else
typedef struct IG {
    void* res0; void* res4; void* res8; int xC;
    s16 x10, x12, x14, x16, x18, x1A, x1C, x1E;
    u8 x20; u8 pad21; u16 x22; f32 x24; s16 x28, x2A, x2C; u8 pad2E[2];
    IEnt* x30; char x34[0x60]; void* x94;
} IG;
#endif
extern IG* lbl_804CB94C;
extern char lbl_8036D10C[];
extern IEnt lbl_80388AA0[];
extern char lbl_804CA798[8];
extern void* heapAllocActive(u32, void*, int);
extern void* scrollbarCtor(void*);
extern void scrollbarArrowsReplace(void*, int);
extern const u8* textColourGet(int);
#if TARGET_PC
extern FE10_PROTO void scrollbarSetColour(void*, const void*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80179A58(a0, a1) scrollbarSetColour(a0, FE10_ADDR(a1))  /* FE10_PROTO */
#else
extern void scrollbarSetColour(void*, C4);
#endif
extern void pathBuildLanguage(const char*, const char*, char*);
extern void tplLoadAndBind(void*, const char*);
extern void glossaryLoadDictionary(void);
extern const char* messageTextResolve(const char*);
extern const char* controlGlyphB(void);
extern const char* controlGlyphA(void);
extern const char* controlGlyphBar(void);
extern const char* controlGlyphPlus(void);
extern int fn_80290DDC(char*, const char*, ...);
extern void tplRelease(void*);
extern char* strcpy(char*, const char*);
extern char* fn_80291110(char*, const char*);
#define STR(a) (lbl_8036D10C + (a) - 0x8036D10C)

void illustRoomLoadSheet(void) {
    char path[0x60];
    IG* g = lbl_804CB94C;
    s16 z = 0;
    lbl_804CB94C->res8 = (void*)z;
    lbl_804CB94C->res4 = (void*)z;
    lbl_804CB94C->xC = z;
    lbl_804CB94C->x10 = z;
    lbl_804CB94C->x12 = -100;
    lbl_804CB94C->x14 = -100;
    lbl_804CB94C->x34[0] = z;
    g->x2A = z;
    g->x28 = z;
    g->x24 = z;
    g->x2C = z;
    {
    void* m = heapAllocActive(0x2C, lbl_804CA798, 0);
    if (m) m = scrollbarCtor(m);
    lbl_804CB94C->x94 = m;
    }
    scrollbarArrowsReplace(lbl_804CB94C->x94, 1);
    scrollbarSetColour(lbl_804CB94C->x94, *(C4*)textColourGet(4));
    lbl_804CB94C->x16 = 4;
    lbl_804CB94C->x18 = lbl_804CB94C->x12;
    lbl_804CB94C->x1A = lbl_804CB94C->x14;
    lbl_804CB94C->x1C = -100;
    lbl_804CB94C->x1E = -100;
    pathBuildLanguage(STR(0x8036D129), STR(0x8036D146), path);
    tplLoadAndBind(lbl_804CB94C, path);
    glossaryLoadDictionary();
}

}
