/* Mouse pointing for the map and the map menus (docs/port/INPUT.md "Mouse").

   Map: the tile highlight pass of the map (rL mapTerrainOverlayDraw) draws every tile as a quad in world
   space, tile (x, y) = [x, x+1] x [y, y+1] at the heights of the map grid (mapGridCornerHeightChecked corner,
   mapGridCellHeightAverage centre), with the camera's view matrix and GX projection. fe10_mouse_map_drawn
   (called there) keeps a copy of view, projection and viewport. The cursor code (rH
   mapCursorUpdate) asks fe10_mouse_cursor for a tile: the mouse position goes through the same
   transform backwards (every tile's quad is projected and hit-tested, nearest wins).

   - hover: when the mouse moved, the cursor jumps to the tile under it (settings.ini
     [input] mouse_hover = on|off).
   - left click on the map: the cursor jumps to the tile, then the click reaches the game as
     the button bound to "Mouse Left" (default Confirm = Wii 2) one frame later, so the game
     selects what is under the mouse. Outside the map (no cursor control: menus, dialogs) the
     click is a plain button press.
   - map menus (rK MenuProc: unit commands, map menu): fe10_mouse_menu moves the menu cursor to
     the entry under the mouse (hover) before the click confirms it.
   [input] mouse = on|off switches all of it; off = the old behaviour (click = button only).

   Threads: SDL events on the main thread (fe10_mouse_motion, fe10_mouse_left), everything else
   on the game thread. One mutex. */
#include "fe10/input.h"
#include "fe10/mods.h"

#include <aurora/math.hpp>
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>

#include <algorithm>
#ifndef _WIN32
#include <dlfcn.h>
#endif
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include "fe10/names.h"

namespace aurora::vi {
Vec2<uint32_t> configured_fb_size() noexcept;
}

extern "C" {
float mapGridCornerHeightChecked(void* map, int x, int y, int corner);   /* tile corner height (rH) */
uint8_t mapCellTerrainId(void* map, signed char x, signed char y); /* tile terrain id; 0xA7 blocks the cursor */
extern uint8_t lbl_803EC898[];                            /* Map: w, h, x0 y0 x1 y1 */
extern uint8_t lbl_803CAB38[];                            /* GameData: cursor target +0x934/+0x938 */
extern uint8_t lbl_803CA870[];                            /* UnitCmdState (rC): action id +0x0C */
extern uint32_t lbl_804CB700;                             /* map state flags (0x80 cursor locked, 0x400 restricted, 0x20 / 0x800 see demo()) */
extern uint8_t lbl_803E7320[];                            /* tile list of the current map selection (rK) */
void mapCameraTargetSet(void* gameData, float x, float y);       /* sets the camera target (+0x93C/+0x940) and its height (+0x94C) */
void* gCameraGetActive(void);                                  /* map camera: +0x108 its yaw in degrees */
void* recordListFindByPair(void* list, signed char x, signed char y); /* its entry for a tile, or null */
}

namespace {

std::mutex gM;
bool gEnabled = true, gHover = true, gLoaded;
const bool gTrace = getenv("FE10_TRACE_MOUSE") != nullptr;

/* main thread: last position, normalised to the content frame (0..1; outside = off the picture) */
float gU = -1, gV = -1;
unsigned gMoveSerial, gUsedSerial;   /* one serial for map and menus: a move is used once */

/* game thread */
int gFrame;
int gCamFrame = -1000, gHookFrame = -1000, gMenuFrame = -1000;
float gView[3][4], gProj[7], gVp[6], gFbW = 608, gFbH = 456;
/* the mouse placed the cursor: camera target kept in gCam (x, y, height) */
bool gOwn;
float gCam[3], gLastX, gLastY;
/* camera keys (the arrow keys, input.cpp cameraKeys): they move the camera target over the map in
   the screen's directions while the cursor stays. The view stays there until the cursor changes
   its cell, or until a button is pressed while the cursor is out of the picture: then the game's
   camera glides back to it. */
bool gPanned;               /* gOwn, and the camera keys moved it: no sliding back to the cursor */
bool gByMouse;              /* the mouse was the last to place the cursor: it follows the tile under the
                               resting pointer while the map glides */
float gPanX, gPanY;         /* -1..1, right / up on the picture */
int gFreeFrame = -1000;     /* the player moves the map cursor (free or move target, not target choice) */
int gFollowFrame = -1000;   /* the camera keys moved the view: the pointer is over another tile */

/* click: Pending (waiting for the cursor hook) -> Ready (cursor placed) -> Press (button held) */
enum { kIdle, kPending, kReady, kPress } gClick = kIdle;
bool gPhysDown;
int gClickFrame, gPressFrame;
float gClickU, gClickV;

/* menu gauntlet chase (fe10_mouse_hand / fe10_mouse_pad) */
struct Hand { float x, y; int born; };
Hand gCur[4], gPrev[4];     /* gauntlets drawn in frame gCurFrame / the frame before (2D, 608 x 448) */
int gCurN, gPrevN, gCurFrame = -1000, gPrevFrame = -1000;
Hand gHand;                 /* the active gauntlet */
int gHandFrame = -1000;     /* last frame any gauntlet was drawn */
int gHandsSeen;             /* gauntlets on screen right now */
struct Chase {
    bool on, click, horiz;
    float tx, ty;
    int dir, pressFrame;    /* -1 up/left, 1 down/right, 0 no press out */
    float atPress, last;    /* position along the axis */
    int stillFrame;
} gChase;
float gRow = 0, gCol = 0;   /* learnt row height / column width, 0 = unknown */
/* indexed chase: screens that know their own cells (trade: side x slot) report the cursor
   cell and the cell under the mouse; d-pad presses walk the cursor there */
struct Idx {
    bool on, click;
    int ta, tb, ca, cb, frame;
    int dir, pressFrame, atA, atB;   /* dir 0 up 1 down 2 left 3 right, -1 none */
} gIdx = {false, false, 0, 0, 0, 0, -1000, -1, 0, 0, 0};
int gOptFrame = -1000;
int gEdgeDir = -1, gEdgeFrame = -1000;   /* edge click: screen left/right press */
int gWheelDir = -1, gWheelFrame = -1000; /* wheel notch: screen up/down press */      /* the options list was drawn (rF optionMenuRowsDraw) */
int gStepFrame = -1000;     /* a click on an option value: one press right from here */
int gStepDir = 1;           /* that press: 1 = screen right, -1 = screen left */
bool gBlocked;              /* the last press did not move the gauntlet (a number prompt, a
                               dialog over the list): no chase until the gauntlet moves */
Hand gBlockAt;
void handTrace(const char* what) {
    if (gTrace)
        fprintf(stderr, "fe10: mouse hand %s: hand %.0f,%.0f target %.0f,%.0f %s row %.0f col %.0f, %d on screen (frame %d)\n", what,
                gHand.x, gHand.y, gChase.tx, gChase.ty, gChase.horiz ? "horizontal" : "vertical", gRow, gCol, gHandsSeen, gFrame);
}

void load() {
    if (gLoaded) return;
    gLoaded = true;
    gEnabled = fe10_setting_bool("input.mouse", 1) != 0;
    gHover = fe10_setting_bool("input.mouse_hover", 1) != 0;
}

/* window position (points) -> content frame, like Aurora's aspect-fit presentation */
void toContent(float x, float y, float winW, float winH, float& u, float& v) {
    uint32_t rw = 0, rh = 0;
    AuroraGetRenderSize(&rw, &rh);
    float ca = rw && rh ? (float)rw / (float)rh : winW / winH;
    float wa = winW / winH;
    float fx = 1, fy = 1;
    if (wa > ca) fx = ca / wa;
    else fy = wa / ca;
    u = (x / winW - (1 - fx) * 0.5f) / fx;
    v = (y / winH - (1 - fy) * 0.5f) / fy;
}

/* world -> logical frame buffer pixels; false behind the camera */
bool project(float x, float y, float z, float& sx, float& sy, float& depth) {
    float ex = gView[0][0] * x + gView[0][1] * y + gView[0][2] * z + gView[0][3];
    float ey = gView[1][0] * x + gView[1][1] * y + gView[1][2] * z + gView[1][3];
    float ez = gView[2][0] * x + gView[2][1] * y + gView[2][2] * z + gView[2][3];
    float cx, cy, w;
    if (gProj[0] == 0.f) {   /* perspective */
        cx = gProj[1] * ex + gProj[2] * ez;
        cy = gProj[3] * ey + gProj[4] * ez;
        w = -ez;
        if (w < 1e-4f) return false;
    } else {
        cx = gProj[1] * ex + gProj[2];
        cy = gProj[3] * ey + gProj[4];
        w = 1.f;
    }
    sx = gVp[0] + (cx / w + 1.f) * 0.5f * gVp[2];
    sy = gVp[1] + (1.f - cy / w) * 0.5f * gVp[3];
    depth = -ez;
    return true;
}

float cross(float ax, float ay, float bx, float by, float px, float py) { return (bx - ax) * (py - ay) - (by - ay) * (px - ax); }
bool inTri(float px, float py, const float* a, const float* b, const float* c) {
    float d1 = cross(a[0], a[1], b[0], b[1], px, py);
    float d2 = cross(b[0], b[1], c[0], c[1], px, py);
    float d3 = cross(c[0], c[1], a[0], a[1], px, py);
    bool neg = d1 < 0 || d2 < 0 || d3 < 0, pos = d1 > 0 || d2 > 0 || d3 > 0;
    return !(neg && pos);
}

/* tile under content position (u, v); false when none */
bool pick(float u, float v, int& tx, int& ty) {
    if (u < 0 || u > 1 || v < 0 || v > 1) return false;
    float px = u * gFbW, py = v * gFbH;
    int32_t w = *(int32_t*)lbl_803EC898, h = *(int32_t*)(lbl_803EC898 + 4);
    signed char* b = (signed char*)lbl_803EC898 + 8;   /* x0 y0 x1 y1 */
    int x0 = b[0], y0 = b[1], x1 = b[2], y1 = b[3];
    if (w <= 0 || w > 64 || h <= 0 || h > 64) return false;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > w) x1 = w;
    if (y1 > h) y1 = h;
    float best = 1e30f;
    bool hit = false;
    for (int y = y0; y < y1; y++)
        for (int x = x0; x < x1; x++) {
            float s[4][2], d[4];
            static const int ox[4] = {0, 1, 0, 1}, oy[4] = {0, 0, 1, 1};
            bool ok = true;
            for (int k = 0; k < 4 && ok; k++)
                ok = project((float)(x + ox[k]), (float)(y + oy[k]), mapGridCornerHeightChecked(lbl_803EC898, x, y, k), s[k][0], s[k][1], d[k]);
            if (!ok) continue;
            if (!inTri(px, py, s[0], s[1], s[3]) && !inTri(px, py, s[0], s[3], s[2])) continue;
            float dd = d[0] + d[1] + d[2] + d[3];
            if (dd < best) best = dd, tx = x, ty = y, hit = true;
        }
    return hit;
}

