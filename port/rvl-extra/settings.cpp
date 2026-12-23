/* Settings file for the mod layer and the in-game menu (docs/port/MODS.md).

   $FE10_USER_DIR/settings.ini, default ~/Library/Application Support/fe10_host/settings.ini.
   Plain INI: [section] headers, key = value lines, ';' or '#' comments. The file is rewritten
   on save in its original order; keys the menu does not know are kept, so a newer build's
   settings survive an older build. Accessed as "section.key". */
#include "fe10/mods.h"

#include <cstdio>
#include <cstdlib>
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
    FILE* f = fopen(path().c_str(), "r");
    if (!f) return;
    char buf[1024];
    std::string sec = "general";
    while (fgets(buf, sizeof buf, f)) {
        std::string l = trim(buf);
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
    fclose(f);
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
const char* fe10_mods_dir(void) {
    static std::string d;
    if (d.empty()) {
        if (const char* e = getenv("FE10_MODS_DIR"); e && *e) d = e;
        else d = std::string(fe10_user_dir()) + "/mods";
    }
    return d.c_str();
}
void fe10_settings_load(void) {
    std::lock_guard lk{gMu};
    loadLocked();
}
int fe10_settings_save(void) {
    std::lock_guard lk{gMu};
    mkdirs(fe10_user_dir());
    std::string tmp = path() + ".tmp";
    FILE* f = fopen(tmp.c_str(), "w");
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
    ok &= fclose(f) == 0;
    if (!ok) return 0;   /* disk full: keep the old file */
#ifdef _WIN32
    return MoveFileExA(tmp.c_str(), path().c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
#else
    return rename(tmp.c_str(), path().c_str()) == 0;
#endif
}
/* a copy of settings.ini as it is on disk, next to it; 0 = not copied */
int fe10_settings_backup(const char* suffix) {
    std::lock_guard lk{gMu};
    FILE* a = fopen(path().c_str(), "rb");
    if (!a) return 0;
    FILE* b = fopen((path() + suffix).c_str(), "wb");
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

/* ---- mod switches shared by the DVD overlay (dvd_rvl.cpp) and the menu (mods.cpp) ----
   mod.ini keys: default = on|off (when settings.ini has no [mods] line for it),
   variants = a,b,... (subfolders <mod>/<variant>/; the first is the default). */
namespace {
std::string modIni(const char* dir, const char* id, const char* key) {
    std::string path = std::string(dir) + "/" + id + "/mod.ini";
    FILE* f = fopen(path.c_str(), "r");
    if (!f) return "";
    char buf[512];
    std::string out;
    while (fgets(buf, sizeof buf, f)) {
        std::string l = trim(buf);
        size_t eq = l.find('=');
        if (eq == std::string::npos || l[0] == ';' || l[0] == '#' || l[0] == '[') continue;
        if (trim(l.substr(0, eq)) == key) out = trim(l.substr(eq + 1));
    }
    fclose(f);
    return out;
}
}
extern "C" {
int fe10_mod_enabled(const char* modsDir, const char* id) {
    std::string d = modIni(modsDir, id, "default");
    int def = !(d == "off" || d == "0" || d == "false");
    return fe10_setting_bool((std::string("mods.") + id).c_str(), def);
}
const char* fe10_mod_variants(const char* modsDir, const char* id) {
    thread_local std::string v;
    v = modIni(modsDir, id, "variants");
    return v.c_str();
}
const char* fe10_mod_variant(const char* modsDir, const char* id) {
    thread_local std::string cur;
    std::string list = fe10_mod_variants(modsDir, id);
    if (list.empty()) return "";
    std::string first = trim(list.substr(0, list.find(',')));
    cur = fe10_setting((std::string("mods.") + id + ".variant").c_str(), first.c_str());
    /* unknown value: fall back to the first variant (names may contain spaces) */
    bool known = false;
    for (size_t a = 0; a <= list.size();) {
        size_t b = list.find(',', a);
        if (b == std::string::npos) b = list.size();
        known |= trim(list.substr(a, b - a)) == cur;
        a = b + 1;
    }
    if (!known) cur = first;
    return cur.c_str();
}
}
