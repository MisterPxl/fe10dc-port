#include "pick.hpp"

#include <algorithm>
#include <array>
#include <cmath>

namespace fe10::editor::rd {
namespace {
using Vec = std::array<float, 3>;

Vec sub(const Vec& a, const Vec& b) { return {a[0]-b[0], a[1]-b[1], a[2]-b[2]}; }
float dot(const Vec& a, const Vec& b) { return a[0]*b[0] + a[1]*b[1] + a[2]*b[2]; }
Vec cross(const Vec& a, const Vec& b) { return {a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]}; }

// Row r of projection * view, as a plane in world space: normal and constant.
void clip_row(const Frame& f, int r, Vec& normal, float& constant) {
    for (int i = 0; i < 3; ++i) normal[i] = f.projection[r][0]*f.view[0][i] + f.projection[r][1]*f.view[1][i] + f.projection[r][2]*f.view[2][i];
    constant = f.projection[r][0]*f.view[0][3] + f.projection[r][1]*f.view[1][3] + f.projection[r][2]*f.view[2][3] + f.projection[r][3];
}

// Möller and Trumbore: the distance along `dir` from `from` to triangle a b c, or a negative number.
float hit_triangle(const Vec& from, const Vec& dir, const Vec& a, const Vec& b, const Vec& c) {
    const Vec ab = sub(b, a), ac = sub(c, a), p = cross(dir, ac);
    const float det = dot(ab, p);
    if (std::fabs(det) < 1e-9f) return -1;
    const Vec s = sub(from, a);
    const float u = dot(s, p)/det;
    if (u < 0 || u > 1) return -1;
    const Vec q = cross(s, ab);
    const float v = dot(dir, q)/det;
    if (v < 0 || u + v > 1) return -1;
    return dot(ac, q)/det;
}
} // namespace

void corner_point(const Frame& f, int x, int y, int corner, float out[3]) {
    out[0] = float(x + corner%2);
    out[1] = float(y + corner/2);
    out[2] = f.ground[x + 64*y][corner];
}

bool on_picture(const Frame& f, const float p[3], float& u, float& v) {
    float eye[4], clip[4];
    for (int r = 0; r < 3; ++r) eye[r] = f.view[r][0]*p[0] + f.view[r][1]*p[1] + f.view[r][2]*p[2] + f.view[r][3];
    eye[3] = 1;
    for (int r = 0; r < 4; ++r)
        clip[r] = f.projection[r][0]*eye[0] + f.projection[r][1]*eye[1] + f.projection[r][2]*eye[2] + f.projection[r][3]*eye[3];
    if (clip[3] < 1e-6f) return false;
    u = (clip[0]/clip[3] + 1)*.5f;
    v = (1 - clip[1]/clip[3])*.5f;
    return true;
}

bool hidden(const Frame& f, const std::vector<uint32_t>& depth, const float p[3]) {
    float u, v;
    if (depth.size() != size_t(depth_width)*depth_height || !on_picture(f, p, u, v) || u < 0 || u >= 1 || v < 0 || v >= 1)
        return false;
    // The farthest of the pixels around: a line on a slanted ground or along a wall is not behind it.
    const int x = int(u*depth_width), y = int(v*depth_height);
    uint32_t farthest = 0;
    for (int j = std::max(y - 1, 0); j <= std::min(y + 1, int(depth_height) - 1); ++j)
        for (int i = std::max(x - 1, 0); i <= std::min(x + 1, int(depth_width) - 1); ++i)
            farthest = std::max(farthest, depth[size_t(j)*depth_width + size_t(i)]);
    // GX keeps 1 + clip z / clip w. The camera looks towards -z.
    const float kept = float(double(farthest)/0xffffff), a = f.projection[2][2], b = f.projection[2][3];
    const bool perspective = f.projection[3][2] != 0;
    const float under = perspective ? 1 - kept - a : a;
    if (std::fabs(under) < 1e-9f) return false;
    const float surface = perspective ? -b/under : -(kept - 1 - b)/under;
    const float mine = -(f.view[2][0]*p[0] + f.view[2][1]*p[1] + f.view[2][2]*p[2] + f.view[2][3]);
    return mine > surface + .1f;
}

