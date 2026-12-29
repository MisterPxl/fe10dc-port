#include "game/names.h"
/* Round 18, functionally equal (check_regs.py: renamed/regs): soundBattleBgmEntryMatches. Self-contained: fn_800677E4.cpp with its exported fn_ bodies removed (originals the function inlines kept as static inline *_inl copies) plus the function. From wip/near.cpp. */
/* Cursor unit, turn helpers, BGM tables, music fade process, 800677E4..80068EC4. */
#include "game/rO_80065D64/trap.h"
#if TARGET_PC   /* the chapter record (FE10Data) is big-endian: its name pointer too */
#define FE10_CHAPNAME(p) ((char*)fe10_p32(fe10_ld32(p)))
#else
#define FE10_CHAPNAME(p) *p
#endif
#pragma auto_inline off

#if TARGET_PC
struct FlagTable {
    u8 pad0[0x144];
    FE10_P32(char) names[0x80]; /* 0x144 */
    u32 hashes[0x80];  /* 0x344 */
    u8 bits[0x10];     /* 0x544 */
};
#else
struct FlagTable {
    u8 pad0[0x144];
    char* names[0x80]; /* 0x144 */
    u32 hashes[0x80];  /* 0x344 */
    u8 bits[0x10];     /* 0x544 */
};
#endif

#if TARGET_PC
class Input {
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
    u32 v34() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); }
    void v38() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); }
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
    void v44() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v48() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); }
    void v4C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); }
    int v50() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x50); }
    int v54() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x54); }
};
#else
class Input {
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
    virtual u32 v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual int v50();
    virtual int v54();
};
#endif

