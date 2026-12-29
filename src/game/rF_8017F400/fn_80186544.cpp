#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

typedef struct AnimRes {
    u8 pad[0x18];
    int frames; /* 0x18 */
} AnimRes;

typedef struct Anim {
    u8 pad[0x58];
    f32 frame; /* 0x58 */
} Anim;

#if TARGET_PC
typedef struct ModelNode {
    FE10_P32(Anim) anim; /* 0x0 */
} ModelNode;
#else
typedef struct ModelNode {
    Anim* anim; /* 0x0 */
} ModelNode;
#endif

#if TARGET_PC
typedef struct Model {
    u8 pad[0x30];
    FE10_P32(ModelNode) node; /* 0x30 */
} Model;
#else
typedef struct Model {
    u8 pad[0x30];
    ModelNode* node; /* 0x30 */
} Model;
#endif

#if TARGET_PC
typedef struct EvProc {
    u8 pad[0x40];
    FE10_P32(void) unk40;  FE10_P32(void) unk44;  /* 0x44 */
    u8 pad48[0xC];
    FE10_P32(struct EvUnit) unit; /* 0x54 */
} EvProc;
#else
typedef struct EvProc {
    u8 pad[0x40];
    void* unk40;  /* 0x40 */
    void* unk44;  /* 0x44 */
    u8 pad48[0xC];
    struct EvUnit* unit; /* 0x54 */
} EvProc;
#endif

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
    u32 getTrigger() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x34); } /* vtable +0x34 */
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
};
#endif

typedef struct StateProc {
    u8 pad[0x30];
    u8 state; /* 0x30 */
} StateProc;

extern Pad* lbl_804CB5B8;
extern void* lbl_804CA4E4;
extern u8 lbl_803C8E80[];
extern u8 lbl_80388140[];
extern Model* effectTaskFindById(int id);
extern void procScriptGotoState(void* proc, int result); /* script proc: finish with result */
extern void nodeUnblock(void* proc);
extern BOOL gActorHasEventId(Anim* a, int ev);
extern AnimRes* gActorOwnerClip(Anim* a);
extern void fxSeqSetOwner(void* a, void* b);
extern void fxSeqSeekToClipEnd(void* a);
extern void effectFadeOutStart(Model* m, int frame);
extern void fadeOverlayStartMapped(int a, int b);
extern void effectsClearUnkept(void);
extern void soundSfxStopAll(f32 v);
extern void battleSceneLightFogChange(void* p, int a, int b);
extern BOOL skillTableHasName(void* name, void* key);
extern void classChangeNodeCreateKind2(void* sys, void* p);
extern void classChangeNodeCreateKind1(void* sys, void* p);
extern void* procFindByScript(void* cls);
extern void baseCardSheetsPreload(void);

void procCcActorUpdate(EvProc* p)
{
    Model* m = effectTaskFindById(6);
    if (m == NULL) {
        procScriptGotoState(p, 0);
        return;
    }
    Anim* a = m->node->anim;
    if (a != NULL) {
        if (gActorHasEventId(a, 0)) {
            fxSeqSetOwner(p->unk44, p->unk40);
        }
        if (gActorHasEventId(a, 5)) {
            effectFadeOutStart(m, (f32)gActorOwnerClip(a)->frames - a->frame);
            nodeUnblock(p);
            return;
        }
    }
    if (lbl_804CB5B8->getTrigger() & 0xFFF0) {
        fadeOverlayStartMapped(3, 0x10A);
        procScriptGotoState(p, 1);
    }
}

void classChangeSkipToEnd(EvProc* p)
{
    effectsClearUnkept();
    soundSfxStopAll(133.0f);
    fxSeqSetOwner(p->unk44, p->unk40);
    fxSeqSeekToClipEnd(p->unk44);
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

void classChangeLevelUpPanelStart(EvProc* p)
{
    battleSceneLightFogChange(p, 100, 0xB4);
    if (skillTableHasName(p->unit->data->name, lbl_804CA4E4)) {
        classChangeNodeCreateKind2(lbl_803C8E80, p);
    } else {
        classChangeNodeCreateKind1(lbl_803C8E80, p);
    }
    if (StateProc_IsActive((StateProc*)procFindByScript(lbl_80388140))) {
        baseCardSheetsPreload();
    }
}

}
