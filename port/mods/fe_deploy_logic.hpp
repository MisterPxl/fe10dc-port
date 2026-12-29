// Pure rules of fe10.map on_deploy (fe_deploy.cpp, luau_fe_map.cpp, tests/fe_map_tests.cpp): the
// deployment record as rP spawnRecordRead leaves it in memory, and what a script may put in it.
#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace fe10::fe::deploy {
// The record (spawnRecordRead, ItemFull of rP fn_8010B094.cpp): 0x68 bytes, 32-bit string slots in
// native order. It is not the order of the file record (fe_map_logic.hpp dispos_unit).
constexpr int recSize = 0x68, items = 7, skills = 5, stats = 8;
constexpr int oSerial = 0x00, oFlags = 0x02, oPid = 0x04, oJid = 0x08, oArmy = 0x0C, oLevel = 0x0D, oX = 0x0E,
              oY = 0x0F, oXEnd = 0x10, oYEnd = 0x11, oItems = 0x14, oSkills = 0x30, oStats = 0x58, oGauge = 0x60;

constexpr int levelMax = 40, armyMax = 3, tileMax = 63, gaugeMax = 30;
constexpr size_t idMax = 47;

// Splits "IID_SWORD/D" into its ID (copied to `id`, idMax + 1 bytes) and its options: each "/" is
// followed by one letter of `options` (items: D dropped, 2, L, S, read by spawnRecordItemFlags; skills: F, N,
// spawnRecordSkillFlags). False for another form.
inline bool split_options(const char* text, const char* options, char* id) {
    if (!text) return false;
    size_t n = 0;
    while (text[n] && text[n] != '/') ++n;
    if (n == 0 || n > idMax || strnlen(text, idMax + 1) > idMax) return false;
    for (const char* s = text + n; *s; s += 2)
        if (s[0] != '/' || !s[1] || !strchr(options, s[1])) return false;
    memcpy(id, text, n);
    id[n] = 0;
    return true;
}
constexpr const char* itemOptions = "D2LS";
constexpr const char* skillOptions = "FN";

inline bool in_range(int v, int lo, int hi) { return v >= lo && v <= hi; }
} // namespace fe10::fe::deploy
