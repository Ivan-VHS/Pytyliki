#ifndef PYTYLIKI_UI_THEME_H
#define PYTYLIKI_UI_THEME_H

/* MORA 2027 semantic tokens for the native Win32 workstation.
 * Hardware telemetry remains cyan and source-specific.
 * Include after windows.h so RGB is defined.
 */
#define PL_UI_WINDOW_BG       RGB(7,7,7)
#define PL_UI_PANEL_BG        RGB(20,20,20)
#define PL_UI_HEADER_BG       RGB(9,9,9)
#define PL_UI_PRIMARY         RGB(255,230,0)
#define PL_UI_PRIMARY_HOVER   RGB(255,242,122)
#define PL_UI_PRIMARY_DOWN    RGB(214,190,0)
#define PL_UI_DANGER          RGB(240,139,139)
#define PL_UI_DANGER_HOVER    RGB(255,170,166)
#define PL_UI_DANGER_DOWN     RGB(166,72,72)
#define PL_UI_BORDER          RGB(52,52,52)
#define PL_UI_TEXT            RGB(247,247,243)
#define PL_UI_MUTED_TEXT      RGB(166,166,160)
#define PL_UI_DISABLED_BG     RGB(29,29,29)
#define PL_UI_DISABLED_TEXT   RGB(130,130,124)
#define PL_UI_FOCUS           RGB(255,230,0)
#define PL_UI_TELEMETRY       RGB(119,200,208)
#define PL_UI_SELECTION       RGB(59,48,0)
#define PL_UI_BEVEL_LIGHT     RGB(52,52,52)
#define PL_UI_BEVEL_DARK      RGB(0,0,0)
#define PL_UI_MINIMUM_TARGET_PX 44
#define PL_UI_FOCUS_RING_WIDTH_PX 2
#define PL_UI_BEVEL_TOP        RGB(255,255,255)
#define PL_UI_BEVEL_BOTTOM     RGB(0,0,0)

#endif /* PYTYLIKI_UI_THEME_H */
