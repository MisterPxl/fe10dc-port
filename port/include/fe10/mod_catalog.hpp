#pragma once

#include "fe10/json.hpp"

#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <filesystem>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace fe10::mods {

// Version of the mod interface of this build, compared with a manifest's "min_port_version".
// Keep it in step with the packaged app's version (tools/macos/make_app.sh).
inline constexpr const char* portVersion = "1.0.0";

// The script runtime a manifest's "runtime" can name: "fe10.luau@1" or "fe10.luau@1.<minor>"
// with a minor up to this one. Scripts start at <active root>/res/main.luau (docs/port/SCRIPTING.md).
inline constexpr const char* scriptRuntimeId = "fe10.luau";
inline constexpr int scriptRuntimeMajor = 1, scriptRuntimeMinor = 0;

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

    // The settings mod.json declares in "settings" (docs/port/MOD_FORMAT.md), kept in settings.ini
    // under "mod-config.<folder>.<name>" and read by scripts through fe10.config.
    struct Option {
        std::string value;   // stored form
        std::string label;
    };
    struct Setting {
        std::string name, label, description;
        int type = 0;        // settingBool .. settingString
        std::string fallback;   // the default, in stored form
        bool hasMin = false, hasMax = false;
        double min = 0, max = 0;
        std::vector<Option> options;   // empty: any value of the type
    };
    std::vector<Setting> settings;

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

