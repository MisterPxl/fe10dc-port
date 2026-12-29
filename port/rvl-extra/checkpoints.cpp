/* Checkpoints (docs/port/CHECKPOINTS.md): save the running map at any moment of the own phase and
   load it again later, also after the game was closed. The windows are in checkpointmenu.cpp.

   settings.ini   checkpoints.enabled = off | on    (default off: no map menu entry)

   Save (free map cursor of the player phase): the game's own battle save (rS saveGameStateToStream, stage
   8), written into host memory (restart.cpp). The save file, and the battle saves in it, are never
   touched.

   Load: the running map is left and the main process goes to the label after a load in the File
   Menu; rK gameControllerModeSwitch resumes the image on the map like a battle save. Any chapter, any play-
   through: everything comes from the image, options and difficulty too. A battle save does not hold
   the random numbers (lbl_804CB5D0); they are kept beside it and put back on the first free cursor
   after the load, unless Rewind is on with rewind.rng = new.

   Files: <user folder>/checkpoints/<date-time> <chapter> Turn N.checkpoint
     0x000  "FE10CP" + 2 NUL
     0x008  u32 version (1)    0x00C  u32 header size (0x100)    0x010  u32 size of the image
     0x014  u32 chapter        0x018  u32 turn                   0x01C  u32 0
     0x020  u64 time saved (seconds since 1970, UTC)
     0x028  u16 x 3 random numbers
     0x030  "RFEE01"           0x040  chapter name (64 bytes, UTF-8, NUL-terminated)
     0x080  newest action of the turn (64 bytes, same): "Edward defeated Bandit", "start", or empty =
            not known
     0x100  the save slot (docs/formats/save.md section 4, kind 8) without the 0xFF bytes at its end
     then   u32 CRC-32 of everything before
     then, if there is a picture of the map: "PICT", u32 size, the PNG (up to 256 x 144), u32 CRC-32
            of the PNG. Files without it, or with a damaged one, load just the same.
   Numbers are big-endian. The slot refers to units, items and chapters by name and number, never by
   address: a file works on every system and keeps working after an update, like a save.

   FE10_TRACE_CHECKPOINTS=1 logs. */
#include "fe10/checkpoints.h"
#include "fe10/mods.h"
#include "fe10/replacefile.h"
#include "fe10/restart.h"
#include "fe10/rewind.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <system_error>
#include "fe10/names.h"

extern "C" { extern int lbl_804CA7B4, lbl_804CA7B8, lbl_804CA6FC, lbl_804CA700, lbl_804CA340, lbl_804CA344; }
/* state of the game's sort, see rewind.cpp; in the header at 0x36 as value + 5 (0 = an older file) */
static int* const kSortState[6] = {&lbl_804CA7B4, &lbl_804CA7B8, &lbl_804CA6FC, &lbl_804CA700, &lbl_804CA340, &lbl_804CA344};
extern "C" {
extern uintptr_t fe10_win;
extern uint8_t lbl_803CAB38[];   /* GameData: +0x10 chapter, +0x12 turn */
extern uint8_t lbl_80429400[];   /* save header in memory, +0x44 options (bits 0-1: 0 = story) */
extern uint16_t lbl_804CB5D0[3]; /* game RNG state */
extern char lbl_8037930C[];      /* flag "hide Battle Save" (tutorial maps) */
int gameFlagNameIsSet(const char* name);   /* a named flag exists */
void* chapterDataFind(int chapter);  /* chapter record (big-endian file data): +4 name message */
char* messageTextResolve(const char* id);   /* message text */
}

namespace fs = std::filesystem;

namespace {
constexpr size_t kSlot = 0x18000, kHead = 0x100, kMaxFile = 4u << 20;   /* with the picture */
constexpr char kMagic[8] = {'F', 'E', '1', '0', 'C', 'P', 0, 0};

std::vector<Checkpoint> gList;
bool gScanned;
void (*gOnSaved)(const std::string&);
enum { IDLE, REQUESTED, ENTERED } gState;   /* ENTERED: the dispatch has read it, wait for the free cursor */
uint16_t gRng[3];
uint8_t gSort[6];
std::string gAction;   /* of the loaded checkpoint */

bool trace() {
    static const bool t = getenv("FE10_TRACE_CHECKPOINTS") != nullptr;
    return t;
}
uint32_t rd32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
void wr32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v; }
uint32_t crc32(const uint8_t* p, size_t n) {
    static uint32_t t[256];   /* a list can be long: every file is checked when it opens */
    if (!t[1])
        for (uint32_t i = 0; i < 256; i++) {
            uint32_t v = i;
            for (int k = 0; k < 8; k++) v = (v >> 1) ^ (0xEDB88320u & (0u - (v & 1)));
            t[i] = v;
        }
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = (c >> 8) ^ t[(c ^ *p++) & 0xFF];
    return ~c;
}
int64_t nowSec() {
    return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}
