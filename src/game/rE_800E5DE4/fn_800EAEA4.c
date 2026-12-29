#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct EvX {
    EvProc b;
    f32 f84;   /* 0x84 */
    s16 h88;   /* 0x88 */
    s16 h8A;   /* 0x8A */
} EvX;

typedef struct Seq2 {
    u8 pad[0xB];
    u8 bB;     /* 0x0B */
    u8 bC;     /* 0x0C */
    u8 padD;
    u16 ids[1]; /* 0x0E */
} Seq2;

typedef struct BP2 {
    u8 pad[0x30];
#if TARGET_PC
    FE10_P32(Seq2) seq; /* 0x30 */
#else
#if TARGET_PC   /* compiled as C++ (host_cxx_c.txt) */
    FE10_P32(Seq2) seq; /* 0x30 */
#else
    Seq2* seq; /* 0x30 */
#endif
#endif
    u8 pad34[0x10];
    u8 b44;    /* 0x44 */
} BP2;

typedef struct Gauge {
    u8 pad[0x3C];
#if TARGET_PC
    FE10_P32(void) tex; /* 0x3C */
#else
    void* tex; /* 0x3C */
#endif
    u8 pad40[7];
    u8 b47;    /* 0x47 */
} Gauge;

extern u8 lbl_8036707C[];
extern u8 lbl_803672A0[];
extern s32 lbl_803E7320[];
extern const f32 lbl_804CD9B8;
extern const f32 lbl_804CD9C0;
extern f32 angleBetween(f32, f32, f32, f32);
extern void procBuildRotateSpawn(void*, void*, int, f32);
#if TARGET_PC
extern FE10_PROTO void unitTurnTowardTile(void*, int, int, int, int, void *);
#else
extern void unitTurnTowardTile(void*, int, int, int, int, int);
#endif
extern void* effectSpawnByName(char*, void*);
extern void* effectNodeCreateByName(char*, void*);
extern void effectSetPosition(void*, f32, f32, f32);
extern void* recordListAt(void*, int);
extern void* armyUnitRecordFromIndex(void*);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStartByName(void*, char*, int, int, int);
extern FE10_PROTO void unitAnimWaitSpawn(void*, void *, void *, void *);
extern FE10_PROTO void unitFlashReplaceSpawn(void*, int, int, void *);
#else
extern void unitAnimRecordStartByName(void*, char*, int, int, void*);
extern void unitAnimWaitSpawn(void*, int, int, int);
extern void unitFlashReplaceSpawn(void*, int, int, int);
#endif
extern void effectAimAtUnit(void*, void*);
extern void nodeUnblock(void*);
extern Handle* battleFighterSlotAddress(void*, int);
#if TARGET_PC
extern FE10_PROTO void unitTurnTowardUnit(void*, void*, int, int, void *);
#else
extern void unitTurnTowardUnit(void*, void*, int, int, void*);
#endif
extern int battleEventCodeInSetB(Seq2*, int);
extern void unitActionEffectSpawnForSkill(BP2*, int);
extern int battleEventCodeFighterSide(Seq2*, int);
extern int battleEventCodeIsSkill(Seq2*, int);
extern int battleEventCodeHasName(Seq2*, int);
extern void* battleEventNameHandleForId(Seq2*, int);
extern int sceneryMapProcGet(void);
extern void effectNameBannerSpawn(void*, int, int);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, void *, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);

void onagerAimAndTurnUser(EvProc* p) {
    p->unk70 = angleBetween((f32)p->unk7C, (f32)p->unk7D, (f32)p->unk7E, (f32)p->unk7F);
    procBuildRotateSpawn(p->u78.p, p, 0x14, (f32)p->unk70);
    unitTurnTowardTile(p->actor1, p->unk7C, p->unk7D, 0x18, 0, 0);
}


#pragma use_lmw_stmw on
#pragma use_lmw_stmw off

