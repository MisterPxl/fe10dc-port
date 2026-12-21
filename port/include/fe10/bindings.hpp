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
// 4.0): the keyboard set, and the controller set as one controller profile sees it (its own
// entries over the shared set). load() reads settings.ini. The changes return the entries to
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
    // The profile has its own entry for the action.
    bool custom(int action) const;
    static bool accepts(Column column, const In& in);

    // Replace the binding with one input. The controller column writes the profile's entry only
    // when it already has one for the action, else the shared set (the game's rule today).
    SettingEntries capture(int action, Column column, const In& in) const;
    // Replace the profile's own entry (the launcher's rule today).
    SettingEntries customize(int action, const In& in) const;
    // Back to the default in the shared set; the profile's entry for the action is cleared.
    SettingEntries reset(int action, Column column) const;
    SettingEntries resetAll() const;
    // Clear the profile's entries so it uses the shared set again.
    SettingEntries useShared() const;

    static void write(const SettingEntries& entries);

private:
    std::string profile_;
    std::array<bool, FE10_ACT_COUNT> custom_{};
    std::array<std::array<std::vector<Chord>, 2>, FE10_ACT_COUNT> lists_{};
};

} // namespace fe10::input
