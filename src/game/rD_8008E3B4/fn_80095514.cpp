#include "game/names.h"
/* Round 23 (r23b), exact: scriptGMapPointOn. From equiv/fn_80095514.cpp with the scale `f32 v = 0.01f * d;` computed
   before the colour object is built. */
/* symcheck: (a) block 11: the original leaves the int-to-float bias in f2 before worldMapPointEffectCreate (GMap*, int, int, int, u8*, f32), which reads r3-r7 and f1 (clean with --virt-this). */
#include "game/rD_8008E3B4/types.h"

extern "C" {

#if TARGET_PC
typedef struct FlagTable {
    u8 pad0[0x10];
    u8 b10;             /* 0x10 */
    u8 b11;             /* 0x11: difficulty / mode */
    u8 pad12[0x144 - 0x12];
    FE10_P32(char) names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#else
typedef struct FlagTable {
    u8 pad0[0x10];
    u8 b10;             /* 0x10 */
    u8 b11;             /* 0x11: difficulty / mode */
    u8 pad12[0x144 - 0x12];
    char* names[0x80];  /* 0x144 */
    u32 hashes[0x80];   /* 0x344 */
    u8 bits[0x10];      /* 0x544 */
    u8 pad554[0x988 - 0x554];
} FlagTable;
#endif

extern FlagTable lbl_803CAB38;
FlagTable* gameDataSettingsPtr(FlagTable* t);
u32 stringHash(const char* s);        /* string hash */
int fn_80291188(const char* a, const char* b); /* strcmp */

typedef struct ModeArrays {
    u8 pad0[0x24];
    u32 a[8];   /* 0x24: modes 0 and 3 */
    u32 b[8];   /* 0x44: mode 1 */
    u32 c[8];   /* 0x64: mode 2 */
} ModeArrays;
#if TARGET_PC
FE10_PROTO const char* chapterVictoryConditionGet(ModeArrays* m, int idx);
#else
u32 chapterVictoryConditionGet(ModeArrays* m, int idx);
#endif

u32 chapterDefeatConditionGet(ModeArrays* m, int idx);


int affinityIndexFromName(void* p);

#if TARGET_PC
typedef struct Obj90 { u8 pad[0x90]; FE10_P32(void) p90; } Obj90;
#else
typedef struct Obj90 { u8 pad[0x90]; void* p90; } Obj90;
#endif

static inline int flagFind(FlagTable* t, const char* name)
{
    u32 h = stringHash(name);
    int i;
    for (i = 0; i < 0x80; i++) {
        if (h == t->hashes[i] && fn_80291188(t->names[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

static inline BOOL flagSlotUsed(FlagTable* t, int i)
{
    return i >= 0 && i < 0x80 && t->names[i] != NULL;
}

static inline void flagClearBit(FlagTable* t, int i)
{
    if (i >= 0 && i < 0x80) {
        t->bits[i >> 3] &= ~(1 << (i & 7));
    }
}
int scriptGlobal(char* name);



static inline BOOL flagTestBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return 0;
    }
    return (t->bits[i >> 3] & (1 << (i & 7))) != 0;
}

static inline BOOL flagGetBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return 0;
    }
    return flagTestBit(t, i);
}

static inline BOOL flagGet(FlagTable* t, const char* name)
{
    if (name[0] == 0) {
        return 0;
    }
    return flagGetBit(t, flagFind(t, name));
}


static inline void flagSetBit3(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    t->bits[i >> 3] |= (1 << (i & 7));
}

static inline void flagSetBit2(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagSetBit3(t, i);
}

static inline void flagSetBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagSetBit2(t, i);
}
int scriptSet(const char* name);


static inline void flagClrBit3(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    t->bits[i >> 3] &= ~(1 << (i & 7));
}

static inline void flagClrBit2(FlagTable* t, int i)
{
    if (i < 0) {
        return;
    }
    flagClrBit3(t, i);
}

static inline void flagClrBit(FlagTable* t, int i)
{
    if (i < 0 || i >= 0x80) {
        return;
    }
    flagClrBit2(t, i);
}
int scriptClr(const char* name);



/* String pool: "E_Talk", "BGM_DEAD1", "BGM_DEAD2", ... (see NOTES.md) */
extern char lbl_80363B74[];
#if TARGET_PC
FE10_PROTO extern unsigned int lbl_804CB878;
#else
extern u32 lbl_804CB878[2];
#endif
extern u32 lbl_804CB700;
extern u8* lbl_804CB810;
extern u8 lbl_80381678[0x14];
extern u8 lbl_8038168C[0x14];
extern u8 lbl_803816A0[0x14];
extern u8 lbl_803E5064[0x24];

#if TARGET_PC
FE10_PROTO struct Proc * nodeTableFindByName(const char* name);
#else
int nodeTableFindByName(const char* name);
#endif
void talkHookNop(void* ctx);
void talkOpenByName(void* ctx, void* p);
void talkWindowResetForMessage(void* ctx);
void talkOpenById(void* ctx, void* p);
void talkResume(void* ctx);
void* eventParentGet(void);
void* procCreate(void* cls, void* parent);
void* spriteCreateActive(void* cls, void* parent);
void nodeUnblock(void* proc);
#if TARGET_PC
FE10_PROTO void messageArgSetInt(ptr32<const void>, ptr32<const void>);
FE10_PROTO void messageArgSetString(ptr32<const void>, void* p);
#else
void messageArgSetInt(void* ctx, const char* str);
void messageArgSetString(void* ctx, void* p);
#endif
#if TARGET_PC
FE10_PROTO void* personRecordById(ptr32<const void>);
#else
void* personRecordById(void* p);
#endif
void* personDisplayName(void* p);
void mapCursorSetTilePos(FlagTable* t, f32 x, f32 y);
void cameraSnapFocusAndEye(void);
int cameraIsStillMoving(int v);
u8* scriptVmGetCurrent(void);

static inline u8* GetUnit(u8 id)
{
    if (id != 0) {
        return lbl_804CB810 + (id - 1) * 0x3f0;
    }
    return NULL;
}
int scriptTalkEventDirect(void* ctx);

int scriptTalkEvent(void* ctx);

int scriptTalkResume(void* ctx);

int scriptTalkLeave(void* ctx);

BOOL scriptTalkExist(void);

int scriptMessSetIntArg(void* ctx, const char* str);

int scriptMessSetStringArg(void* ctx, void* p);

int scriptMessSetPersonNameArg(void* ctx, void* p);

int scriptInstantFocus(int x, int y);

int scriptFocus(int x, int y);

void focusWaitUpdate(void* proc);


/* An inline setter keeps the constant 1 out of a callee-saved register. */
static inline void setFlag1C(u8* p)
{
    p[0x1c] = 1;
}
int scriptFocusWait(void);

void focusHardWaitUpdate(void* proc);

int scriptFocusHardWait(void);

int scriptUnitFocus(int id);



#if TARGET_PC
class SndObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); }
    void v0C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); }
    int v10() { return fe10_vcall_vt<int>(this, this->fe10_vt, 0x10); }
    void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); }
    void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); }
    void v1C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); }
    void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); }
    void v24(int v) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24, v); }
    void v28(int v) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28, v); }
    void v2C(int v) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C, v); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void v38(f32 vol, f32 time) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, vol, time); }
};
#else
class SndObj {
public:
    virtual void v08();
    virtual void v0C();
    virtual int v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(int v);
    virtual void v28(int v);
    virtual void v2C(int v);
    virtual void v30();
    virtual void v34();
    virtual void v38(f32 vol, f32 time);
};
#endif