namespace {
// The pointer is the line where clip x = ndc x * w and clip y = ndc y * w: two planes in world space.
// It starts at the camera and looks away from it, for a perspective or an orthographic projection.
bool ray(const Frame& f, float u, float v, Vec& from, Vec& dir) {
    if (u < 0 || u > 1 || v < 0 || v > 1 || f.map_width <= 0 || f.map_height <= 0) return false;
    const float ndc[2] = {2*u - 1, 1 - 2*v};
    Vec n[2], w;
    float h[2], hw;
    clip_row(f, 3, w, hw);
    for (int i = 0; i < 2; ++i) {
        clip_row(f, i, n[i], h[i]);
        for (int k = 0; k < 3; ++k) n[i][k] -= ndc[i]*w[k];
        h[i] = -(h[i] - ndc[i]*hw); // n . p = h
    }
    dir = cross(n[0], n[1]);
    const float a = dot(n[0], n[0]), b = dot(n[0], n[1]), c = dot(n[1], n[1]), det = a*c - b*b;
    if (dot(dir, dir) < 1e-12f || std::fabs(det) < 1e-12f) return false;
    const float s = (h[0]*c - h[1]*b)/det, t = (h[1]*a - h[0]*b)/det;
    Vec on{};
    for (int k = 0; k < 3; ++k) on[k] = s*n[0][k] + t*n[1][k];
    // The camera of a GX view matrix [R | t] stands at -R^T t; its third row points back at it.
    Vec camera{}, back{};
    for (int i = 0; i < 3; ++i) {
        back[i] = f.view[2][i];
        for (int k = 0; k < 3; ++k) camera[i] -= f.view[k][i]*f.view[k][3];
    }
    if (dot(dir, back) > 0)
        for (auto& d : dir) d = -d;
    const float along = dot(sub(camera, on), dir)/dot(dir, dir);
    for (int k = 0; k < 3; ++k) from[k] = on[k] + along*dir[k];
    return true;
}

Hit at(const Vec& from, const Vec& dir, float d, int x, int y, int box = -1) {
    return {x, y, {from[0] + d*dir[0], from[1] + d*dir[1], from[2] + d*dir[2]}, box};
}

// The distance at which the line enters the box, or a negative number.
float hit_box(const Vec& from, const Vec& dir, const Box& box) {
    float enter = 0, leave = INFINITY;
    for (int k = 0; k < 3; ++k) {
        if (std::fabs(dir[k]) < 1e-9f) {
            if (from[k] < box.low[k] || from[k] > box.high[k]) return -1;
            continue;
        }
        float a = (box.low[k] - from[k])/dir[k], b = (box.high[k] - from[k])/dir[k];
        if (a > b) std::swap(a, b);
        enter = std::max(enter, a);
        leave = std::min(leave, b);
    }
    return enter <= leave ? enter : -1;
}
} // namespace

std::optional<Hit> pick(const Frame& f, float u, float v, const std::vector<Box>& boxes) {
    Vec from{}, dir{};
    if (!ray(f, u, v, from, dir)) return std::nullopt;
    std::optional<Hit> best;
    float nearest = INFINITY;
    for (int y = 0; y < f.map_height; ++y)
        for (int x = 0; x < f.map_width; ++x) {
            Vec p[4];
            for (int i = 0; i < 4; ++i) corner_point(f, x, y, i, p[i].data());
            for (float d : {hit_triangle(from, dir, p[0], p[1], p[3]), hit_triangle(from, dir, p[0], p[3], p[2])}) {
                if (d <= 0 || d >= nearest) continue;
                nearest = d;
                best = at(from, dir, d, x, y);
            }
        }
    for (int i = 0; i < int(boxes.size()); ++i) {
        const float d = hit_box(from, dir, boxes[i]);
        if (d <= 0 || d >= nearest) continue;
        nearest = d;
        best = at(from, dir, d, 0, 0, i);
        best->x = int(std::floor(best->point[0]));
        best->y = int(std::floor(best->point[1]));
    }
    return best;
}

Box stand(const Frame& f, int x, int y, int across, int down, float height, float inset) {
    float base = -INFINITY; // z grows downwards: the lowest corner has the largest
    for (int ty = std::max(0, y); ty < std::min(f.map_height, y + down); ++ty)
        for (int tx = std::max(0, x); tx < std::min(f.map_width, x + across); ++tx)
            for (float corner : f.ground[tx + 64*ty]) base = std::max(base, corner);
    if (!std::isfinite(base)) base = 0;
    return {{x + inset, y + inset, base - height}, {x + across - inset, y + down - inset, base}};
}

std::optional<Hit> pick_level(const Frame& f, float u, float v, float z) {
    Vec from{}, dir{};
    if (!ray(f, u, v, from, dir) || std::fabs(dir[2]) < 1e-9f) return std::nullopt;
    const float d = (z - from[2])/dir[2];
    if (d <= 0) return std::nullopt;
    auto hit = at(from, dir, d, 0, 0);
    hit.x = int(std::floor(hit.point[0]));
    hit.y = int(std::floor(hit.point[1]));
    return hit;
}
} // namespace fe10::editor::rd
