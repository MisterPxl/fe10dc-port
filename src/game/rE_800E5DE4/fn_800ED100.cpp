#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma auto_inline off
#pragma use_lmw_stmw on
typedef struct BSeq { u8 b0; u8 b1; s16 kind; } BSeq;
#if TARGET_PC
typedef struct Ctl { u8 pad[4]; s16 h4; u8 pad6[2]; s16 h8; u8 padA[0xE]; u32 flags; u8 pad1C[0x7C]; FE10_P32(void) v98; FE10_P32(void) v9C; FE10_P32(void) vA0; } Ctl;
#else
typedef struct Ctl { u8 pad[4]; s16 h4; u8 pad6[2]; s16 h8; u8 padA[0xE]; u32 flags; u8 pad1C[0x7C]; void* v98; void* v9C; void* vA0; } Ctl;
#endif
#if TARGET_PC
typedef struct Cmd { u8 pad[0x30]; FE10_P32(Ctl) ctl; } Cmd;
#else
typedef struct Cmd { u8 pad[0x30]; Ctl* ctl; } Cmd;
#endif
#if TARGET_PC
typedef struct BtlProc {
    u8 pad[0x30];
    FE10_P32(BSeq) seq;    FE10_P32(Handle) h1;   FE10_P32(Handle) h2;   /* 0x38 */
} BtlProc;
#else
typedef struct BtlProc {
    u8 pad[0x30];
    BSeq* seq;    /* 0x30 */
    Handle* h1;   /* 0x34 */
    Handle* h2;   /* 0x38 */
} BtlProc;
#endif
extern "C" {
#if TARGET_PC
extern FE10_PROTO char ** fighterWeaponSlot(Handle*);
extern FE10_PROTO char* itemEffectRecordAt(p32arg, int);
#else
extern int fighterWeaponSlot(Handle*);
extern char* itemEffectRecordAt(int, int);
#endif
extern Cmd* effectNodeCreateByName(char*, BtlProc*);
extern void muEffectIdClear(int);
extern void effectSetSlotAlt(Cmd*, int, void*);
extern void effectSetSlot(Cmd*, int, int);
extern void unitModelSetFlag8(void*, int);
extern void battleSeqAimToBoneStep(void* c);
extern void battleSeqWeaponEffectStep(void* c);
extern void battleSeqSkillEffectEnd(void* c);
static inline void* Act(Handle* h) { return h->obj ? h->obj->actor : 0; }
void battleSeqWeaponEffectSpawn(BtlProc* p) {
/*P*/
    void* a;
    void* b;
    s16 kind;
    u8 b1;
    Cmd* c;
/*E*/
    a = Act(p->h1);
    b = Act(p->h2);
    c = effectNodeCreateByName(itemEffectRecordAt(fighterWeaponSlot(p->h1), 1), p);
    if (c) {
        muEffectIdClear(1);
        kind = p->seq->kind;
        b1 = p->seq->b1;
        c->ctl->h8 = 500;
        c->ctl->v98 = battleSeqAimToBoneStep;
        c->ctl->v9C = battleSeqWeaponEffectStep;
        c->ctl->vA0 = battleSeqSkillEffectEnd;
        c->ctl->flags |= 0x200;
        c->ctl->h4 = 1;
        effectSetSlotAlt(c, 0, p);
        effectSetSlotAlt(c, 1, a);
        effectSetSlotAlt(c, 2, b);
        effectSetSlot(c, 3, kind);
        effectSetSlot(c, 4, b1);
        unitModelSetFlag8(a, 1);
    }
}
}
