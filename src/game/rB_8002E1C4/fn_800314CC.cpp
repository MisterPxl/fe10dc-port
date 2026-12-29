#include "game/names.h"
#include "game/rE_800E5DE4/types.h"
#pragma use_lmw_stmw on
#pragma inline_max_size(4000)
extern const char lbl_80361390[0x200];
extern void* lbl_804CA4DC;
typedef struct SysInfo { u8 pad[0x1bc8]; s8 lang; } SysInfo;
struct ItemD { u8 pad[0x16]; u16 x16; };
#if TARGET_PC
struct Item { FE10_P32(ItemD) data; };
#else
struct Item { ItemD* data; };
#endif
struct BU { u8 pad[0x12c]; u8 x12c[4]; };
extern "C" {
SysInfo* saveSystemBlockAddress(void);
const char* itemSlotNameText(Item* it);
const char* itemSlotNameArticle(Item* it, int a);
int fn_80290D04(char* buf, int n, const char* fmt, ...);
void messageArgSetString(int idx, const char* s);
int skillTableHasName(void* skills, void* sid);
const char* messageTextResolveFormatted(const char* key, int a);
#if TARGET_PC
FE10_PROTO void procReportSpawn(const char* msg, ptr32<const void>, void* a, int b);
#else
void procReportSpawn(const char* msg, const char* sfx, void* a, int b);
#endif
static inline u16 item_index(Item* it) {
    return it->data ? it->data->x16 : 0;
}
#define FAM(body, name, SFXDECL, SFXINIT, KEY, SFXARG, LAST) \
static inline void body(Item* it, void* a, BU* u, u16& ix) { \
    SFXDECL \
    const char* key; \
    const char* nm; \
    char buf[0x80]; \
    SFXINIT \
    key = KEY; \
    switch (saveSystemBlockAddress()->lang) { \
    case 1: \
        ix = item_index(it); \
        nm = itemSlotNameText(it); \
        fn_80290D04(buf, 0x80, lbl_80361390 + 0x1c, itemSlotNameArticle(it, 0), nm, (u8)ix + 0x80); \
        break; \
    default: \
        ix = item_index(it); \
        fn_80290D04(buf, 0x80, lbl_80361390 + 0x27, (u8)ix + 0x80, itemSlotNameText(it)); \
        break; \
    } \
    messageArgSetString(0, buf); \
    procReportSpawn(messageTextResolveFormatted(key, skillTableHasName(u->x12c, lbl_804CA4DC)), SFXARG, a, LAST); \
} \
void name(Item* it, void* a, BU* u) { u16 ix; body(it, a, u, ix); }
#define SD const char* sfx;
FAM(b1, getItemPlayerNotice, SD, sfx = lbl_80361390;, sfx + 0x11, sfx, 0)
FAM(b2, getItemEnemyNotice, SD, sfx = lbl_80361390 + 0x30;, lbl_80361390 + 0x42, sfx, 1)
FAM(b3, stealItemPlayerNotice, SD, sfx = lbl_80361390;, sfx + 0x4d, sfx, 0)
FAM(b4, stealItemEnemyNotice, SD, sfx = lbl_80361390 + 0x30;, lbl_80361390 + 0x58, sfx, 1)
FAM(b5, tradeItemNotice, , , lbl_80361390 + 0x83, 0, 0)
}
