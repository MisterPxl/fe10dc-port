#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off

typedef struct BSeq { u8 pad[2]; s16 kind; } BSeq;

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct BtlProc {
    u8 pad[0x30];
    FE10_P32(BSeq) seq;    /* 0x30 */
    FE10_P32(Handle) h1;   /* 0x34 */
    FE10_P32(Handle) h2;   /* 0x38 */
    FE10_P32(void) v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
    u8 b41;       /* 0x41 */
    u8 b42;       /* 0x42 */
    u8 b43;       /* 0x43 */
    u8 pad44[3];
    s8 b47;       /* 0x47 */
    s8 b48;       /* 0x48 */
    s8 b49;       /* 0x49 */
} BtlProc;
#else
typedef struct BtlProc {
    u8 pad[0x30];
    BSeq* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
    void* v3C;    /* 0x3C */
    u8 b40;       /* 0x40 */
    u8 b41;       /* 0x41 */
    u8 b42;       /* 0x42 */
    u8 b43;       /* 0x43 */
    u8 pad44[3];
    s8 b47;       /* 0x47 */
    s8 b48;       /* 0x48 */
    s8 b49;       /* 0x49 */
} BtlProc;
#endif

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct Ctl {
    u8 pad[0xA4];
    FE10_P32(BtlProc) a;   /* 0xA4 */
    FE10_P32(void) b;      /* 0xA8 */
    u8 padAC[8];
    s32 d;        /* 0xB4 */
} Ctl;
#else
typedef struct Ctl {
    u8 pad[0xA4];
    BtlProc* a;   /* 0xA4 */
    void* b;      /* 0xA8 */
    u8 padAC[8];
    s32 d;        /* 0xB4 */
} Ctl;
#endif
#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct Cmd { u8 pad[0x30]; FE10_P32(Ctl) ctl; } Cmd;
#else
typedef struct Cmd { u8 pad[0x30]; Ctl* ctl; } Cmd;
#endif

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct Popup {
    u8 pad[0x30];
    FE10_P32(void) font;   /* 0x30 */
    Vec pos;      /* 0x34 */
    u8 pad40[8];
    f32 f48;      /* 0x48 */
    u8 pad4C[4];
    s32 alpha;    /* 0x50 */
    s32 y;        /* 0x54 */
    s32 n;        /* 0x58 */
} Popup;
#else
typedef struct Popup {
    u8 pad[0x30];
    void* font;   /* 0x30 */
    Vec pos;      /* 0x34 */
    u8 pad40[8];
    f32 f48;      /* 0x48 */
    u8 pad4C[4];
    s32 alpha;    /* 0x50 */
    s32 y;        /* 0x54 */
    s32 n;        /* 0x58 */
} Popup;
#endif

#if TARGET_PC   /* Wii layout: 32-bit pointer slots */
typedef struct Fade {
    u8 pad[0x30];
    FE10_P32(Handle) h;    /* 0x30 */
    s32 t;        /* 0x34 */
    s32 n;        /* 0x38 */
    u8 pad3C[4];
    f32 from;     /* 0x40 */
    f32 to;       /* 0x44 */
} Fade;
#else
typedef struct Fade {
    u8 pad[0x30];
    Handle* h;    /* 0x30 */
    s32 t;        /* 0x34 */
    s32 n;        /* 0x38 */
    u8 pad3C[4];
    f32 from;     /* 0x40 */
    f32 to;       /* 0x44 */
} Fade;
#endif

