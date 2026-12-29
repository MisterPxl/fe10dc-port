#include "game/names.h"
#include "game/rB_8002E1C4/actwin.h"

extern "C" {
void unitInfoCardItemListFlagsPanelDraw(MapUnit* u);

DRAW_FN(previewDispatchItemFlags, unitInfoCardItemListFlagsPanelDraw)
}
