#include "game/names.h"
#include "game/rB_8002E1C4/types.h"

extern char lbl_80379E78[0xc]; /* item name */
extern Item lbl_803CA800;
ItemData* itemRecordByName(const char* name); /* find item by id string */
void itemSlotInit(Item* it, ItemData* d);

Item* flutterItemSlotInit(void)
{
    itemSlotInit(&lbl_803CA800, itemRecordByName(lbl_80379E78));
    return &lbl_803CA800;
}
