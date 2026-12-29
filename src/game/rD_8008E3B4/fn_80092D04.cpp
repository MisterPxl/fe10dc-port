#include "game/names.h"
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
const char* chapterVictoryConditionGet(ModeArrays* m, int idx)   /* host: the string pointer (chapter record words are big-endian) */
#else
u32 chapterVictoryConditionGet(ModeArrays* m, int idx)
#endif
{
    u32* arr;
    switch (gameDataSettingsPtr(&lbl_803CAB38)->b11) {
    case 3:
    case 0:
        arr = m->a;
        break;
    case 1:
        arr = m->b;
        break;
    case 2:
        arr = m->c;
        break;
    }
#if TARGET_PC
    return (const char*)fe10_p32(fe10_ld32(&arr[idx]));
#else
    return arr[idx];
#endif
}

u32 chapterDefeatConditionGet(ModeArrays* m, int idx)
{
    u32* arr;
    switch (gameDataSettingsPtr(&lbl_803CAB38)->b11) {
    case 3:
    case 0:
        arr = m->a;
        break;
    case 1:
        arr = m->b;
        break;
    case 2:
        arr = m->c;
        break;
    }
#if TARGET_PC   /* chapter record words are big-endian */
    return fe10_ld32(&(arr + idx)[3]);
#else
    return (arr + idx)[3];
#endif
}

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

int scriptGlobal(char* name)
{
    int i;
    if (flagFind(&lbl_803CAB38, name) < 0) {
        for (i = 0; i < 0x80; i++) {
            if (!flagSlotUsed(&lbl_803CAB38, i)) {
                lbl_803CAB38.names[i] = name;
                lbl_803CAB38.hashes[i] = stringHash(name);
                flagClearBit(&lbl_803CAB38, i);
                break;
            }
        }
    }
    return 1;
}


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

int scriptSet(const char* name)
{
    flagSetBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, name));
    return 0;
}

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

int scriptClr(const char* name)
{
    flagClrBit(&lbl_803CAB38, flagFind(&lbl_803CAB38, name));
    return 0;
}


/* String pool: "E_Talk", "BGM_DEAD1", "BGM_DEAD2", ... (see NOTES.md) */
extern char lbl_80363B74[];
extern u32 lbl_804CB878[2];
extern u32 lbl_804CB700;
extern u8* lbl_804CB810;
extern u8 lbl_80381678[0x14];
extern u8 lbl_8038168C[0x14];
extern u8 lbl_803816A0[0x14];
extern u8 lbl_803E5064[0x24];

#if TARGET_PC
FE10_PROTO p32ret nodeTableFindByName(const char* name);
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

int scriptTalkEventDirect(void* ctx)
{
    if (nodeTableFindByName(lbl_80363B74) != 0) { /* "E_Talk" */
        talkHookNop(ctx);
        return 1;
    }
    talkOpenByName(ctx, eventParentGet());
    return 1;
}

int scriptTalkEvent(void* ctx)
{
    if (nodeTableFindByName(lbl_80363B74) != 0) {
        talkWindowResetForMessage(ctx);
        return 1;
    }
    talkOpenById(ctx, eventParentGet());
    return 1;
}

int scriptTalkResume(void* ctx)
{
    talkResume(ctx);
    return 1;
}

int scriptTalkLeave(void* ctx)
{
    talkOpenById(ctx, procCreate(lbl_80381678, eventParentGet()));
    return 1;
}

BOOL scriptTalkExist(void)
{
    if (nodeTableFindByName(lbl_80363B74) == 0) {
        return 0;
    }
    return !(lbl_804CB878[0] & 0x10);
}

int scriptMessSetIntArg(void* ctx, const char* str)
{
    messageArgSetInt(ctx, str);
    return 1;
}

int scriptMessSetStringArg(void* ctx, void* p)
{
    messageArgSetString(ctx, p);
    return 1;
}

int scriptMessSetPersonNameArg(void* ctx, void* p)
{
    messageArgSetString(ctx, personDisplayName(personRecordById(p)));
    return 1;
}

int scriptInstantFocus(int x, int y)
{
    mapCursorSetTilePos(&lbl_803CAB38, x, y);
    cameraSnapFocusAndEye();
    return 1;
}

int scriptFocus(int x, int y)
{
    if (lbl_804CB700 & 0x8001) {
        mapCursorSetTilePos(&lbl_803CAB38, x, y);
        cameraSnapFocusAndEye();
        return 1;
    }
    mapCursorSetTilePos(&lbl_803CAB38, x, y);
    return 1;
}

void focusWaitUpdate(void* proc)
{
    if (cameraIsStillMoving(0) == 0) {
        nodeUnblock(proc);
    } else if (lbl_804CB700 & 0x8001) {
        cameraSnapFocusAndEye();
        nodeUnblock(proc);
    }
}

/* An inline setter keeps the constant 1 out of a callee-saved register. */
static inline void setFlag1C(u8* p)
{
    p[0x1c] = 1;
}