extern u8 lbl_803672A0[];
extern u8 lbl_80367458[];
extern u8 lbl_803C8E80[];
typedef struct Cfg { u8 pad[0x13]; s8 x; s8 y; } Cfg;
extern Cfg lbl_803CA870;
extern GXColor lbl_804CD9F8[1];
extern const f32 lbl_804CD9B8;
extern const f32 lbl_804CD9C0;
extern const f32 lbl_804CD9C8;
extern const f32 lbl_804CDA10;
extern const f32 lbl_804CDA14;
extern const f32 lbl_804CDA18;
#if TARGET_PC
extern FE10_PROTO char ** fighterWeaponSlot(Handle*);
#else
extern int fighterWeaponSlot(Handle*);
#endif
extern u32 itemSlotColour(void);
#if TARGET_PC
extern FE10_PROTO void unitTraceSpawn(void*, fe10_rgba, void*);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80103374(a0, a1, a2) unitTraceSpawn(a0, *(const fe10_rgba*)(a1), a2)  /* FE10_PROTO */
#else
extern void unitTraceSpawn(void*, GXColor*, void*);
#endif
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(void*, int, int, int, void *);
extern FE10_PROTO void unitAnimWaitSpawnByName(void*, char*, void *, void *);
#else
extern void unitAnimRecordStart(void*, int, int, int, int);
extern void unitAnimWaitSpawnByName(void*, char*, int, int);
#endif
extern Vec effectActorUnitPosition(Handle*);
extern void effectAimComputeAngles(Cmd*, Vec*, Vec*);
extern void effectAimBetweenUnitRecords(Cmd*, UnitObj*, UnitObj*);
extern void unitModelFindBone(void*, char*);
extern int battleEventHasCode6dWithoutExtra(BSeq*);
extern int battleEventCurrentRecordCheck(BSeq*);
extern void battleSeqNoDamageEffectSpawn(BtlProc*);
extern void battleSeqStrikeEffectSpawn(BtlProc*);
extern void battleSeqMissEffectSpawn(BtlProc*);
extern void onBtVaryNodeSpawn(Handle*, int, BtlProc*);
extern Vec effectActorUnitCentrePos(Handle*);
extern void numberPopupSpawn(Vec*, int, BtlProc*);
extern void unitFlashReplaceSpawn(void*, int, int, BtlProc*);
extern void* battleEventListGet(void);
extern void battleEventSequenceBuild(void*);
extern Handle* battleFighterSlotAddress(void*, int);
#if TARGET_PC
extern FE10_PROTO int battleRoundCountAtMostOne();
#else
extern void* battleRoundCountAtMostOne(void*);
#endif
#if TARGET_PC
extern FE10_PROTO void effectActorSaveAndSetUnitWeaponAnim(Handle*, int);
#else
extern void effectActorSaveAndSetUnitWeaponAnim(Handle*, void*);
#endif
extern void unitCueReplace(void*, BtlProc*);
#if TARGET_PC
extern FE10_PROTO void * sceneryRootGet(void);
extern FE10_PROTO void* sceneryFindEntryByFlags(void *, int, int, int, int);
#else
extern int sceneryRootGet(void);
extern void* sceneryFindEntryByFlags(int, int, int, int, int);
#endif
extern int eventStateIsBattle(void);
extern void battleEventFilesPreload(void*);
#if TARGET_PC
extern FE10_PROTO void gCameraProjectPoint(void *, Vec*, Vec*);
#else
extern void gCameraProjectPoint(int, Vec*, Vec*);
#endif
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadTexture(void *, int);
#else
extern void gfxStateLoadTexture(int, int);
#endif
extern void transformSetTranslateScale(f32, f32, f32, f32);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void*, void *, int);
#else
extern void gfxStateLoadSheetTexture(void*, int, int);
#endif
extern void gfxSetAlphaScale(u8);
extern void gfxResetState(void);
extern void numberDrawDigits(int, int, int, GXColor*, int, int, int, int, int, int);
extern int textWidthEscaped(void*, int, f32);
extern void textDrawFormattedSized(s16, int, int, int, int, void*, f32, f32, ...);
extern void gfxDrawBegin(int);
extern void gfxSetQuadRectOffset(f32, f32, f32, f32, f32, f32);
extern void drawStateQuadFinish(int);
extern void gfxDrawEnd(void);
extern f32 lerpFloat(f32, f32, f32, f32);
extern void effectActorSetUnitHp(Handle*);
extern void soundSfxStart(char*, f32);
extern void nodeUnblock(void*);

static inline void Cv(GXColor* c, u32 v) {
    c->a = v;
    c->r = v >> 24;
    c->g = v >> 16;
    c->b = v >> 8;
}


void battleSeqAimToBoneStep(Cmd* c) {
    Ctl* ctl = c->ctl;
    BtlProc* a = ctl->a;
    void* b = ctl->b;
    s32 d = ctl->d;
    switch (a->b40) {
    case 1: {
        Vec x = effectActorUnitPosition(a->h1);
        Vec y = effectActorUnitPosition(a->h2);
        effectAimComputeAngles(c, &x, &y);
        break;
    }
    default:
        effectAimBetweenUnitRecords(c, a->h1->obj, a->h2->obj);
        break;
    }
    if (d == 3) {
        unitModelFindBone(b, (char*)lbl_803672A0 + 0x159);
    }
}

