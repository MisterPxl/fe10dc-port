#include "fe10/bindings.hpp"

namespace fe10::input {
namespace {
// Set by customize(), so a profile stays customized before its first own entry.
std::string customizedKey(const std::string& profile) {
    return "controller." + profile + ".customized";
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

SettingEntries Bindings::capture(int action, Column column, const In& in) const {
    const bool own = column == Column::Controller && customized_;
    const std::string key = own ? profileKey(profile_, action) : settingKey(action, static_cast<int>(column));
    return {{key, listName({Chord{in}})}};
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

} // namespace fe10::input