int scriptFocusWait(void)
{
    if (lbl_804CB700 & 0x8001) {
        cameraSnapFocusAndEye();
        return 0;
    }
    if (cameraIsStillMoving(0) == 0) {
        return 0;
    }
    spriteCreateActive(lbl_8038168C, eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    setFlag1C(lbl_803E5064);
    return 1;
}

void focusHardWaitUpdate(void* proc)
{
    if (cameraIsStillMoving(1) == 0) {
        nodeUnblock(proc);
    } else if (lbl_804CB700 & 0x8001) {
        cameraSnapFocusAndEye();
        nodeUnblock(proc);
    }
}

int scriptFocusHardWait(void)
{
    if (lbl_804CB700 & 0x8001) {
        cameraSnapFocusAndEye();
        return 0;
    }
    if (cameraIsStillMoving(1) == 0) {
        return 0;
    }
    spriteCreateActive(lbl_803816A0, eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    setFlag1C(lbl_803E5064);
    return 1;
}

int scriptUnitFocus(int id)
{
    u8* unit = GetUnit(id);
    if (unit == NULL) {
        return 0;
    }
    return scriptFocus(*(s8*)(unit + 0x102), *(s8*)(unit + 0x103));
}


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

#if TARGET_PC   /* Wii-layout block: slot 0 is a 32-bit unit pointer */
extern u32 lbl_803CA870[];
#define CA870_0 ((u8*)fe10_p32(lbl_803CA870[0]))
#else
extern u8* lbl_803CA870[];
#define CA870_0 lbl_803CA870[0]
#endif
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

int scriptDefaultEscapeTalk(void)
{
    void* ctx;
    if (CA870_0 == NULL) {
        return 0;
    }
#if TARGET_PC
    ctx = personEscapeMessageKey(((void*)fe10_p32(*(u32*)(CA870_0 + 0xec))));
#else
    ctx = personEscapeMessageKey(*(void**)(CA870_0 + 0xec));
#endif
    if (residentSymbolFind(ctx) != 0) {
        if (nodeTableFindByName(lbl_80363B74) != 0) {
            talkWindowResetForMessage(ctx);
        } else {
            talkOpenById(ctx, eventParentGet());
        }
    }
    return 0;
}

int scriptDefaultDieTalk(void)
{
    u8* unit = battleDownedCombatant(&lbl_803C8E80);
    void* ctx;
    SndObj* snd;
    u8 army;
    if (unit == NULL) {
        return 0;
    }
#if TARGET_PC
    ctx = personDeathMessageKey(((void*)fe10_p32(*(u32*)(unit + 0xec))));
#else
    ctx = personDeathMessageKey(*(void**)(unit + 0xec));
#endif
    if (residentSymbolFind(ctx) == 0) {
        return 0;
    }
    if (nodeTableFindByName(lbl_80363B74) != 0) {
        talkWindowResetForMessage(ctx);
    } else {
        talkOpenById(ctx, eventParentGet());
    }
#if TARGET_PC
    army = (((u8*)fe10_p32(*(u32*)(unit + 0xf4))))[8];
#else
    army = (*(u8**)(unit + 0xf4))[8];
#endif
    if (army == 0 || army == 6) {
        soundBgmPauseAll(0.0f);
        snd = soundBgmSlotGet(1);
        if (snd != NULL && snd->v10() != 0) {
            snd->v24(0xfa);
            snd->v0C();
        }
        if (skillTableHasName(unit + 0x12c, lbl_804CA4D8) != 0) {
            soundBgmStartInSlot(1, lbl_80363B74 + 0x7, 0.0f); /* "BGM_DEAD1" */
        } else {
            soundBgmStartInSlot(1, lbl_80363B74 + 0x11, 0.0f); /* "BGM_DEAD2" */
        }
        bgmMuteFlagSet();
    }
    return 1;
}

int scriptUnitEscape(int id)
{
    u8* unit = GetUnit(id);
#if TARGET_PC
    if (unit == NULL || ((void*)fe10_p32(*(u32*)(unit + 0xec))) == NULL)
#else
    if (unit == NULL || *(void**)(unit + 0xec) == NULL)
#endif
    {
        return 0;
    }
    unitLeaveField(unit);
    mapUnitsAndFogRefresh(lbl_803EC898);
    unitMoveProcEnsure();
    return 1;
}

#pragma use_lmw_stmw on
int scriptAllUnitEscape(void)
{
    u8 mask[12];
    u8 mask2[12];
    int i;
    u8* unit;
    u8* r;
    int j;
    armyRelationTableBuild(mask, 3);
    for (i = 1; i <= 0xfe; i++) {
        unit = GetUnit(i);
#if TARGET_PC
        if (((void*)fe10_p32(*(u32*)(unit + 0xec))) != NULL && mask[(((u8*)fe10_p32(*(u32*)(unit + 0xf4))))[8]])
#else
        if (*(void**)(unit + 0xec) != NULL && mask[(*(u8**)(unit + 0xf4))[8]])
#endif
        {
#if TARGET_PC
            r = ((u8*)fe10_p32(*(u32*)(unit + 0xf8)));
#else
            r = *(u8**)(unit + 0xf8);
#endif
            if (r != NULL && (*(u32*)(unit + 0x10c) & 2)) {
                unitDropCarriedPartner(unit, *(s8*)(unit + 0x102), *(s8*)(unit + 0x103), 1);
                if (r != NULL) {
#if TARGET_PC
                    *(fe10_wii_u64*)(r + 0x108) &= ~(u64)1;
#else
                    *(u64*)(r + 0x108) &= ~(u64)1;
#endif
                }
            }
        }
    }
#if TARGET_PC
    unit = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + 4)));
#else
    unit = *(u8**)(lbl_804CB814 + 4);
#endif
    while (unit != NULL) {
#if TARGET_PC
        r = ((u8*)fe10_p32(*(u32*)(unit + 0xe4)));
#else
        r = *(u8**)(unit + 0xe4);
#endif
        unitLeaveField(unit);
        unit = r;
    }
    armyRelationTableBuild(mask2, 3);
    for (j = 1; j <= 0xfe; j++) {
        unit = GetUnit(j);
#if TARGET_PC
        if (((void*)fe10_p32(*(u32*)(unit + 0xec))) != NULL && mask2[(((u8*)fe10_p32(*(u32*)(unit + 0xf4))))[8]])
#else
        if (*(void**)(unit + 0xec) != NULL && mask2[(*(u8**)(unit + 0xf4))[8]])
#endif
        {
            unitLeaveField(unit);
        }
    }
    unitsLoadPostNop();
    mapUnitsAndFogRefresh(lbl_803EC898);
    fogBufferRebuild();
    return 1;
}
#pragma use_lmw_stmw off

int scriptUnitResetStatus(int id)
{
    u8* unit = GetUnit(id);
#if TARGET_PC
    if (unit == NULL || ((void*)fe10_p32(*(u32*)(unit + 0xec))) == NULL)
#else
    if (unit == NULL || *(void**)(unit + 0xec) == NULL)
#endif
    {
        return 0;
    }
#if TARGET_PC
    *(fe10_wii_u64*)(unit + 0x108) &= ~0x6D19773AC1ULL;
#else
    *(u64*)(unit + 0x108) &= ~0x6D19773AC1ULL;
#endif
    unitStatusTimersClearAll(unit + 0x110);
    unitSetHp(unit, unitEffectiveMaxHp(unit));
    unitTransformUpdate(unit, 0);
    unitInitTransformGauge(unit);
    return 1;
}


#pragma use_lmw_stmw on
int scriptUnitResetStatusWholeForce(int army)
{
#if TARGET_PC
    u8* u = ((u8*)fe10_p32(*(u32*)(lbl_804CB814 + army * 0xc)));
#else
    u8* u = *(u8**)(lbl_804CB814 + army * 0xc);
#endif
    while (u != NULL) {
        u8 id = u[0xfc];
#if TARGET_PC
        u = ((u8*)fe10_p32(*(u32*)(u + 0xe8)));
#else
        u = *(u8**)(u + 0xe8);
#endif
        scriptUnitResetStatus(id);
    }
    return 1;
}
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

void scriptFadeStateSave(ProcFlags* p)
{
    p->flags = 0;
    p->flags |= scriptFadeIsBlackHolding();
    p->flags |= fadeStateIsBlackHolding() ? 2 : 0;
    p->flags |= scriptFadeIsWhiteHolding() ? 4 : 0;
    p->flags |= fadeStateIsWhiteHolding() ? 8 : 0;
    if (scriptFadeIsBlackHolding() != 0 || fadeStateIsBlackHolding() != 0) {
        forceFadeStart(2, 0x10a);
        fadeOverlayStartMapped(2, 0x10a);
    } else if (scriptFadeIsWhiteHolding() != 0 || fadeStateIsWhiteHolding() != 0) {
        forceFadeStart(5, 0x10a);
        fadeOverlayStartMapped(5, 0x10a);
    }
    if (lbl_804CB700 & 1) {
        soundEnvVolumeRamp(1, 1.0f, 266.0f);
        soundSfxVolumeRamp(1, 1.0f, 266.0f);
    }
}

