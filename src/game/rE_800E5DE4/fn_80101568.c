#include "game/names.h"
/* procMuSendInit: exact (round 18). Helpers from fn_801006F0.c (exported bodies removed); same shape as procMuDropInit. */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

#if TARGET_PC && defined(__cplusplus)   /* Wii layout: 4-byte slots */
typedef union PSlot {   /* FE10_PROTO: host-only declaration */
    s32 i;
    u32 u;
    f32 f;
    u16 h;
    GXColor c;
    FE10_P32(void) p;
    FE10_P32(MapUnit) m;
} PSlot;
#else
typedef union PSlot {
    s32 i;
    u32 u;
    f32 f;
    u16 h;
    GXColor c;
    void* p;
    MapUnit* m;
} PSlot;
#endif

#if TARGET_PC && defined(__cplusplus)   /* process: Wii layout */
typedef struct UProc {   /* FE10_PROTO: host-only declaration */
    u8 pad0[0x30];
    FE10_P32(MapUnit) unit; /* 0x30 */
    PSlot s34;     /* 0x34 */
    PSlot s38;     /* 0x38 */
    PSlot s3C;     /* 0x3C */
    PSlot s40;     /* 0x40 */
    PSlot s44;     /* 0x44 */
    PSlot s48;     /* 0x48 */
    PSlot s4C;     /* 0x4C */
    PSlot s50;     /* 0x50 */
} UProc;
/* FE10_PROTO: host-only */ static_assert(__builtin_offsetof(UProc, s50) == 0x50, "UProc");
#else
typedef struct UProc {
    u8 pad0[0x30];
    MapUnit* unit; /* 0x30 */
    PSlot s34;     /* 0x34 */
    PSlot s38;     /* 0x38 */
    PSlot s3C;     /* 0x3C */
    PSlot s40;     /* 0x40 */
    PSlot s44;     /* 0x44 */
    PSlot s48;     /* 0x48 */
    PSlot s4C;     /* 0x4C */
    PSlot s50;     /* 0x50 */
} UProc;
#endif

#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
/* FE10_PROTO: host-only declaration */ typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
#endif

extern u8 lbl_80367D50[];
extern u8 lbl_8038536C[];
extern u8 lbl_80385120[];
extern u8 lbl_80385148[];
extern void* procChildSpawnByPriority(void*, void*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800811E4(a0, a1) (fe10_anyptr{procChildSpawnByPriority(a0, a1)})   /* C file compiled as C++ */
#endif
#if TARGET_PC && defined(__cplusplus)
#define fn_800811E4(a0, a1) (fe10_anyptr{procChildSpawnByPriority(a0, a1)})   /* C file compiled as C++ */
#endif
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800893E4(a0, a1, a2) (fe10_anyptr{nodeTableFirstResultForScript(a0, a1, a2)})   /* C file compiled as C++ */
#endif
#if TARGET_PC && defined(__cplusplus)
#define fn_800893E4(a0, a1, a2) (fe10_anyptr{nodeTableFirstResultForScript(a0, a1, a2)})   /* C file compiled as C++ */
#endif
#if TARGET_PC
extern FE10_PROTO void* procCreate(void*, void *);
#if defined(__cplusplus)
#define fn_80081050(a0, a1) (fe10_anyptr{procCreate(a0, a1)})   /* C file compiled as C++ */
#endif
#else
extern void* procCreate(void*, int);
#endif
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
extern void unitAnimFilesPreloadByName(MapUnit*, char*);
#if TARGET_PC
extern FE10_PROTO int animModeIndexByName(char*);
#else
extern void* animModeIndexByName(char*);
#endif
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, int, int, int, void *);
#else
extern void unitAnimRecordStart(MapUnit*, void*, int, int, int);
#endif
extern u32 unitTintColourAt(int);
extern f32 easeInOutCurve(int, f32, f32, f32, f32);
extern void mapPositionSet(MapUnit*, f32, f32);
extern void nodeUnblock(void*);
extern void procScriptGotoState(void*, int);
extern f32 unitHeadingToUnit(MapUnit*, MapUnit*);
extern f32 unitHeadingToPoint(MapUnit*, f32, f32);
#if TARGET_PC
extern FE10_PROTO void unitTurnAnimStart(MapUnit*, int, void *, f32, void*);
#else
extern void unitTurnAnimStart(MapUnit*, int, int, f32, void*);
#endif
extern void unitModelSetAlpha(MapUnit*, int);
extern int gActorHasEventId(void*, int);
void* muShoveSpawn(MapUnit* u, s32 a, s32 b, void* parent);

