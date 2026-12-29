#include "game/names.h"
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
void itemRowDrawEntry(Slot* s, int a, int x, int y, int icon, char* nums) {
    int c2;
    u32 hl = a != 0;
    u32 c;
    c2 = 0;
    if (a) c2 = 0xC;
    c = hl;
    if (hl == 1) {
        if (s->f20) c = 4;
        if (s->f10) c = 0x40;
    }
    if (s->f40) c = 3;
    gfxStateBegin();
    gfxStateLoadTexture(0, 0x13);
    gfxStateEnd();
    textDrawFormattedSimple(x + 0x18, y, c, lbl_80367F40, itemSlotNameText(s));
    if ((*itemSlotAttrsPtr(s) & 0x0001000000000040ULL) == 0 && !s->f10 && nums) {
        textDrawFormattedSimple(x + 0xA8, y, hl, (nums = lbl_80367F40) + 5, s->uses);
        textDrawFormattedSimple(x + 0xCB, y, c2, nums + 0xC, s->item ? s->item->maxUses : 0);
    }
    if (icon) {
        ICONS->v4(x, y, (u8)(s->item ? s->item->icon : 0) + 0x81);
    }
}



static inline int PriceCol(Slot* s, int a, f32 k) {
    int c = 0;
    int price;
    if (a) c = 0x20;
    price = (int)(k * (f32)itemSlotTotalPrice(s));
    if (gameDataMoneyGet(lbl_803CAB38) < price) c = 0;
    return c;
}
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
    c = PriceCol(s, a, k);
    textDrawFormattedSimple(x + (0x12C - w), y, (u8)c, buf);
    itemRowDrawEntry(s, a, x, y, 1, (char*)1);
}
void itemRowDrawWithPrice(Slot* s, int a, int x, int y) {
    char buf[0x10];
    BOOL r;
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
    textDrawFormattedSimple(x + (0x12C - (s16)textWidthEscaped(buf, -1, 1.0f)), y, HlCol(a), buf);
    itemRowDrawEntry(s, a, x, y, 1, (char*)1);
}
}
