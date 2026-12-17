// fe10.rng: the game's random number generator (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"

namespace fe10::fe {
namespace {
void rng_state(Fe10RngState* out) {
    if (!out) return;
    out->a = lbl_804CB5D0[0];
    out->b = lbl_804CB5D0[1];
    out->c = lbl_804CB5D0[2];
}
} // namespace
Fe10RngService gRng = {FE10_SERVICE_HEADER(Fe10RngService, 1, 0), rng_state};
} // namespace fe10::fe
