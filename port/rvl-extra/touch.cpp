/* Touch overlay: a virtual sideways Wii Remote for iPhone/iPad (docs/port/IOS.md "Touch",
   docs/port/INPUT.md layers "virtual gamepad" and "touch gestures").

   Controls (positions in units of the window height, so they keep their size and shape on
   every aspect ratio; left column measured from the left edge, right column from the right):
     D-pad (left, bottom)    8-way; a finger may slide between directions
     2 (big), 1, A, B        right thumb cluster: 2 = confirm, 1 = cancel (FE10 sideways)
     -  +                    top left / top right
     menu button (top right) opens the mod menu (mods.cpp); while it is open, every other
                             touch goes to Dear ImGui as a touch-screen mouse
   Gestures on free screen space:
     drag                    holds the d-pad direction of the drag (relative to where the
                             finger went down) until the finger lifts: moves the map cursor
     tap                     2 (confirm)   (settings.ini [touch] tap = on | off)
     two-finger tap          1 (cancel)
   Wii d-pad orientation: with the remote held sideways, screen up is the remote's RIGHT
   button, screen left its UP button (settings.ini [touch] dpad = sideways | upright).

   settings.ini [touch]: overlay = auto | on | off (auto: always on iOS, elsewhere from the first
   touch), opacity = 0..100 (default 35), dpad = sideways | upright.

   Threads: SDL events arrive on the main thread (fe10_gfx_pump), the game reads the buttons in
   fe10_KPADRead on its own thread, the overlay is drawn on the game thread inside the ImGui
   frame (fe10_mods_frame). One mutex guards the finger table. */
#include "fe10/input.h"
#include "fe10/mods.h"
#include "fe10/gamemenu.h"

#include <imgui.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>

#include <algorithm>
#include <atomic>
#include <string>
#include <cmath>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

