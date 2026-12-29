#include "game/names.h"
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

#if TARGET_PC && defined(__cplusplus)   /* host (compiled as C++): Wii-layout process / table structs */
/* FE10_PROTO: host-only declaration */ typedef struct Probe { u8 pad[0x30]; FE10_P32(void) a; } Probe;
typedef struct R4248 {   /* FE10_PROTO: host-only declaration */
    u8 pad[0x30];
    FE10_P32(MapUnit) u;
    s32 a;      /* 0x34 */
    s32 n;      /* 0x38 */
    f32 f;      /* 0x3C */
    u16 fl;     /* 0x40 */
    u8 pad42[0x29];
    u8 b6B;     /* 0x6B */
    u8 b6C;     /* 0x6C */
} R4248;

typedef struct SlotEnt {   /* FE10_PROTO: host-only declaration */
    FE10_P32(void) key;
    u8 b4;
    u8 r5 : 7;   /* clang allocates bit-fields from the LSB, MWCC from the MSB: f5 is bit 7 */
    u8 f5 : 1;
    u8 pad6[0x22];
} SlotEnt;
typedef struct SlotTbl {   /* FE10_PROTO: host-only declaration */
    s32 count;
    FE10_P32(SlotEnt) ents;
} SlotTbl;
#else
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
typedef struct R4248 {
    u8 pad[0x30];
    MapUnit* u;
    s32 a;      /* 0x34 */
    s32 n;      /* 0x38 */
    f32 f;      /* 0x3C */
    u16 fl;     /* 0x40 */
    u8 pad42[0x29];
    u8 b6B;     /* 0x6B */
    u8 b6C;     /* 0x6C */
} R4248;

typedef struct SlotEnt {
    void* key;
    u8 b4;
    u8 f5 : 1;
    u8 r5 : 7;
    u8 pad6[0x22];
} SlotEnt;
typedef struct SlotTbl {
    s32 count;
    SlotEnt* ents;
} SlotTbl;
#endif

extern u8 lbl_80367D50[];
extern u8 lbl_80385090[];
extern u8 lbl_80385678[];
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
extern void* procCreate(void*, void*);
#if TARGET_PC && defined(__cplusplus)
#define fn_80081050(a, b) (fe10_anyptr{procCreate(a, b)})   /* C file compiled as C++ */
#endif
extern void* procChildSpawnByPriority(void*, void*);
#if TARGET_PC && defined(__cplusplus)
#define fn_800811E4(a, b) (fe10_anyptr{procChildSpawnByPriority(a, b)})   /* C file compiled as C++ */
#endif
#if TARGET_PC
extern FE10_PROTO int animModeIndexByName(char*);
#else
extern void* animModeIndexByName(char*);
#endif
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, int, int, u16, void*);
#else
extern void unitAnimRecordStart(MapUnit*, void*, int, u16, void*);
#endif
extern void nodeUnblock(void*);
extern int* animModeRecordAt(s32);
#if TARGET_PC   /* name table lbl_804CB7C0: big-endian file data, word 0 = name pointer */
#define FE10_NP(...) ((char*)fe10_p32(__builtin_bswap32((u32)(__VA_ARGS__))))
#else
#define FE10_NP(...) __VA_ARGS__
#endif
#if TARGET_PC
extern FE10_PROTO void unitAnimModeApplyByName(MapUnit*, char *);
#else
extern void unitAnimModeApplyByName(MapUnit*, int);
#endif
extern void unitAnimJumpToEnd(MapUnit*);
extern void unitModelSetFlag10(MapUnit*, int);
extern void unitModelSetFlag8(MapUnit*, int);
extern void unitModelSetFlag20(MapUnit*, int);
extern void unitModelSetAnimSpeed(MapUnit*, f32);
#if TARGET_PC
extern FE10_PROTO void unitAnimFilesPreloadByName(MapUnit*, char *);
extern FE10_PROTO int unitAnimFilesReadyByName(MapUnit*, char *);
#else
extern void unitAnimFilesPreloadByName(MapUnit*, int);
extern int unitAnimFilesReadyByName(MapUnit*, int);
#endif
extern void itemSlotAssign(SlotEnt*, SlotEnt*);
extern void itemSlotClearReturnSelf(SlotEnt*);
extern void itemSlotInitByName(SlotEnt*, void*);
extern void itemSlotDtor(SlotEnt*, int);
extern void* itemRecordByName(void*);
#if TARGET_PC && defined(__cplusplus)
#define fn_8010B228(a) (fe10_anyptr{itemRecordByName(a)})   /* C file compiled as C++ */
#endif

