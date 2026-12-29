#include "game/names.h"
#include "game/rB_8002E1C4/actwin.h"

extern "C" {
void unitInfoCardBiorhythmPanelDraw(MapUnit* u);

TILE_FN(previewHostileTwoFlagSlot0CMarkInit)
DRAW8_FN(previewFriendlyArrowSpawnSlot2CFrameDraw, unitInfoCardBiorhythmPanelDraw)
}
