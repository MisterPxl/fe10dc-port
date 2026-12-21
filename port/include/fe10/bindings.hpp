#pragma once

#include "fe10/input_bindings.hpp"

#include <array>
#include <string>
#include <vector>

namespace fe10::input {

enum class Column : int { Keyboard = 0, Controller = 1 };

struct SettingEntry {
    std::string key, value;
};
using SettingEntries = std::vector<SettingEntry>;

// The bindings of one player, shared by the launcher and the game (docs/port/LAUNCHER_UX_PLAN.md,
// 4.0 and 4.1): the keyboard set, and the controller set as one controller profile sees it (its
// own entries over the shared set). Changes go to the shared set unless the profile is customized. load() reads settings.ini. The changes return the entries to
// write: the caller writes them with write(), saves the file once and loads again. The model
// never reads devices; the caller captures the input and hands it over.
class Bindings {
public:
    // An empty profile sees the shared controller set only.
    void load(const std::string& profile);

    const std::string& profile() const { return profile_; }
    const std::vector<Chord>& list(int action, Column column) const;
    // Menu labels separated by ", "; empty when nothing is bound.
    std::string text(int action, Column column) const;
    // The profile keeps its own controller bindings.
    bool customized() const { return customized_; }
    // The profile's binding for the action is not the shared one.
    bool differs(int action) const { return differs_[action]; }
    static bool accepts(Column column, const In& in);

    // Replace the binding with one input. The controller column writes the profile's entry while
    // it is customized, else the shared set.
    SettingEntries capture(int action, Column column, const In& in) const;
    // Shared set: back to the default. Customized controller column: back to the shared binding.
    SettingEntries reset(int action, Column column) const;
    // Every shared binding back to its default, and the profile back to the shared set.
    SettingEntries resetAll() const;
    // Let the profile keep its own bindings. No action differs until one is captured.
    SettingEntries customize() const;
    // Clear the profile's entries so it uses the shared set again.
    SettingEntries useShared() const;

    static void write(const SettingEntries& entries);

private:
    std::string profile_;
    bool customized_ = false;
    std::array<bool, FE10_ACT_COUNT> custom_{};  // The profile has an entry.
    std::array<bool, FE10_ACT_COUNT> differs_{};
    std::array<std::array<std::vector<Chord>, 2>, FE10_ACT_COUNT> lists_{};
};

} // namespace fe10::input
