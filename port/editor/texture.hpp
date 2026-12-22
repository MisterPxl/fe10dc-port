// TPL textures to RGBA8. Layout: docs/formats/graphics.md section 2; reference code: tools/formats/tpl.py.
#pragma once

#include "bytes.hpp"

namespace fe10::editor::rd {

struct Texture {
    int width = 0, height = 0;
    uint32_t wrap_s = 0, wrap_t = 0;  // GX: 0 clamp, 1 repeat, 2 mirror
    std::vector<uint8_t> rgba;        // base level, row by row; empty when the format is unknown
};
// Every image of a TPL, first mip level only. False on a corrupted file; `out` is unchanged then.
bool textures_read(const Bytes& in, std::vector<Texture>& out);

} // namespace fe10::editor::rd
