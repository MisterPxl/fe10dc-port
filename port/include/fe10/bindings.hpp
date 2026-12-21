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

// How long a screen listens for an input before it gives up.
inline constexpr uint64_t kCaptureTimeoutMs = 8000;

// Replace the action's bindings with the captured input, or add it as an alternative.
enum class CaptureMode : int { Replace, Add };

// One captured input about to be bound.
struct Change {
    int action = 0;
    Column column = Column::Keyboard;
    In in;
    CaptureMode mode = CaptureMode::Replace;
};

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

    // The other actions already bound to the input. None when the action has it already.
    std::vector<int> conflicts(const Change& change) const;
    // The bindings a Replace removes from the action, for a conflicting action to take over.
    std::vector<Chord> replaced(const Change& change) const;
    // The entries for the change, the action's own first. takeFromOthers removes the input from
    // the conflicting actions and gives them the replaced bindings. The controller column writes
    // the profile's entries while it is customized, else the shared set.
    SettingEntries capture(const Change& change, bool takeFromOthers = false) const;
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

// The steps of one rebinding, the same on every screen: choose Replace or Add, listen for the
// input, then settle a conflict if it is bound elsewhere.
class Rebinding {
public:
    enum class Step : int { Idle, Choose, Listen, Conflict };

    Step step() const { return step_; }
    // The row being rebound, kept after the rebinding ends.
    int action() const { return change_.action; }
    Column column() const { return change_.column; }
    CaptureMode mode() const { return change_.mode; }

    void choose(int action, Column column);
    void listen(CaptureMode mode);
    // The entries to write, or none while a conflict waits for resolve().
    SettingEntries receive(const Bindings& bindings, const In& in);
    SettingEntries resolve(const Bindings& bindings, bool takeFromOthers);
    void cancel() { step_ = Step::Idle; }

    // Conflict step: "Already used by Cancel."
    std::string question(const Bindings& bindings) const;
    // "Swap" when the other action gets the replaced bindings, else "Move".
    const char* takeLabel(const Bindings& bindings) const;

private:
    Step step_ = Step::Idle;
    Change change_;
};

} // namespace fe10::input