static inline void PA4(MapUnit* u, char* name, int n, void* p) {
    int fl = 0xE003;
    unitAnimRecordStart(u, animModeIndexByName(name), n, (u16)fl, p);
}
void procMuBumpUpdate(R4248* p) {
    MapUnit* u = p->u;
    if (*(u32*)((u8*)u + 0x28) & 2) {
        int n = 4;
        if (p->b6C) n = 2;
        if (p->b6B) {
            PA4(u, (char*)lbl_80367D50 + 0x138, n, p);
        } else {
            PA4(u, (char*)lbl_80367D50 + 5, n, p);
        }
        nodeUnblock(p);
    }
}

static inline void Restore(MapUnit* u, s32 a, u16 fl) {
    if (u) {
        u->flags &= 0x7FFF;
        if (a >= 0) {
            unitAnimModeApplyByName(u, FE10_NP(*animModeRecordAt(a)));
            unitAnimJumpToEnd(u);
            if (fl & 1) {
                unitModelSetFlag10(u, 1);
                unitModelSetFlag8(u, 1);
            }
            if (fl & 4) {
                unitModelSetFlag20(u, 1);
            }
        }
        unitModelSetAnimSpeed(u, 1.0f);
    }
}
void procUnitAnimRecordEnd(R4248* p) {
    Restore(p->u, p->a, p->fl);
}

static inline void Fx(MapUnit* u, void* parent) {
    Probe s;
    R4248* q;
    s.a = u;
    nodeTableFirstResultForScript(lbl_80385090, unitProcNodeSameUnitDestroy, &s);
    if (parent == 0) parent = (void*)3;
    q = procCreate(lbl_80385090, parent);
    q->u = u;
}
int procUnitAnimRecordStartCond(R4248* p) {
#if TARGET_PC
    char* a = FE10_NP(*animModeRecordAt(p->a));
#else
    int a = *animModeRecordAt(p->a);
#endif
    unitAnimFilesPreloadByName(p->u, a);
    if (unitAnimFilesReadyByName(p->u, a)) {
        u16 fl = p->fl;
        u16 x = 0;
        if (fl & 1) x |= 8;
        if (fl & 2) x |= 4;
        if (fl & 4) x |= 0x10;
#if TARGET_PC
        unitAnimRecordStart(p->u, p->a, p->n, x, p);
#else
        unitAnimRecordStart(p->u, (void*)p->a, p->n, x, p);
#endif
        unitModelSetAnimSpeed(p->u, p->f);
        Fx(p->u, p);
        p->a = -1;
        return 0;
    }
    return 1;
}

void* unitAnimRecordSpawn(MapUnit* u, s32 a, s32 n, int fl, void* parent, f32 f) {
    Probe s;
    R4248* q;
    s.a = u;
    nodeTableFirstResultForScript(lbl_80385678, unitProcNodeSameUnitDestroy, &s);
    if (n == 0) {
        Restore(u, a, fl);
        return 0;
    }
    q = procChildSpawnByPriority(lbl_80385678, parent);
    q->u = u;
    q->a = a;
    q->f = f;
    q->n = n;
    q->fl = fl;
    u->flags |= 0x8000;
    return q;
}

static inline int FindFree(SlotTbl* t) {
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key == 0) {
            return i;
        }
    }
    return -1;
}
int itemListAddItem(SlotTbl* t, SlotEnt* e) {
    int i;
    e->f5 = 0;
    i = FindFree(t);
    if (i < 0) return 0;
    itemSlotAssign(&t->ents[i], e);
    return 1;
}
static inline int Add(SlotTbl* t, SlotEnt* e) {
    int i;
    e->f5 = 0;
    i = FindFree(t);
    if (i < 0) return 0;
    itemSlotAssign(&t->ents[i], e);
    return 1;
}
int itemListAddItemByName(SlotTbl* t, void* key) {
    SlotEnt o;
    int r;
    itemSlotClearReturnSelf(&o);
    itemSlotInitByName(&o, key);
    r = Add(t, &o);
    itemSlotDtor(&o, -1);
    return r;
}
static inline int FindKey(SlotTbl* t, void* key) {
    int i;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key == key) {
            return i;
        }
    }
    return -1;
}
int itemListFindItemByName(SlotTbl* t, void* x) {
    return FindKey(t, itemRecordByName(x));
}
