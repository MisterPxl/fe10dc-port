/* dvd_rvl.cpp: RVL DVD file API over the extracted disc folder (P3, docs/port/P3_BOOT.md 6) or
 * the disc image itself (disc_image.cpp, docs/port/DISC_IMAGE.md).
 *
 * The file system is the disc's own FST (orig/<ver>/sys/fst.bin, next to the files
 * folder), so entry numbers, directory order and DVDConvertPathToEntrynum behave as on the
 * Wii; the data of entry n is read from <files>/<path of n>. DVDInit also copies the disc
 * ID (boot.bin 0x00-0x1F) to 0x80000000 as the apploader does.
 *
 * DVDFileInfo / DVDCommandBlock are game memory with the Wii layout; the fields game code
 * reads are written natively: cb.state (0x0C), cb.transferredSize (0x20), startAddr (0x30),
 * length (0x34). Reads are synchronous host reads; the asynchronous variants complete
 * through fe10_irq_post, i.e. the callback runs later as an interrupt handler, as on the Wii.
 *
 * Virtual file system (fe10/vfs.hpp, docs/port/VFS.md): a file at
 * <user dir>/mods/<mod>/files/<disc path> (or <mod>/<variant>/files/, see the manifest's
 * "variants"; "overlay" is accepted in place of "files") replaces that disc file for every
 * enabled mod; the entry keeps its number,
 * only its data and length change. A path the FST does not have becomes a new entry after
 * the FST's own, found by its full path. Mods are applied once at DVDInit, lowest priority
 * first, so switching such a mod takes effect at the next game session. In-memory buffers
 * (fe10::vfs::add_buffer, battlemodels.cpp) replace or add files at any time and win over
 * mod files.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _WIN32
#include <strings.h>
#else
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif
#include <algorithm>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <memory>
#include <mutex>
#include <vector>

#include "fe10/disc_image.h"
#include "fe10/host.h"
#include "fe10/mods.h"
#include "fe10/mod_catalog.hpp"
#include "fe10/scripts.h"
#include "fe10/vfs.hpp"
#ifdef FE10_PRELAUNCH
#include "../editor/host.hpp"
#include "../editor/campaign_host.hpp"
#endif
#include "fe10/replacefile.h"

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#elif defined(__linux__)
#include <iconv.h>
#endif

namespace {
struct Entry {
    bool dir;
    uint32_t parent;   /* dir: parent entry */
    uint32_t next;     /* dir: first entry after the directory */
    uint32_t offset;   /* file: disc offset >> 2 */
    uint32_t length;   /* file: bytes of the current data (mem, else host, else the disc file) */
    uint32_t discLength;  /* file: bytes of the disc file; 0 for a new file */
    uint32_t hostLength;  /* file: bytes of the mod file `host` */
    bool gone;         /* new file whose only data, a buffer, was removed: not found any more */
    uint32_t link;     /* new file: the disc's entry whose data it shows (vfs::link_folder), or 0 */
    std::string name;
    std::string path;  /* host path relative to the files root */
    std::string host;  /* mod overlay: absolute host path replacing the disc file, or empty */
    std::shared_ptr<const std::vector<uint8_t>> mem;  /* in-memory replacement (fe10::vfs::add_buffer), or null */
};
/* Entries 0..gDiscCount-1 are the disc's FST. New files follow; their strings never change
   once created, and the vector never reallocates (capacity reserved at load), so readers
   only need gDvdMu for mem, length and gone. */
std::vector<Entry> gFst;
uint32_t gDiscCount;
enum { kNewFiles = 32768 };
/* fe10::vfs::key(path) -> entry: the disc's files (fixed after load) and the new files */
std::unordered_multimap<std::string, uint32_t> gIndex;
std::unordered_map<std::string, uint32_t> gVirtual;

/* FST names are Shift-JIS (e.g. ymu/knight1_sp_\x82\x86); the extracted disc folder and the
   mods folder use UTF-8 names (knight1_sp_ｆ). Entry.path is the host (UTF-8) form; lookups
   by the game compare Entry.name, which stays Shift-JIS. */
