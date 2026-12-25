#include "formats.hpp"

#include <algorithm>
#include <cstring>

namespace fe10::editor::rd {
namespace {
constexpr uint64_t kMaxLz10 = 64u << 20;
constexpr size_t kHeader = 0x20;

} // namespace

bool lz10_read(const Bytes& in, Bytes& out) {
    if (in.size() < 4 || in[0] != 0x10) return false;
    uint64_t size = in[1] | in[2] << 8 | in[3] << 16;
    size_t pos = 4;
    if (size == 0) {
        if (in.size() < 8) return false;
        size = uint32_t(in[4]) | uint32_t(in[5]) << 8 | uint32_t(in[6]) << 16 | uint32_t(in[7]) << 24;
        pos = 8;
    }
    if (size > kMaxLz10) return false;
    Bytes r;
    r.reserve(size);
    while (r.size() < size) {
        if (pos >= in.size()) return false;
        const uint8_t flags = in[pos++];
        for (int bit = 0; bit < 8 && r.size() < size; ++bit) {
            if (flags & (0x80 >> bit)) {
                if (pos + 2 > in.size()) return false;
                const size_t len = (in[pos] >> 4) + 3, disp = ((in[pos] & 0xF) << 8 | in[pos+1]) + 1;
                pos += 2;
                if (disp > r.size()) return false;
                const size_t n = std::min<uint64_t>(len, size - r.size());
                size_t from = r.size() - disp;
                for (size_t i = 0; i < n; ++i) r.push_back(r[from + i]);
            } else {
                if (pos >= in.size()) return false;
                r.push_back(in[pos++]);
            }
        }
    }
    out = std::move(r);
    return true;
}

Bytes lz10_write(const Bytes& in) {
    const size_t n = in.size();
    Bytes out;
    if (n >= (size_t(1) << 24) || n == 0) {
        out = {0x10, 0, 0, 0, uint8_t(n), uint8_t(n >> 8), uint8_t(n >> 16), uint8_t(n >> 24)};
    } else {
        out = {0x10, uint8_t(n), uint8_t(n >> 8), uint8_t(n >> 16)};
    }
    constexpr uint32_t none = 0xFFFFFFFFu;
    std::vector<uint32_t> head(1 << 16, none), prev(n, none);
    auto hash = [&](size_t i) {
        return (uint32_t(in[i]) << 16 | uint32_t(in[i+1]) << 8 | in[i+2]) * 0x9E3779B1u >> 16;
    };
    auto insert = [&](size_t i) {
        if (i + 3 > n) return;
        const uint32_t h = hash(i);
        prev[i] = head[h];
        head[h] = uint32_t(i);
    };
    // Longest match at i (length 0 when under 3), distance 2..4096.
    auto find = [&](size_t i, size_t& dist) {
        size_t best = 2;
        dist = 0;
        if (i + 3 > n) return size_t(0);
        const size_t maxlen = std::min<size_t>(18, n - i);
        uint32_t c = head[hash(i)];
        for (int chain = 64; c != none && chain > 0; c = prev[c], --chain) {
            const size_t d = i - c;
            if (d > 4096) break;
            if (d < 2 || best >= maxlen || in[c + best] != in[i + best]) continue;
            size_t len = 0;
            while (len < maxlen && in[c + len] == in[i + len]) ++len;
            if (len > best) {
                best = len;
                dist = d;
                if (len == maxlen) break;
            }
        }
        return dist ? best : size_t(0);
    };
    for (size_t i = 0; i < n;) {
        const size_t flag = out.size();
        out.push_back(0);
        for (int bit = 0; bit < 8 && i < n; ++bit) {
            size_t dist, len = find(i, dist);
            insert(i);
            if (len >= 3) {
                size_t d2, len2 = i + 1 < n ? find(i + 1, d2) : 0;   // lazy: a longer match next
                if (len2 > len + 1) len = 0;
            }
            if (len >= 3) {
                out[flag] |= 0x80 >> bit;
                out.push_back(uint8_t((len - 3) << 4 | (dist - 1) >> 8));
                out.push_back(uint8_t(dist - 1));
                for (size_t j = 1; j < len; ++j) insert(i + j);
                i += len;
            } else {
                out.push_back(in[i++]);
            }
        }
    }
    return out;
}

bool pack_read(const Bytes& in, Pack& out) {
    if (in.size() < 8 || std::memcmp(in.data(), "pack", 4) != 0) return false;
    const uint64_t count = uint64_t(in[4]) << 8 | in[5];
    if (8 + 16 * count > in.size()) return false;
    Pack r;
    r.reserve(count);
    for (uint64_t i = 0; i < count; ++i) {
        const uint64_t e = 8 + 16 * i, name = be(in, e + 4), data = be(in, e + 8), size = be(in, e + 12);
        if (name >= in.size() || data + size > in.size()) return false;
        const auto end = std::find(in.begin() + name, in.end(), uint8_t(0));
        if (end == in.end()) return false;
        r.push_back({std::string(in.begin() + name, end), Bytes(in.begin() + data, in.begin() + data + size)});
    }
    out = std::move(r);
    return true;
}

Bytes pack_write(const Pack& entries) {
    constexpr uint64_t unit = 32, limit = 0xFFFFFFFFu;
    if (entries.size() > 0xFFFF) return {};
    uint64_t pos = 8 + 16 * entries.size();
    std::vector<uint64_t> names, datas;
    for (auto& e : entries) {
        names.push_back(pos);
        pos += e.name.size() + 1;
    }
    pos = (pos + unit - 1) / unit * unit;
    for (auto& e : entries) {
        datas.push_back(pos);
        pos = (pos + e.data.size() + unit - 1) / unit * unit;
        if (pos > limit) return {};
    }
    Bytes out(pos, 0);
    std::memcpy(out.data(), "pack", 4);
    out[4] = uint8_t(entries.size() >> 8);
    out[5] = uint8_t(entries.size());
    for (size_t i = 0; i < entries.size(); ++i) {
        const size_t e = 8 + 16 * i;
        set_be(out, e + 4, uint32_t(names[i]));
        set_be(out, e + 8, uint32_t(datas[i]));
        set_be(out, e + 12, uint32_t(entries[i].data.size()));
        std::copy(entries[i].name.begin(), entries[i].name.end(), out.begin() + names[i]);
        std::copy(entries[i].data.begin(), entries[i].data.end(), out.begin() + datas[i]);
    }
    return out;
}

bool Image::read(const Bytes& in) {
    if (in.size() < kHeader) return false;
    const uint64_t size = be(in, 0), data = be(in, 4), pcount = be(in, 8), a = be(in, 12), b = be(in, 16);
    if (size != in.size()) return false;
    const uint64_t tables = kHeader + data + 4 * pcount + 8 * (a + b);
    if (tables > size) return false;
    Image r;
    r.data.assign(in.begin() + kHeader, in.begin() + kHeader + data);
    uint64_t p = kHeader + data;
    for (uint64_t i = 0; i < pcount; ++i, p += 4) {
        const uint32_t field = be(in, p);
        if (uint64_t(field) + 4 > data || be(r.data, field) > data) return false;
        r.pointers.push_back(field);
    }
    const uint64_t pool = tables;
    for (uint64_t i = 0; i < a + b; ++i, p += 8) {
        const uint32_t offset = be(in, p), name = be(in, p + 4);
        if (offset > data || pool + name >= size) return false;
        const auto start = in.begin() + (pool + name);
        const auto end = std::find(start, in.end(), uint8_t(0));
        if (end == in.end()) return false;
        r.labels.push_back({offset, std::string(start, end)});
    }
    r.exports = uint32_t(b);
    *this = std::move(r);
    return true;
}

Bytes Image::write() const {
    const uint64_t size = data.size() + 3 & ~uint64_t(3);
    auto sorted = pointers;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    uint64_t pool = 0;
    for (auto& l : labels) pool += l.name.size() + 1;
    const uint64_t total = kHeader + size + 4 * sorted.size() + 8 * labels.size() + pool;
    if (total > 0xFFFFFFFFu || exports > labels.size()) return {};
    Bytes out(kHeader);
    set_be(out, 0, uint32_t(total));
    set_be(out, 4, uint32_t(size));
    set_be(out, 8, uint32_t(sorted.size()));
    set_be(out, 12, uint32_t(labels.size() - exports));
    set_be(out, 16, exports);
    out.insert(out.end(), data.begin(), data.end());
    out.resize(kHeader + size);
    for (auto field : sorted) word(out, field);
    Bytes names;
    for (auto& l : labels) {
        word(out, l.offset);
        word(out, uint32_t(names.size()));
        push(names, l.name);
    }
    out.insert(out.end(), names.begin(), names.end());
    return out;
}

void Image::insert(uint32_t at, const Bytes& bytes) {
    const uint64_t n = bytes.size();
    if (at % 4 || n % 4 || at > data.size() || data.size() + n > 0xFFFFFFFFu) return;
    for (auto field : pointers) {      // targets first, while the fields are still in place
        if (uint64_t(field) + 4 > data.size()) continue;
        const uint32_t target = be(data, field);
        if (target >= at) set_be(data, field, uint32_t(target + n));
    }
    data.insert(data.begin() + at, bytes.begin(), bytes.end());
    for (auto& field : pointers) if (field >= at) field += uint32_t(n);
    for (auto& l : labels) if (l.offset >= at) l.offset += uint32_t(n);
}

const Image::Label* Image::find(std::string_view name) const {
    for (auto& l : labels) if (l.name == name) return &l;
    return nullptr;
}

} // namespace fe10::editor::rd