extern u8* lbl_803CA870[];
#if TARGET_PC
typedef struct BattleState {
    u8 pad0[0xde0];
    u8 sub[0x80c];
    u32 rest : 30;     /* 0x15EC */
    u32 flag30 : 1;      /* 0xDE0 */
    u32 flag31 : 1;
    u8 pad15F0[0x58];
} BattleState;  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
typedef struct BattleState {
    u8 pad0[0xde0];
    u8 sub[0x80c];      /* 0xDE0 */
    u32 flag31 : 1;     /* 0x15EC */
    u32 flag30 : 1;
    u32 rest : 30;
    u8 pad15F0[0x58];
} BattleState;
#endif
extern BattleState lbl_803C8E80;
extern void* lbl_804CA4D8;
extern u8 lbl_803EC898[];
extern u8* lbl_804CB814;

void* personEscapeMessageKey(void* pid);
void* personDeathMessageKey(void* pid);
#if TARGET_PC
FE10_PROTO void * residentSymbolFind(void* ctx);
#else
int residentSymbolFind(void* ctx);
#endif
u8* battleDownedCombatant(BattleState* p);
void soundBgmPauseAll(f32 v);
SndObj* soundBgmSlotGet(s8 ch);
int skillTableHasName(void* list, void* skill);
void soundBgmStartInSlot(s8 ch, const char* name, f32 v);
void bgmMuteFlagSet(void);
void unitLeaveField(void* unit);
void mapUnitsAndFogRefresh(void* map);
void unitMoveProcEnsure(void);
void armyRelationTableBuild(u8* mask, int v);
void unitDropCarriedPartner(void* unit, s8 x, s8 y, int v);
void unitsLoadPostNop(void);
void fogBufferRebuild(void);
void unitStatusTimersClearAll(void* p);
int unitEffectiveMaxHp(void* unit);
void unitSetHp(void* unit, s16 v);
void unitTransformUpdate(void* unit, int v);
void unitInitTransformGauge(void* unit);
int scriptDefaultEscapeTalk(void);