void parseSim(int frame) {
    /* FE10_MOUSE_SIM="F:U,V[:c];..." from frame F the mouse is at content position U,V
       (0..1 of the picture); ":c" also clicks (held 4 frames), ":u"/":d" turns the wheel one notch */
    static const char* spec = getenv("FE10_MOUSE_SIM");
    static int releaseAt = -1;
    if (!spec) return;
    if (frame == releaseAt) gPhysDown = false, releaseAt = -1;
    for (const char* p = spec; *p;) {
        int f = atoi(p);
        const char* c = strchr(p, ':');
        const char* e = strchr(p, ';');
        if (!e) e = p + strlen(p);
        if (c && c < e && f == frame) {
            float u = 0, v = 0;
            char cl = 0;
            sscanf(c + 1, "%f,%f:%c", &u, &v, &cl);
            gU = u, gV = v;
            gMoveSerial++;
            fprintf(stderr, "fe10: mouse sim %.3f,%.3f%s (frame %d)\n", u, v, cl == 'c' ? " click" : "", frame);
            if ((cl == 'u' || cl == 'd') && gEnabled && gFrame - gHookFrame > 2) gWheelDir = cl == 'u' ? 0 : 1, gWheelFrame = gFrame;   /* wheel notch */
            if (cl == 'c' && gEnabled) {
                gPhysDown = true;
                gClick = kPending, gClickFrame = gFrame, gClickU = u, gClickV = v;
                releaseAt = frame + 4;
            }
        }
        p = *e ? e + 1 : e;
    }
}

} // namespace

