#include "game/names.h"
#if TARGET_PC
#include "fe10/panel_replay.h"
#endif
/* noticePopupUpdate: tween update (round 19, exact). The interpolate helper takes the mode first:
   easeValue(u8 mode, f32 from, f32 to, f32 t, f32 dur); that gives the mode load before from/to. */
#include "game/rB_8002E1C4/types.h"

/* skill ids (pointers in .sdata) */
extern void* lbl_804CA5E4;
extern void* lbl_804CA5E8;
extern void* lbl_804CA5EC;
extern void* lbl_804CA5F0;
extern void* lbl_804CA5F4;
extern void* lbl_804CA5F8;
extern void* lbl_804CA5FC;
extern void* lbl_804CA600;
extern void* lbl_804CA604;
extern void* lbl_804CA608;
extern void* lbl_804CA60C;
extern void* lbl_804CA610;
extern void* lbl_804CA614;
extern void* lbl_804CA618;
extern void* lbl_804CA61C;
extern void* lbl_804CA620;
extern void* lbl_804CA624;
extern void* lbl_804CA628;
extern void* lbl_804CA634;
extern void* lbl_804CA638;
extern void* lbl_804CA640;
extern void* lbl_804CA644;
extern void* lbl_804CA648;
extern void* lbl_804CA64C;
extern void* lbl_804CA5DC;
extern void* lbl_804CA670;
extern void* lbl_804CA674;
extern void* lbl_804CA680;
extern void* lbl_804CA684;
extern void* lbl_804CA688;
extern void* lbl_804CA68C;
extern void* lbl_804CA690;
extern void* lbl_804CA694;
extern void* lbl_804CA698;
extern void* lbl_804CA6E0;
extern void* lbl_804CA6E4;
extern void* lbl_804CA6E8;
extern void* lbl_804CA6EC;

int skillTableHasName(void* skills, void* sid);  /* SkillList::has */
void skillTableRemoveByName(void* skills, void* sid); /* SkillList::remove */
void skillTableCompact(void* skills);
void battleUnitWeaponStateReset(BUnit* p);

#define REMOVE_SKILL(sid) \
    if (skillTableHasName(p->x12c, sid)) { \
        skillTableRemoveByName(p->x12c, sid); \
        removed = 1; \
    }

int unitSkillsNullify(BUnit* p);

int unitSkillsNullifyPartial(BUnit* p);


s16 unitEffectiveMaxHp(BUnit* p);
void battleStatsHpSnapshot(BUnit* p);

void battleSequenceHookNop(void);


extern BattleState lbl_803C8E80;
extern Item lbl_803EC368;
ItemData* itemSlotAttrsPtr(Item* it);
int eventStateIsBattle(void);
int itemFlagsHaveRangeBits(ItemData* d);
void eventPushValue(void* obj, int id, int arg);

static inline Item* bunit_weapon(BUnit* u)
{
    if (u->x47c <= 0) return &lbl_803EC368;
    if (u->x47d != 0) return &lbl_803EC368;
    return &u->item;
}
void battleWeaponUseDecrement(BUnit* p, void* anim, int flag);


/* use up n durability points */
#pragma use_lmw_stmw on

void battleWeaponUseDecrementRepeat(BUnit* p, void* anim, int n, int flag);


#pragma use_lmw_stmw reset

void battleWeaponDisable(BUnit* p, void* anim, int flag);

Item* battleUnitWeaponSlotPtr(BUnit* p);

Item* battleUnitUsableWeaponSlotOrDefault(BUnit* p);

Item* battleUnitSecondSlotPtr(BUnit* p);


extern void* lbl_804CA5A0;
extern void* lbl_804CA4E8;
extern void* lbl_804CA4EC;
int battleUnitIsUnarmedBeorc(BUnit* p);

int unitHpIsZero(BUnit* p);


typedef struct Faction { u8 pad[8]; u8 x8; } Faction;
int unitGetTransformGauge(BUnit* p);
void unitTransformGaugeAdvance(BUnit* p, u8 v);
void unitSetTransformGauge(BUnit* p, int v);
int clampStepWithin(int a, int b, int c);
void battleTransformGaugeAdvance(BUnit* p);

void battleTransformGaugeChange(BUnit* p, s8 d);


/* colour/fog tween helper (screen effect) */
typedef struct Tween {
    u8 pad0[0x28];
    s16 x28;
    u8 pad2a[0x30 - 0x2a];
    f32 cur[3];      /* 0x30 */
    u8 x3c;
    u8 pad3d[3];
    f32 from[3];     /* 0x40 */
    f32 to[3];       /* 0x4c */
    u8 t;            /* 0x58 */
    u8 dur;          /* 0x59 */
    u8 mode;         /* 0x5a */
    u8 x5b;
    u8 x5c[0x8b - 0x5c];
    u8 x8b;
} Tween;

f32 easeValue(u8 mode, f32 from, f32 to, f32 t, f32 dur); /* interpolate */
int mapVisualizeIsUnheld(void);
void queuedMessageDraw(int a, int b, u8 c, u8 d, u8 e, u8* f);
void gfxResetState(void);
void noticePopupSlideOutStart(Tween* w);


/* stack of on-screen popup messages (Tween objects with a text at 0x5c) */
extern Tween* lbl_803CA6E0[16];
extern int lbl_804CB180;
extern u8 lbl_80379448[];
int fn_80291188(const char* a, const char* b); /* strcmp */
char* strcpy(char* d, const char* s);
#if TARGET_PC
FE10_PROTO Tween* procCreate(void* pool, void *);
#else
Tween* procCreate(void* pool, int a);
#endif
void nodeUnblock(Tween* w);
void noticePopupAdd(const char* s, u8 flag, int y, u32 side);

void noticePopupPopNewest(void);

void noticePopupPopAll(void);

void noticePopupsDismissAll(void);


void nodeTableDestroyByScript(void* pool);
void noticePopupKillAll(void);


/* ---- from build/tmp/r19hpbs/frag_f28.c ---- */
void noticePopupUpdate(Tween* w)
{
    if (w->t <= w->dur) {
        w->cur[0] = easeValue(w->mode, w->from[0], w->to[0], w->t, w->dur);
        w->cur[1] = easeValue(w->mode, w->from[1], w->to[1], w->t, w->dur);
        w->cur[2] = easeValue(0, w->from[2], w->to[2], w->t, w->dur);
        w->t++;
    }
    if (w->x5b != 0 || mapVisualizeIsUnheld() != 0) {
#if TARGET_PC
    fe10_menu_begin(w, w->x5c, FE10_NOTICE);
#endif
        queuedMessageDraw(w->cur[0], w->cur[1], w->cur[2], w->x8b, w->x3c, w->x5c);
        gfxResetState();
#if TARGET_PC
    fe10_menu_end();
#endif
    }
}