std::string hostName(const std::string& sjis) {
    bool ascii = true;
    for (unsigned char c : sjis) if (c >= 0x80) { ascii = false; break; }
    if (ascii) return sjis;
#ifdef __APPLE__
    CFStringRef cf = CFStringCreateWithBytes(nullptr, (const UInt8*)sjis.data(), (CFIndex)sjis.size(),
                                             kCFStringEncodingShiftJIS, false);
    if (cf) {
        char buf[1024];
        bool ok = CFStringGetCString(cf, buf, sizeof buf, kCFStringEncodingUTF8);
        CFRelease(cf);
        if (ok) return buf;
    }
#elif defined(__linux__)
    /* glibc iconv; CP932 is the Windows/Nintendo superset of Shift-JIS */
    for (const char* enc : {"CP932", "SHIFT_JIS"}) {
        iconv_t cd = iconv_open("UTF-8", enc);
        if (cd == (iconv_t)-1) continue;
        std::string in = sjis;
        char out[1024];
        char* ip = &in[0];
        char* op = out;
        size_t il = in.size(), ol = sizeof out - 1;
        size_t r = iconv(cd, &ip, &il, &op, &ol);
        iconv_close(cd);
        if (r != (size_t)-1 && il == 0) return std::string(out, (size_t)(op - out));
    }
#elif defined(_WIN32)
    int wlen = MultiByteToWideChar(932 /* Shift-JIS */, 0, sjis.data(), (int)sjis.size(), nullptr, 0);
    if (wlen > 0) {
        std::wstring ws((size_t)wlen, L'\0');
        MultiByteToWideChar(932, 0, sjis.data(), (int)sjis.size(), &ws[0], wlen);
        int ulen = WideCharToMultiByte(CP_UTF8, 0, ws.data(), wlen, nullptr, 0, nullptr, nullptr);
        if (ulen > 0) {
            std::string out((size_t)ulen, '\0');
            WideCharToMultiByte(CP_UTF8, 0, ws.data(), wlen, &out[0], ulen, nullptr, nullptr);
            return out;
        }
    }
#endif
    fprintf(stderr, "fe10: DVD: cannot convert the Shift-JIS name %s\n", sjis.c_str());
    return sjis;
}
FILE* openUtf8Read(const std::string& path) {
#ifdef _WIN32
    int wlen = MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, nullptr, 0);
    if (wlen > 0) {
        std::wstring wp((size_t)wlen, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, &wp[0], wlen);
        FILE* f = _wfopen(wp.c_str(), L"rb");
        if (f) return f;
    }
#endif
    return fopen(path.c_str(), "rb");
}
std::string gRoot = "orig/RFEE01/files";
uint32_t gCurDir;
bool gInit;

/* len bytes (inside the file) of an entry without in-memory data: mod file (`host`), else disc image or
   unpacked disc. The bytes read, or -1 when it cannot be opened or read */
int64_t readFile(uint32_t ent, const std::string& host, void* dst, size_t len, uint32_t off) {
    if (gFst[ent].link) ent = gFst[ent].link;
    if (host.empty() && fe10_disc_active()) return ent < gDiscCount ? fe10_disc_read(ent, dst, len, off) : -1;
    FILE* f = openUtf8Read(host.empty() ? gRoot + "/" + gFst[ent].path : host);
    if (!f) return -1;
    fseek(f, (long)off, SEEK_SET);
    const size_t got = fread(dst, 1, len, f);
    fclose(f);
    return (int64_t)got;
}

uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

bool setNewFile(const std::string& path, const std::string* host, uint32_t hostLength,
                std::shared_ptr<const std::vector<uint8_t>> mem);

void overlayDir(const std::string& root, int& replaced, int& added) {
    const auto base = fe10::mods::host_path(root);
    fe10::mods::visit_files(base, true, [&](const std::filesystem::directory_entry& entry) {
        const auto relative = fe10::mods::path_text(entry.path().lexically_relative(base));
        std::error_code ec;
        const auto size = entry.file_size(ec);
        if (ec) return;
        const auto host = fe10::mods::path_text(entry.path());
        const auto range = gIndex.equal_range(fe10::vfs::key(relative));
        if (range.first == range.second) {
            if (setNewFile(relative, &host, static_cast<uint32_t>(size), nullptr)) {
                fprintf(stderr, "fe10: mod file %s (new) -> %s\n", relative.c_str(), host.c_str());
                ++added;
            }
            return;
        }
        for (auto it = range.first; it != range.second; ++it) {
            Entry& disc = gFst[it->second];
            disc.host = host;
            disc.hostLength = disc.length = static_cast<uint32_t>(size);
            fprintf(stderr, "fe10: mod file %s -> %s\n", disc.path.c_str(), disc.host.c_str());
            ++replaced;
        }
    });
}

