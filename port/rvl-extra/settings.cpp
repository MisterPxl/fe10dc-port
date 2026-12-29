/* Settings file for the mod layer and the in-game menu (docs/port/MODS.md).

   $FE10_USER_DIR/settings.ini, default ~/Library/Application Support/fe10_host/settings.ini.
   Plain INI: [section] headers, key = value lines, ';' or '#' comments. The file is rewritten
   on save in its original order; keys the menu does not know are kept, so a newer build's
   settings survive an older build. Accessed as "section.key". */
#include "fe10/mods.h"
#include "fe10/mod_catalog.hpp"
#include "fe10/json.hpp"
#include "fe10/replacefile.h"

#include <algorithm>
#include <charconv>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <system_error>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <vector>
#ifdef _WIN32
#include <direct.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace {
struct Entry {
    std::string section, key, value;
};
std::mutex gMu;
std::vector<Entry> gEntries;
std::string gDir;
bool gLoaded;

std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}
void split(const char* full, std::string& sec, std::string& key) {
    std::string f(full);
    size_t dot = f.find('.');
    if (dot == std::string::npos) {
        sec = "general";
        key = f;
    } else {
        sec = f.substr(0, dot);
        key = f.substr(dot + 1);
    }
}
Entry* find(const std::string& sec, const std::string& key) {
    for (auto& e : gEntries)
        if (e.section == sec && e.key == key) return &e;
    return nullptr;
}
std::string path() { return std::string(fe10_user_dir()) + "/settings.ini"; }
void mkdirs(const std::string& p) {
    for (size_t i = 1; i <= p.size(); i++) {
#ifdef _WIN32
        if (i == 2 && p.size() >= 2 && p[1] == ':') continue;
        if (i == p.size() || p[i] == '/' || p[i] == '\\') _mkdir(p.substr(0, i).c_str());
#else
        if (i == p.size() || p[i] == '/') mkdir(p.substr(0, i).c_str(), 0755);
#endif
    }
}
#ifdef _WIN32
/* versions up to 0.2.0 wrote paths in the system's ANSI code page; now they are UTF-8 (windows_app.manifest) */
std::string fromAnsi(const std::string& s) {
    if (s.empty() || MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.data(), (int)s.size(), nullptr, 0) > 0) return s;
    DWORD cp = 0;
    if (!GetLocaleInfoW(LOCALE_SYSTEM_DEFAULT, LOCALE_IDEFAULTANSICODEPAGE | LOCALE_RETURN_NUMBER, (LPWSTR)&cp,
                        sizeof cp / sizeof(WCHAR)))
        return s;
    std::wstring w(s.size(), L'\0');
    w.resize((size_t)MultiByteToWideChar(cp, 0, s.data(), (int)s.size(), &w[0], (int)w.size()));
    std::string o(w.size() * 3, '\0');
    o.resize((size_t)WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), &o[0], (int)o.size(), nullptr, nullptr));
    return o.empty() ? s : o;
}
#endif
void loadLocked() {
    gLoaded = true;
    gEntries.clear();
    if (FILE* held = fe10::openFile(path(), "r")) fclose(held);   /* waits while another program holds it */
    std::ifstream file(fe10::mods::host_path(path()));
    std::string sec = "general", line;
    while (std::getline(file, line)) {
        std::string l = trim(line);
#ifdef _WIN32
        l = fromAnsi(l);
#endif
        if (l.empty() || l[0] == ';' || l[0] == '#') continue;
        if (l[0] == '[') {
            sec = trim(l.substr(1, l.find(']') - 1));
            continue;
        }
        size_t eq = l.find('=');
        if (eq == std::string::npos) continue;
        std::string v = trim(l.substr(eq + 1));
        size_t c = v.find(" ;");
        if (c != std::string::npos) v = trim(v.substr(0, c));
        gEntries.push_back({sec, trim(l.substr(0, eq)), v});
    }
}
} // namespace

