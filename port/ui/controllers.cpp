#include "controllers.hpp"
#include "ui_markup.hpp"
#include "fe10/input_bindings.hpp"

#include <RmlUi/Core/StringUtilities.h>
#include <SDL3/SDL_mouse.h>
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

void Controllers::show() {
    if (!find(viewed)) {
        const Device* port = assigned();
        viewed = port ? port->id : devices.empty() ? 0 : devices.front().id;
    }
    const Device* device = find(viewed);
    bindings.load(device ? device->profile : "");
    if (!device) side = Column::Keyboard;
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
    if (current != devices) {
        devices = std::move(current);
        if (viewed && !find(viewed)) {
            cancelCapture();
            message = "Controller disconnected.";
        }
        show();
        return true;
    }
    if (isCapturing() && SDL_GetTicks() >= deadline) {
        cancelCapture();
        return true;
    }
    return false;
}

void Controllers::open() {
    viewed = 0;
    lastRow.clear();
    cancelCapture();
    refresh();
    show();
    side = devices.empty() ? Column::Keyboard : Column::Controller;
}

bool Controllers::setColumn(Column column) {
    if (!find(viewed)) column = Column::Keyboard;
    if (column == side) return false;
    side = column;
    return true;
}

bool Controllers::save(SettingEntries entries) {
    SettingEntries previous;
    for (const SettingEntry& entry : entries) previous.push_back({entry.key, fe10_setting(entry.key.c_str(), "")});
    Bindings::write(entries);
    const bool saved = fe10_settings_save() != 0;
    if (saved) {
        message = "Saved.";
    } else {
        Bindings::write(previous);
        message = "Could not save settings.ini. Check folder permissions and try again.";
    }
    bindings.load(bindings.profile());
    return saved;
}

// A binding does nothing while custom bindings are off, so recording one turns them on.
void Controllers::commit(SettingEntries entries) {
    const bool off = !fe10_setting_bool("input.layer", 1);
    if (off) entries.push_back({"input.layer", "on"});
    if (save(std::move(entries)) && off) message = "Saved. Custom bindings turned on.";
}

void Controllers::finishCapture(const In& in) {
    const SettingEntries entries = rebinding.receive(bindings, in);
    if (!entries.empty()) commit(entries);
}

void Controllers::listen(CaptureMode mode) {
    rebinding.listen(mode);
    deadline = SDL_GetTicks() + kCaptureTimeoutMs;
    auto* pad = SDL_GetGamepadFromID(viewed);
    for (int axis = 0; axis < SDL_GAMEPAD_AXIS_COUNT; ++axis)
        armed[axis] = pad && std::abs(static_cast<int>(
            SDL_GetGamepadAxis(pad, static_cast<SDL_GamepadAxis>(axis)))) < 9800;
}

void Controllers::cancelCapture() {
    rebinding.cancel();
    resettingAll = false;
    message.clear();
}

bool Controllers::listeningPad(SDL_JoystickID id) const {
    return isCapturing() && rebinding.column() == Column::Controller && id == viewed;
}

bool Controllers::captureButton(SDL_JoystickID id, SDL_GamepadButton button) {
    if (!listeningPad(id)) return false;
    auto* pad = SDL_GetGamepadFromID(id);
    const In in{In::PadBtn, bindingButton(pad, button, padByLabel())};
    if (inName(in) == "?") return false;
    finishCapture(in);
    return true;
}

bool Controllers::captureAxis(SDL_JoystickID id, SDL_GamepadAxis axis, float value) {
    if (!listeningPad(id) || axis < 0 || axis >= SDL_GAMEPAD_AXIS_COUNT) return false;
    if (std::abs(value) < 0.30f) armed[axis] = true;
    if (!armed[axis] || std::abs(value) < 0.65f) return false;
    const bool trigger = axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
    finishCapture({In::PadAxis, axis, trigger ? 0 : (value > 0 ? 1 : -1)});
    return true;
}

bool Controllers::captureKey(SDL_Scancode key) {
    if (!capturingKeys()) return false;
    const In in{In::Key, key};
    // settings.ini lists bindings by name, separated by commas.
    const std::string name = inName(in);
    if (name.empty() || name.find(',') != std::string::npos) return false;
    finishCapture(in);
    return true;
}

bool Controllers::captureMouse(int button) {
    if (!capturingKeys() || button < SDL_BUTTON_LEFT || button > SDL_BUTTON_X2) return false;
    finishCapture({In::MouseBtn, button});
    return true;
}

