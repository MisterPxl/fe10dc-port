// Registers the Fire Emblem domain services (fe10/svc_fe.h). Each lives in its own file:
// fe_data.cpp, fe_game.cpp, fe_units.cpp, fe_map.cpp, fe_rng.cpp, with the hook helpers in
// fe_battle.cpp and fe_events.cpp and the shared helpers in fe_common.hpp.
#include "fe_common.hpp"

#include "fe10/nand_observer.h"

using namespace fe10::fe;

// fe10.save (save_service.cpp): a slot read into the game's own save buffer is a load; the
// file menu reads every slot into fresh buffers.
static int save_load_probe(const void* data) { return data && data == lbl_804CBFD0; }

extern "C" void fe10_fe_services_init(void) {
    static bool done;
    if (done) return;
    done = true;
    build(0);
    fe10_service_register(FE10_DATA_SERVICE, &gData.header);
    fe10_service_register(FE10_GAME_SERVICE, &gGame.header);
    fe10_service_register(FE10_UNITS_SERVICE, &gUnits.header);
    fe10_service_register(FE10_MAP_SERVICE, &gMap.header);
    fe10_service_register(FE10_RNG_SERVICE, &gRng.header);
    fe10_save_set_load_probe(save_load_probe);
    fe10_nand_set_observer(fe10_save_nand_observer());
}
