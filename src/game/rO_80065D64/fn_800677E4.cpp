#include "game/names.h"
/* Cursor unit, turn helpers, BGM tables, music fade process, 800677E4..80068EC4. */
#include "game/rO_80065D64/trap.h"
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

Unit* unitAtCursor(void) {
    return UnitAt(*(f32*)(lbl_803CAB38 + 0x934), *(f32*)(lbl_803CAB38 + 0x938));
}

int clampStepWithin(int a, int b, int c) {
    int s = a + c;
    if (s > b) {
        return b - a;
    }
    if (s < 0) {
        c = -a;
    }
    return c;
}

static inline BOOL Usable(Unit* u) {
    if (u->flags10C & 5) {
        return 0;
    }
    return unitStatusBlocksAttackAlt(u->skills110) == 0;
}

Unit* armyNextActionableUnit(Unit* cur) {
    u8 team = lbl_803CAB38[0x11];
    Unit* first = lbl_804CB814[team].head;
    if (first == 0) {
        return 0;
    }
    if (cur != 0 && cur->team[8] != team) {
        cur = 0;
    }
    if (cur != 0) {
        Unit* start = cur->next;
        if (start == 0) {
            start = first;
        }
        for (cur = start; cur != 0; cur = cur->next) {
            if (Usable(cur)) {
                return cur;
            }
        }
        for (; first != start; first = first->next) {
            if (Usable(first)) {
                return first;
            }
        }
    } else {
        for (; first != 0; first = first->next) {
            if (Usable(first)) {
                return first;
            }
        }
    }
    return 0;
}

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

void playerPhaseThreatRangeStep(void) {
    Unit* u;
    u = UnitAt(*(f32*)(lbl_803CAB38 + 0x934), *(f32*)(lbl_803CAB38 + 0x938));
    if (lbl_804CB568 != u) {
        if ((lbl_804CB5B8->v34() & 0xF) || lbl_804CB5B8->v50() || lbl_804CB5B8->v54()) {
            if (u == 0) {
                moveLimitViewStop();
                lbl_804CB568 = 0;
            }
        } else if (gameDataSettingsPtr(lbl_803CAB38)->b6 != 1 && gameDataSettingsPtr(lbl_803CAB38)->f11 != 2) {
            lbl_804CB568 = u;
            if (u == 0 || u->team[8] == 0) {
                moveLimitViewStop();
            } else {
                ShowMove(u);
                moveLimitViewStart();
            }
        }
    }
}

int mapCellSelectableCheck(s8 x, s8 y) {
    Map* m = &lbl_803EC898;
    int i = x + (y << 6);
    s16 c = m->cost[i];
    if (c < 0) {
        return 0;
    }
    if (c == 0) {
        return 1;
    }
    if (m->g5[i]) {
        return 0;
    }
    Unit* u = UnitGet(m->ter[0][i]);
    if (u != 0 && u != lbl_803CA870.unit) {
        return 0;
    }
    return 1;
}

#pragma push
#pragma use_lmw_stmw on
void* disposResidentFind(void* key) {
    void* l = disposFilePathForKind(lbl_803CAB38 + 0x914, 4);
    int n = residentSymbolCount(l);
    int i;
    for (i = 0; i < n; i++) {
        void* e = residentSymbolName(l, i);
        if (disposIsReinforcementWave(e, key)) {
            return e;
        }
    }
    return 0;
}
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

