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
    void stop() override;
    void input(uint32_t held, uint32_t taps) override;
    void update(const Upload&);
private:
    fs::path host, files, temporary;
    rd::Channel channel;
    SDL_Process* child = nullptr;
    uint64_t launched = 0;
    void cleanup();
    void fail(string why);
    bool spawn();
};
} // namespace fe10::editor
