#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

#if TARGET_PC
typedef struct SlotEnt {   /* FE10_PROTO: host-only declaration */
    FE10_P32(void) key;
    u8 pad4[0x24];
} SlotEnt;
#else
typedef struct SlotEnt {
    void* key;
    u8 pad4[0x24];
} SlotEnt;
#endif

#if TARGET_PC
typedef struct SlotTbl {   /* FE10_PROTO: host-only declaration */
    s32 count;
    FE10_P32(SlotEnt) ents;
} SlotTbl;
#else
typedef struct SlotTbl {
    s32 count;
    SlotEnt* ents;
} SlotTbl;
#endif

extern void itemSlotClear(SlotEnt*);
extern void itemSlotWriteToSave(SlotEnt*, void*);
extern void itemSlotReadFromSave(SlotEnt*, void*);
extern SlotTbl lbl_804CB750;
extern void* procChildSpawnByPriority(void*, void*);
#if TARGET_PC
#define fn_800811E4(a, b) (fe10_anyptr{procChildSpawnByPriority(a, b)})   /* FE10_PROTO: C file compiled as C++ */
#endif
extern u8 lbl_803853E8[];
extern u8 lbl_80385518[];
extern void procScriptGotoState(void*, int);
extern void nodeUnblock(void*);
extern void unitAnimModeApply(void*, int);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(void*, int, int, int, void *);
#else
extern void unitAnimRecordStart(void*, int, int, int, int);
#endif

#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P3034 { u8 pad[0x30]; FE10_P32(void) a; FE10_P32(void) b; } P3034;
#else
typedef struct P3034 { u8 pad[0x30]; void* a; void* b; } P3034;
#endif

void itemListClear(SlotTbl* t) {
    int i;
    for (i = 0; i < t->count; i++) {
        itemSlotClear(&t->ents[i]);
    }
}
void itemListWrite(SlotTbl* t, void* a) {
    int i;
    for (i = 0; i < t->count; i++) {
        itemSlotWriteToSave(&t->ents[i], a);
    }
}
void itemListRead(SlotTbl* t, void* a) {
    int i;
    for (i = 0; i < t->count; i++) {
        itemSlotReadFromSave(&t->ents[i], a);
    }
}
void convoyClear(void) {
    int i, off;
    for (i = 0, off = 0; i < lbl_804CB750.count; off += 0x28, i++) {
        itemSlotClear((SlotEnt*)((u8*)lbl_804CB750.ents + off));
    }
}
void convoyWrite(void* a) {
    int i, off;
    for (i = 0, off = 0; i < lbl_804CB750.count; off += 0x28, i++) {
        itemSlotWriteToSave((SlotEnt*)((u8*)lbl_804CB750.ents + off), a);
    }
}
void convoyRead(void* a) {
    int i, off;
    for (i = 0, off = 0; i < lbl_804CB750.count; off += 0x28, i++) {
        itemSlotReadFromSave((SlotEnt*)((u8*)lbl_804CB750.ents + off), a);
    }
}
void muRescueSpawn(void* a, void* b, void* c) {
    P3034* p = procChildSpawnByPriority(lbl_803853E8, c);
    p->a = a;
    p->b = b;
}
void
#if TARGET_PC
*
#endif
muRescueSpawnAlt(void* a, void* b, void* c) {
    P3034* p = procChildSpawnByPriority(lbl_803853E8, c);
    p->a = a;
    p->b = b;
#if TARGET_PC
    return p;
#endif
}
void procMuDeadSpawn(void* a, void* c) {
    P3034* p = procChildSpawnByPriority(lbl_80385518, c);
    p->a = a;
}
void unitAnimRecordStartOrReset(void* a, int n) {
    if (n < 0) n = 8;
    if (n == 0) {
        unitAnimModeApply(a, -1);
    } else {
        unitAnimRecordStart(a, -1, n, 0x20, 0);
    }
}

