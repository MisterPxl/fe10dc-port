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
constexpr uint8_t fog_shade = 90; // of the tiles that nobody sees, 255: as bright as the others. The disc's fog maps have 50 to 120, and less light
constexpr char light_scene[] = "bmap0202"; // lends a flat map its light and shader settings: a clear day

constexpr int apron = 28; // tiles of ground around a flat map, for the camera

// A ground texture of the player's disc, in the order of terrain_looks: a square of texture `picture` of the map's
// texpack.tpl that repeats without a seam. One of 256 or 512 pixels covers 4 x 4 tiles, one of 128 covers 2 x 2.
struct Look {
    const char* key;
    const char* label;
    uint8_t color[3]; // of the brush in the Studio
    const char* map;
    int picture, x, y, side;
};
inline constexpr Look looks[]{
    {"grass", "Grass", {91, 102, 38}, "bmap0202", 0, 0, 0, 256},
    {"grass-stony", "Grass with stones", {93, 91, 56}, "bmap0101", 0, 0, 0, 256},
    {"grass-dry", "Dry grass", {115, 104, 62}, "bmap0203", 0, 0, 256, 256},
    {"straw", "Yellow meadow", {136, 122, 72}, "bmap0202", 0, 256, 0, 256},
    {"field", "Ploughed field", {123, 108, 62}, "bmap0202", 0, 128, 256, 128},
    {"leaves", "Leaves", {78, 83, 51}, "bmap0202", 0, 0, 256, 128},
    {"leaves-yellow", "Yellow leaves", {87, 81, 21}, "bmap0203", 0, 256, 512, 128},
    {"leaves-dark", "Dark leaves", {59, 57, 38}, "bmap0101", 0, 384, 640, 128},
    {"earth", "Earth", {86, 80, 60}, "bmap0203", 0, 0, 512, 256},
    {"earth-dark", "Dark earth", {79, 71, 62}, "bmap0101", 0, 256, 0, 256},
    {"earth-red", "Red earth", {89, 61, 50}, "bmap0106", 0, 256, 512, 256},
    {"dust", "Dusty ground", {115, 106, 90}, "bmap0101", 0, 0, 768, 256},
    {"gravel", "Gravel", {109, 107, 88}, "bmap0202", 0, 0, 384, 128},
    {"rubble", "Broken stones", {92, 94, 83}, "bmap0101", 0, 256, 640, 128},
    {"cobbles", "Cobbles", {96, 96, 85}, "bmap0202", 0, 256, 512, 256},
    {"cobbles-light", "Light cobbles", {113, 108, 99}, "bmap0101", 0, 0, 512, 256},
    {"cobbles-grass", "Cobbles in grass", {125, 117, 79}, "bmap0202", 0, 0, 512, 256},
    {"bricks", "Bricks", {118, 111, 98}, "bmap0101", 0, 0, 256, 256},
    {"slabs", "Sandstone slabs", {115, 100, 64}, "bmap0202", 0, 256, 256, 256},
    {"slabs-dark", "Dark slabs", {66, 73, 69}, "bmap0101", 0, 256, 512, 128},
    {"sand", "Sand dunes", {139, 127, 95}, "bmap0404", 0, 0, 0, 256},
    {"sand-flat", "Flat sand", {149, 134, 97}, "bmap0404", 0, 0, 512, 256},
    {"rock", "Rock", {114, 111, 92}, "bmap0202", 0, 256, 768, 256},
    {"rock-dark", "Dark rock", {74, 73, 62}, "bmap0312", 0, 256, 768, 256},
    {"rock-brown", "Brown rock", {74, 69, 46}, "bmap0203", 0, 0, 768, 256},
    {"rock-pale", "Pale rock", {130, 129, 125}, "bmap0312", 0, 256, 512, 256},
    {"snow", "Snow", {250, 251, 252}, "bmap0312", 0, 128, 512, 128},
    {"snow-patches", "Patches of snow", {191, 195, 198}, "bmap0312", 0, 0, 0, 512},
    {"embers", "Glowing embers", {76, 33, 12}, "bmap0309", 0, 0, 0, 256},
    {"ash", "Burnt ground", {25, 23, 12}, "bmap0309", 0, 0, 256, 256},
    {"water", "Shallow water", {85, 90, 71}, "bmap0203", 2, 0, 0, 256},
    {"water-deep", "Deep water", {38, 55, 53}, "bmap0104", 2, 0, 0, 256},
    {"water-dark", "Dark water", {49, 52, 40}, "bmap0101", 2, 0, 0, 256},
    {"water-muddy", "Muddy water", {104, 90, 62}, "bmap0307", 2, 0, 0, 256},
    {"swamp", "Swamp", {75, 72, 25}, "bmap0303", 2, 0, 0, 256},
};
static_assert(std::size(looks) == std::size(terrain_looks));
const Look& look_of(const string& key); // of terrain_looks

