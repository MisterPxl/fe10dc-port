#include "game/names.h"
/* procMuBumpReturnInit (round 18): NOT at regs level (class other). Same 79 instructions; the stores to 0x50..0x5C and the
   sth to 0x64 are scheduled in a different order (float register choice differs with it). All 30 statement orders tried.
   Functionally the same code. PA() is the inline of fn_800FD7F0.cpp with animation mode 8. */
/* procMuBumpReturnInit: start of a straight-line unit move (when not already set up): remember the start position,
   take the centre of the target tile as the goal, compute the step count from the speed and play the walk animation. */
#include "game/rE_800E5DE4/mapunit.h"
#pragma auto_inline off
#if TARGET_PC
typedef struct Mv2 {
    u8 pad0[0x30];
    FE10_P32(MapUnit) unit;  /* 0x30 */
    u8 pad34[6];
    s16 tx;         /* 0x3A */
    s16 ty;         /* 0x3C */
    u8 pad3E[6];
    f32 z;          /* 0x44 */
    Vec from;       /* 0x48 */
    Vec to;         /* 0x54 */
    f32 slow;       /* 0x60 */
    s16 t;          /* 0x64 */
    s16 n;          /* 0x66 */
    s16 speed;      /* 0x68 */
    u8 b6A;
    u8 ready;       /* 0x6B */
} Mv2;
#else
typedef struct Mv2 {
    u8 pad0[0x30];
    MapUnit* unit;  /* 0x30 */
    u8 pad34[6];
    s16 tx;         /* 0x3A */
    s16 ty;         /* 0x3C */
    u8 pad3E[6];
    f32 z;          /* 0x44 */
    Vec from;       /* 0x48 */
    Vec to;         /* 0x54 */
    f32 slow;       /* 0x60 */
    s16 t;          /* 0x64 */
    s16 n;          /* 0x66 */
    s16 speed;      /* 0x68 */
    u8 b6A;
    u8 ready;       /* 0x6B */
} Mv2;
#endif
extern "C" {
extern u8 lbl_80367D50[];
extern int animModeIndexByName(char*);
#if TARGET_PC
extern FE10_PROTO void unitAnimRecordStart(MapUnit*, int, int, int, p32arg);
#else
extern void unitAnimRecordStart(MapUnit*, int, int, int, int);
#endif
static inline void PA(MapUnit* u, char* name) {
    unitAnimRecordStart(u, animModeIndexByName(name), 8, 0x20, 0);
}
void procMuBumpReturnInit(Mv2* p) {
    if (p->ready == 0) {
        int n;
        MapUnit* u = p->unit;
        p->from.x = u->x;
        p->from.y = u->y;
        p->from.z = u->z;
        p->to.x = 0.5f + (f32)p->tx;
        p->to.y = 0.5f + (f32)p->ty;
        p->to.z = p->z;
        p->t = 0;
        n = (int)((f32)(int)((f32)p->speed / 16.666666f) * (1.0f - p->slow));
        if (n < 4) n = 4;
        p->n = n + 1;
        PA(p->unit, (char*)lbl_80367D50 + 5);
    }
}
}
