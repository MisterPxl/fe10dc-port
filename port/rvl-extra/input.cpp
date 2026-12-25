/* Input layer of the port (docs/port/INPUT.md, plans/mod_menu_features.md 5, 13, 14).

   The game only knows a Wii Remote held sideways. Keyboard, mouse, game controllers (Xbox,
   PlayStation, Switch Pro, MFi: everything SDL3 opens as a gamepad) and the touch overlay
   (touch.cpp) all drive one set of logical actions; the actions become the core-button mask
   that fe10_KPADRead (gx_aurora.cpp) hands to the game on channel 0. Aurora's own default
   mapping (keyboard arrows = remote UP/DOWN, which is rotated for a sideways remote, and the
   GameCube pad) is switched off while this layer is on (settings.ini [input] layer = on).

   Actions: four screen directions, Confirm (Wii 2), Cancel (Wii 1), Wii A, Wii B, +, -, Home,
   plus port actions: Turbo (item 5), Menu (mod menu), Texture flip (old F2), Fullscreen.
   Every action has a keyboard/mouse list and a controller list of bindings in settings.ini:

     [input]
     key.confirm = X, Space, Return       SDL scancode names (positions on a US keyboard; "Comma"
                                          and "Semicolon" for , and ;), plus Mouse Left/Right/
                                          Middle/X1/X2, Wheel Up/Down
     pad.confirm = south                  gamepad buttons (south east west north back guide start
                                          leftstick rightstick leftshoulder rightshoulder dpup
                                          dpdown dpleft dpright misc1 ...), axes leftx+ leftx-
                                          lefty+ lefty- rightx+ ... lefttrigger righttrigger;
                                          "a+b" = both held (chord)
     arrows = camera | cursor             what the pan_* actions (arrow keys) do on the map; in
                                          menus and everywhere else they are the directions
     layout = 2                           the key lines are from the WASD layout (2026-12-22) on;
                                          without it migrateKeys() looks at them once
     dpad = sideways | upright            how screen directions map onto the remote d-pad
     [speed]
     turbo_factor = 3                     2..4 (also 1.5), max = fast forward (muted)
     turbo_mode = toggle | hold           (default toggle)

   Threads: SDL events arrive on the main thread (fe10_gfx_pump -> fe10_input_event); the game
   thread reads the mask in fe10_KPADRead. One mutex guards the state. While the mod menu is
   open the game gets nothing; controller input then drives Dear ImGui's gamepad navigation. */
#include "fe10/bindings.hpp"
#include "fe10/input_bindings.hpp"
#include "fe10/rewind.h"
#include "fe10/checkpoints.h"
#include "fe10/mods.h"
#include "fe10/gamemenu.h"
#include "fe10/setup.h"
#ifdef FE10_PRELAUNCH
#include "../editor/host.hpp"
#endif

#include <algorithm>
#include <imgui.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_touch.h>
#include <SDL3/SDL_video.h>

#include <aurora/aurora.h>
#include <aurora/gfx.h>

#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

extern "C" void fe10_os_set_turbo(float factor);   /* os_rvl.cpp */
extern "C" int fe10_filemenu_active(void);         /* rF fn_801945C0.cpp: title file menu shown */

namespace {
using namespace fe10::input;

struct PadState {
    bool btn[SDL_GAMEPAD_BUTTON_COUNT] = {};
    float axis[SDL_GAMEPAD_AXIS_COUNT] = {};
    std::string name, profile;
    /* face buttons by label (input.pad_labels = label): the SDL position whose label is A / B /
       X / Y counts as the Xbox position of that letter (south / east / west / north). Nintendo
       controllers carry A on the right and B at the bottom, so there A = confirm, B = cancel. */
    int face[4] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST,
                   SDL_GAMEPAD_BUTTON_NORTH};
    bool swapped = false;
    enum Style : uint8_t { Xbox, PlayStation, Nintendo } style = Xbox;   /* names in the menu's hint line */
    char label[4] = {'A', 'B', 'X', 'Y'};   /* printed on the button at SDL position 0..3; c o s t = shapes */
};

std::mutex gMtx;
Bindings gBindings;                           /* keyboard/mouse and Port 1 controller (fe10/bindings.hpp) */
bool gKey[SDL_SCANCODE_COUNT];
bool gMouse[8];
uint64_t gWheelUntil[2];                      /* [0] up, [1] down: pulse end (ms) */
std::map<SDL_JoystickID, PadState> gPads;
constexpr SDL_JoystickID kSimulatedPad = 0; // SDL device IDs are nonzero.
SDL_JoystickID gPort1 = 0;
std::string gPort1Choice;
#ifdef FE10_PRELAUNCH
constexpr bool gSelectPort1 = true;
#else
constexpr bool gSelectPort1 = false;
#endif

bool acceptsPad(SDL_JoystickID id) {
    return !gSelectPort1 || id == gPort1 || id == kSimulatedPad;
}

SDL_JoystickID assignedPad() {
    if (gSelectPort1)
        for (const auto& [id, pad] : gPads)
            if (id != kSimulatedPad && (gPort1Choice.empty() || pad.profile == gPort1Choice)) return id;
    return 0;
}

const std::string& assignedProfile() {
    static const std::string empty;
    return gPort1 ? gPads.at(gPort1).profile : empty;
}
const std::vector<Chord>& bound(int action, int col) {
    return gBindings.list(action, static_cast<Column>(col));
}
enum { DEV_NONE, DEV_KEYS, DEV_PAD, DEV_TOUCH };
int gLastDev = DEV_NONE;                      /* what was used last (fe10_input_hint) */
SDL_JoystickID gLastPad;                      /* DEV_PAD: which one */
bool gHeld[FE10_ACT_COUNT];                   /* last evaluated (main thread) */
std::atomic<bool> gLayer{true};
std::atomic<bool> gTurboOn{false};
bool gTurboToggled;
bool gUpright;
bool gByLabel = true;   /* input.pad_labels = label | position */
float gTurboFactor = 3.f;
bool gTurboToggleMode;
bool gArrowsCamera = true;                    /* input.arrows = camera | cursor */
Rebinding gRebind;                            /* fe10/bindings.hpp: choose, listen, conflict */
uint64_t gCapStart;                           /* listening since (kCaptureTimeoutMs) */
std::optional<In> gCapHeld;                   /* input that ended listening: no action until it is up */
bool listening() { return gRebind.step() == Rebinding::Step::Listen; }
/* a rebinding is going on, or the input that ended it is still down: nobody else gets input */
bool rebinding() { return gRebind.step() != Rebinding::Step::Idle || gCapHeld; }
bool gCapSwallow[SDL_GAMEPAD_BUTTON_COUNT];   /* captured pad buttons: keep their release from ImGui */
std::atomic<bool> gWantFullscreen{false};

/* mod menu by holding a chord (pad.menu "back+start" = Select+Start, default): a multi-input
   binding of the Menu action toggles the menu only after it was held for input.menu_hold ms
   (default 500). The game never sees the chord's buttons: from the moment the whole chord is
   held until every one of its buttons is up again (latch), and for a short grace time after the
   first of them goes down (so pressing Select a moment before Start does not reach the game as
   a Minus press). Single bindings (F1, guide) toggle at once as before. */
struct ChordIn {
    In in;
    bool held = false;
    uint64_t downMs = 0;
    int downFrame = 0;
};
std::vector<ChordIn> gChordIns;   /* inputs of multi-input Menu bindings */
bool gChordHeld, gChordFired, gChordLatch, gMenuSingle;
uint64_t gChordSinceMs;
int gChordSinceFrame;
int gFrame;                       /* game frames (fe10_input_frame) */
/* map shortcuts (fe10_input_take_*): presses counted on the main thread, stamped with the game
   frame in fe10_input_frame, used by the free map cursor hook within one frame or dropped */
std::atomic<int> gNextUnitReq{0}, gBTapReq{0};
int gNextUnitFrame = -100, gBTapFrame = -100, gCurFrame;   /* game thread */
bool gBDown, gBOther;   /* Wii B held / another game button joined it (main thread, gMtx) */
int gHoldMs = 500;

uint64_t nowMs() { return SDL_GetTicks(); }

void loadMenuChord() {
    gChordIns.clear();
    for (int col = 0; col < 2; col++)
        for (const Chord& c : bound(FE10_ACT_MENU, col)) {
            if (c.size() < 2) continue;
            for (const In& in : c) {
                bool dup = false;
                for (const ChordIn& x : gChordIns) dup |= x.in == in;
                if (!dup) gChordIns.push_back({in});
            }
        }
}
void loadPadBindings() {
    gBindings.load(assignedProfile());
    loadMenuChord();
}

void selectPort1() {
    const auto id = assignedPad();
    if (id == gPort1) return;
    gPort1 = id;
    loadPadBindings();
    gRebind.cancel();
    gChordHeld = gChordFired = gChordLatch = gMenuSingle = false;
    gBDown = false;
}

