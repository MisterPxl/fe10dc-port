// Source format for hand-authored projects. No runtime handles or game table indices.
#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace fe10::campaign {

struct Record {
    std::string id, name;
};
struct Class : Record {
    int move;
    std::string radiant{}; // Optional projection preset, never a game pointer. Format 1
    std::string base{};    // Disc record to copy, JID_*. Format 2
};
struct Character : Record {
    std::string class_id;
    int hp;
    std::string base{}; // PID_*. Format 2
};
struct Item : Record {
    int uses;
    std::string radiant{};
    std::string base{}; // IID_*. Format 2
};
struct Terrain : Record {
    std::string radiant{};
};

struct Tile { int x, y; };
struct Unit {
    std::string id, character, side;
    Tile position;
    std::vector<std::string> items;
    // Format 2, player side only: join, forced, or free (then without a character).
    std::string deploy{};
};
struct Reach {
    std::string unit;
    Tile target;
    std::string kind = "reach"; // format 2: seize or arrive
};
struct Dialogue {
    std::string trigger, speaker, text;
    std::string flag{}; // Format 2: shown only when this flag is set
};
struct Scene {
    std::string map;
    Tile origin;
};
struct Prop {
    std::string model; // preset of the adapter, as for terrain, or MAP/MODEL of the player's disc
    Tile position;     // top left tile of the footprint, once turned
    int turn = 0;      // quarter turns
    std::optional<bool> closed{}; // on foot; as on the disc without it
};
// Whether a text can name a model of the disc: bmap0104/tree_day01.
bool scenery_id(const std::string& model);
struct Chapter : Record {
    std::vector<std::vector<std::string>> map;
    std::vector<Unit> units;
    std::optional<Reach> reach; // absent for rout
    std::string lose_if_lost;
    std::vector<Dialogue> events;
    std::optional<Scene> radiant{};
    std::vector<std::string> sets{}; // Format 2: flags set by the victory
    std::vector<std::vector<int>> heights{}; // of tile corners, in tenths of a tile: one row and column more than map. Empty: level
    std::vector<Prop> props{};
};

struct Project : Record {
    int revision;
    std::vector<Class> classes;
    std::vector<Character> characters;
    std::vector<Item> items;
    std::vector<Terrain> terrain;
    std::vector<Chapter> chapters; // play order
    std::vector<std::string> overlays; // relative to files/
    std::vector<std::string> modules;  // relative to res/, empty or fe10.luau@1 with main.luau
    int format = 1;
    std::vector<std::string> army{};  // Format 2: characters that last, see docs/formats/campaign.md
    std::vector<std::string> flags{}; // Format 2: saved by position, append only
};

// Validates all declared sources in a local project. No script execution or VFS mounts.
std::optional<Project> load(const std::filesystem::path& root, std::string& error);

// Known representation limits only. Passing these checks does not imply playability.
std::vector<std::string> fe10_limits(const Project& project);

} // namespace fe10::campaign
