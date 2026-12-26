// Projection of one validated, engine-independent chapter onto the RD host.
// No disc bytes in a project. Only the game process supplies the two message tables.
#pragma once

#include "campaign.hpp"
#include <algorithm>
#include <cstdint>
#include <functional>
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
constexpr char light_scene[] = "bmap0202"; // lends a flat map its light and shader settings: a clear day

constexpr int apron = 28; // tiles of ground around a flat map, for the camera

// A terrain preset: its key in a project, its name in FE10's TerrainData (Shift-JIS) and the texture of the
// player's disc that a flat map shows. The host checks the ID of each name in the running game.
struct Ground {
    const char* key;
    const char* name;
    uint8_t color[3]; // of the brush in the Studio
    // A square of texture `picture` of the map's texpack.tpl. It repeats without a seam: every 4 tiles, as on the
    // disc's maps, or every 2 for one of 128 pixels.
    struct { const char* map; int picture, x, y, side; } from;
    const char* fight; // of terrain_fights
    bool closed = false; // to everyone but fliers
};
inline constexpr Ground grounds[]{
    {"plain", "\x95\xbd\x92\x6e", {96, 122, 40}, {"bmap0202", 0, 0, 0, 256}, "plain"},                       // 平地
    {"paved", "\x90\xce\x8f\xf4", {120, 124, 122}, {"bmap0202", 0, 256, 512, 256}, "town"},                  // 石畳
    {"shallows", "\x90\xf3\x90\xa3\x82\x50", {112, 128, 112}, {"bmap0203", 2, 0, 0, 256}, "river"},          // 浅瀬１
    {"sand", "\x8d\xbb\x92\x6e\x82\x50", {160, 142, 100}, {"bmap0404", 0, 0, 0, 256}, "desert"},             // 砂地１
    {"bushes", "\x96\xce\x82\xdd", {70, 84, 50}, {"bmap0202", 0, 0, 256, 128}, "forest"},                    // 茂み
    {"marsh", "\x8f\xc0", {92, 84, 28}, {"bmap0303", 2, 0, 0, 256}, "marsh"},                                // 沼
    // Not 水路, 湖 or 海: bandits cross those.
    {"deep", "\x92\x72", {44, 66, 70}, {"bmap0104", 2, 0, 0, 256}, "river", true},                           // 池
    {"cliff", "\x8a\x52", {118, 116, 100}, {"bmap0202", 0, 256, 768, 256}, "mountain", true},                // 崖
    {"", "\x90\x69\x93\xfc\x8b\xd6\x8e\x7e", {96, 88, 72}, {"bmap0203", 0, 0, 512, 256}, "plain"},           // 進入禁止, the margin
};

// The 3D scene of a fight, in the order of terrain_fights: its name in FE10BMapData of FE10Battle.cms (Shift-JIS). The game's
// own maps never name those with 汎用, "for general use".
struct Fight { const char* key; const char* label; const char* scene; };
inline constexpr Fight fights[]{
    {"plain", "Plain", "\x62\x67\x94\xc4\x97\x70\x30\x31\x91\x90\x8c\xb4\x32"}, // bg汎用01草原2
    {"forest", "Forest", "\x62\x67\x94\xc4\x97\x70\x30\x32\x90\x58\x97\xd1"}, // bg汎用02森林
    {"mountain", "Mountain", "\x62\x67\x94\xc4\x97\x70\x30\x33\x8a\xe2\x8e\x52"}, // bg汎用03岩山
    {"cliff", "Edge of a cliff", "\x62\x67\x30\x33\x31\x33\x8a\x52\x31"}, // bg0313崖1
    {"river", "River", "\x62\x67\x30\x31\x30\x37\x90\xec"}, // bg0107川
    {"bridge", "Bridge", "\x62\x67\x30\x31\x30\x37\x8b\xb4\x8f\xe3"}, // bg0107橋上
    {"marsh", "Marsh", "\x62\x67\x30\x33\x30\x33\x8f\xc0\x92\x6e"}, // bg0303沼地
    {"desert", "Desert", "\x62\x67\x30\x34\x30\x34\x8d\xbb\x94\x99"}, // bg0404砂漠
    {"snow", "Snow", "\x62\x67\x30\x33\x31\x35\x95\xbd\x92\x6e\x31"}, // bg0315平地1
    {"village", "Village", "\x62\x67\x30\x32\x30\x32\x91\xba\x31"}, // bg0202村1
    {"town", "Town", "\x62\x67\x30\x31\x30\x31\x8a\x58"}, // bg0101街
    {"rampart", "Rampart", "\x62\x67\x30\x32\x30\x35\x8f\xe9\x95\xc7\x31"}, // bg0205城壁1
    {"hall", "Hall", "\x62\x67\x30\x31\x31\x31\x8e\xba\x93\xe0\x31"}, // bg0111室内1
    {"cave", "Cave", "\x62\x67\x30\x32\x30\x33\x93\xb4\x8c\x41\x32"}, // bg0203洞窟2
};
static_assert(std::size(fights) == std::size(terrain_fights));
constexpr char bridge_deck[] = "\x8b\xb4"; // 橋, the terrain on a bridge
// Of a fight on this terrain; nullptr when it keeps what the scene has.
const char* fight_scene(const Terrain& t);