void loadBindings() {
    migrateKeyLayout();
    gPort1Choice = fe10_setting(port1Key, "");
    gPort1 = assignedPad();
    loadPadBindings();
    gArrowsCamera = strcmp(fe10_setting("input.arrows", "camera"), "cursor") != 0;
    gUpright = strcmp(fe10_setting("input.dpad", "sideways"), "upright") == 0;
    gLayer = fe10_setting_bool("input.layer", 1) != 0;
    gByLabel = padByLabel();
    std::string f = fe10_setting("speed.turbo_factor", "3");
    gTurboFactor = f == "max" ? 0.f : (float)atof(f.c_str());
    if (gTurboFactor < 1.f && f != "max") gTurboFactor = 3.f;
    gTurboToggleMode = strcmp(fe10_setting("speed.turbo_mode", "toggle"), "hold") != 0;   /* default toggle (2026-12-20) */
    gHoldMs = fe10_setting_int("input.menu_hold", 500);
    if (gHoldMs < 0) gHoldMs = 0;
}

/* write binding changes and read them back; the caller saves settings.ini (gMtx held) */
void applyBindings(const SettingEntries& entries) {
    Bindings::write(entries);
    gBindings.load(assignedProfile());
}

void resetBinding(int action) {
    SettingEntries entries = gBindings.reset(action, Column::Keyboard);
    for (SettingEntry& entry : gBindings.reset(action, Column::Controller)) entries.push_back(std::move(entry));
    applyBindings(entries);
}

/* ---- state ---- */
bool inHeld(const In& in) {
    switch (in.kind) {
    case In::Key: return in.code > 0 && in.code < SDL_SCANCODE_COUNT && gKey[in.code];
    case In::MouseBtn: return in.code > 0 && in.code < 8 && gMouse[in.code];
    case In::Wheel: return nowMs() < gWheelUntil[in.code > 0 ? 0 : 1];
    case In::PadBtn:
        for (auto& [id, p] : gPads)
            if (acceptsPad(id) && in.code >= 0 && in.code < SDL_GAMEPAD_BUTTON_COUNT && p.btn[in.code]) return true;
        return false;
    case In::PadAxis:
        for (auto& [id, p] : gPads) {
            if (!acceptsPad(id) || in.code < 0 || in.code >= SDL_GAMEPAD_AXIS_COUNT) continue;
            float v = p.axis[in.code];
            if (in.dir == 0 ? v > 0.5f : v * (float)in.dir > 0.5f) return true;
        }
        return false;
    }
    return false;
}
bool actHeld(int a) {
    for (int col = 0; col < 2; col++)
        for (const Chord& c : bound(a, col)) {
            bool all = !c.empty();
            for (const In& in : c) all &= inHeld(in);
            if (all) return true;
        }
    return false;
}

/* turbo factor 0 = "Max": fast forward (os_rvl.cpp), the game runs as fast as the host can
   compute and draw; FE10_FAST keeps it on regardless of the key */
std::atomic<float> gSceneSpeed{1.f};   /* mod menu Tempo: factor for the current scene (gameplay.cpp) */
/* Turbo pauses while a game button is held (2026-11-25: with turbo on, a short A press
   to advance a dialogue often counted twice). The game sees how long a button is held in its
   own frames: a 0.1 s tap is 6 frames at 1x but 18 at 3x, long enough for the talk window to
   finish the text and then take the still-held button as the next "advance". With the clock
   at 1x while any game button is down, every press lasts as many game frames as without
   turbo, so turbo never changes the controls; the game speeds up again on release. */
/* The same holds for the mod menu's scene tempo (windows / battle / enemy phase at 2x etc.,
   gSceneSpeed): it speeds up the talk windows with the turbo key off, so the pause applies to it
   too (2026-12-08: dialogue lines were still skipped twice). A mouse click counts as held while
   the game sees it (mouse.cpp turns it into a button press on the game thread, after the click's
   own event: updatePause() from fe10_input_port_buttons). */
bool gTurboPaused;   /* gMtx held */
/* A movie of the game runs (gameplay.cpp, once per game frame): turbo and the scene tempo pause
   until it ends (2026-12-23). Its sound always plays in real time and the pictures follow the
   sound, but everything that counts game frames beside it (the title of the chapter card, movies
   without sound) ran ahead, and at "Max" the movie rushed past. */
std::atomic<bool> gMovie{false};
bool gMousePressed;  /* gMtx held: the game sees the left click as a button right now */
void applyTurbo(bool on) {
    static const bool envVar = getenv("FE10_FAST") && atoi(getenv("FE10_FAST")) > 0;
#ifdef FE10_PRELAUNCH
    /* the editor's session fast-forwards to its chapter: the movies on the way must not end that */
    const bool envFast = envVar || fe10::editor::host::booting();
#else
    const bool envFast = envVar;
#endif
    if (getenv("FE10_TRACE_TURBO")) fprintf(stderr, "fe10: turbo clock %s%s\n", on ? "on" : "off", gTurboPaused ? " (paused: button held)" : gMovie ? " (paused: movie)" : "");
    if ((gTurboPaused || gMovie) && (on || gSceneSpeed.load() != 1.f)) {   /* also not the scene tempo: plain 1x */
        fe10_os_set_turbo(1.f);
        fe10_os_set_fast(envFast);
        return;
    }
    fe10_os_set_turbo(on && gTurboFactor >= 1.f ? gTurboFactor : on ? 1.f : gSceneSpeed.load());
    fe10_os_set_fast((on && gTurboFactor < 1.f) || envFast);
}
void setTurbo(bool on) {
    if (gTurboOn.exchange(on) == on) return;
    applyTurbo(on);
    /* vsync would cap turbo at the display rate */
    aurora_enable_vsync(on ? false : fe10_setting_bool("graphics.vsync", 0) != 0);
    if (on && gTurboFactor < 1.f) fprintf(stderr, "fe10: turbo on (max)\n");
    else fprintf(stderr, "fe10: turbo %s (%.1fx)\n", on ? "on" : "off", on ? gTurboFactor : 1.f);
}

/* turbo and scene tempo pause while a game button is held (applyTurbo); gMtx held */
void updatePause() {
    bool game = gMousePressed;
    for (int a = 0; a < FE10_ACT_COUNT; a++) game |= gHeld[a] && (a < FE10_ACT_TURBO || isPan(a));
    if (game != gTurboPaused) {
        gTurboPaused = game;
        applyTurbo(gTurboOn);
    }
}

/* after every event (main thread, gMtx held): edges of the port actions */
void evaluate() {
    bool menu = fe10_mods_menu_open();
    for (int a = 0; a < FE10_ACT_COUNT; a++) {
        bool h = !listening() && actHeld(a);
        bool rise = h && !gHeld[a];
        bool fall = !h && gHeld[a];
        gHeld[a] = h;
        switch (a) {
        case FE10_ACT_MENU: {
            bool single = false, multi = false;
            if (!listening())
                for (int col = 0; col < 2; col++)
                    for (const Chord& c : bound(a, col)) {
                        bool all = !c.empty();
                        for (const In& in : c) all &= inHeld(in);
                        if (all) (c.size() > 1 ? multi : single) = true;
                    }
            if (single && !gMenuSingle) fe10_mods_menu_toggle();
            gMenuSingle = single;
            if (multi && !gChordHeld) {
                gChordHeld = true, gChordFired = false, gChordLatch = true;
                gChordSinceMs = nowMs(), gChordSinceFrame = gFrame;
            } else if (!multi) {
                gChordHeld = false;
            }
            break;
        }
        case FE10_ACT_TEXFLIP:
            if (rise) fe10_mods_flip_textures();
            break;
        case FE10_ACT_FULLSCREEN:
            if (rise) gWantFullscreen = true;
            break;
        case FE10_ACT_REWIND:
            if (rise && !menu) fe10_rewind_request();
            break;
        case FE10_ACT_CHECKPOINT_SAVE:
        case FE10_ACT_CHECKPOINT_LOAD:
            if (rise && !menu) fe10_checkpoint_key(a == FE10_ACT_CHECKPOINT_LOAD);
            break;
        case FE10_ACT_NEXT_UNIT:
            if (rise && !menu && !fe10_rewind_overlay_open()) gNextUnitReq++;
            break;
        case FE10_ACT_TURBO:
            if (gTurboToggleMode) {
                if (rise && !menu) gTurboToggled = !gTurboToggled;
            } else {
                gTurboToggled = h;
            }
            (void)fall;
            break;
        default: break;
        }
    }
    updatePause();
    setTurbo(gTurboToggled && !menu);
    /* Wii B (Y) tapped alone: on its own it does nothing on the map (it is the modifier of
       B+2 = next unit, B+1 = unit status, B+d-pad); released without any other game button
       having joined it, it toggles the danger zone (gameplay.cpp) */
    {
        bool b = gHeld[FE10_ACT_WII_B];
        bool other = gHeld[FE10_ACT_NEXT_UNIT];
        for (int a = FE10_ACT_CAM_LEFT; a < FE10_ACT_COUNT; a++) other |= gHeld[a];   /* camera, status */
        for (int a = 0; a < FE10_ACT_TURBO; a++)
            if (a != FE10_ACT_WII_B && gHeld[a]) other = true;
        bool blocked = menu || fe10_rewind_overlay_open();
        if (b && !gBDown) gBOther = other || blocked;
        else if (b) gBOther |= other || blocked;
        else if (gBDown && !gBOther && !blocked) gBTapReq++;
        gBDown = b;
    }
    /* chord inputs: press times, latch release */
    bool any = false;
    for (ChordIn& c : gChordIns) {
        bool h = inHeld(c.in);
        if (h && !c.held) c.downMs = nowMs(), c.downFrame = gFrame;
        c.held = h;
        any |= h;
    }
    if (!any) gChordLatch = false;
}

