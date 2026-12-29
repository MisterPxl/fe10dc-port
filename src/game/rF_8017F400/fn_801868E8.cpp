#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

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
    void v3C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x3C); }
    void v40() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x40); }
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
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual u32 getHeld();    /* vtable +0x48 */
};
#endif

typedef struct StateProc {
    u8 pad[0x30];
    u8 state; /* 0x30 */
} StateProc;

typedef struct EvUnitData {
    u8 pad[0x24];
    u8 name[1]; /* 0x24 */
} EvUnitData;

#if TARGET_PC
typedef struct EvUnit {
    u8 pad[0xF0];
    FE10_P32(EvUnitData) data; /* 0xF0 */
} EvUnit;
#else
typedef struct EvUnit {
    u8 pad[0xF0];
    EvUnitData* data; /* 0xF0 */
} EvUnit;
#endif

#if TARGET_PC
typedef struct ChildProc {
    u8 pad[0x54];
    FE10_P32(void) unit; /* 0x54 */
} ChildProc;
#else
typedef struct ChildProc {
    u8 pad[0x54];
    void* unit; /* 0x54 */
} ChildProc;
#endif

#if TARGET_PC
typedef struct EvProc2 {
    u8 pad[0x30];
    u8 mode;      /* 0x30 */
    u8 pad31[3];
    FE10_P32(struct EvUnit) unit; /* 0x34 */
    u32 savedFlag; /* 0x38 */
    u8 unk3C;     /* 0x3C */
    u8 active;    /* 0x3D */
    u8 unk3E;     /* 0x3E */
    u8 pad3F;
    s16 unk40;    /* 0x40 */
} EvProc2;
#else
typedef struct EvProc2 {
    u8 pad[0x30];
    u8 mode;      /* 0x30 */
    u8 pad31[3];
    struct EvUnit* unit; /* 0x34 */
    u32 savedFlag; /* 0x38 */
    u8 unk3C;     /* 0x3C */
    u8 active;    /* 0x3D */
    u8 unk3E;     /* 0x3E */
    u8 pad3F;
    s16 unk40;    /* 0x40 */
} EvProc2;
#endif

/* class-change event process (class lbl_80388140): mode at +0x30, unit at +0x34 */
typedef EvProc2 ClassChangeProc;

typedef struct Model Model;
#if TARGET_PC
typedef struct ModelNode {
    u8 pad[0x8];
    s16 unk8;                   /* 0x08 */
    u8 padA[0x98 - 0xA];
    FE10_P32(void(void)) onStart;      FE10_P32(void(Model* m)) onUpdate; FE10_P32(void(void)) onEnd;        /* 0xA0 */
} ModelNode;
#else
typedef struct ModelNode {
    u8 pad[0x8];
    s16 unk8;                   /* 0x08 */
    u8 padA[0x98 - 0xA];
    void (*onStart)(void);      /* 0x98 */
    void (*onUpdate)(Model* m); /* 0x9C */
    void (*onEnd)(void);        /* 0xA0 */
} ModelNode;
#endif

#if TARGET_PC
struct Model {
    u8 pad[0x30];
    FE10_P32(ModelNode) node; /* 0x30 */
};
#else
struct Model {
    u8 pad[0x30];
    ModelNode* node; /* 0x30 */
};
#endif

extern Pad* lbl_804CB5B8;
extern u32 lbl_804CB700;
extern u8 lbl_80388140[];
extern u8 lbl_803880A0[]; /* process class */
extern u8 lbl_803C8DA0[0xD0];
extern const char lbl_8036BCAC[];
extern ChildProc* spriteCreateActive(void* cls, void* parent);
extern void* procFindByScript(void* cls);
extern u8 sceneryIsLoaded(void);
extern void mapViewSettingsLoadFromBuffer(void);
extern void soundSfxStart(f32 vol, const char* name); /* play SFX */
extern void soundBgmVolumeRamp(f32 a, f32 b, int ch);
extern void effectFadeOutStart(Model* m, int frame);

void procCcActorSpawn(void* unit, void* parent)
{
    spriteCreateActive(lbl_803880A0, parent)->unit = unit;
}

static inline BOOL StateProc_IsActive(StateProc* s)
{
    if (s != NULL) {
        switch (s->state) {
        case 1:
        case 2:
        case 3:
        case 4:
            return TRUE;
        }
    }
    return FALSE;
}

void procCcInit(EvProc2* p)
{
    p->unk3E = sceneryIsLoaded();
    p->active = StateProc_IsActive((StateProc*)procFindByScript(lbl_80388140));
    p->unk3C = 0;
    p->unk40 = 0;
    if (p->mode == 5) {
        lbl_803C8DA0[0xA1] = 1;
    }
}

void procCcInitFlagsSave(EvProc2* p)
{
    p->savedFlag = lbl_804CB700 & 4;
    lbl_804CB700 |= 4;
}

void procCcDtor(EvProc2* p)
{
    if (p->savedFlag == 0) {
        lbl_804CB700 &= ~4;
    }
}

void procCcStartSprite(EvProc2* p)
{
    if (p->unk3E) {
        mapViewSettingsLoadFromBuffer();
    }
    spriteCreateActive(lbl_803880A0, p)->unit = p->unit;
}

void levelUpSoundPlay(void)
{
    soundSfxStart(0.0f, lbl_8036BCAC + 0x4D /* "SFX_FF_LEVEL_UP1" */);
    soundBgmVolumeRamp(0.5f, 500.0f, 6);
}

void levelUpBgmVolumeRamp(void)
{
    soundBgmVolumeRamp(1.0f, 1000.0f, 6);
}