extern "C" {
const char* fe10_user_dir(void) {
    if (gDir.empty()) {
        if (const char* d = getenv("FE10_USER_DIR"); d && *d) gDir = d;
        else {
#ifdef _WIN32
            const char* a = getenv("APPDATA");
            if (a && *a) gDir = std::string(a) + "\\fe10_host";
            else {
                const char* u = getenv("USERPROFILE");
                gDir = std::string(u && *u ? u : ".") + "\\fe10_host";
            }
#elif defined(__linux__)
            /* XDG base directories (host_main.cpp normally sets FE10_USER_DIR already) */
            const char* x = getenv("XDG_DATA_HOME");
            const char* h = getenv("HOME");
            gDir = (x && *x == '/' ? std::string(x) : std::string(h ? h : ".") + "/.local/share") + "/Radiant Dawn";
#else
            const char* h = getenv("HOME");
            gDir = std::string(h ? h : ".") + "/Library/Application Support/fe10_host";
#endif
        }
    }
    return gDir.c_str();
}
void fe10_user_dir_changed(void) {
    std::lock_guard lk{gMu};
    gDir.clear();
    gEntries.clear();
    gLoaded = false;
}
const char* fe10_mods_dir(void) {
    static std::string d;
    if (d.empty()) {
        if (const char* e = getenv("FE10_MODS_DIR"); e && *e) d = e;
        else d = std::string(fe10_user_dir()) + "/mods";
    }
    return d.c_str();
}
int fe10_session_mods_disabled(void) {
    const char* value = getenv("FE10_SESSION_NO_MODS");
    return value && std::strcmp(value, "1") == 0;
}
void fe10_settings_load(void) {
    std::lock_guard lk{gMu};
    loadLocked();
}
int fe10_settings_save(void) {
    std::lock_guard lk{gMu};
    mkdirs(fe10_user_dir());
    std::string tmp = path() + ".tmp";
    FILE* f = fe10::openFile(tmp, "w");
    if (!f) return 0;
    fprintf(f, "; fe10_host settings (written by the game; edit while it is not running)\n");
    std::vector<std::string> secs;
    for (auto& e : gEntries) {
        bool seen = false;
        for (auto& s : secs) seen |= s == e.section;
        if (!seen) secs.push_back(e.section);
    }
    for (auto& s : secs) {
        fprintf(f, "\n[%s]\n", s.c_str());
        for (auto& e : gEntries)
            if (e.section == s) fprintf(f, "%s = %s\n", e.key.c_str(), e.value.c_str());
    }
    bool ok = !ferror(f);
    if (fclose(f) != 0) ok = false;
    if (ok) ok = !fe10::replaceFile(fe10::mods::host_path(tmp), fe10::mods::host_path(path()));
    if (!ok) fe10::removeFile(fe10::mods::host_path(tmp));   /* disk full: keep the old file */
    return ok;
}
/* a copy of settings.ini as it is on disk, next to it; 0 = not copied */
int fe10_settings_backup(const char* suffix) {
    std::lock_guard lk{gMu};
    FILE* a = fe10::openFile(path(), "rb");
    if (!a) return 0;
    FILE* b = fe10::openFile(path() + suffix, "wb");
    bool ok = b != nullptr;
    char buf[4096];
    for (size_t n; b && (n = fread(buf, 1, sizeof buf, a)) > 0;) ok &= fwrite(buf, 1, n, b) == n;
    if (b) ok &= fclose(b) == 0;
    fclose(a);
    return ok;
}
const char* fe10_setting(const char* full, const char* def) {
    std::lock_guard lk{gMu};
    if (!gLoaded) loadLocked();
    std::string s, k;
    split(full, s, k);
    Entry* e = find(s, k);
    if (!e) return def;
    thread_local std::string ret; /* stable until this thread's next call */
    ret = e->value;
    return ret.c_str();
}
int fe10_setting_int(const char* key, int def) {
    const char* v = fe10_setting(key, nullptr);
    return v && *v ? atoi(v) : def;
}
int fe10_setting_bool(const char* key, int def) {
    const char* v = fe10_setting(key, nullptr);
    if (!v || !*v) return def;
    std::string s(v);
    return s == "1" || s == "on" || s == "true" || s == "yes";
}
void fe10_setting_set(const char* full, const char* value) {
    std::lock_guard lk{gMu};
    if (!gLoaded) loadLocked();
    std::string s, k;
    split(full, s, k);
    if (Entry* e = find(s, k)) e->value = value;
    else gEntries.push_back({s, k, value});
}
void fe10_setting_set_int(const char* key, int value) { fe10_setting_set(key, std::to_string(value).c_str()); }

/* graphics.aspect = stretch | 4:3 | 16:9 (docs/port/WIDESCREEN.md). FE10_ASPECT overrides it
   (playtest.py pins "stretch" so screenshots keep their size). */
int fe10_aspect_setting(void) {
    const char* v = getenv("FE10_ASPECT");
    if (!v || !*v) v = fe10_setting("graphics.aspect", nullptr);
    if (!v || !*v) v = "16:9";     /* default (2026-11-16): the game's widescreen mode */
    std::string s(v);
    if (s == "16:9" || s == "wide" || s == "16_9") return FE10_ASPECT_16_9;
    if (s == "4:3" || s == "4_3") return FE10_ASPECT_4_3;
    return FE10_ASPECT_STRETCH;
}
/* the mode the game started with: SCGetAspectRatio reports it, main() reads it once */
int fe10_aspect_boot(void) {
    static const int mode = fe10_aspect_setting();
    return mode;
}
}