int scriptDefaultDieTalk(void);

int scriptUnitEscape(int id);


#pragma use_lmw_stmw on

int scriptAllUnitEscape(void);

#pragma use_lmw_stmw off

int scriptUnitResetStatus(int id);



#pragma use_lmw_stmw on

int scriptUnitResetStatusWholeForce(int army);

#pragma use_lmw_stmw off

#if TARGET_PC
typedef struct ProcFlags {
    u8 pad0[0x54];
    FE10_P32(void) p54;
    FE10_P32(void) p58;
    u8 pad5c[0x10];
    u32 flags;  /* 0x6C */
} ProcFlags;
#else
typedef struct ProcFlags {
    u8 pad0[0x54];
    void* p54;
    void* p58;
    u8 pad5c[0x10];
    u32 flags;  /* 0x6C */
} ProcFlags;
#endif

int scriptFadeIsBlackHolding(void);
int fadeStateIsBlackHolding(void);
int scriptFadeIsWhiteHolding(void);
int fadeStateIsWhiteHolding(void);
void forceFadeStart(int a, int b);
void fadeOverlayStartMapped(u8 a, int b);
void soundEnvVolumeRamp(int a, f32 x, f32 y);
void soundSfxVolumeRamp(int a, f32 x, f32 y);
void scriptFadeStateSave(ProcFlags* p);

void scriptFadeStateRestore(ProcFlags* p);


typedef struct UnitItem {
    u8 data[0x28];
} UnitItem;

void itemSlotClearReturnSelf(UnitItem* item);
void itemSlotCopyFull(UnitItem* item, UnitItem* src);
void itemSlotDtor(UnitItem* item, int flag);
void itemSlotInit(UnitItem* item, void* data);
void unitItemAddWithFlags(void* a, UnitItem* item, void* proc);
void getItemShowingGiveItem(ProcFlags* p);



extern u8 lbl_803816B4[0x14];
extern u8 lbl_803816F0[0x14];
extern u8 lbl_8038172C[0x14];
void* itemRecordByName(void* x);
void* skillRecordByName(void* x);

#if TARGET_PC
typedef struct UnitProc {
    u8 pad0[0x54];
    FE10_P32(void) unit;   FE10_P32(void) data;   /* 0x58 */
    u8 pad5c[4];
    int v60;      /* 0x60 */
} UnitProc;
#else
typedef struct UnitProc {
    u8 pad0[0x54];
    void* unit;   /* 0x54 */
    void* data;   /* 0x58 */
    u8 pad5c[4];
    int v60;      /* 0x60 */
} UnitProc;
#endif
int scriptGi(int id, void* x);

int scriptGs(int id, void* x);


int gameDataMoneyGet(FlagTable* t);
void gameDataMoneySet(FlagTable* t, int v);
void getGoldNotice(int v, void* proc, void* unit);
void scriptGoldGain(UnitProc* proc);

int scriptMindGetMoney(int v);


void dictionaryFlagTest(const char* name);
void dictionaryFlagSet(const char* name);
void dictionaryFlagClear(const char* name);
void saveSystemFlagSet(int v);
void scriptDDFlagCheck(const char* name);

int scriptDDFlagOn(const char* name);

int scriptDDFlagOff(const char* name);

int scriptDDExtraFlagAmlitaOn(void);


#if TARGET_PC   /* also the widened static data (0x84000000..) and the host data alias: see script.h */
#undef IsValidPtr
#define IsValidPtr(p) \
    (((u32)(p) >= 0x80000000 && (u32)(p) < 0x81800000) || ((u32)(p) >= 0x90000000 && (u32)(p) < 0x98000000) \
     || ((u32)(p) >= 0x84000000 && (u32)(p) < 0x88000000) || ((u32)(p) >= 0x60000000 && (u32)(p) < 0x80000000))
#else
#define IsValidPtr(p) \
    (((u32)(p) >= 0x80000000 && (u32)(p) < 0x81800000) || ((u32)(p) >= 0x90000000 && (u32)(p) < 0x98000000))
#endif

void* rectNodeFindByName(void* p);
void menuObjectSpawn(void* p, void* parent);
void rectNodeUnlinkNamed(void* p);
f32 rectFloatGet(void* p, u8 v);
int scriptRectBuild(void* p);

int scriptRectLeave(void* p);

int scriptRectKill(void* p);

int scriptRectKillAll(void);

int scriptRectGet(void* p, int v);



