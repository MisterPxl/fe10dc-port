#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
#include "game/rF_8017F400/types.h"

extern "C" {

/* battle combatant (0x4A0 bytes), three of them at lbl_803C8E80 */
typedef struct BFaction {
    u8 pad[8];
    u8 id; /* 0x8 */
} BFaction;

#if TARGET_PC
typedef struct BPerson {
    u8 pad[0x18];
    FE10_P32(struct BPerson) base; /* 0x18 */
    u8 pad1c[0x24 - 0x1C];
    u8 skills[0xEE - 0x24]; /* 0x24 */
    u16 flags; /* 0xee */
} BPerson;
#else
typedef struct BPerson {
    u8 pad[0x18];
    struct BPerson* base; /* 0x18 */
    u8 pad1c[0x24 - 0x1C];
    u8 skills[0xEE - 0x24]; /* 0x24 */
    u16 flags; /* 0xee */
} BPerson;
#endif

#if TARGET_PC
typedef struct BRealUnit {
    u8 pad[0xF0];
    FE10_P32(BPerson) person; FE10_P32(BFaction) faction; /* 0xf4 */
} BRealUnit;
#else
typedef struct BRealUnit {
    u8 pad[0xF0];
    BPerson* person; /* 0xf0 */
    BFaction* faction; /* 0xf4 */
} BRealUnit;
#endif

#if TARGET_PC
typedef struct BUnit {
    u8 pad[0x3F0];
    FE10_P32(BRealUnit) unit; /* 0x3f0 */
    u8 pad3f4[0x4A0 - 0x3F4];
} BUnit;
#else
typedef struct BUnit {
    u8 pad[0x3F0];
    BRealUnit* unit; /* 0x3f0 */
    u8 pad3f4[0x4A0 - 0x3F4];
} BUnit;
#endif

typedef struct BEvent {
    u8 type;
    u8 pad;
    s16 val;
} BEvent;

/* battle event queue at lbl_803C8E80 + 0xde0 */
typedef struct BEventQueue {
    s16 pos;
    u8 pad[2];
    BEvent e[1];
} BEventQueue;

typedef struct BattleState {
    BUnit u[3];
    BEventQueue q; /* 0xde0 */
    u8 pad[0x15EC - 0xDE8];
    u32 flags; /* 0x15ec */
} BattleState;

typedef struct BResultStats {
    u8 v[10];
} BResultStats;

#if TARGET_PC
typedef struct BResult {
    FE10_P32(BRealUnit) unit;  /* 0x0 */
    s16 x4;
    s16 x6;
    s8 x8;
    s8 x9;
    u8 xa;
    u8 pad;
    BResultStats stats; /* 0xc */
} BResult;
#else
typedef struct BResult {
    BRealUnit* unit;  /* 0x0 */
    s16 x4;
    s16 x6;
    s8 x8;
    s8 x9;
    u8 xa;
    u8 pad;
    BResultStats stats; /* 0xc */
} BResult;
#endif

/* battle result / exp gauge process */
#if TARGET_PC
typedef struct ExpProc {
    u8 pad[0x30];
    u8 alpha;  /* 0x30 */
    u8 x31;
    s8 x32;
    u8 count;  /* 0x33 */
    u16 timer; /* 0x34 */
    u16 max;   /* 0x36 */
    s16 x38;
    s16 x3a;
    s16 x3c;
    s16 x3e;
    f32 x40;
    s16 x44;
    s16 x46;
    s16 x48;
    u8 pad4a[2];
    FE10_P32(BRealUnit) unit; FE10_P32(void) tex;       /* 0x50 */
} ExpProc;
#else
typedef struct ExpProc {
    u8 pad[0x30];
    u8 alpha;  /* 0x30 */
    u8 x31;
    s8 x32;
    u8 count;  /* 0x33 */
    u16 timer; /* 0x34 */
    u16 max;   /* 0x36 */
    s16 x38;
    s16 x3a;
    s16 x3c;
    s16 x3e;
    f32 x40;
    s16 x44;
    s16 x46;
    s16 x48;
    u8 pad4a[2];
    BRealUnit* unit; /* 0x4c */
    void* tex;       /* 0x50 */
} ExpProc;
#endif

typedef struct SysInfo {
    u8 pad[0x1BC8];
    s8 lang; /* 0x1bc8 */
} SysInfo;

extern char* lbl_80388610[7];
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;
extern int skillTableHasName(void* skills, void* sid);
extern int fn_8028DB44(int x); /* abs */
extern void procScriptGotoState(void* proc, int result);
extern int battleSeqProcExists(void);
extern SysInfo* saveSystemBlockAddress(void);
extern void filePreloadByName(char* path, int x);
extern void* sheetLoad(char* path);
extern void gfxStateBegin(void);
extern void gfxStateEnd(void);
extern void transformSetTranslateScale(f32 x, f32 y, f32 z, f32 w);
#if TARGET_PC
extern FE10_PROTO void gfxStateLoadSheetTexture(void* tex, p32arg, int b);
#else
extern void gfxStateLoadSheetTexture(void* tex, int a, int b);
#endif
extern void* textColourGet(int x);
extern void numberDrawDigits(int a, int b, int c, void* d, int e, int f, int g, int h, int i, int j);
extern void gfxDrawBegin(int x);
extern void gfxSetQuadRectOffset(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern void drawStateQuadFinish(int x);
extern void gfxDrawEnd(void);
extern void gfxSetAlphaScale(int a);
extern void gfxResetState(void);
extern void laguzGaugeDraw(void* tex, f32 a, f32 b, int x, int y, int c);
extern f32 lerpFloat(f32 a, f32 b, f32 c, f32 t);
extern void nodeUnblock(void* proc);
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
    u32 getHeld() { return fe10_vcall_vt<u32>(this, this->fe10_vt, 0x48); } /* vtable +0x48 */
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
    virtual u32 getHeld(); /* vtable +0x48 */
};
#endif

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
    void v2C() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x2C); }
    void v30() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x30); }
    void v34() { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x34); }
    void setVolume(f32 vol, f32 ms) { return fe10_vcall_vt<void>(this, this->fe10_vt, 0x38, vol, ms); } /* vtable +0x38 */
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
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void setVolume(f32 vol, f32 ms); /* vtable +0x38 */
};
#endif