static inline void Pop(Vec v, int n, BtlProc* p) { numberPopupSpawn(&v, n, p); }

void battleSeqEventInit(BtlProc* p) {
    Handle* h;
    int i;
    p->b41 = 0;
    p->b47 = -1;
    p->b48 = -1;
    p->b49 = -1;
    p->b43 = 0;
#if TARGET_PC
    p->seq = (BSeq *)battleEventListGet();
#else
    p->seq = battleEventListGet();
#endif
    battleEventSequenceBuild(p->seq);
    for (i = 0; i < 3; i++) {
        void* a;
        h = battleFighterSlotAddress(p->seq, i);
#if TARGET_PC
        effectActorSaveAndSetUnitWeaponAnim(h, battleRoundCountAtMostOne());
#else
        effectActorSaveAndSetUnitWeaponAnim(h, battleRoundCountAtMostOne(p->seq));
#endif
        a = HandleActor(h);
        if (a) {
            unitCueReplace(a, p);
        }
    }
    if (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x40000000) {
        p->b42 = 1;
    } else {
        p->b42 = 0;
    }
    if (*(u32*)(lbl_803C8E80 + 0x15EC) & 0x100) {
        p->b40 = 1;
        {
#if TARGET_PC
        void* g = sceneryRootGet();   /* host: keep the pointer (was truncated to int) */
#else
        int g = sceneryRootGet();
#endif
        if (g) {
            Cfg* c = &lbl_803CA870;
            p->v3C = sceneryFindEntryByFlags(g, c->x, c->y, 0x1000, 0x10);
        } else {
            p->v3C = 0;
        }
        }
    } else {
        p->b40 = 0;
    }
    if (eventStateIsBattle()) {
        p->b40 = 2;
    }
    battleEventFilesPreload(p->seq);
}

static inline void SC(GXColor* d, GXColor s) { *d = s; }

void namePlateDrawNameBox(u8* p, int a, int n, void* s, f32 x, f32 y) {
    if (s) {
        int w;
        if (n > 4) n = 4;
        if (n < 0) n = 0;
        gfxStateBegin();
        transformSetTranslateScale(x, y, lbl_804CDA10, lbl_804CD9B8);
        gfxStateLoadTexture(0, 0x13);
        gfxSetAlphaScale(a);
        gfxStateEnd();
        w = textWidthEscaped(s, -1, lbl_804CD9B8);
        textDrawFormattedSized((0xA4 - w) / 2 + 0x36, 2, 1, 1, 0, s, lbl_804CD9B8, lbl_804CD9C0);
        gfxStateBegin();
        transformSetTranslateScale(x, y, lbl_804CDA14, lbl_804CD9B8);
#if TARGET_PC
#if TARGET_PC
        gfxStateLoadSheetTexture(((void*)fe10_p32(*(u32*)(p + 0x3C))), (void*)(intptr_t)n, 0x11);
#else
        gfxStateLoadSheetTexture(((void*)fe10_p32(*(u32*)(p + 0x3C))), n, 0x11);
#endif
#else
        gfxStateLoadSheetTexture(*(void**)(p + 0x3C), n, 0x11);
#endif
        gfxSetAlphaScale(a);
        gfxStateEnd();
        gfxDrawBegin(2);
        gfxSetQuadRectOffset(lbl_804CD9C0, lbl_804CD9C0, lbl_804CD9C0, lbl_804CD9C0, lbl_804CDA18, lbl_804CD9C8);
        drawStateQuadFinish(0);
        gfxDrawEnd();
        gfxResetState();
    }
}

void barEaseWithTick(Fade* p) {
    p->t++;
    p->h->unk6 = lerpFloat(p->from, p->to, (f32)p->n, (f32)p->t);
    effectActorSetUnitHp(p->h);
    if (p->to > p->from && (p->t & 1)) {
        soundSfxStart((char*)lbl_80367458 + 0x28, lbl_804CD9C0);
    }
    if (p->t >= p->n) {
        nodeUnblock(p);
    }
}
