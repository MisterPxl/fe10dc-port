#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
/* FE10_PROTO: host-only declaration */ typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
#endif
#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
/* FE10_PROTO: host-only declaration */ typedef struct R21D8 { u8 pad[0x30]; FE10_P32(MapUnit) u; u8 b34; u8 b35; u8 b36; } R21D8;
#else
typedef struct R21D8 { u8 pad[0x30]; MapUnit* u; u8 b34; u8 b35; u8 b36; } R21D8;
#endif

#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
typedef struct Turn {   /* FE10_PROTO: host-only declaration */
    u8 pad[0x30];
    FE10_P32(MapUnit) u;  /* 0x30 */
    u8 pad34[4];
    s32 n;       /* 0x38 */
    s32 t;       /* 0x3C */
    u8 pad40[8];
    f32 from;    /* 0x48 */
    f32 to;      /* 0x4C */
    f32 target;  /* 0x50 */
} Turn;
#else
typedef struct Turn {
    u8 pad[0x30];
    MapUnit* u;  /* 0x30 */
    u8 pad34[4];
    s32 n;       /* 0x38 */
    s32 t;       /* 0x3C */
    u8 pad40[8];
    f32 from;    /* 0x48 */
    f32 to;      /* 0x4C */
    f32 target;  /* 0x50 */
} Turn;
#endif

/* Jump process (guessed), 8010403C..801045F4. */
#if TARGET_PC && defined(__cplusplus)   /* host (C file compiled as C++): Wii layout, 32-bit pointer slots */
typedef struct Jump {   /* FE10_PROTO: host-only declaration */
    u8 pad[0x30];
    FE10_P32(MapUnit) u; /* 0x30 */
    s16 dir;    /* 0x34 */
    u8 pad36[4];
    s16 x;      /* 0x3A */
    s16 y;      /* 0x3C */
    u8 pad3E[6];
    f32 f44;    /* 0x44 */
    f32 f48, f4C, f50; /* 0x48 */
    f32 f54, f58, f5C; /* 0x54 */
    f32 f60;    /* 0x60 */
    s16 t;      /* 0x64 */
    s16 dur;    /* 0x66 */
    s16 speed;  /* 0x68 */
    u8 b6A;
    u8 b6B;     /* 0x6B */
} Jump;
#else
typedef struct Jump {
    u8 pad[0x30];
    MapUnit* u; /* 0x30 */
    s16 dir;    /* 0x34 */
    u8 pad36[4];
    s16 x;      /* 0x3A */
    s16 y;      /* 0x3C */
    u8 pad3E[6];
    f32 f44;    /* 0x44 */
    f32 f48, f4C, f50; /* 0x48 */
    f32 f54, f58, f5C; /* 0x54 */
    f32 f60;    /* 0x60 */
    s16 t;      /* 0x64 */
    s16 dur;    /* 0x66 */
    s16 speed;  /* 0x68 */
    u8 b6A;
    u8 b6B;     /* 0x6B */
} Jump;
#endif

