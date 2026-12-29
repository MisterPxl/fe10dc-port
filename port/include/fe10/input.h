/* Shared input mapping of the port (docs/port/INPUT.md step 1, docs/port/IOS.md "Touch").
   The game only knows Wii Remote buttons. Every port-side source (for now: the touch overlay,
   port/rvl-extra/touch.cpp) produces the same logical buttons, the core-button mask of a Wii
   Remote held sideways; fe10_KPADRead (gx_aurora.cpp) ORs them into channel 0 next to what
   Aurora reads from controllers and keyboard. Rebinding a source changes only the source's
   mapping table, never the game side. */
#ifndef FE10_INPUT_H
#define FE10_INPUT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Wii Remote core buttons (KPADStatus.hold / trig / release) */
enum {
    FE10_BTN_LEFT = 0x0001,
    FE10_BTN_RIGHT = 0x0002,
    FE10_BTN_DOWN = 0x0004,
    FE10_BTN_UP = 0x0008,
    FE10_BTN_PLUS = 0x0010,
    FE10_BTN_2 = 0x0100,
    FE10_BTN_1 = 0x0200,
    FE10_BTN_B = 0x0400,
    FE10_BTN_A = 0x0800,
    FE10_BTN_MINUS = 0x1000,
    /* 0x8000 = Home: no action has it, the port has no Home menu (HBM* are stubs) */
};

/* ---- logical actions (input.cpp): bound to keys, mouse, controllers in settings.ini [input] ---- */
enum {
    FE10_ACT_UP, FE10_ACT_DOWN, FE10_ACT_LEFT, FE10_ACT_RIGHT,   /* screen directions */
    FE10_ACT_CONFIRM,   /* Wii 2 */
    FE10_ACT_CANCEL,    /* Wii 1 */
    FE10_ACT_WII_A, FE10_ACT_WII_B, FE10_ACT_PLUS, FE10_ACT_MINUS,
    FE10_ACT_TURBO,     /* port actions from here on */
    FE10_ACT_MENU, FE10_ACT_TEXFLIP, FE10_ACT_FULLSCREEN,
    FE10_ACT_REWIND,    /* rewind overlay (rewind_ui.cpp) */
    FE10_ACT_NEXT_UNIT, /* free map cursor: jump to the next unit that has not moved */
    FE10_ACT_CAM_LEFT, FE10_ACT_CAM_RIGHT, FE10_ACT_CAM_UP, FE10_ACT_CAM_DOWN,   /* map camera: the
                           game's second stick (Wii B + d-pad on the remote), analogue on a stick */
    FE10_ACT_CAM_MODE,  /* map camera mode (Wii B + A on the remote) */
    FE10_ACT_STATUS,    /* unit status / help in one press: the game's Wii B + 1 */
    FE10_ACT_PAN_UP, FE10_ACT_PAN_DOWN, FE10_ACT_PAN_LEFT, FE10_ACT_PAN_RIGHT,   /* arrow keys: move
                           the camera over the map; the screen directions everywhere else */
    FE10_ACT_CHECKPOINT_SAVE, FE10_ACT_CHECKPOINT_LOAD,   /* shortcuts of checkpointmenu.cpp */
    FE10_ACT_COUNT
};

/* ---- shared action set (any thread) ---- */
uint32_t fe10_input_port_buttons(void); /* Wii buttons held through port sources right now
                                           (keyboard, mouse, controllers, touch); 0 while the
                                           mod menu is open */
int fe10_input_camera(short* x, short* y, int* mode); /* game thread, after fe10_input_port_buttons:
                                           second-stick value (-127..127, y up) and camera-mode
                                           button for the pad readers (rJ nunchukControllerRead); 0 = idle */
const char* fe10_input_status_glyph(void); /* help bar cell for the Status action's controller
                                           button ("#P048" = trigger cell), 0 = keep the game's B+1 */
int fe10_input_virtual_remote(void);    /* 1: report a connected Wii Remote on channel 0 even
                                           without a controller (port input layer / touch) */
int fe10_input_layer(void);             /* 1: the port layer replaces Aurora's own mapping */
uint32_t fe10_input_actions(void);      /* bit per FE10_ACT_* held (PAN_* also as directions) */
int fe10_input_capturing(void);         /* 1: "Change Control" waits for an input or its release */
int fe10_input_turbo(void);             /* turbo active right now */
float fe10_input_turbo_factor(void);  /* 0 = "Max" (fast forward) */
int fe10_input_sped_up(void);           /* turbo or a scene tempo above 1x is on (also while a held
                                           button pauses it); 0 during movies and in FE10_FAST test runs */