void rectFloatSet(void* q, u8 kind, f32 v);
void rectFloatEaseStart(void* q, int kind, int b, f32 x, f32 y, f32 z);
void rectAnchorFromAlign(void* q, int v);
int scriptRectSet(void* p, int kind, int val);

int scriptRectSetCurve(void* p, int kind, int b, int x, int y, int z);

int scriptRectAdjustBoundary(void* p, int v);



typedef struct Sprite {
    u8 pad0[0x40];
    f32 x;    /* 0x40 */
    f32 y;    /* 0x44 */
    u8 pad48[0xc];
    f32 v54;  /* 0x54 */
    f32 v58;  /* 0x58 */
} Sprite;
int scriptRectSetPos(void* p, int x, int y);


#if TARGET_PC
typedef struct MoveProc {
    u8 pad0[0x30];
    f32 from58;   /* 0x30 */
    f32 to58;     /* 0x34 */
    u8 pad38[4];
    f32 fromX;    /* 0x3C */
    f32 fromY;    /* 0x40 */
    f32 from54;   /* 0x44 */
    f32 toX;      /* 0x48 */
    f32 toY;      /* 0x4C */
    f32 to54;     FE10_P32(void) obj;    /* 0x54 */
    u8 pad58[8];
    int time;     /* 0x60 */
    int duration; /* 0x64 */
    int v68;      /* 0x68 */
} MoveProc;
#else
typedef struct MoveProc {
    u8 pad0[0x30];
    f32 from58;   /* 0x30 */
    f32 to58;     /* 0x34 */
    u8 pad38[4];
    f32 fromX;    /* 0x3C */
    f32 fromY;    /* 0x40 */
    f32 from54;   /* 0x44 */
    f32 toX;      /* 0x48 */
    f32 toY;      /* 0x4C */
    f32 to54;     /* 0x50 */
    void* obj;    /* 0x54 */
    u8 pad58[8];
    int time;     /* 0x60 */
    int duration; /* 0x64 */
    int v68;      /* 0x68 */
} MoveProc;
#endif

f32 easeValue(int mode, f32 from, f32 to, f32 t, f32 d);
void rectTweenUpdate(MoveProc* proc);



extern u8 lbl_80381768[0x14];
int rectTweenStart(void* p, int x, int y, int dur, int v68, f32 scale);

int scriptRectMove(void* p, int x, int y, int pct, int dur, int v68);

int scriptRectMoveOffset(void* p, int x, int y, int dur, int v68);


void rectFadeProcSpawnIn(void* q, u8 v);
int scriptRectFadeIn(void* p, int v);



#define SPRITE_CALL_U8(name, func)  \
void func(void* q, u8 v);           \
int name(void* p, int v)            \
{                                   \
    void* q;                        \
    if (!IsValidPtr(p)) {           \
        return 0;                   \
    }                               \
    q = rectNodeFindByName(p);             \
    if (q == NULL) {                \
        return 0;                   \
    }                               \
    func(q, v);                     \
    return 1;                       \
}




void scriptRectSetDepthFromEntry(void* q, f32 v);
f32 scriptRectGetDepthFromEntry(void* q);
int scriptRectSetDepth(void* p, int v);

int scriptRectGetDepth(void* p);


extern char lbl_803E5028[0x18];
char* strcpy(char* dst, const char* src);
void procGMapDispSpawn(void* p, void* parent);
void* worldMapFindByName(void* p);
void worldMapDestroy(void* q);
int scriptGMapSetCurrentGID(char* s);

int scriptGMapBuild(void* p);

int scriptGMapKill(void* p);

int scriptGMapPos(int x, int y);



void worldMapCameraMoveTo(void* q, f32 x, f32 y, f32 sx, f32 sy, int dur, int mode);
int scriptMapMoveStep(int x, int y, int dur, int mode, f32 sx, f32 sy);

int scriptGMapMove(int x, int y, int sx, int sy, int dur, int mode);

int scriptGMapMoveOffset(int x, int y, int sx, int sy, int dur, int mode);



#define WIN_CALL_INT(name, func)              \
void func(void* q, int v);                    \
int name(int v)                               \
{                                             \
    void* q;                                  \
    if (lbl_804CB700 & 0x8001) {              \
        v = 0;                                \
    }                                         \
    if (!IsValidPtr(lbl_803E5028)) {          \
        return 0;                             \
    }                                         \
    q = worldMapFindByName(lbl_803E5028);            \
    if (q == NULL) {                          \
        return 0;                             \
    }                                         \
    func(q, v);                               \
    return 1;                                 \
}




typedef struct GXColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} GXColor;

void worldMapPointEffectCreate(void* q, int a, int b, int c, GXColor col, f32 v);

