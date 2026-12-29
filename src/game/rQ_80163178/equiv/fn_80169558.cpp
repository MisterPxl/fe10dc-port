#include "game/names.h"
/* aiRunStaffHandlers: functionally equal (renamed level per tools/check_regs.py; registers differ from the original).  */
/* aiRunStaffHandlers: near miss, registers only: u/a/b should be r25..r27 and the Inv walker r23; here the walker outranks the parameters. Sibling of aiRunStaffHandlerKind81 in fn_80165B48.cpp. */
/* AI: try staff skill actions, healing staves first by power (names guessed). */
#include "game/rQ_80163178/types.h"
#if TARGET_PC   /* a, b: 32-bit addresses of filter objects; the actions take host pointers */
#define FE10_HP(x) fe10_p32((u32)(x))
#else
#define FE10_HP(x) x
#endif
#pragma use_lmw_stmw on
#if TARGET_PC
struct Bf110 { u8 pad[0x110]; u16 : 4; u16 s : 3; u16 a : 9; };  /* host: Wii bit-field order (tools/port/bitfix.py) */
#else
struct Bf110 { u8 pad[0x110]; u16 a : 9; u16 s : 3; };
#endif
#if TARGET_PC
struct SkillAct { FE10_P32(char) name; FE10_P32(u8) item; FE10_P32(int(Unit*, int, void*, void*)) func; };   /* the actions take the filters as pointers */
#else
struct SkillAct { char* name; u8* item; int (*func)(Unit*, int, int, int); };
#endif
extern "C" {
extern SkillAct lbl_80387690[];
int unitCanUseStaffItem(Unit*, void*);
}
#if TARGET_PC
/* fn_8010F4F0.c: a campaign's staff is a copy */
extern "C" FE10_PROTO void *(*fe10_item_original)(void *);
#endif
static inline SkillAct* FindAct(Unit* u, u8* it) {
    if (unitCanUseStaffItem(u, it)) {
        SkillAct* e;
#if TARGET_PC
        if (fe10_item_original) it = (u8*)fe10_item_original(it);
#endif
        for (e = lbl_80387690; e->name; e++) {
            if (it == e->item && e->func) {
                return e;
            }
        }
    }
    return 0;
}
extern "C" {
u8 aiRunStaffHandlers(Unit* u, int a, int b) {
    if (((Bf110*)u)->s == 0) {
        /*P*/
        BOOL heal = 0;
        u8* it;
        s16 mh = 0;
        s16 mo = 0;
        int i;
        Inv* p = u->inv;
/*E*/
        for (i = 0; i < 7; i++, p++) {
            if (!p || !p->item) break;
            if (unitCanUseStaffItem(u, p->item)) {
                it = p->item;
                if ((u8)(it ? it[0x14] : 0x13) == 0x81) {
                    if ((it ? *(s16*)(it + 0x18) : 0) >= mh) goto F;
                    continue;
                } else {
                    if (heal) continue;
                    if ((it ? *(s16*)(it + 0x18) : 0) < mo) continue;
                }
                F:
                SkillAct* e = FindAct(u, it);
                if (e && e->func(u, i, FE10_HP(a), FE10_HP(b))) {
                    it = p->item;
                    if ((u8)(it ? it[0x14] : 0x13) == 0x81) {
                        mh = it ? *(s16*)(it + 0x18) : 0;
                        heal = 1;
                    } else {
                        mo = it ? *(s16*)(it + 0x18) : 0;
                    }
                }
            }
        }
    }
    return lbl_804183F0.done;
}
}