// A terrain preset: its key in a project, its name in FE10's TerrainData (Shift-JIS) and how a flat map shows it.
// The host checks the ID of each name in the running game.
struct Ground {
    const char* key;
    const char* name;
    const char* look; // of terrain_looks
    const char* fight; // of terrain_fights
    bool closed = false; // to everyone but fliers
};
inline constexpr Ground grounds[]{
    {"plain", "\x95\xbd\x92\x6e", "grass", "plain"},                         // 平地
    {"paved", "\x90\xce\x8f\xf4", "cobbles", "town"},                        // 石畳
    {"shallows", "\x90\xf3\x90\xa3\x82\x50", "water", "river"},              // 浅瀬１
    {"sand", "\x8d\xbb\x92\x6e\x82\x50", "sand", "desert"},                  // 砂地１
    {"bushes", "\x96\xce\x82\xdd", "leaves", "forest"},                      // 茂み
    {"marsh", "\x8f\xc0", "swamp", "marsh"},                                 // 沼
    // Not 水路, 湖 or 海: bandits cross those.
    {"deep", "\x92\x72", "water-deep", "river", true},                       // 池
    {"cliff", "\x8a\x52", "rock", "mountain", true},                         // 崖
    {"", "\x90\x69\x93\xfc\x8b\xd6\x8e\x7e", "earth", "plain"},              // 進入禁止, the margin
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
// The terrain of the game behind one of the project.
const char* rules_of(const Project& p, const string& terrain);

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
// A dead tree that falls to attacks, as a wall does. It leaves a trunk, which waits hidden on its tile and the next one.
inline constexpr Scenery snag{"snag", "Dead tree", "bmap0109", "fdtr03", 1, 1, "\x8c\xcd\x82\xea\x96\xd8", 120}; // 枯れ木
inline constexpr Scenery trunk{"trunk", "Fallen tree", "bmap0307", "fdtr01", 2, 1, "", 0};
constexpr int trunk_sinks = 40, trunk_top = 15; // in hundredths of a tile. A step of 20 between two tiles stops units
// What stands before the archer of a ballista, half a tile ahead of the middle of their tile. The game turns it to where it shoots.
inline constexpr Scenery ballista{"ballista", "Ballista", "bmap0107", "shot01", 1, 1, "", 0};
constexpr char ballista_ground[] = "\x83\x41\x81\x5b\x83\x60"; // アーチ, whose window tells what is left to shoot. On the disc nobody can enter it
// The items of the disc that a ballista can shoot with, each with the message that names it in that window. The game finds the
// weapon of a ballista by a number of 8 bits, too few for the items of a campaign: one that copies these takes the place of the copied one.
struct Arch { const char* item; const char* message; };
inline constexpr Arch arches[]{
    {"IID_LONGARCH", "MT_\x83\x41\x81\x5b\x83\x60\x82\xeb"},   // アーチろ
    {"IID_IRONARCH", "MT_\x83\x41\x81\x5b\x83\x60\x82\xa0"},   // アーチあ
    {"IID_KILLERARCH", "MT_\x83\x41\x81\x5b\x83\x60\x82\xab"}, // アーチき
};
inline const Arch* arch(const string& base) {
    for (auto& a : arches) if (base == a.item) return &a;
    return nullptr;
}
inline bool opens(const Scenery* kind) { return kind == &door || kind == &cracked || kind == &snag; } // a roof that DoorOpen takes away
// The disc's houses that BuildDestruction brings down, and what it leaves: a model that waits hidden on the same tiles.
inline constexpr Scenery ruin{"ruin", "Ruin", "bmap0202", "des_crm01", 3, 2, "", 0};
inline bool can_fall(const Scenery& kind) {
    const string model = kind.model;
    return model == "house_crm01" || model == "house_crm02" || model == "bar_crm01";
}
inline const Scenery& piece(const campaign::Place& p) { return p.kind == "door" ? door : p.kind == "wall" ? cracked : p.fells() ? snag : p.shoots() ? ballista : chest; } // of a closed place or a ballista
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
    Tile root() const { return {tile.x + (turn == 2 ? width() - 1 : 0), tile.y + (turn == 1 ? depth() - 1 : 0)}; } // of a trunk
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
    string own{};   // the record of a terrain with bonuses of its own, in place of `name`
    const Look* look = nullptr; // on a flat map
    const string& rules() const { return !above.empty() ? above : !own.empty() ? own : name; }
};

struct Plan {
    string map;       // the native map slot
    bool flat = false;
    bool fog = false; // fog of war, at some turn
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
