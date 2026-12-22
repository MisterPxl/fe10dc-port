// Models of the disc as triangles, in one pose. For the pictures of the asset list only: the game draws the scene.
// Layouts: docs/formats/graphics.md 3 to 5 and materials.md; reference code: tools/formats/gmodel.py.
#pragma once

#include "bytes.hpp"

#include <array>

namespace fe10::editor::rd {

struct Model {
    static constexpr int most_layers = 4;
    struct Vertex {
        std::array<float, 3> at{}, normal{};
        std::array<uint8_t, 4> colour{255, 255, 255, 255};
        std::array<std::array<float, 2>, most_layers> uv{};
    };
    struct Layer {
        int texture = 0; // of the TPL
        int blend = 0;   // materials.md 2
        bool repeat = false;
    };
    struct Batch {
        enum Pass { Opaque, Cutout, Blended } pass = Opaque;
        bool added = false, lit = true;
        std::array<uint8_t, 4> colour{255, 255, 255, 255};
        std::vector<Layer> layers;
        std::vector<Vertex> triangles; // three each
    };
    std::vector<Batch> batches;
    size_t vertices() const;
};

// `nodes` is the .g beside the .gs, `motion` a .ga whose first frame gives the pose; both may be null. False on
// a corrupted file; `out` is unchanged then. Meshes blended on the CPU (cut scenes only) are left out.
bool model_read(const Bytes& shape, const Bytes* nodes, const Bytes* motion, Model& out);

} // namespace fe10::editor::rd