// Setting types. The values equal FE10_CONFIG_BOOL .. FE10_CONFIG_STRING of fe10/svc.h, which this
// header does not include.
inline constexpr int settingBool = 0, settingInt = 1, settingFloat = 2, settingString = 3;
inline constexpr size_t maxSettings = 32, maxSettingOptions = 64, maxSettingString = 1024;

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
// Whether `runtime` ("<id>@<major>" or "<id>@<major>.<minor>") names the script runtime of
// this build. An empty string is not a script mod.
bool script_runtime(const std::string& runtime);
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
// ---- Settings: one rule for the launcher, the installer and the script runtime ----
// A setting name: 1 to 64 of A-Z a-z 0-9 _ -.
inline bool valid_setting_name(std::string_view name) {
    if (name.empty() || name.size() > 64) return false;
    for (char c : name)
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-'))
            return false;
    return true;
}
// A string value: at most 1024 bytes, no control characters, no " ;" and no space at either end
// (settings.ini would not give the same text back).
inline bool valid_setting_string(std::string_view text) {
    if (text.size() > maxSettingString) return false;
    for (unsigned char c : text)
        if (c < 0x20 || c == 0x7F) return false;
    if (text.find(" ;") != std::string_view::npos) return false;
    return text.empty() || (text.front() != ' ' && text.back() != ' ');
}
// A float in stored form: "%.17g" family, the shortest precision of 15 to 17 digits that reads back.
inline std::string setting_float_text(double value) {
    char text[40];
    for (int digits = 15; digits <= 17; ++digits) {
        std::snprintf(text, sizeof text, "%.*g", digits, value);
        if (std::strtod(text, nullptr) == value) break;
    }
    return text;
}
// A JSON value as the stored text of `type`; false when it is not a valid value of that type.
inline bool setting_text(int type, const json::Value& value, std::string& out) {
    switch (type) {
    case settingBool:
        if (!value.is_bool()) return false;
        out = value.boolean ? "on" : "off";
        return true;
    case settingInt:
        if (!value.is_number() || !std::isfinite(value.number) || value.number != std::floor(value.number) ||
            std::fabs(value.number) > 9007199254740992.0) return false;
        out = std::to_string(static_cast<long long>(value.number));
        return true;
    case settingFloat:
        if (!value.is_number() || !std::isfinite(value.number)) return false;
        out = setting_float_text(value.number);
        return true;
    case settingString:
        if (!value.is_string() || !valid_setting_string(value.string)) return false;
        out = value.string;
        return true;
    default: return false;
    }
}
// Whether a number lies within the bounds of `setting`.
inline bool setting_in_range(const Manifest::Setting& setting, double number) {
    return (!setting.hasMin || number >= setting.min) && (!setting.hasMax || number <= setting.max);
}
// One entry of "settings". False for anything the rules above refuse: a bad name, an unknown
// type, a default or option of the wrong type or out of range or not among the options,
// a bound on a type without numbers, min above max, options on a bool or float.
inline bool parse_setting(const json::Value& item, Manifest::Setting& out) {
    out = {};
    if (!item.is_object()) return false;
    const auto* name = item.find("name");
    const auto* type = item.find("type");
    const auto* fallback = item.find("default");
    if (!name || !name->is_string() || !valid_setting_name(name->string)) return false;
    if (!type || !type->is_string() || !fallback) return false;
    if (type->string == "bool") out.type = settingBool;
    else if (type->string == "int") out.type = settingInt;
    else if (type->string == "float") out.type = settingFloat;
    else if (type->string == "string") out.type = settingString;
    else return false;
    out.name = name->string;
    for (const char* key : {"label", "description"})
        if (const auto* text = item.find(key); text && !text->is_string()) return false;
    out.label = item.string_or("label");
    if (out.label.empty()) out.label = out.name;
    out.description = item.string_or("description");
    if (!setting_text(out.type, *fallback, out.fallback)) return false;
    for (const char* key : {"min", "max"}) {
        const auto* bound = item.find(key);
        if (!bound) continue;
        if ((out.type != settingInt && out.type != settingFloat) || !bound->is_number() ||
            !std::isfinite(bound->number)) return false;
        (key[1] == 'i' ? out.hasMin : out.hasMax) = true;
        (key[1] == 'i' ? out.min : out.max) = bound->number;
    }
    if (out.hasMin && out.hasMax && out.min > out.max) return false;
    if (fallback->is_number() && !setting_in_range(out, fallback->number)) return false;
    if (const auto* options = item.find("options")) {
        if (!options->is_array() || (out.type != settingInt && out.type != settingString) ||
            options->array.size() > maxSettingOptions) return false;
        for (const auto& entry : options->array) {
            Manifest::Option option;
            const json::Value* value = &entry;
            if (entry.is_object()) {
                value = entry.find("value");
                const auto* label = entry.find("label");
                if (!value || (label && !label->is_string())) return false;
                if (label) option.label = label->string;
            }
            if (!setting_text(out.type, *value, option.value)) return false;
            if (value->is_number() && !setting_in_range(out, value->number)) return false;
            if (option.label.empty()) option.label = option.value;
            for (const auto& other : out.options)
                if (other.value == option.value) return false;
            out.options.push_back(std::move(option));
        }
        if (!out.options.empty() &&
            std::none_of(out.options.begin(), out.options.end(),
                         [&](const Manifest::Option& o) { return o.value == out.fallback; })) return false;
    }
    return true;
}
// The "settings" member of a mod.json. Lenient (`strict` false): an invalid or duplicate entry, or
// one past the 32nd, is skipped and a member that is not an array is ignored. Strict: false for
// the first problem.
inline bool parse_settings(const json::Value* list, bool strict, std::vector<Manifest::Setting>& out) {
    if (!list) return true;
    if (!list->is_array()) return !strict;
    for (const auto& item : list->array) {
        Manifest::Setting setting;
        const bool fine = parse_setting(item, setting) &&
            std::none_of(out.begin(), out.end(), [&](const auto& s) { return s.name == setting.name; }) &&
            out.size() < maxSettings;
        if (fine) out.push_back(std::move(setting));
        else if (strict) return false;
    }
    return true;
}
// The settings.ini key of a setting, "mod-config.<folder>.<name>"; empty when the folder name
// cannot be part of a key (it has any of = [ ] ; #, a control character, or a space at either end).
std::string setting_key(const Manifest& manifest, const std::string& name);
// The value to use: the stored one when it is valid for the type, within min/max and among the
// options when there are some, else the default. Returned in stored form (bool "on"/"off", the
// shortest float text).
std::string setting_value(const Manifest& manifest, const Manifest::Setting& setting);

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
