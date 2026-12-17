// fe10.events helpers: event script headers (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"

using namespace fe10::fe;

extern "C" {
int fe10_fe_event_info(const void* header, Fe10EventInfo* out) {
    if (!header || !out) return 0;
    const uintptr_t a = reinterpret_cast<uintptr_t>(header);
    if (a < fe10_win || a - fe10_win > 0xFFFFFFFFu) return 0;
    const uint32_t wii = static_cast<uint32_t>(a - fe10_win);
    if (room_at(wii) < 0x14) return 0;
    const uint8_t* h = static_cast<const uint8_t*>(header);
    out->kind = h[0x0C];
    uint16_t index;
    memcpy(&index, h + 0x10, 2);
    out->index = index;
    out->script[0] = 0;
    const uint32_t script = u32at(h + 0x08);
    if (room_at(script) >= 0x18) {
        const uint8_t* name = reinterpret_cast<const uint8_t*>(fe10_win + script) + 4;
        int n = 0;
        while (n < 20 && name[n] >= 0x20 && name[n] < 0x7F) {
            out->script[n] = static_cast<char>(name[n]);
            ++n;
        }
        if (n < 20 && name[n] != 0) n = 0; // not a plain ASCII name
        out->script[n] = 0;
    }
    return 1;
}
}