namespace {

enum Kind { kButton, kDpad, kMenu };
struct Control {
    const char* label;
    uint32_t mask;
    Kind kind;
    bool fromRight;   /* x measured from the right edge */
    float x, y, r;    /* centre and radius, in window heights */
};

/* the layout (window-height units) */
const Control kControls[] = {
    {"dpad", 0, kDpad, false, 0.23f, 0.70f, 0.165f},
    {"2", FE10_BTN_2, kButton, true, 0.115f, 0.69f, 0.085f},
    {"1", FE10_BTN_1, kButton, true, 0.29f, 0.80f, 0.068f},
    {"A", FE10_BTN_A, kButton, true, 0.29f, 0.58f, 0.058f},
    {"B", FE10_BTN_B, kButton, true, 0.13f, 0.47f, 0.052f},
    {"-", FE10_BTN_MINUS, kButton, false, 0.07f, 0.08f, 0.042f},
    {"+", FE10_BTN_PLUS, kButton, true, 0.19f, 0.08f, 0.042f},
    {"menu", 0, kMenu, true, 0.07f, 0.08f, 0.042f},
};
constexpr int kNumControls = sizeof kControls / sizeof kControls[0];
constexpr float kHitScale = 1.3f;        /* touch targets are larger than drawn */
constexpr float kDpadOuter = 1.7f;       /* a d-pad finger keeps steering up to this radius */
constexpr float kDragStart = 0.05f;      /* free drag: distance before it counts (heights) */
constexpr uint64_t kTapMs = 300;         /* two-finger tap: max duration */
constexpr uint64_t kPulseMs = 120;       /* how long a gesture's button is held */

struct Finger {
    SDL_FingerID id;
    bool active;
    int control;      /* index into kControls, -1: free (gesture) finger */
    float x, y;       /* normalised window position now */
    float sx, sy;     /* where it went down */
    uint64_t downMs;
    bool moved;
    bool imgui;       /* routed to Dear ImGui (menu open) */
};

std::mutex gMtx;
Finger gF[10];
float gAspect = 16.f / 9.f;              /* window width / height */
std::atomic<bool> gEnabled{false};
std::atomic<bool> gSeenTouch{false};
bool gUpright = false;
bool gTap = true;                        /* single tap on free space = confirm */
float gOpacity = 0.35f;
uint64_t gPulseUntil = 0;
uint32_t gPulseMask = 0;
/* two-finger tap tracking */
int gTapFingers = 0;
uint64_t gTapStart = 0;
bool gTapSpoiled = false;

uint64_t nowMs() { return SDL_GetTicks(); }

/* centre of a control in normalised window coordinates */
void centre(const Control& c, float& cx, float& cy) {
    cx = c.fromRight ? 1.f - c.x / gAspect : c.x / gAspect;
    cy = c.y;
}

/* distance in window heights between a normalised point and a control's centre */
float dist(const Control& c, float x, float y, float* dx = nullptr, float* dy = nullptr) {
    float cx, cy;
    centre(c, cx, cy);
    float ex = (x - cx) * gAspect, ey = y - cy;
    if (dx) *dx = ex;
    if (dy) *dy = ey;
    return std::sqrt(ex * ex + ey * ey);
}

int hit(float x, float y) {
    int best = -1;
    float bd = 1e9f;
    for (int i = 0; i < kNumControls; i++) {
        const Control& c = kControls[i];
        float d = dist(c, x, y);
        if (d <= c.r * kHitScale && d < bd) best = i, bd = d;
    }
    return best;
}

/* screen direction (dx right, dy down) -> Wii core d-pad bits */
uint32_t dirMask(float dx, float dy, bool eightWay) {
    float len = std::sqrt(dx * dx + dy * dy);
    if (len <= 0.f) return 0;
    float ang = std::atan2(-dy, dx);   /* 0 = right, +pi/2 = up */
    bool up, down, left, right;
    if (eightWay) {
        /* 8 sectors of 45 degrees, diagonals press two directions */
        int s = (int)std::lround(ang / (float)(M_PI / 4)) & 7;  /* 0 right, 2 up, 4 left, 6 down */
        right = s == 7 || s == 0 || s == 1;
        up = s >= 1 && s <= 3;
        left = s >= 3 && s <= 5;
        down = s >= 5 && s <= 7;
    } else {
        bool horiz = std::fabs(dx) >= std::fabs(dy);
        right = horiz && dx > 0;
        left = horiz && dx < 0;
        up = !horiz && dy < 0;
        down = !horiz && dy > 0;
    }
    uint32_t m = 0;
    if (gUpright) {
        if (up) m |= FE10_BTN_UP;
        if (down) m |= FE10_BTN_DOWN;
        if (left) m |= FE10_BTN_LEFT;
        if (right) m |= FE10_BTN_RIGHT;
    } else {   /* remote held sideways, d-pad under the left thumb */
        if (up) m |= FE10_BTN_RIGHT;
        if (down) m |= FE10_BTN_LEFT;
        if (left) m |= FE10_BTN_UP;
        if (right) m |= FE10_BTN_DOWN;
    }
    return m;
}

/* buttons held by one finger (gMtx held) */
uint32_t fingerMask(const Finger& f) {
    if (!f.active || f.imgui) return 0;
    if (f.control < 0) {
        if (!f.moved) return 0;
        return dirMask((f.x - f.sx) * gAspect, f.y - f.sy, false);
    }
    const Control& c = kControls[f.control];
    if (c.kind == kButton) return c.mask;
    if (c.kind == kDpad) {
        float dx, dy;
        float d = dist(c, f.x, f.y, &dx, &dy);
        if (d < c.r * 0.22f || d > c.r * kDpadOuter) return 0;
        return dirMask(dx, dy, true);
    }
    return 0;
}

uint32_t heldLocked() {
    uint32_t m = 0;
    for (const Finger& f : gF) m |= fingerMask(f);
    if (nowMs() < gPulseUntil) m |= gPulseMask;
    return m;
}

void pulse(uint32_t mask) {
    gPulseMask = mask;
    gPulseUntil = nowMs() + kPulseMs;
}

Finger* find(SDL_FingerID id) {
    for (Finger& f : gF)
        if (f.active && f.id == id) return &f;
    return nullptr;
}

/* Dear ImGui as a touch-screen mouse while the mod menu is open (main thread, like Aurora's
   own ImGui event processing) */
void imguiTouch(float x, float y, int button) {
    if (!ImGui::GetCurrentContext()) return;
    ImGuiIO& io = ImGui::GetIO();
    io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
    io.AddMousePosEvent(x * io.DisplaySize.x, y * io.DisplaySize.y);
    if (button >= 0) io.AddMouseButtonEvent(0, button != 0);
}

void down(SDL_FingerID id, float x, float y) {
    Finger* f = nullptr;
    for (Finger& g : gF)
        if (!g.active) { f = &g; break; }
    if (!f) return;
    *f = Finger{id, true, hit(x, y), x, y, x, y, nowMs(), false, false};
    if (f->control >= 0 && kControls[f->control].kind == kMenu) {
        fe10_mods_menu_toggle();
        return;
    }
    if (fe10_mods_menu_open()) {
        f->imgui = true;
        f->control = -1;
        imguiTouch(x, y, 1);
        return;
    }
    if (f->control < 0) {
        if (gTapFingers == 0) gTapStart = nowMs(), gTapSpoiled = false;
        gTapFingers++;
    } else {
        gTapSpoiled = true;
    }
}

void motion(SDL_FingerID id, float x, float y) {
    Finger* f = find(id);
    if (!f) return;
    f->x = x;
    f->y = y;
    if (f->imgui) {
        imguiTouch(x, y, -1);
        return;
    }
    float dx = (x - f->sx) * gAspect, dy = y - f->sy;
    if (f->control < 0 && !f->moved && std::sqrt(dx * dx + dy * dy) > kDragStart) {
        f->moved = true;
        gTapSpoiled = true;
    }
    /* a button finger that slides onto another button takes that one (thumb rolls) */
    if (f->control >= 0 && kControls[f->control].kind == kButton) {
        int h = hit(x, y);
        if (h >= 0 && kControls[h].kind == kButton) f->control = h;
    }
}

void up(SDL_FingerID id, float x, float y) {
    Finger* f = find(id);
    if (!f) return;
    if (f->imgui) imguiTouch(x, y, 0);
    else if (f->control < 0) {
        /* two free fingers down and up again quickly, without dragging: 1 (cancel) */
        int peak = 0;
        for (const Finger& g : gF) peak += g.active && g.control < 0 && !g.imgui;
        static int sPeak;
        sPeak = peak > sPeak ? peak : sPeak;
        if (--gTapFingers <= 0) {
            gTapFingers = 0;
            if (!gTapSpoiled && sPeak >= 2 && nowMs() - gTapStart <= kTapMs) pulse(FE10_BTN_1);
            /* one free finger, short, not dragged: 2 (confirm) */
            else if (gTap && !gTapSpoiled && sPeak == 1 && nowMs() - gTapStart <= kTapMs) pulse(FE10_BTN_2);
            sPeak = 0;
        }
    }
    f->active = false;
}

/* FE10_TOUCH_SIM="F:X,Y[:N];..." */
void simulate(int frame) {
    static const char* spec = getenv("FE10_TOUCH_SIM");
    static int left[16];
    if (!spec) return;
    int idx = 0;
    for (const char* p = spec; *p && idx < 16; idx++) {
        int f = atoi(p);
        float x = 0, y = 0;
        int n = 20;
        const char* c = strchr(p, ':');
        if (!c) break;
        sscanf(c + 1, "%f,%f", &x, &y);
        const char* c2 = strchr(c + 1, ':');
        const char* semi = strchr(p, ';');
        if (c2 && (!semi || c2 < semi)) n = atoi(c2 + 1);
        SDL_FingerID id = 0xF000 + idx;
        if (frame == f) {
            fprintf(stderr, "fe10: touch sim finger %d at %.2f,%.2f for %d frames\n", idx, x, y, n);
            down(id, x, y);
            left[idx] = n;
        } else if (left[idx] > 0 && --left[idx] == 0) {
            up(id, x, y);
        }
        if (!semi) break;
        p = semi + 1;
    }
}

ImU32 col(float a, bool pressed) {
    float o = gOpacity * (pressed ? 1.8f : 1.f);
    if (o > 0.9f) o = 0.9f;
    return IM_COL32(255, 255, 255, (int)(255 * o * a));
}

void label(ImDrawList* dl, ImVec2 c, float size, const char* s, ImU32 color) {
    ImFont* font = ImGui::GetFont();
    ImVec2 ts = font->CalcTextSizeA(size, FLT_MAX, 0.f, s);
    dl->AddText(font, size, ImVec2(c.x - ts.x * 0.5f, c.y - ts.y * 0.5f), color, s);
}

} // namespace