void classChangeEffectsFadeOutOnInput(Model* m)
{
    if (lbl_804CB5B8->getHeld() & 0xFFF0) {
        effectFadeOutStart(m, -1);
        m->node->onUpdate = NULL;
    }
}

extern void* lbl_804CA4E0;
extern BOOL skillTableHasName(void* name, void* key);
extern Model* effectSpawnByName(const char* name, void* parent); /* spawn effect */
extern void scenerySoundsStopAllIfLoaded(int ms);
extern void bgmSlot0MuteFrames(int ms);
extern void bgmSlot0UnmuteFrames(int ms);
extern s16 mapVisualizeHoldCountGet(void);
extern void mapViewSettingsSaveToBuffer(void);
extern void sceneryRootReleaseOrSpawn(void* sys, void* p);
extern void unitsStopModelsAllArmies(void);
extern u8 lbl_803CAB38[];

static inline void SpawnClassChangeFx(EvUnit* unit, void* parent)
{
    if (unit != NULL) {
        skillTableHasName(unit->data->name, lbl_804CA4E0);
        Model* m = effectSpawnByName(lbl_8036BCAC + 0x5E /* "EID_CLASSCHANGE1_F" */, parent);
        if (m != NULL) {
            m->node->onStart = levelUpSoundPlay;
            m->node->onEnd = levelUpBgmVolumeRamp;
            m->node->onUpdate = classChangeEffectsFadeOutOnInput;
            m->node->unk8 = 200;
        }
    }
}

void classChangeFinishEffectStart(EvUnit* unit, void* parent)
{
    SpawnClassChangeFx(unit, parent);
}

void classChangeFinishEffectStartAlt(EvProc2* p)
{
    if (p->mode != 5) {
        SpawnClassChangeFx(p->unit, p);
    }
}

void procCcMapSoundsMute(void)
{
    scenerySoundsStopAllIfLoaded(1000);
    bgmSlot0MuteFrames(1000);
}

void procCcMapMusicResume(void)
{
    bgmSlot0UnmuteFrames(1000);
}

void procCcBegin(EvProc2* p)
{
    if (p->unk3E) {
        p->unk40 = mapVisualizeHoldCountGet();
        mapViewSettingsSaveToBuffer();
        sceneryRootReleaseOrSpawn(lbl_803CAB38, p);
    }
    unitsStopModelsAllArmies();
}

extern void mapLoadChapterData(void* sys, void* p);
extern void hudPresetPlain(void* sys);
extern void mapVisualizeHoldCountSet(int v);
extern void eventCameraSeekToEnd(void);
extern void unitsStartModelsActiveArmies(void);
extern void unitsStartModelsArmy5(void);
extern void unitsPreloadFaces(void);
extern void unitsRefreshMapPositionsActiveArmies(void);
extern void basesMenuHideStashModel(void);
extern void sallyBackdropShow(void);
extern void basesMenuRestoreModel(void);
extern void sallyBackdropHide(void);
extern void fn_803080DC(int x0, int y0, int x1, int y1);

void procCcEnd(EvProc2* p)
{
    if (p->unk3E) {
        mapLoadChapterData(lbl_803CAB38, lbl_803CAB38 + 0x914);
        mapViewSettingsLoadFromBuffer();
        hudPresetPlain(lbl_803CAB38);
        mapVisualizeHoldCountSet(p->unk40);
        eventCameraSeekToEnd();
    }
    switch (p->mode) {
    case 1:
    case 2:
    case 3:
    case 4:
        unitsStartModelsActiveArmies();
        unitsStartModelsArmy5();
        unitsPreloadFaces();
        break;
    default:
        unitsStartModelsActiveArmies();
        break;
    }
    unitsRefreshMapPositionsActiveArmies();
}

void procCcStepByStage(EvProc2* p)
{
    switch (p->mode) {
    case 1:
    case 2:
        basesMenuHideStashModel();
        break;
    case 3:
    case 4:
        sallyBackdropShow();
        break;
    }
}

void procCcEndByStage(EvProc2* p)
{
    switch (p->mode) {
    case 1:
    case 2:
        basesMenuRestoreModel();
        break;
    case 3:
    case 4:
        sallyBackdropHide();
        break;
    }
}

#if TARGET_PC
typedef struct UnitClassInfo {
    u8 pad[0x14];
    FE10_P32(void) unk14; /* 0x14 */
} UnitClassInfo;
#else
typedef struct UnitClassInfo {
    u8 pad[0x14];
    void* unk14; /* 0x14 */
} UnitClassInfo;
#endif

#if TARGET_PC
typedef struct CCUnit {
    u8 pad[0xF0];
    FE10_P32(UnitClassInfo) info; /* 0xF0 */
} CCUnit;
#else
typedef struct CCUnit {
    u8 pad[0xF0];
    UnitClassInfo* info; /* 0xF0 */
} CCUnit;
#endif

static inline void StartClassChange(CCUnit* unit, void* parent, u8 mode)
{
    if (unit->info->unk14 != NULL) {
        ClassChangeProc* p = (ClassChangeProc*)spriteCreateActive(lbl_80388140, parent);
        p->unit = (EvUnit*)unit;
        p->mode = mode;
    }
}

void classChangeSpawnKind0(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 0);
}

void classChangeSpawnKind2(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 2);
}

void classChangeSpawnKind1(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 1);
}

void classChangeSpawnKind4(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 4);
}

void classChangeSpawnKind3(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 3);
}

void classChangeSpawnKind5(CCUnit* unit, void* parent)
{
    StartClassChange(unit, parent, 5);
}

typedef struct Rect16 {
    s16 x0, y0, x1, y1;
} Rect16;

void optionMenuScissorSetRect(void* p, Rect16* r)
{
    fn_803080DC(r->x0, r->y0, r->x1, r->y1);
}

}
