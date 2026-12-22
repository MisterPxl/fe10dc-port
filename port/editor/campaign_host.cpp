#include "campaign_host.hpp"

#include "fe10/json.hpp"
#include "fe10/mod_catalog.hpp"
#include "fe10/mods.h"
#include "fe10/prelaunch.hpp"
#include "fe10/vfs.hpp"
#include "pack.hpp"
#include "../mods/service_util.hpp"

#include <SDL3/SDL_messagebox.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <optional>

extern "C" {
void* fe10_alloc(size_t size, size_t align);          // memory the game can point to, never freed
void* fn_80077064(const char* name);                  // the game's name registry
void fn_80076D48(const char* name, void* data);       // adds a name; keeps the pointer to it
void* fn_8010B228(char* id);                          // the record of an item
extern void* (*fe10_item_original)(void* item);       // in fn_8010F4F0, which says what a key opens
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
std::vector<Effect> keys;    // the same for keys, without the _UFX of the others

void* original(void* item) {
    for (const auto& key : keys)
        if (item && item == fn_8010B228(const_cast<char*>(key.name))) return fn_8010B228(const_cast<char*>(key.base));
    return item;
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
    return write(mod, "mod.json", "{\"id\": " + quote(p.id) + ", \"name\": " + quote(p.name) + ", \"version\": \"" +
                 std::to_string(p.revision) + "\", \"default\": true, \"runtime\": \"fe10.luau@1\"}\n");
}
} // namespace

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
    if (ec || !settings(user, dir) || !scripts(dir / "mods", next.package))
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
        add(path, {bytes.begin(), bytes.end()});
        string().swap(bytes);
    }
    const size_t built = session->built.files.size();
    for (auto& [path, bytes] : session->built.files) add(path, std::move(bytes));
    session->built.files.clear();
    share_effects(session->built.effects);
    std::fprintf(stderr, "fe10: campaign: %zu built files and %zu overlays mounted\n", built,
                 session->package.project.overlays.size());
}

void share_effects(const std::vector<std::pair<string, string>>& items) {
    auto keep = [](const string& name) -> const char* {
        auto* text = static_cast<char*>(fe10_alloc(name.size() + 1, 4));
        if (text) std::memcpy(text, name.c_str(), name.size() + 1);
        return text;
    };
    for (const auto& [item, base] : items) {
        const Effect effect{keep(item + "_UFX"), keep(base + "_UFX")};
        if (effect.name && effect.base) effects.push_back(effect);
        if (base != "IID_TREASUREKEY" && base != "IID_DOORKEY") continue;
        const Effect key{keep(item), keep(base)};
        if (key.name && key.base) keys.push_back(key);
    }
    if (!keys.empty()) fe10_item_original = original;
}

// The game registers the effects of its own items after the title, and again later. Follow it.
void frame() {
    for (const auto& effect : effects)
        if (!fn_80077064(effect.name))
            if (auto* data = fn_80077064(effect.base)) {
                fn_80076D48(effect.name, data);
                std::fprintf(stderr, "fe10: campaign: %s works like %s\n", effect.name, effect.base);
            }
}

} // namespace fe10::campaign::host
