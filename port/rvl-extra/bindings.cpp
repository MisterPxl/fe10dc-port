#include "fe10/bindings.hpp"

namespace fe10::input {

void Bindings::load(const std::string& profile) {
    profile_ = profile;
    for (int action = 0; action < FE10_ACT_COUNT; ++action) {
        const std::string keyboard = fe10_setting(settingKey(action, 0).c_str(), kActs[action].defKeys);
        lists_[action][0] = parseList(keyboard);
        lists_[action][1] = parseList(padBinding(profile, action));
        custom_[action] = !profile.empty() && *fe10_setting(profileKey(profile, action).c_str(), "");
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

bool Bindings::custom(int action) const {
    return custom_[action];
}

bool Bindings::accepts(Column column, const In& in) {
    const bool pad = in.kind == In::PadBtn || in.kind == In::PadAxis;
    return pad == (column == Column::Controller);
}

SettingEntries Bindings::capture(int action, Column column, const In& in) const {
    const bool own = column == Column::Controller && custom(action);
    const std::string key = own ? profileKey(profile_, action) : settingKey(action, static_cast<int>(column));
    return {{key, listName({Chord{in}})}};
}

SettingEntries Bindings::customize(int action, const In& in) const {
    return {{profileKey(profile_, action), listName({Chord{in}})}};
}

SettingEntries Bindings::reset(int action, Column column) const {
    const bool controller = column == Column::Controller;
    const char* defaults = controller ? kActs[action].defPad : kActs[action].defKeys;
    SettingEntries entries{{settingKey(action, static_cast<int>(column)), listName(parseList(defaults))}};
    if (controller && custom(action)) entries.push_back({profileKey(profile_, action), ""});
    return entries;
}

SettingEntries Bindings::resetAll() const {
    SettingEntries entries;
    for (int action = 0; action < FE10_ACT_COUNT; ++action)
        for (const Column column : {Column::Keyboard, Column::Controller})
            for (SettingEntry& entry : reset(action, column)) entries.push_back(std::move(entry));
    return entries;
}

SettingEntries Bindings::useShared() const {
    SettingEntries entries;
    for (int action = 0; action < FE10_ACT_COUNT; ++action)
        if (custom(action)) entries.push_back({profileKey(profile_, action), ""});
    return entries;
}

void Bindings::write(const SettingEntries& entries) {
    for (const SettingEntry& entry : entries) fe10_setting_set(entry.key.c_str(), entry.value.c_str());
}

} // namespace fe10::input