extern "C" {

/* ---- main thread (input.cpp) ---- */
void fe10_mouse_motion(float x, float y, float winW, float winH) {
    if (winW <= 0 || winH <= 0) return;
    std::lock_guard lk{gM};
    float u, v;
    toContent(x, y, winW, winH, u, v);
    if (u == gU && v == gV) return;
    gU = u, gV = v;
    gMoveSerial++;
}

/* left button; true = handled here (input.cpp then leaves its own button state alone) */
int fe10_mouse_left(int down, float x, float y, float winW, float winH) {
    std::lock_guard lk{gM};
    load();
    if (!gEnabled) return 0;
    gPhysDown = down != 0;
    if (down && winW > 0 && winH > 0) {
        toContent(x, y, winW, winH, gClickU, gClickV);
        gU = gClickU, gV = gClickV;
        gClick = kPending;
        gClickFrame = gFrame;
    }
    return 1;
}

/* ---- game thread ---- */
void fe10_mouse_frame(void) {
    std::lock_guard lk{gM};
    load();
    gFrame++;
    parseSim(gFrame);
}

/* is "Mouse Left" held as far as the bindings are concerned (fe10_input_port_buttons) */
int fe10_mouse_left_held(void) {
    std::lock_guard lk{gM};
    if (!gEnabled) return 0;
    switch (gClick) {
    case kIdle: return 0;
    case kPending:
        /* nobody places a cursor (menus, dialogs) or the hook missed it: plain click */
        if (gFrame - gHookFrame > 1 && gFrame - gMenuFrame > 1 && gFrame - gHandFrame > 3) {
            /* ... except on the left/right edge of the picture: the page arrows of the status
               screen and other pagers (d-pad left/right) */
            if (gClickU < 0.08f || gClickU > 0.92f) {
                gEdgeDir = gClickU < 0.5f ? 2 : 3, gEdgeFrame = gFrame;
                gClick = kIdle;
                if (gTrace) fprintf(stderr, "fe10: mouse edge click -> %s (frame %d)\n", gEdgeDir == 2 ? "left" : "right", gFrame);
                return 0;
            }
            gClick = kReady;
        }
        else if (gFrame - gClickFrame > 4) gClick = kReady;
        else return 0;
        [[fallthrough]];
    case kReady:
        gClick = kPress, gPressFrame = gFrame;
        gUsedSerial = gMoveSerial;   /* the click position is used up */
        if (gTrace) fprintf(stderr, "fe10: mouse click -> button (frame %d)\n", gFrame);
        return 1;
    case kPress:
        if (!gPhysDown && gFrame - gPressFrame >= 2) { gClick = kIdle; return 0; }
        return 1;
    }
    return 0;
}

/* ---- the menu gauntlet (rO cursorArrowBounceDraw / cursorArrowDraw, used by most 2D menus: base, shops,
   battle preparations, ...). Those menus have no common entry layout, but they all draw the
   gauntlet at the entry they point at. Hover/click "chases" the gauntlet: one d-pad press up or
   down at a time until it points at the row under the mouse (row height learnt from the
   gauntlet's own steps), then a click confirms. ---- */
void fe10_mouse_hand(int x, int y, const float* m) {
    if (x < -500 || y < -500) return;   /* parked off screen (-1000) */
    std::lock_guard lk{gM};
    float X = (float)x, Y = (float)y + 15.f;   /* the middle of the row the gauntlet points at (shop list, base submenu) */
    if (m) {
        float tx = m[0] * X + m[1] * Y + m[3], ty = m[4] * X + m[5] * Y + m[7];
        X = tx, Y = ty;
    }
    if (gCurFrame != gFrame) {
        if (gCurFrame == gFrame - 1) memcpy(gPrev, gCur, sizeof gCur), gPrevN = gCurN, gPrevFrame = gCurFrame;
        gCurN = 0, gCurFrame = gFrame;
    }
    if (gCurN >= 4) return;
    /* the same gauntlet as last frame (it slides a few units per frame): keep its age */
    int born = gFrame;
    for (int i = 0; i < gPrevN; i++)
        if (gPrevFrame >= gFrame - 2 && std::fabs(gPrev[i].x - X) < 40 && std::fabs(gPrev[i].y - Y) < 40) born = gPrev[i].born;
    if (gTrace && born == gFrame) {
#ifdef _WIN32
        void* ra = __builtin_return_address(1);
        fprintf(stderr, "fe10: mouse hand new at %.0f,%.0f (raw %d,%d, frame %d) from %p\n", X, Y, x, y, gFrame, ra);
#else
        Dl_info di{};
        void* ra = __builtin_return_address(1);   /* who drew the gauntlet (cursorArrowBounceDraw's caller) */
        fprintf(stderr, "fe10: mouse hand new at %.0f,%.0f (raw %d,%d, frame %d) from %s\n", X, Y, x, y, gFrame,
                dladdr(ra, &di) && di.dli_sname ? di.dli_sname : "?");
#endif
    }
    gCur[gCurN++] = {X, Y, born};
    gHandFrame = gFrame;
}

/* the newest gauntlet of the last drawn frame (2D, y = middle of its row); 0 = none */
int fe10_mouse_hand_pos(float* x, float* y) {
    std::lock_guard lk{gM};
    const Hand* hs = gCurFrame < gFrame ? gCur : gPrev;
    int n = gCurFrame < gFrame ? gCurN : gPrevN;
    int hf = gCurFrame < gFrame ? gCurFrame : gPrevFrame;
    if (n == 0 || gFrame - hf > 2) return 0;
    int ai = 0;
    for (int i = 1; i < n; i++)
        if (hs[i].born >= hs[ai].born) ai = i;
    *x = hs[ai].x, *y = hs[ai].y;
    return 1;
}

/* ---- map selections without cursor control (attack/staff/trade target, rescue, ...): the d-pad
   jumps the map cursor between the candidates. A click (or, once a press has moved the cursor
   in this mode, a hover) on a tile presses the d-pad toward it, one press at a time, until the
   cursor is on that tile; then the click confirms. When a press does not move the cursor (a
   talk scene on the map) the click is a plain Confirm. ---- */
}   /* extern "C" */
namespace {
struct Cycle {
    bool on, click, ok;     /* ok: a press moved the cursor in this mode */
    int tx, ty, presses, dir, pressFrame;
    float cx, cy;           /* cursor when the press went out */
} gCyc;
/* A tutorial demonstration runs (rD scriptSeqini sets 0x890): its script plays the pad itself
   (TutPadActor, rD buttonActUpdate: 0x20 set, the lock 0x80 cleared, the real pad wiped every frame).
   The mouse does not go through the pad when it places a cursor, so it would move the script's
   cursor and menus: the next scripted press then lands somewhere else and the game can hang.
   Until the demonstration is over nothing is pointed at; a click is the plain button (texts). */
bool demo() {
    if (!(lbl_804CB700 & 0x820)) return false;
    gUsedSerial = gMoveSerial;
    if (gClick == kPending) gClick = kReady, gClickFrame = gFrame;
    gChase.on = gCyc.on = gIdx.on = gOwn = gPanned = gByMouse = false;   /* gOwn: the camera is the script's */
    return true;
}

uint32_t cycBtn(int dir) {   /* 0 up 1 down 2 left 3 right (screen) -> sideways remote */
    static const uint32_t b[4] = {FE10_BTN_RIGHT, FE10_BTN_LEFT, FE10_BTN_UP, FE10_BTN_DOWN};
    return b[dir & 3];
}
float cursorX() { return *(float*)(lbl_803CAB38 + 0x934); }
float cursorY() { return *(float*)(lbl_803CAB38 + 0x938); }
extern "C" uint8_t lbl_80413510[];   /* map cursor work: +0x6D5 cursor model shown */
uint32_t cycle() {
    int tx, ty;
    if (!lbl_80413510[0x6D5] || !lbl_803CA870[0xC]) {   /* no map cursor or no action picked (talk, scenes): plain clicks */
        if (gClick == kPending) gClick = kReady;
        gCyc.on = gCyc.ok = false;
        return 0;
    }
    if (gClick == kPending) {
        gUsedSerial = gMoveSerial;
        if (!pick(gClickU, gClickV, tx, ty)) {
            gClick = kReady;   /* not on the map: plain click */
            return 0;
        }
        if ((int)cursorX() == tx && (int)cursorY() == ty) {
            gClick = kReady;   /* already there */
            return 0;
        }
        gCyc = {true, true, gCyc.ok, tx, ty, 0, -1, 0, 0, 0};
        gClick = kIdle;
        if (gTrace) fprintf(stderr, "fe10: mouse cycle click to %d,%d from %d,%d (frame %d)\n", tx, ty, (int)cursorX(), (int)cursorY(), gFrame);
    } else if (gHover && gCyc.ok && gMoveSerial != gUsedSerial && !gCyc.click) {
        gUsedSerial = gMoveSerial;
        if (pick(gU, gV, tx, ty) && !((int)cursorX() == tx && (int)cursorY() == ty)) {
            bool ok = gCyc.ok;
            gCyc = {true, false, ok, tx, ty, 0, -1, 0, 0, 0};
        }
    }
    if (!gCyc.on) return 0;
    if (gCyc.dir >= 0) {   /* a press is out */
        if (gFrame - gCyc.pressFrame < 3) return cycBtn(gCyc.dir);
        bool moved = cursorX() != gCyc.cx || cursorY() != gCyc.cy;
        if (!moved && gFrame - gCyc.pressFrame < 15) return 0;
        gCyc.dir = -1;
        if (!moved) {   /* the d-pad does nothing here (talk, a scene) */
            if (gTrace) fprintf(stderr, "fe10: mouse cycle: cursor did not move, %s (frame %d)\n", gCyc.click ? "plain click" : "stop", gFrame);
            /* nothing moved yet in this mode (a talk scene over the map): the click is the button;
               after a press that did move (a target list with one candidate left): nothing */
            if (gCyc.click && !gCyc.ok) gClick = kReady, gClickFrame = gFrame;
            gCyc.on = false;
            return 0;
        }
        gCyc.ok = true;
        if ((int)cursorX() == gCyc.tx && (int)cursorY() == gCyc.ty) {
            if (gTrace) fprintf(stderr, "fe10: mouse cycle: on %d,%d after %d presses (frame %d)\n", gCyc.tx, gCyc.ty, gCyc.presses, gFrame);
            if (gCyc.click) gClick = kReady, gClickFrame = gFrame;
            gCyc.on = false;
            return 0;
        }
        if (gFrame - gCyc.pressFrame > 15) {}   /* moved late: fine */
    }
    if (gCyc.presses >= 12) {   /* not a candidate: give up, swallow the click */
        if (gTrace) fprintf(stderr, "fe10: mouse cycle: %d,%d not reachable (frame %d)\n", gCyc.tx, gCyc.ty, gFrame);
        gCyc.on = false;
        return 0;
    }
    /* the direction of the target on screen, seen from the cursor */
    float sx0, sy0, sx1, sy1, d;
    int cx = (int)cursorX(), cy = (int)cursorY();
    if (cx < 0 || cy < 0 || cx > 63 || cy > 63 ||
        !project(cx + 0.5f, cy + 0.5f, mapGridCornerHeightChecked(lbl_803EC898, cx, cy, 0), sx0, sy0, d) ||
        !project(gCyc.tx + 0.5f, gCyc.ty + 0.5f, mapGridCornerHeightChecked(lbl_803EC898, gCyc.tx, gCyc.ty, 0), sx1, sy1, d)) {
        gCyc.on = false;
        return 0;
    }
    float dx = sx1 - sx0, dy = sy1 - sy0;
    int dir = std::fabs(dy) >= std::fabs(dx) ? (dy < 0 ? 0 : 1) : (dx < 0 ? 2 : 3);
    /* a press that cycles past the target comes back the other way: alternate after 4 */
    if (gCyc.presses >= 4 && (gCyc.presses & 1)) dir ^= 1;
    gCyc.dir = dir;
    gCyc.presses++;
    gCyc.pressFrame = gFrame;
    gCyc.cx = cursorX(), gCyc.cy = cursorY();
    return cycBtn(dir);
}
}   /* namespace */
extern "C" {

/* rI list/grid widget (unitListWindowDrawCursor draw, focused widget only): cell origin x0, y0, cell size
   cw x rh, cols per row, first visible row top, n cells, vis visible rows, all in the 2D space of
   the rJ matrix m60. Returns the cell under the mouse when it moved / was clicked, else -1. */
static int gridAt(int x0, int y0, int cw, int rh, int cols, int top, int n, int vis, const float* m, int* lx);
int fe10_mouse_grid(const void* o, int x0, int y0, int cw, int rh, int cols, int top, int n, int vis, const float* m) {
    (void)o;
    return gridAt(x0, y0, cw, rh, cols, top, n, vis, m, nullptr);
}
/* lx: x of a click relative to x0 (else -1) */
static int gridAt(int x0, int y0, int cw, int rh, int cols, int top, int n, int vis, const float* m, int* lx) {
    std::lock_guard lk{gM};
    if (lx) *lx = -1;
    gMenuFrame = gFrame;   /* no gauntlet chase over this widget */
    if (!gEnabled || cw <= 0 || rh <= 0 || cols <= 0 || n <= 0 || demo()) return -1;
    bool click = gClick == kPending;
    if (!click && !(gHover && gMoveSerial != gUsedSerial)) return -1;
    gUsedSerial = gMoveSerial;
    float X = (click ? gClickU : gU) * 608.f, Y = (click ? gClickV : gV) * 448.f;
    if (m) {
        float det = m[0] * m[5] - m[1] * m[4];
        if (std::fabs(det) < 1e-6f) return -1;
        float dx = X - m[3], dy = Y - m[7];
        X = (m[5] * dx - m[1] * dy) / det;
        Y = (-m[4] * dx + m[0] * dy) / det;
    }
    /* the gauntlet sits left of the cell: count a little margin there as the cell */
    float fx = (X - x0 + 24.f) / cw, fy = (Y - y0) / rh;
    int col = (int)std::floor(fx), row = (int)std::floor(fy);
    int idx = -1;
    if (fx >= 0 && fy >= 0 && col < cols && (vis <= 0 || row < vis)) idx = (top + row) * cols + col;
    if (idx >= n) idx = -1;
    if (gTrace) fprintf(stderr, "fe10: mouse grid local %.0f,%.0f cell %d (%dx%d at %d,%d, %d cols, top %d, %d cells, %d rows)%s (frame %d)\n", X, Y, idx, cw, rh, x0, y0,
                        cols, top, n, vis, click ? " click" : "", gFrame);
    if (click) gClick = idx >= 0 ? kReady : kIdle, gClickFrame = gFrame;   /* beside the cells: nothing */
    if (click && lx) *lx = (int)(X - x0);
    return idx;
}

/* rI grids: the draw finds the cell, the next input step (uiGridCursorMove) sets it, so the screen
   notices the move like a d-pad step; a grid without that input step gets it from its draw */
static struct { const void* o; int t, frame; } gGridPend;
void fe10_mouse_grid_defer(const void* o, int t) { std::lock_guard lk{gM}; gGridPend = {o, t, gFrame}; }
int fe10_mouse_grid_take(const void* o) {
    std::lock_guard lk{gM};
    if (gGridPend.o != o) return -1;
    gGridPend.o = nullptr;
    return gGridPend.t;
}
int fe10_mouse_grid_stale(const void* o) {
    std::lock_guard lk{gM};
    if (gGridPend.o != o || gFrame - gGridPend.frame < 2) return -1;
    gGridPend.o = nullptr;
    return gGridPend.t;
}

/* lists that know their own rows (direct pointing, no d-pad presses): rows at local y0 + r * rh
   (r = 0 .. vis - 1), x0 .. x0 + w (plus the gauntlet margin left of it), 2D space of the rJ matrix
   m (may be null). Returns the visible row under the mouse when it moved or clicked there, else -1;
   the caller moves its cursor there in the same frame. A click on a row then reaches the game as
   Confirm, a click beside the rows is dropped. */
int fe10_mouse_rows(int x0, int y0, int w, int rh, int vis, const float* m) {
    return gridAt(x0, y0, w, rh, 1, 0, vis, vis, m, nullptr);
}
int fe10_mouse_rows_at(int x0, int y0, int w, int rh, int vis, const float* m, int* lx) {
    return gridAt(x0, y0, w, rh, 1, 0, vis, vis, m, lx);
}
/* the click was on a value (options): one screen-right press instead of Confirm */
void fe10_mouse_step_right(void) {
    std::lock_guard lk{gM};
    gClick = kIdle;
    gStepFrame = gFrame, gStepDir = 1;
}
/* trace line for a game-side hook */
void fe10_mouse_log(const char* what, int a, int b, int c, int d) {
    if (gTrace) fprintf(stderr, "fe10: mouse %s %d %d %d %d (frame %d)\n", what, a, b, c, d, gFrame);
}
/* a click on a left/right arrow: one screen-left (dir < 0) or screen-right press */
void fe10_mouse_step(int dir) {
    std::lock_guard lk{gM};
    gClick = kIdle;
    gStepFrame = gFrame, gStepDir = dir < 0 ? -1 : 1;
}
/* one screen-up (dir < 0) or screen-down press (tabs that only the d-pad switches) */
void fe10_mouse_step_v(int dir) {
    std::lock_guard lk{gM};
    if (gFrame - gStepFrame < 8) return;   /* one press at a time */
    gClick = kIdle;
    gStepFrame = gFrame, gStepDir = dir < 0 ? -2 : 2;
}

void fe10_mouse_option_row(void) {
    std::lock_guard lk{gM};
    gOptFrame = gFrame;
}

/* mouse in the 2D space of a screen (rJ matrix m60, may be null): 1 = it moved (hover), 2 = clicked,
   0 = nothing new. A click is taken (the screen then reports where it went with fe10_mouse_index). */
int fe10_mouse_point(float* x, float* y, const float* m) {
    std::lock_guard lk{gM};
    gMenuFrame = gFrame;
    if (!gEnabled || demo()) return 0;
    bool click = gClick == kPending;
    if (!click && !(gHover && gMoveSerial != gUsedSerial)) return 0;
    gUsedSerial = gMoveSerial;
    float X = (click ? gClickU : gU) * 608.f, Y = (click ? gClickV : gV) * 448.f;
    if (m) {
        float det = m[0] * m[5] - m[1] * m[4];
        if (std::fabs(det) < 1e-6f) return 0;
        float dx = X - m[3], dy = Y - m[7];
        X = (m[5] * dx - m[1] * dy) / det;
        Y = (-m[4] * dx + m[0] * dy) / det;
    }
    *x = X, *y = Y;
    if (click) gClick = kIdle;
    return click ? 2 : 1;
}

/* main thread: a wheel notch (d > 0 up). Lists, menus, the next unit on the status screen:
   one d-pad step. Not on the map with cursor control (it would move the map cursor). */
void fe10_mouse_wheel(int d) {
    std::lock_guard lk{gM};
    if (!gEnabled || gFrame - gHookFrame <= 2) return;
    gWheelDir = d > 0 ? 0 : 1, gWheelFrame = gFrame;
}

/* a screen placed its cursor at the click itself: the click becomes the button now */
void fe10_mouse_confirm(void) {
    std::lock_guard lk{gM};
    gClick = kReady, gClickFrame = gFrame;
}

/* the screen's cursor cell (ca, cb: column, row) every frame, and when fe10_mouse_point said so
   (mr 1/2) the cell under the mouse (ta < 0: none) */
void fe10_mouse_index(int ca, int cb, int ta, int tb, int mr) {
    std::lock_guard lk{gM};
    gMenuFrame = gFrame;
    gIdx.ca = ca, gIdx.cb = cb, gIdx.frame = gFrame;
    if (!mr) return;
    if (ta < 0) {   /* beside the cells: a click does nothing, a hover stops */
        if (mr == 1 && !gIdx.click) gIdx.on = false;
        return;
    }
    if (gIdx.on && gIdx.click && mr == 1) return;   /* a click walk is out */
    gIdx.on = true, gIdx.click = mr == 2, gIdx.ta = ta, gIdx.tb = tb;
    if (gTrace) fprintf(stderr, "fe10: mouse cell %d,%d -> %d,%d%s (frame %d)\n", ca, cb, ta, tb, mr == 2 ? " click" : "", gFrame);
}

uint32_t idxPad() {
    if (!gIdx.on || gFrame - gIdx.frame > 2) {
        gIdx.on = false;
        return 0;
    }
    if (gIdx.dir >= 0) {
        if (gFrame - gIdx.pressFrame < 3) return cycBtn(gIdx.dir);
        bool moved = gIdx.ca != gIdx.atA || gIdx.cb != gIdx.atB;
        if (!moved && gFrame - gIdx.pressFrame < 15) return 0;
        gIdx.dir = -1;
        if (!moved) {
            if (gTrace) fprintf(stderr, "fe10: mouse cell walk stuck at %d,%d (frame %d)\n", gIdx.ca, gIdx.cb, gFrame);
            gIdx.on = false;
            return 0;
        }
    }
    if (gIdx.ca == gIdx.ta && gIdx.cb == gIdx.tb) {
        if (gIdx.click) gClick = kReady, gClickFrame = gFrame;
        gIdx.on = false;
        return 0;
    }
    gIdx.dir = gIdx.ca != gIdx.ta ? (gIdx.ta < gIdx.ca ? 2 : 3) : (gIdx.tb < gIdx.cb ? 0 : 1);
    gIdx.pressFrame = gFrame, gIdx.atA = gIdx.ca, gIdx.atB = gIdx.cb;
    return cycBtn(gIdx.dir);
}

/* game thread, every KPAD read: d-pad presses of the gauntlet chase (Wii sideways mask) */
uint32_t fe10_mouse_pad(void) {
    std::lock_guard lk{gM};
    if (!gEnabled || demo()) return 0;
    if (gFrame - gEdgeFrame < 3) return cycBtn(gEdgeDir);
    if (gFrame - gWheelFrame < 3) return cycBtn(gWheelDir);
    if (gFrame - gStepFrame < 3)
        return gStepDir == 2 ? FE10_BTN_LEFT : gStepDir == -2 ? FE10_BTN_RIGHT : gStepDir < 0 ? FE10_BTN_UP : FE10_BTN_DOWN;   /* a click on a value: screen right/left, held 3 frames */
    if (gFrame - gIdx.frame <= 2) return idxPad();
    /* the gauntlets of the last complete frame */
    const Hand* hs = gCurFrame < gFrame ? gCur : gPrev;
    int n = gCurFrame < gFrame ? gCurN : gPrevN;
    int hf = gCurFrame < gFrame ? gCurFrame : gPrevFrame;
    bool other = gFrame - gHookFrame <= 1 || gFrame - gMenuFrame <= 1;   /* map cursor / rK menus */
    if (gFrame - hf > 2 || n == 0 || other) {
        if (gChase.on && gChase.click) gClick = kReady;
        gChase.on = false;
        gHandsSeen = 0;
        if (!other && gFrame - gCamFrame <= 3) return cycle();   /* map without cursor control */
        gCyc.on = gCyc.ok = false;
        return 0;
    }
    gCyc.on = gCyc.ok = false;
    gHandsSeen = n;
    /* the active gauntlet: the one the chase follows, else the newest (a dialog over a list) */
    int ai = -1;
    if (gChase.on) {
        float best = 80;
        for (int i = 0; i < n; i++) {
            float d = std::fabs(hs[i].x - gHand.x) + std::fabs(hs[i].y - gHand.y);
            if (d < best) best = d, ai = i;
        }
    }
    if (ai < 0) {
        ai = 0;
        for (int i = 1; i < n; i++)
            if (hs[i].born >= hs[ai].born) ai = i;
    }
    gHand = hs[ai];
    bool newest = true;
    for (int i = 0; i < n; i++)
        if (i != ai && hs[i].born > gHand.born) newest = false;
    /* mouse position in 2D space */
    auto to2d = [&](float u, float v, float& X, float& Y) {
        X = u * gFbW * 608.f / gFbW;
        Y = v * gFbH * 448.f / gFbH;
    };
    auto start = [&](float X, float Y, bool click) -> bool {
        float dy = Y - gHand.y, dx = X - gHand.x;
        float half = (gRow > 0 ? gRow : 24.f) * 0.5f;
        /* a second gauntlet = a choice over a list (Buy | Quit): side by side when the mouse is on
           the gauntlet's line, but beside it */
        bool horiz = n >= 2 && newest && std::fabs(dy) <= std::min(half, 16.f) && (dx > 50 || dx < -20);
        if (!horiz && X < gHand.x - 60) return false;   /* left of a list: not on it */
        gChase = {true, click, horiz, X, Y, 0, 0, 0, 0, 0};
        return true;
    };
    if (gBlocked && (std::fabs(gHand.x - gBlockAt.x) > 0.5f || std::fabs(gHand.y - gBlockAt.y) > 0.5f)) gBlocked = false;
    if (gBlocked) {   /* plain clicks, no presses */
        if (gClick == kPending) gClick = kReady;
        gUsedSerial = gMoveSerial;
        return 0;
    }
    if (gClick == kPending) {
        float X, Y;
        to2d(gClickU, gClickV, X, Y);
        gUsedSerial = gMoveSerial;
        if (gTrace) fprintf(stderr, "fe10: mouse hand click at %.0f,%.0f, %d on screen, active %.0f,%.0f%s (frame %d)\n", X, Y, n, gHand.x, gHand.y, newest ? " newest" : "", gFrame);
        if (!start(X, Y, true)) {   /* not on the list: plain click */
            gClick = kReady;
            return 0;
        }
        gClick = kIdle;   /* the chase gives the click back when it is there */
        handTrace("click");
    } else if (gHover && gMoveSerial != gUsedSerial && !gChase.click) {
        float X, Y;
        to2d(gU, gV, X, Y);
        gUsedSerial = gMoveSerial;
        if (gChase.on && !gChase.horiz) gChase.tx = X, gChase.ty = Y;
        else if (!gChase.on) start(X, Y, false);
    }
    if (!gChase.on) return 0;
    {
        bool hz = gChase.horiz;
        float pos = hz ? gHand.x : gHand.y;
        auto btn = [&](int dir) -> uint32_t {   /* sideways remote: screen up = RIGHT, left = UP */
            return hz ? (dir < 0 ? FE10_BTN_UP : FE10_BTN_DOWN) : (dir < 0 ? FE10_BTN_RIGHT : FE10_BTN_LEFT);
        };
        if (gChase.dir) {   /* a press is out: hold it 3 frames, then wait until the gauntlet stops sliding */
            if (gFrame - gChase.pressFrame < 3) return btn(gChase.dir);
            if (std::fabs(pos - gChase.last) > 0.5f) gChase.last = pos, gChase.stillFrame = gFrame;
            if (gFrame - gChase.stillFrame < 3 && gFrame - gChase.pressFrame < 40) return 0;
            float d = pos - gChase.atPress;
            if (std::fabs(d) < 1.f) {
                handTrace("stuck");   /* end of the list, or the press changed something else */
                gBlocked = true, gBlockAt = gHand;
                if (gChase.click) gClick = kIdle;   /* never confirm an entry the mouse is not on */
                gChase.on = false;
                return 0;
            }
            if ((d > 0) != (gChase.dir > 0)) {
                handTrace("wrapped");
                if (gChase.click) gClick = kIdle;
                gChase.on = false;
                return 0;
            }
            (hz ? gCol : gRow) = std::fabs(d);
            gChase.dir = 0;
        }
        int dir = 0;
        if (hz) {
            float col = gCol > 0 ? gCol : 80.f;   /* the gauntlet sits left of its option */
            if (gChase.tx < gHand.x - 20) dir = -1;
            else if (gChase.tx >= gHand.x + col - 20) dir = 1;
        } else {
            float d = gChase.ty - gHand.y, half = (gRow > 0 ? gRow : 24.f) * 0.5f;
            if (std::fabs(d) > half) dir = d < 0 ? -1 : 1;
        }
        if (!dir) {
            handTrace("there");
            if (gChase.click && gFrame - gOptFrame <= 3 && gChase.tx > 250.f) {
                gStepFrame = gFrame, gStepDir = 1;   /* options: a click on the values = next value */
                gChase.on = false;
                return 0;
            }
            if (gChase.click) gClick = kReady, gClickFrame = gFrame;
            gChase.on = false;
            return 0;
        }
        gChase.dir = dir;
        gChase.pressFrame = gChase.stillFrame = gFrame;
        gChase.atPress = gChase.last = pos;
        return btn(dir);
    }
}

/* rK gridSelectorCursorUpdate (map selection) runs the cursor update between fe10_mouse_select(1) and (0) */
static bool gSelect;
void fe10_mouse_select(int on) { std::lock_guard lk{gM}; gSelect = on != 0; }

/* bmlineup.cpp: a map position as a fraction of the picture (camera of the last drawn map) */
bool fe10_mouse_project(float x, float y, float z, float* u, float* v) {
    std::lock_guard lk{gM};
    float sx, sy, d;
    if (gCamFrame < 0 || !gFbW || !gFbH || !project(x, y, z, sx, sy, d)) return false;
    *u = sx / gFbW, *v = sy / gFbH;
    return true;
}

/* rL mapTerrainOverlayDraw (map tile pass, while the map camera is current) */
void fe10_map_view_sample(const float* view, const float* projection);
void fe10_mouse_map_drawn(const float* view) {
    std::lock_guard lk{gM};
    memcpy(gView, view, sizeof gView);
    GXGetProjectionv(gProj);
    fe10_map_view_sample(view, gProj);
    GXGetViewportv(gVp);
    auto fb = aurora::vi::configured_fb_size();
    if (fb.x && fb.y) gFbW = (float)fb.x, gFbH = (float)fb.y;
    if (gTrace && gCamFrame < 0)
        fprintf(stderr, "fe10: mouse map camera: vp %.0f,%.0f %.0fx%.0f fb %.0fx%.0f proj %s\n", gVp[0], gVp[1], gVp[2], gVp[3],
                gFbW, gFbH, gProj[0] == 0.f ? "perspective" : "ortho");
    gCamFrame = gFrame;
    if (gTrace && gFrame % 20 == 0) {   /* where the cursor tile lands on the picture, the camera target */
        float cx = *(float*)(lbl_803CAB38 + 0x934), cy = *(float*)(lbl_803CAB38 + 0x938), sx, sy, d;
        int ix = (int)cx, iy = (int)cy;
        if (ix >= 0 && iy >= 0 && ix < 64 && iy < 64 &&
            project(ix + 0.5f, iy + 0.5f, (mapGridCornerHeightChecked(lbl_803EC898, ix, iy, 0) + mapGridCornerHeightChecked(lbl_803EC898, ix, iy, 3)) * 0.5f, sx, sy, d))
            fprintf(stderr, "fe10: mouse frame %d cursor %d,%d at content %.3f,%.3f camera %.2f,%.2f flags %#x hook %d cmd %02x %02x %02x %02x\n", gFrame, ix, iy, sx / gFbW, sy / gFbH, *(float*)(lbl_803CAB38 + 0x93C), *(float*)(lbl_803CAB38 + 0x940), lbl_804CB700, gFrame - gHookFrame, lbl_803CA870[0xC], lbl_803CA870[0xD], lbl_803CA870[0xE], lbl_803CA870[0xF]);
    }
}

/* rH mapCursorUpdate (map cursor, cursor under player control): new cursor target in *x, *y (tile
   centre) or 0 */
int fe10_mouse_cursor(float cx, float cy, float* x, float* y) {
    std::lock_guard lk{gM};
    if (gPanned && gFrame - gHookFrame > 1) {   /* back from a menu, a battle, the enemy's phase */
        const float* t = (const float*)(lbl_803CAB38 + 0x93C);
        if (std::fabs(t[0] - gCam[0]) + std::fabs(t[1] - gCam[1]) > 0.01f) gOwn = gPanned = false;   /* the game moved the camera */
    }
    gHookFrame = gFrame;
    /* d-pad / stick moved it: the game's camera again (after the camera keys the game may still be
       centring the cursor in its cell) */
    const bool cell = (int)cx != (int)gLastX || (int)cy != (int)gLastY;
    if (gPanned || !gOwn ? cell : cx != gLastX || cy != gLastY) gByMouse = gOwn = gPanned = false;
    const bool target = gSelect || ((lbl_804CB700 & 0x400) && lbl_803CA870[0xC]);
    const bool script = demo();
    if (!target && !script) gFreeFrame = gFrame;
    if (gByMouse && gFrame - gFollowFrame <= 60) gMoveSerial++;   /* the map slides under the pointer (the camera eases out for about a second) */
    if (!gEnabled || gFrame - gCamFrame > 3 || script) return 0;
    int tx, ty;
    if (gClick == kPending) {
        gClick = kReady, gClickFrame = gFrame;
        gUsedSerial = gMoveSerial;
        if (!pick(gClickU, gClickV, tx, ty) || mapCellTerrainId(lbl_803EC898, (signed char)tx, (signed char)ty) == 0xA7) {
            gClick = kIdle;   /* off the map: swallow the click */
            if (gTrace) fprintf(stderr, "fe10: mouse click off the map, ignored (frame %d)\n", gFrame);
            return 0;
        }
    } else if (gHover && gMoveSerial != gUsedSerial) {
        gUsedSerial = gMoveSerial;
        if (!pick(gU, gV, tx, ty)) return 0;
    } else {
        return 0;
    }
    if (mapCellTerrainId(lbl_803EC898, (signed char)tx, (signed char)ty) == 0xA7) return 0;
    /* a map selection (rK gridSelectorCursorUpdate: attack / staff / trade / rescue / drop target, ...): only the
       tiles in its list lbl_803E7320 */
    if (gSelect && !recordListFindByPair(lbl_803E7320, (signed char)tx, (signed char)ty)) {
        if (gTrace) fprintf(stderr, "fe10: mouse selection: %d,%d is not a choice (frame %d)\n", tx, ty, gFrame);
        if (gClick == kReady && gClickFrame == gFrame) gClick = kIdle;   /* a click there does nothing */
        return 0;
    }
    /* choosing a target (an action picked, UnitCmdState +0x0C; range shown, flag 0x400): only
       tiles with a unit (map unit layer +0x0D), the game's d-pad jumps between those too */
    if (!gSelect && (lbl_804CB700 & 0x400) && lbl_803CA870[0xC] && !lbl_803EC898[0x0D + tx + ty * 64]) {
        if (gTrace) fprintf(stderr, "fe10: mouse target mode: no unit on %d,%d (frame %d)\n", tx, ty, gFrame);
        if (gClick == kReady && gClickFrame == gFrame) gClick = kIdle;   /* a click there does nothing */
        return 0;
    }
    if ((int)cx == tx && (int)cy == ty) {
        if (!gOwn) gLastX = cx, gLastY = cy;
        gByMouse = true;
        return 0;
    }
    if (gTrace) fprintf(stderr, "fe10: mouse cursor %d,%d -> %d,%d flags %#x (frame %d)\n", (int)cx, (int)cy, tx, ty, lbl_804CB700, gFrame);
    *x = tx + 0.5f;
    *y = ty + 0.5f;
    if (!gOwn) {   /* keep the camera where it is (the game centres it on the cursor) */
        memcpy(gCam, lbl_803CAB38 + 0x93C, 8);
        memcpy(gCam + 2, lbl_803CAB38 + 0x94C, 4);
        gOwn = true;
    }
    gLastX = *x, gLastY = *y;
    gByMouse = true, gPanned = false;
    return 1;
}

/* end of rH mapCursorUpdate: while the mouse placed the cursor, the camera target (GameData
   +0x93C/+0x940, height +0x94C; rH cameraFocusIsOffTarget follows it) stays put; only when the cursor gets
   close to the edge of the picture it slides toward the cursor (edge scrolling). The camera keys
   move it here. held = the game's pad bits held now */
void fe10_mouse_cursor_after(int held) {
    std::lock_guard lk{gM};
    const bool pan = gFreeFrame == gFrame && (gPanX != 0 || gPanY != 0);
    if (!gOwn && !pan) return;
    float* tgt = (float*)(lbl_803CAB38 + 0x93C);
    float cx = *(float*)(lbl_803CAB38 + 0x944), cy = *(float*)(lbl_803CAB38 + 0x948);
    if (pan) {
        if (!gOwn) {
            gCam[0] = tgt[0], gCam[1] = tgt[1], gCam[2] = tgt[4];
            gLastX = cursorX(), gLastY = cursorY();
            gOwn = true;
        }
        if (!gPanned && gTrace) fprintf(stderr, "fe10: camera keys from %.1f,%.1f (frame %d)\n", gCam[0], gCam[1], gFrame);
        gPanned = true;
        gFollowFrame = gFrame;
        /* as fast as the stick moves the cursor, turned with the camera as rH mapCursorUpdate does */
        const float yaw = -*(const float*)((const uint8_t*)gCameraGetActive() + 0x108) * 0.017453292f;
        const float k = 0.22f / std::max(1.f, std::sqrt(gPanX * gPanX + gPanY * gPanY));
        const signed char* b = (const signed char*)lbl_803EC898 + 8;   /* x0 y0 x1 y1 */
        gCam[0] += k * (std::cos(yaw) * gPanX - std::sin(yaw) * gPanY);
        gCam[1] -= k * (std::sin(yaw) * gPanX + std::cos(yaw) * gPanY);
        gCam[0] = std::clamp(gCam[0], (float)b[0], std::max((float)b[0], b[2] - 0.01f));
        gCam[1] = std::clamp(gCam[1], (float)b[1], std::max((float)b[1], b[3] - 0.01f));
        mapCameraTargetSet(lbl_803CAB38, gCam[0], gCam[1]);
        gCam[2] = tgt[4];
    }
    float sx, sy, d;
    bool seen = false;   /* the cursor is on the picture */
    int ix = (int)cx, iy = (int)cy;
    if (gFrame - gCamFrame <= 3 && ix >= 0 && iy >= 0 && ix < 64 && iy < 64 &&
        project(cx, cy, mapGridCornerHeightChecked(lbl_803EC898, ix, iy, 0), sx, sy, d)) {
        float u = sx / gFbW, v = sy / gFbH;
        seen = u >= 0 && u <= 1 && v >= 0 && v <= 1;
        const float k = gPanned ? 0.f : 0.12f;   /* tiles per frame */
        float dx = cx - gCam[0], dy = cy - gCam[1];
        if ((u < 0.12f && dx < 0) || (u > 0.88f && dx > 0)) gCam[0] += dx < -k ? -k : dx > k ? k : dx;
        if ((v < 0.18f && dy < 0) || (v > 0.82f && dy > 0)) gCam[1] += dy < -k ? -k : dy > k ? k : dy;
    }
    if (gPanned && !pan && !seen && (held & ~0xF)) {   /* a button for a cursor out of sight: back to it */
        if (gTrace) fprintf(stderr, "fe10: camera back to the cursor (frame %d)\n", gFrame);
        gOwn = gPanned = gByMouse = false;
        return;
    }
    tgt[0] = gCam[0];
    tgt[1] = gCam[1];
    tgt[4] = gCam[2];
}

/* input.cpp: the camera keys, every pad read */
void fe10_mouse_pan(float x, float y) { std::lock_guard lk{gM}; gPanX = x, gPanY = y; }
/* the player is moving the map cursor: the camera keys are the camera's */
int fe10_mouse_map_free(void) { std::lock_guard lk{gM}; return gFrame - gFreeFrame <= 3; }

/* rK menus (menuNodeUpdate, every frame while a menu is active): the menu's position x, y (top
   left, 2D space 608 x 448 = rJ render2dProjectionSetup ortho inside the GX viewport; these menus are
   placed in frame buffer coordinates also in 16:9, checked on the unit command and map menu)
   -> mouse in menu coordinates.
   1 = the mouse moved (hover), 2 = clicked, 0 = nothing new */
int fe10_mouse_menu_local(int x, int y, float* lx, float* ly) {
    std::lock_guard lk{gM};
    gMenuFrame = gFrame;
    if (!gEnabled || demo()) return 0;
    bool click = gClick == kPending;
    if (!click && !(gHover && gMoveSerial != gUsedSerial)) return 0;
    gUsedSerial = gMoveSerial;
    float u = click ? gClickU : gU, v = click ? gClickV : gV;
    if (click) gClick = kReady;
    float vpX = 0, vpY = 0, vpW = 608, vpH = 448;
    if (gCamFrame > -1000 && gVp[2] > 0 && gVp[3] > 0) vpX = gVp[0], vpY = gVp[1], vpW = gVp[2], vpH = gVp[3];
    float X = (u * gFbW - vpX) * 608.f / vpW;
    float Y = (v * gFbH - vpY) * 448.f / vpH;
    *lx = X - x;
    *ly = Y - y;
    if (gTrace) fprintf(stderr, "fe10: mouse menu at %d,%d local %.0f,%.0f%s (frame %d)\n", x, y, *lx, *ly, click ? " click" : "", gFrame);
    return click ? 2 : 1;
}
void fe10_mouse_menu_entry(int i, int x, int y, int rowH, int w, int hit) {
    if (gTrace) fprintf(stderr, "fe10: mouse menu entry %d at %d,%d (row %d, width %d)%s\n", i, x, y, rowH, w, hit ? " <- mouse" : "");
}
/* rI askWindowDrawCursor drew the cursor of a menu whose labels are centred on the entry x (Yes / No) */
static int gCentredFrame = -1000;
void fe10_mouse_menu_centered(void) { std::lock_guard lk{gM}; gCentredFrame = gFrame; }
int fe10_mouse_menu_is_centered(void) { std::lock_guard lk{gM}; return gFrame - gCentredFrame <= 2; }

/* a screen with its own pointing is up but has nothing under the mouse this frame (an unfocused
   list under a prompt): no gauntlet chase, clicks are plain buttons */
void fe10_mouse_other(void) { std::lock_guard lk{gM}; gMenuFrame = gFrame; }

/* a click in a menu hit no entry: swallow it */
void fe10_mouse_menu_miss(void) {
    std::lock_guard lk{gM};
    if (gClick == kReady) gClick = kIdle;
}

/* mod menu page "Controls" */
int fe10_mouse_enabled(void) { std::lock_guard lk{gM}; load(); return gEnabled; }
int fe10_mouse_hover(void) { std::lock_guard lk{gM}; load(); return gHover; }
void fe10_mouse_set(int enabled, int hover) {
    std::lock_guard lk{gM};
    load();
    gEnabled = enabled != 0, gHover = hover != 0;
    fe10_setting_set("input.mouse", gEnabled ? "on" : "off");
    fe10_setting_set("input.mouse_hover", gHover ? "on" : "off");
    fe10_settings_save();
    if (!gEnabled) gClick = kIdle;
}

} // extern "C"