void applyOverlay() {
    if (fe10_session_mods_disabled()) return;
    const std::string directory = fe10_mods_dir();
    auto mods = fe10::mods::discover(directory);
    fe10::mods::order_by_priority(mods, fe10::mods::read_order(), true);
    int replaced = 0, added = 0;
    for (auto mod = mods.rbegin(); mod != mods.rend(); ++mod)
        if (fe10::mods::enabled(*mod)) {
            const auto root = fe10::mods::active_root(directory, *mod, fe10::mods::selected_variant(*mod));
            for (const auto& folder : fe10::mods::disc_folders(root)) overlayDir(folder, replaced, added);
        }
    if (replaced || added) fprintf(stderr, "fe10: mods replace %d disc files and add %d\n", replaced, added);
}
int32_t lookupPath(const char* path, bool hostForm);
int32_t lookup(const char* path) { return lookupPath(path, false); }
/* the helpers below take host (UTF-8) paths (fe10::vfs, battlemodels.cpp: units.txt keys such
   as ymu/knight1_sp_ｆ, Fiona): the game's lookup compares the Shift-JIS FST names, so a
   non-ASCII path is found by its host form instead */
int32_t lookupHost(const std::string& path) {
    int32_t e = lookupPath(path.c_str(), true);
    if (e >= 0) return e;
    for (unsigned char c : path)
        if (c >= 0x80) {
            const auto it = gIndex.find(fe10::vfs::key(path));
            return it == gIndex.end() ? -1 : (int32_t)it->second;
        }
    return -1;
}
}  // namespace

/* Shift-JIS game name (FST / FE10AnimData strings) -> host UTF-8 form */
std::string fe10_dvd_host_name(const std::string& sjis) { return hostName(sjis); }
/* fopen of a UTF-8 host path (Windows: _wfopen; the battle-models mod's motion folders, Fiona's knight1_sp_\uFF46) */
FILE* fe10_fopen_utf8(const std::string& path) { return openUtf8Read(path); }

/* The game calls the DVD API from its main thread and from the file loader thread, and the
   battle-models mod replaces entries from whichever thread opens a folder first: the open-file
   table, the virtual entries and each entry's in-memory data (shared_ptr) change under this
   lock. Never held while calling fe10_battle_models_touch (that takes gPlanMutex and comes
   back here through lookup / fe10_dvd_replace). */
static std::mutex gDvdMu;

void fe10_battle_models_apply();   /* battlemodels.cpp */
void fe10_battle_models_touch(const std::string& path);

namespace {
/* all the bytes of a file without in-memory data; `original`: the disc's own file, not the mod's */
bool readAll(uint32_t ent, bool original, uint32_t length, std::vector<uint8_t>& out) {
    out.resize(length);
    return readFile(ent, original ? std::string() : gFst[ent].host, out.data(), length, 0) == (int64_t)length;
}

/* a new file: created, or given new data. The caller does not hold gDvdMu. */
bool setNewFile(const std::string& path, const std::string* host, uint32_t hostLength,
                std::shared_ptr<const std::vector<uint8_t>> mem) {
    const std::string p = fe10::vfs::normalize(path);
    const std::string k = fe10::vfs::key(p);
    if (k.empty()) return false;
    std::lock_guard<std::mutex> g(gDvdMu);
    auto it = gVirtual.find(k);
    if (it == gVirtual.end()) {
        if (gFst.size() >= (size_t)gDiscCount + kNewFiles) {
            fprintf(stderr, "fe10: DVD: no room for the new file %s\n", p.c_str());
            return false;
        }
        Entry x{};
        x.path = p;
        x.name = p.substr(p.rfind('/') + 1);
        gFst.push_back(std::move(x));
        it = gVirtual.emplace(k, (uint32_t)gFst.size() - 1).first;
    }
    Entry& x = gFst[it->second];
    if (host) {   /* only at load, before the game's threads read entries */
        x.host = *host;
        x.hostLength = hostLength;
    }
    if (mem) x.mem = std::move(mem);
    x.length = x.mem ? (uint32_t)x.mem->size() : x.hostLength;
    x.gone = false;
    return true;
}
}  // namespace

/* helpers for in-memory replacements (battlemodels.cpp): current data of a file (buffers
   and mod files win), the names in a disc folder, and replacing an entry's data */
bool fe10_dvd_read_disc(const std::string& path, std::vector<uint8_t>& out) {
    fe10::vfs::Source source;
    if (!fe10::vfs::resolve(path, source)) return false;
    if (source.memory) { out = *source.memory; return true; }
    return readAll((uint32_t)lookupHost(path), false, source.length, out);
}
std::vector<std::string> fe10_dvd_list(const std::string& dir) {
    std::vector<std::string> r;
    int32_t e = lookupHost(dir);
    if (e < 0 || !gFst[(uint32_t)e].dir) return r;
    for (uint32_t i = (uint32_t)e + 1; i < gFst[(uint32_t)e].next;) {
        if (!gFst[i].dir) r.push_back(gFst[i].name);
        i = gFst[i].dir ? gFst[i].next : i + 1;
    }
    return r;
}
/* new files by exact name (battlemodels.cpp: "ymu/<model>~/..." for units that alone get a
   battle model out of a shared folder) */
