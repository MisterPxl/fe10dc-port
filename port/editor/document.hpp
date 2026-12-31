#pragma once

#include "project_io.hpp"

#include <algorithm>
#include <cstdint>
#include <deque>
#include <string>

namespace fe10::editor {
namespace rd { struct Catalog; }
using namespace campaign;
namespace fs = std::filesystem;
using std::string;

enum class Table { Characters, Classes, Items, Terrain };
inline bool same(Tile a, Tile b) { return a.x == b.x && a.y == b.y; }
inline bool inside(const Chapter& c, Tile t) {
    return t.y >= 0 && t.x >= 0 && size_t(t.y) < c.map.size() && size_t(t.x) < c.map[t.y].size();
}
// The unit of a tile, or -1. Where several arrive one after the other: the one with this ID, or else the first to come.
inline int occupant(const Chapter& c, Tile t, const string& id = {}) {
    int first = -1;
    for (size_t i = 0; i < c.units.size(); ++i) {
        const auto& u = c.units[i];
        if (!same(u.position, t)) continue;
        if (!id.empty() && u.id == id) return int(i);
        if (first < 0 || u.arrival() < c.units[size_t(first)].arrival()) first = int(i);
    }
    return first;
}
bool can_move(const Chapter&, int unit, Tile); // to another tile, where nobody arrives at the same time
string arrival_name(const Unit&); // "From the start", "Turn 3"

inline int place_at(const Chapter& c, Tile t) { // or -1
    for (size_t i = 0; i < c.places.size(); ++i)
        if (same(c.places[i].position, t)) return int(i);
    return -1;
}
// A chest, a door, a cracked wall or a dead tree closes its tile: units open or attack it from the next one.
inline bool shut_at(const Chapter& c, Tile t) {
    const int i = place_at(c, t);
    return i >= 0 && c.places[size_t(i)].closed();
}
// A dead tree falls on this tile.
inline bool falls_on(const Chapter& c, Tile t) {
    return std::any_of(c.places.begin(), c.places.end(), [&](auto& p) { return p.fells() && same(p.to, t); });
}
// What a shop asks for an item. More uses than the game can have do not overflow it.
inline int price_of(int each, int uses) { return int(std::min<int64_t>(int64_t(each)*uses, INT32_MAX)); }
inline const char* kind_name(const Place& p) { return p.kind == "chest" ? "Chest" : p.kind == "door" ? "Door" : p.kind == "wall" ? "Cracked wall" : p.fells() ? "Dead tree" : p.kind == "ballista" ? "Ballista" :
                                                          p.kind == "armory" ? "Armory" : p.kind == "vendor" ? "Vendor" : p.kind == "secret" ? "Secret shop" : p.arena() ? "Arena" : "Visit"; }
// Whether somebody must be able to stand here: a unit, the goal, a visit or a shop.
inline bool needed(const Chapter& c, Tile t) {
    return occupant(c, t) >= 0 || (c.reach && same(c.reach->target, t)) || (place_at(c, t) >= 0 && !shut_at(c, t));
}

template<class T>
int find_id(const std::vector<T>& records, const string& id) {
    for (size_t i = 0; i < records.size(); ++i)
        if (records[i].id == id) return int(i);
    return -1;
}

template<class T>
string unique_id(const std::vector<T>& records, const string& base) {
    for (int i = 1; ; ++i) {
        string id = base + "_" + std::to_string(i);
        if (find_id(records, id) < 0) return id;
    }
}

Project blank();
Chapter blank_chapter(const Project&);
// Changes the kind of the victory and picks what the new one needs. Returns what is missing, or nothing.
string set_victory(Chapter&, const string& kind, Tile tile);
string victory_kind(const Chapter&);
// A moment lives as long as a line of the dialogue plays at it. The first adds one for a line that has another trigger.
void add_moment(Chapter&, int line);
void drop_silent_moments(Chapter&);
void drop_silent_moments(Project&, int chapter); // whoever would have joined in one of them leaves the army
int moment_of(const Chapter&, const string& trigger); // or -1
string moment_name(const Moment&); // short: Turn 3, Area, Talk, Battle, Last words
// Changes the kind of a moment and picks what the new one needs. Returns what is missing, or nothing.
string set_moment(Chapter&, int moment, const string& kind, Tile tile);
// Whether the unit of another side that a talk names joins the army after it. Keeps the army in step. Returns why not, or nothing.
string set_joins(Project&, int chapter, int moment, bool joins);
// The same for another unit, who joins in this talk with the one it names.
string set_also(Project&, int chapter, int moment, const string& unit, bool joins);
// Whether a talk or a battle can name this unit: nobody else in the chapter has its character.
bool singular(const Chapter&, const Unit&);
// The line after `line` in a conversation, without a text yet: at the same moment and under the same condition. Of the
// last two people who spoke, the other one says it.
Dialogue reply(const Project&, const Chapter&, int line);
// Gives a line to somebody else, who speaks from where they stood last. In a scene a newcomer takes a free place; on the
// map the side across from the line before, if that has a portrait.
void recast(Chapter&, int line, const string& speaker);
// Who can say a line, for a key that goes through them: those of the same moment, of the chapter, then its units.
std::vector<string> voices(const Chapter&, int line);
// One more unit walks in a line of the dialogue: the first that can, to `tile` or else to the free tile nearest to it.
// Returns what is missing, or nothing.
string add_walk(Chapter&, int line, Tile tile);
string walk_text(const Project&, const Chapter&, const Dialogue&); // who goes where, on one line
string unit_name(const Project&, const Unit&);
string unit_label(const Project&, const Chapter&, const Unit&); // with its tile too when others here have the same name
bool can_resize(const Chapter&, int width, int height);
// New tiles get `terrain` and the height of the old edge.
void resize(Chapter& c, int w, int h, const string& terrain);
// Puts a whole tile at one height, in tenths of a tile. Its neighbours share corners and become slopes.
// The first change puts the rest of the map at `ground_level`, so that a river can go down.
constexpr int ground_level = 10, highest = 100;
bool set_height(Chapter& c, Tile tile, int height);
int height_at(const Chapter& c, int x, int y); // of a corner
int prop_at(const Chapter& c, Tile tile); // or -1. An unknown model counts as one tile
bool barred(const Chapter& c, Tile tile); // a chest, a door, a cracked wall, a dead tree or a piece of scenery stands here that keeps units on foot out
// Turns a dead tree, clockwise, to the next tile that it can fall on. False when there is none other.
bool turn_tree(const Chapter&, Place& tree);
string crossing(const Project&); // the terrain that a new tree leaves: a bridge, or else a road or a plain
// Whether a prop fits: on the map, clear of units, of the goal, of places and of the others, except `except`.
bool fits(const Chapter& c, const Prop& prop, int except = -1);
bool move_unit(Chapter&, int index, Tile);
void rename_refs(Project&, Table, const string& from, const string& to);
// Puts a unit on a side. In format 2 this also keeps `deploy`, the inventory and the army in step:
// - a player unit joins the first time and is forced in later chapters, unless `deploy` says otherwise.
//   Its character enters the army. A forced unit has no items of its own, a free place no character either;
// - any other unit has no `deploy`. Its character leaves the army, unless a player unit still needs it or it joins in a talk.
// A unit without a character that needs one gets the first that fits. Returns an error, or nothing.
string deploy_unit(Project&, int chapter, int unit, const string& side, const string& deploy = {});
// Format 2: whether a character already stands on a side, in any chapter. Whoever joins in a talk counts as a player unit.
bool deployed(const Project&, const string& character, bool player);
bool joined_before(const Project&, int chapter, const string& character); // the army, in an earlier chapter
void remove_chapter(Project&, int chapter); // and the ways that lead there
void rename_flag(Project&, const string& from, const string& to);
bool flag_used(const Project&, const string& flag);
struct Link { string label, path; };
std::vector<Link> references(const Project&, Table, const string& id);

// A project names a record of the player's disc (PID_, JID_, IID_) in `base`. These add the records that
// place such a unit, or find the ones already there, and return their ID; empty for an unknown record.
string adopt_person(Project&, const rd::Catalog&, const string& pid);
string adopt_class(Project&, const rd::Catalog&, const string& jid); // a new character each time
string adopt_item(Project&, const rd::Catalog&, const string& iid);
// The weapon of the project for a character who gets none by hand: one that it can use, of the best type of its class
// and of the lowest rank. Empty when there is none, or for a class that fights with a natural weapon.
string weapon_for(const Project&, const rd::Catalog&, const Character&);
// Adds a copy of a record right after it, with an ID of its own. A copied character is not in the army.
void duplicate(Project&, Table, int record);
// Puts a unit on a tile: a person or a class of the disc, or a character of the project, with its `weapon_for`.
// On a unit, takes its place: the ID, side and tile stay. In format 2 also `free_place`, and the army follows.
// Returns the unit, or -1.
constexpr char free_place[] = "*free";
int place_unit(Project&, int chapter, const rd::Catalog&, const string& record, Tile, const string& side, const string& picked = {}); // of several units on the tile
// The character of one unit, as a record of its own: a change to it must not reach the unit's neighbours.
Character& own_character(Project&, int chapter, int unit);
// Another class of the disc for one unit, with the HP that comes with it and its `weapon_for`.
bool reclass(Project&, int chapter, int unit, const rd::Catalog&, const string& jid);

// Use the reader's file and JSON pointer convention for references and
// diagnostics. Resolve paths against the current document before navigating.
struct Location {
    enum Kind { Campaign, Database, Settings, Cell, Event } kind;
    int chapter = 0, index = 0;
    Table table = Table::Characters;
    Tile tile{};
};
Location locate(const Project&, const string& path);

// Why the game cannot show the map of a chapter with its units, or nothing. Dialogue is not on the map.
string scene_problem(const Project&, int chapter);

// Record before the first change in a stroke or text field. Each history state
// has a unique serial, so undo, redo and branching respect the saved version.
class Document {
public:
    Project project{};
    int chapter = 0;
    bool example = false;
    string problem;
    string unplayable; // the scene_problem of the selected chapter
    std::vector<string> limits;

