// Readers and writers for the disc's containers: LZ10, pack, IS binary.
// Layouts: docs/formats/containers.md; reference code: tools/formats/{lz10,pack,isbin}.py.
#pragma once

#include "bytes.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace fe10::editor::rd {

// False on bad magic, truncated input, a match before the start or a size over 64 MiB.
// `out` is left unchanged on failure. Trailing bytes after the stream are ignored.
bool lz10_read(const Bytes& in, Bytes& out);
// Deterministic. Matches are 3..18 long at distance 2..4096 (never 1, as on the disc).
// Sizes of 16 MiB or more use the u32 size form; so does empty input.
Bytes lz10_write(const Bytes& in);

struct PackEntry {
    std::string name;   // raw bytes, a few are Shift-JIS
    Bytes data;
};
using Pack = std::vector<PackEntry>;

bool pack_read(const Bytes& in, Pack& out);
// Layout of tools/formats/pack.py build(). Empty result when there are more than 0xFFFF
// entries or an offset would not fit in 32 bits.
Bytes pack_write(const Pack& entries);

struct Image {
    Bytes data;
    std::vector<uint32_t> pointers;   // data-relative offsets of relocated u32 fields, file order
    struct Label {
        uint32_t offset;
        std::string name;
    };
    std::vector<Label> labels;        // table A then table B, file order
    uint32_t exports = 0;             // how many of the last labels belong to table B

    bool read(const Bytes& in);       // unchanged on failure
    Bytes write() const;              // pointers sorted; data padded to 4; empty if a count overflows
    // Opens a hole of `bytes` at data offset `at`. Pointer fields, pointer targets and labels
    // at or after `at` move up. Does nothing unless `at` and the size are multiples of 4 and
    // `at` is inside the data.
    void insert(uint32_t at, const Bytes& bytes);
    const Label* find(std::string_view name) const;
};

} // namespace fe10::editor::rd
