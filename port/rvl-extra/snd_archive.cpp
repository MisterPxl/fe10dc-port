/* Host sound engine: RSAR 1.4 archive and WaveInfo reader (docs/formats/sound.md 3).
   The .brsar is memory-mapped (from a disc image: read whole); every table is parsed once at open. */
#include "snd_engine.h"

#include "fe10/vfs.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace snd {
namespace {
inline uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
inline uint16_t be16(const uint8_t* p) { return (uint16_t)(p[0] << 8 | p[1]); }
inline int16_t bes16(const uint8_t* p) { return (int16_t)be16(p); }
}  // namespace

Source gSource;

bool MappedFile::map(const std::string& path, bool stream) {
    uint32_t entry = 0, len = 0;
    if (gSource.find && gSource.find(path, &entry, &len) && len) {
        /* zeros until they are read: a stream that is ever faster than the disc is silent there */
        std::shared_ptr<uint8_t> d((uint8_t*)calloc(1, len), free);
        if (!d) return false;
        static constexpr size_t kPart = 256 << 10;   /* several seconds of music, with all tables before them */
        const size_t first = stream ? std::min<size_t>(len, kPart) : len;
        if (gSource.read(entry, d.get(), first, 0) != (int64_t)first) return false;
        if (first < len)
            std::thread([d, entry, len, first] {
                for (size_t at = first; at < len && d.use_count() > 1; at += kPart) {   /* 1: the sound is gone */
                    const size_t k = std::min<size_t>(len - at, kPart);
                    if (gSource.read(entry, d.get() + at, k, at) != (int64_t)k) return;
                }
            }).detach();
        own = std::move(d);
        p = own.get();
        n = len;
        return true;
    }
#ifdef _WIN32
    /* mod files have UTF-8 paths; the disc root comes from the command line (ANSI) */
    HANDLE hFile = INVALID_HANDLE_VALUE;
    int wlen = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path.c_str(), -1, nullptr, 0);
    if (wlen > 0) {
        std::wstring wide((size_t)wlen, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, &wide[0], wlen);
        hFile = CreateFileW(wide.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    }
    if (hFile == INVALID_HANDLE_VALUE)
        hFile = CreateFileA(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(hFile, &sz) || sz.QuadPart <= 0) {
        CloseHandle(hFile);
        return false;
    }
    HANDLE hMap = CreateFileMappingA(hFile, nullptr, PAGE_READONLY, 0, 0, nullptr);
    CloseHandle(hFile);
    if (!hMap) return false;
    void* m = MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
    CloseHandle(hMap);
    if (!m) return false;
    p = (const uint8_t*)m;
    n = (size_t)sz.QuadPart;
    return true;
#else
    int fd = ::open(path.c_str(), O_RDONLY);
    if (fd < 0) return false;
    struct stat st;
    if (fstat(fd, &st) != 0 || st.st_size <= 0) {
        ::close(fd);
        return false;
    }
    void* m = mmap(nullptr, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    ::close(fd);
    if (m == MAP_FAILED) return false;
    p = (const uint8_t*)m;
    n = (size_t)st.st_size;
    return true;
#endif
}

bool MappedFile::mapDisc(const std::string& discPath, bool stream) {
    fe10::vfs::Source source;
    if (!fe10::vfs::resolve(discPath, source)) return false;
    if (!source.memory) return map(source.host, stream);
    if (source.memory->empty()) return false;
    held = std::move(source.memory);
    p = held->data();
    n = held->size();
    return true;
}

void MappedFile::unmap() {
    if (held) {
        held.reset();
        p = nullptr;
        n = 0;
        return;
    }
    if (own) p = nullptr, own.reset();
#ifdef _WIN32
    if (p) UnmapViewOfFile(p);
#else
    if (p) munmap((void*)p, n);
#endif
    p = nullptr;
    n = 0;
}

bool Archive::open(const std::string& discPath) {
    MappedFile mf;
    if (!mf.mapDisc(discPath)) {
        fprintf(stderr, "fe10-snd: cannot open %s\n", discPath.c_str());
        return false;
    }
    raw = mf.p;
    size = mf.n;
    bytes = mf.own;
    held = std::move(mf.held);
    path = discPath;
    size_t sl = discPath.find_last_of("/\\");
    dir = sl == std::string::npos ? std::string() : discPath.substr(0, sl + 1);
    if (size < 0x28 || memcmp(raw, "RSAR", 4) != 0) {
        fprintf(stderr, "fe10-snd: %s is not an RSAR\n", discPath.c_str());
        return false;
    }
    for (int i = 0; i < 10; i++) hdr[i] = be32(raw + 4 * i);
    const uint32_t symbOff = hdr[4], infoOff = hdr[6];

    /* strings */
    const uint8_t* sym = raw + symbOff + 8;
    const uint8_t* stab = sym + be32(sym);
    uint32_t nstr = be32(stab);
    std::vector<const char*> strs(nstr);
    for (uint32_t i = 0; i < nstr; i++) strs[i] = (const char*)(sym + be32(stab + 4 + 4 * i));
    auto str = [&](uint32_t id) -> std::string { return id < nstr ? std::string(strs[id]) : std::string(); };

    /* INFO */
    const uint8_t* b = raw + infoOff + 8;
    auto ref = [&](const uint8_t* p) { return be32(p + 4); };   /* DataRef value */
    auto table = [&](uint32_t off, std::vector<uint32_t>& out) {
        out.clear();
        if (!off) return;
        const uint8_t* t = b + off;
        uint32_t n = be32(t);
        for (uint32_t i = 0; i < n; i++) out.push_back(ref(t + 4 + 8 * i));
    };
    uint32_t soundT = ref(b + 0), bankT = ref(b + 8), playerT = ref(b + 16), fileT = ref(b + 24), groupT = ref(b + 32);
    std::vector<uint32_t> items, sub;

    table(soundT, items);
    sounds.resize(items.size());
    for (size_t i = 0; i < items.size(); i++) {
        const uint8_t* o = b + items[i];
        SoundInfo& s = sounds[i];
        s.name = str(be32(o));
        s.fileId = be32(o + 4);
        s.playerId = be32(o + 8);
        if (uint32_t p3 = ref(o + 0xC)) {
            const uint8_t* q = b + p3;
            s.has3d = true;
            s.s3dFlags = be32(q);
            s.decayCurve = q[4];
            s.decayRatio = q[5];
            s.doppler = q[6];
        }
        s.volume = o[0x14];
        s.playerPriority = o[0x15];
        s.type = o[0x16];
        s.panMode = o[0x28];
        s.panCurve = o[0x29];
        const uint8_t* q = b + ref(o + 0x18);
        if (s.type == kSeq) {
            s.seqOffset = be32(q);
            s.bankId = be32(q + 4);
            s.allocTrack = be32(q + 8);
            s.channelPriority = q[0xC];
            s.releasePriorityFix = q[0xD] != 0;
        } else if (s.type == kStrm) {
            s.strmStart = be32(q);
        } else if (s.type == kWave) {
            s.waveIndex = (int32_t)be32(q);
            s.allocTrack = be32(q + 4);
            s.channelPriority = q[8];
            s.releasePriorityFix = q[9] != 0;
        }
        soundIndex.push_back({s.name, (uint32_t)i});
    }

    table(bankT, items);
    for (uint32_t off : items) bankFile.push_back(be32(b + off + 4));

    table(playerT, items);
    for (uint32_t off : items) {
        Player p;
        p.name = str(be32(b + off));
        p.maxSounds = b[off + 4] ? b[off + 4] : 1;
        players.push_back(p);
    }

    table(fileT, items);
    files.resize(items.size());
    for (size_t i = 0; i < items.size(); i++) {
        const uint8_t* o = b + items[i];
        File& f = files[i];
        f.size = be32(o);
        f.waveSize = be32(o + 4);
        if (uint32_t p = ref(o + 0xC)) f.extPath = (const char*)(b + p);
        table(ref(o + 0x14), sub);
        if (!sub.empty()) {
            f.group = (int32_t)be32(b + sub[0]);
            f.index = be32(b + sub[0] + 4);
        }
    }

    table(groupT, items);
    groups.resize(items.size());
    for (size_t i = 0; i < items.size(); i++) {
        const uint8_t* o = b + items[i];
        Group& g = groups[i];
        groupNames.push_back(str(be32(o)));
        groupIndex.push_back({groupNames.back(), (uint32_t)i});
        g.offset = be32(o + 0x10);
        g.size = be32(o + 0x14);
        g.waveOffset = be32(o + 0x18);
        g.waveSize = be32(o + 0x1C);
        table(ref(o + 0x20), sub);
        for (uint32_t io : sub) {
            const uint8_t* it = b + io;
            g.items.push_back({be32(it), be32(it + 4), be32(it + 8), be32(it + 12), be32(it + 16)});
        }
    }
    std::sort(soundIndex.begin(), soundIndex.end());
    std::sort(groupIndex.begin(), groupIndex.end());
    fprintf(stderr, "fe10-snd: %s: %zu sounds, %zu banks, %zu players, %zu files, %zu groups\n",
            discPath.c_str(), sounds.size(), bankFile.size(), players.size(), files.size(), groups.size());
    return true;
}

static uint32_t lookup(const std::vector<std::pair<std::string, uint32_t>>& idx, const char* label) {
    if (!label) return 0xFFFFFFFFu;
    auto it = std::lower_bound(idx.begin(), idx.end(), std::make_pair(std::string(label), 0u));
    if (it != idx.end() && it->first == label) return it->second;
    return 0xFFFFFFFFu;
}
uint32_t Archive::soundId(const char* label) const { return lookup(soundIndex, label); }
uint32_t Archive::groupId(const char* label) const { return lookup(groupIndex, label); }

bool Archive::file(uint32_t fileId, const uint8_t** data, const uint8_t** wave) const {
    if (fileId >= files.size()) return false;
    const File& f = files[fileId];
    if (!f.extPath.empty() || f.group < 0 || (size_t)f.group >= groups.size()) return false;
    const Group& g = groups[f.group];
    if (f.index >= g.items.size()) return false;
    const Group::Item& it = g.items[f.index];
    if ((size_t)g.offset + it.offset + it.size > size) return false;
    *data = raw + g.offset + it.offset;
    *wave = it.waveSize ? raw + g.waveOffset + it.waveOffset : nullptr;
    return true;
}

static uint32_t addrToSample(uint32_t a, int fmt) {
    if (fmt == 2) return (a / 16) * 14 + (a % 16) - 2;
    return a;
}

static void readAdpcm(const uint8_t* a, WaveData::Ch& c) {
    for (int i = 0; i < 16; i++) c.coef[i] = bes16(a + 2 * i);
    c.ps = be16(a + 0x22);
    c.yn1 = bes16(a + 0x24);
    c.yn2 = bes16(a + 0x26);
    c.loopPs = be16(a + 0x28);
    c.loopYn1 = bes16(a + 0x2A);
    c.loopYn2 = bes16(a + 0x2C);
}

bool readWaveInfo(const uint8_t* o, const uint8_t* pool, WaveData* w) {
    if (!o || !pool) return false;
    w->format = o[0];
    w->loop = o[1] != 0;
    w->channels = o[2];
    w->rate = (o[3] << 16) + be16(o + 4);
    uint32_t ls = be32(o + 8), le = be32(o + 12), chTab = be32(o + 16), dataOff = be32(o + 20);
    w->loopStart = addrToSample(ls, w->format);
    w->end = addrToSample(le, w->format) + 1;
    if (w->channels < 1) return false;
    if (w->channels > 2) w->channels = 2;
    for (int i = 0; i < w->channels; i++) {
        const uint8_t* co = o + be32(o + chTab + 4 * i);
        WaveData::Ch& c = w->ch[i];
        c.data = pool + dataOff + be32(co);
        uint32_t ad = be32(co + 4);
        if (w->format == 2 && ad) readAdpcm(o + ad, c);
    }
    return true;
}

}  // namespace snd

/* shared with snd_engine.cpp (streams) */
namespace snd {
void readAdpcmInfo(const uint8_t* a, WaveData::Ch& c) { readAdpcm(a, c); }
}
