// The face of a character from a picture of the project. How the game uses it: docs/formats/containers.md.
#pragma once

#include "png.hpp"

namespace fe10::editor::rd {

// Of the picture in a balloon. A picture of this size is shown as it is.
constexpr int face_width = 192, face_height = 128, face_icon = 64;

// The whole picture, as large as it fits, standing on the middle of the bottom edge. `wide` makes it narrower, as the
// disc's own for a 16:9 screen, which the game stretches.
Picture stand(const Picture& picture, int width, int height, bool wide = false);

// A file of Face/, compressed: the balloon, the same for the large view, and the icon. The eyes and the mouth do not move.
Bytes face_file(const Picture& picture, bool wide);

} // namespace fe10::editor::rd