struct Color2 {
    GXColor c;
    Color2(u32 color)
    {
        GXColor t = { (u8)(color >> 16), (u8)(color >> 8), (u8)color, 0xff };
        c = t;
    }
};

static inline void callColor(void* q, int a, int b, int c, GXColor col, f32 v)
{
    worldMapPointEffectCreate(q, a, b, c, col, v);
}



/* GMap commands on the map named by lbl_803E5028 (GMapSetCurrentGID), skipped while fast-forwarding. */
#define WIN_F_CALL1(name, func)               \
void func(void* q, int v);                    \
int name(int v)                               \
{                                             \
    void* q;                                  \
    if (!IsValidPtr(lbl_803E5028)) {          \
        return 0;                             \
    }                                         \
    if (lbl_804CB700 & 0x8001) {              \
        return 0;                             \
    }                                         \
    q = worldMapFindByName(lbl_803E5028);            \
    if (q == NULL) {                          \
        return 0;                             \
    }                                         \
    func(q, v);                               \
    return 1;                                 \
}

#define WIN_F_CALL0(name, func)               \
void func(void* q);                           \
int name(void)                                \
{                                             \
    void* q;                                  \
    if (!IsValidPtr(lbl_803E5028)) {          \
        return 0;                             \
    }                                         \
    if (lbl_804CB700 & 0x8001) {              \
        return 0;                             \
    }                                         \
    q = worldMapFindByName(lbl_803E5028);            \
    if (q == NULL) {                          \
        return 0;                             \
    }                                         \
    func(q);                                  \
    return 1;                                 \
}

#define WIN_TEST1(name, func)                 \
int func(void* q, int v);                     \
int name(int v)                               \
{                                             \
    if (!IsValidPtr(lbl_803E5028)) {          \
        return 0;                             \
    }                                         \
    if (func(worldMapFindByName(lbl_803E5028), v)) { \
        return 1;                             \
    }                                         \
    return 0;                                 \
}

#define WIN_CALL1(name, func)                 \
void func(void* q, int v);                    \
int name(int v)                               \
{                                             \
    void* q;                                  \
    if (!IsValidPtr(lbl_803E5028)) {          \
        return 0;                             \
    }                                         \
    q = worldMapFindByName(lbl_803E5028);            \
    if (q == NULL) {                          \
        return 0;                             \
    }                                         \
    func(q, v);                               \
    return 1;                                 \
}





#if TARGET_PC
FE10_PROTO void worldMapRegionOn(void* q, int a, p32arg);
#else
void worldMapRegionOn(void* q, int a, int b);
#endif
int scriptGMapRegionOn(int a, int b);






void worldMapFlagMarkOn(void* q, int a, int b, int c, int d, BOOL e);

#pragma use_lmw_stmw on

int scriptGMapFlagMarkOn(int a, int b, int c, int d, int e);

#pragma use_lmw_stmw off










#define WIN_F_CALL_BOOL(name, func)           \
void func(void* q, int a, BOOL b);            \
int name(int a, int b)                        \
{                                             \
    void* q;                                  \
    if (!IsValidPtr(lbl_803E5028)) {          \
        return 0;                             \
    }                                         \
    if (lbl_804CB700 & 0x8001) {              \
        return 0;                             \
    }                                         \
    q = worldMapFindByName(lbl_803E5028);            \
    if (q == NULL) {                          \
        return 0;                             \
    }                                         \
    func(q, a, b != 0);                       \
    return 1;                                 \
}




typedef struct WinEntry {
    s16 v0;
    u16 pad2;
    u16 flags4;
    u8 pad6[0xa];
} WinEntry;
void gmapCurveDrawWaitUpdate(UnitProc* proc);


extern u8 lbl_8038177C[0x14];
int scriptGMapCurveDrawWait(void);






void* chapterDataFind(u8 v);
#if TARGET_PC
FE10_PROTO ptr32<char> soundMapBgmWorldMapFind(void* p);
#else
char* soundMapBgmWorldMapFind(void* p);
#endif
void soundBgmStartInSlotWithLevels(s8 ch, char* name, f32 vol, f32 b);
void bgmMuteFlagClear(void);

static inline int BgmPlay(char* name)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (!(lbl_804CB700 & 1)) {
        soundBgmStartInSlotWithLevels(0, name, 1.0f, 0.0f);
    }
    bgmMuteFlagClear();
    return 1;
}
int scriptGMapBGMPlay(void);

int scriptGMapBGMStop(void);


void scriptDialogOpen(void* parent, char* s, int a, int b);
void scriptDialogOpenTutorial(void* parent, char* s, int a, int b);
void scriptDialogOpenTd(void* parent, char* s, int a, int b);
void* procTutEventFind(void);
char* messageTextResolve(const char* s);
char* strchr(const char* s, int c);

