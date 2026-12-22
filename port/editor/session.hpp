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
    // The host's opening never ends; it passes no key to the game. Reloads work at any moment.
    void edit(const Project&, int chapter) override;
    // Only the terrain, heights, scenery, unit tiles, goal and scene origin may change, on a map of
    // the same slot and size; in edit mode the chapter's units too. The game keeps the first script.
    bool reload(const Project&, int chapter) override;
    void stop() override;
    void input(uint32_t held, uint32_t taps) override;
    void update(const Upload&);
    // Edit mode: the map camera shows `camera` from the next frame on, until another one comes.
    void look(const rd::Camera& camera) override;
    // True once the last reload stands in the game, with its cost.
    bool reloaded(uint32_t& build_us, uint32_t& load_us) const;
private:
    fs::path host, temporary;
    Project running;   // the snapshot the game shows, or will once its reload is done
    Documents shown{}, refused{}; // its encoding, and that of the last snapshot that did not validate
    string refusal; // why
    std::vector<int> places, arriving; // the unit of the chapter for each unit of the snapshot, now and after the reload
    rd::Channel channel;
    SDL_Process* child = nullptr;
    uint64_t launched = 0;
    void launch(const Project&, int chapter, bool play, bool edit);
    void cleanup();
    void fail(string why);
    bool spawn();
};
} // namespace fe10::editor
