#include "game/names.h"
/* Shop list row with a price column: the price, or the "--" text when the
   item cannot be sold (names guessed). Round 21, exact: the x and y arguments
   go through two s16 locals before the colour is chosen. */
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

static inline BOOL Flag14(Slot* s) {
    BOOL r = 1;
    if ((*itemSlotAttrsPtr(s) & 0x0002000000000000ULL) == 0 && s->f10 == 0) r = 0;
    return r;
}



static inline int HlCol2(int a) { int c = 0; if (a) c = 0x20; return c; }
static inline u8 HlCol(int a) { u8 c = 0; if (a) c = 0x20; return c; }
void itemRowDrawWithPrice(Slot* s, int a, int x, int y) {
    char buf[0x10];
    BOOL r;
    s16 w;
    int c;
    if (s->item == 0) return;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    r = 1;
    if ((*itemSlotAttrsPtr(s) & 0x0002000000000000ULL) == 0 && s->f10 == 0) r = 0;
    if (r) {
        strcpy(buf, lbl_80367F40 + 0x17);
    } else {
        fn_80290DDC(buf, lbl_80367F40 + 0x12, itemSlotSellPrice(s));
    }
    {
    s16 px = x + (0x12C - (s16)textWidthEscaped(buf, -1, 1.0f));
    s16 py = y;
    c = 0;
    if (a) c = 0x20;
    textDrawFormattedSimple(px, py, c, buf);
    }
    itemRowDrawEntry(s, a, x, y, 1, (char*)1);
}
}
