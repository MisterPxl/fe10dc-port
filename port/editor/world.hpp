// The world map of the game, with a picture of the project: docs/formats/maps_events.md, "The world map".
#pragma once

#include "../campaign/campaign.hpp"
#include "png.hpp"

namespace fe10::editor::rd {
using std::string;

// The game knows its maps by name, and each name takes one of four pictures of gmap/tpl. A project replaces two of them.
struct World {
    string gid, file;            // the name of the map, and that of its picture without folder and end
    int width = 0, height = 0;   // of the picture of the project
    int across = 0, down = 0;    // the same in the texture of the game
    double x(int at) const { return double(at)*across/width; }
    double y(int at) const { return double(at)*down/height; }
};
constexpr size_t own_worlds = 2;
World world_of(const string& picture, size_t number, int width, int height); // `number` counts the own ones

Bytes world_file(const Picture& picture, const World& world, bool wide);

// The camera of the game: what stands in the middle of the screen, in pixels of the texture, and how much larger it shows,
// in parts of 10000. The camera stays on the picture, on a 16:9 screen too, where the picture is large enough.
struct Camera { int x, y, scale; };
Camera camera(const World& world, const std::optional<campaign::View>& view); // without one: all that fits a 16:9 screen
constexpr int closest_view = 32767; // the largest scale

// A file of gmap/curve: a line through these points, as long to draw as it is long.
struct Curve { string name; int frames; Bytes file; };
Curve route_curve(const string& name, const campaign::Route& route, const World& world);

} // namespace fe10::editor::rd
