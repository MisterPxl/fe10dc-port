// Projection of one validated, engine-independent chapter onto the RD host.
// No disc bytes in a project. Only the game process supplies the two message tables.
#pragma once

#include "campaign.hpp"
#include <algorithm>
#include <cstdint>
#include <map>

namespace fe10::editor::rd {
using namespace campaign;
using std::string;
using Bytes = std::vector<uint8_t>;
using Messages = std::map<string, string>;
using Files = std::map<string, Bytes>;

constexpr char disc_scene[] = "bmap0101"; // the only scene of the disc a project can name today
constexpr int scene_width = 32, scene_height = 30;
// Scene name of a map made from the chapter's own grid. Its origin is the margin around the grid.
constexpr char flat_scene[] = "flat";

constexpr int apron = 28; // tiles of ground around a flat map, for the camera

// A terrain preset: its key in a project, its name in FE10's TerrainData (Shift-JIS) and how a flat
// map paints it. The host checks the ID of each name in the running game.
struct Ground {
    const char* key;
    const char* name;
    uint8_t low[3], high[3];
    enum Pattern { Grass, Stone, Water, Sand, Leaves, Pools, Rock } pattern;
    bool closed = false; // to everyone but fliers
};
inline constexpr Ground grounds[]{
    {"plain", "\x95\xbd\x92\x6e", {104, 134, 72}, {176, 198, 112}, Ground::Grass},                   // 平地
    {"paved", "\x90\xce\x8f\xf4", {104, 98, 90}, {224, 214, 198}, Ground::Stone},                // 石畳
    {"shallows", "\x90\xf3\x90\xa3\x82\x50", {62, 134, 172}, {206, 240, 246}, Ground::Water},    // 浅瀬１
    {"sand", "\x8d\xbb\x92\x6e\x82\x50", {206, 178, 124}, {248, 228, 178}, Ground::Sand},         // 砂地１
    {"bushes", "\x96\xce\x82\xdd", {48, 78, 36}, {138, 182, 82}, Ground::Leaves},                  // 茂み
    {"marsh", "\x8f\xc0", {146, 138, 80}, {92, 126, 120}, Ground::Pools},                             // 沼
    // Not 水路, 湖 or 海: bandits cross those.
    {"deep", "\x92\x72", {22, 62, 112}, {96, 158, 196}, Ground::Water, true},                        // 池
    {"cliff", "\x8a\x52", {84, 74, 62}, {186, 170, 142}, Ground::Rock, true},                        // 崖
    {"", "\x90\x69\x93\xfc\x8b\xd6\x8e\x7e", {70, 74, 70}, {108, 114, 100}, Ground::Grass},        // 進入禁止, the margin
};

struct Deployment {
    string id, pid, jid;
    Tile tile;
    bool player;
    int hp, move;
    std::vector<string> inventory;
    std::vector<int> uses; // excludes the preset's equipped slot
};

struct Paint {
    Tile tile;
    string name; // TerrainData, Shift-JIS
};

struct Plan {
    string map;       // the native map slot
    bool flat = false;
    int width = scene_width, height = scene_height;
    Tile margin{};    // of a flat map
    std::vector<Paint> terrain; // on the disc scene, only tiles with a preset
    // Of the tile corners of a flat map, margin included, in tenths of a tile. Empty: level ground.
    std::vector<int> heights;
    // Past its edges the map goes on as at the edge.
    int height_at(int x, int y) const {
        if (heights.empty()) return 0;
        return heights[size_t(std::clamp(y, 0, height))*(width + 1) + std::clamp(x, 0, width)];
    }
    std::vector<Deployment> units;
    std::optional<Tile> goal;
    Messages common, dialogue;
    std::map<string, std::vector<string>> cues;
};

// The map part of a plan: scene, size, margins and terrain of one chapter.
string lay(const Project& project, const Chapter& chapter, Plan& out);
// Text is data, never an escape into the message interpreter. False when it has other characters than
// plain ASCII; common smart punctuation is folded first.
bool plain(string& text, bool multiline);
std::vector<string> pages(string line); // dialogue windows

// One plan per run. Errors are for the designer, not warnings to ignore.
string plan(const Project& project, int chapter, Plan& out);
Files compile(const Plan& plan);
// Rebuild the disc's map.cmp of disc_scene for plan.map, with the plan's terrain, or with a flat map.
// Returns an error, or nothing.
string scene(Bytes& archive, const Plan& plan);
// An IS container from its parts. `labels` holds pairs of data offset and name offset.
Bytes container(const Bytes& data, const Bytes& pointers, const Bytes& labels, const Bytes& names);
// Preserve all original names, order and data. Replace or add only known labels.
bool messages(Bytes& table, const Messages& edits, bool allow_new);

} // namespace fe10::editor::rd