#define MESS_CALL(name, func)                \
int name(char* s)                            \
{                                            \
    if (!IsValidPtr(s)) {                    \
        return 0;                            \
    }                                        \
    func(eventParentGet(), s, 0, 0);            \
    setFlag1C(scriptVmGetCurrent());                \
    return 0;                                \
}

int scriptTd(char* s);

int scriptTde(void);


void scriptDialog2ItemsSetup(char* a, char* b);
void dialogChoiceBox3Open(char* a, char* b, char* c);
void scriptDialog3ItemsSetup(char* a, char* b, char* c, int d, int e, int f);
int scriptDialog2Items(char* a, char* b);

int scriptDialog3Items(char* a, char* b, char* c);

int scriptDialog3ItemsWithSt(char* a, char* b, char* c, int d, int e, int f);



void dialogChoiceBox4Open(char* a, char* b, char* c, char* d);
void scriptDialogResult(void);
void facePreloadForId(char* s, int v);
int scriptDialog4Items(char* a, char* b, char* c, char* d);

void scriptDialogResultThunk(void);

int scriptFacePreLoad(char* s);



u8* faceSlotAt(int id);
int widescreenFlagGet(void);
f32 faceCoordAspectAdjust(void* q, f32 x);
void faceCreateInSlot(int id, char* name, int x, int y, int flags, int a, int b);
#if TARGET_PC
FE10_PROTO void faceFadeInStart(int id, int frames, p32arg);
FE10_PROTO void faceFadeOutStart(int id, int frames, p32arg);
#else
void faceFadeInStart(int id, int frames, int v);
void faceFadeOutStart(int id, int frames, int v);
#endif
void faceSlotRelease(int id);
void facesReleaseAll(int id);
#if TARGET_PC
FE10_PROTO void faceBrightSpawn(int id, int v, int frames, p32arg);
#else
void faceBrightSpawn(int id, int v, int frames, int w);
#endif
int scriptFaceCreate(int id, char* name, int x, int y, int ms, int flags);

int scriptFaceDelete(int id, int ms);

int scriptFaceDeleteImm(int id);

int scriptFaceDeleteImmAll(int id);

int scriptFaceSetBright(int id, int v, int ms);



typedef struct FaceProc {
    u8 pad0[0x3c];
    f32 fromX;  /* 0x3C */
    f32 fromY;  /* 0x40 */
    u8 pad44[4];
    f32 toX;    /* 0x48 */
    f32 toY;    /* 0x4C */
    u8 pad50[0x10];
    int id;     /* 0x60 */
    int mode;   /* 0x64 */
    int time;   /* 0x68 */
    int duration; /* 0x6C */
} FaceProc;
void faceMoveUpdate(FaceProc* proc);


extern u8 lbl_80381790[0x14];
int scriptFaceMove(int id, int x, int y, int ms, int mode);

BOOL scriptIsFaceEnable(int id);


#if TARGET_PC
FE10_PROTO void timeiTextCreate(s16 a, s16 b, int c, ptr32<const void>, int e, int f, int g, void* parent);
FE10_PROTO void procTimeiSpawn(s8 a, s16 b, s16 c, ptr32<const void>, int e, void* parent);
#else
void timeiTextCreate(s16 a, s16 b, int c, char* d, int e, int f, int g, void* parent);
void procTimeiSpawn(s8 a, s16 b, s16 c, char* d, int e, void* parent);
#endif
void timeiHoldOff(s8 a, int b);
void timeiHoldOffAll(int a);

#pragma use_lmw_stmw on

int scriptTimeiShow(int a, int b, int c, char* d, int e, int f, int g);

int scriptTimeiShowHold(int a, int b, int c, char* d, int e);

#pragma use_lmw_stmw off

int scriptTimeiShowHoldOff(int a, int b);

int scriptTimeiShowHoldOffAll(int a);



#if TARGET_PC
FE10_PROTO void tutorialPopupCreate(s16 a, s16 b, ptr32<const void>, int d, int e);
#else
void tutorialPopupCreate(s16 a, s16 b, char* name, int d, int e, void* parent);
#endif

#pragma use_lmw_stmw on

int scriptTutShowKari(int a, int b, char* name, int d, int e);

#pragma use_lmw_stmw off

int scriptFade(int a, int ms);


void fadeOverlayIsRunning(void);
int fadeOverlayGetKind(void);
void colourFlashStart(u8 r, u8 g, u8 b, int a, int c);
void scriptIsFading(void);

u8 scriptGetFadeType(void);

int scriptFlash(int r, int g, int b, int a, int c);



int flashIsRunning(void);
void wipeStartClose(int ms);
void wipeStartOpen(int ms);
void wipeClearState(void);
int wipeIsRunning(void);
extern u8 lbl_803817A4[0x14];
void flashWaitUpdate(void* proc);