void scriptFadeStateRestore(ProcFlags* p)
{
    if (p->flags & 1) {
        fadeOverlayStartMapped(3, 0x10a);
    }
    if (p->flags & 2) {
        forceFadeStart(3, 0x10a);
    }
    if (p->flags & 4) {
        fadeOverlayStartMapped(6, 0x10a);
    }
    if (p->flags & 8) {
        forceFadeStart(6, 0x10a);
    }
    if (lbl_804CB700 & 1) {
        soundEnvVolumeRamp(1, 0.0f, 266.0f);
        soundSfxVolumeRamp(1, 0.0f, 266.0f);
    }
}

typedef struct UnitItem {
    u8 data[0x28];
} UnitItem;

void itemSlotClearReturnSelf(UnitItem* item);
void itemSlotCopyFull(UnitItem* item, UnitItem* src);
void itemSlotDtor(UnitItem* item, int flag);
void itemSlotInit(UnitItem* item, void* data);
void unitItemAddWithFlags(void* a, UnitItem* item, void* proc);

void getItemShowingGiveItem(ProcFlags* p)
{
    UnitItem a;
    UnitItem b;
    itemSlotClearReturnSelf(&a);
    itemSlotInit(&a, p->p58);
    itemSlotCopyFull(&b, &a);
    unitItemAddWithFlags(p->p54, &b, p);
    itemSlotDtor(&b, -1);
    itemSlotDtor(&a, -1);
}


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

int scriptGi(int id, void* x)
{
    u8* unit = GetUnit(id);
    void* d;
    UnitProc* proc;
#if TARGET_PC
    if (unit == NULL || ((void*)fe10_p32(*(u32*)(unit + 0xec))) == NULL)
#else
    if (unit == NULL || *(void**)(unit + 0xec) == NULL)
#endif
    {
        return 0;
    }
    d = itemRecordByName(x);
    if (d == NULL) {
        return 0;
    }
    proc = (UnitProc*)spriteCreateActive(lbl_803816B4, eventParentGet());
    proc->unit = unit;
    proc->data = d;
    return 1;
}

int scriptGs(int id, void* x)
{
    u8* unit = GetUnit(id);
    void* d;
    UnitProc* proc;
#if TARGET_PC
    if (unit == NULL || ((void*)fe10_p32(*(u32*)(unit + 0xec))) == NULL)
#else
    if (unit == NULL || *(void**)(unit + 0xec) == NULL)
#endif
    {
        return 0;
    }
    d = skillRecordByName(x);
    if (d == NULL) {
        return 0;
    }
    proc = (UnitProc*)spriteCreateActive(lbl_803816F0, eventParentGet());
    proc->unit = unit;
    proc->data = d;
    return 1;
}

int gameDataMoneyGet(FlagTable* t);
void gameDataMoneySet(FlagTable* t, int v);
void getGoldNotice(int v, void* proc, void* unit);

void scriptGoldGain(UnitProc* proc)
{
    gameDataMoneySet(&lbl_803CAB38, proc->v60 + gameDataMoneyGet(&lbl_803CAB38));
    getGoldNotice(proc->v60, proc, proc->unit);
}

int scriptMindGetMoney(int v)
{
    UnitProc* proc = (UnitProc*)spriteCreateActive(lbl_8038172C, eventParentGet());
    proc->v60 = v;
    proc->unit = CA870_0;
    return 1;
}

void dictionaryFlagTest(const char* name);
void dictionaryFlagSet(const char* name);
void dictionaryFlagClear(const char* name);
void saveSystemFlagSet(int v);

void scriptDDFlagCheck(const char* name)
{
    dictionaryFlagTest(name);
}

int scriptDDFlagOn(const char* name)
{
    dictionaryFlagSet(name);
    return 1;
}

int scriptDDFlagOff(const char* name)
{
    dictionaryFlagClear(name);
    return 1;
}

int scriptDDExtraFlagAmlitaOn(void)
{
    saveSystemFlagSet(0x7f);
    return 1;
}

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

int scriptRectBuild(void* p)
{
    if (!IsValidPtr(p)) {
        return 0;
    }
    if (rectNodeFindByName(p) != NULL) {
        return 0;
    }
    menuObjectSpawn(p, eventParentGet());
    return 1;
}

int scriptRectLeave(void* p)
{
    if (!IsValidPtr(p)) {
        return 0;
    }
    if (rectNodeFindByName(p) != NULL) {
        return 0;
    }
    menuObjectSpawn(p, NULL);
    return 1;
}

int scriptRectKill(void* p)
{
    if (!IsValidPtr(p)) {
        return 0;
    }
    rectNodeUnlinkNamed(p);
    return 1;
}

int scriptRectKillAll(void)
{
    rectNodeUnlinkNamed(NULL);
    return 1;
}

int scriptRectGet(void* p, int v)
{
    void* q;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = rectNodeFindByName(p);
    if (q == NULL) {
        return 0;
    }
    return rectFloatGet(q, v);
}


void rectFloatSet(void* q, u8 kind, f32 v);
void rectFloatEaseStart(void* q, int kind, int b, f32 x, f32 y, f32 z);
void rectAnchorFromAlign(void* q, int v);

int scriptRectSet(void* p, int kind, int val)
{
    void* q;
    f32 f;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = rectNodeFindByName(p);
    if (q == NULL) {
        return 0;
    }
    f = val;
    switch (kind) {
    case 5:
    case 6:
    case 7:
        f *= 0.01f;
        break;
    }
    rectFloatSet(q, kind, f);
    return 1;
}

int scriptRectSetCurve(void* p, int kind, int b, int x, int y, int z)
{
    void* q;
    f32 fx;
    f32 fy;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = rectNodeFindByName(p);
    if (q == NULL) {
        return 0;
    }
    fx = x;
    fy = y;
    switch (kind) {
    case 5:
    case 6:
    case 7:
        fy *= 0.01f;
        if (x != 123456789) {
            fx *= 0.01f;
        }
        break;
    }
    rectFloatEaseStart(q, kind, b, fx, fy, z);
    return 1;
}

int scriptRectAdjustBoundary(void* p, int v)
{
    void* q;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = rectNodeFindByName(p);
    if (q == NULL) {
        return 0;
    }
    rectAnchorFromAlign(q, v);
    return 1;
}


typedef struct Sprite {
    u8 pad0[0x40];
    f32 x;    /* 0x40 */
    f32 y;    /* 0x44 */
    u8 pad48[0xc];
    f32 v54;  /* 0x54 */
    f32 v58;  /* 0x58 */
} Sprite;

int scriptRectSetPos(void* p, int x, int y)
{
    Sprite* q;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = (Sprite*)rectNodeFindByName(p);
    if (q == NULL) {
        return 0;
    }
    q->x = x;
    q->y = y;
    return 1;
}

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

