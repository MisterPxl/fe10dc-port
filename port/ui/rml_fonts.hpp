#pragma once

#include <RmlUi/Core.h>

#include <cstdlib>
#include <string>

namespace fe10::ui {

inline bool loadFonts() {
#ifdef _WIN32
    const char* windows = std::getenv("WINDIR");
    const std::string dir = std::string(windows ? windows : "C:/Windows") + "/Fonts/";
    const auto body = dir + "arial.ttf";
    const auto title = dir + "georgia.ttf";
#else
    const std::string dir = "/System/Library/Fonts/Supplemental/";
    const auto body = dir + "Arial.ttf";
    const auto title = dir + "Georgia.ttf";
#endif
    using Rml::Style::FontStyle;
    using Rml::Style::FontWeight;
    if (!Rml::LoadFontFace(body, "interface", FontStyle::Normal, FontWeight::Normal, true))
        return Rml::LoadFontFace(title, "interface", FontStyle::Normal, FontWeight::Normal, true) &&
               Rml::LoadFontFace(title, "display", FontStyle::Normal);
    return Rml::LoadFontFace(title, "display", FontStyle::Normal) ||
           Rml::LoadFontFace(body, "display", FontStyle::Normal);
}

} // namespace fe10::ui
