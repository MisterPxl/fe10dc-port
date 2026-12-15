#pragma once

#include <array>
#include <filesystem>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace fe10::mods {

// Version of the mod interface of this build, compared with a manifest's "min_port_version".
// Keep it in step with the packaged app's version (tools/macos/make_app.sh).
inline constexpr const char* portVersion = "1.0.0";

// One installed mod folder. The manifest is <folder>/mod.json, else the legacy <folder>/mod.ini,
// else none (a bare texture pack). docs/port/MOD_FORMAT.md describes both files.
struct Manifest {
    // `id` is the folder name: the key of the mod's switches in settings.ini and of the saved order.
    std::string id, name, description;
    int priority = 0;
    bool defaultEnabled = true;
    bool ignoreCategories = false;
    bool present = false;
    std::vector<std::string> variants, labels;

    // mod.json only. `packageId` is the manifest's "id" (the folder name when it has none):
    // the name other mods use in "dependencies", "conflicts" and "load_order".
    bool json = false;
    std::string packageId, version, author, minPortVersion, updateUrl, runtime;
    struct Dependency {
        std::string id, minVersion;
        bool optional = false;
    };
    std::vector<Dependency> dependencies;
    std::vector<std::string> conflicts, loadAfter, loadBefore;

    // Why the mod cannot load, in English for the user; empty when it can. read_manifest() sets
    // it for an unreadable mod.json; discover() for the port version and the dependencies.
    std::string error;
    // Filled by discover(): the folders of the required dependencies, direct and indirect.
    struct Requirement {
        std::string id;
        bool defaultEnabled = true;
    };
    std::vector<Requirement> required;
};

// A problem the mod screen should show. A blocking issue keeps `mod` from loading.
struct Issue {
    std::string mod;    // folder ID
    bool blocking = false;
    std::string text;   // English, one sentence
};

inline constexpr const char* categories[] = {"portraits", "illustrations", "fonts", "other", "icons", "labels"};
inline constexpr int categoryCount = 6;
inline constexpr int otherCategory = 3;

struct TextureLayout {
    std::array<std::string, categoryCount> hd, original;
    std::vector<std::string> extra;
};

// UTF-8 text, as used by SDL, RmlUi and Aurora.
std::filesystem::path path_from_text(const std::string& path);
std::string path_text(const std::filesystem::path& path);
// Host narrow text, as returned by fe10_user_dir(), fe10_mods_dir() and settings.ini.
// The catalog's directories, mod IDs and texture folders use this encoding.
std::filesystem::path host_path(const std::string& path);
std::string host_text(const std::filesystem::path& path);
// One folder on its own: `error` covers the manifest only and `required` stays empty.
Manifest read_manifest(const std::string& directory, const std::string& id);
// Every mod folder, with dependencies and the port version checked across the set.
std::vector<Manifest> discover(const std::string& directory);
void resolve(std::vector<Manifest>& mods);   // the cross-mod part of discover()
// The user's switch for this mod ([mods] <id> in settings.ini, else the manifest's default).
bool switched_on(const Manifest& manifest);
// Whether the mod loads: switched on, no `error`, and every required dependency switched on.
bool enabled(const Manifest& manifest);
// Blocking errors, required dependencies that are switched off, declared conflicts between
// enabled mods, duplicate package IDs and "load_order" cycles, for the mods of discover().
std::vector<Issue> issues(const std::vector<Manifest>& mods);
// Dotted numeric versions ("1.2", "1.10.3"): <0, 0, >0. Missing parts count as 0 and text after
// the numbers ("-beta") is ignored.
int compare_versions(const std::string& a, const std::string& b);
// A valid mod.json "id": 1 to 64 of a-z 0-9 . _ - and a letter or digit first.
inline bool valid_package_id(std::string_view id) {
    if (id.empty() || id.size() > 64) return false;
    const auto alnum = [](char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); };
    if (!alnum(id.front())) return false;
    for (char c : id)
        if (!alnum(c) && c != '.' && c != '_' && c != '-') return false;
    return true;
}
std::string selected_variant(const Manifest& manifest);
std::string active_root(const std::string& directory, const Manifest& manifest, const std::string& variant);
// The folders of an active root whose files overlay the disc, lowest precedence first:
// "files" and "overlay" (the name Dusklight packages use). Only the ones that exist.
std::vector<std::string> disc_folders(const std::string& root);
void visit_files(const std::filesystem::path& root, bool skipHidden,
                 const std::function<void(const std::filesystem::directory_entry&)>& visit);
TextureLayout texture_layout(const Manifest& manifest, const std::string& root);
bool category_hd(int category);
std::vector<std::string> texture_folders(const Manifest& manifest, const TextureLayout& layout, int category);

// Order is stored highest priority first. Unlisted mods retain their legacy precedence, except
// that among them a mod ranks above its dependencies and its "load_order" "after" mods, and
// below its "before" mods.
std::vector<std::string> read_order();
std::string encode_order(const std::vector<std::string>& ids);
void order_by_priority(std::vector<Manifest>& mods, const std::vector<std::string>& order, bool disc);

} // namespace fe10::mods
