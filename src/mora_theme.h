#ifndef PYTYLIKI_MORA_THEME_H
#define PYTYLIKI_MORA_THEME_H

/* Technical Atlas palette for the native Win32 processor workstation.
 * Include after windows.h so RGB is available. Optional backdrop APIs retain
 * a solid, opaque fallback; no transparency is required for readability.
 */
#define MORA_GLASS_BACKDROP_ATTRIBUTE 38
#define MORA_GLASS_BACKDROP_MAIN_WINDOW 2

/* Natural triad 01 · volcanic basalt / snow quartz / honey amber. Legacy macro names remain source-compatible.
 * Include after windows.h so RGB is available. Keep these values presentation-only.
 * Brushed metal/chrome are structural details; status hues retain fixed meaning.
 */
#define MORA_IMPERIAL_PAGE RGB(10,11,14)
#define MORA_IMPERIAL_HEADER RGB(18,19,23)
#define MORA_IMPERIAL_SURFACE RGB(33,34,37)
#define MORA_IMPERIAL_LOG RGB(33,34,37)
#define MORA_IMPERIAL_TEXT RGB(255,255,255)
#define MORA_IMPERIAL_SECONDARY RGB(226,226,226)
#define MORA_IMPERIAL_MUTED RGB(182,182,183)
#define MORA_IMPERIAL_BRAND RGB(255,184,0)
#define MORA_IMPERIAL_BRAND_HOVER RGB(235,169,0)
#define MORA_IMPERIAL_ON_BRAND RGB(0,0,0)
#define MORA_IMPERIAL_SIGNAL RGB(255,123,123)
#define MORA_IMPERIAL_ON_SIGNAL RGB(0,0,0)
#define MORA_IMPERIAL_SELECTION RGB(71,54,10)
#define MORA_IMPERIAL_BORDER RGB(47,48,51)
#define MORA_IMPERIAL_FOCUS RGB(255,184,0)
#define MORA_IMPERIAL_SUCCESS RGB(110,218,163)
#define MORA_IMPERIAL_WARNING RGB(255,184,0)
#define MORA_IMPERIAL_ERROR RGB(255,123,123)
#define MORA_IMPERIAL_INFO RGB(121,184,255)

/* Audio-derived semantic roles: C/G tonic, minor third, perfect fifth. */
#define MORA_IMPERIAL_TONIC MORA_IMPERIAL_PAGE
#define MORA_IMPERIAL_MEDIANT MORA_IMPERIAL_SECONDARY
#define MORA_IMPERIAL_DOMINANT MORA_IMPERIAL_BRAND
#define MORA_IMPERIAL_ON_DOMINANT MORA_IMPERIAL_ON_BRAND
#define MORA_IMPERIAL_OLIVE RGB(110,218,163)
#define MORA_IMPERIAL_ON_OLIVE RGB(0,0,0)

/* Premium structural details: thin edge light only; do not use behind data. */
#define MORA_IMPERIAL_CHASSIS RGB(10,11,14)
#define MORA_IMPERIAL_METAL RGB(47,48,51)
#define MORA_IMPERIAL_METAL_EDGE RGB(216,192,160)
#define MORA_IMPERIAL_CYAN RGB(121,184,255)
#define MORA_IMPERIAL_BRASS RGB(235,169,0)
#define MORA_IMPERIAL_GLASS RGB(33,34,37)
#define MORA_IMPERIAL_GLASS_ELEVATED RGB(47,48,51)
#define MORA_IMPERIAL_GLASS_EDGE RGB(47,48,51)
#define MORA_IMPERIAL_GOLD_GLOW RGB(255,184,0)
#define MORA_IMPERIAL_PROGRESS_TRACK RGB(47,48,51)

/* Legacy light alias now follows triad 04 · alpine glacier / ultramarine. */
#define MORA_LIGHT_PAGE RGB(248,250,252)
#define MORA_LIGHT_HEADER RGB(239,243,248)
#define MORA_LIGHT_SURFACE RGB(225,227,231)
#define MORA_LIGHT_LOG RGB(225,227,231)
#define MORA_LIGHT_TEXT RGB(0,0,0)
#define MORA_LIGHT_SECONDARY RGB(30,30,30)
#define MORA_LIGHT_MUTED RGB(74,75,76)
#define MORA_LIGHT_BRAND RGB(0,102,255)
#define MORA_LIGHT_BRAND_HOVER RGB(20,114,255)
#define MORA_LIGHT_ON_BRAND RGB(255,255,255)
#define MORA_LIGHT_SIGNAL RGB(165,42,42)
#define MORA_LIGHT_ON_SIGNAL RGB(255,255,255)
#define MORA_LIGHT_SELECTION RGB(186,213,253)
#define MORA_LIGHT_BORDER RGB(211,214,218)
#define MORA_LIGHT_FOCUS RGB(0,102,255)
#define MORA_LIGHT_SUCCESS RGB(22,107,67)
#define MORA_LIGHT_WARNING RGB(131,85,0)
#define MORA_LIGHT_ERROR RGB(165,42,42)
#define MORA_LIGHT_INFO RGB(22,88,165)

/* Light adapter values match the shared Technical Atlas paper palette. */
#define MORA_LIGHT_PAGE             RGB(241,245,247)
#define MORA_LIGHT_HEADER           RGB(255,255,255)
#define MORA_LIGHT_SURFACE          RGB(255,255,255)
#define MORA_LIGHT_LOG              RGB(228,237,241)
#define MORA_LIGHT_TEXT             RGB(18,45,60)
#define MORA_LIGHT_BRAND            RGB(40,103,131)
#define MORA_LIGHT_BRAND_HOVER      RGB(31,83,106)
#define MORA_LIGHT_ON_BRAND         RGB(255,255,255)
#define MORA_LIGHT_SELECTION        RGB(216,231,237)
#define MORA_LIGHT_BORDER           RGB(191,205,211)

#endif
