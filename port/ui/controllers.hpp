#pragma once

#include "fe10/bindings.hpp"

#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_scancode.h>

#include <array>
#include <string>
#include <vector>

namespace fe10::ui {

// The launcher's bindings screen: the controllers, then one row per action with its keyboard
// and controller bindings. Every change applies at once.
class Controllers {
    struct Device {
        SDL_JoystickID id;
        std::string profile, name;
        SDL_GamepadType type;
        bool operator==(const Device&) const = default;
    };

    std::vector<Device> devices;
    SDL_JoystickID viewed = 0; // The controller whose bindings are shown; 0 without one.
    fe10::input::Column side = fe10::input::Column::Keyboard;
    fe10::input::Rebinding rebinding;
    bool resettingAll = false; // Asking before Reset all.
    std::string lastRow;       // Focused again after a change.
    uint64_t deadline = 0;
    std::array<bool, SDL_GAMEPAD_AXIS_COUNT> armed{};
    std::string message;
    fe10::input::Bindings bindings; // As the viewed controller sees them.

    const Device* find(SDL_JoystickID id) const;
    const Device* assigned() const;
    void show(); // Keeps `viewed` on a connected controller and reads its bindings.
    std::string bindingLabel(int action, fe10::input::Column column) const;
    std::string listHtml() const;
    std::string questionHtml() const;
    bool save(fe10::input::SettingEntries entries);
    void commit(fe10::input::SettingEntries entries);
    void listen(fe10::input::CaptureMode mode);
    bool listeningPad(SDL_JoystickID id) const;
    void finishCapture(const fe10::input::In& in);

public:
    bool refresh();
    void open();
    bool isCapturing() const { return rebinding.step() == fe10::input::Rebinding::Step::Listen; }
    bool capturingKeys() const { return isCapturing() && rebinding.column() == fe10::input::Column::Keyboard; }
    // A question or a capture is open; Back closes it first.
    bool modal() const { return resettingAll || rebinding.step() != fe10::input::Rebinding::Step::Idle; }
    bool confirming() const { return resettingAll; }
    void cancelCapture();
    bool captureButton(SDL_JoystickID id, SDL_GamepadButton button);
    bool captureAxis(SDL_JoystickID id, SDL_GamepadAxis axis, float value);
    bool captureKey(SDL_Scancode key);
    bool captureMouse(int button);
    bool captureWheel(int direction); // +1 up, -1 down.

    fe10::input::Column column() const { return side; }
    // True when it changed. Without a controller only the keyboard column exists.
    bool setColumn(fe10::input::Column column);

    std::string status() const;
    std::string footerStatus() const; // The name of the controller in use, or empty.
    std::string html() const;
    std::string notice() const;
    std::string focusId() const;
    void action(const std::string& id);
    bool back();

    // What the bottom line names: a key or button, and what it does.
    struct Shortcut {
        std::string key, label;
        bool operator==(const Shortcut&) const = default;
    };
    // Tabs in Settings, Select, and Back last.
    static std::vector<Shortcut> shortcuts(SDL_JoystickID id, bool settings, bool mouse = false);
};

} // namespace fe10::ui
