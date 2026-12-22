#pragma once
#include "channel.hpp"
#include "document.hpp"

namespace fe10::editor {
// The UI issues commands and displays the host's framebuffer and telemetry.
// There is deliberately no substitute rules engine in the editor.
struct Preview {
    virtual ~Preview() = default;
    virtual void start(const Project&, int chapter, bool play) = 0;
    // Edit mode: the chapter's map with its units standing still. No turn, no menu, no input.
    virtual void edit(const Project&, int chapter) = 0;
    // Brings a running session up to date with the chapter, without a new process. Called each frame:
    // true when nothing changed or the change is on its way, false when it needs a new session.
    virtual bool reload(const Project&, int chapter) = 0;
    // Edit mode: the camera of the game, from the next frame on. `frame.camera` reports the one shown.
    virtual void look(const rd::Camera&) = 0;
    virtual void stop() = 0;
    virtual void input(uint32_t held, uint32_t taps) = 0;
    virtual void select_disc(const fs::path& root) = 0;
    enum State { Idle, Booting, Live, Victory, Defeat, Error };
    State state = Idle;
    rd::Frame frame{};
    std::vector<uint32_t> depth; // of that picture, or empty
    uint64_t image = 0;
    unsigned boot = 0;
    string error, disc;
    string behind; // why a live session still shows an earlier state of the chapter, or nothing
    fs::path project; // the folder of the project, for its pictures. Set before start
    fs::path files; // the extract of the chosen disc, empty without one
    bool running() const { return state == Live || state == Booting; }
};
} // namespace fe10::editor
