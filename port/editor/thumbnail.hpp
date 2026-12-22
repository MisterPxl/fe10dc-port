// A picture of a model for the asset list, drawn on the CPU: no window, no GPU, no game.
#pragma once

#include "model.hpp"
#include "texture.hpp"

namespace fe10::editor::rd {

struct Picture {
    int width = 0, height = 0;
    Bytes rgba; // straight alpha, clear around the model
};
struct View {
    float yaw = 35, pitch = 25; // degrees: from the side, from above
};
// Raise it when the same model would give another picture.
constexpr int picture_version = 1;

// The whole model, centred in a square. Empty when nothing of it can be seen.
Picture draw(const Model& model, const std::vector<Texture>& textures, int size, View view = {});

} // namespace fe10::editor::rd
