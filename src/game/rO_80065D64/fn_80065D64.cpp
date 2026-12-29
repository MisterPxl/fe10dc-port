#include "game/names.h"
/* Map objects ("traps"): list at lbl_803CB770, 80065D64..800677E0. */
#include "game/rO_80065D64/trap.h"
#pragma auto_inline off

extern "C" {
extern void itemSlotClearReturnSelf(void*);
extern void itemSlotDtor(void*, int);
extern void fn_80079210(void*);
extern void fn_8028C0D0(void*, void*, int, int);
extern void* heapAllocMain(int);
#if TARGET_PC
extern FE10_PROTO Trap* fn_8028BE18(void*, p32arg, p32arg, int, int);
#else
extern Trap* fn_8028BE18(void*, int, int, int, int);
#endif
extern void* effectTaskFindById(int);
extern void nodeDestroy(void*);
extern void effectFadeOutStart(void*, int);
#if TARGET_PC
extern FE10_PROTO struct DoorProc * buildDestructionProcSpawn(int, int, int, p32arg);
#else
extern int buildDestructionProcSpawn(int, int, int, int);
#endif
extern void mapUnitsAndFogRefresh(void*);
extern char* strcpy(char*, const char*);
extern unsigned long strlen(const char*);
extern u8 lbl_803CAB38[];
extern u8 lbl_803CB4D0[];
extern u16 effectIdAllocate(void);
#if TARGET_PC
extern FE10_PROTO ptr32<void> sceneryMapProcGet(void);
#else
extern void* sceneryMapProcGet(void);
#endif
#if TARGET_PC
struct Actor { u8 pad[0x30]; FE10_P32(struct Actor2) a30; };
#else
struct Actor { u8 pad[0x30]; struct Actor2* a30; };
#endif
struct Actor2 { u8 pad[4]; u16 h4; u8 pad6[0x18 - 6]; u32 flags; };
extern Actor* effectNodeCreateByNameFlagged(const char*, void*);
extern f32 mapHeightAt(Map*, f32, f32);
extern void effectSetPosition(Actor*, f32, f32, f32);
extern void effectFadeInStart(Actor*, int);

extern void streamWriteU8(void*, u8);
extern void streamWriteU32Be(void*, int);
extern void streamWriteBytes(void*, int, void*);
extern u8 streamReadU8(void*);
extern int streamReadU32Be(void*);
extern void streamReadBytes(void*, int, void*);
extern void mapGridDiamondMask(Map*, int, int, int);
extern void* itemRecordById(u8);
extern void itemSlotInit(void*, void*);
extern void itemSlotSetUses(void*, u8);
extern void __register_global_object(void*, void*, void*);
extern u8 lbl_803CB790[];
extern u8 lbl_803CB780[];
extern char lbl_804CB560[1];

void* slotWrapperInit(void* p) {
    itemSlotClearReturnSelf((u8*)p + 4);
    return p;
}

void* slotWrapperDtor(void* p, int del) {
    if (p != 0) {
        itemSlotDtor((u8*)p + 4, -1);
        if (del > 0) {
            fn_80079210(p);
        }
    }
    return p;
}

void slotWrapperArrayDtor(void) {
    fn_8028C0D0(lbl_803CB4D0, (void*)slotWrapperDtor, 0x30, 0xE);
}

char* mapObjRecordAddressFromBytes(Trap* t) {
    u32 v = t->d[0] + (t->d[1] << 8);
    v += t->d[2] << 16;
    v += t->d[3] << 24;
    return lbl_803CB770.strs + v;
}

static inline const char* TrapModel(Trap* t) {
    switch (t->type) {
    case 0xC:
        return lbl_803621A8;
    case 0x15:
        return lbl_803621A8 + 0x11;
    default:
        return 0;
    }
}

void mapObjEffectSpawn(Trap* t, int arg) {
    const char* m = TrapModel(t);
    if (m != 0) {
        int x = t->x;
        int y = t->y;
        u16 h = effectIdAllocate();
        if (sceneryMapProcGet() != 0) {
            Actor* a = effectNodeCreateByNameFlagged(m, sceneryMapProcGet());
            if (a != 0) {
                a->a30->flags |= 0x1064;
                effectSetPosition(a, 0.5f + (f32)x, 0.5f + (f32)y, mapHeightAt(&lbl_803EC898, x, y) - 0.1f);
                effectFadeInStart(a, arg);
                a->a30->h4 = h;
                t->d[2] = h;
                t->d[3] = h >> 8;
            }
        }
    }
}

static inline void ClearActor(Trap* t, int arg) {
    if (TrapModel(t) != 0) {
        u16 h = t->d[2] + (t->d[3] << 8);
        if (h != 0) {
            void* a = effectTaskFindById(h);
            if (a != 0) {
                if (arg == 0) {
                    nodeDestroy(a);
                } else {
                    effectFadeOutStart(a, arg);
                }
            }
            t->d[2] = 0;
            t->d[3] = 0;
        }
    }
}

void mapObjEffectDismiss(Trap* t, int arg) {
    ClearActor(t, arg);
}

void mapObjTableInit(TrapList* l) {
    l->traps = fn_8028BE18(heapAllocMain(0x410), 0, 0, 8, 0x80);
    l->strs = (char*)heapAllocMain(0x200);
}

void mapObjTableClear(TrapList* l) {
    Trap* t = l->traps;
    t->x = 0;
    t->y = 0;
    t->type = 0;
    t->ext = 0;
    l->n = 0;
    l->strn = 0;
}

int mapObjCountGet(TrapList* l) {
    return l->n;
}

int mapObjCountOfType(TrapList* l, u32 type) {
    int c = 0;
    int i;
    for (i = 0; i < l->n; i++) {
        Trap* t = &l->traps[i];
        if (type == t->type) {
            c++;
        }
    }
    return c;
}

static inline Trap* Find(TrapList* l, s8 x, s8 y, u32 type) {
    int i;
    for (i = 0; i < l->n; i++) {
        Trap* t = &l->traps[i];
        if (x == t->x && y == t->y && (type == 0 || type == t->type)) {
            return t;
        }
    }
    return 0;
}

static inline void Remove(TrapList* l, int i) {
    ClearActor(At(l, i), 0);
    for (; i < l->n - 1; i++) {
        *At(l, i) = *At(l, i + 1);
    }
    l->n--;
}

Trap* mapObjFindAt(TrapList* l, s8 x, s8 y, u32 type) {
    int i;
    for (i = 0; i < l->n; i++) {
        Trap* t = At(l, i);
        if (x == t->x && y == t->y && (type == 0 || type == t->type)) {
            return t;
        }
    }
    return 0;
}

Trap* mapObjFindOrInsert(TrapList* l, s8 x, s8 y, u32 type, s8 ext) {
    Trap* t = Find(l, x, y, type);
    if (t != 0) {
        return t;
    }
    t = &l->traps[l->n];
    t->x = x;
    t->y = y;
    t->type = type;
    t->ext = ext;
    t->d[0] = 0;
    t->d[1] = 0;
    t->d[2] = 0;
    t->d[3] = 0;
    t->d[6] = 0;
    l->n++;
    return t;
}

static inline Trap* Add(TrapList* l, s8 x, s8 y, u32 type, s8 ext) {
    Trap* t = Find(l, x, y, type);
    if (t != 0) {
        return t;
    }
    t = &l->traps[l->n];
    t->x = x;
    t->y = y;
    t->type = type;
    t->ext = ext;
    t->d[0] = 0;
    t->d[1] = 0;
    t->d[2] = 0;
    t->d[3] = 0;
    t->d[6] = 0;
    l->n++;
    return t;
}

#pragma push
#pragma use_lmw_stmw on
void mapObjRemoveAt(TrapList* l, s8 x, s8 y, u32 type) {
    int i;
    for (i = 0; i < l->n; i++) {
        Trap* t = At(l, i);
        if (x == t->x && y == t->y && (type == 0 || type == t->type)) {
            Remove(l, i);
            i--;
        }
    }
}
#pragma pop

void mapObjFindOrInsertKind7(TrapList* l, s8 x, s8 y, s8 ext, u8* item) {
    Trap* t = Add(l, x, y, 7, ext);
    u8 b = item[0x1B];
    t->d[0] = *(u16*)(item + 0xE);
    t->d[1] = b;
    t->d[2] = 0;
    t->d[3] = 0;
}

void mapObjAddStringEntry(TrapList* l, s8 x, s8 y, s8 ext, const char* s) {
    Trap* t = Add(l, x, y, 0xA, ext);
    TrapList* g = &lbl_803CB770;
    u32 off = g->strn;
    strcpy(g->strs + off, s);
    g->strn += strlen(s) + 1;
    t->d[0] = off;
    t->d[1] = off >> 8;
    t->d[2] = off >> 16;
    t->d[3] = off >> 24;
}

#pragma push
#pragma use_lmw_stmw on
struct Pt { s16 x, y; };
void mapObjTurnTick(TrapList* l, int arg);

void mapObjRemoveTransientTypes(TrapList* l) {
    int i;
    for (i = 0; i < l->n; i++) {
        Trap* t = At(l, i);
        switch (t->type) {
        case 2:
        case 3:
        case 4:
        case 6:
        case 0xC:
        case 0xD:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x15:
        case 0x21:
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
            Remove(l, i);
            i--;
        }
    }
}

static inline void TrapSave(Trap* t, void* f) {
    int j;
    streamWriteU8(f, t->x);
    streamWriteU8(f, t->y);
    streamWriteU8(f, t->type);
    streamWriteU8(f, t->ext);
    for (j = 0; j < 4; j++) {
        streamWriteU8(f, t->d[j]);
    }
}

static inline void TrapLoad(Trap* t, void* f) {
    int j;
    t->x = streamReadU8(f);
    t->y = streamReadU8(f);
    t->type = streamReadU8(f);
    t->ext = streamReadU8(f);
    for (j = 0; j < 4; j++) {
        t->d[j] = streamReadU8(f);
    }
}

void mapObjTableSave(TrapList* l, void* f);

void mapObjTableLoad(TrapList* l, void* f);

void mapObjTableApplyToMap(void);

void* sharedItemSlotInit(u8* p) {
    if (!lbl_804CB560[0]) {
        itemSlotClearReturnSelf(lbl_803CB790);
        __register_global_object(lbl_803CB790, (void*)itemSlotDtor, lbl_803CB780);
        lbl_804CB560[0] = 1;
    }
    itemSlotInit(lbl_803CB790, itemRecordById(p[4]));
    itemSlotSetUses(lbl_803CB790, p[5]);
    return lbl_803CB790;
}
#pragma pop

Trap* mapObjFindNear(TrapList* l, s8 x, s8 y, u32 type) {
    int i;
    for (i = 0; i < l->n; i++) {
        Trap* t = At(l, i);
        int dx = x - t->x;
        int dy = y - t->y;
        if (dx * dx + dy * dy <= 1 && (type == 0 || type == t->type)) {
            return t;
        }
    }
    return 0;
}

static inline int DirX(u8 d) {
    switch (d) {
    case 1:
        return -1;
    case 2:
        return 1;
    default:
        return 0;
    }
}

static inline int DirY(u8 d) {
    switch (d) {
    case 4:
        return 1;
    case 8:
        return -1;
    default:
        return 0;
    }
}

static inline Trap* FindType(TrapList* l, s8 x, s8 y, u32 type) {
    Trap* t = l->traps;
    int i;
    for (i = 0; i < l->n; i++) {
        if (x == t->x && y == t->y && type == t->type) {
            return t;
        }
        t++;
    }
    return 0;
}

Trap* mapObjAdjacentWithFreeTileFind(TrapList* l, int x, int y, int mode);

int mapObjHasType(TrapList* l, int type) {
    int i;
    for (i = 0; i < l->n; i++) {
        Trap* t = At(l, i);
        if (type == t->type) {
            return 1;
        }
    }
    return 0;
}

u8 mapMarkByteAt(Trap* t) {
    return lbl_803EC898.ter[0][t->x + (t->y << 6)];
}

int intervalIsDue(Trap* t, int v) {
    int m = t->d[0];
    if (m == 0) {
        return 0;
    }
    if (v < m) {
        return 0;
    }
    return (v - m) % m == 0;
}
}