namespace fe10::mods {
namespace fs = std::filesystem;

namespace {
std::vector<std::string> split_list(const std::string& text) {
    std::vector<std::string> values;
    for (size_t start = 0; start <= text.size();) {
        size_t end = text.find(',', start);
        if (end == std::string::npos) end = text.size();
        values.push_back(trim(text.substr(start, end - start)));
        start = end + 1;
    }
    return values;
}

std::vector<std::string> directories(const std::string& root) {
    std::vector<std::string> names;
    std::error_code ec;
    for (fs::directory_iterator it(host_path(root), fs::directory_options::skip_permission_denied, ec), end;
         it != end && !ec; it.increment(ec)) {
        auto name = host_text(it->path().filename());
        std::error_code entryError;
        if (!name.empty() && name.front() != '.' && it->is_directory(entryError))
            names.push_back(std::move(name));
    }
    std::sort(names.begin(), names.end());
    return names;
}

bool directory_exists(const std::string& path) {
    std::error_code ec;
    return fs::is_directory(host_path(path), ec);
}
} // namespace

fs::path path_from_text(const std::string& path) {
#ifdef __cpp_char8_t
    return fs::path(std::u8string(path.begin(), path.end()));
#else
    return fs::u8path(path);
#endif
}

std::string path_text(const fs::path& path) {
    auto utf8 = path.generic_u8string();
    return {utf8.begin(), utf8.end()};
}

// The profile, mods folder and settings values come from the environment and
// the CRT. On Windows they use the process code page, not UTF-8.
fs::path host_path(const std::string& path) {
#ifdef _WIN32
    const int size = MultiByteToWideChar(CP_ACP, 0, path.c_str(), -1, nullptr, 0);
    if (size <= 0) return {};
    std::wstring wide(static_cast<size_t>(size), L'\0');
    if (!MultiByteToWideChar(CP_ACP, 0, path.c_str(), -1, &wide[0], size)) return {};
    wide.pop_back();
    return fs::path(wide);
#else
    return fs::path(path);
#endif
}

std::string host_text(const fs::path& path) {
#ifdef _WIN32
    const auto wide = path.generic_wstring();
    if (wide.empty()) return {};
    const int size = WideCharToMultiByte(CP_ACP, 0, wide.c_str(), -1, nullptr, 0, nullptr, nullptr);
    if (size <= 0) return {};
    std::string text(static_cast<size_t>(size), '\0');
    if (!WideCharToMultiByte(CP_ACP, 0, wide.c_str(), -1, &text[0], size, nullptr, nullptr)) return {};
    text.pop_back();
    return text;
#else
    return path.generic_string();
#endif
}

namespace {
constexpr std::streamoff maxManifestBytes = 1 << 20;

void add_variant(Manifest& info, const std::string& name, const std::string& label) {
    if (name.empty() || name == "." || name == ".." || name.find_first_of("/\\:") != std::string::npos)
        return;
    info.variants.push_back(name);
    info.labels.push_back(label.empty() ? name : label);
}

// "dependencies" and "conflicts" items: "id" or {"id": ..., "version": ..., "optional": ...}
bool reference(const json::Value& item, Manifest::Dependency& out) {
    if (item.is_string()) out.id = item.string;
    else if (item.is_object()) {
        out.id = item.string_or("id");
        out.minVersion = item.string_or("version");
        out.optional = item.bool_or("optional", false);
    }
    return !out.id.empty();
}

std::vector<std::string> id_list(const json::Value* list) {
    std::vector<std::string> ids;
    if (list && list->is_array())
        for (const auto& item : list->array) {
            Manifest::Dependency entry;
            if (reference(item, entry)) ids.push_back(std::move(entry.id));
        }
    return ids;
}

void read_json(Manifest& info, std::ifstream& file, const std::string& folderName) {
    info.json = true;
    file.seekg(0, std::ios::end);
    const std::streamoff size = file.tellg();
    file.seekg(0);
    std::string text, problem;
    if (size >= 0 && size <= maxManifestBytes) {
        text.resize(static_cast<size_t>(size));
        file.read(text.data(), size);
        text.resize(static_cast<size_t>(file.gcount()));
    } else {
        problem = "the file is too large";
    }
    const auto document = problem.empty() ? json::parse(text, &problem) : std::nullopt;
    if (document && !document->is_object()) problem = "the top level is not an object";
    if (!problem.empty() || !document) {
        info.error = "mod.json cannot be read (" + problem + ").";
        return;
    }
    const auto& doc = *document;
    if (const auto* id = doc.find("id")) {
        if (!id->is_string() || !valid_package_id(id->string)) {
            info.error = "mod.json has an invalid \"id\".";
            return;
        }
        info.packageId = id->string;
    }
    info.name = doc.string_or("name", folderName);
    if (info.name.empty()) info.name = folderName;
    info.description = doc.string_or("description");
    info.version = doc.string_or("version");
    info.author = doc.string_or("author");
    info.minPortVersion = doc.string_or("min_port_version");
    info.updateUrl = doc.string_or("update_url");
    info.runtime = doc.string_or("runtime");
    info.defaultEnabled = doc.bool_or("default", true);
    info.priority = static_cast<int>(std::clamp(doc.number_or("priority", 0), -1e6, 1e6));
    info.ignoreCategories = doc.string_or("categories") == "ignore";
    if (const auto* variants = doc.find("variants"); variants && variants->is_array())
        for (const auto& item : variants->array) {
            if (item.is_string()) add_variant(info, item.string, {});
            else if (item.is_object()) add_variant(info, item.string_or("folder"), item.string_or("label"));
        }
    if (const auto* list = doc.find("dependencies"); list && list->is_array())
        for (const auto& item : list->array) {
            Manifest::Dependency dependency;
            if (reference(item, dependency)) info.dependencies.push_back(std::move(dependency));
        }
    info.conflicts = id_list(doc.find("conflicts"));
    parse_settings(doc.find("settings"), false, info.settings);
    if (const auto* order = doc.find("load_order"); order && order->is_object()) {
        info.loadAfter = id_list(order->find("after"));
        info.loadBefore = id_list(order->find("before"));
    }
}
} // namespace

bool script_runtime(const std::string& runtime) {
#if defined(FE10_LUAU) && !FE10_LUAU
    (void)runtime;
    return false; // built without the script runtime
#else
    const size_t at = runtime.find('@');
    if (at == std::string::npos || runtime.compare(0, at, scriptRuntimeId) != 0) return false;
    int major = -1, minor = 0;
    const char* text = runtime.c_str() + at + 1;
    const char* end = runtime.c_str() + runtime.size();
    auto parsed = std::from_chars(text, end, major);
    if (parsed.ec != std::errc{}) return false;
    if (parsed.ptr != end) {
        if (*parsed.ptr != '.') return false;
        parsed = std::from_chars(parsed.ptr + 1, end, minor);
        if (parsed.ec != std::errc{} || parsed.ptr != end) return false;
    }
    return major == scriptRuntimeMajor && minor >= 0 && minor <= scriptRuntimeMinor;
#endif
}

int compare_versions(const std::string& a, const std::string& b) {
    const char *pa = a.c_str(), *pb = b.c_str();
    for (;;) {
        unsigned long long va = 0, vb = 0;
        bool da = false, db = false;
        for (; *pa >= '0' && *pa <= '9'; ++pa, da = true) va = std::min(va * 10 + (*pa - '0'), 1000000000ULL);
        for (; *pb >= '0' && *pb <= '9'; ++pb, db = true) vb = std::min(vb * 10 + (*pb - '0'), 1000000000ULL);
        if (va != vb) return va < vb ? -1 : 1;
        const bool moreA = da && *pa == '.', moreB = db && *pb == '.';
        if (!moreA && !moreB) return 0;
        if (moreA) ++pa; else pa = "";
        if (moreB) ++pb; else pb = "";
    }
}

Manifest read_manifest(const std::string& directory, const std::string& id) {
    Manifest info;
    info.id = info.packageId = id;
    // The folder name keeps the host encoding as an identifier. Show it as UTF-8.
    const auto folderName = path_text(host_path(id));
    info.name = folderName;
    if (std::ifstream json(host_path(directory + "/" + id + "/mod.json"), std::ios::binary); json.is_open()) {
        info.present = true;
        read_json(info, json, folderName);
        return info;
    }
    std::ifstream file(host_path(directory + "/" + id + "/mod.ini"));
    info.present = file.is_open();
    std::string variants, labels, line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line.front() == '#' || line.front() == ';' || line.front() == '[') continue;
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        auto key = trim(line.substr(0, eq));
        auto value = trim(line.substr(eq + 1));
        if (key == "name") info.name = value.empty() ? folderName : value;
        else if (key == "description") info.description = value;
        else if (key == "priority") {
            int priority = 0;
            const char* start = value.c_str();
            if (*start == '+') ++start;
            if (std::from_chars(start, value.c_str() + value.size(), priority).ec == std::errc{})
                info.priority = priority;
        } else if (key == "default") info.defaultEnabled = value != "off" && value != "0" && value != "false";
        else if (key == "categories") info.ignoreCategories = value == "ignore";
        else if (key == "variants") variants = value;
        else if (key == "labels") labels = value;
    }
    const auto names = split_list(variants);
    const auto display = split_list(labels);
    for (size_t i = 0; i < names.size(); ++i)
        add_variant(info, names[i], i < display.size() ? display[i] : std::string());
    return info;
}