    const fs::path& root() const { return files.root(); }
    Chapter& current() { return project.chapters.at(chapter); }
    const Chapter& current() const { return project.chapters.at(chapter); }
    bool army() const { return project.format == 2; } // the campaign keeps its army, flags and own records
    bool dirty() const { return version != saved; }
    uint64_t edition() const { return version; } // another one after each step
    bool can_undo() const { return !past.empty(); }
    bool can_redo() const { return !future.empty(); }
    void create();
    string open(const fs::path& path, bool is_example = false);
    string save(const fs::path& destination = {});
    // Another program may write the project while it is open. See ProjectFiles.
    string stamp() const { return example ? string{} : files.stamp(); }
    std::vector<string> outside() const { return example ? std::vector<string>{} : files.changed(); }
    // Takes the project as it is on disk, as one step that undo takes back. Returns why it cannot be read, or nothing.
    string reload();
    void overrule(); // the next save replaces what the other program wrote
    void before_change(uint64_t group = 0);
    void end_group() { active = 0; }
    void undo();
    void redo();
    void refresh();
    void recheck() { changed = true; } // the disc has changed what the project can name
    // Commit operations which depend on validation, such as ID changes.
    string replace(Project candidate);
    // The same for a step that may leave or find the project broken. The reader's error stays in `problem`.
    void force(Project candidate);

private:
    struct State { Project project; int chapter; uint64_t version; size_t cost; };
    ProjectFiles files;
    std::deque<State> past, future;
    uint64_t version = 1, saved = 1, next = 1, active = 0;
    size_t cost = 0, past_bytes = 0;
    int planned = -1; // the chapter of `unplayable`
    bool changed = true;
    void travel(std::deque<State>& from, std::deque<State>& to);
};
} // namespace fe10::editor
