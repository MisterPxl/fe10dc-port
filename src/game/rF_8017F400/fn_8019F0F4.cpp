#include "game/names.h"
#include "game/rF_8017F400/types.h"

extern "C" {

/* file menu window (0x28 bytes, see fn_801958C0.cpp WinAnim) */
#if TARGET_PC
typedef struct FMWin {
    s16 flags; /* 0x0 */
    s16 id;    /* 0x2 */
    s16 x4;    /* 0x4 */
    s16 x;     /* 0x6 */
    s16 y;     /* 0x8 */
    s16 fromX; /* 0xa */
    s16 toX;   /* 0xc */
    s16 fromY; /* 0xe */
    s16 toY;   /* 0x10 */
    s16 mode;  /* 0x12 */
    s16 t;     /* 0x14 */
    s16 dur;   /* 0x16 */
    s16 a0;    /* 0x18 */
    s16 a1;    /* 0x1a */
    s16 a2;    /* 0x1c */
    s16 at;    /* 0x1e */
    s16 adur;  /* 0x20 */
    u8 pad22[2];
    FE10_P32(char) msg; /* 0x24 */
} FMWin;
#else
typedef struct FMWin {
    s16 flags; /* 0x0 */
    s16 id;    /* 0x2 */
    s16 x4;    /* 0x4 */
    s16 x;     /* 0x6 */
    s16 y;     /* 0x8 */
    s16 fromX; /* 0xa */
    s16 toX;   /* 0xc */
    s16 fromY; /* 0xe */
    s16 toY;   /* 0x10 */
    s16 mode;  /* 0x12 */
    s16 t;     /* 0x14 */
    s16 dur;   /* 0x16 */
    s16 a0;    /* 0x18 */
    s16 a1;    /* 0x1a */
    s16 a2;    /* 0x1c */
    s16 at;    /* 0x1e */
    s16 adur;  /* 0x20 */
    u8 pad22[2];
    char* msg; /* 0x24 */
} FMWin;
#endif

typedef struct Mover {
    s16 flags; /* 0x0 */
    u8 pad2[4];
    s16 x;     /* 0x6 */
    s16 y;     /* 0x8 */
    s16 fromX; /* 0xa */
    s16 fromY; /* 0xc */
    s16 toX;   /* 0xe */
    s16 toY;   /* 0x10 */
    s16 t;     /* 0x12 */
    s16 dur;   /* 0x14 */
} Mover;

typedef struct Fade2 {
    s16 a;     /* 0x0 */
    s16 b;     /* 0x2 */
    s16 fromA; /* 0x4 */
    s16 toA;   /* 0x6 */
    s16 fromB; /* 0x8 */
    s16 toB;   /* 0xa */
    s16 t;     /* 0xc */
    s16 dur;   /* 0xe */
} Fade2;

#if TARGET_PC
typedef struct MsgTable {
    FE10_P32(const char) ids[13];
} MsgTable;
#else
typedef struct MsgTable {
    const char* ids[13];
} MsgTable;
#endif

/* 0x7c-byte file menu entry */
typedef struct FMEntry {
    s16 flags; /* 0x0 */
    s16 x2;
    s16 type;  /* 0x4 */
    u8 pad6[0x14 - 0x6];
    s16 x14;
    u8 pad16[0x1A - 0x16];
    s16 a0;    /* 0x1a */
    s16 a1;    /* 0x1c */
    s16 a2;    /* 0x1e */
    s16 at;    /* 0x20 */
    s16 adur;  /* 0x22 */
    u8 pad24[2];
    s16 x26;
    int x28;
    int x2c;
    int x30;
    s16 x34;
    s16 x36;
    char name[0x40]; /* 0x38 */
    f32 x78;
} FMEntry;

#if TARGET_PC
typedef struct FMMarker {
    s16 flags;
    u8 pad2[0x18 - 0x2];
    FE10_P32(void) model; /* 0x18 */
} FMMarker;
#else
typedef struct FMMarker {
    s16 flags;
    u8 pad2[0x18 - 0x2];
    void* model; /* 0x18 */
} FMMarker;
#endif

#if TARGET_PC
typedef struct FMGlobal {
    u8 pad[0xC];
    FE10_P32(void) res;  FE10_P32(void) draw; /* 0x10 */
    u8 x14;
    u8 pad15[0x84 - 0x15];
    FE10_P32(void) x84;  FE10_P32(void) buf;  /* 0x88 */
    u8 pad8c[0x4B0 - 0x8C];
    FMMarker mark[2]; /* 0x4b0 */
    u8 pad4e8[0x4F0 - 0x4E8];
} FMGlobal;
#else
typedef struct FMGlobal {
    u8 pad[0xC];
    void* res;  /* 0xc */
    void* draw; /* 0x10 */
    u8 x14;
    u8 pad15[0x84 - 0x15];
    void* x84;  /* 0x84 */
    void* buf;  /* 0x88 */
    u8 pad8c[0x4B0 - 0x8C];
    FMMarker mark[2]; /* 0x4b0 */
    u8 pad4e8[0x4F0 - 0x4E8];
} FMGlobal;
#endif

/* owner process of the file menu */
#if TARGET_PC
typedef struct FMProc {
    u8 pad[0x30];
    FE10_P32(FMGlobal) g; /* 0x30 */
} FMProc;
#else
typedef struct FMProc {
    u8 pad[0x30];
    FMGlobal* g; /* 0x30 */
} FMProc;
#endif

extern FMGlobal* lbl_804CB934;
extern void* lbl_804CB92C;
extern FMProc* lbl_804CB930;
extern int lbl_804CB928;
extern u32 lbl_804CB700;
extern u8 lbl_803887F8[0x60];
extern u8 lbl_803EC180[0x50];
extern void saveSlotIdsClear(void* p);
extern void* spriteCreateActive(void* cls, void* parent);
extern void nodeDestroy(void* proc);  /* delete process */
extern void gameHeapFree(void* p);     /* free */
extern void tplRelease(void* handle); /* release resource handle */
extern void* saveSystemBlockAddress(void);
extern int saveSystemHeaderIsValid(void* s);
extern int lbl_804CBFCC;
extern s16 lbl_804CC0CC;
extern const char lbl_8036C9C4[0x3C];
extern void fn_80079210(void* p); /* delete */
extern int widescreenFlagGet(void);
extern void* scriptRectPreLoad(const char* id);
extern void soundFinishAllVoices(f32 ms);
extern void soundBgmStartInSlot(f32 vol, int ch, const char* name); /* play BGM */
#if TARGET_PC
extern FE10_PROTO void menuObjectSpawn(const char* id, p32arg);
#else
extern void menuObjectSpawn(const char* id, int x);
#endif
extern void rectNodeUnlinkNamed(const char* id);
extern void infoPanelsKillAll(void);
extern void procCtrlInfoKill(void);
extern void nodeUnblock(void* proc);
extern void soundBgmStopAll(f32 ms);
extern u8 lbl_80388A10[0x60];
extern u8 lbl_8041EB20[0x128];
extern void helpWindowDraw(void* p, void* arg);

#if TARGET_PC
class Pad {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    u32 getTrigger() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); } void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    u32 getRepeat() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x3C); }  void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    u32 getHeld() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); }    /* vtable +0x48 */
};
#else
class Pad {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual u32 getTrigger(); /* vtable +0x34 */
    virtual void v38();
    virtual u32 getRepeat();  /* vtable +0x3c */
    virtual void v40();
    virtual void v44();
    virtual u32 getHeld();    /* vtable +0x48 */
};
#endif
extern Pad* lbl_804CB5B8;

