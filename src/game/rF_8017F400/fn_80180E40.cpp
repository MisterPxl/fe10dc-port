#include "game/names.h"
#include "game/rF_8017F400/types.h"

#pragma auto_inline off

extern "C" {

#if TARGET_PC
typedef struct TrackOwner {
    u8 pad[0x30];
    FE10_P32(Track) tracks; /* 0x30, new Track[8] */
} TrackOwner;
#else
typedef struct TrackOwner {
    u8 pad[0x30];
    Track* tracks; /* 0x30, new Track[8] */
} TrackOwner;
#endif

extern u8 lbl_80387CD0[];  /* process class descriptor for TrackOwner */
extern u8 lbl_803EC898[];  /* map data */
extern void* procFindByScript(void* cls);          /* find process instance by class */
#if TARGET_PC
extern FE10_PROTO void* procCreate(void* cls, p32arg); /* create process instance */
#else
extern void* procCreate(void* cls, int arg); /* create process instance */
#endif
extern void nodeTableDestroyByScript(void* cls);
extern f32 mapSurfaceHeightAt(f32 x, f32 y, void* map); /* terrain height at x,y */
extern void eventArrowPathAddPoint(Track* p, s32 key, const Vec& val);
extern void eventArrowStartExtend(Track* p, s32 x);
extern void moveArrowStartFadeOut(Track* p);
extern void eventArrowSetFocus(Track* t, u8 v);
extern void eventArrowSetColour(Track* t, const GXColor& c);
extern u32 lbl_804CB700;    /* skip / fast-forward flags */
extern u8 lbl_80387CF8[];   /* process class: EventArrowWait waiter */
extern void nodeUnblock(void* proc);            /* process: request delete */
extern void* eventParentGet(void);
extern void* spriteCreateActive(void* cls, void* parent); /* create process with parent */
typedef struct ScriptCtx {
    u8 pad[0x1C];
    u8 waiting; /* 0x1C */
} ScriptCtx;
extern ScriptCtx* scriptVmGetCurrent(void);
extern void scriptRegisterCommand(const char* name, void* func, int nargs); /* register script command */

static inline TrackOwner* GetTrackOwner(void)
{
    TrackOwner* o = (TrackOwner*)procFindByScript(lbl_80387CD0);
    if (o == NULL) {
        o = (TrackOwner*)procCreate(lbl_80387CD0, 3);
    }
    return o;
}

Track* eventArrowSlotAt(int idx)
{
    return &GetTrackOwner()->tracks[idx];
}

static inline BOOL Track_IsDone(Track* t)
{
    return t->unk10 >= t->unk18;
}

static inline BOOL AllTracksDone(TrackOwner* o)
{
    for (int i = 0; i < 8; i++) {
        Track* t = &o->tracks[i];
        if (!Track_IsDone(t)) {
            return FALSE;
        }
    }
    return TRUE;
}

/* any track still running? */
BOOL anyMoveArrowExtending(void)
{
    TrackOwner* o = (TrackOwner*)procFindByScript(lbl_80387CD0);
    if (o == NULL) {
        return FALSE;
    }
    if (AllTracksDone(o)) {
        return FALSE;
    }
    return TRUE;
}

void procEventArrowManagerKill(void)
{
    nodeTableDestroyByScript(lbl_80387CD0);
}

static inline Vec VecMake(f32 x, f32 y, f32 z)
{
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

/* add key at time ms (converted to frames) to track idx at tile (x, y), height z (<= -1000: terrain) */
BOOL eventArrowAppendPoint(int idx, int ms, int x, int y, int z)
{
    Track* t = eventArrowSlotAt(idx);
    if (z <= -1000) {
        z = mapSurfaceHeightAt(0.5f + x, 0.5f + y, lbl_803EC898) - 1.0f;
    }
    eventArrowPathAddPoint(t, ms / 16.666666f, VecMake(0.5f + x, 0.5f + y, z));
    return TRUE;
}

BOOL scriptEventArrowStart(int idx, int ms)
{
    eventArrowStartExtend(eventArrowSlotAt(idx), ms / 16.666666f);
    return TRUE;
}

BOOL scriptEventArrowStartFadeOut(int idx)
{
    moveArrowStartFadeOut(eventArrowSlotAt(idx));
    return TRUE;
}

BOOL scriptEventArrowKillManager(void)
{
    procEventArrowManagerKill();
    return TRUE;
}

BOOL scriptEventArrowFocus(int idx, int flag)
{
    eventArrowSetFocus(eventArrowSlotAt(idx), flag != 0);
    return TRUE;
}

static inline GXColor ColorMake(u8 r, u8 g, u8 b, u8 a)
{
    GXColor c;
    c.r = r;
    c.g = g;
    c.b = b;
    c.a = a;
    return c;
}

BOOL scriptEventArrowColor(int idx, u8 r, u8 g, u8 b, u8 a)
{
    Track* t = eventArrowSlotAt(idx);
    eventArrowSetColour(t, ColorMake(r, g, b, a));
    return TRUE;
}

/* waiter process update: dies when all arrows done */
void procEventArrowWaitUpdate(void* proc)
{
    if (lbl_804CB700 & 0x8001) {
        nodeUnblock(proc);
    } else if (!anyMoveArrowExtending()) {
        nodeUnblock(proc);
    }
}

/* EventArrowWait */
BOOL scriptEventArrowWait(void)
{
    if (lbl_804CB700 & 0x8001) {
        return FALSE;
    }
    if (anyMoveArrowExtending()) {
        spriteCreateActive(lbl_80387CF8, eventParentGet());
        ScriptCtx* ctx = scriptVmGetCurrent();
        ctx->waiting = 1;
    }
    return TRUE;
}

/* this TU's pooled .rodata strings (@stringBase); referenced through the
   symbols.txt label because the checker resolves "@stringBase0" to another TU */
extern const char lbl_8036B654[];

/* register EventArrow script commands */
void scriptEventArrowRegister(void)
{
    scriptRegisterCommand(lbl_8036B654 /* "EventArrowAppend" */, (void*)eventArrowAppendPoint, 5);
    scriptRegisterCommand(lbl_8036B654 + 0x11 /* "EventArrowStart" */, (void*)scriptEventArrowStart, 2);
    scriptRegisterCommand(lbl_8036B654 + 0x21 /* "EventArrowFocus" */, (void*)scriptEventArrowFocus, 2);
    scriptRegisterCommand(lbl_8036B654 + 0x31 /* "EventArrowColor" */, (void*)scriptEventArrowColor, 5);
    scriptRegisterCommand(lbl_8036B654 + 0x41 /* "EventArrowFadeOut" */, (void*)scriptEventArrowStartFadeOut, 1);
    scriptRegisterCommand(lbl_8036B654 + 0x53 /* "EventArrowWait" */, (void*)scriptEventArrowWait, 0);
    scriptRegisterCommand(lbl_8036B654 + 0x62 /* "EventArrowDelete" */, (void*)scriptEventArrowKillManager, 0);
}

}
