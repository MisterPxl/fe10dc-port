#include "game/names.h"
/* NOT MATCHING, not compiled. unitLevelForExpCalc: 2 words: add operand order. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
extern s16 difficultyExpLevelBonusUpper(void);
extern s16 difficultyExpLevelBonusLower(void);
extern void* lbl_804CA4E8; extern void* lbl_804CA4E4; extern void* lbl_804CA4E0;
#define BB(f,k) r = (int)f() + r + k;
u8 unitLevelForExpCalc(Unit* u) {
    int r = u->gauge;
    if (skillTableHasName(u->skills, lbl_804CA4E8)) {
        s8 v = u->gauge;
        if (v >= 30) {
            r += difficultyExpLevelBonusUpper();
        } else {
            BOOL m = 0;
            if (v >= 15 && v < 30) {
                m = 1;
            }
            if (m) {
                r += difficultyExpLevelBonusLower();
            }
        }
    } else if (skillTableHasName(u->skills, lbl_804CA4E4)) {
        BB(difficultyExpLevelBonusUpper, 0x28)
    } else if (skillTableHasName(u->skills, lbl_804CA4E0)) {
        BB(difficultyExpLevelBonusLower, 0x14)
    }
    if (r > 0xff) {
        r = 0xff;
    }
    if (r < 0) {
        r = 0;
    }
    return r;
}
}
