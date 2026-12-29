#include "game/names.h"
/* zmapLoadResources (0x5D8): complete self-contained draft (round 21), the round 14 section of wip/near3.cpp unchanged.
 * Level `other`: 370 of 374 instructions, 14 masked lines, all in the quadtree set-up at the end:
 *   - the node count: the original keeps the outermost loop (`li r0,4; li r3,1; mtctr; addi r3,r3,0x15; bdnz;
 *     mulli r3,r3,0x34`) with the inner levels folded to 21; ours folds everything to `li r3,0x1144`
 *     (85 nodes * 0x34). Tried this round: a recursive `static inline int CR(int k)` (keeps the loop but calls
 *     CR(2) out of line, with inline_depth 2..30 and defer_codegen as well), a plain recursive static under
 *     auto_inline (not inlined at all), a caller-level loop over the folded inner count with int/s16 sums, a
 *     do-while form, opt_propagation off with a variable depth, opt_unroll_loops off around the helper;
 *   - the original loads the depth constant 2 twice (`li r6,2` separate from the first) and stores the first
 *     byte of two child nodes with `stbux`, ours with `stbx` plus `add`.
 * The quadtree is 4 levels deep (kinds 3..0), 85 nodes of 0x34 bytes; B3..B0 and C3..C0 stand for one recursive
 * builder and one recursive counter in the original source.
 */