// TerrainData has 199 records and no room for more. A terrain with bonuses, costs or a fight of its own takes one of these, variants
// that no map, script or placement of the disc names, in the order of the project (docs/formats/fe10data.md).
inline constexpr const char* own_terrains[]{
    "\x95\xbd\x92\x6e\x82\x54", // 平地５
    "\x95\xbd\x92\x6e\x82\x55", // 平地６
    "\x95\xbd\x92\x6e\x82\x56", // 平地７
    "\x8e\xbc\x92\x6e\x82\x51", // 湿地２
    "\x8e\xbc\x92\x6e\x82\x52", // 湿地３
    "\x8e\xbc\x92\x6e\x82\x53", // 湿地４
    "\x8e\xbc\x92\x6e\x82\x54", // 湿地５
    "\x90\xe1\x8c\xb4\x82\x52", // 雪原３
    "\x90\xe1\x8c\xb4\x82\x53", // 雪原４
    "\x90\xe1\x8c\xb4\x82\x54", // 雪原５
    "\x90\xce\x8f\xf4\x82\x52", // 石畳３
    "\x90\xce\x8f\xf4\x82\x53", // 石畳４
    "\x90\xce\x8f\xf4\x82\x54", // 石畳５
    "\x93\xb4\x8c\x41\x82\x52", // 洞窟３
    "\x8a\x43\x8a\xdd", // 海岸
    "\x8a\x43\x8a\xdd\x82\x51", // 海岸２
    "\x8d\x72\x92\x6e\x82\x50", // 荒地１
    "\x8d\x72\x92\x6e\x82\x51", // 荒地２
    "\x8d\x72\x92\x6e\x82\x52", // 荒地３
    "\x90\xf3\x90\xa3\x82\x51", // 浅瀬２
};
// Of the terrain at `index`, or nullptr when it changes nothing or there are too many.
const char* own_terrain(const Project& p, size_t index);

// The class of the game behind a project's preset, or nothing.
string preset_job(const string& key);