void rectTweenUpdate(MoveProc* proc)
{
    Sprite* q = (Sprite*)rectNodeFindByName(proc->obj);
    f32 x;
    f32 y;
    f32 v54;
    f32 v58;
    if (q == NULL) {
        nodeUnblock(proc);
        return;
    }
    proc->time++;
    if (lbl_804CB700 & 0x8001) {
        proc->time = proc->duration;
    }
    x = easeValue(0, proc->fromX, proc->toX, proc->time, proc->duration);
    y = easeValue(0, proc->fromY, proc->toY, proc->time, proc->duration);
    v54 = easeValue(0, proc->from54, proc->to54, proc->time, proc->duration);
    v58 = easeValue(0, proc->from58, proc->to58, proc->time, proc->duration);
    q->x = x;
    q->y = y;
    q->v54 = v54;
    q->v58 = v58;
    if (proc->time >= proc->duration) {
        nodeUnblock(proc);
    }
}


extern u8 lbl_80381768[0x14];

int rectTweenStart(void* p, int x, int y, int dur, int v68, f32 scale)
{
    Sprite* q;
    MoveProc* proc;
    f32 fromX;
    f32 fromY;
    f32 from54;
    f32 from58;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = (Sprite*)rectNodeFindByName(p);
    if (q == NULL) {
        return 0;
    }
    fromX = q->x;
    fromY = q->y;
    from54 = q->v54;
    from58 = q->v58;
    if (dur <= 0) {
        dur = 1;
    }
    proc = (MoveProc*)procCreate(lbl_80381768, eventParentGet());
    proc->fromX = fromX;
    proc->toX = x;
    proc->fromY = fromY;
    proc->toY = y;
    proc->from54 = from54;
    proc->to54 = scale;
    proc->from58 = from58;
    proc->to58 = scale;
    proc->time = 0;
    proc->duration = dur;
    proc->obj = p;
    proc->v68 = v68;
    return 1;
}

int scriptRectMove(void* p, int x, int y, int pct, int dur, int v68)
{
    f32 scale = pct / 100.0f;
    return rectTweenStart(p, 304.0f - x * scale, 240.0f - y * scale, dur, v68, scale);
}

int scriptRectMoveOffset(void* p, int x, int y, int dur, int v68)
{
    return rectTweenStart(p, x, y, dur, v68, 1.0f);
}

void rectFadeProcSpawnIn(void* q, u8 v);

int scriptRectFadeIn(void* p, int v)
{
    void* q;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = rectNodeFindByName(p);
    if (q == NULL) {
        return 0;
    }
    rectFadeProcSpawnIn(q, v);
    return 1;
}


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

SPRITE_CALL_U8(scriptRectFadeOut, rectFadeProcSpawnOut)
SPRITE_CALL_U8(scriptRectFadeOutDelete, rectFadeOut)

void scriptRectSetDepthFromEntry(void* q, f32 v);
f32 scriptRectGetDepthFromEntry(void* q);

int scriptRectSetDepth(void* p, int v)
{
    void* q;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = rectNodeFindByName(p);
    if (q == NULL) {
        return 0;
    }
    scriptRectSetDepthFromEntry(q, v);
    return 1;
}

int scriptRectGetDepth(void* p)
{
    void* q;
    if (!IsValidPtr(p)) {
        return -1;
    }
    q = rectNodeFindByName(p);
    if (q == NULL) {
        return -1;
    }
    return scriptRectGetDepthFromEntry(q);
}

extern char lbl_803E5028[0x18];
char* strcpy(char* dst, const char* src);
void procGMapDispSpawn(void* p, void* parent);
void* worldMapFindByName(void* p);
void worldMapDestroy(void* q);

int scriptGMapSetCurrentGID(char* s)
{
    if (!IsValidPtr(s)) {
        return 0;
    }
    strcpy(lbl_803E5028, s);
    return 1;
}

int scriptGMapBuild(void* p)
{
    if (!IsValidPtr(p)) {
        return 0;
    }
    procGMapDispSpawn(p, eventParentGet());
    return 0;
}

int scriptGMapKill(void* p)
{
    void* q;
    if (!IsValidPtr(p)) {
        return 0;
    }
    q = worldMapFindByName(p);
    if (q == NULL) {
        return 0;
    }
    worldMapDestroy(q);
    return 0;
}

int scriptGMapPos(int x, int y)
{
    u8* q;
    if (!IsValidPtr(lbl_803E5028)) {
        return 0;
    }
    q = (u8*)worldMapFindByName(lbl_803E5028);
    if (q == NULL) {
        return 0;
    }
    *(f32*)(q + 0x10) = x;
    *(f32*)(q + 0x14) = y;
    return 1;
}


void worldMapCameraMoveTo(void* q, f32 x, f32 y, f32 sx, f32 sy, int dur, int mode);

int scriptMapMoveStep(int x, int y, int dur, int mode, f32 sx, f32 sy)
{
    void* q;
    int m;
    if (lbl_804CB700 & 0x8001) {
        dur = 0;
    }
    if (!IsValidPtr(lbl_803E5028)) {
        return 0;
    }
    q = worldMapFindByName(lbl_803E5028);
    switch (mode) {
    case 0:
        m = 0;
        break;
    case 1:
        m = 1;
        break;
    case 2:
        m = 4;
        break;
    default:
        m = 0;
        break;
    }
    worldMapCameraMoveTo(q, x, y, sx, sy, dur, m);
    return 1;
}

#if TARGET_PC
extern int widescreenFlagGet(void);   /* 16:9? */
#endif
int scriptGMapMove(int x, int y, int sx, int sy, int dur, int mode)
{
    f32 fsx;
    f32 fsy;
    if (lbl_804CB700 & 0x8001) {
        dur = 0;
    }
    fsx = sx / 10000.0f;
    fsy = sy / 10000.0f;
#if TARGET_PC
    if (mode & 0x100) {   /* campaigns (port/editor/build.cpp): on a 16:9 screen the picture is squeezed towards its middle, and the
                             disc's scripts do not mind that the camera then looks beside its place. No script of the disc has 0x100. */
        u8* q = IsValidPtr(lbl_803E5028) ? (u8*)worldMapFindByName(lbl_803E5028) : NULL;
        f32 middle = q != NULL ? 0.5f * *(f32*)(q + 0x20) : x;
        f32 at = widescreenFlagGet() ? 0.7638191f * (x - middle) + middle : x;
        return scriptMapMoveStep(304.0f - at * fsx, 224.0f - y * fsy, dur, mode & 0xff, fsx, fsy);
    }
#endif
    return scriptMapMoveStep(304.0f - x * fsx, 224.0f - y * fsy, dur, mode, fsx, fsy);
}

int scriptGMapMoveOffset(int x, int y, int sx, int sy, int dur, int mode)
{
    if (lbl_804CB700 & 0x8001) {
        dur = 0;
    }
    return scriptMapMoveStep(x, y, dur, mode, sx / 10000.0f, sy / 10000.0f);
}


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

WIN_CALL_INT(scriptGMapFin, gmapFadeInStart)
WIN_CALL_INT(scriptGMapFout, gmapFadeOutStart)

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



/* argument that is a name (string): 32-bit value in the script, pointer in the callee */
#if TARGET_PC
#define WIN_NAME p32arg
#define WIN_PROTO FE10_PROTO
#else
#define WIN_NAME int
#define WIN_PROTO
#endif