namespace {
// A mod named in another manifest: by package ID first, else by folder name.
int find_mod(const std::vector<Manifest>& mods, const std::string& name) {
    for (size_t i = 0; i < mods.size(); ++i)
        if (mods[i].packageId == name) return static_cast<int>(i);
    for (size_t i = 0; i < mods.size(); ++i)
        if (mods[i].id == name) return static_cast<int>(i);
    return -1;
}

bool setting_on(const std::string& id, bool defaultEnabled) {
    return fe10_setting_bool(("mods." + id).c_str(), defaultEnabled);
}
} // namespace

void resolve(std::vector<Manifest>& mods) {
    for (auto& mod : mods) {
        mod.required.clear();
        if (mod.error.empty() && !mod.minPortVersion.empty() && compare_versions(mod.minPortVersion, portVersion) > 0)
            mod.error = "Needs version " + mod.minPortVersion + " of the port or later (this is " + portVersion + ").";
        if (mod.error.empty() && !mod.runtime.empty() && !script_runtime(mod.runtime))
            mod.error = "Needs the script runtime \"" + mod.runtime + "\", which this version of the port does not have.";
        for (const auto& dependency : mod.dependencies) {
            if (!mod.error.empty() || dependency.optional) continue;
            const int target = find_mod(mods, dependency.id);
            if (target < 0)
                mod.error = "Needs the mod \"" + dependency.id + "\", which is not installed.";
            else if (!dependency.minVersion.empty() &&
                     compare_versions(mods[target].version, dependency.minVersion) < 0)
                mod.error = "Needs version " + dependency.minVersion + " or later of \"" + mods[target].name +
                            "\" (installed: " + (mods[target].version.empty() ? "unknown" : mods[target].version) + ").";
        }
    }
    // A mod cannot load when one it needs cannot. Repeat until nothing changes (chains).
    for (bool changed = true; changed;) {
        changed = false;
        for (auto& mod : mods) {
            if (!mod.error.empty()) continue;
            for (const auto& dependency : mod.dependencies) {
                const int target = dependency.optional ? -1 : find_mod(mods, dependency.id);
                if (target < 0 || mods[target].error.empty()) continue;
                mod.error = "Needs the mod \"" + mods[target].name + "\", which cannot load.";
                changed = true;
                break;
            }
        }
    }
    for (size_t i = 0; i < mods.size(); ++i) {
        std::vector<int> pending{static_cast<int>(i)};
        std::vector<bool> seen(mods.size(), false);
        seen[i] = true;
        while (!pending.empty()) {
            const int current = pending.back();
            pending.pop_back();
            for (const auto& dependency : mods[current].dependencies) {
                const int target = dependency.optional ? -1 : find_mod(mods, dependency.id);
                if (target < 0 || seen[target]) continue;
                seen[target] = true;
                mods[i].required.push_back({mods[target].id, mods[target].defaultEnabled});
                pending.push_back(target);
            }
        }
    }
}