// A piece of scenery: its key in a project, the map of the disc that has the model, its footprint in tiles,
// and the rules of the tiles under it, as the disc's own maps have them: a terrain closed on foot, with the
// top of the model in hundredths of a tile. These have names of their own; scenery.hpp has all others.
struct Scenery {
    const char* key;
    const char* label;
    const char* map;
    const char* model;
    int width, depth;
    const char* terrain; // Shift-JIS
    int top;
    // Units stand on it: a flat deck, `rise` hundredths of a tile over the model's origin, or stairs, which go up
    // half a tile per tile towards the north before any turn. `terrain` is then the one they walk on.
    enum Deck { None, Bridge, Stairs } deck = None;
    int rise = 0;
};
inline constexpr Scenery sceneries[]{
    {"house", "House", "bmap0101", "house_day05", 3, 2, "\x96\xaf\x89\xc6", 310},                     // 民家
    {"house-low", "Low house", "bmap0101", "house_day03", 3, 2, "\x96\xaf\x89\xc6", 140},
    {"house-wide", "Wide house", "bmap0101", "house_day10", 4, 3, "\x96\xaf\x89\xc6", 240},
    {"stable", "Stable", "bmap0101", "stbl_day01", 3, 2, "\x89\x58", 135},                            // 厩
    {"stall", "Market stall", "bmap0101", "mrkt_day01", 1, 1, "\x8e\x73\x8f\xea", 85},                // 市場
    {"stall-wide", "Wide market stall", "bmap0101", "mrkt_day02", 2, 1, "\x8e\x73\x8f\xea", 85},
    {"tent", "Tent", "bmap0312", "tent_day01", 3, 3, "\x83\x65\x83\x93\x83\x67", 135},                // テント
    {"watchtower", "Watchtower", "bmap0104", "whtw_day01", 1, 1, "\x8a\xc4\x8e\x8b\x93\x83", 335},    // 監視塔
    {"well", "Well", "bmap0101", "flco_day01", 1, 1, "\x8c\xc3\x88\xe4\x8c\xcb", 100},                // 古井戸
    {"wall", "Wall", "bmap0104", "wall_day01", 1, 1, "\x8a\x4f\x95\xc7", 100},                        // 外壁
    {"wall-long", "Long wall", "bmap0102", "wall_day02", 2, 1, "\x8a\x4f\x95\xc7", 100},
    {"wall-tall", "Tall wall", "bmap0102", "wall_day11", 1, 1, "\x8a\x4f\x95\xc7", 145},
    {"fence", "Fence", "bmap0101", "fnce_day01", 1, 1, "\x8f\xac\x95\xa8", 45},                       // 小物
    {"fence-long", "Long fence", "bmap0101", "fnce_day02", 2, 1, "\x8f\xac\x95\xa8", 45},
    {"tree", "Tree", "bmap0104", "tree_day01", 1, 1, "\x96\xd8", 120},                                // 木
    {"tree-tall", "Tall tree", "bmap0104", "tree_day03", 1, 1, "\x96\xd8", 120},
    {"grove", "Grove", "bmap0104", "wood_day01", 4, 4, "\x96\xd8", 120},
    {"barrel", "Barrel", "bmap0101", "brrl_day01", 1, 1, "\x92\x4d", 50},                             // 樽
    {"crates", "Crates", "bmap0101", "boxx01", 3, 1, "\x8f\xac\x95\xa8", 100},
    {"cart", "Cart", "bmap0101", "cart01", 1, 1, "\x8f\xac\x95\xa8", 45},
    {"wagon", "Covered wagon", "bmap0101", "cbwg02", 1, 1, "\x94\x6e\x8e\xd4", 110},                  // 馬車
};
// The model of a chest that opens. The game finds it by its flags, on the tile of the event.
inline constexpr Scenery chest{"bmap0000/trsr01", "Treasure chest", "bmap0000", "trsr01", 1, 1, "\x95\xf3\x94\xa0", 48}; // 宝箱
// A door that opens, of the same set as the "wall" preset. On the disc a door is a roof: while it is there, the
// roof layer gives the rules of its tile, and DoorOpen takes it away. As plain scenery the same model stays open.
// The disc writes 外扉 here, which the game reads as 扉: the host compares terrains, so write what it reads.
inline constexpr Scenery door{"door", "Door", "bmap0104", "gate_day01", 1, 1, "\x94\xe0", 100}; // 扉
// A wall that falls to attacks: for the game, a door with HP. As in C0105.
inline constexpr Scenery cracked{"cracked", "Cracked wall", "bmap0105", "wall_sand_br01", 1, 1, "\x89\xf3\x82\xea\x82\xe9\x8e\xcb\x95\xc7", 100}; // 壊れる射壁
inline bool opens(const Scenery* kind) { return kind == &door || kind == &cracked; } // a roof that DoorOpen takes away
inline const Scenery& piece(const campaign::Place& p) { return p.kind == "door" ? door : p.kind == "wall" ? cracked : chest; } // of a closed place
const Scenery* scenery(const string& key); // or nullptr

// The terrain that a piece puts in place of the painted one, or "" when that stays.
const char* cover(const Scenery& kind, std::optional<bool> closed);