extern Pad* lbl_804CB5B8;
extern u8 lbl_8038862C[0x74];
extern u8 lbl_803886A0[0x38];
extern SoundChan* soundBgmSlotGet(s8 ch);
extern void soundSfxStart(f32 vol, const char* name); /* play SFX */
extern void sheetHandleRelease(void* p);
extern void procChildSpawnByPriority(void* cls, void* parent);
extern void levelUpNodeCreate(BRealUnit* u, void* parent);
extern int mapVisualizeIsUnheld(void);
extern void cursorMoveToUnit(BRealUnit* u, int x);
extern void eventListRewind(BEventQueue* q);
extern int eventHasType(BEventQueue* q, int type);
extern int eventValueOfType(BEventQueue* q, int type);

extern BattleState lbl_803C8E80;

static inline BUnit* BS_GetUnit(int i)
{
    switch (i) {
    case 0:
        return &lbl_803C8E80.u[0];
    case 1:
        return &lbl_803C8E80.u[1];
    case 2:
        return &lbl_803C8E80.u[2];
    }
    return NULL;
}

static inline BOOL IsPlayerSide(BRealUnit* u)
{
    switch (u->faction->id) {
    case 0:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
        return TRUE;
    }
    return FALSE;
}

static inline BRealUnit* BS_GetPlayerUnit(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        BRealUnit* u = BS_GetUnit(i)->unit;
        if (u != NULL) {
            switch (u->faction->id) {
            case 0:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
                return u;
            }
        }
    }
    return NULL;
}

static inline BOOL BS_ShowExp(void)
{
    return (lbl_803C8E80.flags & 0x10) ? FALSE : ((lbl_803C8E80.flags & 0x800) != 0);
}

BRealUnit* battleFindPlayerSideUnit(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        BRealUnit* u = BS_GetUnit(i)->unit;
        if (u != NULL) {
            switch (u->faction->id) {
            case 0:
            case 5:
            case 7:
            case 8:
            case 9:
            case 10:
                return u;
            }
        }
    }
    return NULL;
}