/* the menu chord was held long enough (gMtx held; fast-forward test runs count frames) */
void chordTick() {
    if (!gChordHeld || gChordFired) return;
    bool done = fe10_os_fast() ? gFrame - gChordSinceFrame >= gHoldMs * 60 / 1000
                               : nowMs() - gChordSinceMs >= (uint64_t)gHoldMs;
    if (!done) return;
    gChordFired = true;
    fprintf(stderr, "fe10: menu chord held (%s)\n", fe10_mods_menu_open() ? "close" : "open");
    fe10_mods_menu_toggle();
}

/* actions the game must not see now because of the menu chord (gMtx held) */
uint32_t chordBlocked() {
    uint32_t blocked = 0;
    for (const ChordIn& c : gChordIns) {
        if (!c.held) continue;
        bool grace = fe10_os_fast() ? gFrame - c.downFrame < 8 : nowMs() - c.downMs < 150;
        if (!gChordLatch && !grace) continue;
        for (int a = 0; a < FE10_ACT_COUNT; a++)
            for (int col = 0; col < 2; col++)
                for (const Chord& ch : bound(a, col))
                    for (const In& in : ch)
                        if (in == c.in) blocked |= 1u << a;
    }
    return blocked;
}

/* controller -> Dear ImGui gamepad navigation while the menu is open */
void imguiPadButton(int b, bool down) {
    if (!ImGui::GetCurrentContext()) return;
    static const struct { int b; ImGuiKey k; } map[] = {
        {SDL_GAMEPAD_BUTTON_SOUTH, ImGuiKey_GamepadFaceDown}, {SDL_GAMEPAD_BUTTON_EAST, ImGuiKey_GamepadFaceRight},
        {SDL_GAMEPAD_BUTTON_WEST, ImGuiKey_GamepadFaceLeft}, {SDL_GAMEPAD_BUTTON_NORTH, ImGuiKey_GamepadFaceUp},
        {SDL_GAMEPAD_BUTTON_DPAD_UP, ImGuiKey_GamepadDpadUp}, {SDL_GAMEPAD_BUTTON_DPAD_DOWN, ImGuiKey_GamepadDpadDown},
        {SDL_GAMEPAD_BUTTON_DPAD_LEFT, ImGuiKey_GamepadDpadLeft}, {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, ImGuiKey_GamepadDpadRight},
        {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, ImGuiKey_GamepadL1}, {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, ImGuiKey_GamepadR1},
        {SDL_GAMEPAD_BUTTON_START, ImGuiKey_GamepadStart}, {SDL_GAMEPAD_BUTTON_BACK, ImGuiKey_GamepadBack},
    };
    for (auto& m : map)
        if (m.b == b) ImGui::GetIO().AddKeyEvent(m.k, down);
}
void imguiPadAxis(int axis, float v) {
    if (!ImGui::GetCurrentContext()) return;
    ImGuiIO& io = ImGui::GetIO();
    auto an = [&](ImGuiKey neg, ImGuiKey pos) {
        io.AddKeyAnalogEvent(neg, v < -0.3f, v < -0.3f ? -v : 0.f);
        io.AddKeyAnalogEvent(pos, v > 0.3f, v > 0.3f ? v : 0.f);
    };
    if (axis == SDL_GAMEPAD_AXIS_LEFTX) an(ImGuiKey_GamepadLStickLeft, ImGuiKey_GamepadLStickRight);
    else if (axis == SDL_GAMEPAD_AXIS_LEFTY) an(ImGuiKey_GamepadLStickUp, ImGuiKey_GamepadLStickDown);
}

bool imguiWantsMouse() { return ImGui::GetCurrentContext() && fe10_mods_menu_open() && ImGui::GetIO().WantCaptureMouse; }

/* face button labels of a newly connected gamepad (see PadState::face) */
void readLabels(PadState& p, SDL_Gamepad* g) {
    p.swapped = false;
    for (int b = SDL_GAMEPAD_BUTTON_SOUTH; b <= SDL_GAMEPAD_BUTTON_NORTH; b++) p.face[b] = b, p.label[b] = "ABXY"[b];
    p.style = PadState::Xbox;
    if (!g) return;
    switch (SDL_GetGamepadType(g)) {
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4:
    case SDL_GAMEPAD_TYPE_PS5: p.style = PadState::PlayStation; break;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR: p.style = PadState::Nintendo; break;
    default: break;
    }
    for (int b = SDL_GAMEPAD_BUTTON_SOUTH; b <= SDL_GAMEPAD_BUTTON_NORTH; b++) {
        const int to = bindingButton(g, static_cast<SDL_GamepadButton>(b), true);
        switch (SDL_GetGamepadButtonLabel(g, static_cast<SDL_GamepadButton>(b))) {
        case SDL_GAMEPAD_BUTTON_LABEL_A: p.label[b] = 'A'; break;
        case SDL_GAMEPAD_BUTTON_LABEL_B: p.label[b] = 'B'; break;
        case SDL_GAMEPAD_BUTTON_LABEL_X: p.label[b] = 'X'; break;
        case SDL_GAMEPAD_BUTTON_LABEL_Y: p.label[b] = 'Y'; break;
        case SDL_GAMEPAD_BUTTON_LABEL_CROSS: p.label[b] = 'c'; break;
        case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: p.label[b] = 'o'; break;
        case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: p.label[b] = 's'; break;
        case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: p.label[b] = 't'; break;
        default: break;
        }
        p.face[b] = to;
        p.swapped |= to != b;
    }
}
/* the button a binding sees for SDL position b of this pad */
int faceButton(const PadState& p, int b) {
    if (!gByLabel || b < SDL_GAMEPAD_BUTTON_SOUTH || b > SDL_GAMEPAD_BUTTON_NORTH) return b;
    return p.face[b];
}

/* write a rebinding and save it (gMtx held) */
bool gUnsaved;   /* the last change of the bindings did not reach settings.ini */
void commitBindings(const SettingEntries& entries) {
    applyBindings(entries);
    loadMenuChord();
    gUnsaved = !fe10_settings_save();
    fprintf(stderr, "fe10: input %s = %s\n", entries.front().key.c_str(), entries.front().value.c_str());
}

/* classic view: Replace or Add, then a conflict, as a modal popup (gMtx held) */
void imguiRebindingPopup() {
    using Step = Rebinding::Step;
    const char* id = "Binding##change";
    const Step step = gRebind.step();
    if ((step == Step::Choose || step == Step::Conflict) && !ImGui::IsPopupOpen(id)) ImGui::OpenPopup(id);
    if (!ImGui::BeginPopupModal(id, nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;
    bool done = step != Step::Choose && step != Step::Conflict;
    if (step == Step::Choose) {
        ImGui::TextUnformatted(kActs[gRebind.action()].label);
        const bool replace = ImGui::Button("Replace");
        ImGui::SameLine();
        const bool add = ImGui::Button("Add alternative");
        if (replace || add) {
            gRebind.listen(add ? CaptureMode::Add : CaptureMode::Replace);
            gCapStart = nowMs();
            done = true;
        }
    } else if (step == Step::Conflict) {
        ImGui::TextUnformatted(gRebind.question(gBindings).c_str());
        const bool take = ImGui::Button(gRebind.takeLabel(gBindings));
        ImGui::SameLine();
        const bool keep = ImGui::Button("Keep both");
        if (take || keep) {
            commitBindings(gRebind.resolve(gBindings, take));
            done = true;
        }
    }
    if (!done) {
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) gRebind.cancel(), done = true;
    }
    if (done) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
}

/* rebinding: the next input of the right kind becomes the binding (gMtx held) */
bool capture(const In& in) {
    if (!listening() || !Bindings::accepts(gRebind.column(), in)) return false;
    const SettingEntries entries = gRebind.receive(gBindings, in);
    if (!entries.empty()) commitBindings(entries);
    gCapHeld = in;
    if (in.kind == In::PadBtn && in.code >= 0 && in.code < SDL_GAMEPAD_BUTTON_COUNT) gCapSwallow[in.code] = true;
    return true;
}

/* the bound inputs of an action as text (gMtx held; col 0 keyboard, 1 controller) */
std::string bindText(int a, int col) {
    if (listening() && gRebind.action() == a && gRebind.column() == static_cast<Column>(col))
        return col ? "Press a button..." : "Press a key...";
    const std::string t = gBindings.text(a, static_cast<Column>(col));
    return t.empty() ? "-" : t;
}
} // namespace

