// fe10.rng: the game's random number generator (fe10/svc_fe.h), and one stream per mod.
// Shared helpers: fe_common.hpp; pure logic: fe_rng_logic.hpp; design and evidence:
// docs/port/SCRIPTING.md "fe10.rng", docs/port/SERVICES.md "fe10.rng draws (lot F)".
//
// A mod stream's state is the 8-byte value "fe10.rng" of the mod's fe10.save data: read and
// written through the save service at every draw (its set only changes the in-memory data; the
// files are written at the game's save event), so it follows the save slots with no format of
// its own. Rewind snapshots keep the streams of the attached mods (fe10_rewind_add_state).
#include "fe_common.hpp"
#include "fe_rng_logic.hpp"

#include "fe10/rewind.h"

#include <cstdio>
#include <random>
#include <set>
#include "fe10/names.h"

extern "C" int scriptGetRnd(int n); // rD fn_80089AA8.cpp: the game's draw, 0..n-1

namespace fe10::fe {
namespace {
constexpr const char* kName = "fe10.rng";

void rng_state(Fe10RngState* out) {
    if (!out) return;
    out->a = lbl_804CB5D0[0];
    out->b = lbl_804CB5D0[1];
    out->c = lbl_804CB5D0[2];
}

const Fe10SaveService* save_service() {
    static const Fe10SaveService* save = nullptr; // found once registered (at start, before any mod runs)
    if (!save) save = reinterpret_cast<const Fe10SaveService*>(fe10_service_find(FE10_SAVE_SERVICE, 1, 0));
    return save;
}

std::vector<Fe10Mod*> gAttached; // attach order = index in the rewind blob; mods live for the session
std::set<Fe10Mod*> gWarned;      // mods whose first advance was logged

void sink8(void* user, const uint8_t* data, size_t size) {
    auto* v = static_cast<std::vector<uint8_t>*>(user);
    v->assign(data, data + size);
}

// The stream of `mod`: FE10_OK with *state, FE10_NOT_FOUND when it has none (or a value that is
// not 8 bytes, which the next draw replaces).
Fe10Result load(Fe10Mod* mod, uint64_t* state) {
    const Fe10SaveService* save = save_service();
    if (!save) return FE10_UNAVAILABLE;
    std::vector<uint8_t> bytes;
    const Fe10Result result = save->get(mod, kName, sink8, &bytes);
    if (result != FE10_OK) return result;
    if (bytes.size() != 8) return FE10_NOT_FOUND;
    *state = rng::state_of(bytes.data());
    return FE10_OK;
}

Fe10Result store(Fe10Mod* mod, uint64_t state) {
    const Fe10SaveService* save = save_service();
    if (!save) return FE10_UNAVAILABLE;
    uint8_t bytes[8];
    rng::state_bytes(state, bytes);
    return save->set(mod, kName, bytes, sizeof bytes);
}

void rng_attach(Fe10Mod* mod) {
    if (!mod) return;
    for (Fe10Mod* m : gAttached)
        if (m == mod) return;
    gAttached.push_back(mod);
}

Fe10Result rng_seed(Fe10Mod* mod, uint64_t seed) {
    if (!mod) return FE10_INVALID_ARGUMENT;
    return store(mod, seed);
}

Fe10Result rng_next(Fe10Mod* mod, uint64_t* out) {
    if (!mod || !out) return FE10_INVALID_ARGUMENT;
    uint64_t state = 0;
    Fe10Result result = load(mod, &state);
    if (result == FE10_NOT_FOUND) { // unseeded: host entropy (not reproducible across sessions)
        std::random_device device;
        state = (static_cast<uint64_t>(device()) << 32) ^ device();
    } else if (result != FE10_OK) {
        return result;
    }
    const uint64_t z = rng::next(state);
    result = store(mod, state);
    if (result != FE10_OK) return result;
    *out = z;
    return FE10_OK;
}

Fe10Result rng_advance(Fe10Mod* mod, int n, int* out) {
    if (!mod || !out || n < 1 || n > 32767) return FE10_INVALID_ARGUMENT;
    if (gWarned.insert(mod).second) {
        static const char* text = "rng.advance: the game's random stream now differs from a session without this "
                                  "mod; comparisons with Dolphin (oracle.py, ppcdiff) no longer hold for this session";
        const auto* log = reinterpret_cast<const Fe10LogService*>(fe10_service_find(FE10_LOG_SERVICE, 1, 0));
        if (log) log->write(mod, FE10_LOG_WARN, text);
        else fprintf(stderr, "fe10: %s\n", text);
    }
    *out = scriptGetRnd(n);
    return FE10_OK;
}

// ---- rewind snapshots ----
void save_streams(Fe10RewindPut put, void* ctx) {
    std::vector<rng::Saved> saved;
    for (size_t i = 0; i < gAttached.size(); ++i) {
        uint64_t state = 0;
        const bool has = load(gAttached[i], &state) == FE10_OK;
        saved.push_back({static_cast<uint32_t>(i), has, has ? state : 0});
    }
    const std::vector<uint8_t> blob = rng::encode(saved);
    if (!blob.empty()) put(ctx, blob.data(), blob.size());
}

void restore_streams(const void* data, unsigned long size) {
    std::vector<rng::Saved> saved;
    if (!rng::decode(static_cast<const uint8_t*>(data), size, saved)) return;
    const Fe10SaveService* save = save_service();
    if (!save) return;
    std::vector<bool> seen(gAttached.size(), false);
    for (const rng::Saved& s : saved) {
        if (s.index >= gAttached.size()) continue;
        seen[s.index] = true;
        if (s.has) store(gAttached[s.index], s.state);
        else save->remove(gAttached[s.index], kName);
    }
    for (size_t i = 0; i < gAttached.size(); ++i) // attached after that snapshot: no stream then
        if (!seen[i]) save->remove(gAttached[i], kName);
}

[[maybe_unused]] const bool kRewindRegistered = fe10_rewind_add_state(save_streams, restore_streams) == 1;
} // namespace
Fe10RngService gRng = {FE10_SERVICE_HEADER(Fe10RngService, 1, 1), rng_state, rng_attach, rng_seed, rng_next,
                       rng_advance};
} // namespace fe10::fe
