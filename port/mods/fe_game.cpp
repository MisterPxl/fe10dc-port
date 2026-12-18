// fe10.game: chapter, turn and phase (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"

namespace fe10::fe {
namespace {
void game_state(Fe10GameState* out) {
    if (!out) return;
    out->tablesLoaded = live(FE10_DATA_PERSON).base && live(FE10_DATA_JOB).base && live(FE10_DATA_ITEM).base;
    int16_t turn;
    memcpy(&turn, lbl_803CAB38 + 0x12, 2);
    out->chapter = lbl_803CAB38[0x10];
    out->phase = lbl_803CAB38[0x11];
    out->turn = turn;
}
} // namespace

Fe10GameService gGame = {FE10_SERVICE_HEADER(Fe10GameService, 1, 0), game_state};
} // namespace fe10::fe