extern "C" {

void fe10_input_init(void) {
    std::lock_guard lk{gMtx};
    loadBindings();
}

void fe10_input_event(const void* ev) {
    const SDL_Event* e = (const SDL_Event*)ev;
    if (getenv("FE10_TRACE_PADEV") && e->type >= 0x600 && e->type < 0x700) fprintf(stderr, "fe10: sdl event 0x%x\n", e->type);
    std::lock_guard lk{gMtx};
    static bool named;
    if (!named || e->type == SDL_EVENT_KEYMAP_CHANGED) named = true, loadKeyNames();
    bool menu = fe10_mods_menu_open();
    switch (e->type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP: {
        int sc = e->key.scancode;
        bool down = e->type == SDL_EVENT_KEY_DOWN;
        if (down && !e->key.repeat && listening()) {
            if (sc == SDL_SCANCODE_ESCAPE) gRebind.cancel(), gCapHeld = In{In::Key, sc};
            else if (capture({In::Key, sc})) {
                gKey[sc] = true;   /* held until released, key repeats included */
                gHeld[FE10_ACT_MENU] = true;   /* a captured key never toggles the menu */
                gMenuSingle = true;
                return;
            }
        }
        if (sc <= 0 || sc >= SDL_SCANCODE_COUNT) break;
        if (!down) {
            gKey[sc] = false;
            break;
        }
        /* only a fresh press counts: a Return that switched fullscreen stays without effect until it
           is let go, also when Cmd / Alt goes up first */
        if (e->key.repeat) break;
        gLastDev = DEV_KEYS;
        const bool gui = (e->key.mod & SDL_KMOD_GUI) != 0, alt = (e->key.mod & SDL_KMOD_ALT) != 0;
        /* Cmd+F / Cmd+Return: fullscreen (Mac shortcuts); Alt+Return elsewhere */
        bool full = gui && (sc == SDL_SCANCODE_F || sc == SDL_SCANCODE_RETURN);
#if !defined(__APPLE__)
        full |= alt && sc == SDL_SCANCODE_RETURN;
#endif
        if (full && !listening()) gWantFullscreen = true;
        if (gui || (alt && sc == SDL_SCANCODE_RETURN)) break;   /* the system's / the port's, not the game's */
        gKey[sc] = true;
        /* the Advanced View (the game-styled menu takes Escape as Back) */
        if (sc == SDL_SCANCODE_ESCAPE && !rebinding() && menu && fe10_gamemenu_classic() && !fe10_modbuild_open())
            fe10_mods_menu_toggle();
        break;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: {
        if (e->button.which == SDL_TOUCH_MOUSEID) return;   /* synthesized from touch (touch.cpp) */
        bool down = e->type == SDL_EVENT_MOUSE_BUTTON_DOWN;
        gLastDev = DEV_KEYS;
        int b = e->button.button;
        if (down && imguiWantsMouse()) return;
        if (down && capture({In::MouseBtn, b})) return;
        if (b == SDL_BUTTON_LEFT && !menu) {   /* mouse.cpp: point at a tile or menu entry first */
            int ww = 0, wh = 0;
            if (SDL_Window* w = SDL_GetWindowFromID(e->button.windowID)) SDL_GetWindowSize(w, &ww, &wh);
            if (fe10_mouse_left(down, e->button.x, e->button.y, (float)ww, (float)wh)) {
                gMouse[b] = false;
                return;
            }
        }
        if (b > 0 && b < 8) gMouse[b] = down;
        break;
    }
    case SDL_EVENT_MOUSE_MOTION: {
        if (e->motion.which == SDL_TOUCH_MOUSEID) return;
        fe10_pointer_update(menu && fe10_gamemenu_classic());   /* pointer.cpp: gauntlet over the game and the game-style menu */
        if (menu) return;
        int ww = 0, wh = 0;
        if (SDL_Window* w = SDL_GetWindowFromID(e->motion.windowID)) SDL_GetWindowSize(w, &ww, &wh);
        fe10_mouse_motion(e->motion.x, e->motion.y, (float)ww, (float)wh);
        return;
    }
    case SDL_EVENT_MOUSE_WHEEL: {
        if (e->wheel.which == SDL_TOUCH_MOUSEID || imguiWantsMouse()) return;
        float y = e->wheel.y * (e->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -1.f : 1.f);
        if (std::fabs(y) < 0.5f) return;
        int d = y > 0 ? 1 : -1;
        if (capture({In::Wheel, d})) return;
        gWheelUntil[d > 0 ? 0 : 1] = nowMs() + 90;   /* one notch = a short press */
        if (!menu) fe10_mouse_wheel(d);   /* mouse.cpp: a d-pad step in lists and menus */
        break;
    }
    case SDL_EVENT_GAMEPAD_ADDED:
    case SDL_EVENT_GAMEPAD_REMAPPED: {
        SDL_Gamepad* g = SDL_GetGamepadFromID(e->gdevice.which);
        if (!g) return;
        PadState& p = gPads[e->gdevice.which];
        p = {};
        const char* name = SDL_GetGamepadNameForID(e->gdevice.which);
        p.name = name ? name : "Controller";
        p.profile = profileId(e->gdevice.which, g);
        readLabels(p, g);
        selectPort1();
        fprintf(stderr, "fe10: controller connected: %s%s\n", p.name.c_str(),
                p.swapped ? " (A/B X/Y by label: Nintendo layout)" : "");
        break;
    }
    case SDL_EVENT_GAMEPAD_REMOVED:
        gPads.erase(e->gdevice.which);
        selectPort1();
        if (gLastDev == DEV_PAD && gLastPad == e->gdevice.which) gLastDev = DEV_NONE;
        break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    case SDL_EVENT_GAMEPAD_BUTTON_UP: {
        bool down = e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
        int b = e->gbutton.button;
        if (b < 0 || b >= SDL_GAMEPAD_BUTTON_COUNT) return;
        PadState& p = gPads[e->gbutton.which];
        b = faceButton(p, b);
        if (down && acceptsPad(e->gbutton.which) && capture({In::PadBtn, b})) {
            p.btn[b] = true;
            gHeld[FE10_ACT_MENU] = true;   /* a captured button never toggles the menu */
            gMenuSingle = true;
            return;
        }
        p.btn[b] = down;
        if (down && acceptsPad(e->gbutton.which)) gLastDev = DEV_PAD, gLastPad = e->gbutton.which;
        if (!down && gCapSwallow[b]) gCapSwallow[b] = false;
        else if (menu || !down) imguiPadButton(b, down);
        break;
    }
    case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
        int a = e->gaxis.axis;
        if (a < 0 || a >= SDL_GAMEPAD_AXIS_COUNT) return;
        float v = e->gaxis.value / 32767.f;
        if (v < -1.f) v = -1.f;
        PadState& p = gPads[e->gaxis.which];
        float old = p.axis[a];
        p.axis[a] = v;
        if (acceptsPad(e->gaxis.which) && listening() && std::fabs(v) > 0.6f && std::fabs(old) <= 0.6f) {
            bool trig = a == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || a == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
            if (capture({In::PadAxis, a, trig ? 0 : (v > 0 ? 1 : -1)})) return;
        }
        if (std::fabs(v) > 0.5f && acceptsPad(e->gaxis.which)) gLastDev = DEV_PAD, gLastPad = e->gaxis.which;
        if (menu) imguiPadAxis(a, v);
        break;
    }
    case SDL_EVENT_FINGER_DOWN:
        gLastDev = DEV_TOUCH;
        return;
    case SDL_EVENT_WINDOW_FOCUS_LOST:
        memset(gKey, 0, sizeof gKey);
        memset(gMouse, 0, sizeof gMouse);
        break;
    default:
        return;
    }
    evaluate();
}

/* FE10_INPUT_SIM="F:NAME[:N];..." (tests without a keyboard/controller): from frame F, the input
   NAME (binding syntax: "Space", "Tab", "south", "leftx+", "Mouse Left") is held for N frames
   (default 10), as if it came from a real device (isolated simulated controller) */
static std::string gSimKey;   /* the test driver's "key" command (bot.cpp, the same thread) */
static int gSimFrames;
void fe10_input_sim_key(const char* name, int frames) { gSimKey = name, gSimFrames = frames; }
static void simulateBot(void) {
    static In in;
    static int left;
    bool changed = false;
    auto set = [&](bool on) {
        changed = true;
        if (in.kind == In::Key) gKey[in.code] = on;
        else if (in.kind == In::MouseBtn) gMouse[in.code] = on;
        else if (in.kind == In::PadBtn) gPads[kSimulatedPad].btn[in.code] = on;
        if (on) gLastDev = in.kind == In::PadBtn ? DEV_PAD : DEV_KEYS, gLastPad = kSimulatedPad;
    };
    if (left > 0 && --left == 0) set(false);
    if (!gSimKey.empty()) {
        if (left > 0) set(false), left = 0;
        if (parseIn(gSimKey, in)) set(true), left = gSimFrames;
        gSimKey.clear();
    }
    if (changed) evaluate();
}
static void simulate(int frame) {
    simulateBot();
    static const char* spec = getenv("FE10_INPUT_SIM");
    static int left[32];
    static In ins[32];
    if (!spec) return;
    int idx = 0;
    bool changed = false;
    for (const char* p = spec; *p && idx < 32; idx++) {
        int f = atoi(p);
        const char* c = strchr(p, ':');
        if (!c) break;
        const char* semi = strchr(p, ';');
        std::string rest(c + 1, semi ? (size_t)(semi - c - 1) : strlen(c + 1));
        int n = 10;
        size_t c2 = rest.rfind(':');
        if (c2 != std::string::npos) n = atoi(rest.c_str() + c2 + 1), rest = rest.substr(0, c2);
        auto set = [&](const In& in, bool on) {
            changed = true;
            const bool pad = in.kind == In::PadBtn || in.kind == In::PadAxis;
            if (on) gLastDev = pad ? DEV_PAD : DEV_KEYS, gLastPad = kSimulatedPad;
            if (in.kind == In::Key) gKey[in.code] = on;
            else if (in.kind == In::MouseBtn) gMouse[in.code] = on;
            else if (in.kind == In::PadBtn) gPads[kSimulatedPad].btn[in.code] = on;
            else if (in.kind == In::PadAxis) gPads[kSimulatedPad].axis[in.code] = on ? (in.dir < 0 ? -1.f : 1.f) : 0.f;
        };
        if (frame == f && parseIn(rest, ins[idx])) {
            fprintf(stderr, "fe10: input sim %s for %d frames (frame %d)\n", rest.c_str(), n, frame);
            set(ins[idx], true);
            left[idx] = n;
        } else if (left[idx] > 0 && --left[idx] == 0) {
            set(ins[idx], false);
        }
        if (!semi) break;
        p = semi + 1;
    }
    if (changed) evaluate();
}

/* FE10_VPAD=switch|xbox|ps (tests of the label mapping without real hardware): attach an SDL
   virtual gamepad with the USB ids of a Switch Pro / Xbox / DualSense controller at frame 2.
   FE10_VPAD_PRESS="F:POS[:N];..." holds the gamepad button at SDL POSITION POS (south east west
   north start back ..., or a full axis such as righttrigger / leftx-) for N frames (default 10). The presses run through SDL's own gamepad
   events, so they hit the same label mapping as a real controller. */
static void virtualPad(int frame) {
    static const char* kind = getenv("FE10_VPAD");
    static const char* spec = getenv("FE10_VPAD_PRESS");
    static SDL_Joystick* joy;
    static int left[32], btn[32];
    if (!kind) return;
    if (frame == 2) {
        /* Aurora opens the gamepad subsystem only with a window; FE10_OFFSCREEN runs need it here */
        SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD);
        SDL_VirtualJoystickDesc d;
        SDL_INIT_INTERFACE(&d);
        d.type = SDL_JOYSTICK_TYPE_GAMEPAD;
        bool sw = strcmp(kind, "switch") == 0;
        const bool ps = strcmp(kind, "ps") == 0;
        d.vendor_id = sw ? 0x057e : ps ? 0x054c : 0x045e;
        d.product_id = sw ? 0x2009 : ps ? 0x0ce6 : 0x0b12;
        d.naxes = SDL_GAMEPAD_AXIS_COUNT;
        d.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
        d.name = sw ? "Virtual Switch Pro Controller" : ps ? "Virtual DualSense Controller" : "Virtual Xbox Controller";
        SDL_JoystickID id = SDL_AttachVirtualJoystick(&d);
        joy = id ? SDL_OpenJoystick(id) : nullptr;
        fprintf(stderr, "fe10: virtual pad %s: %s (gamepad %d, type %d)\n", kind, joy ? "attached" : SDL_GetError(),
                id ? (int)SDL_IsGamepad(id) : -1, id ? (int)SDL_GetGamepadTypeForID(id) : -1);
    }
    if (!joy || !spec) return;
    int idx = 0;
    for (const char* p = spec; *p && idx < 32; idx++) {
        int f = atoi(p);
        const char* c = strchr(p, ':');
        if (!c) break;
        const char* semi = strchr(p, ';');
        std::string rest(c + 1, semi ? (size_t)(semi - c - 1) : strlen(c + 1));
        int n = 10;
        size_t c2 = rest.rfind(':');
        if (c2 != std::string::npos) n = atoi(rest.c_str() + c2 + 1), rest = rest.substr(0, c2);
        In in;
        if (frame == f && parseIn(rest, in) && (in.kind == In::PadBtn || in.kind == In::PadAxis)) {
            fprintf(stderr, "fe10: virtual pad press %s (frame %d)\n", rest.c_str(), frame);
            btn[idx] = in.kind == In::PadAxis ? 0x100 | in.code : in.code;   /* 0x100: axis */
            left[idx] = n;
            if (in.kind == In::PadAxis) SDL_SetJoystickVirtualAxis(joy, in.code, in.dir < 0 ? -32768 : 32767);
            else SDL_SetJoystickVirtualButton(joy, in.code, true);
        } else if (left[idx] > 0 && --left[idx] == 0) {
            if (btn[idx] & 0x100) SDL_SetJoystickVirtualAxis(joy, btn[idx] & 0xFF, 0);
            else SDL_SetJoystickVirtualButton(joy, btn[idx], false);
        }
        if (!semi) break;
        p = semi + 1;
    }
}

