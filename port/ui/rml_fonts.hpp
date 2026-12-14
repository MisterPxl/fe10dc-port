#pragma once

#include <RmlUi/Core.h>

#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

namespace fe10::ui {

// The launcher uses system fonts. Try a few faces that ship with the OS so a
// removed or renamed font does not keep the app from starting.
inline bool loadFonts() {
#ifdef _WIN32
    const char* windows = std::getenv("WINDIR");
    const std::string dir = std::string(windows ? windows : "C:/Windows") + "/Fonts/";
    const std::vector<std::string> body = {dir + "arial.ttf", dir + "segoeui.ttf", dir + "tahoma.ttf"};
    const std::vector<std::string> title = {dir + "georgia.ttf", dir + "times.ttf"};
#else
    const std::string system = "/System/Library/Fonts/";
    const std::vector<std::string> body = {system + "Supplemental/Arial.ttf", "/Library/Fonts/Arial.ttf",
                                           system + "Helvetica.ttc", system + "Geneva.ttf"};
    const std::vector<std::string> title = {system + "Supplemental/Georgia.ttf", "/Library/Fonts/Georgia.ttf",
                                            system + "Supplemental/Times New Roman.ttf", system + "Times.ttc"};
#endif
    using Rml::Style::FontStyle;
    using Rml::Style::FontWeight;
    const auto load = [](const std::vector<std::string>& files, const char* family, bool fallback) {
        for (const auto& file : files) {
            if (!std::ifstream(file).good()) continue;
            if (fallback ? Rml::LoadFontFace(file, family, FontStyle::Normal, FontWeight::Normal, true)
                         : Rml::LoadFontFace(file, family, FontStyle::Normal))
                return true;
        }
        return false;
    };
    // "interface" is also the fallback face for glyphs the title font lacks.
    if (!load(body, "interface", true))
        return load(title, "interface", true) && load(title, "display", false);
    return load(title, "display", false) || load(body, "display", false);
}

} // namespace fe10::ui