int chapterHasBonusFlag(int id) {
    return ChapterExists(id);
}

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
struct GroupEnt {   /* FE10Data table: big-endian */
    FE10_BP32(char) chap;   FE10_BP32(char) flag;   /* 4 */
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

#if TARGET_PC
static inline BOOL GroupMatch(GroupEnt* e, char** chap) {
    if (e->chap != 0 && fn_80291188(e->chap, (char*)fe10_p32(fe10_ld32(chap))) != 0) {   /* chapter record: big-endian */
#else
static inline BOOL GroupMatch(GroupEnt* e, char** chap) {
    if (e->chap != 0 && fn_80291188(e->chap, *chap) != 0) {
#endif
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
u32 soundChapterGroupDataFind(char** chap) {
    u32* t = residentDataFindByName(lbl_803621D0 + 0x14);
    GroupEnt* e = (GroupEnt*)(t + 1);
#if TARGET_PC
    u32 n = fe10_ld32(t);
#else
    u32 n = *t;
#endif
    u32 i;
    for (i = 0; i < n; i++, e++) {
        if (GroupMatch(e, chap)) {
            break;
        }
    }
    return e->result;
}
#pragma pop

#if TARGET_PC
struct BgmEnt {   /* FE10Data table: big-endian */
    FE10_BP32(char) chap;   /* 0 */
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

BOOL soundBgmNameMatch(const BgmEnt* e, char** chap) {
    char* c = e->chap;
#if TARGET_PC
    if (c != 0 && fn_80291188(c, (char*)fe10_p32(fe10_ld32(chap))) != 0)   /* chapter record: big-endian */
#else
    if (c != 0 && fn_80291188(c, *chap) != 0)
#endif
    {
        return 0;
    }
    switch (e->cond) {
    case 0:
        return 1;
    case 1:
        return gameDataAnyFlagBit3To5(lbl_803CAB38) == 0;
    case 2:
        return gameDataFlagBit3Get(lbl_803CAB38);
    case 3:
        return gameDataFlagBit4Get(lbl_803CAB38);
    case 4:
        return gameDataFlagBit5Get(lbl_803CAB38);
    default:
        return 1;
    }
}


#pragma push
#pragma use_lmw_stmw on
u32 soundMapBgmLookup(char** chap, int k) {
    u32* t = residentDataFindByName(lbl_803621D0 + 0x2B);
    BgmEnt* e = (BgmEnt*)(t + 1);
#if TARGET_PC
    u32 n = fe10_ld32(t);
#else
    u32 n = *t;
#endif
    u32 i;
    for (i = 0; i < n; i++, e++) {
        if (soundBgmNameMatch(e, chap)) {
            break;
        }
    }
    u32 v = e->a[k];
    if (v != 0) {
        return v;
    }
    return e->a[0];
}

#if TARGET_PC
const char* soundMapBgmSlotFind(char** chap, int k) {   /* host: the BGM name (a Wii address in the BE table) as a pointer */
    u32* t = residentDataFindByName(lbl_803621D0 + 0x2B);
    BgmEnt* e = (BgmEnt*)(t + 1);
#if TARGET_PC
    u32 n = fe10_ld32(t);
#else
    u32 n = *t;
#endif
    u32 i;
    for (i = 0; i < n; i++, e++) {
        if (soundBgmNameMatch(e, chap)) {
            break;
        }
    }
    return (const char*)fe10_p32(e->b[k]);
}
#else
u32 soundMapBgmSlotFind(char** chap, int k) {
    u32* t = residentDataFindByName(lbl_803621D0 + 0x2B);
    BgmEnt* e = (BgmEnt*)(t + 1);
#if TARGET_PC
    u32 n = fe10_ld32(t);
#else
    u32 n = *t;
#endif
    u32 i;
    for (i = 0; i < n; i++, e++) {
        if (soundBgmNameMatch(e, chap)) {
            break;
        }
    }
    return e->b[k];
}
#endif
#pragma pop

u32 soundMapBgmWorldMapFind(char** chap) {
    u32* t = residentDataFindByName(lbl_803621D0 + 0x2B);
    BgmEnt* e = (BgmEnt*)(t + 1);
#if TARGET_PC
    u32 n = fe10_ld32(t);
#else
    u32 n = *t;
#endif
    u32 i;
    for (i = 0; i < n; i++, e++) {
        if (soundBgmNameMatch(e, chap)) {
            break;
        }
    }
    return e->f28;
}

u32 soundMapBgmBaseFind(char** chap) {
    u32* t = residentDataFindByName(lbl_803621D0 + 0x2B);
    BgmEnt* e = (BgmEnt*)(t + 1);
#if TARGET_PC
    u32 n = fe10_ld32(t);
#else
    u32 n = *t;
#endif
    u32 i;
    for (i = 0; i < n; i++, e++) {
        if (soundBgmNameMatch(e, chap)) {
            break;
        }
    }
    return e->f2C;
}

u32 soundMapBgmPrepFind(char** chap) {
    u32* t = residentDataFindByName(lbl_803621D0 + 0x2B);
    BgmEnt* e = (BgmEnt*)(t + 1);
#if TARGET_PC
    u32 n = fe10_ld32(t);
#else
    u32 n = *t;
#endif
    u32 i;
    for (i = 0; i < n; i++, e++) {
        if (soundBgmNameMatch(e, chap)) {
            break;
        }
    }
    return e->f30;
}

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

u32 soundBattleBgmLookup(Unit* a, Unit* b) {
    u32* t = residentDataFindByName(lbl_803621D0 + 0x3C);
    BattleBgmEnt* e = (BattleBgmEnt*)(t + 1);
#if TARGET_PC
    u32 n = fe10_ld32(t);
#else
    u32 n = *t;
#endif
    u32 i;
    for (i = 0; i < n; i++, e++) {
        if (soundBattleBgmEntryMatches(e, a, b)) {
            break;
        }
    }
    return e->result;
}
#pragma pop

void bgmMuteFlagSet(void) {
    lbl_804CB56C[0] = 1;
}

void bgmMuteFlagClear(void) {
    lbl_804CB56C[0] = 0;
}

u8 bgmMuteFlagGet(void) {
    return lbl_804CB56C[0];
}

void bgmSlot0MuteFrames(int f) {
    soundBgmSlotMute(0, f);
    lbl_804CB56C[0] = 1;
}

void bgmSlot0UnmuteFrames(int f) {
    lbl_804CB56C[0] = 0;
    soundBgmSlotUnmute(0, f);
}

void scenerySoundsStopAllIfLoaded(int v) {
    void* p = sceneryRootGet();
    if (p != 0) {
        scenerySoundsStopAll(p, v);
    }
}

struct Fade { u8 pad[0x60]; int v60; int v64; };

void mapScreenAmbientVolumeReset(Fade* p) {
    p->v60 = 0;
    p->v64 = 0;
    soundEnvVolumeRamp(2, 1.0f, 0.0f);
}

BOOL mapScreenBackdropStep(Fade* p) {
    if (p->v64 != p->v60) {
        if (p->v60 == 0) {
            gFogApplyBackgroundColour(p);
        } else {
            int e = 0;
            gfxClearColourSet(&e);
        }
        p->v64 = p->v60;
    }
    return p->v60 != 0;
}

void mapScreenEndCleanup(void) {
    mapCursorSpritesUnload();
    markingEffectsDestroy();
    int e = 0;
    gfxClearColourSet(&e);
    soundEnvVolumeRamp(2, 1.0f, 0.0f);
}

void mapVisualizeHoldDrop(void) {
    Fade* p = (Fade*)procFindByScript(lbl_8037F9D8);
    if (p != 0 && --p->v60 == 0) {
        soundEnvVolumeRamp(2, 1.0f, 0.0f);
    }
}

void mapVisualizeHoldRaise(void) {
    Fade* p = (Fade*)procFindByScript(lbl_8037F9D8);
    if (p != 0) {
        if (p->v60 == 0) {
            soundEnvVolumeRamp(2, 0.0f, 0.0f);
        }
        p->v60++;
    }
}

void mapVisualizeHoldCountInc(void) {
    Fade* p = (Fade*)procFindByScript(lbl_8037F9D8);
    if (p != 0) {
        p->v60++;
    }
}

int mapVisualizeHoldCountGet(void) {
    Fade* p = (Fade*)procFindByScript(lbl_8037F9D8);
    if (p != 0) {
        return p->v60;
    }
    return 0;
}

void mapVisualizeHoldCountSet(int v) {
    Fade* p = (Fade*)procFindByScript(lbl_8037F9D8);
    if (p != 0) {
        p->v60 = v;
    }
}

static inline int FadeCount(void) {
    Fade* p = (Fade*)procFindByScript(lbl_8037F9D8);
    if (p != 0) {
        return p->v60;
    }
    return 0;
}

BOOL mapVisualizeIsUnheld(void) {
    if (procFindByScript(lbl_8037F9D8) == 0) {
        return 0;
    }
    if (FadeCount() > 0) {
        return 0;
    }
    return 1;
}

u8* procBMapVisualizeFind(void) {
    return procFindByScript(lbl_8037F9D8);
}

void procBMapVisualizeSpawn(void) {
    procCreate(lbl_8037F9D8, 4);
}

void procBMapVisualizeKill(void) {
    nodeTableDestroyByScript(lbl_8037F9D8);
}

#if TARGET_PC
struct MenuItem { u8 pad[0x18]; FE10_P32(u8) parent; u8 pad1C[0x32 - 0x1C]; s16 y; u8 pad34[2]; s16 h; };
#else
struct MenuItem { u8 pad[0x18]; u8* parent; u8 pad1C[0x32 - 0x1C]; s16 y; u8 pad34[2]; s16 h; };
#endif

void dialogueOpenHideCtrlInfo(void* x, MenuItem* m) {
    lbl_803CAB38[0x92C] = 0xF;
    u8* par = m->parent;
    u8* f = procFindByScript(lbl_8037A1E8);
    if (par == f) {
        ctrlInfoStripStartHideNow(f);
    }
}

void dialogueBoxClampY(void* x, MenuItem* m) {
    s16 h = m->h;
    if (m->y + (h >> 1) > 0xE0) {
        m->y = (0x1C0 - h) >> 1;
    }
}

void dialogueCloseShowCtrlInfo(void* x, MenuItem* m) {
    u8* par = m->parent;
    u8* f = procFindByScript(lbl_8037A1E8);
    if (par == f) {
        ctrlInfoStripStartShow(f);
    }
}
}
