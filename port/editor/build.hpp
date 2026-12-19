// A format 2 campaign as files of the running game. Everything that mixes the campaign with the
// player's own disc is made here, in memory: a package never holds it. See docs/formats/campaign.md.
#pragma once

#include "formats.hpp"
#include "radiant.hpp"

#include <functional>

namespace fe10::editor::rd {

// Reads a file of the disc itself, never one of a mod. False when the disc has none.
using Disc = std::function<bool(const string& path, Bytes& out)>;

// Saves hold record and flag positions. Raise this when the same project would give other ones.
constexpr int builder_version = 1;

struct Built {
    Files files; // by disc path
    // Items that need the effect of another one when used: new item ID, copied item ID. The game finds an
    // effect by the name <IID>_UFX, which only the host can register.
    std::vector<std::pair<string, string>> effects;
};

// Returns an error for the designer, or nothing. `out` is unchanged on failure.
string build(const Project& project, const Disc& disc, Built& out);

// FE10Data.cms, uncompressed: one more record per character, class and item at the end of their
// tables, and one chapter record per chapter. records.cpp
string add_records(Image& data, const Project& project);
int person_level(const Image& data, const string& pid); // 1 for an unknown one

// Names in the game. They are lowercase after the prefix; those of the disc never are.
inline string pid(const string& id) { return "PID_" + id; }
inline string jid(const string& id) { return "JID_" + id; }
inline string iid(const string& id) { return "IID_" + id; }
inline string flag_name(const string& id) { return "C_" + id; }
constexpr size_t longest_id = 15; // the longest item name of the disc has 19 bytes

struct Slot { string script, map; }; // of a chapter record: C0101 and bmap0101
constexpr int ending_slot = 55;      // CFINAL
// The slots of the disc in play order; empty when the data has an unknown layout.
std::vector<Slot> chapter_slots(const Image& data);

} // namespace fe10::editor::rd