/* main thread, from SDL's event pump */
static void SDLCALL toggleFullscreen(void*) {
    if (SDL_Window* w = aurora_get_window()) {
        const bool on = !(SDL_GetWindowFlags(w) & SDL_WINDOW_FULLSCREEN);
        SDL_SetWindowFullscreen(w, on);
        /* remembered for the next start (settings.ini [graphics] fullscreen, mod menu "Start in fullscreen") */
        fe10_setting_set("graphics.fullscreen", on ? "1" : "0");
        fe10_settings_save();
    }
}

/* game thread, once per frame (fe10_mods_frame): fullscreen requests, test input */
void fe10_input_frame(void) {
    static int sFrame;
    {
        std::lock_guard lk{gMtx};
        gFrame = sFrame + 1;
        simulate(++sFrame);
        chordTick();
        if (listening() && nowMs() - gCapStart > kCaptureTimeoutMs) gRebind.cancel();   /* nothing pressed */
    }
    if (gNextUnitReq.exchange(0)) gNextUnitFrame = sFrame;
    if (gBTapReq.exchange(0)) gBTapFrame = sFrame;
    gCurFrame = sFrame;
    fe10_mouse_frame();
    if (sFrame == 10 && getenv("FE10_POINTER_DUMP")) fe10_pointer_update(0);   /* test: build the pointer once */
    virtualPad(sFrame);
    /* The toggle must run on the main thread: the game thread holds gGfx here, and Win32
       window changes from another thread wait for the window's thread, which may be waiting
       for gGfx in fe10_gfx_pump (deadlock, "not responding"). Queue it without waiting. */
    if (gWantFullscreen.exchange(false)) SDL_RunOnMainThread(toggleFullscreen, nullptr, false);
}

static int takeStamp(int& f) {
    if (gCurFrame - f > 1) return 0;
    f = -100;
    return 1;
}
int fe10_input_take_next_unit(void) {
    if (!takeStamp(gNextUnitFrame)) return 0;
    fprintf(stderr, "fe10: next unit (map)\n");
    return 1;
}
int fe10_input_take_b_tap(void) { return takeStamp(gBTapFrame); }

static uint32_t heldActions(void) {
    std::lock_guard lk{gMtx};
    uint32_t m = 0;
    if (listening()) return 0;
    if (gCapHeld) {
        if (inHeld(*gCapHeld)) return 0;
        gCapHeld.reset();
    }
    for (int a = 0; a < FE10_ACT_COUNT; a++)
        if (actHeld(a)) m |= 1u << a;
    return m;
}
/* for the port's menus: there the camera keys are the directions */
uint32_t fe10_input_actions(void) {
    uint32_t m = heldActions();
    return m | ((m >> FE10_ACT_PAN_UP) & 0xF) << FE10_ACT_UP;
}

/* the camera keys: the map's camera while the player has the map cursor, else the directions; one
   held from the map into a menu does nothing there until it is pressed again */
static uint32_t cameraKeys(uint32_t act) {
    static bool latch[4];
    const bool map = gArrowsCamera && fe10_mouse_map_free();
    float p[4] = {};
    for (int i = 0; i < 4; i++) {
        if (!(act & (1u << (FE10_ACT_PAN_UP + i)))) latch[i] = false;
        else if (map) latch[i] = true, p[i] = 1.f;
        else if (!latch[i]) act |= 1u << (FE10_ACT_UP + i);
    }
    fe10_mouse_pan(p[3] - p[2], p[0] - p[1]);
    return act;
}

/* map camera (fe10_input_camera): how far a camera action is pushed, 0..1. A single stick axis
   binding gives its own deflection (from a small dead zone on), anything else 1 while held. */
namespace {
std::atomic<int> gCamX{0}, gCamY{0}, gCamMode{0};
float camAmount(int a) {
    float best = 0.f;
    for (int col = 0; col < 2; col++)
        for (const Chord& c : bound(a, col)) {
            if (c.size() == 1 && c[0].kind == In::PadAxis && c[0].dir != 0) {
                const In& in = c[0];
                if (in.code < 0 || in.code >= SDL_GAMEPAD_AXIS_COUNT) continue;
                for (auto& [id, p] : gPads) {
                    if (!acceptsPad(id)) continue;
                    float v = p.axis[in.code] * (float)in.dir;
                    if (v > 0.2f) best = std::max(best, std::min(1.f, (v - 0.2f) / 0.6f));
                }
                continue;
            }
            bool all = !c.empty();
            for (const In& in : c) all &= inHeld(in);
            if (all) best = 1.f;
        }
    return best;
}
void updateCamera(uint32_t act, uint32_t blocked) {   /* gMtx held */
    if (listening() || gCapHeld) return;
    auto amt = [&](int a) { return (blocked & (1u << a)) ? 0.f : camAmount(a); };
    float x = amt(FE10_ACT_CAM_RIGHT) - amt(FE10_ACT_CAM_LEFT);
    float y = amt(FE10_ACT_CAM_UP) - amt(FE10_ACT_CAM_DOWN);
    gCamX = (int)(x * 127.f);
    gCamY = (int)(y * 127.f);
    gCamMode = (act >> FE10_ACT_CAM_MODE) & 1;
}
}

