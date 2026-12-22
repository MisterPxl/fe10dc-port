// The scenery of the player's disc: every model of its battle maps, with the rules it has there.
// Layout: docs/formats/maps_events.md 2. Read again on each start, nothing of it is kept.
#pragma once

#include "radiant.hpp"

namespace fe10::editor::rd {

enum class Family : uint8_t { Building, Nature, Wall, Object, Interior, Ruin, Bridge, Figure, Effect, Ground };
struct SceneryName { const char* model; const char* label; Family family; };
extern const SceneryName scenery_names[]; // scenery_names.cpp, sorted by model
extern const size_t scenery_name_count;

struct Piece {
    string key;   // in a project: a preset, or MAP/MODEL
    string label; // our own name
    string map, model;
    Family family = Family::Object;
    int width = 1, depth = 1; // tiles
    int top = 0;              // hundredths of a tile
    uint32_t flags = 0;       // of its descriptor
    int uses = 0;             // on all maps of the disc
    // From the tiles under it on `map`: a terrain that nobody on foot enters, or empty when they walk over it.
    string terrain;
    Scenery::Deck deck = Scenery::None; // `terrain` is then the one they walk on
    int rise = 0;
    string why;               // it cannot be placed, or empty
    bool closed() const { return !terrain.empty() && !deck; }
    bool animated() const { return flags & 0x200; }
};

// Every model of the 43 battle maps, sorted by label. Returns an error, or nothing.
string read_pieces(const Disc& disc, std::vector<Piece>& out);
// Makes pieces known to scenery(). The pointers it gave stay valid.
void learn(const std::vector<Piece>& pieces);
// The same for the models a project names, from their maps alone. For a process that builds a map.
string learn(const Disc& disc, const Project& project);

} // namespace fe10::editor::rd