void fe10_dvd_add_virtual(const std::string& path, std::vector<uint8_t>&& data) {
    setNewFile(path, nullptr, 0, std::make_shared<const std::vector<uint8_t>>(std::move(data)));
}
void fe10_dvd_replace(const std::string& path, std::vector<uint8_t>&& data) {
    int32_t e = lookupHost(path);
    if (e < 0 || gFst[(uint32_t)e].dir) return;
    auto mem = std::make_shared<const std::vector<uint8_t>>(std::move(data));
    std::lock_guard<std::mutex> g(gDvdMu);
    Entry& x = gFst[(uint32_t)e];
    x.length = (uint32_t)mem->size();
    x.mem = std::move(mem);
    x.gone = false;
}

namespace fe10::vfs {
bool resolve(const std::string& path, Source& out) {
    int32_t e = lookupHost(path);
    if (e < 0 || gFst[(uint32_t)e].dir) return false;
    const Entry& x = gFst[(uint32_t)e];
    out.fromMod = !x.host.empty();
    out.host = x.host.empty() ? gRoot + "/" + (x.link ? gFst[x.link] : x).path : x.host;
    std::lock_guard<std::mutex> g(gDvdMu);
    out.memory = x.mem;
    out.length = x.length;
    return !x.gone;
}
bool exists(const std::string& path) {
    Source source;
    return resolve(path, source);
}
bool read(const std::string& path, std::vector<uint8_t>& out) { return fe10_dvd_read_disc(path, out); }
bool read_original(const std::string& path, std::vector<uint8_t>& out) {
    int32_t e = lookupHost(path);
    if (e < 0 || (uint32_t)e >= gDiscCount || gFst[(uint32_t)e].dir) return false;
    return readAll((uint32_t)e, true, gFst[(uint32_t)e].discLength, out);
}
bool add_buffer(const std::string& path, std::vector<uint8_t>&& bytes) {
    int32_t e = lookupHost(path);
    if (e >= 0 && gFst[(uint32_t)e].dir) return false;
    if (e >= 0) {
        fe10_dvd_replace(path, std::move(bytes));
        return true;
    }
    return setNewFile(path, nullptr, 0, std::make_shared<const std::vector<uint8_t>>(std::move(bytes)));
}
bool remove_buffer(const std::string& path) {
    int32_t e = lookupHost(path);
    if (e < 0 || gFst[(uint32_t)e].dir) return false;
    std::lock_guard<std::mutex> g(gDvdMu);
    Entry& x = gFst[(uint32_t)e];
    if (!x.mem) return false;
    x.mem.reset();
    x.length = x.host.empty() ? x.discLength : x.hostLength;
    x.gone = (uint32_t)e >= gDiscCount && x.host.empty();
    return true;
}
int link_folder(const std::string& from, const std::string& to) {
    const int32_t folder = lookupHost(from);
    if (folder < 0 || !gFst[(uint32_t)folder].dir) return 0;
    int count = 0;
    for (uint32_t i = (uint32_t)folder + 1; i < gFst[(uint32_t)folder].next; i = gFst[i].dir ? gFst[i].next : i + 1) {
        if (gFst[i].dir) continue;
        const std::string path = to + gFst[i].path.substr(gFst[i].path.rfind('/'));
        if (exists(path) || !setNewFile(path, &gFst[i].host, gFst[i].hostLength, gFst[i].mem)) continue;
        Entry& x = gFst[(uint32_t)lookupHost(path)];
        x.link = i;
        x.length = gFst[i].length;
        ++count;
    }
    return count;
}
}  // namespace fe10::vfs

