#include "game/names.h"
/* Bonus experience tally (names guessed): a list of up to eight named awards
   gathered at the end of a chapter.
   Level: sched. Same instructions; in the block after the first call the
   original stores `base` right after `li r0,0` and finishes the handler
   address (`addi r4,r4,achievementScriptRunIfKnown@l`) one slot later, ours the other way
   round. No dependency between the moved lines; symcheck --anon: 18 blocks,
   0 differ. */
#include "game/rJ_800799AC/types.h"

extern "C" {
int gameDataBonusExpGetInt(void* save);
void scriptNodesCountKindWhere(int cmd, void* handler);
const char* messageTextResolve(const char* id);
char* strcpy(char*, const char*);
void gameDataBonusExpAdd(void* save, f32 v);
int achievementScriptRunIfKnown(void*);
extern char lbl_803631E0[];
}

struct Save {
    u8 pad[0xba];
    s16 xba;
    int xbc;
};
extern "C" Save lbl_803CAB38;

struct Tally {
    char names[8][0x20]; /* 0x000 */
    int vals[8];         /* 0x100 */
    int seen;            /* 0x120 */
    int n;               /* 0x124 */
    int base;            /* 0x128 */

    void add(const char* name, int v) {
        strcpy(names[n], name);
        vals[n] = v;
        n++;
        seen++;
    }
    int sum() {
        int s = 0;
        int i;
        for (i = 0; i < n; i++) {
            s += vals[i];
        }
        return s;
    }
};
extern "C" Tally lbl_803E4EF8;
extern "C" Tally* lbl_804CB608;

extern "C" {
void achievementListBuild(void) {
    int total;
    Tally* t = &lbl_803E4EF8;
    t->base = gameDataBonusExpGetInt(&lbl_803CAB38);
    t->n = 0;
    t->seen = 0;
    lbl_804CB608 = t;
    scriptNodesCountKindWhere(0xc, achievementScriptRunIfKnown);
    if (lbl_803CAB38.xba != 0) {
        strcpy(t->names[t->n], messageTextResolve(lbl_803631E0));
        t->vals[t->n] = lbl_803CAB38.xba;
        t->n++;
        t->seen++;
    }
    total = t->sum();
    lbl_803CAB38.xbc = total;
    gameDataBonusExpAdd(&lbl_803CAB38, total);
}
}
