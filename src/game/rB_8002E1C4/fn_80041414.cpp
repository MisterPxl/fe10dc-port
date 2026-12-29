#include "game/names.h"
#include "game/rB_8002E1C4/actwin.h"

extern "C" {
void unitInfoCardHpOnlyPanelDraw(MapUnit* u);

TILE_FN(previewFriendlyArrowSpawnSlot0CMarkInit)
DRAW_FN(previewDispatchC, unitInfoCardHpOnlyPanelDraw)
}