namespace {

/* FE10_VFS_SELFTEST=1: exercise fe10::vfs against the loaded disc and print one result line.
   FE10_VFS_SELFTEST=<path>:<path>...: also print where each of these disc paths resolves. */
void vfsSelfTest(const char* paths) {
    namespace vfs = fe10::vfs;
    int failed = 0;
    const auto check = [&](bool ok, const char* what) {
        if (ok) return;
        fprintf(stderr, "fe10: VFS self-test FAILED: %s\n", what);
        ++failed;
    };
    uint32_t file = 1;
    while (file < gDiscCount && (gFst[file].dir || !gFst[file].discLength)) ++file;
    if (file < gDiscCount) {
        const std::string path = "/" + gFst[file].path;
        std::vector<uint8_t> before, now, original;
        check(vfs::read(path, before) && before.size() == gFst[file].length, "read a disc file");
        check(vfs::add_buffer(path, {1, 2, 3}), "buffer over a disc file");
        check(lookupHost(path) == (int32_t)file, "the entry number stays");
        check(vfs::read(path, now) && now == std::vector<uint8_t>({1, 2, 3}), "read the buffer");
        check(vfs::read_original(path, original) && original.size() == gFst[file].discLength, "read the original");
        check(vfs::remove_buffer(path) && !vfs::remove_buffer(path), "remove the buffer once");
        check(vfs::read(path, now) && now == before, "data restored");
    }
    const std::string fresh = "zz_vfs_selftest/New File.bin";
    check(!vfs::exists(fresh) && lookup("/zz_vfs_selftest/New File.bin") < 0, "new file absent at first");
    check(vfs::add_buffer(fresh, {9, 8, 7, 6}), "add a new file");
    const int32_t entry = lookup("/ZZ_VFS_SELFTEST/new file.BIN");
    check(entry >= (int32_t)gDiscCount, "game lookup finds the new file, any case");
    check(lookup("zz_vfs_selftest//New File.bin") == entry, "relative lookup");
    std::vector<uint8_t> data;
    check(vfs::read(fresh, data) && data == std::vector<uint8_t>({9, 8, 7, 6}), "read the new file");
    check(!vfs::read_original(fresh, data), "a new file has no original");
    check(vfs::remove_buffer(fresh) && !vfs::exists(fresh) && lookup("/zz_vfs_selftest/New File.bin") < 0,
          "removed new file is gone");
    check(vfs::add_buffer(fresh, {5}) && lookup("/zz_vfs_selftest/New File.bin") == entry, "re-added in its old entry");
    vfs::remove_buffer(fresh);
    uint32_t folder = 1;
    while (folder < gDiscCount && !gFst[folder].dir) ++folder;
    for (uint32_t i = folder; i + 1 < gDiscCount; ++i) { /* a folder that starts with a file */
        if (!gFst[i].dir || gFst[i].next == i + 1 || gFst[i + 1].dir || !gFst[i + 1].discLength) continue;
        const std::string from = gFst[i + 1].path, to = "zz_vfs_selftest/linked" + from.substr(from.rfind('/'));
        check(vfs::link_folder(gFst[i].path, "zz_vfs_selftest/linked") > 0, "link a folder");
        std::vector<uint8_t> one, two;
        check(vfs::read(from, one) && vfs::read(to, two) && one == two, "a linked file has the data of the other");
        break;
    }
    check(!vfs::add_buffer("", {1}), "empty path refused");
    if (folder < gDiscCount) check(!vfs::add_buffer(gFst[folder].path, {1}), "directory refused");
    fprintf(stderr, failed ? "fe10: VFS self-test: %d checks FAILED\n" : "fe10: VFS self-test passed\n", failed);
    for (std::string rest = strcmp(paths, "1") ? paths : ""; !rest.empty();) {
        const size_t colon = rest.find(':');
        const std::string path = rest.substr(0, colon);
        rest = colon == std::string::npos ? "" : rest.substr(colon + 1);
        vfs::Source source;
        if (!vfs::resolve(path, source)) fprintf(stderr, "fe10: VFS %s: missing\n", path.c_str());
        else
            fprintf(stderr, "fe10: VFS %s: entry %d, %u bytes, %s %s\n", path.c_str(), lookup(("/" + path).c_str()),
                    source.length, source.memory ? "buffer" : source.fromMod ? "mod" : "disc", source.host.c_str());
    }
}

void loadFst() {
    if (gInit) return;
    gInit = true;
    const bool image = fe10_disc_active();
    std::string sys = gRoot + "/../sys/";
    std::vector<uint8_t> d;
    if (image) {
        d = fe10_disc_fst();
    } else {
        FILE* f = fopen((sys + "fst.bin").c_str(), "rb");
        if (!f) {
            fprintf(stderr, "fe10: DVD: cannot open %sfst.bin\n", sys.c_str());
            exit(2);
        }
        uint8_t buf[65536];
        size_t n;
        while ((n = fread(buf, 1, sizeof buf, f)) > 0) d.insert(d.end(), buf, buf + n);
        fclose(f);
    }
    uint32_t count = be32(&d[8]);
    const char* strs = (const char*)&d[count * 12];
    gFst.reserve(count + kNewFiles);   /* room for new files: no reallocation under readers */
    gFst.resize(count);
    gDiscCount = count;
    std::vector<uint32_t> stack;   /* open directories */
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t* e = &d[i * 12];
        Entry& x = gFst[i];
        x.dir = e[0] != 0;
        if (i) x.name = strs + (be32(e) & 0xFFFFFF);
        while (!stack.empty() && gFst[stack.back()].next <= i) stack.pop_back();
        std::string base = stack.empty() || stack.back() == 0 ? "" : gFst[stack.back()].path + "/";
        x.path = i ? base + hostName(x.name) : "";
        if (x.dir) {
            x.parent = be32(e + 4);
            x.next = be32(e + 8);
            stack.push_back(i);
        } else {
            x.offset = be32(e + 4);
            x.length = x.discLength = be32(e + 8);
            gIndex.emplace(fe10::vfs::key(x.path), i);
        }
    }
    applyOverlay();
#ifdef FE10_PRELAUNCH
    fe10::campaign::host::mount();
#endif
    fe10_battle_models_apply();
    /* disc ID at 0x80000000 (OSBootInfo.diskID) */
    if (image) {
        memcpy(FE10_WII(0x80000000), fe10_disc_boot().data(), std::min<size_t>(0x20, fe10_disc_boot().size()));
    } else if (FILE* f = fopen((sys + "boot.bin").c_str(), "rb")) {
        if (fread(FE10_WII(0x80000000), 1, 0x20, f) != 0x20) fprintf(stderr, "fe10: DVD: short boot.bin\n");
        fclose(f);
    }
    fprintf(stderr, "fe10: DVD: %u FST entries from %s\n", count, image ? fe10_disc_path().c_str() : (sys + "fst.bin").c_str());
    if (const char* paths = getenv("FE10_VFS_SELFTEST")) vfsSelfTest(paths);
    /* script mods start here: their buffers are in place before the game reads a file */
    fe10_scripts_init();
#ifdef FE10_PRELAUNCH
    fe10::editor::host::mount(gRoot.c_str());
#endif
}

