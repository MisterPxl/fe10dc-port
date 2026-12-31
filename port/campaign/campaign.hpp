// Source format for hand-authored projects. No runtime handles or game table indices.
#pragma once

#include <algorithm>
#include <filesystem>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace fe10::campaign {

struct Record {
    std::string id, name;
};

// Names in a project, in the order of the game's own tables.
inline constexpr const char* stat_names[]{"hp", "str", "mag", "skl", "spd", "lck", "def", "res", "con"};
inline constexpr size_t grown_stats = 8; // con neither grows nor has a cap
inline constexpr const char* weapon_types[]{"sword", "lance", "axe", "bow", "knife", "strike",
                                            "fire", "thunder", "wind", "light", "dark", "staff"};
inline constexpr const char* weapon_ranks[]{"E", "D", "C", "B", "A", "S", "SS"};
inline constexpr const char* weapon_numbers[]{"might", "hit", "crit", "weight"};
inline constexpr const char* terrain_numbers[]{"avoid", "def", "res", "heal"};
// Kinds of units that a weapon can be effective against.
inline constexpr const char* effective_kinds[]{"armor", "horse", "flier", "beast", "dragon"};
// What a weapon does beside its numbers. drains: who strikes gets the damage as HP. pierces: as if the target had no defense, or no resistance.
// halves: half of the HP the target has, whatever the statistics, and never a critical hit. backfires: may strike its user instead.
// The others are for a staff. enrages: its target attacks whoever is near, for five turns. warps: sends an ally to a tile.
inline constexpr const char* weapon_effects[] = {"drains", "pierces", "halves", "backfires", "enrages", "warps",
                                                   "raises-attack", "raises-defense", "raises-critical", "raises-avoid"};
// Which number of an ally a staff raises for a turn, by 10: 1 to 4 in the order above, or 0.
inline int raises(const std::string& effect) {
    for (int i = 0; i < 4; ++i) if (effect == weapon_effects[6 + i]) return i + 1;
    return 0;
}
inline bool for_staff(const std::string& effect) { return effect == "enrages" || effect == "warps" || raises(effect); }
// Who pays a cost to enter a terrain.
inline constexpr const char* terrain_walkers[]{"foot", "armor", "mage", "rider", "flier", "thief", "brigand"};
// The ground texture of a terrain on a flat map.
inline constexpr const char* terrain_looks[]{
    "grass", "grass-stony", "grass-dry", "straw", "field", "leaves", "leaves-yellow", "leaves-dark", "earth",
    "earth-dark", "earth-red", "dust", "gravel", "rubble", "cobbles", "cobbles-light", "cobbles-grass", "bricks",
    "slabs", "slabs-dark", "sand", "sand-flat", "rock", "rock-dark", "rock-brown", "rock-pale", "snow",
    "snow-patches", "embers", "ash", "water", "water-deep", "water-dark", "water-muddy", "swamp"};
// Where a fight on a terrain takes place.
inline constexpr const char* terrain_fights[]{"plain", "forest", "mountain", "cliff", "river", "bridge", "marsh", "desert",
                                              "snow", "village", "town", "rampart", "hall", "cave"};
// What a unit that is not the player's does in its turn. The first one is that of a unit without `ai`.
inline constexpr const char* unit_ai[]{"advance", "near", "wait", "hold", "idle", "walk", "raid"};

