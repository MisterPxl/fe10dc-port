#include "campaign_host.hpp"

#include "fe10/endian.h"
#include "fe10/json.hpp"
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"
#include "fe10/vfs.hpp"
#include "pack.hpp"
#include "project_io.hpp"
#include "../mods/service_util.hpp"

#include <SDL3/SDL_messagebox.h>

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <optional>
#include "fe10/names.h"

extern "C" {
void* fe10_alloc(size_t size, size_t align);          // memory the game can point to, never freed
void* residentDataFindByName(const char* name);                  // the game's name registry
void residentSymbolAdd(const char* name, void* data);       // adds a name; keeps the pointer to it
void* itemRecordByName(char* id);                          // the record of an item
void* personRecordByName(char* id);                          // the record of a person
extern void* (*fe10_item_original)(void* item);       // where the game knows an item by its ID: keys, healing staves
extern void* (*fe10_item_look)(void* item);           // in battleWeaponByItemId, which finds the model of a weapon
extern void* (*fe10_person_original)(void* person);   // where the game knows someone by the ID: battle colors
extern const char* (*fe10_unit_look)(void* unit, int use); // in unitAnimSetName, what a unit looks like
extern void* (*fe10_unit_model)(void* unit, void* entry, int flag); // in battleUnitRecordForUnit, the battle model of a unit
extern uint8_t *lbl_804CB650, *lbl_804CB654;           // FE10BUnit and FE10BAnimData, tables of FE10Battle.cms
int bufReadBE16(uint8_t** at);                         // reads a number of such a table and goes on to the next
extern int (*fe10_promotes)(void* unit, void* item);  // in unitCanUsePromoteItemBasic and unitCanUsePromoteItemForItem, whether an item can promote a unit
extern int fe10_promotion_by_item;                    // in unitExpUntilLevelCap, no experience for a promotion
extern void (*fe10_ai_unit)(void* unit);               // in procCpSetupOrderRun, before the computer moves a unit; 0 after the last one
extern int fe10_everyone_hostile;                     // in disposFilesLoad, for as long as it is set
extern void (*fe10_raised_numbers)(void* a, void* d, int final); // in battleStatsPrepare, for both sides of a fight
extern int (*fe10_item_raises)(void* item);            // in itemUseMShield, what a copy of the staff does instead
extern int (*fe10_may_use)(void* unit, void* item);    // in unitCanUseItem
int unitHasHeronSongSkill(void* unit);                // SID_GALLDRER
int fe10_raised(void* status);                        // what such a staff has raised for a unit, 1 to 4, or 0
int fe10_enraged(void* status);                       // in unitStatusClearAll, whether the status word of a unit (+0x110) says so
void* residentSymbolFind(const char* name);                  // the game's records by name, 0 without one
extern int (*fe10_weapon_strike)(void* a, void* d);   // in battleBlowResolve, for each strike before it takes HP
extern void (*fe10_weapon_effects)(void* a, void* d); // in battleStatsPrepare, when the numbers of both sides of a fight are ready
void* battleUnitUsableWeaponSlotOrDefault(void* side);                        // the item that a side of a fight strikes with
int randPercentCheck(int rate);                             // whether something happens that does so `rate` times in 100
int16_t unitEffectiveStrength(void* unit);                      // its strength
int16_t unitEffectiveLuck(void* unit);                      // its luck
int16_t unitEffectiveDefense(void* unit);                      // its defense
int16_t unitEffectiveResistance(void* unit);                      // its resistance
void* unitEquippedWeaponSlot(void* unit);                        // the slot of the weapon in hand
void* residentRecordFindByName(const char* aid);                   // the map model of an AID_*
}