/* a path the FST walk did not find below directory `dir`: a new file? `rest` is the part of
   the path from the missing name on, in the game's Shift-JIS form unless hostForm */
int32_t lookupNew(uint32_t dir, const char* rest, bool hostForm) {
    std::string full = gFst[dir].path;
    if (!full.empty()) full += '/';
    full += hostForm ? std::string(rest) : hostName(rest);
    std::lock_guard<std::mutex> g(gDvdMu);
    auto it = gVirtual.find(fe10::vfs::key(full));
    return it == gVirtual.end() || gFst[it->second].gone ? -1 : (int32_t)it->second;
}

int32_t lookupPath(const char* path, bool hostForm) {
    loadFst();
    const char* tl = strchr(path, '~');
    if (tl && strchr(tl, '/')) {   /* virtual battle-model folder "<dir>~/" or "<dir>~<zu>/" (battlemodels.cpp) */
        std::string p = path[0] == '/' ? path + 1 : path;
        fe10_battle_models_touch(p);
        return lookupNew(0, p.c_str(), true);
    }
    if (const char* b = strrchr(path, '/'); b && !strncmp(b, "/bat_", 5)) {   /* battle stances of a unit (fe10_bm_motion): next to the folder's own files */
        std::string p = path[0] == '/' ? path + 1 : path;
        for (unsigned char c : p)
            if (c >= 0x80) { p = fe10_dvd_host_name(p); break; }
        fe10_battle_models_touch(p);
        std::lock_guard<std::mutex> g(gDvdMu);
        auto it = gVirtual.find(p);
        return it == gVirtual.end() ? -1 : (int32_t)it->second;
    }
    uint32_t dir = *path == '/' ? 0 : gCurDir;
    const char* p = path;
    while (*p) {
        while (*p == '/') p++;
        if (!*p) break;
        const char* e = p;
        while (*e && *e != '/') e++;
        size_t len = (size_t)(e - p);
        if (len == 1 && p[0] == '.') {
        } else if (len == 2 && p[0] == '.' && p[1] == '.') {
            dir = gFst[dir].parent;
        } else {
            uint32_t found = 0;
            for (uint32_t i = dir + 1; i < gFst[dir].next;) {
                if (gFst[i].name.size() == len && !strncasecmp(gFst[i].name.c_str(), p, len)) {
                    found = i;
                    break;
                }
                i = gFst[i].dir ? gFst[i].next : i + 1;
            }
            if (!found) return lookupNew(dir, p, hostForm);
            if (!*e) return (int32_t)found;
            if (!gFst[found].dir) return -1;
            dir = found;
        }
        p = e;
    }
    return (int32_t)dir;
}

