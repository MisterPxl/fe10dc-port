/* Cloud saves (mod menu item 16, docs/port/MODS.md "Cloud saves").

   settings.ini [cloud] saves = off | icloud (default off). When on, the save files of the
   game's NAND data folder (FE10_US.dat, banner.bin, i.e. every plain file there) are mirrored
   to a folder in the player's iCloud and back:

   - pull: when the game first uses the NAND folder,
     every cloud file that is newer than the local one (by modification time) replaces it; the
     local file is kept as backup/<name>.<time> first.
   - push: after the game closes a save file it wrote (NANDClose) the file is copied to the
     cloud folder (temporary name + rename) with the local modification time.

   So the last device that saved wins; a save made on two devices without a sync in between
   keeps the older one only in the backup folder.

   Cloud folder:
     $FE10_CLOUD_DIR                      tests (any folder)
     iOS: the app's iCloud container      <container>/Documents/Saves (cloud_apple.mm; needs the
                                          iCloud entitlement, docs/port/IOS.md)
     macOS: ~/Library/Mobile Documents/<container folder>/Documents/Saves, the same container
          as seen by iCloud Drive on the Mac (container FE10_ICLOUD_CONTAINER, default
          iCloud.local.fe10.host -> folder iCloud~local~fe10~host)
   The container must exist on the account (created by the signed iOS app) for iCloud to sync
   it between devices. */
#include "fe10/mods.h"
#include "fe10/cloud.h"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <mutex>
#include <string>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#include <sys/utime.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <sys/time.h>
#endif
#include <vector>

#ifndef FE10_ICLOUD_CONTAINER
#define FE10_ICLOUD_CONTAINER "iCloud.local.fe10.host"
#endif

#if defined(FE10_IOS)
extern "C" const char* fe10_cloud_container_path(const char* id);   /* cloud_apple.mm */
extern "C" void fe10_cloud_download(const char* dir);               /* cloud_apple.mm */
#endif