namespace fe10::campaign::host {
namespace {
namespace fs = std::filesystem;
namespace rd = editor::rd;
using std::string;

struct Session {
    Package package;
    rd::Built built;
};
std::optional<Session> session;
struct Effect { const char *name, *base; };
std::vector<Effect> effects; // the item, and the item whose effect it has
std::vector<Effect> copies;  // the same without the _UFX
std::vector<std::pair<const char*, int>> raising; // items, and which number they raise
std::vector<Effect> people;  // characters, and those they copy

bool playing = false; // a campaign, or one of its chapters from the editor

std::vector<rd::ClassLook> looks;
rd::Promotion promotion;
std::vector<rd::Weapon> weapons;
struct Model { rd::OwnModel its; uint8_t* records[2]; }; // on the ground, in the air
std::vector<Model> models;

// `at` holds a pointer of the game, or 0.
template<class T = uint8_t> T* follow(const void* at) { return static_cast<T*>(fe10_p32(*static_cast<const uint32_t*>(at))); }

// The disc's record that a record of the project copies, or the record itself.
void* original(void* record, const std::vector<Effect>& copies, void* (*find)(char*)) {
    const char* id = record ? follow<const char>(record) : nullptr;
    if (id)
        for (const auto& copy : copies)
            if (!std::strcmp(copy.name, id))
                if (auto* base = find(const_cast<char*>(copy.base))) return base;
    return record;
}
void* original_item(void* item) { return original(item, copies, itemRecordByName); }
void* original_person(void* person) { return original(person, people, personRecordByName); }

// The map model of a class for this person. The disc has the same variants for most classes, such as _Cr for the
// colors of Crimea: someone who has one for the usual class takes that of the other class.
const char* variant(const uint8_t* person, const char* usual, const char* other) {
    if (!person || !usual || !other) return other;
    const auto length = std::strlen(usual);
    for (int tier = 0; tier < 4; ++tier) {
        const char* own = follow<const char>(person + 0xec + 4*tier);
        if (!own || std::strncmp(own, usual, length) != 0 || !own[length]) continue;
        const char* name = keep(string(other) + (own + length));
        if (name && residentRecordFindByName(name)) return name;
    }
    return other;
}

// Offsets of units and of records: src/game/rE_800E5DE4/mapunit.h.
const char* look(void* unit, int use) {
    auto* u = static_cast<uint8_t*>(unit);
    const auto flags = *reinterpret_cast<uint16_t*>(u);
    const uint8_t* job = flags & 4 ? nullptr : follow(u + 0xf0); // 4: transformed
    const char* id = job ? follow<const char>(job) : nullptr;
    if (!id) return nullptr;
    const uint8_t* slot = static_cast<uint8_t*>(unitEquippedWeaponSlot(unit));
    const uint8_t* item = slot ? follow(slot) : nullptr;
    const void* model = flags & 2 ? follow(u + 0xdc) : nullptr; // on the map now
    const char* map = nullptr;
    const string *usual = nullptr, *other = nullptr;
    bool several = false;
    for (auto& entry : looks) {
        if (entry.job != id) continue;
        if (entry.weapon < 0) { usual = &entry.base; continue; }
        several = true;
        const bool held = item && item[0x12] == entry.weapon;
        if (held) other = &entry.base;
        if (use != 0 || map || (!model && !held)) continue;
        const uint8_t* record = static_cast<uint8_t*>(itemRecordByName(const_cast<char*>(entry.base.c_str())));
        const char* name = record ? variant(follow(u + 0xec), follow<const char>(job + 0x20), follow<const char>(record + 0x20)) : nullptr;
        // A unit that has a model keeps its look until the game changes the model: its motions are made for that one.
        if (name && (!model || residentRecordFindByName(name) == model)) map = name;
    }
    if (use == 0) return map;
    if (use == 1) return other || usual ? keep(other ? *other : *usual) : nullptr;
    return several ? id : nullptr;
}

// Whether the model in zu/FOLDER has motions for this weapon. The game names their files by the kind of weapon.
bool has_motions(const string& folder, const uint8_t* item) {
    static constexpr std::pair<const char*, std::array<const char*, 2>> files[]{
        {"sword", {"sw"}}, {"lance", {"sp"}}, {"axe", {"ax"}}, {"bow", {"bw"}}, {"knife", {"kn"}}, {"strike", {"cr", "br"}},
        {"fire", {"mg"}}, {"thunder", {"mg"}}, {"wind", {"mg"}}, {"light", {"mg"}}, {"dark", {"mg"}}, {"staff", {"rd"}}};
    // 13: a crossbow. The game does not count it as a bow, and its motions are not those of a bow.
    if (item && item[0x12] == 13) return vfs::exists("zu/" + folder + "/bg.pak");
    if (!item || item[0x12] >= std::size(weapon_types)) return true;
    for (const auto& [type, names] : files)
        if (type == string(weapon_types[item[0x12]]))
            for (auto* name : names) if (name && vfs::exists("zu/" + folder + "/" + name + ".pak")) return true;
    return false;
}

struct Table { uint8_t* first; int count; };
Table battle_table(uint8_t* at) {
    if (!at) return {};
    const int count = uint16_t(bufReadBE16(&at));
    bufReadBE16(&at);
    return {at, count};
}
constexpr size_t fighter = 0x154, rule = 0x14; // sizes of the records
const uint8_t* fighter_named(const char* name) {
    const auto [first, count] = battle_table(lbl_804CB650);
    for (int i = 0; name && i < count; ++i)
        if (const char* own = follow<const char>(first + fighter*size_t(i)); own && !std::strcmp(own, name)) return first + fighter*size_t(i);
    return nullptr;
}
// The disc's record of the model in zu/FOLDER, or of the one for fights in the air that goes with it.
const uint8_t* fighter_in(const string& folder, bool air) {
    const auto [first, count] = battle_table(lbl_804CB654);
    for (int i = 0; i < count; ++i) {
        const uint8_t* its = first + rule*size_t(i);
        const auto* ground = fighter_named(follow<const char>(its + 0xc));
        const char* files = ground ? follow<const char>(ground + 4) : nullptr;
        if (files && files == folder) return air ? fighter_named(follow<const char>(its + 0x10)) : ground;
    }
    return nullptr;
}

// Someone with an own model gets a copy of the disc's record of the model it is made from, with other folders and
// pictures. FE10Battle.cms: docs/formats/graphics.md. The record comes anew each time: the game may have loaded the table again.
void* own_model(void* unit, void* usual, int air) {
    constexpr size_t count = 0x14d, colors = 0x150;
    static const char* armies[]{"\x8e\xa9\x8c\x52", "\x93\x47\x8c\x52", "\x92\x86\x97\xa7", "\x96\xa1\x95\xfb"}; // Shift-JIS
    const auto* u = static_cast<uint8_t*>(unit);
    const uint8_t* person = *reinterpret_cast<const uint16_t*>(u) & 4 ? nullptr : follow(u + 0xec); // 4: transformed
    const char* id = person ? follow<const char>(person) : nullptr;
    if (!id) return usual;
    for (auto& m : models) {
        if (m.its.person != id) continue;
        const uint8_t* slot = static_cast<uint8_t*>(unitEquippedWeaponSlot(unit));
        const auto* disc = fighter_in(m.its.from, air != 0);
        auto*& record = m.records[air != 0];
        if (!record) record = static_cast<uint8_t*>(fe10_alloc(fighter + 8*std::size(armies), 4));
        const char* files = keep(m.its.folder);
        const char* folder = disc && m.its.from != follow<const char>(disc + 4) ? keep(m.its.folder + "_sky") : files;
        // Someone may have several models: the first with motions for the weapon in hand.
        if (!disc || !record || !files || !folder || !has_motions(m.its.from, slot ? follow(slot) : nullptr)) continue;
        std::memcpy(record, disc, fighter);
        const auto point = [](uint8_t* at, const void* to) { *reinterpret_cast<uint32_t*>(at) = fe10_c32(to); };
        point(record + 4, folder);
        record[count] = uint8_t(std::size(armies)); // the same colors in every army
        point(record + colors, record + fighter);
        for (size_t i = 0; i < std::size(armies); ++i) {
            point(record + fighter + 8*i, keep(armies[i]));
            point(record + fighter + 8*i + 4, files);
        }
        return record;
    }
    return usual;
}

// 0: this item does not promote this unit. 1: it does, when the class has a next one and the level is high enough.
// -1: as the game says, which also asks for the tier of the class.
int promotes(void* unit, void* item) {
    const auto* job = follow(static_cast<uint8_t*>(unit) + 0xf0);
    const char* role = job ? follow<const char>(job) : nullptr;
    const char* id = item ? follow<const char>(item) : nullptr;
    if (!role || !id) return -1;
    for (const auto& [name, roles] : promotion.items)
        if (name == id && std::find(roles.begin(), roles.end(), role) == roles.end()) return 0;
    return promotion.lines ? 1 : -1;
}

const rd::Weapon* weapon_of(void* fighter) {
    const auto* slot = battleUnitUsableWeaponSlotOrDefault(fighter);
    const auto* item = slot ? follow(slot) : nullptr;
    const char* id = item ? follow<const char>(item) : nullptr;
    if (id) for (const auto& weapon : weapons) if (weapon.id == id) return &weapon;
    return nullptr;
}

int16_t number(const uint8_t* side, int field) { int16_t value; std::memcpy(&value, side + field, 2); return value; }
void put(uint8_t* side, int field, int value) { const auto word = int16_t(value); std::memcpy(side + field, &word, 2); }

// These rules are those of the ROMs of the GBA games (docs/port/GBA_RULES.md). Magic: half of the strength, against the
// resistance, never critically. The defense counts for nothing against a weapon that pierces or halves. One that halves strikes
// with half of the HP that the target had when the fight began, rounded up, and never critically.
void weapon_effect(uint8_t* own, uint8_t* other) {
    const auto* weapon = weapon_of(own);
    if (!weapon) return;
    if (weapon->magic) {
        put(own, 0x448, std::max(0, number(own, 0x448) - unitEffectiveStrength(own)/2));
        // What battleForecastCompute took for the defense, and what it takes against a tome. Whatever came after it stays.
        const int armor = std::max(0, int8_t(other[0x464]) + unitEffectiveDefense(other) + (number(other, 0x110) & 1 ? 10 : 0));
        put(other, 0x44a, std::max(0, number(other, 0x44a) - armor + std::max(0, int8_t(other[0x465]) + unitEffectiveResistance(other))));
        put(own, 0x454, 0), put(own, 0x458, 0);
    }
    if (weapon->effect != "pierces" && weapon->effect != "halves") return;
    put(other, 0x44a, 0);
    if (weapon->effect == "pierces") return;
    const auto* target = follow(other + 0x3f0);
    put(own, 0x448, std::max(1, (int8_t((target ? target : other)[0x114]) + 1)/2));
    put(own, 0x454, 0), put(own, 0x458, 0);
}
// Those of the ROM of The Blazing Blade (0x08029364): attack, defense against whatever strikes, critical rate, avoid.
void raised_numbers(void* a, void* d, int final) {
    constexpr int fields[]{0x448, 0x44a, 0x454, 0x450}; // in the order of campaign::raises
    for (auto* own : {static_cast<uint8_t*>(a), static_cast<uint8_t*>(d)}) {
        const int kind = fe10_raised(own + 0x110);
        if (!kind || (kind <= 2) != (final != 0)) continue; // the rules of a script count the attack again
        put(own, fields[kind - 1], number(own, fields[kind - 1]) + 10);
    }
}
int item_raises(void* item) {
    const auto* name = item ? static_cast<const char*>(fe10_p32(*static_cast<const uint32_t*>(item))) : nullptr;
    for (auto& [id, kind] : raising) if (name && !std::strcmp(name, id)) return kind;
    return 0;
}
int may_use(void* unit, void* item) { return !item_raises(item) || unitHasHeronSongSkill(unit); } // as bards and dancers

void weapon_effects(void* a, void* d) {
    weapon_effect(static_cast<uint8_t*>(a), static_cast<uint8_t*>(d));
    weapon_effect(static_cast<uint8_t*>(d), static_cast<uint8_t*>(a));
}

// One strike in 100 less for each point of luck, from 31 on, hits its user and not the target, a critical one too. The game answers a
// strike after the round (battleCounterBlowResolve, its Counter): here with the whole damage, and as a skill that has no name.
int weapon_strike(void* a, void* d) {
    auto* own = static_cast<uint8_t*>(a);
    constexpr int damage = 0x45a, drained = 0x45c, answer = 0x486, returned = 0x488, nameless = 1;
    const int dealt = number(own, damage);
    if (dealt <= 0) return 0;
    const auto* weapon = weapon_of(a);
    if (!weapon || weapon->effect != "backfires" || !randPercentCheck(31 - unitEffectiveLuck(a))) {
        if (number(own, answer) == nameless) put(own, returned, number(own, returned) - dealt); // the game adds up all strikes
        return 0;
    }
    if (number(own, answer) != nameless) put(own, returned, dealt);
    put(own, answer, nameless), put(own, damage, 0), put(own, drained, 0);
    return 1;
}

// An enraged unit attacks anybody within reach, or goes to the nearest one, of any side. Its own orders come back once it has acted.
// The game says who is hostile by the side alone, so everybody is until it has chosen (aiPerformStartIfEnabled).
void enraged_acts(void* unit) {
    constexpr int orders = 0x394, counts = 0x3b0, person = 0xec, status = 0x110; // attack, move, heal
    static uint8_t* acting = nullptr;
    static uint32_t who, kept[3];
    static uint8_t steps[3];
    if (acting && !std::memcmp(acting + person, &who, 4)) {
        std::memcpy(acting + orders, kept, sizeof kept);
        std::memcpy(acting + counts, steps, sizeof steps);
    }
    acting = nullptr, fe10_everyone_hostile = 0;
    auto* own = static_cast<uint8_t*>(unit);
    if (!own || !fe10_enraged(own + status)) return;
    std::memcpy(&who, own + person, 4);
    std::memcpy(kept, own + orders, sizeof kept);
    std::memcpy(steps, own + counts, sizeof steps);
    const char* const names[] = {"SEQ_ALLUNITATTACK100", "SEQ_NEARESTUNITMOVE", "SEQ_NOHEAL"};
    for (int n = 0; n < 3; ++n)
        if (const auto* order = static_cast<const uint8_t*>(residentSymbolFind(names[n]))) { // as unitSetAiFromSpawnRecord does
            const uint32_t first = uint32_t(order[0x18]) << 24 | order[0x19] << 16 | order[0x1a] << 8 | order[0x1b];
            std::memcpy(own + orders + 4*n, &first, 4);
            own[counts + n] = 0;
        }
    acting = own, fe10_everyone_hostile = 1;
}

string load(const fs::path& folder, const string& files, Session& out) {
    string error;
    auto package = read_package(folder, error);
    if (!package) return error;
    const int revision = disc::revision(files + "/..");
    if (revision < 0) return "Choose your own copy of Radiant Dawn (RFEE01) first.";
    if (disc::buildRevision() >= 0 && revision != disc::buildRevision())
        return "This build of the game needs revision " + std::to_string(disc::buildRevision()) + " of the disc.";
    out.package = std::move(*package);
    return rd::build(out.package.project, rd::disc_folder(mods::host_path(files)), rd::art_of(out.package), out.built);
}

bool set(const char* name, const string& value) {
#ifdef _WIN32
    return _putenv_s(name, value.c_str()) == 0; // an empty value removes it
#else
    return value.empty() ? unsetenv(name) == 0 : setenv(name, value.c_str(), 1) == 0;
#endif
}

bool write(const fs::path& dir, const string& name, const string& text) {
    return script::util::write_file(dir, name, reinterpret_cast<const uint8_t*>(text.data()), text.size());
}

string quote(const string& text) {
    json::Value value;
    value.type = json::Value::Type::String;
    value.string = text;
    return json::dump(value);
}

// The saves are for one exact content and one way to build it. The folder's name says so already; the file
// inside makes sure, for a folder that was copied or renamed by hand.
string claim(const fs::path& dir, const Package& package) {
    const string identity = "{\n  \"campaign\": " + quote(package.project.id) +
                            ",\n  \"revision\": " + std::to_string(package.project.revision) +
                            ",\n  \"content\": \"" + package.content +
                            "\",\n  \"builder\": " + std::to_string(rd::builder_version) + "\n}\n";
    std::error_code ec;
    std::vector<uint8_t> found;
    if (fs::exists(dir / "identity.json", ec)) {
        if (!script::util::read_file(dir / "identity.json", 1 << 16, found) || string(found.begin(), found.end()) != identity)
            return "These saves belong to another version of the campaign. Nothing was loaded or changed: " +
                   mods::path_text(dir);
        return {};
    }
    if (ec) return "Cannot read the campaign's save folder.";
    if (fs::exists(dir / "nand", ec)) return "This save folder does not say which campaign it is for: " + mods::path_text(dir);
    return write(dir, "identity.json", identity) ? "" : "Cannot write the campaign's save folder.";
}

// Controls, sound and picture come from the normal profile. A change made there, or inside the campaign,
// holds until the other side changes: the newer file wins. The normal one is only read.
bool settings(const fs::path& user, const fs::path& dir) {
    std::error_code ec, none;
    const auto from = user / "settings.ini", to = dir / "settings.ini";
    const auto theirs = fs::last_write_time(from, ec);
    if (ec) return true; // no normal settings yet
    const auto ours = fs::last_write_time(to, none);
    if (!none && ours >= theirs) return true;
    fs::copy_file(from, to, fs::copy_options::overwrite_existing, ec);
    if (!ec) fs::last_write_time(to, theirs, ec);
    return !ec;
}

// The modules run as a script mod of the private mods folder. The folder belongs to one content, so files
// written by an earlier start are the same ones.
bool scripts(const fs::path& mods_dir, const Package& package) {
    if (package.project.modules.empty()) return true;
    const auto& p = package.project;
    const auto mod = mods_dir / ("campaign-" + p.id);
    for (const auto& module : p.modules) {
        const auto path = mod / "res" / mods::path_from_text(module);
        if (!write(path.parent_path(), path.filename().string(), package.files.at("res/" + module))) return false;
    }
    return write(mod, "mod.json", campaign::rules_manifest(p));
}

// Overlays under sprites/ are the pictures of the units (docs/port/UNIT_SPRITES.md). They run as a mod of their own,
// so that the player can go back to the 3D models in the Mods menu.
constexpr const char* sprite_folder = "sprites/";
bool is_sprite(const string& overlay) { return overlay.rfind(sprite_folder, 0) == 0; }

bool sprites(const fs::path& mods_dir, const Package& package) {
    const auto& p = package.project;
    const auto mod = mods_dir / ("campaign-" + p.id + "-sprites");
    bool any = false;
    for (const auto& overlay : p.overlays) {
        if (!is_sprite(overlay)) continue;
        const auto path = mod / mods::path_from_text(overlay);
        if (!write(path.parent_path(), path.filename().string(), package.files.at("files/" + overlay))) return false;
        any = true;
    }
    return !any || write(mod, "mod.json", "{\"id\": " + quote(p.id + "-sprites") + ", \"name\": \"2.5D sprites\", \"version\": \"" +
                                              std::to_string(p.revision) + "\", \"default\": true}\n");
}
} // namespace

// Text for the game, kept for good.
const char* keep(const string& text) {
    static std::map<string, const char*> kept;
    auto& place = kept[text];
    if (!place)
        if (auto* copy = static_cast<char*>(fe10_alloc(text.size() + 1, 4))) {
            std::memcpy(copy, text.c_str(), text.size() + 1);
            place = copy;
        }
    return place;
}

fs::path profile(const fs::path& user, const string& id, const string& content) {
    return user / "campaigns" / id / "saves" / (content.substr(0, 16) + "-" + std::to_string(rd::builder_version));
}

string prepare(const fs::path& folder, const string& files) {
    Session next;
    if (auto why = load(folder, files, next); !why.empty()) return why;
    const auto user = mods::host_path(fe10_user_dir());
    const auto dir = profile(user, next.package.project.id, next.package.content);
    std::error_code ec;
    fs::create_directories(dir, ec);
    if (ec) return "Cannot create the campaign's save folder: " + mods::path_text(dir);
    if (auto why = claim(dir, next.package); !why.empty()) return why;
    fs::create_directories(dir / "nand", ec);
    if (ec || !settings(user, dir) || !scripts(dir / "mods", next.package) || !sprites(dir / "mods", next.package))
        return "Cannot write the campaign's save folder: " + mods::path_text(dir);

    // From here on, no code of this process knows the normal profile. Only the shader cache is shared.
    if (!set("FE10_CAMPAIGN", next.package.project.id) || !set("FE10_CAMPAIGN_CACHE", mods::host_text(user / "cache")) ||
        !set("FE10_USER_DIR", mods::host_text(dir)) || !set("FE10_NAND_DIR", mods::host_text(dir / "nand")) ||
        !set("FE10_MODS_DIR", mods::host_text(dir / "mods")))
        return "Cannot set up the campaign's profile.";
    for (auto name : {"FE10_NAND_TEMPLATE", "FE10_SESSION_NO_MODS", "FE10_EDITOR_SESSION", "FE10_CLOUD_DIR"})
        if (std::getenv(name) && !set(name, "")) return "Cannot set up the campaign's profile.";
    fe10_user_dir_changed();
    session = std::move(next);
    std::fprintf(stderr, "fe10: campaign %s, revision %d, content %s\nfe10: campaign profile %s\n",
                 session->package.project.id.c_str(), session->package.project.revision,
                 session->package.content.c_str(), mods::path_text(dir).c_str());
    return {};
}

void show_error(const string& error) {
    std::fprintf(stderr, "fe10: campaign: %s\n", error.c_str());
    if (disc::interactive())
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "This campaign cannot start", error.c_str(), nullptr);
}