void procMuShoveInit(UProc* p);


static inline void U2C(GXColor* c, u32 v) {
    u32 t;
    c->a = v;
    t = v >> 24;
    c->r = t;
    t = v >> 16;
    c->g = t;
    t = v >> 8;
    c->b = t;
}
static inline void SpawnFade(MapUnit* u) {
    GXColor c;
    Probe s;
    UProc* q;
    s.a = u;
    nodeTableFirstResultForScript(lbl_80385120, unitProcNodeSameUnitDestroy, &s);
#if TARGET_PC && defined(__cplusplus)
    q = procCreate(lbl_80385120, (void*)3);
#else
    q = procCreate(lbl_80385120, 3);
#endif
    q->unit = u;
    q->s40.i = 2;
    U2C(&c, unitTintColourAt(1));
    q->s38.c = c;
}
static inline void PA(MapUnit* u, char* name) {
    unitAnimRecordStart(u, animModeIndexByName(name), 2, 0, 0);
}
void procMuShoveUpdate(UProc* p);


static inline void Face(MapUnit* a, MapUnit* b, void* p) {
    if (b) {
        unitTurnAnimStart(a, 0x10, 0, (f32)(int)unitHeadingToUnit(a, b), p);
    }
}
void muRescueStart(UProc* p);


static inline f32 L(f32 a, f32 b, int n, f32 t) { return easeInOutCurve(2, a, b, (f32)n, t); }
void procMuDropUpdate(UProc* p);

void procMuDropInit(UProc* p);


#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct MC { u8 pad[0x30]; FE10_P32(MapUnit) u; } MC;
#else
typedef struct MC { u8 pad[0x30]; MapUnit* u; } MC;
#endif
void procMuSendUpdate(UProc* p);

void warpEffectChainStart(UProc* p);


extern void effectRecordPreload(char*);
extern int fn_8028DB44(int);
extern int skillTableHasName(void*, void*);
extern void* lbl_804CA524;
extern void unitAnimFilesPreloadByName(MapUnit*, char*);
extern void* effectSpawnByName(char*, void*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800E3A10(a0, a1) (fe10_anyptr{effectSpawnByName(a0, a1)})   /* C file compiled as C++ */
#endif
#if TARGET_PC && defined(__cplusplus)
#define fn_800E3A10(a0, a1) (fe10_anyptr{effectSpawnByName(a0, a1)})   /* C file compiled as C++ */
#endif
extern void effectSetPosition(void*, f32, f32, f32);
extern void procFocusSpawn(int, int, int, int, void*);
#if TARGET_PC
FE10_PROTO void warpTargetFlashStart(void *);
#else
void warpTargetFlashStart();
#endif
void procMuTackleInit(UProc* p);


#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct EvC { u8 pad[0x30]; struct EvC_ctl_t { u8 pad[0x9C]; FE10_P32(void) cb; }; FE10_P32(EvC_ctl_t) ctl; } EvC;
#else
typedef struct EvC { u8 pad[0x30]; struct { u8 pad[0x9C]; void* cb; }* ctl; } EvC;
#endif
void warpEffectChainInitTarget(UProc* p);


/* procMuSendInit: start of the "appear at another unit" slide: remember the owner's position, take the target
   unit's position as the goal, turn the owner towards it and face the sprite the same way, alpha 0. */
void procMuSendInit(UProc* p) {
    MapUnit* u;
    p->s50.f = 0.0f;
    u = p->unit;
    p->s3C.f = u->x;
    p->s40.f = u->y;
    mapPositionSet(p->s34.m, p->s3C.f, p->s40.f);
    p->s48.f = p->s38.m->x;
    p->s4C.f = p->s38.m->y;
    u = p->unit;
    {
    int y = p->s4C.f;
    int x = p->s48.f;
    unitTurnAnimStart(u, 0x10, 0, (f32)(int)unitHeadingToPoint(u, 0.5f + (f32)x, 0.5f + (f32)y), p);
    }
    p->s34.m->angle = 64.0f * unitHeadingToPoint(p->s34.m, p->s48.f, p->s4C.f);
    unitModelSetAlpha(p->s34.m, 0);
}