#if TARGET_PC
struct SideList { FE10_P32(Unit) head; FE10_P32(Unit) tail; int n; };
#else
struct SideList { Unit* head; Unit* tail; int n; };
#endif
#if TARGET_PC
struct Mode { u32 rest : 6; u32 b6 : 1; u32 pad : 25; u8 pad4[0xD]; u8 f11; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Mode { u32 pad : 25; u32 b6 : 1; u32 rest : 6; u8 pad4[0xD]; u8 f11; };
#endif
#if TARGET_PC
struct MoveState { FE10_P32(Unit) unit; u8 pad4[0x11]; u8 f15; s8 f16; };
#else
struct MoveState { Unit* unit; u8 pad4[0x11]; u8 f15; s8 f16; };
#endif

extern "C" {
extern u8 lbl_803CAB38[];
extern SideList* lbl_804CB814;
extern int unitStatusBlocksAttackAlt(void*);
extern void mapPlaneSelect(Map*, int);
extern void mapMoveCostGridBuildForUnit(Map*, Unit*);
extern void mapMoveCostArmyFlagsSet(Map*, u8*);
extern s8 unitEffectiveMovement(Unit*);
extern void mapMoveRangeFloodFill(Map*, s8, s8, u16);
extern void mapPlaneFill(Map*, int, int);
extern void unitBallistaRangeMark(Unit*);
extern void unitSlotsRangeMark(Unit*);
extern MoveState lbl_803CA870;
extern void moveSessionResetFromUnit(MoveState*);
extern void moveSessionStartForUnit(MoveState*, Unit*);
extern void* messageTextResolve(const char*);
extern void noticePopupAdd(void*, int, int, int);
extern void moveLimitViewStart(void);
extern void moveLimitViewStop(void);
extern char lbl_803621D0[];
extern Unit* lbl_804CB568;
extern Input* lbl_804CB5B8;
extern Mode* gameDataSettingsPtr(void*);
extern void* disposFilePathForKind(void*, int);
extern int residentSymbolCount(void*);
extern void* residentSymbolName(void*, int);
#if TARGET_PC
extern FE10_PROTO int disposIsReinforcementWave(void*, ptr32<const void>);
#else
extern int disposIsReinforcementWave(void*, void*);
#endif
extern u8* chapterRecordAt(int);
extern int chapterFlagBitByKind(u8*, u8);
extern void gameDataChapterSet(void*, u8);
extern u32* residentDataFindByName(const char*);
extern int fn_80291188(const char*, const char*);
extern u32 stringHash(const char*);
extern int gameDataAnyFlagBit3To5(void*);
extern int gameDataFlagBit3Get(void*);
extern int gameDataFlagBit4Get(void*);
extern int gameDataFlagBit5Get(void*);
extern char** gameDataCurrentChapterRecord(void*);
extern char lbl_804CB56C[1];
extern void soundBgmSlotMute(int, f32);
extern void soundBgmSlotUnmute(int, f32);
extern void* sceneryRootGet(void);
#if TARGET_PC
extern FE10_PROTO void scenerySoundsStopAll(void*, p32arg);
#else
extern void scenerySoundsStopAll(void*, int);
#endif
extern void soundEnvVolumeRamp(int, f32, f32);
extern void gFogApplyBackgroundColour(void*);
#if TARGET_PC
extern FE10_PROTO void gfxClearColourSet(fe10_rgba);  /* FE10_PROTO: argument convention of the definition (tools/port/byvalfix.py) */
#define fn_80021754(a0) gfxClearColourSet(*(const fe10_rgba*)(a0))  /* FE10_PROTO */
#else
extern void gfxClearColourSet(int*);
#endif
extern void mapCursorSpritesUnload(void);
extern void markingEffectsDestroy(void);
extern u8 lbl_8037F9D8[];
extern u8 lbl_8037A1E8[];
extern u8* procFindByScript(void*);
#if TARGET_PC
extern FE10_PROTO void procCreate(void*, p32arg);
#else
extern void procCreate(void*, int);
#endif
extern void nodeTableDestroyByScript(void*);
extern void ctrlInfoStripStartHideNow(u8*);
extern void ctrlInfoStripStartShow(u8*);

static inline Unit* UnitAt(s8 x, s8 y) {
    u8 id = lbl_803EC898.ter[0][x + (y << 6)];
    return UnitGet(id);
}

Unit* unitAtCursor(void);

int clampStepWithin(int a, int b, int c);

static inline BOOL Usable(Unit* u) {
    if (u->flags10C & 5) {
        return 0;
    }
    return unitStatusBlocksAttackAlt(u->skills110) == 0;
}

Unit* armyNextActionableUnit(Unit* cur);

static inline void ShowMove2(Unit* u) {
    s8 x;
    s8 y;
    y = u->y;
    x = u->x;
    mapMoveRangeFloodFill(&lbl_803EC898, x, y, (s8)unitEffectiveMovement(u));
}

static inline void ShowMove(Unit* u) {
    mapPlaneSelect(&lbl_803EC898, 6);
    mapMoveCostGridBuildForUnit(&lbl_803EC898, u);
    mapMoveCostArmyFlagsSet(&lbl_803EC898, u->team);
    ShowMove2(u);
    mapPlaneSelect(&lbl_803EC898, 7);
    mapPlaneFill(&lbl_803EC898, 9, 0);
    unitBallistaRangeMark(u);
    unitSlotsRangeMark(u);
    mapPlaneSelect(&lbl_803EC898, 6);
}

void activeUnitMoveRangeShow(Unit* u);

void playerPhaseThreatRangeStep(void);

int mapCellSelectableCheck(s8 x, s8 y);

#pragma push
#pragma use_lmw_stmw on
void* disposResidentFind(void* key);
#pragma pop

static inline BOOL ChapterHas(u8* p) {
    BOOL r = 0;
    if (p != 0 && p[0x8D] != 0) {
        r = 1;
    }
    return r;
}

static inline int ChapterExists(int id) {
    return ChapterHas(chapterRecordAt(id));
}

int chapterHasBonusFlag(int id);

static inline BOOL ChapterOk(int id) {
    int r = 0;
    u8* p = chapterRecordAt(id);
    if (ChapterHas(p)) {
        if (chapterFlagBitByKind(p, gameDataSettingsPtr(lbl_803CAB38)->f11)) {
            r = 1;
        }
    }
    return r;
}

int chapterAdvanceToNext(void);

u8 chapterPreviousPlayableFind(int a);

/* Event flags, as in rC_8004BE18/decls.h */
static inline int flagFind(FlagTable* t, const char* name) {
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}
static inline bool flagTestBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return t->bits[i >> 3] & (1 << (i & 7));
}
static inline bool flagGetBit(FlagTable* t, int i) {
    if (i < 0 || i >= 0x80) {
        return false;
    }
    return flagTestBit(t, i);
}
static inline bool flagGet(FlagTable* t, const char* name) {
    if (name[0] == 0) {
        return false;
    }
    return flagGetBit(t, flagFind(t, name));
}
static inline bool flagExists(FlagTable* t, const char* name) {
    if (name[0] == 0) {
        return false;
    }
    return flagFind(t, name) >= 0;
}

#if TARGET_PC
struct GroupEnt {
    FE10_BP32(char) chap;   FE10_BP32(char) flag;   /* 4: FE10Data, big-endian */
    u8 val;       /* 8 */
    u8 pad9[3];
    FE10_BE32 result;   /* C */
};
#else
struct GroupEnt {
    char* chap;   /* 0 */
    char* flag;   /* 4 */
    u8 val;       /* 8 */
    u8 pad9[3];
    u32 result;   /* C */
};
#endif

static inline BOOL GroupMatch(GroupEnt* e, char** chap) {
#if TARGET_PC
    if (e->chap != 0 && fn_80291188(e->chap, (char*)fe10_p32(fe10_ld32(chap))) != 0)   /* chapter record: big-endian */
#else
    if (e->chap != 0 && fn_80291188(e->chap, *chap) != 0)
#endif
    {
        return 0;
    }
    if (e->flag != 0 && !flagExists((FlagTable*)lbl_803CAB38, e->flag)) {
        return 0;
    }
    if (e->flag != 0 && (e->val != 0) != flagGet((FlagTable*)lbl_803CAB38, e->flag)) {
        return 0;
    }
    return 1;
}

#pragma push
#pragma use_lmw_stmw on
u32 soundChapterGroupDataFind(char** chap);
#pragma pop

#if TARGET_PC
struct BgmEnt {
    FE10_BP32(char) chap;   /* 0: FE10Data, big-endian */
    u8 cond;      /* 4 */
    u8 pad5[3];
    FE10_BE32 a[4];     /* 8 */
    FE10_BE32 b[4];     /* 18 */
    FE10_BE32 f28;
    FE10_BE32 f2C;
    FE10_BE32 f30;
};
#else
struct BgmEnt {
    char* chap;   /* 0 */
    u8 cond;      /* 4 */
    u8 pad5[3];
    u32 a[4];     /* 8 */
    u32 b[4];     /* 18 */
    u32 f28;
    u32 f2C;
    u32 f30;
};
#endif

BOOL soundBgmNameMatch(const BgmEnt* e, char** chap);


#pragma push
#pragma use_lmw_stmw on
u32 soundMapBgmLookup(char** chap, int k);

u32 soundMapBgmSlotFind(char** chap, int k);
#pragma pop

u32 soundMapBgmWorldMapFind(char** chap);

u32 soundMapBgmBaseFind(char** chap);

u32 soundMapBgmPrepFind(char** chap);

#if TARGET_PC
struct BattleBgmEnt {
    FE10_BE32 result;   FE10_BP32(char) chap;   FE10_BP32(char) n1;     FE10_BP32(char) n2;     FE10_BP32(char) flag;   /* 10: FE10Data, big-endian */
    u8 t1;        /* 14 */
    u8 t2;        /* 15 */
    u8 s1;        /* 16 */
    u8 s2;        /* 17 */
    u8 val;       /* 18 */
    u8 either;    /* 19 */
};
#else
struct BattleBgmEnt {
    u32 result;   /* 0 */
    char* chap;   /* 4 */
    char* n1;     /* 8 */
    char* n2;     /* C */
    char* flag;   /* 10 */
    u8 t1;        /* 14 */
    u8 t2;        /* 15 */
    u8 s1;        /* 16 */
    u8 s2;        /* 17 */
    u8 val;       /* 18 */
    u8 either;    /* 19 */
};
#endif

#pragma push
#pragma use_lmw_stmw on
BOOL soundBattleBgmEntryMatches(const BattleBgmEnt* e, Unit* a, Unit* b);

u32 soundBattleBgmLookup(Unit* a, Unit* b);
#pragma pop

void bgmMuteFlagSet(void);

void bgmMuteFlagClear(void);

u8 bgmMuteFlagGet(void);

void bgmSlot0MuteFrames(int f);

void bgmSlot0UnmuteFrames(int f);

void scenerySoundsStopAllIfLoaded(int v);

struct Fade { u8 pad[0x60]; int v60; int v64; };

void mapScreenAmbientVolumeReset(Fade* p);

BOOL mapScreenBackdropStep(Fade* p);

void mapScreenEndCleanup(void);

void mapVisualizeHoldDrop(void);

void mapVisualizeHoldRaise(void);

void mapVisualizeHoldCountInc(void);

int mapVisualizeHoldCountGet(void);

void mapVisualizeHoldCountSet(int v);

static inline int FadeCount(void) {
    Fade* p = (Fade*)procFindByScript(lbl_8037F9D8);
    if (p != 0) {
        return p->v60;
    }
    return 0;
}

BOOL mapVisualizeIsUnheld(void);

u8* procBMapVisualizeFind(void);

void procBMapVisualizeSpawn(void);

void procBMapVisualizeKill(void);

#if TARGET_PC
struct MenuItem { u8 pad[0x18]; FE10_P32(u8) parent; u8 pad1C[0x32 - 0x1C]; s16 y; u8 pad34[2]; s16 h; };
#else
struct MenuItem { u8 pad[0x18]; u8* parent; u8 pad1C[0x32 - 0x1C]; s16 y; u8 pad34[2]; s16 h; };
#endif

void dialogueOpenHideCtrlInfo(void* x, MenuItem* m);

void dialogueBoxClampY(void* x, MenuItem* m);

void dialogueCloseShowCtrlInfo(void* x, MenuItem* m);
}