void fe10_os_set_fast(int on);          /* os_rvl.cpp: fast forward (FE10_FAST) */
int fe10_os_fast(void);

/* ---- input.cpp ---- */
void fe10_input_init(void);             /* after fe10_settings_load */
void fe10_input_event(const void* sdlEvent); /* main thread, every SDL event */
void fe10_input_frame(void);            /* game thread, once per frame */
void fe10_input_set_scene_speed(float factor); /* game thread: per-scene tempo (gameplay.cpp) */
void fe10_input_set_movie(int on);      /* game thread: a movie runs, turbo and scene tempo pause */
void fe10_input_menu(void);             /* mod menu pages (inside the ImGui window) */
void fe10_input_speed_menu(void);
int fe10_input_chord_active(void);
/* game thread, map hook rC2 inputDispatchForNode (free map cursor): 1 once for a Next unit press / a
   tap of Wii B alone (Y on a controller) made in this or the previous game frame */
int fe10_input_take_next_unit(void);
int fe10_input_take_b_tap(void);     /* the mod-menu button pair is held (input.cpp) */
void fe10_input_sim_key(const char* name, int frames); /* bot.cpp: as if this key was held */
void fe10_input_reload(void);            /* re-read settings.ini [input] / turbo (game-style menu) */

/* ---- mouse pointing (mouse.cpp): map tiles and map menus ---- */
void fe10_mouse_motion(float x, float y, float winW, float winH);   /* main thread, window points */
int fe10_mouse_left(int down, float x, float y, float winW, float winH); /* 1 = mouse.cpp owns the button */
int fe10_mouse_left_held(void);         /* game thread: "Mouse Left" as the bindings see it */
void fe10_mouse_frame(void);            /* game thread, once per frame */
int fe10_mouse_enabled(void);           /* settings.ini [input] mouse */
int fe10_mouse_hover(void);             /* [input] mouse_hover */
void fe10_mouse_set(int enabled, int hover);
/* game hooks (TARGET_PC blocks): rL mapTerrainOverlayDraw, rH mapCursorUpdate, rK menuNodeUpdate */
void fe10_mouse_map_drawn(const float* view);
int fe10_mouse_cursor(float cx, float cy, float* x, float* y);
int fe10_mouse_menu_local(int x, int y, float* lx, float* ly);
void fe10_mouse_menu_entry(int i, int x, int y, int rowH, int w, int hit); /* FE10_TRACE_MOUSE */
void fe10_mouse_menu_miss(void);
void fe10_mouse_hand(int x, int y, const float* m60); /* rO menu gauntlet draw */
int fe10_mouse_grid(const void* o, int x0, int y0, int cw, int rh, int cols, int top, int n, int vis, const float* m60); /* rI unitListWindowDrawCursor */
void fe10_mouse_option_row(void);       /* rF optionMenuRowsDraw: options list drawn */
int fe10_mouse_point(float* x, float* y, const float* m60); /* screens with their own cells */
void fe10_mouse_index(int ca, int cb, int ta, int tb, int mr);
void fe10_mouse_wheel(int d);           /* main thread: wheel notch, d > 0 up */
void fe10_mouse_confirm(void);          /* after fe10_mouse_point's click: press the button */
uint32_t fe10_mouse_pad(void);         /* game thread: d-pad presses of the gauntlet chase */
void fe10_mouse_cursor_after(int held);  /* the game's pad bits held */
void fe10_mouse_pan(float x, float y);  /* camera keys: right / up on the picture, -1..1 */
int fe10_mouse_map_free(void);          /* 1 while the player moves the map cursor (not target choice) */
/* ---- mouse pointer (pointer.cpp, main thread) ---- */
void fe10_pointer_update(int modMenuOpen); /* every mouse motion: gauntlet or system arrow */
int fe10_pointer_gauntlet(void);        /* settings.ini [input] pointer = gauntlet|system */
void fe10_pointer_set(int gauntlet);
/* ---- touch overlay (touch.cpp) ---- */
void fe10_touch_init(void);             /* after fe10_settings_load */
void fe10_touch_event(const void* sdlEvent); /* main thread, every SDL event */
void fe10_touch_draw(void);             /* game thread, inside the ImGui frame */
uint32_t fe10_touch_buttons(void);      /* buttons held through the overlay */
int fe10_touch_enabled(void);
void fe10_touch_menu(void);             /* mod menu page "Touch" */

/* FE10_TOUCH_SIM="F:X,Y[:N];..." (tests without a finger): from frame F, a finger rests at
   the normalised window position X,Y for N frames (default 20) */
void fe10_touch_frame(int frame);

#ifdef __cplusplus
}
#endif

#endif
