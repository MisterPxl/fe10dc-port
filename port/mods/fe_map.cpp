// fe10.map: the battle map (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"

namespace fe10::fe {
Fe10MapService gMap = {FE10_SERVICE_HEADER(Fe10MapService, 1, 0), map_size, map_terrain, map_unit};
} // namespace fe10::fe
