#pragma once

#include "fe10/mods.h"
#include "setting_pages.hpp"

#include <algorithm>
#include <string>

namespace fe10::ui {

// Keep all tabs in a single draft. Do not normalize hand-edited keys on save
// unless the user actually changed the corresponding control.
class SettingsDraft {
    struct Value { int original, current; };
    std::vector<std::vector<Value>> values;

    static int read(const Option& option) {
        const auto& choices = option.choices;
        std::string value = fe10_setting(option.key, choices[option.defaultIndex].value);
        const std::string first = choices.front().value;
        if (first == "off" || first == "on") {
            if (value == "true" || value == "yes" || value == "1") value = "on";
            if (value == "false" || value == "no" || value == "0") value = "off";
        }
        if (std::string(option.key) == "graphics.aspect") {
            if (value == "wide" || value == "16_9") value = "16:9";
            if (value == "4_3") value = "4:3";
        }
        for (int i = 0; i < (int)choices.size(); ++i)
            if (value == choices[i].value) return i;
        return -1;
    }

public:
    void load() {
        values.clear();
        for (auto& page : pages) {
            auto& rows = values.emplace_back();
            for (auto& option : page.options) {
                int index = read(option);
                rows.push_back({index, index});
            }
        }
    }

    const char* label(int page, int row) const {
        int index = values[page][row].current;
        return index < 0 ? "Custom" : pages[page].options[row].choices[index].label;
    }

    bool changed(int page, int row) const {
        const auto& value = values[page][row];
        return value.current != value.original;
    }

    bool dirty() const {
        for (int p = 0; p < (int)values.size(); ++p)
            for (int r = 0; r < (int)values[p].size(); ++r)
                if (changed(p, r)) return true;
        return false;
    }

    // Two-state options flip both ways; longer lists stop at either end. True when the value changed.
    bool step(int page, int row, int direction) {
        int& current = values[page][row].current;
        const Option& option = pages[page].options[row];
        const int count = (int)option.choices.size();
        const int next = current < 0 ? option.defaultIndex
                       : count == 2  ? (current + direction + count) % count
                                     : std::clamp(current + direction, 0, count - 1);
        if (next == current) return false;
        if (next != option.defaultIndex && option.unavailable && option.unavailable()) return false;
        current = next;
        return true;
    }

    void reset(int page) {
        for (int row = 0; row < (int)values[page].size(); ++row)
            values[page][row].current = pages[page].options[row].defaultIndex;
    }

    // Include any launcher-only setting staged by the caller in the same write.
    bool save(bool dirty = false) const {
        for (int p = 0; p < (int)pages.size(); ++p) {
            for (int r = 0; r < (int)values[p].size(); ++r) {
                if (!changed(p, r)) continue;
                const auto& option = pages[p].options[r];
                fe10_setting_set(option.key, option.choices[values[p][r].current].value);
                dirty = true;
            }
        }
        if (!dirty || fe10_settings_save()) return true;
        fe10_settings_load();  // restore the running configuration, keep the draft for retry
        return false;
    }
};
} // namespace fe10::ui