#pragma use_lmw_stmw on
extern "C" {
/* from fn_800677E4.cpp: 65 of 231 words differ */
BOOL soundBattleBgmEntryMatches(const BattleBgmEnt* e, Unit* a, Unit* b) {
    /*PERM*/
    char* na;
    char* nb;
    char* s;
    int v;
    /*ENDPERM*/
    na = a->person->name;
    {
    nb = b->person->name;
    if (e->chap != 0 && fn_80291188(e->chap, FE10_CHAPNAME(gameDataCurrentChapterRecord(lbl_803CAB38))) != 0) {
        return 0;
    }
    s = e->n1;
    if (s != 0 && fn_80291188(s, na) != 0) {
        if (!e->either) {
            return 0;
        }
        if (fn_80291188(s, nb) != 0) {
            return 0;
        }
    }
    v = (s8)e->t1;
    if (v >= 0 && v != a->team[8]) {
        if (!e->either) {
            return 0;
        }
        if (v != b->team[8]) {
            return 0;
        }
    }
    v = (s8)e->s1;
    if (v >= 0 && v != a->fd) {
        if (!e->either) {
            return 0;
        }
        if (v != b->fd) {
            return 0;
        }
    }
    s = e->n2;
    if (s != 0 && fn_80291188(s, nb) != 0) {
        if (!e->either) {
            return 0;
        }
        if (fn_80291188(s, na) != 0) {
            return 0;
        }
    }
    v = (s8)e->t2;
    if (v >= 0 && v != b->team[8]) {
        if (!e->either) {
            return 0;
        }
        if (v != a->team[8]) {
            return 0;
        }
    }
    v = (s8)e->s2;
    if (v >= 0 && v != b->fd) {
        if (!e->either) {
            return 0;
        }
        if (v != a->fd) {
            return 0;
        }
    }
    s = e->flag;
    if (s != 0 && !flagExists((FlagTable*)lbl_803CAB38, s)) {
        return 0;
    }
    s = e->flag;
    if (s != 0 && (e->val != 0) != flagGet((FlagTable*)lbl_803CAB38, s)) {
        return 0;
    }
    return 1;
    }
}


}