int scriptFlashWait(void);

int scriptFlashIsRunningThunk(void);

int scriptWipeOut(int ms);

int scriptWipeIn(int ms);

int scriptWipeEnd(void);

void wipeWaitUpdate(void* proc);



extern u8 lbl_803817B8[0x14];
int scriptWipeWait(void);

int scriptWipeIsRunningThunk(void);


void nodeTableDestroyByName(char* s);
int scriptProcKill(char* s);

int scriptProcExists(char* s);

u32 scriptPadMaskFromString(const char* s);



#define VSLOT(n) virtual void v##n();
#if TARGET_PC
class PadObj {
public:
    uint32_t fe10_vt; /* MWCC vptr (fe10/vcall.h, tools/port/vconv.py) */
    void v00() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x08); } void v01() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x0C); } void v02() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x10); } void v03() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x14); } void v04() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x18); } void v05() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x1C); } void v06() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x20); } void v07() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x24); }
    void v08() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x28); } void v09() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); } void v10() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); } void v11() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); } void v12() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38); } void v13() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); } void v14() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); } void v15() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x44); }
    void v16() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x48); } void v17() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x4C); } void v18() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x50); } void v19() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x54); } void v20() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x58); } void v21() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x5C); } void v22() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x60); } void v23() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x64); }
    void v24() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x68); } void v25() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x6C); } void v26() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x70); } void v27() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x74); } void v28() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x78); } void v29() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x7C); } void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x80); } void v31() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x84); }
    void v32() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x88); }
    void setMask(u32 mask) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x8C, mask); }              
    void resetMask(u32 mask) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x90, mask); }            
};
#else
class PadObj {
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07)
    VSLOT(08) VSLOT(09) VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15)
    VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19) VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23)
    VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29) VSLOT(30) VSLOT(31)
    VSLOT(32)
    virtual void setMask(u32 mask);    /* 0x8C */
    virtual void resetMask(u32 mask);  /* 0x90 */
};
#endif

extern PadObj* lbl_804CB5B8;
int scriptPadSetMask(const char* s);

int scriptPadResetMask(const char* s);


/* Netuzo* commands: settings for a scripted battle. */
#if TARGET_PC
typedef struct NetuzoState {
    u8 b[0x20];     /* 0x00 */
    s16 h20[0x20];  /* 0x20 */
    s16 h60[0x20];  /* 0x60 */
    u8 a0;          /* 0xA0 */
    u8 a1;          /* 0xA1 */
    u8 a2;          /* 0xA2 */
    u8 a3;          /* 0xA3 */
    u8 a4;          /* 0xA4 */
    s8 a5;          /* 0xA5 */
    u8 a6;          /* 0xA6 */
    u8 padA7[0x21];
    FE10_P32(void) items[2]; /* 0xC8 */
} NetuzoState;
#else
typedef struct NetuzoState {
    u8 b[0x20];     /* 0x00 */
    s16 h20[0x20];  /* 0x20 */
    s16 h60[0x20];  /* 0x60 */
    u8 a0;          /* 0xA0 */
    u8 a1;          /* 0xA1 */
    u8 a2;          /* 0xA2 */
    u8 a3;          /* 0xA3 */
    u8 a4;          /* 0xA4 */
    s8 a5;          /* 0xA5 */
    u8 a6;          /* 0xA6 */
    u8 padA7[0x21];
    void* items[2]; /* 0xC8 */
} NetuzoState;
#endif

extern NetuzoState lbl_803C8DA0;

static inline void NetuzoInit(void)
{
    int i;
    lbl_803C8DA0.a1 = 0;
    lbl_803C8DA0.a2 = 0;
    lbl_803C8DA0.a3 = 0;
    lbl_803C8DA0.a4 = 0;
    lbl_803C8DA0.a0 = 0;
    for (i = 0; i < 0x20; i++) {
        lbl_803C8DA0.b[i] = 0;
        lbl_803C8DA0.h20[i] = 0;
        lbl_803C8DA0.h60[i] = 12345;
    }
    lbl_803C8DA0.a5 = -1;
    lbl_803C8DA0.a6 = 0;
    lbl_803C8DA0.items[0] = NULL;
    lbl_803C8DA0.items[1] = NULL;
}
int scriptNetuzoInit(void);

int scriptNetuzoSet(int i, int b, int h);

int scriptNetuzoSetD(int i, int b, int h, int h2);

int scriptNetuzoSkill(int v);

int scriptNetuzoDisableFlatter(void);


#if TARGET_PC
FE10_PROTO void battleSceneSetBackground(NetuzoState* st, p32arg);
#else
void battleSceneSetBackground(NetuzoState* st, int v);
#endif
void battleSceneSetWeather(NetuzoState* st, s8 v);
int scriptNetuzoBG(int v);

