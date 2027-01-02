#pragma once

// Stored in the padding of a queued 2D command. Zero means no panel motion.
enum Fe10Panel { FE10_NO_PANEL, FE10_TERRAIN, FE10_UNIT_INFO, FE10_CONTROLS, FE10_COUNTDOWN, FE10_PANEL_COUNT };

#ifdef __cplusplus
extern "C" {
#endif
void fe10_panel_begin(enum Fe10Panel id, const void* owner, float x, float y, int alpha);
void fe10_panel_end(void);

enum Fe10MenuPart { FE10_MENU_FRAME, FE10_MENU_ROW, FE10_MENU_CURSOR, FE10_MENU_MARKER,
                    FE10_MENU_WINDOW, FE10_MENU_OVERLAY, FE10_UNIT_STATUS, FE10_UNIT_HP,
                    FE10_PORTRAIT, FE10_DIALOG, FE10_SPEAKER, FE10_FORECAST, FE10_GAUGE,
                    FE10_STAT_CARD, FE10_NAME, FE10_NUMBER, FE10_EXPERIENCE, FE10_EXP_FILL,
                    FE10_FILE_TITLE, FE10_FILE_CARD, FE10_FILE_SLOT, FE10_FILE_RANK,
                    FE10_FILE_FADE, FE10_FILE_ARROW, FE10_HELP_BOX, FE10_HELP_TEXT,
                    FE10_CAPTION, FE10_TUTORIAL, FE10_STATUS_HEADER, FE10_STATUS_PAGE,
                    FE10_STATUS_FOOTER, FE10_OPTIONS, FE10_CONFIG_ROWS, FE10_CONFIG_CURSOR,
                    FE10_MESSAGE_LOG, FE10_FLAKE, FE10_NOTICE, FE10_PICTURE, FE10_TEXT, FE10_LENS_FLARE,
                    FE10_TIP, FE10_DIMMER, FE10_MAP_GAUGE, FE10_MAP_HIGHLIGHT };
void fe10_menu_begin(const void* owner, const void* widget, enum Fe10MenuPart part);
void fe10_portrait_begin(const void* face, const void* texture, int x, int y, int alpha, int light);
void fe10_status_page_begin(const void* window, const void* unit, unsigned page);
int fe10_dialog_fading(const void* window);
void fe10_menu_end(void);
extern int fe10_menu_active;
void fe10_menu_command(unsigned char* cmd, const float* matrix, int alpha, int brightness);

unsigned char fe10_panel_tag(void);
void fe10_panel_draw(unsigned char tag);
#ifdef __cplusplus
}
#endif