bool Controllers::captureWheel(int direction) {
    if (!capturingKeys()) return false;
    finishCapture({In::Wheel, direction > 0 ? 1 : -1});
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

std::string Controllers::bindingLabel(int action, Column column) const {
    const bool byLabel = padByLabel();
    auto* pad = find(viewed) ? SDL_GetGamepadFromID(viewed) : nullptr;
    std::string label;
    for (const Chord& chord : bindings.list(action, column)) {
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

std::string Controllers::questionHtml() const {
    if (resettingAll) {
        const std::string own = bindings.customized() ? " This controller's own bindings are removed." : "";
        return confirmationMarkup("Set every key and button back to its default?" + own,
                                  "reset-all-confirm", "Reset all");
    }
    const int action = rebinding.action();
    const bool keys = rebinding.column() == Column::Keyboard;
    std::string html = "<p>" + EncodeRml(kActs[action].label) + (keys ? " · Keyboard and mouse · " : " · Controller · ") +
                       EncodeRml(bindingLabel(action, rebinding.column())) + "</p>";
    if (rebinding.step() == Rebinding::Step::Choose) {
        html += row("capture-replace", "Replace") + row("capture-add", "Add alternative") +
                row("capture-reset", !keys && bindings.customized() ? "Use the shared binding" : "Reset to default");
    } else if (rebinding.step() == Rebinding::Step::Conflict) {
        html += row("conflict-take", rebinding.takeLabel(bindings)) + row("conflict-keep", "Keep both");
    }
    return html;
}

std::string Controllers::listHtml() const {
    const Device* device = find(viewed);
    std::string html;
    if (!device) {
        html += "<p>No controller connected. Keyboard and mouse bindings are below.</p>";
    } else {
        const bool automatic = !*fe10_setting(port1Key, "");
        const Device* port = assigned();
        html += row("controller-auto", "Automatic assignment", automatic ? "Active" : "");
        for (const auto& other : devices) {
            std::string state = port && port->id == other.id ? "Port 1" : "";
            if (devices.size() > 1 && other.id == viewed) state += state.empty() ? "Shown" : " · Shown";
            html += row("device-" + std::to_string(other.id), other.name, state);
        }
        if (automatic || !port || port->id != viewed) html += row("controller-assign", "Assign to Port 1");
        html += row("controller-custom",
                    bindings.customized() ? "Use shared bindings" : "Customize for this controller");
    }

    std::string header = "<span class='binding-action'>Action</span><span class='binding-cell'>Keyboard and mouse</span>";
    if (device) header += std::string("<span class='binding-cell'>Controller") +
                          (bindings.customized() ? " (* own)" : "") + "</span>";
    html += "<div class='binding-header'>" + header + "</div>";
    for (int action = 0; action < FE10_ACT_COUNT; ++action) {
        std::string cells = "<span class='binding-action'>" + EncodeRml(kActs[action].label) +
                            "</span><span class='binding-cell cell-key' data-direction='-1'>" +
                            EncodeRml(bindingLabel(action, Column::Keyboard)) + "</span>";
        if (device)
            cells += "<span class='binding-cell cell-pad' data-direction='1'>" +
                     EncodeRml((bindings.differs(action) ? "* " : "") + bindingLabel(action, Column::Controller)) +
                     "</span>";
        html += buttonMarkup("bind-" + std::to_string(action), "manager-button binding-row", cells,
                             {.help = kActs[action].hint});
    }
    return html + row("reset-all", "Reset all bindings");
}

std::string Controllers::html() const {
    return modal() ? questionHtml() : listHtml();
}

std::string Controllers::notice() const {
    const std::string action = kActs[rebinding.action()].label;
    switch (rebinding.step()) {
    case Rebinding::Step::Choose: return "Replace the binding of " + action + ", add an alternative or reset it?";
    case Rebinding::Step::Conflict: return rebinding.question(bindings);
    case Rebinding::Step::Listen: {
        const std::string verb = rebinding.mode() == CaptureMode::Add ? " to add to " : " to bind ";
        if (capturingKeys()) return "Press a key or mouse button, or turn the wheel," + verb + action + ".";
        const auto* device = find(viewed);
        return "Press a button, move a stick or pull a trigger on " +
               (device ? device->name : std::string("the selected controller")) + verb + action +
               (bindings.customized() ? " for this controller." : " in the shared bindings.");
    }
    case Rebinding::Step::Idle: break;
    }
    std::string text = status();
    if (!message.empty()) text += " · " + message;
    else if (!fe10_setting_bool("input.layer", 1)) text += " · Custom bindings are off.";
    return text;
}

std::string Controllers::focusId() const {
    if (resettingAll) return "reset-all-confirm";
    if (rebinding.step() == Rebinding::Step::Choose) return "capture-replace";
    if (rebinding.step() == Rebinding::Step::Conflict) return "conflict-take";
    return lastRow;
}

void Controllers::action(const std::string& id) {
    message.clear();
    if (id.starts_with("bind-")) {
        lastRow = id;
        rebinding.choose(std::stoi(id.substr(5)), side);
    } else if (id == "capture-replace") {
        listen(CaptureMode::Replace);
    } else if (id == "capture-add") {
        listen(CaptureMode::Add);
    } else if (id == "capture-reset") {
        const SettingEntries entries = bindings.reset(rebinding.action(), rebinding.column());
        rebinding.cancel();
        save(entries);
    } else if (id.starts_with("conflict-")) {
        commit(rebinding.resolve(bindings, id == "conflict-take"));
    } else if (id == "reset-all") {
        lastRow = id;
        resettingAll = true;
    } else if (id == "reset-all-confirm") {
        resettingAll = false;
        save(bindings.resetAll());
    } else if (id == "controller-auto") {
        lastRow = id;
        save({{port1Key, ""}});
    } else if (id.starts_with("device-")) {
        lastRow = id;
        viewed = static_cast<SDL_JoystickID>(std::stoul(id.substr(7)));
        show();
    } else if (const auto* device = find(viewed)) {
        lastRow = id;
        if (id == "controller-assign") save({{port1Key, device->profile}});
        else if (id == "controller-custom")
            save(bindings.customized() ? bindings.useShared() : bindings.customize());
    }
}

bool Controllers::back() {
    if (!modal()) return false;
    cancelCapture();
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