#if TARGET_PC
class SoundChan {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    BOOL isPlaying() { return fe10_vcall_vt<BOOL>(this, this->fe10_vt, 0x10); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); }
    void fadeOut(int ms) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, ms); } /* vtable +0x2c */
};
#else
class SoundChan {
public:
    virtual void v08();
    virtual void v0C();
    virtual BOOL isPlaying(); /* vtable +0x10 */
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void fadeOut(int ms); /* vtable +0x2c */
};
#endif
extern SoundChan* soundBgmSlotGet(int ch);
extern const char lbl_8036C5E8[0x3D0];
extern char lbl_803889E8[9]; /* "FM_CLEAR" */
extern char lbl_803889F4[9]; /* "FM_BASES" */
extern char lbl_80388A00[9]; /* "FM_CLEAR" */
extern char* strcpy(char* d, const char* s);
extern void pathBuildLanguage(const char* a, const char* b, char* out);
extern void tplLoadAndBindFlags(void* handle, const char* path, int flags);
extern void soundBgmVolumeRamp(f32 a, f32 b, int ch);
#if TARGET_PC
extern FE10_PROTO void* procAutoSpawn(ptr32<const void>, void* arg); /* register draw callback */
#else
extern void* procAutoSpawn(void (*func)(void), void* arg); /* register draw callback */
#endif
extern void fileMenuUpdateAndDraw(void);
extern void fileMenuWorkReset(void);
extern void* heapAllocActive(u32 size, const char* tag, int arg); /* alloc */
extern s16 lbl_804CB93A;
extern s16 lbl_804CB93E;
extern const MsgTable lbl_8036C52C;
extern void* memset(void* p, int c, u32 n);
extern char* messageTextResolve(const char* id);
extern void soundSfxStart(f32 vol, const char* name); /* play SFX */

