// fe10.data tables beyond person, job and item (fe_common.hpp, extra_*).
// Placeholder of lot A1 (docs/port/DOMAIN_SERVICES_PLAN.md): every table is unknown.
#include "fe_common.hpp"

namespace fe10::fe {
int extra_count(int) { return 0; }
int extra_find(int, const char*) { return 0; }
const char* const* extra_fields(int) { return nullptr; }
const char* const* extra_string_fields(int) { return nullptr; }
Fe10Result extra_number(int, int, const char*, double*) { return FE10_INVALID_ARGUMENT; }
Fe10Result extra_string(int, int, const char*, const char**) { return FE10_INVALID_ARGUMENT; }
} // namespace fe10::fe