extern u8 lbl_80367D50[];
extern u8 lbl_80385090[];
extern u8 lbl_803850C8[];
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
extern void unitProcNodeSameUnitFind(void* a, void* b);
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800893E4(a0, a1, a2) (fe10_anyptr{nodeTableFirstResultForScript(a0, a1, a2)})   /* C file compiled as C++ */
#endif
extern void* procCreate(void*, void*);
#if TARGET_PC && defined(__cplusplus)
#define fn_80081050(a0, a1) (fe10_anyptr{procCreate(a0, a1)})   /* C file compiled as C++ */
#endif
extern void* procChildSpawnByPriority(void*, void*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800811E4(a0, a1) (fe10_anyptr{procChildSpawnByPriority(a0, a1)})   /* C file compiled as C++ */
#endif
extern int unitSideFromFlags(MapUnit*);
extern int unitAnimRecordHasSlotByName(MapUnit*, char*);
extern void unitAnimFilesPreloadByName(MapUnit*, char*);
#if TARGET_PC
extern FE10_PROTO int animModeIndexByName(char*);
#else
extern void* animModeIndexByName(char*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800F0994(a0) (fe10_anyptr{animModeIndexByName(a0)})   /* C file compiled as C++ */
#endif
#endif
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, int, int, int, void *);
#else
extern void unitAnimRecordStart(MapUnit*, void*, int, int, int);
#endif
extern void procScriptGotoState(void*, int);
extern void nodeUnblock(void*);
extern void effectRecordPreload(char*);
extern void unitModelFilesPreload(MapUnit*, int);
extern int unitTurnStepCompute(MapUnit*, int, f32);
#if TARGET_PC
extern FE10_PROTO void procMuRotateInit(void*, MapUnit*, unsigned short);
#else
extern void procMuRotateInit(void*, MapUnit*, void*);
#endif
extern f32 lerpFloat(f32, f32, f32, f32);

static inline int State(R21D8* p) {
    if (p->b34 == 0) return 2;
    if (p->b36) {
        if (unitSideFromFlags(p->u) == 2) return 1;
    }
    return 0;
}

void procMuTransformInit(R21D8* p) {
    if (State(p) == 0) {
        char* s = (char*)lbl_80367D50;
        if (unitAnimRecordHasSlotByName(p->u, s + 0x107)) {
            unitAnimFilesPreloadByName(p->u, s + 0x107);
        }
    }
    switch (State(p)) {
    case 0:
    case 1:
        effectRecordPreload((char*)lbl_80367D50 + 0x10C);
        p->u->flags |= 4;
        unitModelFilesPreload(p->u, 0);
        p->u->flags &= ~4;
        break;
    }
}

static inline void PA(MapUnit* u, char* name, int a, int b, int c) {
#if TARGET_PC && defined(__cplusplus)
    unitAnimRecordStart(u, animModeIndexByName(name), a, b, (void*)(intptr_t)c);
#else
    unitAnimRecordStart(u, animModeIndexByName(name), a, b, c);
#endif
}
static inline void Fx(MapUnit* u, void* parent) {
    Probe s;
    R21D8* q;
    s.a = u;
    nodeTableFirstResultForScript(lbl_80385090, unitProcNodeSameUnitDestroy, &s);
    if (parent == 0) parent = (void*)3;
    q = procCreate(lbl_80385090, parent);
    q->u = u;
}


void* unitTurnAnimStart(MapUnit* u, int n, void* b, f32 ang, void* parent) {
    f32 f;
    int w;
    if (*(u16*)((u8*)u + 0x110) & 1) return 0;
    w = ang / 360.0f;
    f = ang - (f32)(w * 360);
    if (n < 0) n = unitTurnStepCompute(u, n, f);
    if (n == 0) {
        Probe s;
        s.a = u;
        nodeTableFirstResultForScript(lbl_803850C8, unitProcNodeSameUnitDestroy, &s);
        u->angle = 64.0f * f;
        return 0;
    } else {
        Probe s;
        Turn* q;
        s.a = u;
        q = nodeTableFirstResultForScript(lbl_803850C8, unitProcNodeSameUnitFind, &s);
        if (q) {
            if (q->target == f) return 0;
        } else {
            if (f == 0.015625f * (f32)u->angle) return 0;
            q = procChildSpawnByPriority(lbl_803850C8, parent);
#if TARGET_PC && defined(__cplusplus)
            procMuRotateInit(q, u, (unsigned short)(uintptr_t)b);
#else
            procMuRotateInit(q, u, b);
#endif
        }
        q->t = 0;
        q->n = n;
        q->target = f;
        q->from = 0.015625f * (f32)q->u->angle;
        q->to = f;
        if ((f32)__fabs(q->from - f) > 180.0f) {
            if (q->from > q->to) {
                q->to += 360.0f;
            } else {
                q->from += 360.0f;
            }
        }
        return q;
    }
}

static inline int DirX(u8 d) {
    switch (d) {
    case 1: return -1;
    case 2: return 1;
    }
    return 0;
}
static inline int DirY(u8 d) {
    switch (d) {
    case 4: return 1;
    case 8: return -1;
    }
    return 0;
}
static inline int Scale(int t, f32 k) { return (f32)t * k; }


void procMuBumpReturnUpdate(Jump* p) {
    f32 x, y, z;
    MapUnit* u;
    if (p->b6B) {
        nodeUnblock(p);
        return;
    }
    p->t++;
    x = lerpFloat(p->f48, p->f54, (f32)p->dur, (f32)p->t);
    y = lerpFloat(p->f4C, p->f58, (f32)p->dur, (f32)p->t);
    z = lerpFloat(p->f50, p->f5C, (f32)p->dur, (f32)p->t);
    u = p->u;
    u->x = x;
    u->y = y;
    u->z = z;
    if (p->t >= p->dur) {
        nodeUnblock(p);
    }
}
