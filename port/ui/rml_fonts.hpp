#pragma once

#include <RmlUi/Core.h>

#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

namespace fe10::ui {

// The launcher uses system fonts. Try a few faces that ship with the OS so a
// removed or renamed font does not keep the app from starting. "title" is the hand-written face of
// the ribbons, "display" the text of the menus, "interface" the plain face for logs and missing glyphs.
inline bool loadFonts() {
#ifdef _WIN32
    const char* windows = std::getenv("WINDIR");
    const std::string dir = std::string(windows ? windows : "C:/Windows") + "/Fonts/";
    const std::vector<std::string> body = {dir + "arial.ttf", dir + "segoeui.ttf", dir + "tahoma.ttf"};
    const std::vector<std::string> title = {dir + "pala.ttf", dir + "georgia.ttf", dir + "times.ttf"};
    const std::vector<std::string> hand = {dir + "MTCORSVA.TTF", dir + "palai.ttf", dir + "georgiai.ttf"};
#else
    const std::string system = "/System/Library/Fonts/";
    const std::vector<std::string> body = {system + "Supplemental/Arial.ttf", "/Library/Fonts/Arial.ttf",
                                           system + "Helvetica.ttc", system + "Geneva.ttf"};
    const std::vector<std::string> title = {system + "Palatino.ttc", system + "Supplemental/Georgia.ttf", "/Library/Fonts/Georgia.ttf",
                                            system + "Supplemental/Times New Roman.ttf", system + "Times.ttc"};
    const std::vector<std::string> hand = {system + "Supplemental/Apple Chancery.ttf"};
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
    if (!load(body, "interface", true) && !load(title, "interface", true)) return false;
    if (!load(title, "display", false) && !load(body, "display", false)) return false;
    // The key names of the launcher. A missing bold face falls back to the regular one.
#ifdef _WIN32
    if (const std::string bold = dir + "palab.ttf"; std::ifstream(bold).good())
        Rml::LoadFontFace(bold, "display", FontStyle::Normal, FontWeight::Bold);
#else
    if (const std::string bold = system + "Palatino.ttc"; std::ifstream(bold).good())
        Rml::LoadFontFace(bold, "display", FontStyle::Normal, FontWeight::Bold, false, 2); // The third face of the file.
#endif
    return load(hand, "title", false) || load(title, "title", false) || load(body, "title", false);
}

} // namespace fe10::ui
