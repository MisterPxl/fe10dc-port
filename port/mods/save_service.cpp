// fe10.save: data of a mod that follows the game's save slots (fe10/svc.h, docs/port/MOD_SAVES.md).
//
// The game keeps 6 save slots and 6 suspend ("battle save") slots of 0x18000 bytes in
// FE10_US.dat (docs/formats/save.md). This file never touches that file. It watches the
// game's NAND traffic (fe10/nand_observer.h) and keeps one host file per mod and slot:
//   <user dir>/mod-saves/<folder>/save<1-6>.bin, suspend<1-6>.bin
// stamped with the slot's playthrough ID and CRC, so a sidecar is only used with the very
// slot bytes it was written with (a save replaced by another tool, or by a Dolphin import,
// simply has no mod data).
//
// What the game does, as seen on the NAND (checked with FE10_TRACE_NAND, 2026-12-15, Rev 0):
//   - a save, a new game or a suspend: one safe open, the 0x4000 system block at 0, the whole
//     0x18000 slot block at its position, close. The data follows when the close commits.
//   - erasing a slot: its block rewritten with 0xFF bytes.
//   - copying slot a to b: one safe open, a read of block a into a buffer, a write of that same
//     buffer to block b (saveJobCopySlotA).
//   - the file menu reads every block whole, into a fresh buffer (saveJobReadSlotHeaderA, saveJobReadSuspendHeader).
//     Only a real load reads into the game's save buffer lbl_804CBFD0 (saveJobLoadSlotA,
//     saveJobLoadSuspend), which the game-aware code tells this file through a probe.
//
// Built without exceptions. The observer runs on the game's save thread; everything here is
// behind one mutex.
#include "script_mod.hpp"
#include "service_util.hpp"

#include "fe10/mods.h"
#include "fe10/nand_observer.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <map>
#include <mutex>
#include <string>
#include <system_error>
#include <vector>

