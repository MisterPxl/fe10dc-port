#pragma once

#include <SDL3/SDL_gamepad.h>

#include <array>
#include <string>
#include <utility>
#include <vector>

namespace fe10::ui {

class Controllers {
    struct Device {
        SDL_JoystickID id;
        std::string profile, name;
        SDL_GamepadType type;
        bool operator==(const Device&) const = default;
    };

    std::vector<Device> devices;
    SDL_JoystickID editing = 0;
    int capturing = -1;
    int lastAction = -1;
    uint64_t deadline = 0;
    std::array<bool, SDL_GAMEPAD_AXIS_COUNT> armed{};
    std::string message;

    const Device* find(SDL_JoystickID id) const;
    const Device* assigned() const;
    std::string bindingLabel(const Device& device, int action) const;
    void save(const std::vector<std::pair<std::string, std::string>>& entries);
    void finishCapture(const std::string& value);

public:
    bool refresh();
    void open();
    bool isCapturing() const { return capturing >= 0; }
    void cancelCapture();
    bool captureButton(SDL_JoystickID id, SDL_GamepadButton button);
    bool captureAxis(SDL_JoystickID id, SDL_GamepadAxis axis, float value);

    std::string status() const;
    std::string footerStatus() const; // Empty unless a controller is in use.
    std::string html() const;
    std::string notice() const;
    std::string focusId() const;
    void action(const std::string& id);
    bool back();

    static std::string shortcuts(SDL_JoystickID id, bool settings, bool mouse = false);
};

} // namespace fe10::ui
