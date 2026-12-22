// Private one-producer, one-consumer mailbox. Supported desktop hosts are
// little endian x64 / arm64 with process-shared, lock-free 32-bit atomics.
#pragma once
#include <atomic>
#include <cstdint>
#include <filesystem>

namespace fe10::editor::rd {
static_assert(std::atomic<uint32_t>::is_always_lock_free);
constexpr uint32_t protocol = 0x52440008;
constexpr uint32_t max_width = 1280, max_height = 800;
constexpr uint32_t depth_width = 608, depth_height = 448; // the game's frame buffer, drawn over the whole picture
enum Button : uint32_t {
    Down = 0x1, Up = 0x2, Right = 0x4, Left = 0x8, Plus = 0x10,
    Confirm = 0x100, Cancel = 0x200, Minus = 0x1000, A = 0x800, B = 0x400
};
struct UnitState {
    int x, y, hp, maximum, move, uses;
};
// The game's map camera: it orbits `target` at `distance`, turned by `yaw` about the vertical axis and
// tilted by `pitch`, both in degrees. World units; the map lies in x and y, and z grows downwards.
struct Camera {
    float target[3], yaw, pitch, distance;
};
struct Frame {
    uint32_t width, height, number;
    int turn, phase, x, y;
    UnitState units[32]; // source order
    int map_width, map_height;
    uint8_t terrain[64*64]; // TerrainData index at x + 64*y, read from the running game
    // Corner heights of tile x + 64*y on the base layer, where units stand: in tiles, down is positive.
    // Corner i is at (x + i%2, y + i/2).
    float ground[64*64][4];
    // Read from the game's GCamera when the picture was taken. A world point p is drawn at
    // projection * view * p; `viewport` (x, y, width, height) is in the game's frame buffer pixels.
    Camera camera;
    float view[3][4], projection[4][4], viewport[4];
    uint32_t has_depth; // the mailbox holds the depth of this picture (edit mode, when the GPU can read it back)
};
struct Mailbox {
    uint32_t version = protocol;
    uint32_t edit = 0; // set by the editor before the host starts: edit mode, no turn and no input
    uint32_t chapter = 0; // the same: the number of the chapter in its campaign, for the titles

    // The host never writes the payload while ready == 1. The editor never
    // reads it while ready == 0. No GPU work waits for a slow editor.
    std::atomic<uint32_t> ready{0}, buttons{0}, taps{0}, close{0}, heartbeat{0};
    std::atomic<uint32_t> boot{0}, outcome{0}, failed{0};
    // The editor writes a new snapshot to `next` and raises `reload`. The host copies `reload`
    // to `reloaded` once the map and placements of that snapshot stand in the game.
    std::atomic<uint32_t> reload{0}, reloaded{0};
    uint32_t build_us = 0, load_us = 0; // of the last reload, written before `reloaded`
    // Edit mode: the camera the editor asks for. The editor makes `look` odd, writes `camera`, then
    // makes it even again; the host takes a copy only when it reads the same even number around it.
    std::atomic<uint32_t> look{0};
    Camera camera{};
    char problem[320]{};
    Frame frame{};
    uint8_t rgba[max_width * max_height * 4];
    uint32_t depth[depth_width * depth_height]; // 24 bits, 0 at the near plane
};

class Channel {
public:
    Channel() = default;
    Channel(const Channel&) = delete;
    Channel& operator=(const Channel&) = delete;
    ~Channel() { reset(); }
    bool open(const std::filesystem::path& directory, bool create);
    void reset();
    Mailbox* get() const { return view; }
private:
    Mailbox* view = nullptr;
};
} // namespace fe10::editor::rd