namespace {
namespace fs = std::filesystem;
using fe10::mods::host_path;
using fe10::script::util::file_name;

constexpr long kSlotBase = 0x4000, kSuspendBase = 0x94000, kBlock = 0x18000;
constexpr int kSlots = 6;
constexpr size_t maxNames = 64;
constexpr size_t maxBytes = size_t(1) << 20;                         // names and data of one mod
constexpr size_t maxFileBytes = 24 + maxNames * (1 + 64 + 4) + maxBytes; // a valid sidecar
constexpr size_t maxLoadedBytes = size_t(64) << 20;                  // all mods, at one load
constexpr size_t maxEvents = 16;
constexpr char kMagic[8] = {'F', 'E', '1', '0', 'M', 'S', 'V', '1'};

struct Block {
    int kind = FE10_SAVE_NONE;
    int index = 0; // 1 to 6
    bool operator==(const Block& o) const { return kind == o.kind && index == o.index; }
};

// The bytes of a slot block that identify it: playthrough ID (+0x10) and CRC (+0x18), raw.
struct Stamp {
    uint8_t bytes[12] = {};
    bool operator==(const Stamp& o) const { return memcmp(bytes, o.bytes, sizeof bytes) == 0; }
    bool same_playthrough(const Stamp& o) const { return memcmp(bytes, o.bytes, 8) == 0; }
};

struct Entry {
    std::map<std::string, std::vector<uint8_t>> values;
    size_t bytes = 0; // sum of name and value sizes
};

struct Pending {
    enum Kind { Write, Erase, Copy } kind;
    Block to, from;
    Stamp stamp, fromStamp;
};

struct FdState {
    bool hasRead = false; // last full slot block read on this fd (a copy reads, then writes)
    Block readBlock;
    const void* readData = nullptr;
    Stamp readStamp;
    std::vector<Pending> pending; // applied when the close commits
};

std::mutex gMutex;
std::map<std::string, Entry> gData; // mod folder -> data, also of mods that are not running
bool gHasCurrent = false;
Block gCurrent;
Stamp gCurrentStamp;
std::map<int, FdState> gFds;
std::deque<std::pair<uint64_t, Fe10SaveEvent>> gEvents;
uint64_t gSequence = 0;
std::map<std::string, uint64_t> gSeen; // mod folder -> last event sequence it read
int (*gProbe)(const void*) = nullptr;

bool trace() {
    static const bool on = getenv("FE10_TRACE_NAND") != nullptr;
    return on;
}

const char* kind_name(int kind) { return kind == FE10_SAVE_SUSPEND ? "suspend" : "save"; }

fs::path root() { return host_path(fe10_user_dir()) / "mod-saves"; }

std::string file_of(const Block& b) { return std::string(kind_name(b.kind)) + std::to_string(b.index) + ".bin"; }

bool save_file(const char* hostPath) {
    const char* slash = strrchr(hostPath, '/');
#ifdef _WIN32
    const char* back = strrchr(hostPath, '\\');
    if (back && (!slash || back > slash)) slash = back;
#endif
    return strcmp(slash ? slash + 1 : hostPath, "FE10_US.dat") == 0;
}

Block block_at(long offset) {
    for (int kind : {FE10_SAVE_SLOT, FE10_SAVE_SUSPEND}) {
        const long base = kind == FE10_SAVE_SLOT ? kSlotBase : kSuspendBase;
        if (offset >= base && offset < base + kSlots * kBlock && (offset - base) % kBlock == 0)
            return {kind, static_cast<int>((offset - base) / kBlock) + 1};
    }
    return {};
}

bool slot_data(const void* data) { return memcmp(data, "FE10ADAT", 8) == 0; }

Stamp stamp_of(const void* data) {
    Stamp s;
    memcpy(s.bytes, static_cast<const uint8_t*>(data) + 0x10, sizeof s.bytes);
    return s;
}

// Folders below mod-saves/ that a mod could own (names a mod's folder ID can have here).
std::vector<std::string> folders() {
    std::vector<std::string> out;
    std::error_code ec;
    for (fs::directory_iterator it(root(), ec), end; !ec && it != end; it.increment(ec)) {
        if (!it->is_directory(ec)) continue;
        const std::string name = it->path().filename().string();
        if (file_name(name.c_str())) out.push_back(name);
    }
    return out;
}

void put32(std::vector<uint8_t>& out, uint32_t v) {
    for (int k = 0; k < 4; ++k) out.push_back(static_cast<uint8_t>(v >> (8 * k)));
}

std::vector<uint8_t> encode(const Entry& entry, const Stamp& stamp) {
    std::vector<uint8_t> out(kMagic, kMagic + 8);
    out.insert(out.end(), stamp.bytes, stamp.bytes + sizeof stamp.bytes);
    put32(out, static_cast<uint32_t>(entry.values.size()));
    for (const auto& [name, value] : entry.values) {
        out.push_back(static_cast<uint8_t>(name.size()));
        out.insert(out.end(), name.begin(), name.end());
        put32(out, static_cast<uint32_t>(value.size()));
        out.insert(out.end(), value.begin(), value.end());
    }
    return out;
}

// A sidecar written for exactly this slot (same stamp), within the limits, or false.
bool decode(const std::vector<uint8_t>& in, const Stamp& stamp, Entry& out) {
    size_t at = 0;
    auto take = [&](size_t n) { return in.size() - at >= n; };
    auto get32 = [&](uint32_t& v) {
        if (!take(4)) return false;
        v = in[at] | in[at + 1] << 8 | in[at + 2] << 16 | static_cast<uint32_t>(in[at + 3]) << 24;
        at += 4;
        return true;
    };
    if (!take(20) || memcmp(in.data(), kMagic, 8) != 0 || memcmp(in.data() + 8, stamp.bytes, 12) != 0) return false;
    at = 20;
    uint32_t count = 0;
    if (!get32(count) || count > maxNames) return false;
    Entry entry;
    for (uint32_t i = 0; i < count; ++i) {
        if (!take(1)) return false;
        const size_t length = in[at++];
        if (!take(length)) return false;
        std::string name(reinterpret_cast<const char*>(in.data() + at), length);
        at += length;
        uint32_t size = 0;
        if (strlen(name.c_str()) != length || !file_name(name.c_str()) || !get32(size) || !take(size)) return false;
        entry.bytes += length + size;
        if (entry.bytes > maxBytes || entry.values.count(name)) return false;
        entry.values[name].assign(in.begin() + at, in.begin() + at + size);
        at += size;
    }
    if (at != in.size()) return false;
    out = std::move(entry);
    return true;
}

void push_event(int type, const Block& b, bool newPlaythrough) {
    Fe10SaveEvent ev{type, {b.kind, b.index}, newPlaythrough ? 1 : 0};
    gEvents.emplace_back(++gSequence, ev);
    while (gEvents.size() > maxEvents) gEvents.pop_front();
}

// The game loaded slot `b`: the data of every mod becomes that slot's sidecars.
void load(const Block& b, const Stamp& stamp) {
    gData.clear();
    size_t total = 0;
    for (const auto& folder : folders()) {
        std::vector<uint8_t> bytes;
        if (!fe10::script::util::read_file(root() / host_path(folder) / file_of(b), maxFileBytes, bytes)) continue;
        Entry entry;
        if (!decode(bytes, stamp, entry)) {
            fprintf(stderr, "fe10: mod save data of '%s' does not belong to %s %d, ignored\n", folder.c_str(),
                    kind_name(b.kind), b.index);
            continue;
        }
        if ((total += entry.bytes) > maxLoadedBytes) break;
        if (!entry.values.empty()) gData[folder] = std::move(entry);
    }
    gHasCurrent = true;
    gCurrent = b;
    gCurrentStamp = stamp;
    push_event(FE10_SAVE_EVENT_LOAD, b, false);
    if (trace()) fprintf(stderr, "fe10: mod saves: loaded %s %d (%zu mods with data)\n", kind_name(b.kind), b.index, gData.size());
}

// The game wrote slot `b` (committed): every mod's data goes to its sidecar of that slot.
void commit_write(const Block& b, const Stamp& stamp) {
    const bool newPlaythrough = gHasCurrent && !gCurrentStamp.same_playthrough(stamp);
    if (newPlaythrough) gData.clear();
    for (const auto& [folder, entry] : gData) {
        if (entry.values.empty()) continue;
        const auto bytes = encode(entry, stamp);
        if (!fe10::script::util::write_file(root() / host_path(folder), file_of(b), bytes.data(), bytes.size()))
            fprintf(stderr, "fe10: mod save data of '%s' for %s %d not written\n", folder.c_str(), kind_name(b.kind), b.index);
    }
    std::error_code ec;
    for (const auto& folder : folders()) {
        const auto it = gData.find(folder);
        if (it == gData.end() || it->second.values.empty()) fs::remove(root() / host_path(folder) / file_of(b), ec);
    }
    gHasCurrent = true;
    gCurrent = b;
    gCurrentStamp = stamp;
    push_event(FE10_SAVE_EVENT_SAVE, b, newPlaythrough);
    if (trace())
        fprintf(stderr, "fe10: mod saves: wrote %s %d (%zu mods with data%s)\n", kind_name(b.kind), b.index, gData.size(),
                newPlaythrough ? ", new playthrough" : "");
}

void commit_erase(const Block& b) {
    std::error_code ec;
    for (const auto& folder : folders()) fs::remove(root() / host_path(folder) / file_of(b), ec);
    if (trace()) fprintf(stderr, "fe10: mod saves: erased %s %d\n", kind_name(b.kind), b.index);
}

void commit_copy(const Pending& p) {
    std::error_code ec;
    for (const auto& folder : folders()) {
        const fs::path dir = root() / host_path(folder);
        std::vector<uint8_t> bytes;
        Entry entry;
        if (fe10::script::util::read_file(dir / file_of(p.from), maxFileBytes, bytes) && decode(bytes, p.fromStamp, entry) &&
            !entry.values.empty()) {
            const auto out = encode(entry, p.stamp);
            fe10::script::util::write_file(dir, file_of(p.to), out.data(), out.size());
        } else {
            fs::remove(dir / file_of(p.to), ec);
        }
    }
    if (trace())
        fprintf(stderr, "fe10: mod saves: copied %s %d to %s %d\n", kind_name(p.from.kind), p.from.index, kind_name(p.to.kind),
                p.to.index);
}

/* ---------------------------------------------------------------- NAND observer */
void on_read(int fd, const char* hostPath, long offset, const void* data, size_t size) {
    if (!hostPath || !data || size != static_cast<size_t>(kBlock) || !save_file(hostPath)) return;
    const Block b = block_at(offset);
    if (!b.kind || !slot_data(data)) return;
    std::lock_guard<std::mutex> lock(gMutex);
    FdState& state = gFds[fd];
    state.hasRead = true;
    state.readBlock = b;
    state.readData = data;
    state.readStamp = stamp_of(data);
    if (gProbe && gProbe(data)) load(b, state.readStamp);
}

void on_write(int fd, const char* hostPath, long offset, const void* data, size_t size) {
    if (!hostPath || !data || size != static_cast<size_t>(kBlock) || !save_file(hostPath)) return;
    const Block b = block_at(offset);
    if (!b.kind) return;
    std::lock_guard<std::mutex> lock(gMutex);
    FdState& state = gFds[fd];
    Pending p{Pending::Erase, b, {}, {}, {}};
    if (slot_data(data)) {
        p.stamp = stamp_of(data);
        if (state.hasRead && state.readData == data && !(state.readBlock == b)) {
            p.kind = Pending::Copy;
            p.from = state.readBlock;
            p.fromStamp = state.readStamp;
        } else {
            p.kind = Pending::Write;
        }
    }
    state.pending.push_back(p);
}

void on_close(int fd, int committed) {
    std::lock_guard<std::mutex> lock(gMutex);
    const auto it = gFds.find(fd);
    if (it == gFds.end()) return;
    const std::vector<Pending> pending = std::move(it->second.pending);
    gFds.erase(it);
    if (!committed) return;
    for (const Pending& p : pending) {
        if (p.kind == Pending::Write) commit_write(p.to, p.stamp);
        else if (p.kind == Pending::Erase) commit_erase(p.to);
        else commit_copy(p);
    }
}

const Fe10NandObserver gObserver = {on_read, on_write, on_close};

/* ---------------------------------------------------------------- service */
const char* folder_of(Fe10Mod* mod) {
    return mod && file_name(mod->manifest.id.c_str()) ? mod->manifest.id.c_str() : nullptr;
}

Fe10Result save_current(Fe10Mod* mod, Fe10SaveSlot* out) {
    if (!mod || !out) return FE10_INVALID_ARGUMENT;
    std::lock_guard<std::mutex> lock(gMutex);
    if (!gHasCurrent) return FE10_NOT_FOUND;
    *out = {gCurrent.kind, gCurrent.index};
    return FE10_OK;
}

Fe10Result save_get(Fe10Mod* mod, const char* name, Fe10ByteSink sink, void* user) {
    if (!mod || !sink || !file_name(name)) return FE10_INVALID_ARGUMENT;
    const char* folder = folder_of(mod);
    if (!folder) return FE10_UNAVAILABLE;
    std::vector<uint8_t> copy;
    {
        std::lock_guard<std::mutex> lock(gMutex);
        const auto entry = gData.find(folder);
        if (entry == gData.end()) return FE10_NOT_FOUND;
        const auto value = entry->second.values.find(name);
        if (value == entry->second.values.end()) return FE10_NOT_FOUND;
        copy = value->second;
    }
    sink(user, copy.data(), copy.size());
    return FE10_OK;
}

Fe10Result save_set(Fe10Mod* mod, const char* name, const uint8_t* data, size_t size) {
    if (!mod || !file_name(name) || (size && !data) || size > maxBytes) return FE10_INVALID_ARGUMENT;
    const char* folder = folder_of(mod);
    if (!folder || mod->failed) return FE10_UNAVAILABLE;
    std::lock_guard<std::mutex> lock(gMutex);
    Entry& entry = gData[folder];
    const auto old = entry.values.find(name);
    const size_t before = old == entry.values.end() ? 0 : strlen(name) + old->second.size();
    if (old == entry.values.end() && entry.values.size() >= maxNames) return FE10_ERROR;
    if (entry.bytes - before + strlen(name) + size > maxBytes) return FE10_ERROR;
    entry.bytes = entry.bytes - before + strlen(name) + size;
    entry.values[name].assign(data, data + size);
    return FE10_OK;
}

Fe10Result save_remove(Fe10Mod* mod, const char* name) {
    if (!mod || !file_name(name)) return FE10_INVALID_ARGUMENT;
    const char* folder = folder_of(mod);
    if (!folder || mod->failed) return FE10_UNAVAILABLE;
    std::lock_guard<std::mutex> lock(gMutex);
    const auto entry = gData.find(folder);
    if (entry == gData.end()) return FE10_NOT_FOUND;
    const auto value = entry->second.values.find(name);
    if (value == entry->second.values.end()) return FE10_NOT_FOUND;
    entry->second.bytes -= value->first.size() + value->second.size();
    entry->second.values.erase(value);
    return FE10_OK;
}

Fe10Result save_clear(Fe10Mod* mod) {
    if (!mod) return FE10_INVALID_ARGUMENT;
    const char* folder = folder_of(mod);
    if (!folder || mod->failed) return FE10_UNAVAILABLE;
    std::lock_guard<std::mutex> lock(gMutex);
    gData.erase(folder);
    return FE10_OK;
}

Fe10Result save_next_event(Fe10Mod* mod, Fe10SaveEvent* out) {
    if (!mod || !out) return FE10_INVALID_ARGUMENT;
    const char* folder = folder_of(mod);
    if (!folder) return FE10_UNAVAILABLE;
    std::lock_guard<std::mutex> lock(gMutex);
    uint64_t& seen = gSeen[folder];
    for (const auto& [sequence, ev] : gEvents) {
        if (sequence <= seen) continue;
        seen = sequence;
        *out = ev;
        return FE10_OK;
    }
    return FE10_NOT_FOUND;
}

const Fe10SaveService gSave = {FE10_SERVICE_HEADER(Fe10SaveService, 1, 0), save_current, save_get, save_set,
                               save_remove, save_clear, save_next_event};
} // namespace

namespace fe10::script {
void register_save_service() { fe10_service_register(FE10_SAVE_SERVICE, &gSave.header); }
} // namespace fe10::script

extern "C" {
const Fe10NandObserver* fe10_save_nand_observer(void) { return &gObserver; }
void fe10_save_set_load_probe(int (*probe)(const void* data)) {
    std::lock_guard<std::mutex> lock(gMutex);
    gProbe = probe;
}
}
