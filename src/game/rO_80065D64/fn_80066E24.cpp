#include "game/names.h"
/* mapObjAdjacentWithFreeTileFind: exact (round m27c). Self-contained: fn_80065D64.cpp with its exported fn_ bodies removed plus the
 * function, from equiv/fn_80066E24.cpp. Levers: the direction table is read by index (`DirX(tbl[i])`) instead of
 * through a walking `u32* p`, and the trap search is `FindR(l, type, y, x)` (the sibling Find's index loop with the
 * parameters reversed) called with tx/ty assigned inside the argument list (round m2's q2 trick). */
/* Map objects ("traps"): list at lbl_803CB770, 80065D64..800677E0. */
#include "game/rO_80065D64/trap.h"
#pragma auto_inline off

extern "C" {
extern void itemSlotClearReturnSelf(void*);
extern void itemSlotDtor(void*, int);
extern void fn_80079210(void*);
extern void fn_8028C0D0(void*, void*, int, int);
extern void* heapAllocMain(int);
extern Trap* fn_8028BE18(void*, int, int, int, int);
extern void* effectTaskFindById(int);
extern void nodeDestroy(void*);
extern void effectFadeOutStart(void*, int);
extern int buildDestructionProcSpawn(int, int, int, int);
extern void mapUnitsAndFogRefresh(void*);
extern char* strcpy(char*, const char*);
extern unsigned long strlen(const char*);
extern u8 lbl_803CAB38[];
extern u8 lbl_803CB4D0[];
extern u16 effectIdAllocate(void);
extern void* sceneryMapProcGet(void);
struct Actor { u8 pad[0x30]; struct Actor2* a30; };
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
void* slotWrapperInit(void* p);

void* slotWrapperDtor(void* p, int del);

void slotWrapperArrayDtor(void);

char* mapObjRecordAddressFromBytes(Trap* t);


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
void mapObjEffectSpawn(Trap* t, int arg);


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
void mapObjEffectDismiss(Trap* t, int arg);

void mapObjTableInit(TrapList* l);

void mapObjTableClear(TrapList* l);

int mapObjCountGet(TrapList* l);

int mapObjCountOfType(TrapList* l, u32 type);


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
Trap* mapObjFindAt(TrapList* l, s8 x, s8 y, u32 type);

Trap* mapObjFindOrInsert(TrapList* l, s8 x, s8 y, u32 type, s8 ext);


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

void mapObjRemoveAt(TrapList* l, s8 x, s8 y, u32 type);

#pragma pop

void mapObjFindOrInsertKind7(TrapList* l, s8 x, s8 y, s8 ext, u8* item);

void mapObjAddStringEntry(TrapList* l, s8 x, s8 y, s8 ext, const char* s);


#pragma push
#pragma use_lmw_stmw on
struct Pt { s16 x, y; };
void mapObjTurnTick(TrapList* l, int arg);
void mapObjRemoveTransientTypes(TrapList* l);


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
void* sharedItemSlotInit(u8* p);

#pragma pop

Trap* mapObjFindNear(TrapList* l, s8 x, s8 y, u32 type);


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
int mapObjHasType(TrapList* l, int type);

u8 mapMarkByteAt(Trap* t);

int intervalIsDue(Trap* t, int v);

}

#pragma use_lmw_stmw off
/* ---- from build/tmp/r20small/rO/frag_fn_80066E24.cpp ---- */
extern "C" {
/* from fn_80065D64.cpp: 30 of 166 words differ */
static inline Trap* FindR(TrapList* l, u32 type, int y, int x) {
    int i;
    for (i = 0; i < l->n; i++) {
        Trap* t = &l->traps[i];
        if (x == t->x && y == t->y && type == t->type) {
            return t;
        }
    }
    return 0;
}
Trap* mapObjAdjacentWithFreeTileFind(TrapList* l, int x, int y, int mode) {
    u32 tbl[] = {8, 2, 4, 2};
    int i;
    for (i = 0; i < 4; i++) {
        int dx = DirX(tbl[i]);
        int dy = DirY(tbl[i]);
        int tx;
        int ty;
        Trap* t = FindR(&lbl_803CB770, 0xB, ty = (s8)(y + dy), tx = (s8)(x + dx));
        if (t != 0) {
            tx += dx;
            ty += dy;
            if (lbl_803EC898.ter[0][(s8)tx + ((s8)ty << 6)] == 0) {
                if (mode) {
                    f32 h = mapHeightAt(&lbl_803EC898, (s8)x, (s8)y);
                    if (!(mapHeightAt(&lbl_803EC898, (s8)tx, (s8)ty) > h)) {
                        goto found;
                    }
                } else {
                    f32 h = mapHeightAt(&lbl_803EC898, (s8)x, (s8)y);
                    if (!(mapHeightAt(&lbl_803EC898, (s8)tx, (s8)ty) < h)) {
                        found:
                        return t;
                    }
                }
            }
        }
    }
    return 0;
}
}