s16 fileMenuRankChoiceGet(void)
{
    return lbl_804CB93A;
}

void fileMenuCardClearFlags(FMWin* w)
{
    w->flags = 0;
}


void fileMenuCardSlideSet(FMWin* w, s16 x, s16 y, s16 t, s16 mode)
{
    w->fromX = w->x;
    w->fromY = w->y;
    w->toX = x;
    w->toY = y;
    w->dur = t;
    w->t = t;
    if (mode != -1) {
        w->mode = mode;
    }
    if (t == 0) {
        w->x = x;
        w->y = y;
    }
    w->flags |= 1;
}

void fileMenuCardFadeIn(FMWin* w, int t)
{
    w->a0 = 0;
    w->a1 = 0;
    w->a2 = 0xFF;
    w->adur = t;
    w->at = t;
    if (w->at == 0) {
        w->a0 = 0xFF;
    }
}

void fileMenuCardSetHighlight(FMWin* w, BOOL on)
{
    if (on) {
        w->flags |= 2;
    } else {
        w->flags &= ~2;
    }
}

static inline void Mover_MoveTo(Mover* m, s16 x, s16 y, s16 t)
{
    m->fromX = m->x;
    m->fromY = m->y;
    m->toX = x;
    m->toY = y;
    m->dur = t;
    m->t = t;
    if (t == 0) {
        m->x = x;
        m->y = y;
    }
    m->flags |= 1;
}

void fileMenuArrowMoveBesideCard(Mover* m, FMWin* ref, s16 t)
{
    Mover_MoveTo(m, ref->x - 0x10, ref->y + 0x1A, t);
}

s16 fileMenuEntryXGet(FMWin* w)
{
    return w->x;
}

s16 fileMenuEntryYGet(FMWin* w)
{
    return w->y;
}

s16 fileMenuEntryKindGet(FMWin* w)
{
    return w->id;
}

void fileMenuTitleSlideAway(Fade2* f, s16 t)
{
    f->fromA = f->a;
    f->fromB = f->b;
    f->toA = -500;
    f->toB = 1;
    f->dur = t;
    f->t = t;
    if (t == 0) {
        f->a = -500;
        f->b = 1;
    }
}

void fileMenuCardFadeOut(FMWin* w, int t)
{
    w->adur = t;
    w->a1 = w->a0;
    w->a2 = 0;
    w->at = t;
    if (w->at == 0) {
        w->a0 = 0;
    }
}

