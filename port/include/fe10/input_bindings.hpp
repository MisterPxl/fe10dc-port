#pragma once

#include "fe10/input.h"
#include "fe10/mods.h"

#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>

#include <cctype>
#include <cstring>
#include <string>
#include <vector>

namespace fe10::input {

/* ---------------- actions ---------------- */
struct ActionInfo {
    const char* id;
    const char* label;
    const char* defKeys; // WASD for the left hand, Return / Escape as in PC menus
    const char* defPad;
    const char* oldKeys; // the default keys before 2026-12-22 (settings.ini without layout = 2)
    const char* help;
    const char* hint = ""; // The console button, when the label is the action's role.
};
inline constexpr const char* kDirHelp = "Moves the cursor on the map and in menus.";
inline constexpr const char* kPanHelp = "Moves the camera on the map; in menus it moves the cursor.";
inline constexpr const char* kTurnHelp = "Turns and tilts the camera on the map.";
/* order = FE10_ACT_* in input.h */
inline constexpr ActionInfo kActs[FE10_ACT_COUNT] = {
    {"up", "Cursor up", "W", "dpup, lefty-", "Up, W", kDirHelp},
    {"down", "Cursor down", "S", "dpdown, lefty+", "Down, S", kDirHelp},
    {"left", "Cursor left", "A", "dpleft, leftx-", "Left, A", kDirHelp},
    {"right", "Cursor right", "D", "dpright, leftx+", "Right, D", kDirHelp},
    {"confirm", "Confirm", "X, Space, Return, Keypad Enter, Mouse Left", "south", "Space, Return, Mouse Left",
     "Selects units and menu entries, goes on in talks.", "Wii Remote 2"},
    {"cancel", "Cancel", "Z, Backspace, Escape, Mouse Right", "east", "Escape, Backspace, Mouse Right",
     "Closes menus and goes back. Held on the map: the cursor moves faster.", "Wii Remote 1"},
    {"wii_a", "Map menu", "M", "west", "Q", "Opens the map menu.", "Wii Remote A"},
    {"wii_b", "Danger zone", "V", "north", "E",
     "Tapped on the map: shows where enemies can attack. Held: the game's Wii B.", "Wii Remote B"},
    {"plus", "Start / skip", "P", "start", "P", "Skips scenes and movies; on the map it shows the conditions.",
     "Wii Remote +"},
    {"minus", "Wii -", "3", "back", "M", "The Wii Remote's - button. In the file menu it opens the mod menu."},
    {"home", "Wii Home", "H", "", "H", "The Wii Remote's Home button."},
    {"turbo", "Turbo", "Tab", "rightshoulder", "Tab", "Speeds the game up (page Speed)."},
    {"menu", "Mod menu", "F1", "guide, back+start", "F1", "Opens and closes the mod menu."},
    {"texflip", "HD textures on/off", "F2", "", "F2", "Switches between the original and the HD textures."},
    {"fullscreen", "Fullscreen", "F11", "", "F11", "Switches between fullscreen and window."},
    {"rewind", "Rewind", "R", "leftshoulder", "R", "Undoes your last actions on the map (page Rewind and Checkpoints)."},
    {"next_unit", "Next unit", "C", "righttrigger", "N", "Jumps to the next unit that can still act."},
    {"cam_left", "Turn camera left", "J", "rightx-", "J", kTurnHelp},
    {"cam_right", "Turn camera right", "L", "rightx+", "L", kTurnHelp},
    {"cam_up", "Tilt camera up", "I", "righty-", "I", kTurnHelp},
    {"cam_down", "Tilt camera down", "K", "righty+", "K", kTurnHelp},
    {"cam_mode", "Camera mode", "Q", "rightstick", "U", "Changes the camera's distance and angle on the map."},
    {"status", "Status / help", "E", "lefttrigger", "T",
     "Status screen of the unit under the cursor; help texts in menus."},
    {"pan_up", "Camera up", "Up", "", "", kPanHelp},
    {"pan_down", "Camera down", "Down", "", "", kPanHelp},
    {"pan_left", "Camera left", "Left", "", "", kPanHelp},
    {"pan_right", "Camera right", "Right", "", "", kPanHelp},
    {"checkpoint_save", "Save checkpoint", "F5", "", "F5", "Saves a checkpoint (page Rewind and Checkpoints)."},
    {"checkpoint_load", "Load checkpoint", "F9", "", "F9", "Loads the newest checkpoint at once, without asking."},
};
/* the order of every binding list: what is used most comes first */
inline constexpr int kOrder[] = {
    FE10_ACT_CONFIRM, FE10_ACT_CANCEL, FE10_ACT_NEXT_UNIT, FE10_ACT_STATUS, FE10_ACT_WII_A, FE10_ACT_WII_B,
    FE10_ACT_PLUS, FE10_ACT_CAM_MODE, FE10_ACT_UP, FE10_ACT_DOWN, FE10_ACT_LEFT, FE10_ACT_RIGHT,
    FE10_ACT_PAN_UP, FE10_ACT_PAN_DOWN, FE10_ACT_PAN_LEFT, FE10_ACT_PAN_RIGHT,
    FE10_ACT_CAM_LEFT, FE10_ACT_CAM_RIGHT, FE10_ACT_CAM_UP, FE10_ACT_CAM_DOWN,
    FE10_ACT_TURBO, FE10_ACT_REWIND, FE10_ACT_CHECKPOINT_SAVE, FE10_ACT_CHECKPOINT_LOAD, FE10_ACT_MENU, FE10_ACT_FULLSCREEN, FE10_ACT_TEXFLIP, FE10_ACT_MINUS, FE10_ACT_HOME};
static_assert(sizeof kOrder / sizeof kOrder[0] == FE10_ACT_COUNT, "every action has a row");
inline bool isPan(int action) { return action >= FE10_ACT_PAN_UP && action <= FE10_ACT_PAN_RIGHT; }
/* The console button, then what the action does. */
inline std::string actionHelp(int action) {
    const ActionInfo& info = kActs[action];
    return *info.hint ? std::string(info.hint) + ". " + info.help : info.help;
}

/* one physical input */
struct In {
    enum Kind : uint8_t { Key, MouseBtn, Wheel, PadBtn, PadAxis } kind = Key;
    int code = 0;   /* scancode / SDL_BUTTON_* / wheel dir (+1 up, -1 down) / button / axis */
    int dir = 0;    /* axes: +1, -1, 0 = trigger (positive only) */
    bool operator==(const In& o) const { return kind == o.kind && code == o.code && dir == o.dir; }
};
using Chord = std::vector<In>;   /* all held */
inline bool isKey(const Chord& c) { return c.size() == 1 && c[0].kind == In::Key; }

/* ---- names ---- */
struct NameMap { const char* name; int code; };
inline constexpr NameMap kPadBtn[] = {
    {"south", SDL_GAMEPAD_BUTTON_SOUTH}, {"east", SDL_GAMEPAD_BUTTON_EAST}, {"west", SDL_GAMEPAD_BUTTON_WEST},
    {"north", SDL_GAMEPAD_BUTTON_NORTH}, {"back", SDL_GAMEPAD_BUTTON_BACK}, {"guide", SDL_GAMEPAD_BUTTON_GUIDE},
    {"start", SDL_GAMEPAD_BUTTON_START}, {"leftstick", SDL_GAMEPAD_BUTTON_LEFT_STICK},
    {"rightstick", SDL_GAMEPAD_BUTTON_RIGHT_STICK}, {"leftshoulder", SDL_GAMEPAD_BUTTON_LEFT_SHOULDER},
    {"rightshoulder", SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER}, {"dpup", SDL_GAMEPAD_BUTTON_DPAD_UP},
    {"dpdown", SDL_GAMEPAD_BUTTON_DPAD_DOWN}, {"dpleft", SDL_GAMEPAD_BUTTON_DPAD_LEFT},
    {"dpright", SDL_GAMEPAD_BUTTON_DPAD_RIGHT}, {"misc1", SDL_GAMEPAD_BUTTON_MISC1},
    {"paddle1", SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1}, {"paddle2", SDL_GAMEPAD_BUTTON_LEFT_PADDLE1},
    {"paddle3", SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2}, {"paddle4", SDL_GAMEPAD_BUTTON_LEFT_PADDLE2},
    {"touchpad", SDL_GAMEPAD_BUTTON_TOUCHPAD},
};
/* labels for the menu: Xbox / PlayStation names */
inline constexpr NameMap kPadLabel[] = {
    {"A / Cross", SDL_GAMEPAD_BUTTON_SOUTH}, {"B / Circle", SDL_GAMEPAD_BUTTON_EAST},
    {"X / Square", SDL_GAMEPAD_BUTTON_WEST}, {"Y / Triangle", SDL_GAMEPAD_BUTTON_NORTH},
    {"View / Share", SDL_GAMEPAD_BUTTON_BACK}, {"Xbox / PS", SDL_GAMEPAD_BUTTON_GUIDE},
    {"Menu / Options", SDL_GAMEPAD_BUTTON_START}, {"L-Stick press", SDL_GAMEPAD_BUTTON_LEFT_STICK},
    {"R-Stick press", SDL_GAMEPAD_BUTTON_RIGHT_STICK}, {"LB / L1", SDL_GAMEPAD_BUTTON_LEFT_SHOULDER},
    {"RB / R1", SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER}, {"D-Pad Up", SDL_GAMEPAD_BUTTON_DPAD_UP},
    {"D-Pad Down", SDL_GAMEPAD_BUTTON_DPAD_DOWN}, {"D-Pad Left", SDL_GAMEPAD_BUTTON_DPAD_LEFT},
    {"D-Pad Right", SDL_GAMEPAD_BUTTON_DPAD_RIGHT},
};
inline constexpr NameMap kPadAxis[] = {
    {"leftx", SDL_GAMEPAD_AXIS_LEFTX}, {"lefty", SDL_GAMEPAD_AXIS_LEFTY}, {"rightx", SDL_GAMEPAD_AXIS_RIGHTX},
    {"righty", SDL_GAMEPAD_AXIS_RIGHTY}, {"lefttrigger", SDL_GAMEPAD_AXIS_LEFT_TRIGGER},
    {"righttrigger", SDL_GAMEPAD_AXIS_RIGHT_TRIGGER},
};

/* keys whose SDL name is a separator of the list or of settings.ini */
inline constexpr NameMap kKeyAlias[] = {
    {"Comma", SDL_SCANCODE_COMMA}, {"Semicolon", SDL_SCANCODE_SEMICOLON}, {"Keypad Comma", SDL_SCANCODE_KP_COMMA}};

/* What is printed on each key (loadKeyNames); empty until then. Keys are stored by position. */
inline std::string gKeyNames[SDL_SCANCODE_COUNT];
void loadKeyNames(); /* main thread: SDL's keymap */

inline std::string trim(std::string s) {
    size_t a = s.find_first_not_of(" \t"), b = s.find_last_not_of(" \t");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

inline bool parseIn(const std::string& t, In& in) {
    std::string s = trim(t);
    if (s.empty()) return false;
    std::string l = s;
    for (char& c : l) c = (char)tolower((unsigned char)c);
    if (l == "mouse left") return in = {In::MouseBtn, SDL_BUTTON_LEFT}, true;
    if (l == "mouse right") return in = {In::MouseBtn, SDL_BUTTON_RIGHT}, true;
    if (l == "mouse middle") return in = {In::MouseBtn, SDL_BUTTON_MIDDLE}, true;
    if (l == "mouse x1") return in = {In::MouseBtn, SDL_BUTTON_X1}, true;
    if (l == "mouse x2") return in = {In::MouseBtn, SDL_BUTTON_X2}, true;
    if (l == "wheel up") return in = {In::Wheel, 1}, true;
    if (l == "wheel down") return in = {In::Wheel, -1}, true;
    for (const NameMap& m : kPadBtn)
        if (l == m.name) return in = {In::PadBtn, m.code}, true;
    for (const NameMap& m : kPadAxis) {
        size_t n = strlen(m.name);
        if (l.compare(0, n, m.name) != 0) continue;
        if (l.size() == n) return in = {In::PadAxis, m.code, 0}, true;
        if (l.size() == n + 1 && (l[n] == '+' || l[n] == '-')) return in = {In::PadAxis, m.code, l[n] == '+' ? 1 : -1}, true;
    }
    for (const NameMap& m : kKeyAlias)
        if (SDL_strcasecmp(s.c_str(), m.name) == 0) return in = {In::Key, m.code}, true;
    SDL_Scancode sc = SDL_GetScancodeFromName(s.c_str());
    if (sc != SDL_SCANCODE_UNKNOWN) return in = {In::Key, (int)sc}, true;
    return false;
}

inline std::string inName(const In& in) {
    switch (in.kind) {
    case In::Key:
        for (const NameMap& m : kKeyAlias)
            if (m.code == in.code) return m.name;
        return SDL_GetScancodeName((SDL_Scancode)in.code);
    case In::MouseBtn:
        return in.code == SDL_BUTTON_LEFT ? "Mouse Left" : in.code == SDL_BUTTON_RIGHT ? "Mouse Right"
             : in.code == SDL_BUTTON_MIDDLE ? "Mouse Middle" : in.code == SDL_BUTTON_X1 ? "Mouse X1" : "Mouse X2";
    case In::Wheel: return in.code > 0 ? "Wheel Up" : "Wheel Down";
    case In::PadBtn:
        for (const NameMap& m : kPadBtn)
            if (m.code == in.code) return m.name;
        return "?";
    case In::PadAxis:
        for (const NameMap& m : kPadAxis)
            if (m.code == in.code) return std::string(m.name) + (in.dir > 0 ? "+" : in.dir < 0 ? "-" : "");
        return "?";
    }
    return "?";
}

/* human-readable (menu) */
inline std::string inLabel(const In& in) {
    switch (in.kind) {
    case In::Key: {
        if (in.code > 0 && in.code < SDL_SCANCODE_COUNT && !gKeyNames[in.code].empty()) return gKeyNames[in.code];
        const char* n = SDL_GetScancodeName((SDL_Scancode)in.code);
        return n && *n ? n : "?";
    }
    case In::MouseBtn:
        return in.code == SDL_BUTTON_LEFT ? "Mouse Left" : in.code == SDL_BUTTON_RIGHT ? "Mouse Right"
             : in.code == SDL_BUTTON_MIDDLE ? "Mouse Middle" : "Mouse Side Button";
    case In::Wheel: return in.code > 0 ? "Wheel Up" : "Wheel Down";
    case In::PadBtn:
        for (const NameMap& m : kPadLabel)
            if (m.code == in.code) return m.name;
        return inName(in);
    case In::PadAxis: {
        static const char* names[] = {"L-Stick", "L-Stick", "R-Stick", "R-Stick", "LT / L2", "RT / R2"};
        std::string s = in.code < 6 ? names[in.code] : "Axis";
        if (in.code <= SDL_GAMEPAD_AXIS_RIGHTY) {
            bool x = in.code == SDL_GAMEPAD_AXIS_LEFTX || in.code == SDL_GAMEPAD_AXIS_RIGHTX;
            s += x ? (in.dir > 0 ? " Right" : " Left") : (in.dir > 0 ? " Down" : " Up");
        }
        return s;
    }
    }
    return "?";
}

inline std::string chordName(const Chord& c, bool label) {
    std::string s;
    for (const In& in : c) s += (s.empty() ? "" : "+") + (label ? inLabel(in) : inName(in));
    return s;
}

inline std::vector<Chord> parseList(const std::string& v) {
    std::vector<Chord> out;
    size_t a = 0;
    while (a <= v.size()) {
        size_t b = v.find(',', a);
        if (b == std::string::npos) b = v.size();
        std::string item = v.substr(a, b - a);
        Chord ch;
        bool ok = true;
        In in;
        if (parseIn(item, in)) ch.push_back(in);   /* whole item, e.g. "Keypad +" or "leftx+" */
        else {
            /* chord "back+start"; an axis inside a chord keeps its sign: "leftx++start" */
            std::vector<std::string> tok;
            for (size_t p = 0;;) {
                size_t q = item.find('+', p);
                tok.push_back(item.substr(p, q == std::string::npos ? std::string::npos : q - p));
                if (q == std::string::npos) break;
                p = q + 1;
            }
            for (size_t i = 0; i < tok.size(); i++) {
                if (trim(tok[i]).empty()) continue;
                if (i + 1 < tok.size() && trim(tok[i + 1]).empty() && parseIn(tok[i] + "+", in) && in.kind == In::PadAxis) {
                    ch.push_back(in);
                    i++;
                } else if (parseIn(tok[i], in)) ch.push_back(in);
                else ok = false;
            }
        }
        if (ok && !ch.empty()) out.push_back(ch);
        a = b + 1;
    }
    return out;
}

inline std::string listName(const std::vector<Chord>& l) {
    std::string s;
    for (const Chord& c : l) s += (s.empty() ? "" : ", ") + chordName(c, false);
    return s;
}

inline std::string settingKey(int a, int col) { return std::string("input.") + (col ? "pad." : "key.") + kActs[a].id; }

inline constexpr const char* port1Key = "input.port1";

inline std::string profileId(SDL_JoystickID id, SDL_Gamepad* pad) {
    char guid[33];
    SDL_GUIDToString(SDL_GetGamepadGUIDForID(id), guid, sizeof guid);
    const char* serial = pad ? SDL_GetGamepadSerial(pad) : nullptr;
    const char* path = SDL_GetGamepadPathForID(id);
    std::string key = guid;
    const char* identity = serial && *serial ? serial : path;
    if (identity && *identity) {
        key += serial && *serial ? "-serial-" : "-path-";
        for (const unsigned char c : std::string(identity)) {
            constexpr char hex[] = "0123456789abcdef";
            key += hex[c >> 4];
            key += hex[c & 15];
        }
    }
    return key;
}

inline std::string profileKey(const std::string& profile, int action) {
    return "controller." + profile + "." + kActs[action].id;
}

// The binding of the shared set. An action without a line in settings.ini has its default, less the
// inputs that other lines (or the profile's own entries) use: an action added by an update never
// shares an input the player gave to something else. An empty line stays unbound.
std::string sharedBinding(int action, int col, const std::string& profile = {});
// An empty profile value inherits the global binding, including its alternatives.
std::string padBinding(const std::string& profile, int action);
// A settings.ini from before the WASD layout (input.layout = 2) that names keys. All still the old
// defaults: they become the new ones, the mouse parts stay. Any key the player changed: every key
// stays as it was, only Escape goes to Cancel when it is free. The old file is kept as
// settings.ini.old. The launcher and the game call it before they load bindings.
void migrateKeyLayout();

inline SDL_GamepadButton bindingButton(SDL_Gamepad* pad, SDL_GamepadButton button, bool byLabel) {
    if (!pad || !byLabel) return button;
    switch (SDL_GetGamepadButtonLabel(pad, button)) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: return SDL_GAMEPAD_BUTTON_SOUTH;
    case SDL_GAMEPAD_BUTTON_LABEL_B: return SDL_GAMEPAD_BUTTON_EAST;
    case SDL_GAMEPAD_BUTTON_LABEL_X: return SDL_GAMEPAD_BUTTON_WEST;
    case SDL_GAMEPAD_BUTTON_LABEL_Y: return SDL_GAMEPAD_BUTTON_NORTH;
    default: return button;
    }
}

inline bool padByLabel() {
    return std::strcmp(fe10_setting("input.pad_labels", "label"), "position") != 0;
}

} // namespace fe10::input