int fe10_input_camera(short* x, short* y, int* mode) {
    *x = (short)gCamX.load();
    *y = (short)gCamY.load();
    *mode = gCamMode.load();
    return *x || *y || *mode;
}

uint32_t fe10_input_port_buttons(void) {
    gCamX = 0, gCamY = 0, gCamMode = 0;
    fe10_mouse_pan(0, 0);
    uint32_t m = fe10_touch_buttons();
    /* nothing while the mod menu is open, and nothing until every button that was held when it
       closed is released (the Cancel / Confirm that closed it must not reach the game) */
    static bool sAfterMenu;
    if (fe10_mods_menu_open() || fe10_rewind_overlay_open()) {
        sAfterMenu = fe10_mods_menu_open();
        return 0;
    }
    if (sAfterMenu) {
        if (fe10_input_actions() & ((1u << FE10_ACT_TURBO) - 1)) return 0;
        sAfterMenu = false;
    }
    if (!gLayer) return m;
    {   /* a left click that mouse.cpp held back until the cursor was on the tile */
        std::lock_guard lk{gMtx};
        if (fe10_mouse_enabled()) {
            m |= fe10_mouse_pad();   /* gauntlet chase: d-pad presses */
            gMouse[SDL_BUTTON_LEFT] = fe10_mouse_left_held() != 0;
            gMousePressed = gMouse[SDL_BUTTON_LEFT];
        } else {
            gMousePressed = false;
        }
        updatePause();
    }
    uint32_t act = heldActions();
    {
        std::lock_guard lk{gMtx};
        const uint32_t blocked = chordBlocked();
        act &= ~blocked;
        updateCamera(act, blocked);
    }
    act = cameraKeys(act);
    if (fe10_filemenu_active()) act &= ~(1u << FE10_ACT_MINUS);   /* opens the mod menu there (gamemenu.cpp) */
    bool up, down, left, right;
    up = act & (1u << FE10_ACT_UP), down = act & (1u << FE10_ACT_DOWN);
    left = act & (1u << FE10_ACT_LEFT), right = act & (1u << FE10_ACT_RIGHT);
    if (gUpright) {
        if (up) m |= FE10_BTN_UP;
        if (down) m |= FE10_BTN_DOWN;
        if (left) m |= FE10_BTN_LEFT;
        if (right) m |= FE10_BTN_RIGHT;
    } else {   /* sideways: screen up = remote RIGHT, screen left = remote UP */
        if (up) m |= FE10_BTN_RIGHT;
        if (down) m |= FE10_BTN_LEFT;
        if (left) m |= FE10_BTN_UP;
        if (right) m |= FE10_BTN_DOWN;
    }
    static const struct { int a; uint32_t b; } btns[] = {
        {FE10_ACT_CONFIRM, FE10_BTN_2}, {FE10_ACT_CANCEL, FE10_BTN_1}, {FE10_ACT_WII_A, FE10_BTN_A},
        {FE10_ACT_WII_B, FE10_BTN_B}, {FE10_ACT_PLUS, FE10_BTN_PLUS}, {FE10_ACT_MINUS, FE10_BTN_MINUS},
        {FE10_ACT_HOME, FE10_BTN_HOME},
    };
    for (auto& b : btns)
        if (act & (1u << b.a)) m |= b.b;
    /* Unit status (LT): the game's own B + 1 (status of the unit under the map cursor, help in
       menus); with B held the 1 is not a cancel */
    if (act & (1u << FE10_ACT_STATUS)) m |= FE10_BTN_B | FE10_BTN_1;
    return m;
}

/* help bar (rF fn_801912E0): the Status action's button in place of the game's "B + 1" while it
   has a controller binding. Cell 0x48 of window/icon.cms = the Classic Controller's ZL, which the
   button-icons mod draws as LT / L2 / ZL (tools/mods/button_icons/mapping.tsv, role lt). */
const char* fe10_input_status_glyph(void) {
    std::lock_guard lk{gMtx};
    if (!gLayer) return nullptr;
    for (const Chord& c : bound(FE10_ACT_STATUS, 1))
        if (c.size() == 1 && c[0].kind == In::PadAxis && c[0].code == SDL_GAMEPAD_AXIS_LEFT_TRIGGER) return "#P048";
    return nullptr;
}

int fe10_input_virtual_remote(void) { return gLayer || fe10_touch_enabled(); }
int fe10_input_layer(void) { return gLayer ? 1 : 0; }
int fe10_input_turbo(void) { return gTurboOn ? 1 : 0; }
int fe10_input_sped_up(void) {
    static const bool envFast = getenv("FE10_FAST") && atoi(getenv("FE10_FAST")) > 0;
    return !envFast && !gMovie && (gTurboOn || gSceneSpeed.load() > 1.f) ? 1 : 0;
}
/* game thread, every frame: clock factor of the mod menu's per-scene tempo (battle, enemy
   phase, windows); the turbo key wins while it is held */
void fe10_input_set_scene_speed(float f) {
    if (gSceneSpeed.exchange(f) == f) return;
    if (getenv("FE10_TRACE_TALK")) fprintf(stderr, "fe10: scene speed %.1fx\n", f);
    std::lock_guard lk{gMtx};
    applyTurbo(gTurboOn);
}
void fe10_input_set_movie(int on) {
    if (gMovie.exchange(on != 0) == (on != 0)) return;
    if (getenv("FE10_TRACE_TURBO")) fprintf(stderr, "fe10: movie %s\n", on ? "starts" : "ends");
    std::lock_guard lk{gMtx};
    applyTurbo(gTurboOn);
}
float fe10_input_turbo_factor(void) { return gTurboFactor; }

/* ---- mod menu page "Controls" (mods.cpp calls this inside the ImGui window) ---- */
void fe10_input_menu(void) {
    std::lock_guard lk{gMtx};
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
    if (listening() && nowMs() - gCapStart > kCaptureTimeoutMs) gRebind.cancel();   /* nothing pressed */

    bool layer = gLayer;
    if (ImGui::Checkbox("Custom bindings (instead of the Aurora defaults)", &layer)) {
        gLayer = layer;
        fe10_setting_set("input.layer", layer ? "on" : "off");
        fe10_settings_save();
    }
    {
        bool mouse = fe10_mouse_enabled() != 0, hover = fe10_mouse_hover() != 0;
        bool ch = ImGui::Checkbox("Mouse points at map tiles and menu entries", &mouse);
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("Left click moves the cursor to the tile or entry under the mouse and confirms.\n"
                              "Off: left click is just a button (Confirm).");
        ImGui::BeginDisabled(!mouse);
        ch |= ImGui::Checkbox("Cursor follows the mouse without clicking", &hover);
        ImGui::EndDisabled();
        if (ch) fe10_mouse_set(mouse, hover);
        bool g = fe10_pointer_gauntlet() != 0;
        if (ImGui::Checkbox("Gauntlet as mouse pointer", &g)) fe10_pointer_set(g);
    }
    int dp = gUpright ? 1 : 0;
    ImGui::TextUnformatted("Directions:");
    ImGui::SameLine();
    if (ImGui::RadioButton("Wii Remote sideways", dp == 0)) dp = 0;
    ImGui::SameLine();
    if (ImGui::RadioButton("upright", dp == 1)) dp = 1;
    if ((dp == 1) != gUpright) {
        gUpright = dp == 1;
        fe10_setting_set("input.dpad", gUpright ? "upright" : "sideways");
        fe10_settings_save();
    }
    bool byLabel = gByLabel;
    if (ImGui::Checkbox("Nintendo controllers by label (A = Confirm, B = Cancel)", &byLabel)) {
        gByLabel = byLabel;
        fe10_setting_set("input.pad_labels", byLabel ? "label" : "position");
        fe10_settings_save();
        for (auto& [id, p] : gPads) memset(p.btn, 0, sizeof p.btn);
    }
    if (ImGui::IsItemHovered())
        ImGui::SetTooltip("On: buttons labelled like on an Xbox controller (A/B/X/Y) do the same thing.\n"
                          "Off: by position (bottom button = Confirm, as on Xbox).\n"
                          "PlayStation controllers are not affected.");
    if (!gPads.empty()) {
        for (auto& [id, p] : gPads)
            ImGui::TextDisabled("Controller: %s%s", p.name.c_str(), p.swapped && gByLabel ? " (Nintendo labels)" : "");
    } else {
        ImGui::TextDisabled("No controller connected");
    }

    bool cam = gArrowsCamera;
    if (ImGui::Checkbox("Arrow keys move the camera on the map (off: the cursor)", &cam)) {
        gArrowsCamera = cam;
        fe10_setting_set("input.arrows", cam ? "camera" : "cursor");
        fe10_settings_save();
    }
    if (!gBindings.profile().empty()) {
        const bool own = gBindings.customized();
        if (ImGui::Button(own ? "Use shared bindings" : "Customize for this controller")) {
            applyBindings(own ? gBindings.useShared() : gBindings.customize());
            loadMenuChord();
            fe10_settings_save();
        }
        if (gBindings.customized()) ImGui::TextDisabled("* differs from the shared bindings");
    }

    if (ImGui::BeginTable("bind", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_BordersInnerV)) {
        ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthFixed, 170.f);
        ImGui::TableSetupColumn("Keyboard / Mouse");
        ImGui::TableSetupColumn("Controller");
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 60.f);
        ImGui::TableHeadersRow();
        for (int a : kOrder) {
            ImGui::PushID(a);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(kActs[a].label);
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", actionHelp(a).c_str());
            for (int col = 0; col < 2; col++) {
                ImGui::TableNextColumn();
                ImGui::PushID(col);
                std::string txt;
                if (listening() && gRebind.action() == a && gRebind.column() == static_cast<Column>(col))
                    txt = col ? "Press a controller button..." : "Press a key (Esc: cancel)...";
                else {
                    txt = gBindings.text(a, static_cast<Column>(col));
                    if (txt.empty()) txt = "-";
                    if (col == 1 && gBindings.differs(a)) txt = "* " + txt;
                }
                if (ImGui::Button((txt + "###b").c_str(), ImVec2(-FLT_MIN, 0)))
                    gRebind.choose(a, static_cast<Column>(col));
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("Replace this binding or add another");
                ImGui::PopID();
            }
            ImGui::TableNextColumn();
            if (ImGui::SmallButton("Default")) {
                resetBinding(a);
                if (a == FE10_ACT_MENU) loadMenuChord();
                fe10_settings_save();
            }
            if (ImGui::IsItemHovered()) ImGui::SetTooltip(gBindings.customized()
                ? "Default key, shared controller binding" : "Default binding");
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    imguiRebindingPopup();
    if (ImGui::Button("Reset all bindings")) {
        applyBindings(gBindings.resetAll());
        loadMenuChord();
        fe10_settings_save();
    }
#if defined(__APPLE__)
    ImGui::PushTextWrapPos();
    ImGui::TextDisabled("Cmd+F or Cmd+Return also switch fullscreen. In this menu: controller D-pad + A navigate.");
    ImGui::PopTextWrapPos();
#else
    ImGui::PushTextWrapPos();
    ImGui::TextDisabled("Alt+Return also switches fullscreen. In this menu: controller D-pad + A navigate.");
    ImGui::PopTextWrapPos();
#endif
}