struct Placed {
    const Scenery* kind;
    Tile tile; // top left of the footprint, on the map
    int turn;  // quarter turns
    const char* terrain = kind->terrain; // of cover()
    Scenery::Deck deck() const { return terrain == kind->terrain ? kind->deck : Scenery::None; }
    // Of its walking surface at a corner of its footprint, in hundredths of a tile over its foot.
    int step(int x, int y) const {
        if (deck() != Scenery::Stairs) return 0;
        return 50*(turn == 0 ? depth() - y : turn == 1 ? width() - x : turn == 2 ? y : x);
    }
    int width() const { return turn%2 ? kind->depth : kind->width; }
    int depth() const { return turn%2 ? kind->width : kind->depth; }
};
// Reads a file of the disc itself, never one of a mod. False when the disc has none.
using Disc = std::function<bool(const string& path, Bytes& out)>;

struct Deployment {
    string id, pid, jid;
    Tile tile;
    bool player;
    int hp, move;
    std::vector<string> inventory;
    std::vector<int> uses; // excludes the preset's equipped slot
    bool disc = false;     // a record of the disc as it is: no name override, all items listed
    int side = 0;          // player, enemy, ally, other
    // Edit mode: the game moves a person who is on the map already instead of adding a second one, so a player
    // unit of such a person, and the sides the preview has no group for, come in as enemies and then change side.
    bool guest = false;
    int turn = 0;          // a unit that arrives, only in a chapter of format 2 that is played
};

struct Paint {
    Tile tile;
    string name; // TerrainData, Shift-JIS
    string above{}; // of the scenery that stands here, for the rules only
    string own{};   // the record of a terrain with bonuses of its own, which looks like `name`
    const string& rules() const { return !above.empty() ? above : !own.empty() ? own : name; }
};

struct Plan {
    string map;       // the native map slot
    bool flat = false;
    int width = scene_width, height = scene_height;
    Tile margin{};    // of a flat map
    std::vector<Paint> terrain; // on the disc scene, only tiles with a preset
    // Of the tile corners of a flat map, margin included, in tenths of a tile. Empty: level ground.
    std::vector<int> heights;
    std::vector<Placed> props;
    // Past its edges the map goes on as at the edge.
    // What a unit on a tile stands on at a corner of it, in hundredths: a bridge, stairs or the ground.
    int stand_at(int x, int y, int i, int j) const;
    int foot(const Placed& prop) const; // the height it is placed at, in tenths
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
string lay(const Project& project, const Chapter& chapter, Plan& out, bool standing = true);
// Text is data, never an escape into the message interpreter. False when it has other characters than
// plain ASCII; common smart punctuation is folded first.
bool plain(string& text, bool multiline);
std::vector<string> rows(const string& line, size_t width); // three to a page, each of `width` characters at most
std::vector<string> pages(string line); // dialogue windows

// One plan per run. Errors are for the designer, not warnings to ignore. With `edit`, for a map that nobody
// plays: several player units, also of one person, and all four sides.
string plan(const Project& project, int chapter, Plan& out, bool edit = false);
// The chapter alone, in format 1, for a map that nobody plays. In format 2 the army is the one the story brings
// if nobody died: a forced unit has the items it joined with, and the next member takes a free place, if one is
// left. `from` gives the unit of the chapter for each unit of `out`. Returns an error, or nothing.
// With `play`, a format 2 chapter stays in format 2, as a campaign of its own: everyone joins there, and a line that
// depends on a flag is there or not, since the chapters before it always set the same flags. For build().
string stage(const Project& project, int chapter, Project& out, std::vector<int>& from, bool play = false);
// With `edit`, a script that shows the map and its units and then waits for ever: no turn, no menu.
Files compile(const Plan& plan, bool edit = false);
// Rebuild the disc's map.cmp of disc_scene for plan.map, with the plan's terrain, or with a flat map.
// Returns an error, or nothing.
// `disc` gives the models of the plan's scenery.
string scene(Bytes& archive, const Plan& plan, const Disc& disc = {});
// An IS container from its parts. `labels` holds pairs of data offset and name offset.
Bytes container(const Bytes& data, const Bytes& pointers, const Bytes& labels, const Bytes& names);
// Preserve all original names, order and data. Replace or add only known labels.
bool messages(Bytes& table, const Messages& edits, bool allow_new);

} // namespace fe10::editor::rd
