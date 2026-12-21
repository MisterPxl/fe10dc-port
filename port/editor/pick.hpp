// From the Scene picture to the map and back, with the matrices and ground of one frame. Picture
// coordinates are 0..1 from the top left: the frame's projection fills the picture, whatever the
// viewport says (608 x 448 for a 1280 x 733 picture).
#pragma once
#include "channel.hpp"
#include <optional>

namespace fe10::editor::rd {
struct Hit {
    int x, y;       // map tile, margins included
    float point[3]; // on the ground, world units: one per tile, z grows downwards
};

// The nearest tile under (u, v), or nothing when the pointer misses the map.
std::optional<Hit> pick(const Frame& frame, float u, float v);
// A world point in the picture. False behind the camera.
bool on_picture(const Frame& frame, const float point[3], float& u, float& v);
// Corner `corner` of tile (x, y) in world units: (x + corner % 2, y + corner / 2, its height).
void corner_point(const Frame& frame, int x, int y, int corner, float out[3]);
} // namespace fe10::editor::rd