/* ---- mod menu page "Speed" ---- */
void fe10_input_speed_menu(void) {
    std::lock_guard lk{gMtx};
    static const float kF[] = {1.5f, 2.f, 3.f, 4.f, 0.f};
    static const char* kN[] = {"1.5x", "2x", "3x", "4x", "Max"};
    ImGui::TextUnformatted("Turbo speed:");
    for (int i = 0; i < 5; i++) {
        ImGui::SameLine();
        if (ImGui::RadioButton(kN[i], std::fabs(gTurboFactor - kF[i]) < 0.01f)) {
            gTurboFactor = kF[i];
            char b[16];
            snprintf(b, sizeof b, "%g", kF[i]);
            fe10_setting_set("speed.turbo_factor", kF[i] < 1.f ? "max" : b);
            fe10_settings_save();
            if (gTurboOn) applyTurbo(true);
        }
    }
    ImGui::PushTextWrapPos();
    ImGui::TextDisabled("Max pushes your computer to its limit (full load, more heat and power use) and mutes the sound.");
    ImGui::PopTextWrapPos();
    int mode = gTurboToggleMode ? 1 : 0;
    ImGui::TextUnformatted("Turbo key:");
    ImGui::SameLine();
    std::string tip = "Keyboard: " + bindText(FE10_ACT_TURBO, 0) + ", controller: " + bindText(FE10_ACT_TURBO, 1) + " (change under Controls)";
    if (ImGui::RadioButton("Hold", mode == 0)) mode = 0;
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tip.c_str());
    ImGui::SameLine();
    if (ImGui::RadioButton("Toggle", mode == 1)) mode = 1;
    if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", tip.c_str());
    if ((mode == 1) != gTurboToggleMode) {
        gTurboToggleMode = mode == 1;
        gTurboToggled = false;
        fe10_setting_set("speed.turbo_mode", gTurboToggleMode ? "toggle" : "hold");
        fe10_settings_save();
    }
}

} /* extern "C" */

/* ---------------- game-style menu pages (gamemenu.cpp) ---------------- */

extern "C" int fe10_input_chord_active(void) {
    std::lock_guard lk{gMtx};
    return gChordLatch ? 1 : 0;
}

extern "C" void fe10_input_cancel_rebind(void) {
    std::lock_guard lk{gMtx};
    gRebind.cancel();
}

extern "C" void fe10_input_reload(void) {
    std::lock_guard lk{gMtx};
    loadBindings();
    gTurboToggled = false;
    if (gTurboOn) applyTurbo(true);
}

namespace {
GRow reloading(GRow r) {
    auto s = r.set;
    r.set = [s](int i) {
        if (s) s(i);
        fe10_input_reload();
    };
    return r;
}

/* the Bindings page while a rebinding asks a question: it stands in for the list (gMtx held) */
void rowsRebindingQuestion(GRows& r) {
    const auto answer = [](const char* label, std::function<void()> act) {
        return grow_action(label, [act = std::move(act)] {
            std::lock_guard lk{gMtx};
            act();
        });
    };
    if (gRebind.step() == Rebinding::Step::Choose) {
        const int a = gRebind.action(), col = static_cast<int>(gRebind.column());
        r.push_back(grow_info(std::string(kActs[a].label) + ": " + bindText(a, col)));
        const auto listen = [](CaptureMode mode) {
            gRebind.listen(mode);
            gCapStart = nowMs();
            fe10_menu_sound("SFX_SYS_SELECT1");
        };
        r.push_back(answer("Replace", [listen] { listen(CaptureMode::Replace); }));
        r.push_back(answer("Add alternative", [listen] { listen(CaptureMode::Add); }));
    } else {
        r.push_back(grow_info(gRebind.question(gBindings)));
        const auto resolve = [](bool take) {
            commitBindings(gRebind.resolve(gBindings, take));
            fe10_menu_sound("SFX_SYS_SELECT1");
        };
        r.push_back(answer(gRebind.takeLabel(gBindings), [resolve] { resolve(true); }));
        r.push_back(answer("Keep both", [resolve] { resolve(false); }));
    }
    r.push_back(answer("Cancel", [] {
        gRebind.cancel();
        fe10_menu_sound("SFX_SYS_CANCEL1");
    }));
    r.back().dismiss = true;
}
} // namespace

/* the bound inputs of an action as menu text (col 0 keyboard, 1 controller), e.g. for help lines */
std::string fe10_input_bind_text(int a, int col) {
    std::lock_guard lk{gMtx};
    return bindText(a, col);
}

/* ---- the hint line at the bottom of the game-style menu ---- */
namespace {
std::string padText(const In& in, PadState::Style st) {
    static const struct { In::Kind kind; int code; const char* name[3]; } kNames[] = {   /* Xbox, PlayStation, Nintendo */
        {In::PadBtn, SDL_GAMEPAD_BUTTON_BACK, {"View", "Share", "-"}},
        {In::PadBtn, SDL_GAMEPAD_BUTTON_START, {"Menu", "Options", "+"}},
        {In::PadBtn, SDL_GAMEPAD_BUTTON_GUIDE, {"Xbox", "PS", "Home"}},
        {In::PadBtn, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, {"LB", "L1", "L"}},
        {In::PadBtn, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, {"RB", "R1", "R"}},
        {In::PadAxis, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, {"LT", "L2", "ZL"}},
        {In::PadAxis, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, {"RT", "R2", "ZR"}},
    };
    for (auto& n : kNames)
        if (n.kind == in.kind && n.code == in.code) return n.name[st];
    return inLabel(in);
}
/* the letter or shape on the button a binding means (the reverse of faceButton) */
char faceLabel(const PadState& p, int code) {
    for (int b = SDL_GAMEPAD_BUTTON_SOUTH; b <= SDL_GAMEPAD_BUTTON_NORTH; b++)
        if (faceButton(p, b) == code) return p.label[b];
    return 0;
}
GKey padKey(const Chord& c, const PadState& p) {
    GKey k;
    k.shape = GKey::Pill;
    for (const In& in : c) {
        const char l = in.kind == In::PadBtn ? faceLabel(p, in.code) : 0;
        if (l && c.size() == 1) {
            k.shape = l == 'c' ? GKey::Cross : l == 'o' ? GKey::Circle : l == 's' ? GKey::Square : l == 't' ? GKey::Triangle : GKey::Face;
            k.text = l;
            if (p.style == PadState::Xbox) k.color = l == 'A' ? 1 : l == 'B' ? 2 : l == 'X' ? 3 : 4;
            return k;
        }
        const std::string t = !l ? padText(in, p.style) : l == 'c' ? "Cross" : l == 'o' ? "Circle" : l == 's' ? "Square"
                            : l == 't' ? "Triangle" : std::string(1, l);
        k.text += (k.text.empty() ? "" : "+") + t;
    }
    return k;
}
} // namespace

