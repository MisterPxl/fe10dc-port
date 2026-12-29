#include "game/names.h"
/* Manhattan distance between two units, 80126F34. */
#include "game/rH_80112B48/unit.h"
#pragma auto_inline off
extern "C" {
extern int skillTableHasName(void*, void*);
extern u8* itemSlotAttrsPtr(Inv*);
#define ABS(a) ((a) < 0 ? -(a) : (a))
u8 unitTileDistance(Unit* a, Unit* b) { return ABS(a->x - b->x) + ABS(a->y - b->y); }
}