/* DVDCommandBlock (0x30) + DVDFileInfo (0x3C) fields, Wii offsets, native values */
void setU32(void* o, unsigned off, uint32_t v) { memcpy((uint8_t*)o + off, &v, 4); }
uint32_t getU32(const void* o, unsigned off) { uint32_t v; memcpy(&v, (const uint8_t*)o + off, 4); return v; }
enum { CB_STATE = 0x0C, CB_TRANSFERRED = 0x20, FI_START = 0x30, FI_LENGTH = 0x34 };

std::unordered_map<uintptr_t, uint32_t> gOpen;   /* DVDFileInfo* -> entry */

int32_t readEntry(uint32_t ent, void* dst, int32_t len, int32_t off) {
    dst = fe10_wptr(dst);   /* game code passes buffer addresses as u32 */
    const Entry& x = gFst[ent];
    if (off < 0 || len < 0) return -1;
    std::shared_ptr<const std::vector<uint8_t>> mem;
    uint32_t length;
    {
        std::lock_guard<std::mutex> g(gDvdMu);
        mem = x.mem;
        length = x.length;
    }
    /* The Wii reads whole 32-byte units: a read past the end of the file (sizes rounded up
       to 0x20) transfers the full length from the disc. The host zero-fills that tail. */
    int32_t want = len;
    if ((uint32_t)off >= length) len = 0;
    else if ((uint32_t)off + (uint32_t)len > length) len = (int32_t)(length - (uint32_t)off);
    if (want > len) memset((uint8_t*)dst + len, 0, (size_t)(want - len));
    if (!len) return want;
    if (mem) {
        memcpy(dst, mem->data() + off, (size_t)len);
        return want;
    }
    int64_t got = readFile(ent, x.host, dst, (size_t)len, (uint32_t)off);
    if (got < 0) {
        fprintf(stderr, "fe10: DVD: cannot open %s\n", (x.host.empty() ? gRoot + "/" + x.path : x.host).c_str());
        return -1;
    }
    if (got != len) fprintf(stderr, "fe10: DVD: short read %s +%#x %#x -> %p\n", x.path.c_str(), off, len, dst);
    if (got == len) got = want;
    if (getenv("FE10_TRACE_DVD"))
        fprintf(stderr, "fe10: DVD read %s +%#x %#x -> %p\n", x.path.c_str(), off, len, dst);
    return (int32_t)got;
}

struct Pending {
    void* fi;
    int32_t result;
    void (*cb)(int32_t, void*);
};
void complete(void* p) {
    Pending* q = (Pending*)p;
    setU32(q->fi, CB_STATE, 0);
    if (q->cb) q->cb(q->result, q->fi);
    delete q;
}
} /* namespace */