int battleSeqEventListCond(BP2* p) {
    int i;
    Seq2* q = p->seq;
    int k;
    i = p->b44;
    if (i >= q->bC) return 0;
    k = q->ids[(u8)i];
    p->b44 = i + 1;
    if (k == 0x3C) return 1;
    if (battleEventCodeInSetB(q, k) == 0) {
        Handle* h;
        unitActionEffectSpawnForSkill(p, k);
        h = battleFighterSlotAddress(p->seq, battleEventCodeFighterSide(p->seq, k));
        if (battleEventCodeIsSkill(p->seq, k) == 0 || (int)p->seq->bB == 1) {
            if (h && battleEventCodeHasName(p->seq, k)) {
                UnitObj* o;
                void* r = battleEventNameHandleForId(p->seq, k);
                int t;
                o = h->obj;
                t = sceneryMapProcGet();
                if (((u8*)o)[0x48B]) {
                    effectNameBannerSpawn(r, 9, t);
                } else {
                    effectNameBannerSpawn(r, 10, t);
                }
            }
        }
    }
    return 1;
}

static inline void Rect(f32 a, f32 b, f32 c, f32 d, int w, int h) {
    gfxSetQuadRectOffset(a, b, c, d, (f32)w, (f32)h);
}
static inline void Tex(void* t, int n, int f) {
#if TARGET_PC
    gfxStateLoadSheetTexture(t, (void*)(intptr_t)n, f);
#else
    gfxStateLoadSheetTexture(t, n, f);
#endif
}

typedef struct EvY {
    EvProc b;
    f32 f84;
} EvY;
typedef struct EvZ {
    u8 pad[0x6C];
    s8 x6C, y6C;
    u8 pad6E[0xA];
#if TARGET_PC
    FE10_P32(u8) o; /* 0x78 */
#else
    u8* o;     /* 0x78 */
#endif
    s8 x0, y0, x1, y1; /* 0x7C */
    f32 z0;    /* 0x80 */
    f32 z1;    /* 0x84 */
} EvZ;
extern u8 lbl_803CA870[];
extern u8 lbl_803EC898[];
extern const f32 lbl_804CD928;
extern const f32 lbl_804CD92C;
extern void* sceneryRootGet(void);
extern u8* sceneryFindAtFlagged(void*, int, int, int, int);
extern void procScriptGotoState(void*, int);
extern f32 mapSurfaceHeightAt(void*, f32, f32);
extern void effectRecordPreload(char*);
extern void unitAnimFilesPreloadByName(void*, char*);
extern f32 fn_80313508(Vec*);
extern void effectSetUniformSize(EvCmd*, f32);
extern void effectSetAngleYOrRandom(EvCmd*, f32);
void ballistaArrowTrailColourSet(EvCmd*);
void ballistaArrowFly(EvCmd*);

void ballistaMeasureAndStart(EvY* p) {
    Vec v = {0.0f, 0.0f, 0.0f};
    f32 d;
    f32 a;
    EvCmd* c;
    v.x = (f32)(p->b.unk7E - p->b.unk7C);
    v.y = (f32)(p->b.unk7F - p->b.unk7D);
    d = fn_80313508(&v);
    p->f84 = d;
    p->b.unk82 = lbl_804CD928 * p->f84;
    if (p->b.unk82 <= 0) p->b.unk82 = 1;
    p->b.unk80 = 0;
    a = angleBetween((f32)p->b.unk7C, (f32)p->b.unk7D, (f32)p->b.unk7E, (f32)p->b.unk7F);
#if TARGET_PC
    c = (EvCmd *)effectNodeCreateByName((char*)lbl_8036707C + 0x196, p);
#else
    c = effectNodeCreateByName((char*)lbl_8036707C + 0x196, p);
#endif
    if (c) {
        c->ctl->onUpdate = ballistaArrowTrailColourSet;
        c->ctl->onEvent = ballistaArrowFly;
        c->ctl->flags |= 0x801;
        effectSetUniformSize(c, lbl_804CD92C);
        effectSetAngleYOrRandom(c, a);
    }
}