bool active() { return session.has_value(); }
const char* title() { return session ? session->package.project.name.c_str() : ""; }

void mount() {
    if (!session) return;
    auto add = [](const string& path, std::vector<uint8_t>&& bytes) {
        if (vfs::add_buffer(path, std::move(bytes))) return;
        std::fprintf(stderr, "fe10: campaign: cannot mount %s\n", path.c_str());
        std::exit(3);
    };
    for (const auto& path : session->package.project.overlays) {
        auto& bytes = session->package.files.at("files/" + path);
        if (!is_sprite(path)) add(path, {bytes.begin(), bytes.end()});
        string().swap(bytes);
    }
    const size_t built = session->built.files.size();
    for (auto& [path, bytes] : session->built.files) add(path, std::move(bytes));
    session->built.files.clear();
    share_effects(session->built.effects);
    share_looks(session->built.looks);
    share_promotion(session->built.promotion);
    share_weapons(session->built.weapons);
    share_people(session->built.people);
    share_models(session->built.models);
    share_members(session->built.members);
    share_arenas(session->built.arenas);
    for (auto& note : session->built.notes) std::fprintf(stderr, "fe10: campaign: %s\n", note.c_str());
    std::fprintf(stderr, "fe10: campaign: %zu built files and %zu overlays mounted\n", built,
                 session->package.project.overlays.size());
}