// Format 2: what a new record changes in the record of the disc it copies. What is absent stays as it is there.
struct Values {
    int level = 0;                                  // character, 0 when absent
    std::map<std::string, int> stats{};             // character, when the campaign starts. HP has its own field
    std::map<std::string, int> growths{};           // character, in percent
    std::map<std::string, int> caps{};              // class
    std::map<std::string, int> gains{};             // class: what a unit gains as it is promoted to it
    std::optional<int> sight{};                     // class: the tiles that a unit sees in the fog of war
    std::map<std::string, std::string> ranks{};     // by weapon type: a character's own, or the highest of a class
    std::optional<std::vector<std::string>> skills{}; // SID_*, those a player sees. Character and class
    std::map<std::string, int> weapon{};            // item
    std::string rank{};                             // item
};
struct Class : Record {
    int move;
    std::string radiant{}; // Optional projection preset, never a game pointer. Format 1
    std::string base{};    // Disc record to copy, JID_*. Format 2
    Values own{};
    std::map<std::string, std::string> looks{}; // Format 2, by weapon type: JID_* it looks like with one in hand
    std::string promotes{}; // Format 2: the class of the project that comes after it. Empty: see own_promotions
};
// Format 2: the parts of a portrait that move. A PNG in art/ with the frames one under the other, each drawn over the
// portrait at the same place, in its own pixels.
struct Frames {
    std::string picture{}; // empty: they do not move
    struct { int x = 0, y = 0; } at{};
};
struct Character : Record {
    std::string class_id;
    int hp;
    std::string base{}; // PID_*. Format 2
    Values own{};
    std::string portrait{}; // Format 2: a PNG in art/. Empty: the face of `base`
    Frames mouth{};         // open, half open, closed, then the same three with a smile
    Frames eyes{};          // open, half open, closed
    std::vector<std::string> models{}; // Format 2: recipes in art/ for the battle model, the first with motions for the
                                       // weapon in hand. None: that of the class, or of `base`
};
struct Item : Record {
    int uses;
    std::string radiant{};
    std::string base{}; // IID_*. Format 2
    Values own{};
    std::string icon{}; // Format 2: a PNG in art/. Empty: the icon of `base`
    std::optional<int> price{}; // Format 2: of a new one, with all its uses. Without it, each use costs what it does in `base`
    std::string only{}; // Format 2: the one character who can use this weapon. Empty: as `base`
    std::vector<std::string> effective{}; // Format 2: of effective_kinds, in place of those of `base`
    bool reaver = false; // Format 2: turns the weapon triangle around
    bool magic = false; // Format 2: strikes the resistance, with half of the strength, never critically
    std::string effect{}; // Format 2: one of weapon_effects
    std::vector<std::string> classes{}; // Format 2: those it can promote. Empty: all that can be. Only of promotion_items
};
struct Terrain : Record {
    std::string radiant{};
    std::map<std::string, int> own{}; // Format 2: by terrain_numbers, in place of those of `radiant`
    std::map<std::string, int> costs{}; // Format 2: by terrain_walkers, in place of those of `radiant`. 0: cannot enter
    std::string fight{}; // Format 2: one of terrain_fights, in place of that of `radiant`
    std::string look{}; // One of terrain_looks, in place of that of `radiant`. Only on a flat map
    // Whether the rules differ from those of `radiant`. The look is only a picture.
    bool changed() const { return !own.empty() || !costs.empty() || !fight.empty(); }
};

struct Tile { int x, y; };
// How many of some flags are set: `most` of them and no more, or `least` of them and no fewer. Without flags, no condition.
struct Tally {
    std::vector<std::string> of{};
    int most = -1, least = 0; // one of the two: most from 0 on, or least from 1 on
    bool operator==(const Tally& other) const { return of == other.of && most == other.most && least == other.least; }
};
struct Unit {
    std::string id, character, side;
    Tile position;
    std::vector<std::string> items;
    // Format 2, player side only: join, forced, or free (then without a character).
    std::string deploy{};
    std::string ai{}; // Format 2, the other sides: one of unit_ai, or empty
    int turn = 0;     // Format 2: arrives as this turn starts. 0: there from the start
    std::optional<Tile> to{}; // Format 2: where the ai "walk" goes, and nobody else
    std::string drop{}; // Format 2, the other sides: the one of its items that it leaves to whoever defeats it
    bool enemy_phase = false; // Format 2, the other sides: arrives as the enemies' phase of its turn starts, after the player's
    std::string flag{}, unless{}; // Format 2, with a turn, the other sides and who joins: comes only if this flag is set then, or not set
    Tally counted{};              // and if so many of these are

