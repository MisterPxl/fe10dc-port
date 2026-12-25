// Byte helpers shared by the writers. Disc formats are big-endian; LZ10 sizes are little-endian.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace fe10::editor::rd {
using Bytes = std::vector<uint8_t>;

inline uint32_t be(const Bytes& b, size_t i) {
    return uint32_t(b[i]) << 24 | uint32_t(b[i+1]) << 16 | uint32_t(b[i+2]) << 8 | b[i+3];
}
inline void set_be(Bytes& b, size_t i, uint32_t n) {
    for (int j = 0; j < 4; ++j) b[i+j] = uint8_t(n >> (24 - 8*j));
}
inline void set_le(Bytes& b, size_t i, uint32_t n) {
    for (int j = 0; j < 4; ++j) b[i+j] = uint8_t(n >> (8*j));
}
inline size_t push(Bytes& b, const std::string& s) {
    size_t i = b.size();
    b.insert(b.end(), s.begin(), s.end());
    b.push_back(0);
    return i;
}
inline void align(Bytes& b) { while (b.size() % 4) b.push_back(0); }
inline void word(Bytes& b, uint32_t n) {
    auto i = b.size();
    b.resize(i + 4);
    set_be(b, i, n);
}
} // namespace fe10::editor::rd
