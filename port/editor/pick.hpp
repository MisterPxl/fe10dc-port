// From the Scene picture to the map and back, with the matrices and ground of one frame. Picture
// coordinates are 0..1 from the top left: the frame's projection fills the picture, whatever the
// viewport says (608 x 448 for a 1280 x 733 picture).
#pragma once
#include "channel.hpp"
#include <optional>
#include <vector>

namespace fe10::editor::rd {
struct Hit {
    int x, y;       // map tile, margins included
    float point[3]; // on the ground or on a box, world units: one per tile, z grows downwards
    int box = -1;   // of those given to pick, when it is nearer than the ground
};
// What stands on the ground, as far as the pointer is concerned.
struct Box {
    float low[3], high[3];
};

// The nearest tile or box under (u, v), or nothing when the pointer misses them all.
std::optional<Hit> pick(const Frame& frame, float u, float v, const std::vector<Box>& boxes = {});
// A box `height` high over `across` x `down` tiles from (x, y), standing on their lowest corner as scenery
// does. `inset` narrows it on each side.
Box stand(const Frame& frame, int x, int y, int across, int down, float height, float inset = 0);
// Where the pointer crosses the level plane z, to slide something grabbed above the ground.
std::optional<Hit> pick_level(const Frame& frame, float u, float v, float z);
// A world point in the picture. False behind the camera.
bool on_picture(const Frame& frame, const float point[3], float& u, float& v);
// True when the game drew something nearer than this world point there. `depth` is the picture's, see
// Preview::depth; without it nothing is hidden.
bool hidden(const Frame& frame, const std::vector<uint32_t>& depth, const float point[3]);
// Corner `corner` of tile (x, y) in world units: (x + corner % 2, y + corner / 2, its height).
void corner_point(const Frame& frame, int x, int y, int corner, float out[3]);
} // namespace fe10::editor::rd