void levelUpGainsCollect(BResultStats* out)
{
    s16 saved;
    BEventQueue* q;
    q = &lbl_803C8E80.q;
    saved = lbl_803C8E80.q.pos;
    eventListRewind(q);
    out->v[0] = 0;
    out->v[1] = 0;
    out->v[2] = 0;
    out->v[3] = 0;
    out->v[4] = 0;
    out->v[5] = 0;
    out->v[6] = 0;
    out->v[7] = 0;
    out->v[8] = 0;
    out->v[9] = 0;
    for (;;) {
        BEvent* e = &q->e[q->pos];
        switch (e->type) {
        case 0:
            goto end;
        case 0x32:
            out->v[0] = e->val;
            break;
        case 0x33:
            out->v[1] = e->val;
            break;
        case 0x34:
            out->v[2] = e->val;
            break;
        case 0x35:
            out->v[3] = e->val;
            break;
        case 0x36:
            out->v[4] = e->val;
            break;
        case 0x37:
            out->v[5] = e->val;
            break;
        case 0x38:
            out->v[6] = e->val;
            break;
        case 0x39:
            out->v[7] = e->val;
            break;
        case 0x3A:
            out->v[9] = e->val;
            break;
        case 0x3B:
            out->v[8] = e->val;
            break;
        }
        q->pos++;
    }
end:
    q->pos = saved;
}

void levelUpInfoFill(BResult* r)
{
    r->unit = BS_GetPlayerUnit();
    r->xa = eventHasType(&lbl_803C8E80.q, 0x31);
    r->x4 = eventValueOfType(&lbl_803C8E80.q, 0x2D);
    r->x6 = eventValueOfType(&lbl_803C8E80.q, 0x2E);
    r->x8 = eventValueOfType(&lbl_803C8E80.q, 0x2F);
    r->x9 = eventValueOfType(&lbl_803C8E80.q, 0x30);
    levelUpGainsCollect(&r->stats);
}

void expGaugeDraw(void* tex, int x, int y, int max, int cur)
{
    int w;
    gfxStateBegin();
    transformSetTranslateScale(x, y, 100.0f, 1.0f);
    gfxStateLoadSheetTexture(tex, 2, 0x11);
    gfxStateEnd();
    numberDrawDigits(0xF9, 0x1C, 2, textColourGet(1), 0, 0, 0x11, 0x18, 0x10, cur);
    w = (cur << 7) / max;
    if (w > 0) {
        if (w < 2) {
            w = 2;
        }
        gfxStateBegin();
        transformSetTranslateScale(x, y, 100.0f, 1.0f);
        gfxStateLoadSheetTexture(tex, 1, 0x11);
        gfxStateEnd();
#if TARGET_PC
    fe10_menu_begin(tex, tex, FE10_EXP_FILL);
#endif
        gfxDrawBegin(2);
        gfxSetQuadRectOffset(81.0f, 35.0f, 0.0f, 0.0f, w, 16.0f);
        drawStateQuadFinish(0);
        gfxDrawEnd();
#if TARGET_PC
    fe10_menu_end();
#endif
    }
    gfxStateBegin();
    transformSetTranslateScale(x, y, 100.0f, 1.0f);
    gfxStateLoadSheetTexture(tex, 0, 0x11);
    gfxStateEnd();
    gfxDrawBegin(2);
    gfxSetQuadRectOffset(0.0f, 0.0f, 0.0f, 0.0f, 288.0f, 80.0f);
    drawStateQuadFinish(0);
    gfxDrawEnd();
}

void expWindowLevelUpSetup(ExpProc* p)
{
    BResult r;
    BPerson* pd;
    levelUpInfoFill(&r);
    p->unit = r.unit;
    p->x38 = r.x4;
    p->x3c = r.x4;
    p->x3e = r.x4 + r.x6;
    p->x3a = fn_8028DB44(r.x6);
    p->x40 = r.x8;
    p->x46 = r.x8;
    p->x48 = r.x8 + r.x9;
    p->x44 = fn_8028DB44(r.x9) * 3;
    if (!(lbl_803C8E80.flags & 0x400)) {
        p->x3a = 0;
    }
    if (!(lbl_803C8E80.flags & 0x10000)) {
        p->x44 = 0;
    }
    p->timer = 0;
    p->max = 0;
    p->alpha = 0;
    p->tex = NULL;
    p->x32 = -1;
    p->count = 0;
    if (p->x3a != 0) {
        p->count = 1;
    }
    if (p->x44 != 0) {
        p->count++;
    }
    if (p->count == 0) {
        procScriptGotoState(p, 99);
        return;
    }
    if (p->max < p->x3a) {
        p->max = p->x3a;
    }
    if (p->max < p->x44) {
        p->max = p->x44;
    }
    if (p->x44 != 0) {
        pd = p->unit->person;
        if (skillTableHasName(pd->skills, lbl_804CA4E8) && !skillTableHasName(pd->skills, lbl_804CA4EC)) {
            pd = pd->base;
        }
        if (pd != NULL) {
            if (pd->flags & 0x40) {
                p->x32 = 6;
            }
            if (pd->flags & 0x100) {
                p->x32 = 7;
            }
            if (pd->flags & 0x80) {
                p->x32 = 8;
            }
        }
    }
    if (battleSeqProcExists()) {
        p->x31 = 3;
    } else {
        p->x31 = 0;
    }
    filePreloadByName(lbl_80388610[saveSystemBlockAddress()->lang], 0);
}