BOOL fileMenuSlotHasData(FMWin* w)
{
    return (w->flags & 4) != 0;
}

s16 fileMenuInheritResultGet(void)
{
    return lbl_804CB93E;
}

void fileMenuSlotStartFlash(FMWin* w, const char* sfx)
{
    w->flags |= 0x20;
    w->x = 0x46;
    if (sfx != NULL) {
        soundSfxStart(0.0f, sfx);
    }
}

BOOL fileMenuSlotHasFileB(FMWin* w)
{
    return (w->flags & 8) != 0;
}

void fileMenuSlotFadeOut(FMEntry* e, int t)
{
    e->adur = t;
    e->a1 = e->a0;
    e->a2 = 0;
    e->at = t;
    if (e->at == 0) {
        e->a0 = 0;
    }
}

void fileMenuLoadSheet(void)
{
    char path[0x80];
    lbl_804CB934->draw = NULL;
    lbl_804CB934->res = NULL;
    pathBuildLanguage(lbl_8036C5E8 + 0x3B1 /* "window/filemenu/filemenu" */, lbl_8036C5E8 + 0x3CA /* ".cms" */, path);
    tplLoadAndBindFlags(&lbl_804CB934->res, path, 0x2080);
    lbl_804CB92C = lbl_804CB934->res;
    soundBgmVolumeRamp(0.5f, 500.0f, 6);
    lbl_804CB934->draw = procAutoSpawn(fileMenuUpdateAndDraw, lbl_804CB930);
    fileMenuWorkReset();
    lbl_804CB934->buf = heapAllocActive(0x1000, lbl_8036C5E8 + 0x3CF /* "" */, 0);
}

#define FM_FREE(p) \
    {                 \
        gameHeapFree(p); \
        p = NULL;       \
    }

void procFileMenuDtor(void)
{
    int i;
    if (lbl_804CB934->draw != NULL) {
        nodeDestroy(lbl_804CB934->draw);
    }
    if (lbl_804CB934->res != NULL) {
        tplRelease(&lbl_804CB934->res);
    }
    for (i = 0; i < 2; i++) {
        FMMarker* m = &lbl_804CB934->mark[i];
        m->flags = 0;
        if (m->model != NULL) {
            nodeDestroy(m->model);
        }
    }
    if (lbl_804CB934->x84 != NULL) {
        nodeDestroy(lbl_804CB934->x84);
    }
    if (lbl_804CB934->buf != NULL) {
        FM_FREE(lbl_804CB934->buf);
        lbl_804CB934->buf = NULL;
    }
    FM_FREE(lbl_804CB930->g);
    lbl_804CB930->g = NULL;
    lbl_804CB934 = NULL;
}

static inline void FM_Alloc(void* parent)
{
    lbl_804CB930 = (FMProc*)spriteCreateActive(lbl_803887F8, parent);
    lbl_804CB930->g = (FMGlobal*)heapAllocActive(0x4F0, lbl_8036C5E8 + 0x3CF /* "" */, 0);
    lbl_804CB934 = lbl_804CB930->g;
    memset(lbl_804CB934, 0, 0x4F0);
}

static inline void FM_Create(void* parent, u8 mode)
{
    FM_Alloc(parent);
    lbl_804CB934->x14 = mode;
    lbl_804CB928 = 0;
}

void fileMenuSpawn(void* parent)
{
    saveSlotIdsClear(lbl_803EC180);
    FM_Create(parent, 0);
}


void fileMenuSpawnSave(void* parent)
{
    if (lbl_804CB700 & 0x10) {
        FM_Create(parent, 3);
    } else if (saveSystemHeaderIsValid(saveSystemBlockAddress())) {
        FM_Create(parent, 1);
    }
}

void fileMenuSpawnGameClear(void* parent)
{
    if (saveSystemHeaderIsValid(saveSystemBlockAddress())) {
        FM_Create(parent, 2);
    }
}