std::string local(int64_t when, const char* fmt) {
    time_t t = (time_t)when;
    struct tm lt = {};
#ifdef _WIN32
    localtime_s(&lt, &t);
#else
    localtime_r(&t, &lt);
#endif
    char b[64] = "";
    strftime(b, sizeof b, fmt, &lt);
    return b;
}
std::string chapterNumber(int c) {   /* chapter ids: docs/formats/fe10data.md */
    char b[32];
    if (c == 1) return "Prologue";
    if (c >= 2 && c <= 10) return snprintf(b, sizeof b, "1-%d", c - 1), b;
    if (c == 11) return "1-Endgame";
    if (c == 12) return "2-Prologue";
    if (c >= 13 && c <= 15) return snprintf(b, sizeof b, "2-%d", c - 12), b;
    if (c == 16) return "2-Endgame";
    if (c == 17) return "3-Prologue";
    if (c >= 18 && c <= 30) return snprintf(b, sizeof b, "3-%d", c - 17), b;
    if (c == 31) return "3-Endgame";
    if (c >= 32 && c <= 34) return "4-Prologue";
    if (c >= 35 && c <= 49) return snprintf(b, sizeof b, "4-%d", (c - 35) / 3 + 1), b;
    if (c >= 50 && c <= 54) return snprintf(b, sizeof b, "4-E-%d", c - 49), b;
    return snprintf(b, sizeof b, "Chapter %d", c), b;
}
/* up to n bytes of UTF-8, never half a character */
std::string cut(std::string s, size_t n) {
    if (s.size() <= n) return s;
    while (n && ((unsigned char)s[n] & 0xC0) == 0x80) n--;
    s.resize(n);
    return s;
}
std::string chapterTitle(int ch) {
    const uint8_t* rec = (const uint8_t*)chapterDataFind(ch);
    const uint32_t id = rec ? rd32(rec + 4) : 0;
    const unsigned char* t = id ? (const unsigned char*)messageTextResolve((const char*)(fe10_win + id)) : nullptr;
    std::string r;
    for (; t && *t >= 0x20 && r.size() < 60; t++) {   /* Windows-1252 */
        if (*t < 0x7F) r += (char)*t;
        else if (*t >= 0xA0) r += (char)(0xC0 | *t >> 6), r += (char)(0x80 | (*t & 0x3F));
        else r += *t == 0x92 ? '\'' : '?';
    }
    return r;
}
std::string field(const uint8_t* p) {   /* 64 bytes, from any file: no control characters */
    std::string s;
    for (int i = 0; i < 63 && p[i]; i++) s += p[i] >= 0x20 && p[i] != 0x7F ? (char)p[i] : ' ';
    return s;
}
size_t bodySize(const std::vector<uint8_t>& d) { return kHead + rd32(&d[0x10]) + 4; }   /* before the picture */