/* GMap commands on the map named by lbl_803E5028 (GMapSetCurrentGID), skipped while fast-forwarding. */
#define WIN_F_CALL1(name, func, T)            \
WIN_PROTO void func(void* q, T v);           \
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

#define WIN_CALL1(name, func, T)              \
WIN_PROTO void func(void* q, T v);           \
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

WIN_F_CALL1(scriptGMapPointOff, gmapPointDisable, int)
WIN_F_CALL0(scriptGMapPointOffAll, worldMapPointsOffAll)
WIN_TEST1(scriptIsGMapPointEnable, gmapPointIsEnabled)

#if TARGET_PC
FE10_PROTO void worldMapRegionOn(void* q, int a, p32arg b);
#else
void worldMapRegionOn(void* q, int a, int b);
#endif

int scriptGMapRegionOn(int a, int b)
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
    worldMapRegionOn(q, a, b);
    return 1;
}

WIN_F_CALL1(scriptGMapRegionOff, worldMapRegionOff, int)
WIN_F_CALL0(scriptGMapRegionOffAll, worldMapRegionsOffAll)
WIN_TEST1(scriptIsGMapRegionEnable, gmapRegionIsEnabled)

void worldMapFlagMarkOn(void* q, int a, int b, int c, int d, BOOL e);

#pragma use_lmw_stmw on
int scriptGMapFlagMarkOn(int a, int b, int c, int d, int e)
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
    worldMapFlagMarkOn(q, a, b, c, d, e != 0);
    return 1;
}
#pragma use_lmw_stmw off

WIN_F_CALL1(scriptGMapFlagMarkOff, gmapFlagMarkDisable, int)
WIN_F_CALL0(scriptGMapFlagMarkOffAll, worldMapFlagMarksOffAll)
WIN_TEST1(scriptIsGMapFlagMarkEnable, gmapFlagMarkIsEnabled)
WIN_CALL1(scriptGMapCurveEntry, worldMapLoadCurve, WIN_NAME)
WIN_F_CALL1(scriptGMapCurveDraw, worldMapCurveStartDraw, WIN_NAME)
WIN_F_CALL1(scriptGMapCurveDrawInstant, worldMapCurveShowInstant, WIN_NAME)
WIN_F_CALL1(scriptGMapCurveReset, worldMapCurveReset, WIN_NAME)


#define WIN_F_CALL_BOOL(name, func)           \
WIN_PROTO void func(void* q, WIN_NAME a, BOOL b); \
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

WIN_F_CALL_BOOL(scriptGMapCurveDispOnOff, worldMapCurveSetVisible)
WIN_F_CALL_BOOL(scriptGMapCurveDarkOnOff, worldMapCurveSetDark)

typedef struct WinEntry {
    s16 v0;
    u16 pad2;
    u16 flags4;
    u8 pad6[0xa];
} WinEntry;

void gmapCurveDrawWaitUpdate(UnitProc* proc)
{
    WinEntry* e = (WinEntry*)((u8*)proc->unit + 0x194);
    int i;
    for (i = 0; i < 8; i++) {
        if ((e[i].flags4 & 1) && e[i].v0 != 0) {
            return;
        }
    }
    nodeUnblock(proc);
}

extern u8 lbl_8038177C[0x14];

int scriptGMapCurveDrawWait(void)
{
    void* q;
    UnitProc* proc;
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
    proc = (UnitProc*)spriteCreateActive(lbl_8038177C, eventParentGet());
    if (proc == NULL) {
        return 0;
    }
    setFlag1C(scriptVmGetCurrent());
    setFlag1C(lbl_803E5064);
    proc->unit = q;
    return 1;
}


WIN_F_CALL1(scriptGMapHazeOn, gmapHazeFadeOn, int)
WIN_F_CALL1(scriptGMapHazeOff, gmapHazeFadeOff, int)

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

int scriptGMapBGMPlay(void)
{
    char* name = soundMapBgmWorldMapFind(chapterDataFind(lbl_803CAB38.b10));
    if (!IsValidPtr(name)) {
        return 0;
    }
    return BgmPlay(name);
}

int scriptGMapBGMStop(void)
{
    SndObj* snd = soundBgmSlotGet(0);
    if (snd != NULL && snd->v10() != 0) {
        snd->v24(0x5dc);
    }
    bgmMuteFlagSet();
    return 1;
}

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

MESS_CALL(scriptDialogDirect, scriptDialogOpen)
MESS_CALL(scriptDialog, scriptDialogOpen)
MESS_CALL(scriptDialogTutorial, scriptDialogOpenTutorial)

int scriptTd(char* s)
{
    if (!IsValidPtr(s)) {
        return 0;
    }
    if (strchr(messageTextResolve(s), '\n') == NULL) {
        scriptDialogOpen(procTutEventFind(), s, 0, 0);
    } else {
        scriptDialogOpenTd(procTutEventFind(), s, 0, 0);
    }
    setFlag1C(scriptVmGetCurrent());
    setFlag1C(lbl_803E5064);
    lbl_804CB700 = (lbl_804CB700 & ~0x80) | 0x400000;
    return 0;
}


int scriptTde(void)
{
    lbl_804CB700 &= ~0x400000;
    return 1;
}

void scriptDialog2ItemsSetup(char* a, char* b);
void dialogChoiceBox3Open(char* a, char* b, char* c);
void scriptDialog3ItemsSetup(char* a, char* b, char* c, int d, int e, int f);