namespace {
std::mutex gMu;
std::string gLocal;     /* NAND data folder (set by nand_host.cpp) */
std::string gStatus = "off";
time_t gLastSync;
bool gSyncThisSession;

bool isFile(const std::string& p, struct stat* st) { return stat(p.c_str(), st) == 0 && S_ISREG(st->st_mode); }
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
std::vector<std::string> files(const std::string& dir) {
    std::vector<std::string> v;
    if (DIR* d = opendir(dir.c_str())) {
        while (dirent* e = readdir(d)) {
            if (e->d_name[0] == '.') continue;
            struct stat st;
            if (isFile(dir + "/" + e->d_name, &st)) v.push_back(e->d_name);
        }
        closedir(d);
    }
    return v;
}
/* copy src -> dst through dst.tmp + rename, then give dst the modification time mt */
bool copyFile(const std::string& src, const std::string& dst, time_t mt) {
    FILE* in = fopen(src.c_str(), "rb");
    if (!in) return false;
    std::string tmp = dst + ".fe10tmp";
    FILE* out = fopen(tmp.c_str(), "wb");
    if (!out) {
        fclose(in);
        return false;
    }
    char buf[1 << 16];
    size_t n;
    bool ok = true;
    while ((n = fread(buf, 1, sizeof buf, in)) > 0) ok &= fwrite(buf, 1, n, out) == n;
    ok &= !ferror(in);
    fclose(in);
    ok &= fclose(out) == 0;
#ifdef _WIN32
    if (!ok || !MoveFileExA(tmp.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        remove(tmp.c_str());
        return false;
    }
    struct _utimbuf ut;
    ut.actime = mt;
    ut.modtime = mt;
    _utime(dst.c_str(), &ut);
#else
    if (!ok || rename(tmp.c_str(), dst.c_str()) != 0) {
        remove(tmp.c_str());
        return false;
    }
    struct timeval tv[2] = {{mt, 0}, {mt, 0}};
    utimes(dst.c_str(), tv);
#endif
    return true;
}

std::string cloudDir() {
    if (const char* e = getenv("FE10_CLOUD_DIR"); e && *e) return e;
#if defined(FE10_IOS)
    const char* c = fe10_cloud_container_path(FE10_ICLOUD_CONTAINER);
    return c && *c ? std::string(c) + "/Documents/Saves" : std::string();
#elif defined(__APPLE__)
    const char* h = getenv("HOME");
    std::string md = std::string(h ? h : ".") + "/Library/Mobile Documents";
    struct stat st;
    std::string id = FE10_ICLOUD_CONTAINER;
    for (char& ch : id) if (ch == '.') ch = '~';
    const std::string container = md + "/" + id;
    if (stat(container.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) return {};
    return container + "/Documents/Saves";
#else
    return std::string();
#endif
}

bool campaign() {
    const char* id = getenv("FE10_CAMPAIGN");   /* campaign_host.cpp: its saves stay on this machine */
    return id && *id;
}

bool enabled() { return !campaign() && strcmp(fe10_setting(fe10::cloud::key, "off"), "icloud") == 0; }

bool testSave() {
    const char* dir = getenv("FE10_CLOUD_DIR");
    return getenv("FE10_NAND_TEMPLATE") && (!dir || !*dir);
}

void pullLocked() {
    if (gLocal.empty()) return;
    std::string cd = cloudDir();
    if (cd.empty()) {
        gStatus = "iCloud not available";
        gSyncThisSession = false;
        return;
    }
    mkdirs(cd);
    struct stat folder;
    if (stat(cd.c_str(), &folder) != 0 || !S_ISDIR(folder.st_mode)) {
        gStatus = "could not open the sync folder";
        gSyncThisSession = false;
        return;
    }
#if defined(FE10_IOS)
    fe10_cloud_download(cd.c_str());   /* evicted files: start downloading, wait a little */
#endif
    int got = 0;
    bool ok = true;
    for (const std::string& n : files(cd)) {
        if (n.find(".fe10tmp") != std::string::npos) continue;
        struct stat cs, ls;
        if (!isFile(cd + "/" + n, &cs)) continue;
        bool have = isFile(gLocal + "/" + n, &ls);
        if (have && cs.st_mtime <= ls.st_mtime + 1) continue;
        if (have) {   /* keep the replaced local file */
            mkdirs(gLocal + "/backup");
            char suf[32];
            snprintf(suf, sizeof suf, ".%ld", (long)ls.st_mtime);
            if (!copyFile(gLocal + "/" + n, gLocal + "/backup/" + n + suf, ls.st_mtime)) {
                fprintf(stderr, "fe10: cloud: could not back up %s before sync\n", n.c_str());
                ok = false;
                continue;
            }
        }
        if (copyFile(cd + "/" + n, gLocal + "/" + n, cs.st_mtime)) {
            got++;
            fprintf(stderr, "fe10: cloud: %s from iCloud\n", n.c_str());
        } else ok = false;
    }
    /* local saves the cloud does not have yet (first use on this device) go up */
    for (const std::string& n : files(gLocal)) {
        if (n.find(".fe10tmp") != std::string::npos) continue;
        struct stat cs, ls;
        if (!isFile(gLocal + "/" + n, &ls)) continue;
        if (isFile(cd + "/" + n, &cs) && cs.st_mtime >= ls.st_mtime - 1) continue;
        if (copyFile(gLocal + "/" + n, cd + "/" + n, ls.st_mtime))
            fprintf(stderr, "fe10: cloud: %s to iCloud\n", n.c_str());
        else ok = false;
    }
    if (ok) gLastSync = time(nullptr);
    gStatus = !ok ? "sync incomplete" : got ? "synced (downloaded saves)" : "synced";
}
} // namespace

extern "C" {
/* nand_host.cpp: the NAND data folder is known (first NAND use); pull when on */
void fe10_cloud_init(const char* localDir) {
    std::lock_guard lk{gMu};
    gLocal = localDir;
    mkdirs(gLocal);
    gSyncThisSession = enabled() && !testSave();
    gLastSync = 0;
    gStatus = testSave() ? "off (test save)" : "off";
    if (gSyncThisSession) pullLocked();
}
/* nand_host.cpp: a file the game wrote was closed */
void fe10_cloud_saved(const char* localPath) {
    std::lock_guard lk{gMu};
    if (gLocal.empty() || !gSyncThisSession) return;
    std::string p = localPath;
    for (size_t k; (k = p.find("/./")) != std::string::npos;) p.erase(k, 2);   /* NAND paths keep "./" */
    if (p.compare(0, gLocal.size() + 1, gLocal + "/") != 0) return;
    std::string name = p.substr(gLocal.size() + 1);
    if (name.find('/') != std::string::npos) return;
    std::string cd = cloudDir();
    if (cd.empty()) {
        gStatus = "iCloud not available";
        return;
    }
    mkdirs(cd);
    struct stat ls;
    if (!isFile(p, &ls)) return;
    if (copyFile(p, cd + "/" + name, ls.st_mtime)) {
        gLastSync = time(nullptr);
        gStatus = "backed up";
        fprintf(stderr, "fe10: cloud: %s to iCloud\n", name.c_str());
    } else {
        gStatus = std::string("Upload failed: ") + strerror(errno);
    }
}
const char* fe10_cloud_unavailable(void) {
    if (testSave()) return "Cloud sync is unavailable for test saves.";
    if (campaign()) return "Cloud sync is unavailable in a campaign.";
    if (!cloudDir().empty()) return nullptr;
#ifdef _WIN32
    return "iCloud save sync is unavailable on Windows.";
#else
    return "The Radiant Dawn iCloud container is unavailable.";
#endif
}

/* The status describes the running session. The setting is read again at the next NAND startup. */
void fe10_cloud_status(char* buf, int n, char* dir, int dn) {
    std::lock_guard lk{gMu};
    std::string s = gStatus;
    if (gLastSync) {
        char t[32];
        strftime(t, sizeof t, " (%H:%M)", localtime(&gLastSync));
        s += t;
    }
    snprintf(buf, n, "%s", s.c_str());
    if (dir && dn > 0) snprintf(dir, dn, "%s", cloudDir().c_str());
}
}