/* "" = a whole checkpoint file; c gets its header */
std::string parse(const std::vector<uint8_t>& d, Checkpoint* c) {
    if (d.size() < kHead || memcmp(d.data(), kMagic, sizeof kMagic)) return "This is not a checkpoint of this game.";
    if (rd32(&d[8]) != 1 || rd32(&d[0xC]) != kHead) return "This checkpoint is from a newer version of the game.";
    if (rd32(&d[0x10]) > kSlot || d.size() < bodySize(d) || crc32(d.data(), bodySize(d) - 4) != rd32(&d[bodySize(d) - 4]))
        return "This checkpoint is damaged.";
    if (memcmp(&d[0x30], "RFEE01", 6)) return "This checkpoint is of another version of the game.";
    if (!fe10_restart_image_ok(std::vector<uint8_t>(d.begin() + kHead, d.begin() + (long)bodySize(d) - 4)) || d[kHead + 0x36] != rd32(&d[0x14]))
        return "This checkpoint is damaged.";
    if (c) {
        c->chapter = (int)rd32(&d[0x14]);
        c->turn = (int)rd32(&d[0x18]);
        c->time = (int64_t)((uint64_t)rd32(&d[0x20]) << 32 | rd32(&d[0x24]));
        c->number = chapterNumber(c->chapter);
        c->title = field(&d[0x40]);
        c->action = field(&d[0x80]);
    }
    return "";
}
/* a free name for it in dir */
fs::path newPath(const fs::path& dir, const Checkpoint& c) {
    const std::string base = local(c.time, "%Y%m%d-%H%M%S") + " " + c.number + " Turn " + std::to_string(c.turn);
    std::error_code ec;
    fs::path p = dir / (base + ".checkpoint");
    for (int i = 2; fs::exists(p, ec); i++) p = dir / (base + " (" + std::to_string(i) + ").checkpoint");
    return p;
}
void sortList() {
    std::stable_sort(gList.begin(), gList.end(), [](const Checkpoint& a, const Checkpoint& b) {
        return a.time != b.time ? a.time > b.time : a.path > b.path;
    });
}
int indexOf(const std::string& path) {
    for (size_t i = 0; i < gList.size(); i++)
        if (gList[i].path == path) return (int)i;
    return -1;
}
int store(const std::vector<uint8_t>& d, const Checkpoint& head) {
    fe10_checkpoints();
    std::error_code ec;
    fs::path dir = fs::path(fe10_checkpoint_dir());
    fs::create_directories(dir, ec);
    Checkpoint c = head;
    c.path = newPath(dir, c).string();
    if (!fe10_file_write(c.path, d)) return -1;
    gList.push_back(c);
    sortList();
    return indexOf(c.path);
}
/* the part before the picture */
bool readBody(const std::string& path, std::vector<uint8_t>& out) {
    FILE* f = fe10::openFile(path, "rb");
    if (!f) return false;
    out.resize(kHead + kSlot + 4);
    out.resize(fread(out.data(), 1, out.size(), f));
    fclose(f);
    if (out.size() >= kHead && rd32(&out[0x10]) <= kSlot && out.size() > bodySize(out)) out.resize(bodySize(out));
    return true;
}
}  // namespace

bool fe10_file_read(const std::string& path, std::vector<uint8_t>& out, size_t limit) {
    std::error_code ec;
    const uintmax_t n = fs::file_size(fs::path(path), ec);
    if (ec || n > limit) return false;
    FILE* f = fe10::openFile(path, "rb");
    if (!f) return false;
    out.resize((size_t)n);
    const bool ok = fread(out.data(), 1, out.size(), f) == out.size();
    fclose(f);
    return ok;
}
bool fe10_file_write(const std::string& path, const std::vector<uint8_t>& d) {
    const fs::path p(path), t(path + ".tmp");
    FILE* f = fe10::openFile(t.string(), "wb");
    if (!f) return false;
    bool ok = fwrite(d.data(), 1, d.size(), f) == d.size();
    ok = fflush(f) == 0 && ok;
    ok = fclose(f) == 0 && ok;
    if (!ok || fe10::replaceFile(t, p)) {
        fe10::removeFile(t);
        return false;
    }
    return true;
}

std::string fe10_checkpoint_dir() { return (fs::path(fe10_user_dir()) / "checkpoints").string(); }

const std::vector<Checkpoint>& fe10_checkpoints(bool rescan) {
    if (gScanned && !rescan) return gList;
    gScanned = true;
    gList.clear();
    std::error_code ec;
    for (fs::directory_iterator it(fs::path(fe10_checkpoint_dir()), ec), end; !ec && it != end; it.increment(ec)) {
        if (it->path().extension() != ".checkpoint") continue;
        std::vector<uint8_t> d;
        Checkpoint c;
        c.path = it->path().string();
        const std::string err = readBody(c.path, d) ? parse(d, &c) : "not readable";
        if (err.empty()) gList.push_back(c);
        else fprintf(stderr, "fe10-checkpoint: %s left out: %s\n", c.path.c_str(), err.c_str());
    }
    sortList();
    return gList;
}
std::string fe10_checkpoint_label(const Checkpoint& c) {
    const std::string r = c.number + ", Turn " + std::to_string(c.turn);
    return r + (c.action.empty() ? "" : c.action == "start" ? ", start" : ": " + c.action);
}
std::string fe10_checkpoint_when(const Checkpoint& c) { return local(c.time, "%m/%d/%y %H:%M"); }
void fe10_checkpoint_on_saved(void (*fn)(const std::string&)) { gOnSaved = fn; }