int scriptDialog2Items(char* a, char* b)
{
    if (!IsValidPtr(a)) {
        return 0;
    }
    if (!IsValidPtr(b)) {
        return 0;
    }
    scriptDialog2ItemsSetup(a, b);
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptDialog3Items(char* a, char* b, char* c)
{
    if (!IsValidPtr(a)) {
        return 0;
    }
    if (!IsValidPtr(b)) {
        return 0;
    }
    if (!IsValidPtr(c)) {
        return 0;
    }
    dialogChoiceBox3Open(a, b, c);
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

int scriptDialog3ItemsWithSt(char* a, char* b, char* c, int d, int e, int f)
{
    if (!IsValidPtr(a)) {
        return 0;
    }
    if (!IsValidPtr(b)) {
        return 0;
    }
    if (!IsValidPtr(c)) {
        return 0;
    }
    if (d < 0 || d > 3) {
        return 0;
    }
    if (e < 0 || e > 3) {
        return 0;
    }
    if (f < 0 || f > 3) {
        return 0;
    }
    scriptDialog3ItemsSetup(a, b, c, d, e, f);
    setFlag1C(scriptVmGetCurrent());
    return 1;
}


void dialogChoiceBox4Open(char* a, char* b, char* c, char* d);
void scriptDialogResult(void);
void facePreloadForId(char* s, int v);

int scriptDialog4Items(char* a, char* b, char* c, char* d)
{
    if (!IsValidPtr(a)) {
        return 0;
    }
    if (!IsValidPtr(b)) {
        return 0;
    }
    if (!IsValidPtr(c)) {
        return 0;
    }
    if (!IsValidPtr(d)) {
        return 0;
    }
    dialogChoiceBox4Open(a, b, c, d);
    setFlag1C(scriptVmGetCurrent());
    return 1;
}

void scriptDialogResultThunk(void)
{
    scriptDialogResult();
}

int scriptFacePreLoad(char* s)
{
    if (lbl_804CB700 & 0x8001) {
        return 0;
    }
    if (!IsValidPtr(s)) {
        return 0;
    }
    facePreloadForId(s, 0);
    return 1;
}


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

int scriptFaceCreate(int id, char* name, int x, int y, int ms, int flags)
{
    f32 fx;
    void* q;
    faceSlotAt(id);
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (widescreenFlagGet() == 0) {
        fx = x;
    } else {
        q = worldMapFindByName(lbl_803E5028);
#if TARGET_PC
        if (flags & 0x100000) {   /* campaigns (port/editor/build.cpp): x is a place on the screen, wherever the map is.
                                     No script of the disc has 0x100000. */
            q = NULL;
        }
#endif
        if (q == NULL) {
            fx = 0.7638191f * (x - 304.0f) + 304.0f;
        } else {
            fx = faceCoordAspectAdjust(q, x);
        }
    }
#if TARGET_PC
    flags &= ~0x100000;
#endif
    faceCreateInSlot(id, name, fx, y, flags | 0x80, 0, 0);
    faceFadeInStart(id, ms * 60 / 1000, 0);
    return 1;
}

int scriptFaceDelete(int id, int ms)
{
    faceFadeOutStart(id, ms * 60 / 1000, 0);
    return 1;
}

int scriptFaceDeleteImm(int id)
{
    faceSlotRelease(id);
    return 1;
}

int scriptFaceDeleteImmAll(int id)
{
    facesReleaseAll(id);
    return 1;
}

int scriptFaceSetBright(int id, int v, int ms)
{
    faceBrightSpawn(id, v, ms * 60 / 1000, 0);
    return 1;
}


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

void faceMoveUpdate(FaceProc* proc)
{
    u8* face = faceSlotAt(proc->id);
    if (face == NULL) {
        nodeUnblock(proc);
        return;
    }
    proc->time++;
    if (lbl_804CB700 & 0x8001) {
        proc->time = proc->duration;
    }
    *(f32*)(face + 0x38) = easeValue(proc->mode, proc->fromX, proc->toX, proc->time, proc->duration);
    *(f32*)(face + 0x3c) = easeValue(proc->mode, proc->fromY, proc->toY, proc->time, proc->duration);
    if (proc->time >= proc->duration) {
        nodeUnblock(proc);
    }
}

extern u8 lbl_80381790[0x14];

int scriptFaceMove(int id, int x, int y, int ms, int mode)
{
    u8* face = faceSlotAt(id);
    FaceProc* proc;
    f32 fx;
    void* q;
    if (face == NULL) {
        return 0;
    }
    proc = (FaceProc*)procCreate(lbl_80381790, eventParentGet());
    if (proc == NULL) {
        return 0;
    }
    proc->fromX = *(f32*)(face + 0x38);
    if (widescreenFlagGet() == 0) {
        fx = x;
    } else {
        q = worldMapFindByName(lbl_803E5028);
        if (q == NULL) {
            fx = 0.7638191f * (x - 304.0f) + 304.0f;
        } else {
            fx = faceCoordAspectAdjust(q, x);
        }
    }
    proc->toX = fx;
    proc->fromY = *(f32*)(face + 0x3c);
    proc->toY = y;
    proc->id = id;
    switch (mode) {
    case 0:
        proc->mode = 0;
        break;
    case 1:
        proc->mode = 1;
        break;
    case 2:
        proc->mode = 4;
        break;
    }
    proc->time = 0;
    proc->duration = ms * 60 / 1000;
    return 1;
}


BOOL scriptIsFaceEnable(int id)
{
    return faceSlotAt(id) != NULL;
}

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
int scriptTimeiShow(int a, int b, int c, char* d, int e, int f, int g)
{
    if (!IsValidPtr(d)) {
        return 0;
    }
    timeiTextCreate(a, b, c, d, e, f, g, eventParentGet());
    return 1;
}

int scriptTimeiShowHold(int a, int b, int c, char* d, int e)
{
    if (!IsValidPtr(d)) {
        return 0;
    }
    procTimeiSpawn(a, b, c, d, e, eventParentGet());
    return 1;
}
#pragma use_lmw_stmw off

int scriptTimeiShowHoldOff(int a, int b)
{
    timeiHoldOff(a, b);
    return 1;
}

int scriptTimeiShowHoldOffAll(int a)
{
    timeiHoldOffAll(a);
    return 1;
}


#if TARGET_PC
FE10_PROTO void tutorialPopupCreate(s16 a, s16 b, i32arg name, int d, int e, ...);
#else
void tutorialPopupCreate(s16 a, s16 b, char* name, int d, int e, void* parent);
#endif

#pragma use_lmw_stmw on
int scriptTutShowKari(int a, int b, char* name, int d, int e)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    tutorialPopupCreate(a, b, name, d, e, eventParentGet());
    return 1;
}
#pragma use_lmw_stmw off

int scriptFade(int a, int ms)
{
    if (ms < 0) {
        ms = 500;
    }
    fadeOverlayStartMapped(a, ms);
    return 1;
}

void fadeOverlayIsRunning(void);
int fadeOverlayGetKind(void);
void colourFlashStart(u8 r, u8 g, u8 b, int a, int c);

void scriptIsFading(void)
{
    fadeOverlayIsRunning();
}

u8 scriptGetFadeType(void)
{
    return fadeOverlayGetKind();
}

int scriptFlash(int r, int g, int b, int a, int c)
{
    if (r < 0) {
        r = 0;
    }
    if (r > 0xff) {
        r = 0xff;
    }
    if (g < 0) {
        g = 0;
    }
    if (g > 0xff) {
        g = 0xff;
    }
    if (b < 0) {
        b = 0;
    }
    if (b > 0xff) {
        b = 0xff;
    }
    if (a < 0) {
        a = 500;
    }
    if (c < 0) {
        c = 500;
    }
    colourFlashStart(r, g, b, a, c);
    return 1;
}


int flashIsRunning(void);
void wipeStartClose(int ms);
void wipeStartOpen(int ms);
void wipeClearState(void);
int wipeIsRunning(void);
extern u8 lbl_803817A4[0x14];

void flashWaitUpdate(void* proc)
{
    if (flashIsRunning() == 0) {
        nodeUnblock(proc);
    }
}

int scriptFlashWait(void)
{
    if (flashIsRunning() != 0) {
        spriteCreateActive(lbl_803817A4, eventParentGet());
        setFlag1C(scriptVmGetCurrent());
        setFlag1C(lbl_803E5064);
    }
    return 1;
}

int scriptFlashIsRunningThunk(void)
{
    return flashIsRunning();
}

int scriptWipeOut(int ms)
{
    if (ms < 0) {
        ms = 2000;
    }
    wipeStartClose(ms);
    return 1;
}

int scriptWipeIn(int ms)
{
    if (ms < 0) {
        ms = 2000;
    }
    wipeStartOpen(ms);
    return 1;
}

int scriptWipeEnd(void)
{
    wipeClearState();
    return 1;
}

void wipeWaitUpdate(void* proc)
{
    if (wipeIsRunning() == 0) {
        nodeUnblock(proc);
    }
}


extern u8 lbl_803817B8[0x14];

int scriptWipeWait(void)
{
    if (wipeIsRunning() != 0) {
        spriteCreateActive(lbl_803817B8, eventParentGet());
        setFlag1C(scriptVmGetCurrent());
        setFlag1C(lbl_803E5064);
    }
    return 1;
}

int scriptWipeIsRunningThunk(void)
{
    return wipeIsRunning();
}

void nodeTableDestroyByName(char* s);

int scriptProcKill(char* s)
{
    if (!IsValidPtr(s)) {
        return 0;
    }
    nodeTableDestroyByName(s);
    return 0;
}

int scriptProcExists(char* s)
{
    if (!IsValidPtr(s)) {
        return 0;
    }
    return nodeTableFindByName(s);
}

/* Parses a pad button string such as "AB2" into a button mask. */
u32 scriptPadMaskFromString(const char* s)
{
    u32 mask = 0;
    for (; *s != '\0'; s++) {
        switch (*s) {
        case '2':
            mask |= 0x400004;
            break;
        case '4':
            mask |= 0x100001;
            break;
        case '6':
            mask |= 0x200002;
            break;
        case '8':
            mask |= 0x800008;
            break;
        case 'A':
            mask |= 0x400;
            break;
        case 'B':
            mask |= 0x800;
            break;
        case 'X':
            mask |= 0x1000;
            break;
        case 'Y':
            mask |= 0x2000;
            break;
        case 'Z':
            mask |= 0x10;
            break;
        case 'L':
            mask |= 0x40;
            break;
        case 'R':
            mask |= 0x100;
            break;
        case 'S':
            mask |= 0x4000;
            break;
        case '*':
            mask |= 0xffffffff;
            break;
        }
    }
    return mask;
}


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

int scriptPadSetMask(const char* s)
{
    lbl_804CB5B8->setMask(scriptPadMaskFromString(s));
    return 0;
}

int scriptPadResetMask(const char* s)
{
    lbl_804CB5B8->resetMask(scriptPadMaskFromString(s));
    return 0;
}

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

int scriptNetuzoInit(void)
{
    NetuzoInit();
    return 1;
}

int scriptNetuzoSet(int i, int b, int h)
{
    lbl_803C8DA0.a1 = 1;
    lbl_803C8DA0.b[i] = b;
    lbl_803C8DA0.h20[i] = h;
    lbl_803C8DA0.h60[i] = 12345;
    lbl_803C8DA0.b[i + 1] = 8;
    return 1;
}

int scriptNetuzoSetD(int i, int b, int h, int h2)
{
    lbl_803C8DA0.a1 = 1;
    lbl_803C8DA0.b[i] = b;
    lbl_803C8DA0.h20[i] = h;
    lbl_803C8DA0.h60[i] = h2;
    lbl_803C8DA0.b[i + 1] = 8;
    return 1;
}

int scriptNetuzoSkill(int v)
{
    if (v != 0) {
        lbl_803C8DA0.a3 = 1;
    } else {
        lbl_803C8DA0.a3 = 0;
    }
    return 1;
}

int scriptNetuzoDisableFlatter(void)
{
    lbl_803C8DA0.a2 = 1;
    return 1;
}

#if TARGET_PC
FE10_PROTO void battleSceneSetBackground(NetuzoState* st, p32arg);
#else
void battleSceneSetBackground(NetuzoState* st, int v);
#endif
void battleSceneSetWeather(NetuzoState* st, s8 v);

int scriptNetuzoBG(int v)
{
    battleSceneSetBackground(&lbl_803C8DA0, v);
    return 1;
}

int scriptNetuzoDisableBGM(void)
{
    lbl_803C8DA0.a4 = 1;
    return 1;
}

int scriptNetuzoWeather(int v)
{
    battleSceneSetWeather(&lbl_803C8DA0, v);
    return 1;
}


int scriptNetuzoWeapon(int i, void* x)
{
    void* d = itemRecordByName(x);
    if (d == NULL) {
        return 0;
    }
    lbl_803C8DA0.items[(s8)i] = d;
    return 1;
}

void battleInitDuelFromTemplates(BattleState* b, void* attacker, void* defender);
void battleSequenceRunCommand(BattleState* b, int a, int c);
void eventListEnd(void* p);
void battleResultsWriteBack(BattleState* b);
void unitDeathPoseOrHide(void* p);
void procBattleSeqSpawn(void* parent);

int scriptNetuzoBattle(int a, int b, int flag)
{
    u8* p;
    u8* u1 = GetUnit(a);
    u8* u2 = GetUnit(b);
    if (u1 == NULL || u2 == NULL) {
        NetuzoInit();
        return 0;
    }
    battleInitDuelFromTemplates(&lbl_803C8E80, u1, u2);
    battleSequenceRunCommand(&lbl_803C8E80, 0xf, 1);
    eventListEnd(lbl_803C8E80.sub);
    if (flag != 0) {
        lbl_803C8E80.flag31 = 1;
        lbl_803C8E80.flag30 = 0;
    } else {
        lbl_803C8E80.flag31 = 0;
    }
    if (lbl_804CB700 & 0x8001) {
        battleResultsWriteBack(&lbl_803C8E80);
        p = battleDownedCombatant(&lbl_803C8E80);
#if TARGET_PC
        if (p != NULL && ((void*)fe10_p32(*(uint32_t*)(p + 0x3f0))) != NULL)
#else
        if (p != NULL && *(void**)(p + 0x3f0) != NULL)
#endif
        {
#if TARGET_PC
            unitDeathPoseOrHide(((void*)fe10_p32(*(u32*)(p + 0x3f0))));
#else
            unitDeathPoseOrHide(*(void**)(p + 0x3f0));
#endif
        }
        return 0;
    }
    procBattleSeqSpawn(eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    return 1;
}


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

int scriptAddTT(int x, int y, int a, int b, int c, int d)
{
    MapThing* m = mapObjFindOrInsert(lbl_803CB770, x, y, a, b);
    if (m != NULL) {
        m->b4 = c;
        m->b5 = d;
        m->b6 = 0;
        m->b7 = 0;
        mapObjEffectSpawn(m, 0x1e);
        return 1;
    }
    return 0;
}

int scriptClrTT(int x, int y, int n)
{
    MapThing* m = mapObjFindAt(lbl_803CB770, x, y, n);
    if (m != NULL) {
        mapObjEffectDismiss(m, 0x3c);
        mapObjRemoveAt(lbl_803CB770, x, y, n);
        return 1;
    }
    return 0;
}

#if TARGET_PC
extern "C" int fe10_treasure_sure(void);
#endif
u8 scriptGetTT(int x, int y, int n)
{
#if TARGET_PC
    /* GetTT(x, y, 0x15) is only asked by GetRndTreasure (startup.cmb): a set mark makes the dig
       succeed without its luck roll (mod map.treasure_sure, docs/port/MODS.md "Hidden items") */
    if (n == 0x15 && fe10_treasure_sure()) return 1;
#endif
    MapThing* m = mapObjFindAt(lbl_803CB770, x, y, n);
    if (m != NULL) {
        return m->b2;
    }
    return 0;
}

int scriptGetTTCount(int n)
{
    return mapObjCountOfType(lbl_803CB770, n);
}

int scriptInitializeTT(void)
{
    mapObjTableClear(lbl_803CB770);
    return 1;
}

int scriptSetFragile(int x, int y, int c)
{
    MapThing* m = mapObjFindOrInsert(lbl_803CB770, x, y, 4, 0);
    m->b4 = c;
    m->b5 = c;
    m->b6 = 0;
    m->b7 = 0;
    return 1;
}


void mapObjFindOrInsertKind7(void* p, s8 x, s8 y, u8 n, void* data);
#if TARGET_PC
FE10_PROTO void mapObjAddStringEntry(void* p, s8 x, s8 y, u8 n, p32arg);
#else
void mapObjAddStringEntry(void* p, s8 x, s8 y, u8 n, int v);
#endif

int scriptSetShooter(int x, int y, int n, void* item)
{
    mapObjFindOrInsertKind7(lbl_803CB770, x, y, n, itemRecordByName(item));
    return 1;
}

int scriptSetPit(int x, int y)
{
    mapObjFindOrInsert(lbl_803CB770, x, y, 9, 0);
    return 1;
}

int scriptSetRock(int x, int y, int n, int v)
{
    mapObjAddStringEntry(lbl_803CB770, x, y, n, v);
    return 1;
}

int scriptSetClimb(int x, int y)
{
    mapObjFindOrInsert(lbl_803CB770, x, y, 0xb, 0);
    return 1;
}

int scriptSetLava(int x, int y, int a, int b, int c)
{
    MapThing* m = mapObjFindOrInsert(lbl_803CB770, x, y, 0xe, 0);
    m->b4 = a;
    m->b5 = b;
    m->b6 = c;
    m->b7 = 0;
    return 1;
}


int scriptSetBomber(int x, int y, int n)
{
    mapObjFindOrInsert(lbl_803CB770, x, y, 0xf, n);
    return 1;
}

void jyokyoMapCaptureWaitUpdate(void* proc)
{
    if (nodeTableFindByName(lbl_80363B74 + 0x1b) == 0) { /* "E_JyokyoMapCapture" */
        nodeUnblock(proc);
    }
}

extern u8 lbl_80381890[0x14];
void conditionsMapCaptureSpawn(void);
void procJyokyoMapSpawn(void* parent);
void jyokyoMapPlayerOn(void);
void jyokyoMapEnemyOn(void);
void jyokyoMapFadeOut(void);
void mapVisualizeClose(void);

int scriptJyokyoMapCapture(void)
{
    conditionsMapCaptureSpawn();
    spriteCreateActive(lbl_80381890, eventParentGet());
    setFlag1C(scriptVmGetCurrent());
    setFlag1C(lbl_803E5064);
    return 1;
}

int scriptJyokyoMapShow(void)
{
    procJyokyoMapSpawn(eventParentGet());
    return 1;
}

#define CALL_RET1(name, func) \
int name(void)                \
{                             \
    func();                   \
    return 1;                 \
}

CALL_RET1(scriptJyokyoMapPlayerOn, jyokyoMapPlayerOn)
CALL_RET1(scriptJyokyoMapEnemyOn, jyokyoMapEnemyOn)
CALL_RET1(scriptJyokyoMapHide, jyokyoMapFadeOut)
CALL_RET1(scriptJyokyoMapDelete, mapVisualizeClose)


int scriptBGMPlay(int ch, char* name)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (!(lbl_804CB700 & 1)) {
        soundBgmStartInSlotWithLevels(ch, name, 1.0f, 0.0f);
    }
    if (ch == 0) {
        bgmMuteFlagClear();
    }
    return 1;
}

int scriptBGMPlayAlways(int ch, char* name)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    soundBgmStartInSlotWithLevels(ch, name, 1.0f, 0.0f);
    if (ch == 0) {
        bgmMuteFlagClear();
    }
    return 1;
}