std::vector<Manifest> discover(const std::string& directory) {
    std::vector<Manifest> result;
    for (const auto& id : directories(directory)) result.push_back(read_manifest(directory, id));
    resolve(result);
    return result;
}

bool switched_on(const Manifest& manifest) { return setting_on(manifest.id, manifest.defaultEnabled); }

bool enabled(const Manifest& manifest) {
    if (!manifest.error.empty() || !switched_on(manifest)) return false;
    return std::all_of(manifest.required.begin(), manifest.required.end(), [](const auto& requirement) {
        return setting_on(requirement.id, requirement.defaultEnabled);
    });
}

std::vector<Issue> issues(const std::vector<Manifest>& mods) {
    std::vector<Issue> found;
    for (size_t i = 0; i < mods.size(); ++i) {
        const auto& mod = mods[i];
        if (!mod.error.empty()) {
            found.push_back({mod.id, true, mod.error});
            continue;
        }
        for (size_t j = 0; j < i; ++j)
            if (mods[j].json && mod.json && mods[j].packageId == mod.packageId)
                found.push_back({mod.id, false, "Has the same package ID as \"" + mods[j].name + "\" (" + mod.packageId + ")."});
        if (!switched_on(mod)) continue;
        for (const auto& requirement : mod.required)
            if (!setting_on(requirement.id, requirement.defaultEnabled)) {
                const int target = find_mod(mods, requirement.id);
                found.push_back({mod.id, true, "Needs the mod \"" + (target < 0 ? requirement.id : mods[target].name) +
                                               "\", which is switched off."});
                break;
            }
        for (const auto& name : mod.conflicts) {
            const int target = find_mod(mods, name);
            if (target >= 0 && static_cast<size_t>(target) != i && enabled(mods[target]))
                found.push_back({mod.id, false, "Conflicts with \"" + mods[target].name + "\"."});
        }
        // "after" and "before" naming each other, directly or through dependencies
        for (const auto& name : mod.loadBefore) {
            const int target = find_mod(mods, name);
            if (target < 0) continue;
            const auto& other = mods[target];
            const bool needs = std::any_of(mod.required.begin(), mod.required.end(),
                                           [&](const auto& requirement) { return requirement.id == other.id; });
            const bool after = std::find(mod.loadAfter.begin(), mod.loadAfter.end(), name) != mod.loadAfter.end();
            const bool otherBefore = std::any_of(other.loadBefore.begin(), other.loadBefore.end(), [&](const auto& id) {
                return id == mod.packageId || id == mod.id;
            });
            if (needs || after || otherBefore)
                found.push_back({mod.id, false, "Its load order contradicts \"" + other.name + "\"; the list order is used."});
        }
    }
    return found;
}