void expWindowSheetLoad(ExpProc* p)
{
    p->tex = sheetLoad(lbl_80388610[saveSystemBlockAddress()->lang]);
}

void procExpWindowDraw(ExpProc* p)
{
#if TARGET_PC
    fe10_menu_begin(p, p, FE10_EXPERIENCE);
#endif
    gfxStateBegin();
    gfxSetAlphaScale(p->alpha);
    gfxStateEnd();
    if (p->x3a != 0) {
        expGaugeDraw(p->tex, 0xA0, 0xE0, 100, p->x38 % 100);
    }
    if (p->x44 != 0) {
        laguzGaugeDraw(p->tex, 30.0f, p->x40, 0xAC, 0x130, p->x32);
    }
    gfxResetState();
#if TARGET_PC
    fe10_menu_end();
#endif
}

void expWindowFadeInUpdate(ExpProc* p)
{
    p->timer++;
    p->alpha = lerpFloat(0.0f, 255.0f, 8.0f, p->timer);
    if (p->timer == 8) {
        nodeUnblock(p);
    }
}

void expWindowTimerClearA(ExpProc* p)
{
    p->timer = 0;
}

void procExpWindowUpdate(ExpProc* p)
{
    p->timer++;
    if (p->timer <= p->x3a) {
        p->x38 = lerpFloat(p->x3c, p->x3e, p->x3a, p->timer);
    }
    if (p->timer <= p->x44) {
        p->x40 = lerpFloat(p->x46, p->x48, p->x44, p->timer);
    }
    if (lbl_804CB5B8->getHeld() & 0xFFF0) {
        if (p->x3e != 100) {
            p->x38 = p->x3e;
            p->x40 = p->x48;
            p->timer = p->max;
        }
        procScriptGotoState(p, 10);
        return;
    }
    if (p->timer & 1) {
        soundSfxStart(0.0f, "SFX_SYS_EX_POINT1");
    }
    if (p->timer >= p->max) {
        nodeUnblock(p);
    }
}

void expWindowTimerClearB(ExpProc* p)
{
    p->timer = 0;
}

void expWindowFadeOutUpdate(ExpProc* p)
{
    p->timer++;
    p->alpha = lerpFloat(192.0f, 0.0f, 8.0f, p->timer);
    if (p->timer == 8) {
        nodeUnblock(p);
    }
}

void procExpWindowDtor(ExpProc* p)
{
    if (p->tex != NULL) {
        sheetHandleRelease(p->tex);
    }
    if (lbl_803C8E80.flags & 0x10) {
        SoundChan* c = soundBgmSlotGet((s8)p->x31);
        if (c != NULL && c->isPlaying()) {
            c->setVolume(1.0f, 1000.0f);
        }
    }
}

int procExpWindowSpawn(void* parent)
{
    if (!(lbl_803C8E80.flags & 0x400) && !(lbl_803C8E80.flags & 0x10000)) {
        return 0;
    }
    procChildSpawnByPriority(lbl_8038862C, parent);
    return 1;
}

int levelUpNodeCreateIfActive(void* parent)
{
    if (!BS_ShowExp()) {
        return 0;
    }
    levelUpNodeCreate(BS_GetPlayerUnit(), parent);
    return 1;
}

void levelUpFocusActiveUnit(ExpProc* p)
{
    if (mapVisualizeIsUnheld()) {
        BRealUnit* u = BS_GetPlayerUnit();
        if (u != NULL) {
            cursorMoveToUnit(u, 0);
        }
    } else {
        procScriptGotoState(p, 0);
    }
}

static inline BOOL BS_NeedResult(void)
{
    if (BS_ShowExp()) {
        return TRUE;
    }
    if (lbl_803C8E80.flags & 0x400) {
        return TRUE;
    }
    if (lbl_803C8E80.flags & 0x10000) {
        return TRUE;
    }
    return (lbl_803C8E80.flags & 0x10) != 0;
}

int procGrowSeqSpawn(void* parent)
{
    if (!BS_NeedResult()) {
        return 0;
    }
    procChildSpawnByPriority(lbl_803886A0, parent);
    return 1;
}

}
