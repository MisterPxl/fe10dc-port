#include "game/names.h"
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

void* muShoveSpawn(MapUnit* u, s32 a, s32 b, void* parent) {
    UProc* p = procChildSpawnByPriority(lbl_8038536C, parent);
    p->unit = u;
    p->s40.i = a;
    p->s44.i = b;
    *(u8*)&p->s48 = 0;
    return p;
}

void procMuShoveInit(UProc* p) {
    MapUnit* u;
    unitAnimFilesPreloadByName(p->unit, (char*)lbl_80367D50 + 0x15);
    u = p->unit;
    p->s38.i = u->x;
    p->s3C.i = u->y;
    p->s34.i = 0;
}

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

void procMuShoveUpdate(UProc* p) {
    f32 x, y;
    p->s34.i++;
    x = easeInOutCurve(2, 0.5f + (f32)p->s38.i, 0.5f + (f32)p->s40.i, 8.0f, (f32)p->s34.i);
    y = easeInOutCurve(2, 0.5f + (f32)p->s3C.i, 0.5f + (f32)p->s44.i, 8.0f, (f32)p->s34.i);
    mapPositionSet(p->unit, x, y);
    if (p->s34.i >= 8) {
#if TARGET_PC && defined(__cplusplus)
        unitAnimRecordStart(p->unit, -1, 0x10, 0, 0);
#else
        unitAnimRecordStart(p->unit, (void*)-1, 0x10, 0, 0);
#endif
        *(u8*)&p->s48 = 1;
        nodeUnblock(p);
    }
}

static inline void Face(MapUnit* a, MapUnit* b, void* p) {
    if (b) {
        unitTurnAnimStart(a, 0x10, 0, (f32)(int)unitHeadingToUnit(a, b), p);
    }
}
void muRescueStart(UProc* p) {
    MapUnit* q;
    p->s44.f = 0.0f;
    q = p->s34.m;
    p->s38.f = q->x;
    p->s3C.f = q->y;
    Face(p->unit, q, p);
    Face(p->s34.m, p->unit, p);
    unitModelSetAlpha(p->s34.m, 0xFF);
}

static inline f32 L(f32 a, f32 b, int n, f32 t) { return easeInOutCurve(2, a, b, (f32)n, t); }

void procMuDropUpdate(UProc* p) {
    int n = 0x10;
    int a;
    f32 x, y;
    p->s4C.f += 1.0f;
    a = easeInOutCurve(2, 0.0f, 255.0f, (f32)n, p->s4C.f);
    x = easeInOutCurve(2, p->s38.f, p->s44.f, (f32)n, p->s4C.f);
    y = easeInOutCurve(2, p->s3C.f, p->s48.f, (f32)n, p->s4C.f);
    mapPositionSet(p->s34.m, x, y);
    unitModelSetAlpha(p->s34.m, a);
    if (p->s4C.f == (f32)n) {
        nodeUnblock(p);
    }
}

void procMuDropInit(UProc* p) {
    MapUnit* u;
    p->s4C.f = 0.0f;
    u = p->unit;
    p->s38.f = u->x;
    p->s3C.f = u->y;
    mapPositionSet(p->s34.m, p->s38.f, p->s3C.f);
    u = p->unit;
    {
    int y = p->s48.f;
    int x = p->s44.f;
    unitTurnAnimStart(u, 0x10, 0, (f32)(int)unitHeadingToPoint(u, 0.5f + (f32)x, 0.5f + (f32)y), p);
    }
    p->s34.m->angle = 64.0f * unitHeadingToPoint(p->s34.m, p->s44.f, p->s48.f);
    unitModelSetAlpha(p->s34.m, 0);
}

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct MC { u8 pad[0x30]; FE10_P32(MapUnit) u; } MC;
#else
typedef struct MC { u8 pad[0x30]; MapUnit* u; } MC;
#endif