#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
#endif
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
#if TARGET_PC
extern FE10_PROTO void* procCreate(void*, void *);
#define fn_80081050(a, b) (fe10_anyptr{procCreate(a, b)})   /* FE10_PROTO: C file compiled as C++ */
#else
extern void* procCreate(void*, int);
#endif
extern void* spriteCreateActive(void*, void*);
extern u8 lbl_80385090[];
extern u8 lbl_803851C8[];
extern u8 lbl_80385290[];
extern u8 lbl_803853A0[];
extern u8 lbl_8038541C[];
extern u8 lbl_80385450[];
extern u8 lbl_80385198[];
extern u8 lbl_803854D0[];
extern u8 lbl_80385484[];
extern u8 lbl_803855CC[];
extern u8 lbl_803EC898[];
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
extern void unitProcNodeSameUnitFind(void* a, void* b);
extern void unitMapPositionRefresh(void*, void*, int);
extern void muWalkProcSetup(void*, void*, int);
extern void muWalkRouteAppend(void*, void*);
extern void directionListHeightsSample(void*);
extern void* moveTrailOf(void*);
extern f32 mapHeightAt(void*, f32, f32);
extern int unitFigureIsShown(void*);
extern int mapVisualizeIsUnheld(void);
extern void mapPositionSet(MapUnit*, f32, f32);
extern void unitModelSetAnimSpeed(MapUnit*, f32);

#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct PC { u8 pad[0x30]; FE10_P32(void) a; GXColor c; } PC;
#else
typedef struct PC { u8 pad[0x30]; void* a; GXColor c; } PC;
#endif