std::string selected_variant(const Manifest& manifest) {
    if (manifest.variants.empty()) return {};
    std::string selected = fe10_setting(("mods." + manifest.id + ".variant").c_str(), "");
    if (std::find(manifest.variants.begin(), manifest.variants.end(), selected) != manifest.variants.end())
        return selected;
    return manifest.variants.front();
}

std::string setting_key(const Manifest& manifest, const std::string& name) {
    const auto& folder = manifest.id;
    if (folder.empty() || folder.front() == ' ' || folder.back() == ' ' ||
        folder.find_first_of("=[];#") != std::string::npos) return {};
    for (unsigned char c : folder)
        if (c < 0x20 || c == 0x7F) return {};
    return "mod-config." + folder + "." + name;
}

std::string setting_value(const Manifest& manifest, const Manifest::Setting& setting) {
    const auto key = setting_key(manifest, setting.name);
    const char* stored = key.empty() ? nullptr : fe10_setting(key.c_str(), nullptr);
    if (!stored) return setting.fallback;
    const std::string text = stored;
    std::string value;
    switch (setting.type) {
    case settingBool:
        if (text == "on" || text == "true" || text == "1" || text == "yes") value = "on";
        else if (text == "off" || text == "false" || text == "0" || text == "no") value = "off";
        else return setting.fallback;
        break;
    case settingInt: {
        long long parsed = 0;
        const auto result = std::from_chars(text.data(), text.data() + text.size(), parsed);
        if (result.ec != std::errc{} || result.ptr != text.data() + text.size() ||
            !setting_in_range(setting, static_cast<double>(parsed))) return setting.fallback;
        value = std::to_string(parsed);
        break;
    }
    case settingFloat: {
        if (text.empty()) return setting.fallback;
        char* end = nullptr;
        const double parsed = std::strtod(text.c_str(), &end);
        if (end != text.c_str() + text.size() || !std::isfinite(parsed) || !setting_in_range(setting, parsed))
            return setting.fallback;
        value = setting_float_text(parsed);
        break;
    }
    default:
        if (!valid_setting_string(text)) return setting.fallback;
        value = text;
        break;
    }
    if (!setting.options.empty() &&
        std::none_of(setting.options.begin(), setting.options.end(),
                     [&](const Manifest::Option& option) { return option.value == value; })) return setting.fallback;
    return value;
}

