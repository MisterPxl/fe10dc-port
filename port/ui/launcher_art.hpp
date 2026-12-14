#pragma once

#include "appearance.hpp"
#include <aurora/rmlui.hpp>
#include <string>
#include <unordered_map>
#include <vector>

namespace fe10::ui {

// Own the CPU pixels for Aurora's deferred texture uploads for the whole document lifetime.
class LauncherArt {
    struct Image {
        unsigned width, height;
        std::vector<uint8_t> pixels;
    };
    std::unordered_map<std::string, Image> images;
    std::vector<uint8_t> font;
    bool compose(const std::string& key, const std::string& text);

public:
    Appearance appearance;
    LauncherArt();
    ~LauncherArt();
    void load(const std::string& root);
    Rml::Vector2i backgroundSize() const;
    std::string image(const std::string& name) const;
    std::string label(const std::string& text, int height);
};

} // namespace fe10::ui
