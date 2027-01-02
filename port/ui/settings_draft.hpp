#pragma once

#include "fe10/mods.h"
#include "setting_pages.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>

namespace fe10::ui {

// Keep all tabs in a single draft. Do not normalize hand-edited keys on save
// unless the user actually changed the corresponding control.
class SettingsDraft {
    // `nearest` places a value outside the choices on a slider until the user moves it.
    struct Value { int original, current, nearest; };
    std::vector<std::vector<Value>> values;

    static bool number(const std::string& text, double& result) {
        char* end = nullptr;
        result = std::strtod(text.c_str(), &end);
        return !text.empty() && end && *end == '\0';
    }

    static Value read(const Option& option) {
        const auto& choices = option.choices;
        std::string value = fe10_setting(option.key, choices[option.defaultIndex].value.c_str());
        if (std::string_view(option.key) == interpolation::modeKey)
            value = interpolation::modes[interpolation::modeIndex(value)].value;
        if (std::string_view(option.key) == interpolation::rateKey)
            value = std::to_string(interpolation::customHz(value));
        const std::string& first = choices.front().value;
        if (first == "off" || first == "on") {
            if (value == "true" || value == "yes" || value == "1") value = "on";
            if (value == "false" || value == "no" || value == "0") value = "off";
        }
        if (std::string(option.key) == "graphics.aspect") {
            if (value == "wide" || value == "16_9") value = "16:9";
            if (value == "4_3") value = "4:3";
        }
        for (int i = 0; i < (int)choices.size(); ++i)
            if (value == choices[i].value) return {i, i, i};
        int nearest = option.defaultIndex;
        double target = 0, candidate = 0, best = HUGE_VAL;
        if (number(value, target)) {
            for (int i = 0; i < (int)choices.size(); ++i) {
                if (!number(choices[i].value, candidate) || std::abs(candidate - target) >= best) continue;
                nearest = i;
                best = std::abs(candidate - target);
            }
        }
        return {-1, -1, nearest};
    }

public:
    void load() {
        values.clear();
        for (auto& page : pages) {
            auto& rows = values.emplace_back();
            for (auto& option : page.options) rows.push_back(read(option));
        }
    }

    // Panels write some keys themselves (input.layer): read again what has no pending change.
    void refresh() {
        for (int p = 0; p < (int)values.size(); ++p)
            for (int r = 0; r < (int)values[p].size(); ++r)
                if (!changed(p, r)) values[p][r] = read(pages[p].options[r]);
    }

    const char* label(int page, int row) const {
        int index = values[page][row].current;
        return index < 0 ? "Custom" : pages[page].options[row].choices[index].label.c_str();
    }

    // The chosen index, or -1 while the saved value is none of the choices.
    int choice(int page, int row) const { return values[page][row].current; }

    bool visible(int page, int row) const {
        const auto& options = pages[page].options;
        const char* required = options[row].whenPrevious;
        if (!required) return true;
        const int index = row ? choice(page, row - 1) : -1;
        return index >= 0 && options[row - 1].choices[index].value == required;
    }

    // The slider position: the choice, or the nearest one while the saved value has none.
    int position(int page, int row) const {
        const auto& value = values[page][row];
        return value.current < 0 ? value.nearest : value.current;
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

    // Two-state options flip both ways; longer lists stop at either end. A stepper on a value
    // outside its choices goes to the default, a slider moves from its nearest choice.
    bool step(int page, int row, int direction) {
        const int current = values[page][row].current;
        const Option& option = pages[page].options[row];
        const int count = (int)option.choices.size();
        if (current < 0 && !option.slider) return set(page, row, option.defaultIndex);
        const int from = position(page, row);
        return set(page, row, count == 2 ? (from + direction + count) % count : from + direction);
    }

    // Clamps to the choices. True when the value changed.
    bool set(int page, int row, int index) {
        int& current = values[page][row].current;
        const Option& option = pages[page].options[row];
        const int next = std::clamp(index, 0, (int)option.choices.size() - 1);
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
                fe10_setting_set(option.key, option.choices[values[p][r].current].value.c_str());
                dirty = true;
            }
        }
        if (!dirty || fe10_settings_save()) return true;
        fe10_settings_load();  // restore the running configuration, keep the draft for retry
        return false;
    }
};
} // namespace fe10::ui
