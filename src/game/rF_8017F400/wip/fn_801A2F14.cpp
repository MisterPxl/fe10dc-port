#include "game/names.h"
/* near misses: illustRoomLoadSheet (2 words: xoris r4 wanted, plus lfd placement), illustRoomEnterListMode (35), illustRoomLoadPicture (17: register ranks; the string base wants r27, zero r26, global r25). Self-contained. */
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
    int z = 0;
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

void illustRoomEnterListMode(void) {
    IG* g = lbl_804CB94C;
    IEnt* e = lbl_80388AA0;
    lbl_804CB94C->xC = 3;
    lbl_804CB94C->x34[0] = 0;
    g->x30 = lbl_80388AA0;
    g->x20 = 0;
    while (e->a != 0) {
        e++;
        g->x20++;
    }
    {
    int r = g->x20 / 3;
    if (g->x20 % 3 > 0) r++;
    r = r * 0x1C + 0x30;
    g->x22 = r;
    if ((s16)r > 0xF0) g->x22 = 0xF0;
    }
    lbl_804CB94C->x16 = 0;
    {
    int k = lbl_804CB94C->x10 + lbl_804CB94C->x2A * -3;
    lbl_804CB94C->x12 = (k % 3) * 0x92 + 0x4D;
    lbl_804CB94C->x14 = (k / 3) * 0x1C + 0x98;
    }
    {
    const char* a = messageTextResolve(STR(0x8036D16D));
    const char* b = controlGlyphA();
    const char* c = messageTextResolve(STR(0x8036D165));
    const char* d = controlGlyphB();
    const char* e2 = messageTextResolve(STR(0x8036D15A));
    fn_80290DDC(lbl_804CB94C->x34, STR(0x8036D14B), controlGlyphPlus(), e2, d, c, b, a);
    }
    if (lbl_804CB94C->res4 != 0) {
        tplRelease(&lbl_804CB94C->res4);
        lbl_804CB94C->res4 = 0;
    }
    if (lbl_804CB94C->res8 != 0) {
        tplRelease(&lbl_804CB94C->res8);
        lbl_804CB94C->res8 = 0;
    }
}

void illustRoomLoadPicture(void) {
    char path[0x40];
/*P*/
    const char* d;
    const char* c;
    const char* b;
    const char* a;
    const char* s;
    int z;
    IG* g;
/*E*/
    g = lbl_804CB94C;
    s = lbl_8036D10C;
    z = 0;
    g->xC = 4;
    lbl_804CB94C->x34[0] = z;
    a = messageTextResolve(s + 0xB6);
    b = controlGlyphB();
    c = controlGlyphA();
    d = messageTextResolve(s + 0x4E);
    fn_80290DDC(lbl_804CB94C->x34, s + 0xA8, controlGlyphBar(), d, c, b, a);
    if (lbl_804CB94C->res8 != 0) {
        tplRelease(&lbl_804CB94C->res8);
        lbl_804CB94C->res8 = (void*)z;
    }
    lbl_804CB94C->res8 = lbl_804CB94C->res4;
    strcpy(path, STR(0x8036D1CD));
    fn_80291110(path, g->x30[lbl_804CB94C->x10].b);
    pathBuildLanguage(path, STR(0x8036D146), path);
    tplLoadAndBind(&lbl_804CB94C->res4, path);
}
}
