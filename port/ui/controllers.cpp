#include "controllers.hpp"
#include "ui_markup.hpp"
#include "fe10/input_bindings.hpp"

#include <RmlUi/Core/StringUtilities.h>
#include <SDL3/SDL_timer.h>

#include <algorithm>
#include <cmath>

namespace fe10::ui {
namespace {
using namespace fe10::input;
using Rml::StringUtilities::EncodeRml;

std::string buttonGlyph(SDL_Gamepad* pad, SDL_GamepadButton button) {
    if (!pad) return inLabel({In::PadBtn, button});
    switch (SDL_GetGamepadButtonLabel(pad, button)) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: return "A";
    case SDL_GAMEPAD_BUTTON_LABEL_B: return "B";
    case SDL_GAMEPAD_BUTTON_LABEL_X: return "X";
    case SDL_GAMEPAD_BUTTON_LABEL_Y: return "Y";
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS: return "×";
    case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: return "○";
    case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: return "□";
    case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: return "△";
    default: break;
    }
    const auto type = SDL_GetGamepadType(pad);
    const bool playstation = type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 ||
                             type == SDL_GAMEPAD_TYPE_PS5;
    const bool switchPad = type >= SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO &&
                           type <= SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
    switch (button) {
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return playstation ? "L1" : switchPad ? "L" : "LB";
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return playstation ? "R1" : switchPad ? "R" : "RB";
    case SDL_GAMEPAD_BUTTON_START: return playstation ? "Options" : switchPad ? "+" : "Menu";
    case SDL_GAMEPAD_BUTTON_BACK: return playstation ? "Share" : switchPad ? "−" : "View";
    case SDL_GAMEPAD_BUTTON_GUIDE: return playstation ? "PS" : switchPad ? "Home" : "Guide";
    default: return inLabel({In::PadBtn, button});
    }
}

// Convert the logical binding back to the physical button bearing its glyph.
std::string mappedGlyph(SDL_Gamepad* pad, SDL_GamepadButton button, bool byLabel) {
    if (button >= SDL_GAMEPAD_BUTTON_SOUTH && button <= SDL_GAMEPAD_BUTTON_NORTH) {
        for (int pos = SDL_GAMEPAD_BUTTON_SOUTH; pos <= SDL_GAMEPAD_BUTTON_NORTH; ++pos) {
            const auto physical = static_cast<SDL_GamepadButton>(pos);
            if (bindingButton(pad, physical, byLabel) == button) return buttonGlyph(pad, physical);
        }
    }
    return buttonGlyph(pad, button);
}

std::string axisGlyph(SDL_Gamepad* pad, const In& in) {
    if (in.code != SDL_GAMEPAD_AXIS_LEFT_TRIGGER && in.code != SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
        return inLabel(in);
    const bool left = in.code == SDL_GAMEPAD_AXIS_LEFT_TRIGGER;
    switch (pad ? SDL_GetGamepadType(pad) : SDL_GAMEPAD_TYPE_UNKNOWN) {
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4:
    case SDL_GAMEPAD_TYPE_PS5: return left ? "L2" : "R2";
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR: return left ? "ZL" : "ZR";
    default: return left ? "LT" : "RT";
    }
}

std::string row(const std::string& id, const std::string& label, const std::string& value = {}) {
    return buttonMarkup(id, "manager-button controller-row", "<span>" + EncodeRml(label) +
        "</span><span class='controller-value'>" + EncodeRml(value) + "</span>");
}

} // namespace

const Controllers::Device* Controllers::find(SDL_JoystickID id) const {
    const auto it = std::find_if(devices.begin(), devices.end(), [id](const Device& device) { return device.id == id; });
    return it == devices.end() ? nullptr : &*it;
}

const Controllers::Device* Controllers::assigned() const {
    const std::string choice = fe10_setting(port1Key, "");
    for (const auto& device : devices)
        if (choice.empty() || choice == device.profile) return &device;
    return nullptr;
}

bool Controllers::refresh() {
    int count = 0;
    auto* ids = SDL_GetGamepads(&count);
    std::vector<Device> current;
    for (int i = 0; ids && i < count; ++i) {
        auto* pad = SDL_GetGamepadFromID(ids[i]);
        if (!pad) continue; // Aurora has to accept and open the device first.
        const char* name = SDL_GetGamepadNameForID(ids[i]);
        current.push_back({ids[i], profileId(ids[i], pad), name ? name : "Controller", SDL_GetGamepadType(pad)});
    }
    SDL_free(ids);
    std::sort(current.begin(), current.end(), [](const Device& a, const Device& b) { return a.id < b.id; });
    const bool changed = current != devices;
    devices = std::move(current);
    if (editing && !find(editing)) {
        editing = 0;
        capturing = lastAction = -1;
        message = "Controller disconnected.";
    } else if (isCapturing() && SDL_GetTicks() >= deadline) {
        cancelCapture();
        return true;
    }
    return changed;
}

void Controllers::open() {
    editing = 0;
    capturing = lastAction = -1;
    message.clear();
    refresh();
}

void Controllers::save(const std::vector<std::pair<std::string, std::string>>& entries) {
    std::vector<std::string> previous;
    for (const auto& [key, value] : entries) {
        previous.emplace_back(fe10_setting(key.c_str(), ""));
        fe10_setting_set(key.c_str(), value.c_str());
    }
    if (fe10_settings_save()) {
        message = "Saved.";
        return;
    }
    for (size_t i = 0; i < entries.size(); ++i)
        fe10_setting_set(entries[i].first.c_str(), previous[i].c_str());
    message = "Could not save settings.ini. Check folder permissions and try again.";
}

void Controllers::finishCapture(const std::string& value) {
    if (const auto* device = find(editing))
        save({{profileKey(device->profile, capturing), value}, {"input.layer", "on"}});
    capturing = -1;
}

void Controllers::cancelCapture() {
    capturing = -1;
    message.clear();
}

bool Controllers::captureButton(SDL_JoystickID id, SDL_GamepadButton button) {
    if (id != editing || !isCapturing()) return false;
    auto* pad = SDL_GetGamepadFromID(id);
    const auto value = inName({In::PadBtn, bindingButton(pad, button, padByLabel())});
    if (value == "?") return false;
    finishCapture(value);
    return true;
}

bool Controllers::captureAxis(SDL_JoystickID id, SDL_GamepadAxis axis, float value) {
    if (id != editing || !isCapturing() || axis < 0 || axis >= SDL_GAMEPAD_AXIS_COUNT) return false;
    if (std::abs(value) < 0.30f) armed[axis] = true;
    if (!armed[axis] || std::abs(value) < 0.65f) return false;
    const bool trigger = axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
    finishCapture(inName({In::PadAxis, axis, trigger ? 0 : (value > 0 ? 1 : -1)}));
    return true;
}

std::string Controllers::status() const {
    if (const auto* device = assigned()) return "Port 1 · " + device->name;
    if (*fe10_setting(port1Key, "")) return "Port 1 · Assigned controller disconnected";
    return "Port 1 · No controller connected";
}

std::string Controllers::footerStatus() const {
    if (const auto* device = assigned()) return "Controller: " + device->name;
    return {};
}

std::string Controllers::bindingLabel(const Device& device, int action) const {
    const auto bindings = parseList(padBinding(device.profile, action));
    const bool byLabel = padByLabel();
    auto* pad = SDL_GetGamepadFromID(device.id);
    std::string label;
    for (const auto& chord : bindings) {
        if (!label.empty()) label += " / ";
        bool first = true;
        for (const auto& in : chord) {
            if (!first) label += " + ";
            first = false;
            if (in.kind == In::PadBtn) label += mappedGlyph(pad, static_cast<SDL_GamepadButton>(in.code), byLabel);
            else if (in.kind == In::PadAxis) label += axisGlyph(pad, in);
            else label += inLabel(in);
        }
    }
    return label.empty() ? "Unbound" : label;
}

std::string Controllers::html() const {
    if (const auto* device = find(editing)) {
        if (isCapturing()) return "<p>Current binding · " + EncodeRml(bindingLabel(*device, capturing)) + "</p>";
        const auto* active = assigned();
        std::string html = "<p>" + EncodeRml(device->name) + "</p>";
        if (!active || active->id != editing || !*fe10_setting(port1Key, ""))
            html += row("controller-assign", "Assign to Port 1");
        html += row("controller-reset", "Restore shared bindings");
        for (int action = 0; action < FE10_ACT_COUNT; ++action)
            html += row("bind-" + std::to_string(action), kActs[action].label, bindingLabel(*device, action));
        return html;
    }
    const bool automatic = !*fe10_setting(port1Key, "");
    const auto* active = assigned();
    std::string html = row("controller-auto", "Automatic assignment", automatic ? "Active" : "");
    for (const auto& device : devices) {
        html += row("device-" + std::to_string(device.id), device.name,
                    active && active->id == device.id ? "Port 1" : "Configure");
    }
    return html;
}

std::string Controllers::notice() const {
    if (isCapturing()) {
        const auto* device = find(editing);
        return "Press a button, move a stick or pull a trigger on " +
               (device ? device->name : std::string("the selected controller")) +
               " to bind " + kActs[capturing].label + ".";
    }
    return message.empty() ? status() : status() + " · " + message;
}

std::string Controllers::focusId() const {
    return lastAction >= 0 ? "bind-" + std::to_string(lastAction) : "";
}

void Controllers::action(const std::string& id) {
    message.clear();
    if (id == "controller-auto") {
        save({{port1Key, ""}});
    } else if (id.starts_with("device-")) {
        editing = static_cast<SDL_JoystickID>(std::stoul(id.substr(7)));
        lastAction = -1;
    } else if (const auto* device = find(editing)) {
        if (id == "controller-assign") {
            save({{port1Key, device->profile}, {"input.layer", "on"}});
        } else if (id == "controller-reset") {
            std::vector<std::pair<std::string, std::string>> entries;
            for (int action = 0; action < FE10_ACT_COUNT; ++action)
                entries.emplace_back(profileKey(device->profile, action), "");
            save(entries);
        } else if (id.starts_with("bind-")) {
            capturing = lastAction = std::stoi(id.substr(5));
            deadline = SDL_GetTicks() + 10000;
            auto* pad = SDL_GetGamepadFromID(editing);
            for (int axis = 0; axis < SDL_GAMEPAD_AXIS_COUNT; ++axis)
                armed[axis] = pad && std::abs(static_cast<int>(
                    SDL_GetGamepadAxis(pad, static_cast<SDL_GamepadAxis>(axis)))) < 9800;
        }
    }
}

bool Controllers::back() {
    if (isCapturing()) cancelCapture();
    else if (editing) open();
    else return false;
    return true;
}

std::string Controllers::shortcuts(SDL_JoystickID id, bool settings, bool mouse) {
    if (auto* pad = id ? SDL_GetGamepadFromID(id) : nullptr) {
        const bool byLabel = padByLabel();
        const auto confirm = mappedGlyph(pad, SDL_GAMEPAD_BUTTON_SOUTH, byLabel);
        const auto cancel = mappedGlyph(pad, SDL_GAMEPAD_BUTTON_EAST, byLabel);
        const std::string tabs = settings
            ? buttonGlyph(pad, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) + " / " +
              buttonGlyph(pad, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) + " Tabs · "
            : "";
        return tabs + confirm + " Select · " + cancel + " Back";
    }
    if (mouse) return "Click Select · Esc Back";
    return settings ? "Tab Switch tabs · Left / Right Change · Esc Back" : "Enter Select · Esc Back";
}

} // namespace fe10::ui