int scriptBGMPlayVol(int ch, char* name, int vol)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (!(lbl_804CB700 & 1)) {
        soundBgmStartInSlotWithLevels(ch, name, vol / 100.0f, 0.0f);
    }
    if (ch == 0) {
        bgmMuteFlagClear();
    }
    return 1;
}


int scriptBGMSetVol(int ch, int vol, int time)
{
    SndObj* snd = soundBgmSlotGet(ch);
    if (snd != NULL && snd->v10() != 0) {
        snd->v38(vol / 100.0f, time);
    }
    return 1;
}

int scriptBGMStop(int ch)
{
    SndObj* snd = soundBgmSlotGet(ch);
    if (snd != NULL && snd->v10() != 0) {
        snd->v24(0);
    }
    if (ch == 0) {
        bgmMuteFlagSet();
    }
    return 1;
}

int scriptBGMFadeIn(int ch, char* name, int time)
{
    if (!IsValidPtr(name)) {
        return 0;
    }
    if (!(lbl_804CB700 & 1)) {
        soundBgmStartInSlot(ch, name, time);
    }
    if (ch == 0) {
        bgmMuteFlagClear();
    }
    return 1;
}


int scriptBGMFadeOut(int ch, int t)
{
    SndObj* snd = soundBgmSlotGet(ch);
    if (snd != NULL && snd->v10() != 0) {
        snd->v24(t);
    }
    if (ch == 0) {
        bgmMuteFlagSet();
    }
    return 1;
}

