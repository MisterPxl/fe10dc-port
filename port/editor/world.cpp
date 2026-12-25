#include "world.hpp"

#include "formats.hpp"
#include "portrait.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace fe10::editor::rd {
namespace {
constexpr int largest = 1024;               // side of a texture
constexpr double screen_width = 608, screen_height = 448;
constexpr double narrow = 0.7638191;        // on a 16:9 screen the game takes all maps as squeezed so, towards their middle
} // namespace

World world_of(const string& picture, size_t number, int width, int height) {
    // Of the disc's own map only the upper 760 rows count: the code measures its routes so.
    if (picture == campaign::disc_map) return {"GID_0302", "gmap_zentai", largest, 760, largest, 760};
    World out{number ? "GID_0202" : "GID_0108_2", number ? "gmap_crimea" : "gmap_dayne", width, height};
    const double scale = std::min({double(largest)/width, double(largest)/height, 4.0});
    out.across = std::max(4, int(std::lround(width*scale)) & ~3);
    out.down = std::max(4, int(std::lround(height*scale)) & ~3);
    return out;
}

Bytes world_file(const Picture& picture, const World& world, bool wide) {
    const double across = double(world.across)/picture.width*(wide ? narrow : 1), down = double(world.down)/picture.height;
    return lz10_write(plain_file(picture, world.across, world.down, (world.across - picture.width*across)/2, 0, across, down));
}

Camera camera(const World& world, const std::optional<campaign::View>& view) {
    const double tall = view ? world.y(view->height) : std::min(double(world.down), world.across*narrow*screen_height/screen_width);
    const double scale = screen_height/tall;
    auto inside = [](double at, double half, int size) { return int(std::lround(half*2 < size ? std::clamp(at, half, size - half) : size/2.0)); };
    return {inside(view ? world.x(view->at.x) : world.across/2.0, screen_width/scale/narrow/2, world.across),
            inside(view ? world.y(view->at.y) : world.down/2.0, tall/2, world.down), int(std::min(1e6, std::round(scale*10000)))};
}

Curve route_curve(const string& name, const campaign::Route& route, const World& world) {
    struct Point { double x, y; };
    std::vector<Point> points;
    for (auto& at : route.points) points.push_back({world.x(at.x)*screen_width/world.across, world.y(at.y)*screen_height/world.down});
    double length = 0;
    for (size_t i = 1; i < points.size(); ++i) length += std::hypot(points[i].x - points[i-1].x, points[i].y - points[i-1].y);
    Curve out{name, std::clamp(int(std::lround(length*0.6)), 45, 240), Bytes(0x1c)};
    std::memcpy(out.file.data() + 4, name.data(), std::min<size_t>(name.size(), 0x17));
    const auto color = std::find(std::begin(campaign::map_colors), std::end(campaign::map_colors), route.color) - std::begin(campaign::map_colors);
    constexpr uint32_t line = 3; // the texture and the width of most routes of the disc
    for (uint32_t v : {uint32_t(out.frames), uint32_t(points.size()), line, uint32_t(color), 0u}) word(out.file, v);
    auto number = [&](double v) {
        const float f = float(v);
        uint32_t bits;
        std::memcpy(&bits, &f, 4);
        word(out.file, bits);
    };
    for (size_t i = 0; i < points.size(); ++i) {
        const auto &from = points[i ? i-1 : 0], &to = points[std::min(i+1, points.size()-1)];
        const double part = i && i+1 < points.size() ? 0.5 : 1;
        for (double v : {points[i].x, points[i].y, 0.0, (to.x - from.x)*part, (to.y - from.y)*part, 0.0}) number(v);
    }
    return out;
}

} // namespace fe10::editor::rd