std::string active_root(const std::string& directory, const Manifest& manifest, const std::string& variant) {
    return directory + "/" + manifest.id + (variant.empty() ? "" : "/" + variant);
}

std::vector<std::string> disc_folders(const std::string& root) {
    std::vector<std::string> folders;
    for (const char* name : {"/files", "/overlay"})
        if (directory_exists(root + name)) folders.push_back(root + name);
    return folders;
}

void visit_files(const fs::path& root, bool skipHidden,
                 const std::function<void(const fs::directory_entry&)>& visit) {
    std::error_code ec;
    for (fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied |
                                                fs::directory_options::follow_directory_symlink, ec), end;
         it != end && !ec; it.increment(ec)) {
        const auto& path = it->path();
        if (skipHidden && path.filename().native().front() == '.') {
            it.disable_recursion_pending();
            continue;
        }
        std::error_code entryError;
        if (it->is_regular_file(entryError)) {
            visit(*it);
        } else if (it->is_symlink(entryError) && it->is_directory(entryError)) {
            // Texture and overlay packs may use linked directories. Skip only a link back to an ancestor.
            const auto target = fs::canonical(path, entryError);
            for (auto ancestor = path.parent_path(); !entryError; ancestor = ancestor.parent_path()) {
                if (fs::canonical(ancestor, entryError) == target) {
                    it.disable_recursion_pending();
                    break;
                }
                if (ancestor == root || ancestor == ancestor.parent_path()) break;
            }
            if (entryError) it.disable_recursion_pending();
        }
    }
}

namespace {
// The category folders of a textures/ folder.
TextureLayout folder_layout(const std::string& textures) {
    TextureLayout layout;
    const auto subs = directories(textures);
    for (const auto& sub : subs) {
        bool recognized = false;
        for (int c = 0; c < categoryCount; ++c) {
            if (sub == categories[c]) layout.hd[c] = textures + "/" + sub;
            else if (sub == std::string(categories[c]) + "-original") layout.original[c] = textures + "/" + sub;
            else continue;
            recognized = true;
            break;
        }
        if (!recognized) layout.extra.push_back(textures + "/" + sub);
    }
    // Loose files are used only when there are no category folders.
    if (subs.empty()) layout.hd[otherCategory] = textures;
    return layout;
}
} // namespace

TextureLayout texture_layout(const Manifest& manifest, const std::string& root) {
    TextureLayout layout;
    auto textures = root + "/textures";
    if (directory_exists(textures)) {
        layout = folder_layout(textures);
    } else if (!manifest.present && manifest.variants.empty() && disc_folders(root).empty() &&
               !directory_exists(root + "/videos")) {
        layout.hd[otherCategory] = root;
    }
    return layout;
}

TextureLayout pack_layout(const std::string& root) {
    if (directory_exists(root + "/textures")) return folder_layout(root + "/textures");
    TextureLayout layout = folder_layout(root);
    // Without category folders everything in the pack counts as "other", subfolders included.
    if (std::all_of(layout.hd.begin(), layout.hd.end(), [](const auto& dir) { return dir.empty(); })) {
        layout = {};
        layout.hd[otherCategory] = root;
    }
    return layout;
}

bool category_hd(int category) {
    return std::string(fe10_setting((std::string("textures.") + categories[category]).c_str(), "hd")) != "original";
}

std::vector<std::string> texture_folders(const Manifest& manifest, const TextureLayout& layout, int category) {
    if (!category_hd(category)) {
        if (!manifest.ignoreCategories) return {};
        if (!layout.original[category].empty()) return {layout.original[category]};
    }
    std::vector<std::string> paths;
    if (!layout.hd[category].empty()) paths.push_back(layout.hd[category]);
    if (category == otherCategory) paths.insert(paths.end(), layout.extra.begin(), layout.extra.end());
    return paths;
}

std::string encode_order(const std::vector<std::string>& ids) {
    // Delimit hexadecimal UTF-8 bytes so commas, spaces and INI punctuation can be used in folder names.
    constexpr char hex[] = "0123456789abcdef";
    std::string value;
    for (const auto& id : ids) {
        if (!value.empty()) value += ',';
        for (unsigned char byte : id) {
            value += hex[byte >> 4];
            value += hex[byte & 15];
        }
    }
    return value;
}

