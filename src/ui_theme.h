#ifndef PYTYLIKI_UI_THEME_H
#define PYTYLIKI_UI_THEME_H

/* MORA v3 presentation tokens for the native Win32 workstation.
 * Hardware telemetry remains cyan and source-specific in its own domain adapter.
 * Include after windows.h so RGB is defined.
 */
#define PL_UI_WINDOW_BG       RGB(8,9,11)
#define PL_UI_PANEL_BG        RGB(18,21,26)
#define PL_UI_HEADER_BG       RGB(18,21,26)
#define PL_UI_PRIMARY         RGB(255,230,0)
#define PL_UI_PRIMARY_HOVER   RGB(255,242,154)
#define PL_UI_PRIMARY_DOWN    RGB(185,146,0)
#define PL_UI_DANGER          RGB(225,116,112)
#define PL_UI_DANGER_HOVER    RGB(242,142,136)
#define PL_UI_DANGER_DOWN     RGB(170,69,65)
#define PL_UI_BORDER          RGB(52,57,65)
#define PL_UI_TEXT            RGB(246,247,244)
#define PL_UI_MUTED_TEXT      RGB(165,171,180)
#define PL_UI_DISABLED_BG     RGB(37,42,49)
#define PL_UI_DISABLED_TEXT   RGB(127,135,146)
#define PL_UI_FOCUS           RGB(255,230,0)
#define PL_UI_TELEMETRY       RGB(119,200,208)
#define PL_UI_SELECTION       RGB(59,53,0)
#define PL_UI_BEVEL_LIGHT     RGB(52,57,65)
#define PL_UI_BEVEL_DARK      RGB(0,0,0)
#define PL_UI_MINIMUM_TARGET_PX 44
#define PL_UI_FOCUS_RING_WIDTH_PX 2
#define PL_UI_BEVEL_TOP        RGB(255,255,255)
#define PL_UI_BEVEL_BOTTOM     RGB(0,0,0)

#endif /* PYTYLIKI_UI_THEME_H */