    bool same_condition(const Unit& other) const { return flag == other.flag && unless == other.unless && counted == other.counted; }
    bool sometimes() const { return !flag.empty() || !unless.empty() || !counted.of.empty(); } // whether it comes is only known in the game
    int arrival() const { return 2*turn + enemy_phase; } // in order. Units of one tile have one each
    int seen() const { return turn + enemy_phase; } // the first turn of the player with this unit
    void players() { // of the player now, who has no such arrival
        if (enemy_phase && turn == 1) turn = 0;
        enemy_phase = false;
        flag.clear(), unless.clear(), counted = {};
    }
};
struct Reach {
    std::string unit;
    Tile target;
    std::string kind = "reach"; // format 2: seize, arrive or escape
};
// One unit of a line of the dialogue that walks. Those of one line walk together.
struct Walk {
    std::string unit;
    Tile to;
    bool leave = false; // and goes off the map there
};
// The world map of a scene. All places on it are pixels of its picture.
struct View { Tile at; int height; };          // the camera: what stands in the middle, and how much of the picture is seen from top to bottom
struct Mark { Tile at; std::string color; };   // a light that blinks: one of map_colors
struct Route { std::vector<Tile> points; std::string color; }; // an arrow that grows from the first point to the last: one of the first three
inline constexpr const char* map_colors[]{"red", "green", "blue", "yellow"};
inline constexpr size_t route_colors = 3, most_marks = 20, most_routes = 8; // that the game knows, the last two at once
inline constexpr size_t most_points = 16; // of a route
inline constexpr char dark[] = "black";         // instead of a picture
inline constexpr char disc_map[] = "tellius";  // the only map of the disc that a project can name
struct Dialogue {
    std::string trigger, speaker, text; // start, victory, defeat or, in format 2, intro, outro or the ID of a moment
    std::string flag{}; // Format 2: shown only when this flag is set
    std::string side{}; // Format 2: left or right, where the speaker's portrait stands. Empty: a window without one
    // Format 2: a scene in front of a picture, until the next one or the end of the trigger. `side` is then one of
    // scene_places, and whoever has a place keeps it. A line without text only moves people.
    std::string background{}; // a PNG in art/, s/NAME of the disc, or dark
    std::string illustration{}; // the same, whole on the screen: nobody stands in front of it
    std::string music{};      // BGM_* of the disc, from this picture on. Only in the intro and the outro
    std::string mood{};       // smile, for this line
    std::string eyes{};       // closed or half, for this line
    bool leave = false;       // the speaker goes away
    // Format 2: units cross the map, and the next line waits for them. Such a line has only `trigger`, `flag` and `unless` besides.
    std::vector<Walk> walks{};
    // Format 2: a scene on a world map, as in front of a `background`, in the intro and the outro only. What the line does
    // on the map comes before what it says.
    std::string map{};                          // a PNG in art/, or disc_map: it starts the scene
    std::optional<View> view{};                 // where the camera goes, or stands with `map`
    std::optional<std::vector<Mark>> marks{};   // instead of those before. An empty list takes them away
    std::optional<Route> route{};               // stays until the scene ends
    std::string unless{};                       // Format 2: not shown when this flag is set
    bool sometimes() const { return !(flag + unless).empty(); }
    bool same_condition(const Dialogue& other) const { return flag == other.flag && unless == other.unless; }
    bool opens() const { return !(background + illustration + map).empty(); } // a scene
    bool on_map() const { return view || marks || route; }
};
inline constexpr const char* scene_places[]{"far-left", "mid-left", "left", "center", "right", "mid-right", "far-right"};
inline constexpr size_t most_on_stage = 5; // that the game keeps
bool scene_only(const std::string& trigger); // intro and outro: no map to speak on
// Format 2: when lines of dialogue play in the middle of a chapter. Once each.
struct Moment {
    std::string id, kind; // turn, area, talk, battle, death or arrival
    bool flagged() const { return kind != "turn" && kind != "death" && kind != "arrival"; } // the others happen once by themselves
    int turn = 0;         // as the player's phase of this turn starts
    Tile position{0, 0};  // of an area, its top left tile: a player unit ends its move in it
    int width = 1, height = 1;
    std::string unit{};   // talk: the player unit who speaks to `with`. battle: the enemy. death: who falls. arrival: who comes
    std::string with{};   // battle: the player unit who fights it, or empty for any other
    bool joins = false;   // talk: `with`, who is not the player's, joins the army after the lines
    std::vector<std::string> sets{}; // flags of the campaign, after the lines
    std::vector<Tile> opens{};       // doors of the chapter, after the lines
    std::string item{};   // area: for the unit, after the lines
    int chance = 0;       // area with an item: in percent, each time a unit without SID_STEAL ends its move there. 0: always found
    std::vector<std::string> also{}; // talk that joins: the other units who join with `with`, if they still live
    bool recruits(const std::string& id) const { return joins && (with == id || std::find(also.begin(), also.end(), id) != also.end()); }
};
// Format 2: a tile where a player unit can do something of its own. Once in the chapter, except in a shop.
struct Place {
    std::string kind; // visit, armory, vendor, secret, arena, chest, door, wall, tree or ballista
    Tile position;
    std::string speaker{}; // a character, or empty: the text shows no name
    std::string text{};    // of a visit only
    std::string item{};    // for the unit, or empty. A chest always has one, a door, a wall and a tree never. What a ballista shoots with
    int turn = 0;          // quarter turns of a door, a wall or a ballista
    int hp = 0;            // of a wall or a tree: attacks take them, and it falls at 0
    std::string unit{};    // of a visit: this player unit joins with it. With a turn of its own it comes then at the latest
    std::vector<std::string> stock{}; // of a shop: the items it sells. Of an arena: the weapons it lends
    bool sealed = false;             // a door that no unit opens, only a moment
    bool destroyable = false;        // a visit that a unit with the ai raid ends
    bool later = false;              // of a visit: its unit joins at the victory when it has not come
    int gold = 0;                    // of a visit: for the army
    std::vector<std::string> sets{}; // of a visit, or a door that a unit opens: flags of the campaign
    Tile to{};                       // of a tree: the tile beside it, which it falls on
    std::string terrain{};           // of a tree: what that tile is from then on
    std::string needs{};              // of a shop: the item that a visitor has to carry, or empty
    std::vector<std::string> opponents{}; // of an arena: characters
    bool arena() const { return kind == "arena"; }
    bool shop() const { return kind == "armory" || kind == "vendor" || kind == "secret"; } // secret: sells everything together
    bool closed() const { return kind == "chest" || turns() || fells(); } // keeps units out: they use it from the next tile
    bool turns() const { return kind == "door" || kind == "wall"; }
    bool fells() const { return kind == "tree"; }
    bool breaks() const { return kind == "wall" || fells(); }
    bool shoots() const { return kind == "ballista"; }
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
// A way from a won chapter to a later one, taken when every condition that it has holds.
struct Way {
    std::string to{};                 // empty: to the ending of the campaign
    std::string flag{}, unless{};
    std::vector<std::string> flags{}; // of these flags,
    int most = 0;                     // so many may be set and no more
    int turns = 0;                    // the chapter was won in so many turns at most, or 0
    std::vector<std::string> levels{}; // characters whose levels, added up,
    int least = 0;                     // must reach this
    std::vector<std::string> gained{}, above{}; // the first ones must have gained more levels since they joined than the others
    std::string ask{}, yes{}, no{};    // a question to the player, the last condition
    bool sure() const { return flag.empty() && unless.empty() && flags.empty() && !turns && levels.empty() && gained.empty() && ask.empty(); }
};
struct Chapter : Record {
    std::vector<std::vector<std::string>> map;
    std::vector<Unit> units;
    std::optional<Reach> reach; // a victory on a tile
    std::string lose_if_lost;
    std::vector<Dialogue> events;
    std::optional<Scene> radiant{};
    std::vector<std::string> sets{}; // Format 2: flags set by the victory
    std::string prize{};             // Format 2: item that the victory gives to `lose_if_lost`
    std::vector<std::vector<int>> heights{}; // of tile corners, in tenths of a tile: one row and column more than map. Empty: level
    std::vector<Prop> props{};
    std::vector<Place> places{};
    std::vector<Moment> moments{};
    // Format 2. The other victories, one at most: an enemy to defeat, or the turns to hold out.
    std::string boss{};
    int survive = 0;
    int bringer(const std::string& unit) const { // the visit that brings this unit, or -1
        const auto at = std::find_if(places.begin(), places.end(), [&](auto& p) { return p.unit == unit; });
        return unit.empty() || at == places.end() ? -1 : int(at - places.begin());
    }
    bool recruits(const std::string& unit) const { // in a talk, from another side
        return std::any_of(moments.begin(), moments.end(), [&](auto& m) { return m.recruits(unit); });
    }
    bool joins_later(const Unit& u) const { // at the victory, if it has not come before
        const int visit = bringer(u.id);
        return u.deploy == "join" && (u.turn || (visit >= 0 && places[size_t(visit)].later));
    }
    bool late(const Unit& u) const { return u.turn || bringer(u.id) >= 0; } // not there from the start
    bool rout() const { return !reach && boss.empty() && !survive; }
    // Format 2. The other defeats: more units to keep alive, and the last turn. 0: no limit.
    std::vector<std::string> also_lost{};
    int limit = 0;
    std::string music{}; // Format 2: of the map. BGM_* of the disc, or a WAV in art/. Empty: that of the disc's chapter at this place
    std::vector<Way> next{}; // Format 2: the first that can be taken. None: the next chapter of the project
    std::vector<std::string> departs{}; // Format 2: characters who leave the army for good after the victory
    bool goes_on() const { return next.empty() || !next.back().sure(); } // to the next chapter of the project, perhaps
    int fog = 0; // Format 2: the turn that starts with fog of war, until the end of the chapter. 0: none
    bool preparations = false; // Format 2: before the battle, the player chooses who takes the free places
    bool keeps(const std::string& unit) const { // a defeat if it dies
        return unit == lose_if_lost || std::find(also_lost.begin(), also_lost.end(), unit) != also_lost.end();
    }
    bool names(const std::string& unit) const { return keeps(unit) || unit == boss || (reach && reach->unit == unit); }
};
inline bool has(const std::vector<std::string>& ids, const std::string& id) { return std::find(ids.begin(), ids.end(), id) != ids.end(); }
inline bool own_music(const std::string& music) { return music.size() > 4 && music.compare(music.size() - 4, 4, ".wav") == 0; }
inline bool own_map(const std::string& picture) { return !picture.empty() && picture != disc_map; }
inline bool own_background(const std::string& picture) { return picture != dark && (picture.size() > 5 || (!picture.empty() && picture.rfind("s/", 0) != 0)); }
inline constexpr const char* promotion_items[]{"IID_MASTERPROOF", "IID_MASTERCROWN", "IID_HOLYCROWN"}; // of the disc
inline constexpr int strongest_wall = 100; // HP
inline constexpr size_t most_also_lost = 3; // with the first one and the turn limit, the five that a chapter record holds
inline constexpr size_t disc_chapters = 54; // before the ending, which has the number after them
inline constexpr size_t most_chapters = 78; // the numbers up to the first tutorial, less that of the ending
inline constexpr size_t most_played = 59;   // in one playthrough: a save has room for 60, and the ending may take one
inline constexpr int most_gold = 9999999;   // the game counts no further
inline constexpr int highest_price = 65535; // of one use
inline constexpr int farthest_sight = 20;   // of a class
inline constexpr int last_turn = 98;        // of a limit or a survival: the event comes one turn later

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
    int gold = 0;                     // Format 2: of the army, at the start of the first chapter
    bool promotion_by_item = false;   // Format 2: nobody is promoted by gaining a level
};

// Whether the project has its own line of classes: one without `promotes` is then the last of its line.
// The number of each chapter in its title: one more than the highest of those that lead to it. In a row, 1, 2, 3...; two routes count apart.
std::vector<int> shown_numbers(const Project&);
std::vector<size_t> earlier(const Project&, size_t chapter); // those that can come before this chapter, in play order
bool own_promotions(const Project& project);
bool promotes_units(const Item& item); // Whether it is a copy of one of promotion_items

// Whether every system can have a file of a project at this relative path.
bool portable_path(const std::string& path);

// Validates all declared sources in a local project. No script execution or VFS mounts.
std::optional<Project> load(const std::filesystem::path& root, std::string& error);

// Known representation limits only. Passing these checks does not imply playability.
std::vector<std::string> fe10_limits(const Project& project);

} // namespace fe10::campaign