int fe10_checkpoint_save(int replace) {
    std::vector<uint8_t> image;
    if (!fe10_checkpoint_ready() || !fe10_restart_image(image)) return -1;
    fe10_checkpoints();
    Checkpoint c;
    c.chapter = lbl_803CAB38[0x10];
    int16_t turn;
    memcpy(&turn, lbl_803CAB38 + 0x12, 2);
    c.turn = turn;
    c.time = nowSec();
    c.number = chapterNumber(c.chapter);
    c.title = cut(chapterTitle(c.chapter), 63);
    c.action = cut(fe10_last_action(), 63);
    std::vector<uint8_t> d(kHead);
    memcpy(&d[0], kMagic, sizeof kMagic);
    wr32(&d[8], 1);
    wr32(&d[0xC], kHead);
    wr32(&d[0x10], (uint32_t)image.size());
    wr32(&d[0x14], (uint32_t)c.chapter);
    wr32(&d[0x18], (uint32_t)c.turn);
    wr32(&d[0x20], (uint32_t)((uint64_t)c.time >> 32));
    wr32(&d[0x24], (uint32_t)c.time);
    for (int i = 0; i < 3; i++) d[0x28 + 2 * i] = (uint8_t)(lbl_804CB5D0[i] >> 8), d[0x29 + 2 * i] = (uint8_t)lbl_804CB5D0[i];
    memcpy(&d[0x30], "RFEE01", 6);
    for (int i = 0; i < 6; i++) d[0x36 + i] = (uint8_t)(*kSortState[i] + 5);
    memcpy(&d[0x40], c.title.data(), c.title.size());
    memcpy(&d[0x80], c.action.data(), c.action.size());
    d.insert(d.end(), image.begin(), image.end());
    const uint32_t crc = crc32(d.data(), d.size());
    d.resize(d.size() + 4);
    wr32(&d[d.size() - 4], crc);
    /* the new file first: a failed write never costs the old checkpoint */
    const std::string old = replace >= 0 && replace < (int)gList.size() ? gList[replace].path : "";
    const int i = store(d, c);
    if (i < 0) return -1;
    const std::string path = gList[i].path;
    if (!old.empty()) fe10_checkpoint_delete(indexOf(old));
    fprintf(stderr, "fe10-checkpoint: saved %s (%s), rng %04x %04x %04x\n", path.c_str(), c.action.c_str(), lbl_804CB5D0[0], lbl_804CB5D0[1],
            lbl_804CB5D0[2]);
    if (gOnSaved) gOnSaved(path);
    return indexOf(path);
}

