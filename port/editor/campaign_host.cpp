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

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <optional>

extern "C" {
void* fe10_alloc(size_t size, size_t align);          // memory the game can point to, never freed
void* fn_80077064(const char* name);                  // the game's name registry
void fn_80076D48(const char* name, void* data);       // adds a name; keeps the pointer to it
void* fn_8010B228(char* id);                          // the record of an item
void* fn_8010B1D8(char* id);                          // the record of a person
extern void* (*fe10_item_original)(void* item);       // where the game knows an item by its ID: keys, healing staves
extern void* (*fe10_item_look)(void* item);           // in fn_800A80F8, which finds the model of a weapon
extern void* (*fe10_person_original)(void* person);   // where the game knows someone by the ID: battle colors
extern const char* (*fe10_unit_look)(void* unit, int use); // in fn_800F416C, what a unit looks like
void* fn_8012759C(void* unit);                        // the slot of the weapon in hand
void* fn_800F0B04(const char* aid);                   // the map model of an AID_*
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
std::vector<Effect> people;  // characters, and those they copy

bool playing = false; // a campaign, or one of its chapters from the editor

std::vector<rd::ClassLook> looks;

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
void* original_item(void* item) { return original(item, copies, fn_8010B228); }
void* original_person(void* person) { return original(person, people, fn_8010B1D8); }

// The map model of a class for this person. The disc has the same variants for most classes, such as _Cr for the
// colors of Crimea: someone who has one for the usual class takes that of the other class.
const char* variant(const uint8_t* person, const char* usual, const char* other) {
    if (!person || !usual || !other) return other;
    const auto length = std::strlen(usual);
    for (int tier = 0; tier < 4; ++tier) {
        const char* own = follow<const char>(person + 0xec + 4*tier);
        if (!own || std::strncmp(own, usual, length) != 0 || !own[length]) continue;
        const char* name = keep(string(other) + (own + length));
        if (name && fn_800F0B04(name)) return name;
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
    const uint8_t* slot = static_cast<uint8_t*>(fn_8012759C(unit));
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
        const uint8_t* record = static_cast<uint8_t*>(fn_8010B228(const_cast<char*>(entry.base.c_str())));
        const char* name = record ? variant(follow(u + 0xec), follow<const char>(job + 0x20), follow<const char>(record + 0x20)) : nullptr;
        // A unit that has a model keeps its look until the game changes the model: its motions are made for that one.
        if (name && (!model || fn_800F0B04(name) == model)) map = name;
    }
    if (use == 0) return map;
    if (use == 1) return other || usual ? keep(other ? *other : *usual) : nullptr;
    return several ? id : nullptr;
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
    share_people(session->built.people);
    std::fprintf(stderr, "fe10: campaign: %zu built files and %zu overlays mounted\n", built,
                 session->package.project.overlays.size());
}

void share_effects(const std::vector<std::pair<string, string>>& items) {
    for (const auto& [item, base] : items) {
        const Effect effect{keep(item + "_UFX"), keep(base + "_UFX")};
        if (effect.name && effect.base) effects.push_back(effect);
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

void share_looks(const std::vector<rd::ClassLook>& list) {
    looks = list;
    fe10_unit_look = looks.empty() ? nullptr : look;
}

// The game registers the effects of its own items after the title, and again later. Follow it.
void frame() {
    if (playing) serve_shops();
    for (const auto& effect : effects)
        if (!fn_80077064(effect.name))
            if (auto* data = fn_80077064(effect.base)) {
                fn_80076D48(effect.name, data);
                std::fprintf(stderr, "fe10: campaign: %s works like %s\n", effect.name, effect.base);
            }
}

} // namespace fe10::campaign::host
