#pragma once
#include "channel.hpp"
#include "document.hpp"

namespace fe10::editor {
// The UI issues commands and displays the host's framebuffer and telemetry.
// There is deliberately no substitute rules engine in the editor.
struct Preview {
    virtual ~Preview() = default;
    virtual void start(const Project&, int chapter, bool play) = 0;
    virtual void stop() = 0;
    virtual void input(uint32_t held, uint32_t taps) = 0;
    virtual void select_disc(const fs::path& root) = 0;
    enum State { Idle, Booting, Live, Victory, Defeat, Error };
    State state = Idle;
    rd::Frame frame{};
    uint64_t image = 0;
    unsigned boot = 0;
    string error, disc;
    bool running() const { return state == Live || state == Booting; }
};
} // namespace fe10::editor