void share_effects(const std::vector<rd::ItemUse>& items) {
    for (const auto& [item, base, use, raised] : items) {
        if (raised) raising.push_back({keep(item), raised}), fe10_raised_numbers = raised_numbers, fe10_item_raises = item_raises, fe10_may_use = may_use;
        const Effect effect{keep(item + "_UFX"), keep(use + "_UFX")};
        if (effect.name && effect.base) effects.push_back(effect);
        if (use == "IID_BERSERK") fe10_ai_unit = enraged_acts;
        if (use == "IID_WARP") continue; // the computer has no use for it, and would take it for the copied one
        const Effect copy{keep(item), keep(base)};
        if (copy.name && copy.base) copies.push_back(copy);
    }
    playing = true;
    fe10_item_look = fe10_item_original = original_item;
}

void share_people(const std::vector<std::pair<string, string>>& list) {
    for (const auto& [person, base] : list) {
        const Effect copy{keep(person), keep(base)};
        if (copy.name && copy.base) people.push_back(copy);
    }
    fe10_person_original = people.empty() ? nullptr : original_person;
}

void share_models(const std::vector<rd::OwnModel>& list) {
    for (const auto& model : list) {
        models.push_back({model, {}});
        for (const char* air : {"", "_sky"}) vfs::link_folder("zu/" + model.from + air, "zu/" + model.folder + air);
    }
    fe10_unit_model = models.empty() ? nullptr : own_model;
}

void share_looks(const std::vector<rd::ClassLook>& list) {
    looks = list;
    fe10_unit_look = looks.empty() ? nullptr : look;
}

void share_promotion(const rd::Promotion& own) {
    promotion = own;
    fe10_promotes = promotes;
    fe10_promotion_by_item = own.by_item;
}

void share_weapons(const std::vector<rd::Weapon>& own) {
    weapons = own;
    fe10_weapon_effects = own.empty() ? nullptr : weapon_effects;
    fe10_weapon_strike = own.empty() ? nullptr : weapon_strike;
}

// The game registers the effects of its own items after the title, and again later. Follow it.
void frame() {
    if (playing) serve_shops();
    for (const auto& effect : effects)
        if (!residentDataFindByName(effect.name))
            if (auto* data = residentDataFindByName(effect.base)) {
                residentSymbolAdd(effect.name, data);
                std::fprintf(stderr, "fe10: campaign: %s works like %s\n", effect.name, effect.base);
            }
}

} // namespace fe10::campaign::host