void* unitCueReplace(
#if TARGET_PC
void* a, void* n
#else
void* a, int n
#endif
) {
    Probe s;
    s.a = a;
    nodeTableFirstResultForScript(lbl_80385090, unitProcNodeSameUnitDestroy, &s);
#if TARGET_PC
    if (n == 0) n = (void*)3;
#else
    if (n == 0) n = 3;
#endif
    {
    P3034* p = procCreate(lbl_80385090, n);
    p->a = a;
    return p;
    }
}
void unitTraceSpawn(
#if TARGET_PC
void* a, GXColor c, void* n
#else
void* a, GXColor c, int n
#endif
) {
    Probe s;
    PC* p;
    s.a = a;
    nodeTableFirstResultForScript(lbl_803851C8, unitProcNodeSameUnitDestroy, &s);
#if TARGET_PC
    if (n == 0) n = (void*)3;
#else
    if (n == 0) n = 3;
#endif
    p = procCreate(lbl_803851C8, n);
    p->a = a;
    p->c = c;
}
#pragma use_lmw_stmw on
static inline void* GetOrMake(void* a, int fl, void* parent) {
    Probe s;
    void* p;
    s.a = a;
    p = nodeTableFirstResultForScript(lbl_80385290, unitProcNodeSameUnitFind, &s);
    if (p == 0) {
        p = spriteCreateActive(lbl_80385290, parent);
        muWalkProcSetup(p, a, fl);
    }
    return p;
}
void* muWalkSpawnForTrail(void* a, void* parent) {
    void* b = moveTrailOf(lbl_803EC898);
    Probe s;
    void* p;
    s.a = a;
    p = nodeTableFirstResultForScript(lbl_80385290, unitProcNodeSameUnitFind, &s);
    if (p == 0) {
        p = spriteCreateActive(lbl_80385290, parent);
        muWalkProcSetup(p, a, 0x240);
    }
    muWalkRouteAppend(p, b);
    directionListHeightsSample(p);
    return p;
}
#pragma use_lmw_stmw off
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P354C { u8 pad[0x30]; FE10_P32(void) a; FE10_P32(void) b; u8 pad38[8]; s32 c; s32 d; u8 pad48[4]; s32 e; s32 f; u8 g; u8 h; } P354C;
#else
typedef struct P354C { u8 pad[0x30]; void* a; void* b; u8 pad38[8]; s32 c; s32 d; u8 pad48[4]; s32 e; s32 f; u8 g; u8 h; } P354C;
#endif
void* muTackleSpawn(void* a, void* b, s32 c, s32 d, void* parent) {
    P354C* p = procChildSpawnByPriority(lbl_803853A0, parent);
    p->a = a;
    p->b = b;
    p->c = c;
    p->d = d;
    p->e = 0;
    p->f = 0;
    p->g = 0;
    p->h = 0;
    return p;
}
#pragma use_lmw_stmw on
void* muTackleSpawnWithCallback(void* a, s32 e, s32 f, s32 c, s32 d, void* parent) {
    P354C* p = procChildSpawnByPriority(lbl_803853A0, parent);
    p->a = a;
    p->b = 0;
    p->c = c;
    p->d = d;
    p->e = e;
    p->f = f;
    p->g = 0;
    p->h = 0;
    return p;
}
#pragma use_lmw_stmw off
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P36D0 { u8 pad[0x30]; FE10_P32(void) a; FE10_P32(void) b; u8 pad38[0xC]; f32 x; f32 y; } P36D0;
#else
typedef struct P36D0 { u8 pad[0x30]; void* a; void* b; u8 pad38[0xC]; f32 x; f32 y; } P36D0;
#endif
void* muDropSpawn(void* a, void* b, int x, int y, void* parent) {
    P36D0* p = procChildSpawnByPriority(lbl_8038541C, parent);
    p->a = a;
    p->b = b;
    p->x = 0.5f + (f32)x;
    p->y = 0.5f + (f32)y;
    return p;
}
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P3778 { u8 pad[0x30]; FE10_P32(void) a; FE10_P32(void) c; FE10_P32(void) b; } P3778;
#else
typedef struct P3778 { u8 pad[0x30]; void* a; void* c; void* b; } P3778;
#endif
void* muSendSpawn(void* a, void* b, void* c, void* parent) {
    P3778* p = procChildSpawnByPriority(lbl_80385450, parent);
    p->a = a;
    p->c = c;
    p->b = b;
    return p;
}
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P37D4 { u8 pad[0x30]; FE10_P32(void) a; f32 x; f32 y; f32 v; f32 x2; f32 y2; f32 v2; } P37D4;
#else
typedef struct P37D4 { u8 pad[0x30]; void* a; f32 x; f32 y; f32 v; f32 x2; f32 y2; f32 v2; } P37D4;
#endif
void* muThrowSpawn(void* a, int x, int y, int x2, int y2, void* parent) {
    P37D4* p = procChildSpawnByPriority(lbl_80385198, parent);
    p->a = a;
    p->x = 0.5f + (f32)x;
    p->y = 0.5f + (f32)y;
    p->v = mapHeightAt(lbl_803EC898, p->x, p->y);
    p->x2 = 0.5f + (f32)x2;
    p->y2 = 0.5f + (f32)y2;
    p->v2 = mapHeightAt(lbl_803EC898, p->x2, p->y2);
    return p;
}
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P38D0 { u8 pad[0x30]; FE10_P32(void) a; u8 b34; u8 b35; u8 b36; } P38D0;
#else
typedef struct P38D0 { u8 pad[0x30]; void* a; u8 b34; u8 b35; u8 b36; } P38D0;
#endif
void* muTransformSpawn(void* a, void* parent) {
    P38D0* p = procChildSpawnByPriority(lbl_803854D0, parent);
    p->a = a;
    p->b35 = 0;
    p->b34 = 1;
    p->b36 = 1;
    if (unitFigureIsShown(a) == 0) p->b34 = 0;
    if (mapVisualizeIsUnheld() == 0) p->b34 = 0;
    return p;
}
void* muTransformSpawnAlt(void* a, void* parent) {
    P38D0* p = procChildSpawnByPriority(lbl_803854D0, parent);
    p->a = a;
    p->b35 = 0;
    p->b34 = 1;
    p->b36 = 0;
    if (unitFigureIsShown(a) == 0) p->b34 = 0;
    if (mapVisualizeIsUnheld() == 0) p->b34 = 0;
    return p;
}
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P3CE4 { u8 pad[0x30]; FE10_P32(void) a; u16 b; FE10_P32(void) c; FE10_P32(void) d; } P3CE4;
#else
typedef struct P3CE4 { u8 pad[0x30]; void* a; u16 b; void* c; void* d; } P3CE4;
#endif
void* mapUnitWarpStart(void* a, int b, void* c, void* d, void* parent) {
    P3CE4* p = procChildSpawnByPriority(lbl_80385484, parent);
    p->b = b;
    p->a = a;
    p->c = c;
    p->d = d;
    return p;
}
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P431C { u8 pad[0x30]; FE10_P32(MapUnit) u; u8 pad34[0x10]; f32 v44; u8 pad48[0x23]; u8 b6B; } P431C;
#else
typedef struct P431C { u8 pad[0x30]; MapUnit* u; u8 pad34[0x10]; f32 v44; u8 pad48[0x23]; u8 b6B; } P431C;
#endif
static inline void ZeroOff(MapUnit* u) {
    u->offX = 0.0f;
    u->offY = 0.0f;
    u->offZ = 0.0f;
}
static inline void SetPos(MapUnit* u, f32 dx, f32 dy, f32 z) {
    u->x = u->x + dx;
    u->y = u->y + dy;
    u->z = z;
}
void procMuBumpSlideInit(P431C* p) {
    if (p->b6B == 0) {
        f32 ox, x, oy, y, z;
        MapUnit* u = p->u;
        z = p->v44;
        ox = u->offX;
        x = u->x;
        oy = u->offY;
        y = u->y;
        x = x + ox;
        y = y + oy;
        u->x = x;
        u->y = y;
        u->z = z;
        ZeroOff(p->u);
    }
}
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P45F4 { u8 pad[0x30]; FE10_P32(MapUnit) u; u8 pad34[6]; s16 x; s16 y; } P45F4;
#else
typedef struct P45F4 { u8 pad[0x30]; MapUnit* u; u8 pad34[6]; s16 x; s16 y; } P45F4;
#endif
void procMuBumpEnd(P45F4* p) {
    mapPositionSet(p->u, 0.5f + (f32)p->x, 0.5f + (f32)p->y);
    ZeroOff(p->u);
    unitAnimRecordStart(p->u, -1, 8, 0, 0);
    unitModelSetAnimSpeed(p->u, 1.0f);
    p->u->flags |= 0x3C0;
}
typedef struct CharFlags { u8 pad0[0x14]; u8 b14; } CharFlags;
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct CharDesc { u8 pad0[0x10]; FE10_BP32(CharFlags) sub; } CharDesc;
#else
typedef struct CharDesc { u8 pad0[0x10]; CharFlags* sub; } CharDesc;
#endif
extern CharDesc* unitAnimRecordForUnit(MapUnit*);
#if TARGET_PC
/* FE10_PROTO: host-only declaration */ typedef struct P46B0 { u8 pad[0x30]; FE10_P32(MapUnit) u; u16 b; u8 pad36[0x32]; s16 h; u8 pad6A[2]; u8 c; } P46B0;
#else
typedef struct P46B0 { u8 pad[0x30]; MapUnit* u; u16 b; u8 pad36[0x32]; s16 h; u8 pad6A[2]; u8 c; } P46B0;
#endif
void* muClimbSpawn(MapUnit* u, int b, int c, void* parent) {
    P46B0* p = procChildSpawnByPriority(lbl_803855CC, parent);
    CharDesc* d = unitAnimRecordForUnit(u);
    p->u = u;
    p->b = b;
    p->c = c;
    p->h = d->sub->b14 * 10;
    if (c != 0) p->h = 0x42;
    return p;
}
