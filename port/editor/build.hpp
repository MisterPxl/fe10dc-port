// A format 2 campaign as files of the running game. Everything that mixes the campaign with the
// player's own disc is made here, in memory: a package never holds it. See docs/formats/campaign.md.
#pragma once

#include <array>

#include "formats.hpp"
#include "radiant.hpp"

namespace fe10::editor::rd {

// Saves hold record and flag positions. Raise this when the same project would give other ones.
constexpr int builder_version = 1;

// The game finds the battle model of a class by its ID, in a table of the disc. New class ID, the disc's class
// it looks like, and the only weapon type it does with: a position in weapon_types, -1 for all the others.
struct ClassLook { string job, base; int weapon = -1; };

// What the host tells the game about promotion.
struct Promotion {
    bool lines = false;      // the project has its own line of classes: the tiers of the disc do not count
    bool by_item = false;    // never by a level
    std::vector<std::pair<string, std::vector<string>>> items; // the classes that an item promotes, when not all
};

// Someone with a battle model of its own, which files of the campaign hold in zu/FOLDER, and zu/FOLDER_sky for one that
// flies. The motions stay those of the disc's folder zu/FROM.
struct OwnModel { string person, folder, from; };

// A weapon that does more than its record says: one of weapon_effects but `drains`, which the game knows, or magic.
struct Weapon { string id, effect; bool magic = false; };

// A new item, the disc's item that it copies, and the one whose effect it has: the copied one, but for a staff that enrages or warps.
struct ItemUse { string item, base, effect; int raises = 0; }; // raises: which number of its target, see campaign::raises

// A shop for those who carry an item: the script of its chapter, its tile in the scene, and the item.
struct Members { string script; int x, y; string item; };

// An arena: the script of its chapter, its tile in the scene, whom one can meet, the weapons it lends, and the classes that
// others are promoted to, which only meet each other.
struct Arena {
    struct Opponent { string person; int level; bool higher; std::array<int, 8> growths; }; // in percent, in the order of stat_names
    string script;
    int x, y;
    std::vector<Opponent> opponents;
    std::vector<string> weapons, higher;
};

struct Built {
    Files files; // by disc path
    // Items that need the effect of another one when used. The game finds an effect by the name <IID>_UFX, which only the host
    // can register.
    std::vector<ItemUse> effects;
    std::vector<ClassLook> looks;
    Promotion promotion;
    std::vector<Weapon> weapons; // those that the host has to help
    std::vector<std::pair<string, string>> people; // new character ID, copied character ID
    std::vector<OwnModel> models;
    std::vector<Members> members;
    std::vector<Arena> arenas;
    std::vector<string> notes; // what this disc cannot show: not an error for a player, one for the author
};

// Returns an error for the designer, or nothing. `out` is unchanged on failure. `alone` is for a project of one
// chapter, tried from the editor: its number on screen. The script then stops at the victory, on the map.
// `art` reads the pictures and the music of the project, by their path in art/.
string build(const Project& project, const Disc& disc, const Disc& art, Built& out, int alone = 0);

// FE10Data.cms, uncompressed: one more record per character, class and item at the end of their
// tables, and one chapter record per chapter. records.cpp
string add_records(Image& data, const Project& project, const std::map<string, int>& icons = {}); // of items, by ID
std::map<string, int> icon_numbers(const Image& data); // by IID_*
// The bonuses of the terrains that have their own: each takes over one record of own_terrains. records.cpp
string add_terrains(Image& data, const Project& project);
struct Slot { string script, map; }; // of a chapter record: C0101 and bmap0101
// The 3D scenes of the fights, by the terrain of the unit that is attacked.
string add_fights(Image& data, const Project& project, const std::vector<Slot>& slots);
string terrain_label(const Terrain& t); // of its name in Mess/e_common.m
int person_level(const Image& data, const string& pid); // 1 for an unknown one
int movement_of(const Image& data, const string& jid);  // the kind of movement of a class, -1 for an unknown one
bool enters(const Image& data, const string& terrain, int movement); // by its name in TerrainData. True for an unknown one
inline string face_name(const string& id) { return "own_" + id + ".cms"; } // in Face/. No file of the disc starts so
inline string large_face_name(const string& id) { return "own_L_" + id + ".cms"; }
string person_face(const Image& data, const string& pid); // FID_*, empty for an unknown one

// What the player's disc holds, to place it in a chapter as it is. records.cpp
struct Catalog {
    struct Look { string folder, texture; }; // of the map model: ymu/FOLDER/pack.cmp and TEXTURE.tpl. Empty: unknown
    struct Job {
        string id, name, weapon; // the one to give, empty when none is needed or known
        int move, hp, cap;
        bool natural = false;    // the game arms its units itself
        bool transforms = false; // needs a second class: the builder only copies that one
        Look look{};
        std::map<string, string> start{}; // the weapon ranks it begins with, by weapon type
        string claws{};          // of a beast: what its copy in a campaign has to carry
    };
    struct Person {
        string id, name, job;
        int hp;             // added to that of the job
        bool generic;
        bool named = false; // someone of the story, not a soldier of an army
        Look look{};
    };
    struct Gear { string id, name, type, rank; int uses, price; };
    std::vector<Job> jobs; // sorted by name, as the others
    std::vector<Person> people;
    std::vector<Gear> gear;
    // What a copy of a record starts from. `stats` of a class are its bases; those of a person are added to them.
    std::map<string, Values> values; // by record ID
    std::map<string, std::map<string, int>> terrain; // terrain_numbers of each preset of `grounds`
    std::vector<Record> skills;      // those players see, by name
    std::vector<Record> music;       // BGM_* and title, in the order of the Sound Room
    const Job* job(const string& id) const;
    const Person* person(const string& id) const;
    const Gear* item(const string& id) const;
};
// Returns an error, or nothing.
string read_catalog(const Disc& disc, Catalog& out);

// Names in the game. They are lowercase after the prefix; those of the disc never are.
inline string pid(const string& id) { return "PID_" + id; }
inline string jid(const string& id) { return "JID_" + id; }
size_t weapon_type(const string& type); // position in weapon_types. records.cpp
string weapon_kind(const string& word); // of weapon_types, for a Gear::type of the disc. Empty: no weapon
bool in_triangle(const string& kind); // of weapon_types: whether the weapon triangle counts it
bool sells(const string& shop, const string& type); // whether this kind of place has a page for it, for a Gear::type. records.cpp
inline string iid(const string& id) { return "IID_" + id; }
inline string fid(const string& id) { return "FID_" + id; }
inline string large_fid(const string& id) { return "FID_L_" + id; } // the game looks for "FID_L_"
inline string flag_name(const string& id) { return "C_" + id; }
// Of the texts of the goals of chapter n. The game keeps each label in 12 bytes with its end (chapterWinTermSet,
// chapterLoseTermSet), too short for the ID of a chapter.
inline string goal_label(const string& kind, size_t n) { return kind + "_c" + std::to_string(n + 1); }
inline string win_label(size_t n) { return goal_label("MW", n); }
// The defeats, in the order of the screen: the units, then the turn limit.
inline std::vector<string> defeat_labels(const Chapter& c, size_t n) {
    std::vector<string> out{goal_label("ML", n)};
    for (size_t i = 0; i < c.also_lost.size(); ++i) out.push_back(goal_label("ML" + std::to_string(i + 1), n));
    if (c.limit) out.push_back(goal_label("MLT", n));
    return out;
}
constexpr size_t longest_id = 15; // the longest item name of the disc has 19 bytes

constexpr int ending_slot = 55;      // CFINAL
// The number of a chapter of the project, from 0, in the game. After the slots of the disc come new ones, past CFINAL.
constexpr int slot_number(size_t chapter) { return int(chapter) + (chapter < campaign::disc_chapters ? 1 : 2); }
static_assert(slot_number(campaign::disc_chapters) == ending_slot + 1 && slot_number(campaign::most_chapters - 1) == 0x4f); // 0x50: the first tutorial
// The slots of the disc in play order, then those that the builder can add; empty when the data has an unknown layout.
std::vector<Slot> chapter_slots(const Image& data);

} // namespace fe10::editor::rd