int scriptBGMMute(int ch, int t)
{
    SndObj* snd = soundBgmSlotGet(ch);
    if (snd != NULL && snd->v10() != 0) {
        snd->v28(t);
    }
    if (ch == 0) {
        bgmMuteFlagSet();
    }
    return 1;
}

int scriptBGMCont(int ch, int t)
{
    SndObj* snd = soundBgmSlotGet(ch);
    if (snd != NULL && snd->v10() != 0) {
        snd->v2C(t);
    }
    if (ch == 0) {
        bgmMuteFlagClear();
        if (snd != NULL && snd->v10() != 0) {
            snd->v38(1.0f, t);
        }
    }
    return 1;
}


void soundBgmVolumeRamp(int ch, f32 vol, f32 time);

int scriptBGMQuietOn(int t)
{
    soundBgmVolumeRamp(6, 0.5f, t);
    return 1;
}

int scriptBGMQuietOff(int t)
{
    soundBgmVolumeRamp(6, 1.0f, t);
    return 1;
}

int scriptBGMSilentOn(int t)
{
    soundBgmVolumeRamp(6, 0.0f, t);
    return 1;
}

int scriptBGMSilentOff(int t)
{
    soundBgmVolumeRamp(6, 1.0f, t);
    return 1;
}


int scriptBGMResume(int t)
{
    scriptBGMSilentOff(t);
    scriptBGMCont(0, t);
    scriptBGMFadeOut(1, t);
    scriptBGMFadeOut(2, t);
    scriptBGMFadeOut(3, t);
    return 1;
}

}