std::vector<GKey> fe10_input_hint(int a, int b) {
    std::lock_guard lk{gMtx};
    std::vector<GKey> out;
    if (gLastDev == DEV_TOUCH || (gLastDev == DEV_NONE && fe10_touch_enabled())) return out;
    static const PadState kAny;
    auto it = gPads.find(gLastPad);
    const PadState& p = it != gPads.end() ? it->second : kAny;
    const Chord* first[2] = {};
    bool pad = gLastDev == DEV_PAD;
    if (pad && (bound(a, 1).empty() || (b >= 0 && bound(b, 1).empty()))) pad = false;   /* only on the keyboard */
    const int acts[2] = {a, b};
    for (int i = 0; i < 2; i++) {
        if (acts[i] < 0) continue;
        for (const Chord& c : bound(acts[i], pad ? 1 : 0))
            if (!first[i] || (!pad && !isKey(*first[i]) && isKey(c))) first[i] = &c;   /* a key before a mouse button */
    }
    if (pad && first[0] && first[1] && first[0]->size() == 1 && first[1]->size() == 1) {
        const In &x = first[0]->front(), &y = first[1]->front();
        auto is = [&](int m, int n) { return x.kind == In::PadBtn && y.kind == In::PadBtn && x.code == m && y.code == n; };
        GKey k;
        k.shape = GKey::Pill;
        if (is(SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_DOWN)) k.shape = GKey::DpadV;
        else if (is(SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_BUTTON_DPAD_RIGHT)) k.shape = GKey::DpadH;
        else if (x.kind == In::PadAxis && y.kind == In::PadAxis && x.code == y.code && x.code <= SDL_GAMEPAD_AXIS_RIGHTY)
            k.text = x.code <= SDL_GAMEPAD_AXIS_LEFTY ? "L-Stick" : "R-Stick";
        if (k.shape != GKey::Pill || !k.text.empty()) return {k};
    }
    for (int i = 0; i < 2; i++) {
        if (acts[i] < 0) continue;
        GKey k;
        k.text = "-";
        if (first[i] && pad) k = padKey(*first[i], p);
        else if (first[i]) k.text = chordName(*first[i], true);
        out.push_back(k);
    }
    return out;
}

/* the first key of an action, "" without one */
std::string fe10_input_key_name(int a) {
    std::lock_guard lk{gMtx};
    for (const Chord& c : bound(a, 0))
        if (isKey(c)) return chordName(c, true);
    return "";
}

void fe10_rows_turbo(GRows& r) {
    r.push_back(reloading(grow_choice("Turbo speed", "speed.turbo_factor", {"1.5", "2", "3", "4", "max"},
                                      {"1.5x", "2x", "3x", "4x", "Max"},
                                      "How fast the game runs while turbo is on. Max pushes your computer to its "
                                      "limit (full load, more heat and power use) and mutes the sound.")));
    {
        std::lock_guard lk{gMtx};
        static const float kF[] = {1.5f, 2.f, 3.f, 4.f, 0.f};
        for (int i = 0; i < 5; i++)
            if (std::fabs(gTurboFactor - kF[i]) < 0.01f) r.back().cur = i;
    }
    r.push_back(reloading(grow_choice("Turbo button", "speed.turbo_mode", {"hold", "toggle"}, {"Hold", "Toggle"},
                                      "Hold: turbo while the button is held. Toggle: press once to switch on, again to switch "
                                      "off. Keyboard: " + fe10_input_bind_text(FE10_ACT_TURBO, 0) +
                                          ", controller: " + fe10_input_bind_text(FE10_ACT_TURBO, 1) + ".",
                                      "toggle")));
}

void fe10_rows_controls(GRows& r) {
    r.push_back(reloading(grow_choice("Arrow keys (map)", "input.arrows", {"camera", "cursor"}, {"Camera", "Cursor"},
                                      "Camera: the arrow keys move the view and leave the cursor where it is. Cursor: they "
                                      "move the cursor. In menus they always move the cursor.", "camera")));
    r.push_back(reloading(grow_toggle("Custom bindings", "input.layer",
                                      "On: the bindings of this menu. Off: Aurora's own default mapping.", 1)));
    {
        GRow m;
        m.kind = GRow::Toggle;
        m.label = "Mouse control";
        m.names = {"Off", "On"};
        m.cur = fe10_mouse_enabled() ? 1 : 0;
        m.set = [](int v) { fe10_mouse_set(v, fe10_mouse_hover()); };
        m.help = "Left click moves the cursor to the tile or entry under the mouse and confirms. Off: left click is just Confirm.";
        r.push_back(m);
        GRow h = m;
        h.label = "Cursor follows the mouse";
        h.cur = fe10_mouse_hover() ? 1 : 0;
        h.enabled = m.cur != 0;
        h.set = [](int v) { fe10_mouse_set(fe10_mouse_enabled(), v); };
        h.help = "The map cursor and menu hand follow the mouse without clicking.";
        r.push_back(h);
        GRow g = m;
        g.label = "Gauntlet mouse pointer";
        g.cur = fe10_pointer_gauntlet() ? 1 : 0;
        g.set = [](int v) { fe10_pointer_set(v); };
        g.help = "Shows the game's gauntlet as the mouse pointer instead of the system arrow.";
        r.push_back(g);
    }
    r.push_back(reloading(grow_choice("Directions", "input.dpad", {"sideways", "upright"}, {"Sideways", "Upright"},
                                      "How screen directions map onto the Wii Remote's D-pad (sideways is the game's default).")));
    {
        GRow l = reloading(grow_choice("Nintendo controllers", "input.pad_labels", {"label", "position"}, {"By label", "By position"},
                                       "By label: A confirms and B cancels on a Switch controller too, as printed. "
                                       "By position: the bottom button confirms, as on Xbox."));
        auto s = l.set;
        l.set = [s](int i) {
            s(i);
            std::lock_guard lk{gMtx};
            for (auto& [id, p] : gPads) memset(p.btn, 0, sizeof p.btn);
        };
        r.push_back(l);
    }
    std::lock_guard lk{gMtx};
    if (gPads.empty()) r.push_back(grow_info("No controller connected."));
    for (auto& [id, p] : gPads)
        if (id != kSimulatedPad) r.push_back(grow_info("Controller: " + p.name + (p.swapped && gByLabel ? " (Nintendo labels)" : "")));
    std::string mk = bindText(FE10_ACT_MENU, 0), mp = bindText(FE10_ACT_MENU, 1);
    r.push_back(grow_info("This menu: " + mk + " / controller " + mp + " (button pairs: hold half a second)."));
}

/* one control on another page: shows its inputs, Confirm opens the page "Button Bindings" */
GRow fe10_input_control_row(int a) {
    std::lock_guard lk{gMtx};
    GRow g;
    g.kind = GRow::Section;
    g.label = kActs[a].label;
    const std::string all = bindText(a, 0) + " / " + bindText(a, 1);
    g.names = {fe10_gamemenu_value_fits(all) ? all : bindText(a, 0)};
    g.help = actionHelp(a) + " Now: " + all + ". Confirm opens Button Bindings.";
    g.act = fe10_gamemenu_bindings;
    return g;
}

/* page "Button Bindings": every control with its two columns, keys and controller */
void fe10_rows_bindings(GRows& r) {
    static int gBindCol = -1;   /* the column the player last used: 0 keys, 1 controller */
    std::lock_guard lk{gMtx};
    if (gBindCol < 0) gBindCol = gPads.empty() ? 0 : 1;
    /* the rows change with the rebinding's step: move the selection along once */
    static Rebinding::Step sDrawn = Rebinding::Step::Idle;
    const Rebinding::Step step = gRebind.step();
    const bool moved = step != sDrawn;
    sDrawn = step;
    if (step == Rebinding::Step::Choose || step == Rebinding::Step::Conflict) {
        rowsRebindingQuestion(r);
        r[1].focus = moved;   /* the first answer */
        return;
    }
    if (gUnsaved) r.push_back(grow_info("settings.ini could not be written: the change lasts until you quit.", true));
    const bool own = gBindings.customized();
    if (!gBindings.profile().empty()) {
        r.push_back(grow_action(own ? "Use shared bindings" : "Customize for this controller", [] {
            {
                std::lock_guard lk{gMtx};
                applyBindings(gBindings.customized() ? gBindings.useShared() : gBindings.customize());
                fe10_settings_save();
            }
            fe10_input_reload();
            fe10_menu_sound("SFX_SYS_SELECT1");
        }, own ? "Drop this controller's own buttons and follow the shared set again."
               : "Buttons changed from now on apply to this controller only."));
    }
    for (int a : kOrder) {
        GRow b;
        b.kind = GRow::Binding;
        b.label = kActs[a].label;
        b.names = {bindText(a, 0), (gBindings.differs(a) ? "* " : "") + bindText(a, 1)};
        b.cur = gBindCol;
        b.focus = moved && a == gRebind.action();
        b.set = [a](int v) {
            std::lock_guard lk{gMtx};
            gBindCol = v & 1;
            if (!(v & 0x10)) gRebind.choose(a, static_cast<Column>(gBindCol));
        };
        b.help = actionHelp(a) + " Left/Right: keys or controller. Confirm: replace the binding or add an alternative.";
        if (own) b.help += " *: differs from the shared set.";
        r.push_back(b);
    }
    static uint64_t asked;
    GRow d = grow_action("Reset all controls", [] {
        const bool sure = asked && nowMs() - asked < 5000;
        asked = sure ? 0 : nowMs();
        if (!sure) return;
        {
            std::lock_guard lk{gMtx};
            applyBindings(gBindings.resetAll());
            fe10_settings_save();
        }
        fe10_input_reload();
        fe10_menu_sound("SFX_SYS_SELECT1");
    }, "Every key and button back to the defaults. Asks once more.");
    if (asked && nowMs() - asked < 5000) d.names = {"Sure? Again"};
    r.push_back(d);
}