extern "C" {

void fe10_touch_init(void) {
    const char* mode = fe10_setting("touch.overlay", "auto");
#if defined(FE10_IOS)
    bool on = strcmp(mode, "off") != 0;
#else
    bool on = strcmp(mode, "on") == 0;
#endif
    if (getenv("FE10_TOUCH_SIM")) on = true;
    gEnabled = on;
    gUpright = strcmp(fe10_setting("touch.dpad", "sideways"), "upright") == 0;
    gOpacity = fe10_setting_int("touch.opacity", 35) / 100.f;
    gTap = fe10_setting_bool("touch.tap", 1) != 0;
}

/* mod menu page "Touch" */
void fe10_touch_menu(void) {
    const char* mode = fe10_setting("touch.overlay", "auto");
    int m = strcmp(mode, "on") == 0 ? 1 : strcmp(mode, "off") == 0 ? 2 : 0;
    ImGui::TextUnformatted("Touch controls:");
    static const char* kM[] = {"Auto", "On", "Off"};
    static const char* kV[] = {"auto", "on", "off"};
    for (int i = 0; i < 3; i++) {
        ImGui::SameLine();
        if (ImGui::RadioButton(kM[i], m == i)) {
            fe10_setting_set("touch.overlay", kV[i]);
            fe10_settings_save();
            gEnabled = i == 1 || (i == 0 && gSeenTouch.load());
#if defined(FE10_IOS)
            if (i == 0) gEnabled = true;
#endif
        }
    }
    int op = (int)(gOpacity * 100.f + 0.5f);
    if (ImGui::SliderInt("Opacity", &op, 10, 90, "%d %%")) {
        gOpacity = op / 100.f;
        fe10_setting_set_int("touch.opacity", op);
        fe10_settings_save();
    }
    bool tap = gTap;
    if (ImGui::Checkbox("Tap = Confirm", &tap)) {
        gTap = tap;
        fe10_setting_set("touch.tap", tap ? "on" : "off");
        fe10_settings_save();
    }
    ImGui::TextDisabled("Swipe = hold direction, two-finger tap = Cancel.");
    ImGui::TextDisabled("Pinch zoom will come with the map camera hook.");
}

void fe10_touch_event(const void* ev) {
    const SDL_Event* e = (const SDL_Event*)ev;
    switch (e->type) {
    case SDL_EVENT_FINGER_DOWN:
    case SDL_EVENT_FINGER_MOTION:
    case SDL_EVENT_FINGER_UP:
    case SDL_EVENT_FINGER_CANCELED:
        break;
    default:
        return;
    }
    if (!gSeenTouch.exchange(true) && strcmp(fe10_setting("touch.overlay", "auto"), "off") != 0) gEnabled = true;
    if (!gEnabled) return;
    std::lock_guard lk{gMtx};
    if (SDL_Window* w = SDL_GetWindowFromID(e->tfinger.windowID)) {
        int ww = 0, wh = 0;
        SDL_GetWindowSize(w, &ww, &wh);
        if (ww > 0 && wh > 0) gAspect = (float)ww / (float)wh;
    }
    float x = e->tfinger.x, y = e->tfinger.y;
    if (e->type == SDL_EVENT_FINGER_DOWN) down(e->tfinger.fingerID, x, y);
    else if (e->type == SDL_EVENT_FINGER_MOTION) motion(e->tfinger.fingerID, x, y);
    else up(e->tfinger.fingerID, x, y);
}

void fe10_touch_frame(int frame) {
    if (!getenv("FE10_TOUCH_SIM")) return;
    std::lock_guard lk{gMtx};
    simulate(frame);
}

uint32_t fe10_touch_buttons(void) {
    if (!gEnabled) return 0;
    std::lock_guard lk{gMtx};
    if (fe10_mods_menu_open()) return 0;
    return heldLocked();
}

int fe10_touch_enabled(void) { return gEnabled ? 1 : 0; }

void fe10_touch_draw(void) {
    if (!gEnabled) return;
    std::lock_guard lk{gMtx};
    ImGuiIO& io = ImGui::GetIO();
    float H = io.DisplaySize.y, W = io.DisplaySize.x;
    if (H <= 0 || W <= 0) return;
    gAspect = W / H;
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    uint32_t held = heldLocked();
    bool menu = fe10_mods_menu_open();
    for (int i = 0; i < kNumControls; i++) {
        const Control& c = kControls[i];
        if (menu && c.kind != kMenu) continue;
        float nx, ny;
        centre(c, nx, ny);
        ImVec2 p(nx * W, ny * H);
        float r = c.r * H;
        float th = H * 0.004f;
        if (c.kind == kButton) {
            bool on = (held & c.mask) != 0;
            dl->AddCircleFilled(p, r, col(0.35f, on), 40);
            dl->AddCircle(p, r, col(1.f, on), 40, th);
            label(dl, p, r * 1.1f, c.label, col(2.2f, on));
        } else if (c.kind == kMenu) {
            dl->AddCircleFilled(p, r, col(0.35f, menu), 32);
            dl->AddCircle(p, r, col(1.f, menu), 32, th);
            for (int k = -1; k <= 1; k++)   /* three bars */
                dl->AddLine(ImVec2(p.x - r * 0.45f, p.y + k * r * 0.32f), ImVec2(p.x + r * 0.45f, p.y + k * r * 0.32f),
                            col(2.2f, menu), th * 1.5f);
        } else {
            dl->AddCircleFilled(p, r, col(0.25f, false), 48);
            dl->AddCircle(p, r, col(1.f, false), 48, th);
            /* four arrows; a direction lights up when it is held (in screen terms) */
            uint32_t sUp = gUpright ? FE10_BTN_UP : FE10_BTN_RIGHT, sDown = gUpright ? FE10_BTN_DOWN : FE10_BTN_LEFT;
            uint32_t sLeft = gUpright ? FE10_BTN_LEFT : FE10_BTN_UP, sRight = gUpright ? FE10_BTN_RIGHT : FE10_BTN_DOWN;
            struct { float dx, dy; uint32_t m; } arrows[] = {{0, -1, sUp}, {0, 1, sDown}, {-1, 0, sLeft}, {1, 0, sRight}};
            for (auto& a : arrows) {
                ImVec2 tip(p.x + a.dx * r * 0.85f, p.y + a.dy * r * 0.85f);
                ImVec2 base(p.x + a.dx * r * 0.45f, p.y + a.dy * r * 0.45f);
                ImVec2 side(-a.dy * r * 0.22f, a.dx * r * 0.22f);
                dl->AddTriangleFilled(tip, ImVec2(base.x + side.x, base.y + side.y), ImVec2(base.x - side.x, base.y - side.y),
                                      col(1.6f, (held & a.m) != 0));
            }
        }
    }
}

} /* extern "C" */

