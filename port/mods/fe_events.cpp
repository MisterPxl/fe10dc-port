// fe10.events helpers: event script headers (fe10/svc_fe.h). Shared helpers: fe_common.hpp.
#include "fe_common.hpp"
#include "fe_events_logic.hpp"

#include <cmath>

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

/* ---- lot E1: skip, trigger parameters, flags (fe_events_logic.hpp) ---- */
} // extern "C"

extern "C" {
extern uint8_t* lbl_804CB6A0; // the first loaded .cmb script (startup.cmb), linked by +0x1C
}

namespace {
namespace ev = fe10::fe::events;

// A Wii address of a header (or any object) given as a host pointer, 0 outside MEM1/MEM2 or
// when fewer than `need` bytes follow it.
uint32_t wii_of(const void* p, uint32_t need) {
    const uintptr_t a = reinterpret_cast<uintptr_t>(p);
    if (!p || a < fe10_win || a - fe10_win > 0xFFFFFFFFu) return 0;
    const uint32_t wii = static_cast<uint32_t>(a - fe10_win);
    return room_at(wii) >= need ? wii : 0;
}
const uint8_t* at(uint32_t wii, uint32_t need) {
    return wii && room_at(wii) >= need ? reinterpret_cast<const uint8_t*>(fe10_win + wii) : nullptr;
}

// Script object (+0x04 name, +0x1C next, +0x24 string table, +0x28 function table) of a header.
constexpr uint32_t scriptSize = 0x2C, headerSize = 0x14, maxFunctions = 0x8000;

uint32_t function_at(const uint8_t* script, unsigned index) { // header address or 0
    const uint8_t* table = at(u32at(script + 0x28), 4);
    if (!table) return 0;
    for (unsigned i = 0; i <= index && i < maxFunctions; ++i) {
        const uint8_t* slot = at(u32at(script + 0x28) + 4 * i, 4);
        if (!slot) return 0;
        const uint32_t h = u32at(slot);
        if (!h) return 0;
        if (i == index) return at(h, headerSize) ? h : 0;
    }
    return 0;
}

struct ScriptCode final : ev::CodeView {
    const uint8_t* script;
    int byte(uint32_t a) const override {
        const uint8_t* p = at(a, 1);
        return p ? *p : -1;
    }
    bool chapter_flag(uint32_t off) const override {
        const uint32_t base = u32at(script + 0x24);
        if (!base || off > 0x100000u) return true; // no string table, or an offset no script has: refuse
        const char* t = text_at(base + off);
        return !t || strncmp(t, "gf_", 3) == 0;
    }
    uint32_t local_code(unsigned index) const override {
        const uint32_t h = function_at(script, index);
        return h ? u32at(reinterpret_cast<const uint8_t*>(fe10_win + h) + 4) : 0;
    }
};

const uint8_t* script_of(const uint8_t* h) { return at(u32at(h + 0x08), scriptSize); }

bool same_name(const uint8_t* script, const char* name) { // "C0101.cmb" or "C0101"
    char own[21];
    int n = 0;
    while (n < 20 && script[4 + n] >= 0x20 && script[4 + n] < 0x7F) {
        own[n] = static_cast<char>(script[4 + n]);
        ++n;
    }
    own[n] = 0;
    if (!n) return false;
    if (strcmp(own, name) == 0) return true;
    const size_t len = strlen(name);
    return len + 4 == static_cast<size_t>(n) && strncmp(own, name, len) == 0 && strcmp(own + len, ".cmb") == 0;
}
} // namespace

extern "C" {
int fe10_fe_event_mandatory(const void* header) {
    if (!wii_of(header, headerSize)) return 1;
    const uint8_t* h = static_cast<const uint8_t*>(header);
    if (!ev::skippable_kind(h[0x0C])) return 1;
    const uint8_t* script = script_of(h);
    if (!script) return 1;
    ScriptCode view;
    view.script = script;
    return ev::mentions_chapter_flag(view, u32at(h + 0x04)) ? 1 : 0;
}

int fe10_fe_event_suspended(const void* header) {
    // eventCallerStep does not run an event of a script whose magic ends in 'S' (cmbS: suspended by
    // scriptCmSleepScript while a tutorial map's script runs on top of the chapter's).
    if (!wii_of(header, headerSize)) return 1;
    const uint8_t* script = script_of(static_cast<const uint8_t*>(header));
    return !script || script[3] == 'S';
}

const void* fe10_fe_event_find(const char* script, int index) {
    if (!script || !*script || index < 0 || index >= static_cast<int>(maxFunctions)) return nullptr;
    uint32_t s = wii_of(lbl_804CB6A0, scriptSize);
    for (int guard = 0; s && guard < 256; ++guard) {
        const uint8_t* p = at(s, scriptSize);
        if (!p) return nullptr;
        if (same_name(p, script)) {
            const uint32_t h = function_at(p, static_cast<unsigned>(index));
            return h ? reinterpret_cast<const void*>(fe10_win + h) : nullptr;
        }
        s = u32at(p + 0x1C);
    }
    return nullptr;
}

int fe10_fe_event_params(const void* header, const char** names, int* values, int max) {
    if (!wii_of(header, headerSize) || max < 0) return 0;
    const uint8_t* h = static_cast<const uint8_t*>(header);
    int count;
    const ev::ParamSpec* specs = ev::param_specs(h[0x0C], &count);
    const int declared = static_cast<int8_t>(h[0x0E]);
    int n = 0;
    for (int i = 0; i < count && n < max; ++i) {
        if (specs[i].slot >= declared || !wii_of(h + 0x14 + 2 * specs[i].slot, 2)) continue;
        int16_t v;
        memcpy(&v, h + 0x14 + 2 * specs[i].slot, 2);
        if (names) names[n] = specs[i].name;
        if (values) values[n] = v;
        ++n;
    }
    return n;
}

Fe10Result fe10_fe_event_set_param(const void* header, const char* name, double value) {
    if (!wii_of(header, headerSize)) return FE10_INVALID_ARGUMENT;
    uint8_t* h = static_cast<uint8_t*>(const_cast<void*>(header));
    const ev::ParamSpec* spec = ev::find_param(h[0x0C], name);
    if (!spec || spec->slot >= static_cast<int8_t>(h[0x0E]) || !wii_of(h + 0x14 + 2 * spec->slot, 2))
        return FE10_INVALID_ARGUMENT;
    if (!(value >= spec->lo && value <= spec->hi) || value != std::floor(value)) return FE10_INVALID_ARGUMENT;
    const int16_t v = static_cast<int16_t>(value);
    memcpy(h + 0x14 + 2 * spec->slot, &v, 2);
    return FE10_OK;
}

int fe10_fe_flag(const char* name) {
    // GameData flag table (rD fn_8009E900.cpp FlagTable): +0x144 names (32-bit addresses, 0x80),
    // +0x544 bits; the game compares a hash, then the text.
    if (!name || !*name) return -1;
    for (int i = 0; i < 0x80; ++i) {
        const char* t = text_at(u32at(lbl_803CAB38 + 0x144 + 4 * i));
        if (t && strcmp(t, name) == 0) return (lbl_803CAB38[0x544 + (i >> 3)] >> (i & 7)) & 1;
    }
    return -1;
}
}