std::vector<std::string> read_order() {
    std::vector<std::string> ids;
    for (const auto& token : split_list(fe10_setting("mod-order.ids", ""))) {
        if (token.empty() || token.size() % 2) continue;
        std::string id;
        for (size_t i = 0; i < token.size(); i += 2) {
            unsigned byte = 0;
            auto end = token.data() + i + 2;
            if (std::from_chars(end - 2, end, byte, 16).ptr != end) break;
            id += static_cast<char>(byte);
        }
        if (id.size() == token.size() / 2 && std::find(ids.begin(), ids.end(), id) == ids.end())
            ids.push_back(std::move(id));
    }
    return ids;
}

void order_by_priority(std::vector<Manifest>& mods, const std::vector<std::string>& order, bool disc) {
    std::sort(mods.begin(), mods.end(), [&](const Manifest& a, const Manifest& b) {
        auto ia = std::find(order.begin(), order.end(), a.id);
        auto ib = std::find(order.begin(), order.end(), b.id);
        if (ia != ib) return ia < ib;
        if (!disc && a.priority != b.priority) return a.priority > b.priority;
        return a.id > b.id;
    });
    // Manifest hints among the mods the user has not placed, which the sort left at the end:
    // above[j] lists the mods that must rank above mod j.
    const size_t first = std::partition_point(mods.begin(), mods.end(), [&](const Manifest& mod) {
        return std::find(order.begin(), order.end(), mod.id) != order.end();
    }) - mods.begin();
    const size_t count = mods.size() - first;
    std::vector<std::vector<size_t>> above(count);
    bool hints = false;
    const auto unplaced = [&](const std::string& name) -> int {
        for (int pass = 0; pass < 2; ++pass)
            for (size_t i = 0; i < count; ++i)
                if ((pass ? mods[first + i].id : mods[first + i].packageId) == name) return static_cast<int>(i);
        return -1;
    };
    const auto rank = [&](size_t winner, int loser) {
        if (loser < 0 || winner == static_cast<size_t>(loser)) return;
        above[static_cast<size_t>(loser)].push_back(winner);
        hints = true;
    };
    for (size_t i = 0; i < count; ++i) {
        const auto& mod = mods[first + i];
        for (const auto& dependency : mod.dependencies) rank(i, unplaced(dependency.id));
        for (const auto& name : mod.loadAfter) rank(i, unplaced(name));
        for (const auto& name : mod.loadBefore)
            if (const int winner = unplaced(name); winner >= 0) rank(static_cast<size_t>(winner), static_cast<int>(i));
    }
    if (!hints) return;
    // Stable topological order: always the first remaining mod with nothing left above it,
    // or simply the first remaining one when the hints form a cycle.
    std::vector<Manifest> sorted;
    std::vector<bool> placed(count, false);
    for (size_t done = 0; done < count; ++done) {
        size_t pick = count;
        for (size_t i = 0; i < count && pick == count; ++i) {
            if (placed[i]) continue;
            const bool free = std::all_of(above[i].begin(), above[i].end(), [&](size_t j) { return placed[j]; });
            if (free) pick = i;
        }
        for (size_t i = 0; i < count && pick == count; ++i)
            if (!placed[i]) pick = i;
        placed[pick] = true;
        sorted.push_back(std::move(mods[first + pick]));
    }
    std::move(sorted.begin(), sorted.end(), mods.begin() + static_cast<std::ptrdiff_t>(first));
}
} // namespace fe10::mods

extern "C" {
int fe10_mod_enabled(const char* modsDir, const char* id) {
    if (fe10_session_mods_disabled()) return 0;
    for (const auto& mod : fe10::mods::discover(modsDir))   /* the whole set: dependencies */
        if (mod.id == id) return fe10::mods::enabled(mod);
    return 0;
}
const char* fe10_mod_variants(const char* modsDir, const char* id) {
    thread_local std::string variants;
    variants.clear();
    for (const auto& name : fe10::mods::read_manifest(modsDir, id).variants) {
        /* the bold variant of the sharp font is gone (2026-12-27): one built before still has it */
        if (!variants.empty() && !strcmp(id, "sharp-font")) break;
        if (!variants.empty()) variants += ',';
        variants += name;
    }
    return variants.c_str();
}
const char* fe10_mod_variant(const char* modsDir, const char* id) {
    thread_local std::string selected;
    selected = fe10::mods::selected_variant(fe10::mods::read_manifest(modsDir, id));
    return selected.c_str();
}
}