/* game-style menu page "Touch" (gamemenu.cpp) */
void fe10_rows_touch(GRows& r) {
    GRow m = grow_choice("Touch controls", "touch.overlay", {"auto", "on", "off"}, {"Auto", "On", "Off"},
                         "Auto: the on-screen buttons appear after the first touch.");
    m.set = [](int i) {
        static const char* kV[] = {"auto", "on", "off"};
        fe10_setting_set("touch.overlay", kV[i]);
        fe10_settings_save();
        gEnabled = i == 1 || (i == 0 && gSeenTouch.load());
#if defined(FE10_IOS)
        if (i == 0) gEnabled = true;
#endif
    };
    r.push_back(m);
    GRow o;
    o.kind = GRow::Choice;
    o.label = "Opacity";
    for (int p = 10; p <= 90; p += 10) o.names.push_back(std::to_string(p) + " %");
    o.cur = std::clamp((int)(gOpacity * 10.f + 0.5f) - 1, 0, 8);
    o.set = [](int i) {
        gOpacity = (i + 1) / 10.f;
        fe10_setting_set_int("touch.opacity", (i + 1) * 10);
        fe10_settings_save();
    };
    o.help = "How visible the on-screen buttons are.";
    r.push_back(o);
    GRow t = grow_toggle("Tap = Confirm", "touch.tap", "A tap on the picture presses Confirm.", 1);
    t.set = [](int v) {
        gTap = v != 0;
        fe10_setting_set("touch.tap", v ? "on" : "off");
        fe10_settings_save();
    };
    r.push_back(t);
    r.push_back(grow_info("Swipe = hold a direction, two-finger tap = Cancel."));
}
