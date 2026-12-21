#pragma once
#include "preview.hpp"
#include <functional>

struct SDL_Process;

namespace fe10::editor {
class Session final : public Preview {
public:
    using Upload = std::function<uint64_t(const rd::Frame&, const uint8_t*)>;
    Session(fs::path executable = {}, fs::path files = {});
    ~Session() override { stop(); }
    void select_disc(const fs::path& root) override;
    void start(const Project&, int chapter, bool play) override;
    // Edit mode: the chapter's map with its units standing still. No script past the opening, no
    // turn, no menu; input is ignored. Reload works at any moment.
    void edit(const Project&, int chapter);
    void stop() override;
    void input(uint32_t held, uint32_t taps) override;
    void update(const Upload&);
    // Replaces the map and moves the units of the running scene, without a new process. The chapter
    // keeps its map slot, its units and its first script. False while the last reload is pending.
    bool reload(const Project&, int chapter);
    // True once the last reload stands in the game, with its cost.
    bool reloaded(uint32_t& build_us, uint32_t& load_us) const;
private:
    fs::path host, files, temporary;
    rd::Channel channel;
    SDL_Process* child = nullptr;
    uint64_t launched = 0;
    void launch(const Project&, int chapter, bool play, bool edit);
    void cleanup();
    void fail(string why);
    bool spawn();
};
} // namespace fe10::editor
