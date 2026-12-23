#ifndef PYTYLIKI_UI_THEME_H
#define PYTYLIKI_UI_THEME_H

/* Mora noir presentation tokens for every native Win32 workbench surface.
 * Hardware telemetry remains source-specific in its domain adapter.
 * Include after windows.h so RGB is defined.
 */
#define PL_UI_WINDOW_BG       RGB(5,5,5)
#define PL_UI_PANEL_BG        RGB(20,20,20)
#define PL_UI_HEADER_BG       RGB(12,12,12)
#define PL_UI_PRIMARY         RGB(255,215,0)
#define PL_UI_PRIMARY_HOVER   RGB(255,230,100)
#define PL_UI_PRIMARY_DOWN    RGB(204,160,0)
#define PL_UI_DANGER          RGB(225,116,112)
#define PL_UI_DANGER_HOVER    RGB(242,142,136)
#define PL_UI_DANGER_DOWN     RGB(170,69,65)
#define PL_UI_BORDER          RGB(58,58,58)
#define PL_UI_TEXT            RGB(255,255,255)
#define PL_UI_MUTED_TEXT      RGB(166,166,166)
#define PL_UI_DISABLED_BG     RGB(32,32,32)
#define PL_UI_DISABLED_TEXT   RGB(130,130,130)
#define PL_UI_FOCUS           RGB(255,215,0)
#define PL_UI_TELEMETRY       RGB(119,200,208)
#define PL_UI_SELECTION       RGB(43,34,0)
#define PL_UI_BEVEL_LIGHT     RGB(58,58,58)
#define PL_UI_BEVEL_DARK      RGB(0,0,0)
#define PL_UI_MINIMUM_TARGET_PX 44
#define PL_UI_FOCUS_RING_WIDTH_PX 2
#define PL_UI_BEVEL_TOP        RGB(255,255,255)
#define PL_UI_BEVEL_BOTTOM     RGB(0,0,0)

#endif /* PYTYLIKI_UI_THEME_H */
