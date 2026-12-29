#include "game/names.h"
/* tradeItemNotice: 8 of 75 words differ when key is a local (same r30/r29 swap as getItemPlayerNotice).
 * Shares the header of fn_80031984.c.
/* "traded item" popup */
void tradeItemNotice(Item* it, void* a, BUnit* u)
{
    const char* key = lbl_80361390 + 0x83;
    char buf[0x80];
    switch (saveSystemBlockAddress()->lang) {
    case 1:
        fn_80290D04(buf, 0x80, lbl_80361390 + 0x1c, itemSlotNameArticle(it, 0), itemSlotNameText(it), (u8)item_index(it) + 0x80);
        break;
    default:
        fn_80290D04(buf, 0x80, lbl_80361390 + 0x27, (u8)item_index(it) + 0x80, itemSlotNameText(it));
        break;
    }
    messageArgSetString(0, buf);
    procReportSpawn(messageTextResolveFormatted(key, skillTableHasName(u->x12c, lbl_804CA4DC)), 0, a, 0);
}
*/