extern "C" {

/* The mod builder puts finished mods into <mods>/.new/<mod>, never in place of a folder this run may be
   using: the list of replaced files and their lengths is read once, so a file replaced under the running
   game was cut off or missing. They move in here, once, after the setup pages and before anything reads
   the mods. */
static void fe10_mods_install() {
    static bool done = false;
    if (done) return;
    done = true;
    namespace fs = std::filesystem;
    const fs::path root = fe10_mods_dir(), from = root / ".new";
    std::error_code ec;
    std::vector<fs::path> built;
    for (fs::directory_iterator it(from, ec), end; !ec && it != end; it.increment(ec)) {
        std::error_code e2;
        const fs::path& p = it->path();
        /* .old: left by a build that was broken off */
        if (p.filename().string()[0] != '.' && p.extension() != ".old" && fs::is_regular_file(p / "mod.ini", e2)) built.push_back(p);
    }
    for (const fs::path& n : built) {
        const std::string name = n.filename().string();
        const fs::path to = root / name, old = root / (".old-" + name);
        fs::remove_all(old, ec);
        const bool had = fs::exists(fs::symlink_status(to, ec));
        bool ok = !had || !fe10::replaceFile(to, old);   /* a link (a mod of the package) moves as a link */
        if (ok && fe10::replaceFile(n, to)) {
            ok = false;
            if (had) fe10::replaceFile(old, to);
        }
        if (ok) fs::remove_all(old, ec);
        fprintf(stderr, "fe10: mod %s %s\n", name.c_str(), ok ? "installed" : "could not be installed: the old one stays");
    }
    fs::remove(from, ec);   /* only when empty */
}
void fe10_dvd_set_root(const char* files) {
    gRoot = files;
    fe10_mods_install();
}
const char* fe10_dvd_root(void) { return gRoot.c_str(); }   /* the disc files/ folder, or the disc image (modtools.cpp, modbuild.cpp) */

void DVDInit(void) { loadFst(); }
void DVDSetAutoFatalMessaging(int on) { (void)on; }
int DVDSetAutoInvalidation(int on) { (void)on; return 1; }
int32_t DVDGetDriveStatus(void) { return 0; /* DVD_STATE_END: idle */ }
int32_t DVDConvertPathToEntrynum(const char* path) {
    int32_t r = lookup(path);
    if (getenv("FE10_TRACE_DVD")) fprintf(stderr, "fe10: DVD path %s -> %d\n", path, r);
    return r;
}
int DVDChangeDir(const char* path) {
    int32_t e = lookup(path);
    if (e < 0 || !gFst[(uint32_t)e].dir) return 0;
    gCurDir = (uint32_t)e;
    return 1;
}
int DVDGetCurrentDir(char* path, uint32_t max) {
    snprintf(path, max, "/%s", gFst[gCurDir].path.c_str());
    return 1;
}
int DVDFastOpen(int32_t ent, void* fi) {
    fi = fe10_wptr(fi);
    loadFst();
    if (ent < 0 || (uint32_t)ent >= gFst.size() || gFst[(uint32_t)ent].dir) return 0;
    fe10_battle_models_touch(gFst[(uint32_t)ent].path);   /* lazy in-memory replacements */
    /* as the SDK: only the file fields and the command state; cb.userData (0x2C) is the
       caller's (the game stores its entry pointer there before opening) */
    setU32(fi, CB_STATE, 0);
    setU32(fi, 0x38, 0);   /* callback */
    std::lock_guard<std::mutex> g(gDvdMu);
    setU32(fi, FI_START, gFst[(uint32_t)ent].offset);
    setU32(fi, FI_LENGTH, gFst[(uint32_t)ent].length);
    gOpen[(uintptr_t)fi] = (uint32_t)ent;
    return 1;
}
int DVDOpen(const char* path, void* fi) {
    fi = fe10_wptr(fi);
    int32_t e = DVDConvertPathToEntrynum(path);
    if (e < 0) {
        fprintf(stderr, "fe10: DVD: file not found: %s\n", path);
        return 0;
    }
    return DVDFastOpen(e, fi);
}
int DVDClose(void* fi) {
    fi = fe10_wptr(fi);
    std::lock_guard<std::mutex> g(gDvdMu);
    gOpen.erase((uintptr_t)fi);
    return 1;
}
int32_t DVDReadPrio(void* fi, void* dst, int32_t len, int32_t off, int32_t prio) {
    fi = fe10_wptr(fi);
    (void)prio;
    uint32_t ent;
    {
        std::lock_guard<std::mutex> g(gDvdMu);
        auto it = gOpen.find((uintptr_t)fi);
        if (it == gOpen.end()) return -1;
        ent = it->second;
    }
    int32_t r = readEntry(ent, dst, len, off);
    setU32(fi, CB_TRANSFERRED, r > 0 ? (uint32_t)r : 0);
    setU32(fi, CB_STATE, 0);
    return r;
}
int DVDReadAsyncPrio(void* fi, void* dst, int32_t len, int32_t off, void (*cb)(int32_t, void*), int32_t prio) {
    fi = fe10_wptr(fi);
    (void)prio;
    uint32_t ent;
    {
        std::lock_guard<std::mutex> g(gDvdMu);
        auto it = gOpen.find((uintptr_t)fi);
        if (it == gOpen.end()) return 0;
        ent = it->second;
    }
    setU32(fi, CB_STATE, 1);   /* busy until the completion interrupt */
    int32_t r = readEntry(ent, dst, len, off);
    setU32(fi, CB_TRANSFERRED, r > 0 ? (uint32_t)r : 0);
    fe10_irq_post(complete, new Pending{fi, r, cb});
    return 1;
}
int32_t DVDGetTransferredSize(void* fi) { fi = fe10_wptr(fi); return (int32_t)getU32(fi, CB_TRANSFERRED); }
int32_t DVDGetCommandBlockStatus(const void* cb) { cb = fe10_wptr(cb); return (int32_t)getU32(cb, CB_STATE); }
int32_t DVDGetFileInfoStatus(const void* fi) { return (int32_t)getU32(fi, CB_STATE); }
int32_t DVDCancel(void* cb) { setU32(cb, CB_STATE, 10 /* canceled */); return 0; }
int DVDCancelAll(void) { return 1; }
int DVDCheckDiskAsync(void* cb, void (*fn)(int32_t, void*)) {
    if (fn) fe10_irq_post(complete, new Pending{cb, 1, fn});
    return 1;
}
void* DVDGetCurrentDiskID(void) { return FE10_WII(0x80000000); }

} /* extern "C" */