void procMuSendUpdate(UProc* p) {
    int n;
    int a;
    f32 x, y;
    int m = 8;
    p->s50.f += 1.0f;
    if (p->s50.f < (f32)m) {
        a = easeInOutCurve(2, 0.0f, 255.0f, (f32)m, p->s50.f);
    } else {
        a = easeInOutCurve(2, 255.0f, 0.0f, (f32)m, p->s50.f - (f32)m);
    }
    n = 0x10;
    x = easeInOutCurve(2, p->s3C.f, p->s48.f, (f32)n, p->s50.f);
    y = easeInOutCurve(2, p->s40.f, p->s4C.f, (f32)n, p->s50.f);
    mapPositionSet(p->s34.m, x, y);
    unitModelSetAlpha(p->s34.m, a);
    if (p->s50.f == (f32)n) {
        nodeUnblock(p);
    }
}

void warpEffectChainStart(UProc* p) {
    switch (p->s34.h & 3) {
    case 0:
    case 2:
        procScriptGotoState(p, 0);
        return;
    case 1:
        procScriptGotoState(p, 1);
        return;
    }
}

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

void procMuTackleInit(UProc* p) {
    unitAnimFilesPreloadByName(p->unit, (char*)lbl_80367D50 + 0x33);
    if (p->s34.m) {
        Face(p->unit, p->s34.m, p);
        unitAnimFilesPreloadByName(p->s34.m, (char*)lbl_80367D50 + 0x15);
        {
            MapUnit* q = p->s34.m;
            p->s38.i = q->x;
            p->s3C.i = q->y;
        }
    } else {
        MapUnit* u = p->unit;
        unitTurnAnimStart(u, 0x10, 0, (f32)(int)unitHeadingToPoint(u, 0.5f + (f32)p->s40.i, 0.5f + (f32)p->s44.i), p);
        p->s38.i = p->s40.i;
        p->s3C.i = p->s44.i;
    }
    {
        int dx = fn_8028DB44(p->s40.i - p->s38.i);
        int d = dx + fn_8028DB44(p->s44.i - p->s3C.i);
        char* b = (char*)lbl_80367D50;
        char* n;
        n = b + 0x28;
        if (d >= 2) n = b + 0x1E;
        effectRecordPreload(n);
    }
    p->s48.f = 0.0f;
}

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct EvC { u8 pad[0x30]; struct EvC_ctl_t { u8 pad[0x9C]; FE10_P32(void) cb; }; FE10_P32(EvC_ctl_t) ctl; } EvC;
#else
typedef struct EvC { u8 pad[0x30]; struct { u8 pad[0x9C]; void* cb; }* ctl; } EvC;
#endif
void warpEffectChainInitTarget(UProc* p) {
    f32 x, y, z;
    MapUnit* u;
    char* n;
    EvC* c;
    mapPositionSet(p->unit, 0.5f + (f32)p->s38.i, 0.5f + (f32)p->s3C.i);
    unitModelSetAlpha(p->unit, 0);
    u = p->unit;
    x = u->x;
    y = u->y;
    z = u->z;
    if (skillTableHasName((u8*)u + 0x12C, lbl_804CA524)) {
        u8 k = *((u8*)u + 0x118);
#if TARGET_PC
        if ((s8)k == -1) k = *(((u8*)fe10_p32(*(u32*)((u8*)u + 0xEC))) + 0xE1);
#else
        if ((s8)k == -1) k = *(*(u8**)((u8*)u + 0xEC) + 0xE1);
#endif
        switch ((s8)k) {
        case 1:
            n = (char*)lbl_80367D50 + 0xAD;
            break;
        case 2:
            n = (char*)lbl_80367D50 + 0xC1;
            break;
        case 3:
            n = (char*)lbl_80367D50 + 0xD5;
            break;
        default:
            n = (char*)lbl_80367D50 + 0xE9;
            break;
        }
    } else {
        n = (char*)lbl_80367D50 + 0xFB;
    }
    c = effectSpawnByName(n, p);
    if (c) {
        effectSetPosition(c, x, y, z);
        c->ctl->cb = warpTargetFlashStart;
        if (p->s34.h & 0x10) {
            procFocusSpawn(x, y, 0, 0, c);
        }
    }
}
