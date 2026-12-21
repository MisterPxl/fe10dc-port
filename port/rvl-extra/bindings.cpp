#include "fe10/bindings.hpp"

#include <algorithm>

namespace fe10::input {
namespace {
// Set by customize(), so a profile stays customized before its first own entry.
std::string customizedKey(const std::string& profile) {
    return "controller." + profile + ".customized";
}

bool contains(const std::vector<Chord>& list, const Chord& chord) {
    return std::find(list.begin(), list.end(), chord) != list.end();
}

std::vector<Chord> without(std::vector<Chord> list, const Chord& chord) {
    std::erase(list, chord);
    return list;
}
} // namespace

void Bindings::load(const std::string& profile) {
    profile_ = profile;
    customized_ = !profile.empty() && std::string(fe10_setting(customizedKey(profile).c_str(), "")) == "on";
    for (int action = 0; action < FE10_ACT_COUNT; ++action) {
        const std::string keyboard = fe10_setting(settingKey(action, 0).c_str(), kActs[action].defKeys);
        lists_[action][0] = parseList(keyboard);
        lists_[action][1] = parseList(padBinding(profile, action));
        custom_[action] = !profile.empty() && *fe10_setting(profileKey(profile, action).c_str(), "");
        differs_[action] = custom_[action] &&
            listName(lists_[action][1]) != listName(parseList(padBinding("", action)));
        // Entries written before the switch existed customize the profile too.
        customized_ = customized_ || custom_[action];
    }
}

const std::vector<Chord>& Bindings::list(int action, Column column) const {
    return lists_[action][static_cast<int>(column)];
}

std::string Bindings::text(int action, Column column) const {
    std::string result;
    for (const Chord& chord : list(action, column)) result += (result.empty() ? "" : ", ") + chordName(chord, true);
    return result;
}

bool Bindings::accepts(Column column, const In& in) {
    const bool pad = in.kind == In::PadBtn || in.kind == In::PadAxis;
    return pad == (column == Column::Controller);
}

std::vector<int> Bindings::conflicts(const Change& change) const {
    std::vector<int> result;
    const Chord chord{change.in};
    if (contains(list(change.action, change.column), chord)) return result;
    for (int action = 0; action < FE10_ACT_COUNT; ++action)
        if (action != change.action && contains(list(action, change.column), chord)) result.push_back(action);
    return result;
}

std::vector<Chord> Bindings::replaced(const Change& change) const {
    if (change.mode == CaptureMode::Add) return {};
    return without(list(change.action, change.column), Chord{change.in});
}

SettingEntries Bindings::capture(const Change& change, bool takeFromOthers) const {
    const Chord chord{change.in};
    const bool own = change.column == Column::Controller && customized_;
    const auto entry = [&](int action, const std::vector<Chord>& binding) {
        const std::string key = own ? profileKey(profile_, action)
                                    : settingKey(action, static_cast<int>(change.column));
        // An empty value would inherit the shared binding; "none" reads back as unbound.
        return SettingEntry{key, binding.empty() ? "none" : listName(binding)};
    };

    std::vector<Chord> binding;
    if (change.mode == CaptureMode::Add) binding = list(change.action, change.column);
    if (!contains(binding, chord)) binding.push_back(chord);
    SettingEntries entries{entry(change.action, binding)};
    if (!takeFromOthers) return entries;

    const std::vector<Chord> freed = replaced(change);
    for (const int other : conflicts(change)) {
        std::vector<Chord> rest = without(list(other, change.column), chord);
        for (const Chord& given : freed)
            if (!contains(rest, given)) rest.push_back(given);
        entries.push_back(entry(other, rest));
    }
    return entries;
}

SettingEntries Bindings::reset(int action, Column column) const {
    const bool controller = column == Column::Controller;
    if (controller && customized_) {
        if (!custom_[action]) return {};
        return {{profileKey(profile_, action), ""}};
    }
    const char* defaults = controller ? kActs[action].defPad : kActs[action].defKeys;
    return {{settingKey(action, static_cast<int>(column)), listName(parseList(defaults))}};
}

SettingEntries Bindings::resetAll() const {
    SettingEntries entries = useShared();
    for (int action = 0; action < FE10_ACT_COUNT; ++action) {
        entries.push_back({settingKey(action, 0), listName(parseList(kActs[action].defKeys))});
        entries.push_back({settingKey(action, 1), listName(parseList(kActs[action].defPad))});
    }
    return entries;
}

SettingEntries Bindings::customize() const {
    if (profile_.empty()) return {};
    return {{customizedKey(profile_), "on"}};
}

SettingEntries Bindings::useShared() const {
    SettingEntries entries;
    if (!customized_) return entries;
    entries.push_back({customizedKey(profile_), ""});
    for (int action = 0; action < FE10_ACT_COUNT; ++action)
        if (custom_[action]) entries.push_back({profileKey(profile_, action), ""});
    return entries;
}

void Bindings::write(const SettingEntries& entries) {
    for (const SettingEntry& entry : entries) fe10_setting_set(entry.key.c_str(), entry.value.c_str());
}

void Rebinding::choose(int action, Column column) {
    change_ = {action, column};
    step_ = Step::Choose;
}

void Rebinding::listen(CaptureMode mode) {
    change_.mode = mode;
    step_ = Step::Listen;
}

SettingEntries Rebinding::receive(const Bindings& bindings, const In& in) {
    change_.in = in;
    if (!bindings.conflicts(change_).empty()) {
        step_ = Step::Conflict;
        return {};
    }
    step_ = Step::Idle;
    return bindings.capture(change_);
}

SettingEntries Rebinding::resolve(const Bindings& bindings, bool takeFromOthers) {
    step_ = Step::Idle;
    return bindings.capture(change_, takeFromOthers);
}

std::string Rebinding::question(const Bindings& bindings) const {
    std::string used;
    for (const int action : bindings.conflicts(change_))
        used += (used.empty() ? "" : ", ") + std::string(kActs[action].label);
    return "Already used by " + used + ".";
}

const char* Rebinding::takeLabel(const Bindings& bindings) const {
    return bindings.replaced(change_).empty() ? "Move" : "Swap";
}

} // namespace fe10::input