bool fe10_checkpoint_load(int i) {
    if (!fe10_checkpoint_can_load() || i < 0 || i >= (int)fe10_checkpoints().size()) return false;
    std::vector<uint8_t> d;
    Checkpoint c;
    std::string err = readBody(gList[i].path, d) ? parse(d, &c) : "not readable";
    if (err.empty() && !chapterDataFind(c.chapter)) err = "unknown chapter";
    if (!err.empty()) {
        fprintf(stderr, "fe10-checkpoint: %s not loaded: %s\n", gList[i].path.c_str(), err.c_str());
        return false;
    }
    for (int k = 0; k < 3; k++) gRng[k] = (uint16_t)(d[0x28 + 2 * k] << 8 | d[0x29 + 2 * k]);
    for (int k = 0; k < 6; k++) gSort[k] = d[0x36 + k];
    gAction = c.action;
    fprintf(stderr, "fe10-checkpoint: loading %s\n", gList[i].path.c_str());
    gState = REQUESTED;
    std::vector<uint8_t> image(d.begin() + kHead, d.begin() + (long)bodySize(d) - 4);
    if (fe10_restart_ready()) fe10_restart_checkpoint_from_cursor(std::move(image));
    else fe10_leave(std::move(image));
    return true;
}
bool fe10_checkpoint_delete(int i) {
    if (i < 0 || i >= (int)fe10_checkpoints().size()) return false;
    if (fe10::removeFile(gList[i].path)) return false;
    fprintf(stderr, "fe10-checkpoint: deleted %s\n", gList[i].path.c_str());
    gList.erase(gList.begin() + i);
    return true;
}
bool fe10_checkpoint_picture(const std::string& path, std::vector<uint8_t>& png) {
    std::vector<uint8_t> d;
    if (!fe10_file_read(path, d, kMaxFile) || d.size() < kHead || rd32(&d[0x10]) > kSlot) return false;
    const size_t at = bodySize(d);
    if (d.size() < at + 12 || memcmp(&d[at], "PICT", 4)) return false;
    const size_t n = rd32(&d[at + 4]);
    if (n != d.size() - at - 12 || crc32(&d[at + 8], n) != rd32(&d[at + 8 + n])) return false;
    png.assign(d.begin() + (long)at + 8, d.begin() + (long)(at + 8 + n));
    return true;
}
bool fe10_checkpoint_set_picture(const std::string& path, const std::vector<uint8_t>& png) {
    std::vector<uint8_t> d;
    if (png.empty() || !readBody(path, d) || !parse(d, nullptr).empty()) return false;   /* deleted since */
    const size_t at = d.size();
    d.resize(at + 12 + png.size());
    memcpy(&d[at], "PICT", 4);
    wr32(&d[at + 4], (uint32_t)png.size());
    memcpy(&d[at + 8], png.data(), png.size());
    wr32(&d[at + 8 + png.size()], crc32(png.data(), png.size()));
    return fe10_file_write(path, d);
}
std::string fe10_checkpoint_import(const std::string& path, bool* known) {
    *known = false;
    std::vector<uint8_t> d, o;
    Checkpoint c;
    if (!fe10_file_read(path, d, kMaxFile)) return "The file could not be read.";
    const std::string err = parse(d, &c);
    if (!err.empty()) return err;
    const size_t n = bodySize(d);
    for (const Checkpoint& e : fe10_checkpoints(true))
        if (e.time == c.time && readBody(e.path, o) && o.size() == n && !memcmp(o.data(), d.data(), n)) {
            *known = true;
            return "";
        }
    if (store(d, c) < 0) return "The checkpoint could not be written.";
    fprintf(stderr, "fe10-checkpoint: imported %s\n", path.c_str());
    return "";
}

extern "C" {
int fe10_ironman_active(void);   /* ironman.cpp */
int fe10_checkpoints_enabled(void) { return fe10_setting_bool("checkpoints.enabled", 0) && !fe10_ironman_active(); }
int fe10_checkpoint_ready(void) {
    return gState == IDLE && fe10_restart_ready() && (lbl_80429400[0x44] & 3) == 0 && !gameFlagNameIsSet(lbl_8037930C);
}
int fe10_checkpoint_can_load(void) { return gState == IDLE && (fe10_restart_ready() || fe10_leave_possible()); }
int fe10_checkpoint_loading(void) { return gState != IDLE; }
void fe10_checkpoint_loaded(void) { gState = ENTERED; }
void fe10_checkpoint_failed(void) { gState = IDLE; }
void fe10_checkpoint_frame(void) {
    static int waited;
    if (gState == IDLE || fe10_leave_active()) waited = 0;
    else if (++waited > 3600) gState = IDLE;   /* never the free cursor: do not block the next one */
    if (gState != ENTERED || !fe10_map_free_cursor()) return;
    gState = IDLE;
    fe10_last_action_set(gAction.c_str());
    /* the option belongs to Rewind: while that is off, a hidden setting must not reroll */
    if (!fe10_rewind_enabled() || fe10_rewind_same_rng()) memcpy(lbl_804CB5D0, gRng, sizeof gRng);
    for (int i = 0; i < 6; i++) *kSortState[i] = gSort[i] >= 1 && gSort[i] <= 9 ? gSort[i] - 5 : -4;
    fprintf(stderr, "fe10-checkpoint: on the map again, rng %04x %04x %04x\n", lbl_804CB5D0[0], lbl_804CB5D0[1], lbl_804CB5D0[2]);
}
}  // extern "C"
