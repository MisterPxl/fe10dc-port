#include "game/names.h"
/* Round 21 draft of itemRowDrawScrolling (shop row with the price scaled by k), level
   `other`: complete and self-contained, 88 instructions as the original, right
   registers. One instruction differs: the colour argument of textDrawFormattedSimple is
   passed with `clrlwi r5,r29,24` in the original and with `mr r5,r29` here
   (the compiler knows the value is 0 or 0x20 and drops the narrowing), and it
   is scheduled one slot later. u8/int colour, u8/int parameter, an inline
   returning the colour and an explicit cast all give `mr`. Same behaviour. */
#include "game/rP_80105B04/slot.h"

struct BioParam { f32 v; u8 b[8]; };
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
void gfxStateLoadTexture(int a, int b);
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



static inline int PriceCol(Slot* s, int a, f32 k) {
    int c = 0;
    int price;
    if (a) c = 0x20;
    price = (int)(k * (f32)itemSlotTotalPrice(s));
    if (gameDataMoneyGet(lbl_803CAB38) < price) c = 0;
    return c;
}
static inline int HlCol2(int a) { int c = 0; if (a) c = 0x20; return c; }
static inline u8 HlCol(int a) { u8 c = 0; if (a) c = 0x20; return c; }
void itemRowDrawScrolling(Slot* s, int a, int x, int y, f32 k) {
    char buf[0x10];
    int price;
    s16 w;
    int c;
    if (s->item == 0) return;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    fn_80290DDC(buf, lbl_80367F40 + 0x12, (int)(k * (f32)itemSlotTotalPrice(s)));
    w = textWidthEscaped(buf, -1, 1.0f);
    c = 0;
    if (a) c = 0x20;
    price = (int)(k * (f32)itemSlotTotalPrice(s));
    if (gameDataMoneyGet(lbl_803CAB38) < price) c = 0;
    textDrawFormattedSimple(x + (0x12C - w), y, (u8)c, buf);
    itemRowDrawEntry(s, a, x, y, 1, (char*)1);
}
}