int scriptNetuzoDisableBGM(void);

int scriptNetuzoWeather(int v);

int scriptNetuzoWeapon(int i, void* x);


void battleInitDuelFromTemplates(BattleState* b, void* attacker, void* defender);
void battleSequenceRunCommand(BattleState* b, int a, int c);
void eventListEnd(void* p);
void battleResultsWriteBack(BattleState* b);
void unitDeathPoseOrHide(void* p);
void procBattleSeqSpawn(void* parent);
int scriptNetuzoBattle(int a, int b, int flag);



/* Terrain tiles: AddTT, ClrTT, GetTT, SetFragile, SetPit, SetRock... */
typedef struct MapThing {
    s8 x;
    s8 y;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} MapThing;

extern u8 lbl_803CB770[];
MapThing* mapObjFindOrInsert(void* p, s8 x, s8 y, u8 a, u8 b);
MapThing* mapObjFindAt(void* p, s8 x, s8 y, u8 n);
void mapObjEffectSpawn(MapThing* m, int v);
void mapObjEffectDismiss(MapThing* m, int v);
void mapObjRemoveAt(void* p, s8 x, s8 y, u8 n);
int mapObjCountOfType(void* p, u8 n);
void mapObjTableClear(void* p);
int scriptAddTT(int x, int y, int a, int b, int c, int d);

int scriptClrTT(int x, int y, int n);

u8 scriptGetTT(int x, int y, int n);

int scriptGetTTCount(int n);

int scriptInitializeTT(void);

int scriptSetFragile(int x, int y, int c);



void mapObjFindOrInsertKind7(void* p, s8 x, s8 y, u8 n, void* data);
#if TARGET_PC
FE10_PROTO void mapObjAddStringEntry(void* p, s8 x, s8 y, u8 n, p32arg);
#else
void mapObjAddStringEntry(void* p, s8 x, s8 y, u8 n, int v);
#endif
int scriptSetShooter(int x, int y, int n, void* item);

int scriptSetPit(int x, int y);

int scriptSetRock(int x, int y, int n, int v);

int scriptSetClimb(int x, int y);

int scriptSetLava(int x, int y, int a, int b, int c);

int scriptSetBomber(int x, int y, int n);

void jyokyoMapCaptureWaitUpdate(void* proc);


extern u8 lbl_80381890[0x14];
void conditionsMapCaptureSpawn(void);
void procJyokyoMapSpawn(void* parent);
void jyokyoMapPlayerOn(void);
void jyokyoMapEnemyOn(void);
void jyokyoMapFadeOut(void);
void mapVisualizeClose(void);
int scriptJyokyoMapCapture(void);

int scriptJyokyoMapShow(void);


#define CALL_RET1(name, func) \
int name(void)                \
{                             \
    func();                   \
    return 1;                 \
}

int scriptBGMPlay(int ch, char* name);

int scriptBGMPlayAlways(int ch, char* name);

int scriptBGMPlayVol(int ch, char* name, int vol);

int scriptBGMSetVol(int ch, int vol, int time);

int scriptBGMStop(int ch);

int scriptBGMFadeIn(int ch, char* name, int time);

int scriptBGMFadeOut(int ch, int t);

int scriptBGMMute(int ch, int t);

int scriptBGMCont(int ch, int t);



void soundBgmVolumeRamp(int ch, f32 vol, f32 time);
int scriptBGMQuietOn(int t);

int scriptBGMQuietOff(int t);

int scriptBGMSilentOn(int t);

int scriptBGMSilentOff(int t);

int scriptBGMResume(int t);


}

/* ---- from build/tmp/r19hpbs/frag_5514.cpp ---- */
extern "C" {
int scriptGMapPointOn(int a, int b, int c, int d, u32 color)
{
    void* q;
    if (!IsValidPtr(lbl_803E5028)) {
        return 0;
    }
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    q = worldMapFindByName(lbl_803E5028);
    if (q == NULL) {
        return 0;
    }
#if TARGET_PC
    if (d & 0x1000) {   /* campaigns (port/editor/build.cpp): b and c are pixels of the map. worldMapPointEffectCreate squeezes for 16:9. */
        b = (int)(*(f32*)((u8*)q + 0x10) + b * *(f32*)((u8*)q + 0x18));
        c = (int)(*(f32*)((u8*)q + 0x14) + c * *(f32*)((u8*)q + 0x1c));
        d &= 0xfff;
    }
#endif
    {
        f32 v = 0.01f * d;
        Color2 col(color);
        callColor(q, a, b, c, col.c, v);
    }
    return 1;
}
}