#include "game/rL_80133EB4/types.h"
#pragma use_lmw_stmw off
#if TARGET_PC   /* Wii layout, 0x34 bytes (QTN in fn_8013826C.cpp) */
struct QT {
    u8 split, vis;
    u16 count;
    u8 pad4[0x1C - 4];
    FE10_P32(void) a, b;
    FE10_P32(QT) child[4];
};
static_assert(sizeof(QT) == 0x34, "QT: Wii size");
#else
struct QT {
    u8 split, vis;
    u16 count;
    u8 pad4[0x1C - 4];
    void* a, *b;
    QT* child[4];
};
#endif
struct Cam { u8 pad[0xC]; f32 xc, x10; u8 pad14[0x148 - 0x14]; f32 x148, x14c; };
struct Grp { u8 p[0xC0]; };
#if TARGET_PC
struct MM {
    FE10_P32(void) x0;
    FE10_P32(void) x4;
    FE10_P32(Grp) x8;
    FE10_P32(void) xc;
    FE10_P32(void) x10;
    FE10_P32(void) x14;
    FE10_P32(void) x18;
    u8 pad1c[0x50 - 0x1C];
    s16 x50, x52;
    u8 pad54[0x7C - 0x54];
    FE10_P32(void) x7c;
    FE10_P32(QT) x80;
    FE10_P32(QT) x84;
    s16 x88;
    char name[0xB1 - 0x8A];
    u8 xb1;
    u8 padb2[2];
    u32 xb4;
    u8 padb8[0xC4 - 0xB8];
    f32 xc4, xc8;
    u8 padcc[4];
    f32 xd0;
};
#else
struct MM {
    void* x0;
    void* x4;
    Grp* x8;
    void* xc;
    void* x10;
    void* x14;
    void* x18;
    u8 pad1c[0x50 - 0x1C];
    s16 x50, x52;
    u8 pad54[0x7C - 0x54];
    void* x7c;
    QT* x80;
    QT* x84;
    s16 x88;
    char name[0xB1 - 0x8A];
    u8 xb1;
    u8 padb2[2];
    u32 xb4;
    u8 padb8[0xC4 - 0xB8];
    f32 xc4, xc8;
    u8 padcc[4];
    f32 xd0;
};
#endif
extern "C" {
extern long long OSGetTime(void);
extern char* strcpy(char*, const char*);
extern u8 lbl_80386148[];
extern const char lbl_803694D4[];
extern u8 lbl_803EC898[];
extern void zmapReleaseResources(MM*);
#if TARGET_PC
extern FE10_PROTO void* procCreate(void*, p32arg);
#else
extern void* procCreate(void*, int);
#endif
extern void fn_80290DDC(char*, const char*, ...);
extern void* stringConcatShared(char*, const char*, const char*);
extern u32 fileTableFlagsOfName(void*);
#if TARGET_PC
extern FE10_PROTO void* fileLoadByName(void*, ptr32<const void>);
#else
extern void* fileLoadByName(void*, void*);
#endif
extern void* residentFileLoadLinked(void*);
extern void disposFilesLoad(char*);
extern void sceneryLoadMapData(MM*);
extern void sceneryLoadLight(MM*);
extern void sceneryLoadFog(MM*);
extern void sceneryLoadShader(MM*);
#if TARGET_PC
extern FE10_PROTO void * residentSymbolFind(char*);
#else
extern int residentSymbolFind(char*);
#endif
extern void* residentDataFindByName(char*);
extern void* heapAllocMain(int);
extern void* sceneryEntryLoadFromBuffer(Grp*, void*, char*);
extern void sceneryLoadMapInst(MM*);
extern void sceneryRefreshTerrainAfterChange(MM*, int);
extern void renderRingInit(void);
extern void mapLoadSoundData(MM*);
#if TARGET_PC
extern FE10_PROTO void mapLoadEnvSoundData(MM*, p32arg);
#else
extern void mapLoadEnvSoundData(MM*, int);
#endif
extern void sceneryModelMatrixUpdate(MM*);
extern Cam* gCameraGetActive(void);
#if TARGET_PC
extern FE10_PROTO void gCameraSetDepthRange(p32arg, f32, f32);
#else
extern void gCameraSetDepthRange(int, f32, f32);
#endif
extern void* sheetLoad(const char*);
extern void* procMapShaderSpawn(void*);
extern void* procMapWeatherSpawn(void*);
extern void sceneryApplySightMode(MM*);

static inline QT* Alloc(MM* mm, u8 kind) {
    QT* q = &mm->x84[mm->x88++];
    q->split = kind;
    q->a = 0;
    q->b = 0;
    q->count = 0;
    q->vis = 0;
    q->child[0] = 0;
    q->child[1] = 0;
    q->child[2] = 0;
    q->child[3] = 0;
    return q;
}

static inline QT* B0(MM* mm, int k) { QT* q = Alloc(mm, k); return q; }
static inline QT* B1(MM* mm, int k) { QT* q = Alloc(mm, k); if (k > 0) { for (int i = 0; i < 4; i++) q->child[i] = B0(mm, k - 1); } return q; }
static inline QT* B2(MM* mm, int k) { QT* q = Alloc(mm, k); if (k > 0) { for (int i = 0; i < 4; i++) q->child[i] = B1(mm, k - 1); } return q; }
static inline QT* B3(MM* mm, int k) { QT* q = Alloc(mm, k); if (k > 0) { for (int i = 0; i < 4; i++) q->child[i] = B2(mm, k - 1); } return q; }
static inline int C0(int k) { return 1; }
static inline int C1(int k) { int n = 1; if (k > 0) { for (int i = 0; i < 4; i++) n += C0(k - 1); } return n; }
static inline int C2(int k) { int n = 1; if (k > 0) { for (int i = 0; i < 4; i++) n += C1(k - 1); } return n; }
static inline int C3(int k) { int n = 1; if (k > 0) { for (int i = 0; i < 4; i++) n += C2(k - 1); } return n; }
int zmapLoadResources(MM* mm, const char* name, void* heap) {
    char path[0x40];
    char p2[0x40];
    char p3[0x40];
    /*P*/
    void* a;
    const char* s;
    Grp* g;
    int i;
    void* d;
    /*E*/
    OSGetTime();
    zmapReleaseResources(mm);
    mm->x10 = procCreate(lbl_80386148, 4);
    strcpy(mm->name, name);
    switch (mm->xb1) {
    case 0: {
        s = lbl_803694D4;
        fn_80290DDC(path, s + 0x167, s + 0x155, name);
        a = stringConcatShared(path, s + 0x15B, s + 0x16D);
        if (fileTableFlagsOfName(a) == 0x40000) a = stringConcatShared(path, s + 0x15B, s + 0x172);
        if (fileTableFlagsOfName(a) == 0x40000) return 0;
        mm->x0 = fileLoadByName(a, heap);
        {
            s = lbl_803694D4;
            mm->x4 = residentFileLoadLinked(stringConcatShared(path, s + 0x177, 0));
            mm->xd0 = 0.2f;
            disposFilesLoad(mm->name);
            sceneryLoadMapData(mm);
            *(f32*)(lbl_803EC898 + 0x1D424) = mm->xc4;
            *(f32*)(lbl_803EC898 + 0x1D428) = mm->xc8;
            sceneryLoadLight(mm);
            sceneryLoadFog(mm);
            sceneryLoadShader(mm);
            fn_80290DDC(p2, s + 0x99, mm->name);
        }
        if (residentSymbolFind(p2)) {
            d = residentDataFindByName(p2);
            if (mm->x50 > 0) mm->x8 = (Grp*)heapAllocMain(mm->x50 * 0xC0);
            else mm->x8 = 0;
            g = mm->x8;
            for (i = 0; i < mm->x50; i++, g++) d = sceneryEntryLoadFromBuffer(g, d, path);
        }
        sceneryLoadMapInst(mm);
        sceneryRefreshTerrainAfterChange(mm, 1);
        renderRingInit();
        break;
    }
    case 1:
    case 2:
    case 3: {
        s = lbl_803694D4;
        fn_80290DDC(path, s + 0x167, s + 0x15F, name);
        a = stringConcatShared(path, s + 0x164, s + 0x16D);
        if (fileTableFlagsOfName(a) == 0x40000) a = stringConcatShared(path, s + 0x164, s + 0x172);
        if (fileTableFlagsOfName(a) == 0x40000) return 0;
        mm->x0 = fileLoadByName(a, heap);
        {
            s = lbl_803694D4;
            mm->x4 = residentFileLoadLinked(stringConcatShared(path, s + 0x177, 0));
            mm->xd0 = 3.0f;
            sceneryLoadMapData(mm);
            sceneryLoadLight(mm);
            sceneryLoadFog(mm);
            sceneryLoadShader(mm);
            fn_80290DDC(p3, s + 0x99, mm->name);
        }
        if (residentSymbolFind(p3)) {
            d = residentDataFindByName(p3);
            if (mm->x50 > 0) mm->x8 = (Grp*)heapAllocMain(mm->x50 * 0xC0);
            else mm->x8 = 0;
            g = mm->x8;
            for (i = 0; i < mm->x50; i++, g++) d = sceneryEntryLoadFromBuffer(g, d, path);
        }
        sceneryLoadMapInst(mm);
        break;
    }
    case 4:
        mm->x0 = 0;
        mm->x4 = 0;
        mm->x8 = 0;
        mm->xc = 0;
        mm->x50 = 0;
        mm->x52 = 0;
        mm->xd0 = 3.0f;
        break;
    }
    mapLoadSoundData(mm);
    mapLoadEnvSoundData(mm, 0);
    mm->x84 = (QT*)heapAllocMain(C3(3) * 0x34);
    mm->x88 = 0;
    mm->x80 = B3(mm, 3);
    sceneryModelMatrixUpdate(mm);
    {
        Cam* c = gCameraGetActive();
        c->x14c = 30.0f;
        c->x148 = c->xc / c->x10;
        gCameraSetDepthRange(0, 2.0f, 2000.0f);
    }
    {
        s = lbl_803694D4;
        fileLoadByName((void*)(s + 0x17F), 0);
        mm->x7c = sheetLoad(s + 0x18F);
    }
    mm->x14 = procMapShaderSpawn(mm->x10);
    mm->x18 = procMapWeatherSpawn(mm->x10);
    sceneryApplySightMode(mm);
    mm->xb4 |= 0x40000000;
    OSGetTime();
    return 1;
}
}
