// Faces and icons from pictures of the project. How the game uses them: docs/formats/containers.md.
#pragma once

#include "../campaign/campaign.hpp"
#include "png.hpp"

#include <map>
#include <vector>

namespace fe10::editor::rd {
using campaign::Tile;

// Of the picture in a balloon. A picture of this size is shown as it is.
constexpr int face_width = 192, face_height = 128, face_icon = 64;

// The whole picture, as large as it fits, standing on the middle of the bottom edge. `wide` makes it narrower, as the
// disc's own for a 16:9 screen, which the game stretches.
Picture stand(const Picture& picture, int width, int height, bool wide = false);

// A file of Face/, compressed: the balloon, the same for the large view, and the icon. The eyes and the mouth do not move.
Bytes face_file(const Picture& picture, bool wide);

// Frames of one size, over the portrait from this pixel on. The mouth: open, half open, closed, then the same with a
// smile or not. The eyes: open, half open, closed. No frames: it does not move.
struct Moving { std::vector<Picture> frames; Tile at{0, 0}; };
// A file of Face/ and the numbers of its record: where the parts stand, and which image is the icon. A large one is for a scene
// in front of a picture, and has a record of its own.
struct Face { Bytes file; Tile mouth{-1, -1}, eyes{-1, -1}; int icon = 2; };
constexpr int large_width = 288, large_height = 280;
Face face(const Picture& picture, const Moving& mouth, const Moving& eyes, bool large, bool wide);

// A file of s/, uncompressed: the picture behind a scene.
constexpr int background_width = 608, background_height = 296;
constexpr double background_stretch = 1; // of the game, sideways
Bytes background_file(const Picture& picture);
// The same for the whole screen: nothing is cut off, and black fills the rest.
constexpr int illustration_height = 448;
Bytes illustration_file(const Picture& picture);
// A texture without compression: the picture on black, with its top left corner there and larger by these factors.
Bytes plain_file(const Picture& picture, int width, int height, double left, double top, double scale_x, double scale_y);

// window/icon.cms or icon_wide.cms with these pictures as icons of items, by the number in the record of the item.
constexpr int item_icons = 256, icon_side = 24;
bool draw_icons(Bytes& file, const std::map<int, Picture>& icons);

} // namespace fe10::editor::rd
