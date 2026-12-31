#pragma once

#include "fe10/mod_catalog.hpp"

#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace fe10::ui {

class ModManager {
public:
    // The list of mods beside the details of the selected one, or the page of an open panel.
    std::string html();
    // The details alone ("mod-detail" in html()).
    std::string details() const;
    // Shows another mod in the details. False when nothing changed.
    bool select(size_t row);
    // The button to focus: the selected mod's row, or the one that follows from using `after`.
    std::string focusId(std::string_view after = {}) const;
    std::string summary() const; // "2 of 5 on"
    void action(std::string id);
    void reorder(std::string from, std::string to);
    // Read the mods folder again, including the files behind the conflict counts.
    void refresh();
    // True while html() asks to confirm a removal. back() cancels it.
    bool empty() const { return rows_.empty(); }
    bool confirming() const { return !removing_.empty(); }
    // True while html() shows one mod's panel ("mod-panel-<row>"). back() returns to the list.
    bool showingPanel() const { return !panel_.empty(); }
    bool back();

private:
    // Files that another loading mod replaces too.
    struct Shared {
        size_t row = 0;
        bool decided = false; // The saved order says which of the two wins: the higher row.
        size_t disc = 0, textures = 0;
    };
    struct Row {
        mods::Manifest manifest;
        std::string variant;
        bool enabled;           // The mod loads.
        bool switchedOn;        // The user's switch, which can be on for a mod that does not load.
        std::vector<Shared> shared; // By row.
        std::vector<mods::Issue> issues;
        mods::Panel panel;      // From mod.json, which read_manifest() does not keep.
    };

    using TextureKey = std::tuple<uint64_t, uint64_t, uint32_t, uint32_t, uint32_t, bool>;
    // Files of one active mod root. Toggling or reordering mods does not change them.
    struct Scan {
        std::vector<std::string> disc;
        std::vector<TextureKey> textures;
    };

    // One control of the mod's settings: `spec` is "<setting index>-<prev|next|toggle|o<option>|inc|dec>".
    void change(size_t row, std::string_view spec);
    void save(const std::string& key, const std::string& value);
    void rebuild();
    void remove();
    // The page of the panel of `panel_`, the row at `index`.
    std::string panelHtml(size_t index) const;
    void loadPanelValues();
    size_t selected() const;
    std::string rowHtml(size_t index) const;
    std::vector<Row> rows_;
    std::map<std::string, Scan> scans_;
    std::string status_, removing_;
    std::string selected_; // The folder shown in the details. The first row when it is gone.
    // The folder whose panel is open, and the status values read when it opened.
    std::string panel_;
    std::vector<std::pair<std::string, std::string>> panelValues_;
    bool loaded_ = false;
    bool ordered_ = false;
};

} // namespace fe10::ui
