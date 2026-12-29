#include "game/names.h"
/* 2 of 209 words differ: the original has ori r26 before mr r24,r3 after the unitAnimLowHpModeCheck call. Both statement orders and a temporary keep the mr first. */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off

/* Plays an animation on a map unit: unitAnimRecordStart(unit, anim, blend, flags, parent). */
typedef struct Probe { u8 pad[0x30]; void* a; } Probe;
typedef struct R2928 {
    u8 pad[0x30];
    MapUnit* u;   /* 0x30 */
    s32 a;        /* 0x34 */
    s32 n;        /* 0x38 */
    s32 t;        /* 0x3C */
    u16 fl;       /* 0x40 */
} R2928;
typedef struct Anm { u8 pad[0x14]; s32 v14; s32 v18; } Anm;
typedef struct CF { u8 pad[0x10]; u8 b10; u8 pad11[5]; u8 b16; } CF;
typedef struct CD { u8 pad[0x10]; CF* v10; } CD;
typedef struct AE { u8 pad[8]; u8 b8; } AE;

extern u8 lbl_80385050[];
extern u8 lbl_80385070[];
extern void unitProcNodeSameUnitDestroy(void* a, void* b);
extern void unitProcNodeSameUnitFind(void* a, void* b);
extern void* nodeTableFirstResultForScript(void*, void*, Probe*);
extern void* procChildSpawnByPriority(void*, void*);
extern void nodeDestroy(void*);
extern int unitModelIsLoaded(MapUnit*);
extern int unitAnimLowHpModeCheck(MapUnit*);
extern int unitAnimRecordHasSlot(MapUnit*, int);
extern void unitAnimModeApply(MapUnit*, int);
extern AE* animModeRecordAt(int);
extern CD* unitAnimRecordForUnit(MapUnit*);
extern void* unitAnimFilePathLookup(MapUnit*, int);
extern Anm* gAnimClipOpenDefault(void*);
extern Anm* gActorOwnerClip(void*);
extern void gAnimClipClose(Anm*);
extern void unitAnimModeSetAndRefresh(MapUnit*, int);
extern f32 lerpFloat(f32, f32, f32, f32);
extern void gActorBlendCreate(void*, Anm*);
extern void gAnimSetTime(void*, f32);
extern void unitModelSetFlag10(MapUnit*, int);
extern void unitModelSetFlag8(MapUnit*, int);
extern void unitModelSetFlag20(MapUnit*, int);
extern void unitModelSetAnimSpeed(MapUnit*, f32);
extern void unitAnimJumpToEnd(MapUnit*);

static inline void StopCls(u8* cls, MapUnit* u) {
    Probe s;
    s.a = u;
    nodeTableFirstResultForScript(cls, unitProcNodeSameUnitDestroy, &s);
}
static inline void Cancel(MapUnit* u) {
    Probe s;
    R2928* q;
    s.a = u;
    q = nodeTableFirstResultForScript(lbl_80385050, unitProcNodeSameUnitFind, &s);
    if (q) {
        q->fl |= 0x100;
        nodeDestroy(q);
    }
}

void* unitAnimRecordStart(MapUnit* u, int a, int n, int fl, void* parent) {
    CD* d;
    AE* e;
    u8* m;
    Anm* an;
    f32 f;
    R2928* q;
    if (unitModelIsLoaded(u) == 0) return 0;
    if (a < 0) {
        a = unitAnimLowHpModeCheck(u), fl |= 0x20;
    }
    if (unitAnimRecordHasSlot(u, a) == 0) return 0;
    if (*(u16*)((u8*)u + 0x110) & 1) return 0;
    if (n == 0) {
        StopCls(lbl_80385050, u);
        StopCls(lbl_80385070, u);
        unitAnimModeApply(u, a);
        return 0;
    }
    e = animModeRecordAt(a);
    d = unitAnimRecordForUnit(u);
    m = (u8*)u + 0x28;
    {
        void* x = unitAnimFilePathLookup(u, a);
        Anm* cur;
        if (x == 0) return 0;
        an = gAnimClipOpenDefault(x);
        cur = gActorOwnerClip(m);
        {
        int a14 = an->v14;
        f = (f32)a14;
        if ((fl & 0x20) && an == cur) {
            gAnimClipClose(an);
            unitAnimModeSetAndRefresh(u, a);
            return 0;
        }
        if (d) {
            n = n * d->v10->b16 / 100;
            if (n == 0) n = 1;
        }
        if (e->b8 && (d->v10->b10 & 4) && cur) {
            f32 c14 = (f32)cur->v14;
            f32 c18 = (f32)cur->v18;
            f = lerpFloat((f32)a14, (f32)an->v18, c18 - c14, *(f32*)(m + 0x58) - c14);
        }
        }
    }
    Cancel(u);
    StopCls(lbl_80385070, u);
    gActorBlendCreate(m, an);
    gAnimSetTime(m, f);
    unitAnimModeSetAndRefresh(u, a);
    if (fl & 8) {
        unitModelSetFlag10(u, 1);
        unitModelSetFlag8(u, 1);
    }
    if (fl & 0x10) {
        unitModelSetFlag20(u, 1);
    }
    if (fl & 0x200) {
        unitModelSetAnimSpeed(u, 0.5f);
    }
    if (fl & 4) {
        unitAnimJumpToEnd(u);
    }
    q = procChildSpawnByPriority(lbl_80385050, parent);
    q->u = u;
    q->a = a;
    q->n = n;
    q->t = 0;
    q->fl = fl;
    return q;
}
