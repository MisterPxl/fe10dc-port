#include "game/names.h"
/* NEAR MISS: 8 of 75 words, the item index wants r28 and the key r30 (shape shared with 800315F8,
 * 80031728, 80031854 and 800319F8). Local copies, inline layouts and declaration hill-climbing did not help. */
#include "game/rB_8002E1C4/types.h"
#pragma use_lmw_stmw on
extern const char lbl_80361390[0x200];
extern void* lbl_804CA4DC;
typedef struct SysInfo { u8 pad[0x1bc8]; s8 lang; } SysInfo;
SysInfo* saveSystemBlockAddress(void);
const char* itemSlotNameText(Item* it);          /* item name */
const char* itemSlotNameArticle(Item* it, int a);   /* item article/prefix */
int fn_80290D04(char* buf, int n, const char* fmt, ...); /* snprintf */
void messageArgSetString(int idx, const char* s);    /* set message argument */
int skillTableHasName(void* skills, void* sid);
const char* messageTextResolveFormatted(const char* key, int a);
void procReportSpawn(const char* msg, const char* sfx, void* a, int b);
static inline u16 item_index(Item* it)
{
    return it->data ? it->data->x16 : 0;
}
void getItemPlayerNotice(Item* it, void* a, BUnit* u)
{
    char buf[0x80];
    const char* sfx;
    const char* key;

    sfx = lbl_80361390;
    key = lbl_80361390 + 0x11;
    switch (saveSystemBlockAddress()->lang) {
    case 1:
        fn_80290D04(buf, 0x80, lbl_80361390 + 0x1c, itemSlotNameArticle(it, 0), itemSlotNameText(it), (u8)item_index(it) + 0x80);
        break;
    default:
        fn_80290D04(buf, 0x80, lbl_80361390 + 0x27, (u8)item_index(it) + 0x80, itemSlotNameText(it));
        break;
    }
    messageArgSetString(0, buf);
    procReportSpawn(messageTextResolveFormatted(key, skillTableHasName(u->x12c, lbl_804CA4DC)), sfx, a, 0);
}