void fileMenuSpawnExtras(void* parent)
{
    SoundChan* c;
    FM_Alloc(parent);
    lbl_804CB934->x14 = 5;
    c = soundBgmSlotGet(3);
    if (c != NULL && c->isPlaying()) {
        c->fadeOut(500);
    }
}

void fileMenuRememberedRowClear(void)
{
    lbl_804CB928 = 0;
}

void* saveBufferFreeIfPositive(void* p, int del)
{
    if (p != NULL && del > 0) {
        fn_80079210(p);
    }
    return p;
}

int saveJobResultGet(void)
{
    return lbl_804CBFCC;
}

static inline BOOL Bits_Test(u32* p, u32 n)
{
    while (n >= 32) {
        n -= 32;
        p++;
    }
    return (*p & (1 << n)) != 0;
}

BOOL saveFlagsATestBit(u8* obj, u32 n)
{
    return Bits_Test((u32*)(obj + 0x20), n);
}

u8 saveSlotChapterGet(u8* obj)
{
    return obj[0x36];
}

BOOL saveFlagsBTestBit(u8* obj, u32 n)
{
    return Bits_Test((u32*)(obj + 0x40), n);
}

u8 saveSlotPlaythroughCountGet(u8* obj)
{
    return obj[0x34];
}

u32 saveFlagsAnyOfLow4(u8* obj)
{
    u32 f = *(u32*)(obj + 0x20);
    u32 r = f & 1;
    if (!r) {
        r = (f >> 1) & 1;
    }
    if (!r) {
        r = (f >> 2) & 1;
    }
    if (!r) {
        r = (f >> 3) & 1;
    }
    return r;
}

s8 saveSystemLastSlotGet(u8* sys)
{
    return sys[0x1BC9];
}

void* saveSlotBlockAt44(u8* obj)
{
    return obj + 0x44;
}

static inline void Bits_Set(u32* p, u32 n)
{
    while (n >= 32) {
        n -= 32;
        p++;
    }
    *p |= 1 << n;
}

void saveFlagsBSetBit(u8* obj, u32 n)
{
    Bits_Set((u32*)(obj + 0x40), n);
}

s16 fileMenuConfirmAnswerGet(void)
{
    return lbl_804CC0CC;
}

int saveCheckAlwaysFalse(void)
{
    return 0;
}

u8 saveSlotGetByte11(u8* obj)
{
    return obj[0x11];
}

u8 gameStatePlaythroughCountGet(u8* obj)
{
    return obj[0x9F];
}

void gameStatePlaythroughCountSet(u8* obj, u8 v)
{
    obj[0x9F] = v;
}

void gameOverPreloadRect(void)
{
    scriptRectPreLoad(widescreenFlagGet() ? lbl_8036C9C4 : lbl_8036C9C4 + 0x1A);
    soundFinishAllVoices(2000.0f);
}

static inline const char* GameOverRID(void)
{
    return widescreenFlagGet() ? lbl_8036C9C4 : lbl_8036C9C4 + 0x1A;
}

void gameOverScreenShow(void)
{
    soundFinishAllVoices(0.0f);
    soundBgmStartInSlot(0.0f, 0, lbl_8036C9C4 + 0x2D /* "BGM_GAMEOVER1" */);
    menuObjectSpawn(GameOverRID(), 0);
    infoPanelsKillAll();
    procCtrlInfoKill();
}

void procGameOverUpdate(void* p)
{
    if (lbl_804CB5B8->getHeld() & 0xC00) {
        nodeUnblock(p);
        soundBgmStopAll(2000.0f);
    }
}

void procGameOverUnloadRect(void)
{
    rectNodeUnlinkNamed(GameOverRID());
}

void* procGameOverSpawn(void* parent)
{
    return spriteCreateActive(lbl_80388A10, parent);
}

void procHelpUpdate(void* arg)
{
    helpWindowDraw(lbl_8041EB20, arg);
}

}
