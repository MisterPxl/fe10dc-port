// Pure rules of the .cmb host builtins (lot E2, docs/port/SERVICES.md): names, signatures, the
// sentinel handle stored in the game's builtin table, the stack bounds of a call's arguments and
// the conversion of a Luau result. No game globals: tested in tests/fe_events_tests.cpp.
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>

namespace fe10::fe::cmb {
// The game's builtin table (scriptPoolsCreate(0x20, 0x300) in scriptSystemInit) has 0x300 slots; Rev 0
// registers 656 natives. 64 mod builtins leave 48 slots free.
constexpr int maxBuiltins = 64;
// The dispatcher scriptVmCallNative has cases for 0..9 arguments; mod builtins take at most 8.
constexpr int maxArgs = 8;
// "Mod_" and 1 to 43 more characters.
constexpr size_t maxName = 47;
// A table slot whose function word has these high 16 bits is a mod builtin: the low bits are its
// number. Game natives are Wii text addresses (0x80004000..0x803609A0) and the window above
// 0xFE100000 is never committed (MEM1, MEM2 and HOSTMEM are below 0x94000000).
constexpr uint32_t handleBase = 0xFE100000u;

inline uint32_t handle(int id) { return handleBase | static_cast<uint32_t>(id); }
// The builtin number of a function word, or -1 when it is not a mod builtin's handle.
inline int handle_id(uint32_t word) {
    if ((word & 0xFFFF0000u) != handleBase) return -1;
    const uint32_t id = word & 0xFFFFu;
    return id < static_cast<uint32_t>(maxBuiltins) ? static_cast<int>(id) : -1;
}

// "Mod_" followed by 1..43 ASCII letters, digits or '_'. Game natives and the functions of the
// disc's scripts never start with "Mod_", so a mod builtin cannot replace one of them.
inline bool valid_name(const char* s) {
    if (!s || std::strncmp(s, "Mod_", 4) != 0) return false;
    const size_t n = std::strlen(s);
    if (n < 5 || n > maxName) return false;
    for (size_t i = 4; i < n; ++i) {
        const char c = s[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_')) return false;
    }
    return true;
}

// One character per argument: 'i' a 32-bit integer, 's' a string (the .cmb pushes its address).
// Returns the argument count, or -1.
inline int signature_argc(const char* sig) {
    if (!sig) return -1;
    const size_t n = std::strlen(sig);
    if (n > static_cast<size_t>(maxArgs)) return -1;
    for (size_t i = 0; i < n; ++i)
        if (sig[i] != 'i' && sig[i] != 's') return -1;
    return static_cast<int>(n);
}

// The game's global name hash (rO residentSymbolAdd / residentSymbolFind): bucket h37 % 0x7EB, and inside the
// bucket only the 31-hash is compared. Two names with the same key are the same name to the game.
inline uint32_t hash37(const char* s) {
    uint32_t h = 0;
    for (; *s; ++s) h = static_cast<unsigned char>(*s) + h * 37;
    return h;
}
inline uint32_t hash31(const char* s) {
    uint32_t h = 0;
    for (; *s; ++s) h = static_cast<unsigned char>(*s) + h * 31;
    return h;
}
inline bool same_key(const char* a, const char* b) {
    return hash37(a) % 0x7EB == hash37(b) % 0x7EB && hash31(a) == hash31(b);
}

// The arguments of a call are `argc` words from window address `args`, inside the VM's stack of
// `words` words at window address `base` (VM +0 and +4, set by scriptVmStackAlloc).
inline bool args_in_stack(uint32_t base, int32_t words, uint32_t args, int argc) {
    if (argc < 0 || argc > maxArgs || words <= 0 || words > 0x100000 || base == 0) return false;
    if (args < base || (args - base) % 4) return false;
    const uint64_t first = (args - base) / 4;
    return first + static_cast<uint64_t>(argc) <= static_cast<uint64_t>(words);
}

// A handler's numeric result as the int the VM pushes: rounded to the nearest whole number,
// clamped to the int32 range; NaN gives 0.
inline int32_t to_result(double v) {
    if (std::isnan(v)) return 0;
    v = std::floor(v + 0.5);
    if (v <= -2147483648.0) return INT32_MIN;
    if (v >= 2147483647.0) return INT32_MAX;
    return static_cast<int32_t>(v);
}
} // namespace fe10::fe::cmb
