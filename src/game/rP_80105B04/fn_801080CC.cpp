#include "game/names.h"
/* Round 23 (r23b), exact: skillRowDrawEntry. From equiv/fn_801080CC.cpp with the highlight flag `hl` typed u8 (was u32):
   that moves it from r28 to the original r26 (found by a local/parameter type search). */
/* skillRowDrawEntry: skill list row. Level: regs (the recomputed highlight flag sits
   in r28 here, r26 in the original; 2 words). From wip/fn_801080CC.cpp with the
   capacity test written as the original has it: `a = lv <= have;` inside the
   `if (a)` and `hl = a != 0;` after it (the draft set hl inside the if, which
   needed a narrowing at the call). Also holds the matched itemRowDrawEntry. */
#include "game/rP_80105B04/slot.h"

#if TARGET_PC   /* "BioParam"/"BioData" are file data: big-endian floats */
struct BioParam { FE10_BEF32 v; u8 b[8]; };
#else
struct BioParam { f32 v; u8 b[8]; };
#endif
struct Out7 { s8 v[7]; };
extern "C" {
extern char lbl_80367F28[];
extern char lbl_80367F40[];
extern void* lbl_804CA6CC;
extern void* lbl_804CA6D0;
extern u8 lbl_803CAB38[];
void* residentDataFindByName(const char* name);
int skillTableHasName(void* skills, void* id);
void gfxStateBegin();
#if TARGET_PC
FE10_PROTO void gfxStateLoadTexture(p32arg, int b);
#else
void gfxStateLoadTexture(int a, int b);
#endif
void gfxStateEnd();
void textDrawFormattedSimple(s16 x, s16 y, u8 c, const char* fmt, ...);
int fn_80290DDC(char* buf, const char* fmt, ...);
int textWidthEscaped(const char* s, int n, f32 k);
int gameDataMoneyGet(void* game);
int itemSlotSellPrice(Slot* s);
char* strcpy(char* a, const char* b);

static inline void Tab(f32* out, f32 k) {
    BioParam* p = (BioParam*)residentDataFindByName(lbl_80367F28);
    out[0] = p[0].v * k;
    out[1] = p[1].v * k;
    out[2] = p[2].v * k;
    out[3] = p[3].v * k;
    out[4] = p[4].v * k;
}

#pragma use_lmw_stmw on
void itemRowDrawEntry(Slot* s, int a, int x, int y, int icon, char* nums);
static inline BOOL Flag(Slot* s) {
    BOOL r = 1;
    if ((*itemSlotAttrsPtr(s) & 0x0100000000000000ULL) == 0 && s->f04 == 0) r = 0;
    return r;
}

#pragma use_lmw_stmw on

char* skillGetName(ItemD*);
int unitSkillCapacityMax(void*);
int skillTableCapacityUsed(void*);
struct FD { u8 pad[0x1E]; u8 x1e; u8 x1f; };
struct UU { u8 pad[0x12C]; u8 skills[1]; };
#pragma use_lmw_stmw on
static inline u8 Lv(Slot* s) { return s->f02 ? 0 : ((FD*)s->item)->x1e; }
static inline u8 Lv2(Slot* s) { return (*((u8*)s + 5) & 2) ? 0 : ((FD*)s->item)->x1e; }
void skillRowDrawEntry(Slot* s, int a, int x, int y, UU* u) {
    u8 hl;
    u8 k;
    if (s->item == 0) return;
    if (s->f01) ICONS->v4(x - 0x18, y + 2, 0x59);
    hl = a != 0;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    textDrawFormattedSimple(x + 0x23, y + 2, hl, lbl_80367F40, skillGetName(s->item));
    if (Lv(s) && u == 0) {
        textDrawFormattedSimple(x + 0xB6, y + 2, hl, lbl_80367F40 + 0xC, Lv(s));
    }
    k = ((FD*)s->item)->x1f;
    if (k) ICONS2->v4(x, y, k);
    if (u && Lv(s)) {
        if (a) {
            int have;
            int lv = Lv(s);
            have = unitSkillCapacityMax(u) - skillTableCapacityUsed(u->skills);
            if (have < 0) have = 0;
            a = lv <= have;
        }
        hl = a != 0;
        gfxStateBegin();
        gfxStateLoadTexture(0, 0x13);
        gfxStateEnd();
        textDrawFormattedSimple(x + 0xB6, y + 2, hl, lbl_80367F40 + 0xC, Lv2(s));
    }
}
}
