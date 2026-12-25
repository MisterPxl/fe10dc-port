// Pictures of a project: PNG to RGBA. Everything but interlaced files. No library, as for the other formats here.
#pragma once

#include "thumbnail.hpp"

#include <string>

namespace fe10::editor::rd {

constexpr int largest_png = 2048; // pixels a side
// Returns why it cannot be read, or nothing. `out` is unchanged on failure.
std::string png_read(const Bytes& in, Picture& out);

} // namespace fe10::editor::rd
