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
        lastAction = -1;
        rebinding.cancel();
        message = "Controller disconnected.";
    } else if (isCapturing() && SDL_GetTicks() >= deadline) {
        cancelCapture();
        return true;
    }
    return changed;
}

void Controllers::open() {
    editing = 0;
    lastAction = -1;
    rebinding.cancel();
    message.clear();
    refresh();
}

void Controllers::save(SettingEntries entries) {
    SettingEntries previous;
    for (const SettingEntry& entry : entries) previous.push_back({entry.key, fe10_setting(entry.key.c_str(), "")});
    Bindings::write(entries);
    if (fe10_settings_save()) {
        message = "Saved.";
    } else {
        Bindings::write(previous);
        message = "Could not save settings.ini. Check folder permissions and try again.";
    }
    bindings.load(bindings.profile());
}

void Controllers::commit(SettingEntries entries) {
    entries.push_back({"input.layer", "on"});
    save(std::move(entries));
}

void Controllers::finishCapture(const In& in) {
    if (!find(editing)) {
        rebinding.cancel();
        return;
    }
    const SettingEntries entries = rebinding.receive(bindings, in);
    if (!entries.empty()) commit(entries);
}

void Controllers::listen(CaptureMode mode) {
    rebinding.listen(mode);
    deadline = SDL_GetTicks() + 10000;
    auto* pad = SDL_GetGamepadFromID(editing);
    for (int axis = 0; axis < SDL_GAMEPAD_AXIS_COUNT; ++axis)
        armed[axis] = pad && std::abs(static_cast<int>(
            SDL_GetGamepadAxis(pad, static_cast<SDL_GamepadAxis>(axis)))) < 9800;
}

void Controllers::cancelCapture() {
    rebinding.cancel();
    message.clear();
}

bool Controllers::captureButton(SDL_JoystickID id, SDL_GamepadButton button) {
    if (id != editing || !isCapturing()) return false;
    auto* pad = SDL_GetGamepadFromID(id);
    const In in{In::PadBtn, bindingButton(pad, button, padByLabel())};
    if (inName(in) == "?") return false;
    finishCapture(in);
    return true;
}

bool Controllers::captureAxis(SDL_JoystickID id, SDL_GamepadAxis axis, float value) {
    if (id != editing || !isCapturing() || axis < 0 || axis >= SDL_GAMEPAD_AXIS_COUNT) return false;
    if (std::abs(value) < 0.30f) armed[axis] = true;
    if (!armed[axis] || std::abs(value) < 0.65f) return false;
    const bool trigger = axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
    finishCapture({In::PadAxis, axis, trigger ? 0 : (value > 0 ? 1 : -1)});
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
    const bool byLabel = padByLabel();
    auto* pad = SDL_GetGamepadFromID(device.id);
    std::string label;
    for (const Chord& chord : bindings.list(action, Column::Controller)) {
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
        if (modal()) {
            std::string html = "<p>" + EncodeRml(kActs[rebinding.action()].label) + " · " +
                               EncodeRml(bindingLabel(*device, rebinding.action())) + "</p>";
            if (rebinding.step() == Rebinding::Step::Choose)
                html += row("capture-replace", "Replace") + row("capture-add", "Add alternative");
            else if (rebinding.step() == Rebinding::Step::Conflict)
                html += row("conflict-take", rebinding.takeLabel(bindings)) + row("conflict-keep", "Keep both");
            return html;
        }
        const auto* active = assigned();
        std::string html = "<p>" + EncodeRml(device->name) + (bindings.customized()
            ? " · Own bindings (* differs from shared)" : " · Shared bindings") + "</p>";
        if (!active || active->id != editing || !*fe10_setting(port1Key, ""))
            html += row("controller-assign", "Assign to Port 1");
        html += row("controller-custom",
                    bindings.customized() ? "Use shared bindings" : "Customize for this controller");
        for (int action = 0; action < FE10_ACT_COUNT; ++action)
            html += row("bind-" + std::to_string(action), kActs[action].label,
                        (bindings.differs(action) ? "* " : "") + bindingLabel(*device, action));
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
    const std::string action = modal() ? kActs[rebinding.action()].label : "";
    switch (rebinding.step()) {
    case Rebinding::Step::Choose: return "Replace the binding of " + action + ", or add an alternative?";
    case Rebinding::Step::Conflict: return rebinding.question(bindings);
    case Rebinding::Step::Listen: {
        const auto* device = find(editing);
        return "Press a button, move a stick or pull a trigger on " +
               (device ? device->name : std::string("the selected controller")) +
               (rebinding.mode() == CaptureMode::Add ? " to add to " : " to bind ") + action +
               (bindings.customized() ? " for this controller." : " in the shared bindings.");
    }
    case Rebinding::Step::Idle: break;
    }
    return message.empty() ? status() : status() + " · " + message;
}

std::string Controllers::focusId() const {
    if (rebinding.step() == Rebinding::Step::Choose) return "capture-replace";
    if (rebinding.step() == Rebinding::Step::Conflict) return "conflict-take";
    return lastAction >= 0 ? "bind-" + std::to_string(lastAction) : "";
}

void Controllers::action(const std::string& id) {
    message.clear();
    if (id == "controller-auto") {
        save({{port1Key, ""}});
    } else if (id.starts_with("device-")) {
        editing = static_cast<SDL_JoystickID>(std::stoul(id.substr(7)));
        lastAction = -1;
        if (const auto* device = find(editing)) bindings.load(device->profile);
    } else if (const auto* device = find(editing)) {
        if (id == "controller-assign") {
            save({{port1Key, device->profile}, {"input.layer", "on"}});
        } else if (id == "controller-custom") {
            save(bindings.customized() ? bindings.useShared() : bindings.customize());
        } else if (id.starts_with("bind-")) {
            lastAction = std::stoi(id.substr(5));
            rebinding.choose(lastAction, Column::Controller);
        } else if (id == "capture-replace") {
            listen(CaptureMode::Replace);
        } else if (id == "capture-add") {
            listen(CaptureMode::Add);
        } else if (id.starts_with("conflict-")) {
            commit(rebinding.resolve(bindings, id == "conflict-take"));
        }
    }
}

bool Controllers::back() {
    if (modal()) cancelCapture();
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
