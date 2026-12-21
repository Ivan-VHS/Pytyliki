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
#define MORA_IMPERIAL_PAGE RGB(12,11,9)
#define MORA_IMPERIAL_HEADER RGB(9,8,7)
#define MORA_IMPERIAL_SURFACE RGB(24,21,17)
#define MORA_IMPERIAL_LOG RGB(24,21,17)
#define MORA_IMPERIAL_TEXT RGB(243,237,228)
#define MORA_IMPERIAL_SECONDARY RGB(216,201,182)
#define MORA_IMPERIAL_MUTED RGB(179,161,141)
#define MORA_IMPERIAL_BRAND RGB(232,190,118)
#define MORA_IMPERIAL_BRAND_HOVER RGB(241,211,154)
#define MORA_IMPERIAL_ON_BRAND RGB(33,24,15)
#define MORA_IMPERIAL_SIGNAL RGB(232,137,125)
#define MORA_IMPERIAL_ON_SIGNAL RGB(33,15,13)
#define MORA_IMPERIAL_SELECTION RGB(64,51,38)
#define MORA_IMPERIAL_BORDER RGB(90,73,55)
#define MORA_IMPERIAL_FOCUS RGB(232,190,118)
#define MORA_IMPERIAL_SUCCESS RGB(143,198,160)
#define MORA_IMPERIAL_WARNING RGB(232,190,118)
#define MORA_IMPERIAL_ERROR RGB(232,137,125)
#define MORA_IMPERIAL_INFO RGB(134,185,213)

/* Audio-derived semantic roles: C/G tonic, minor third, perfect fifth. */
#define MORA_IMPERIAL_TONIC MORA_IMPERIAL_PAGE
#define MORA_IMPERIAL_MEDIANT MORA_IMPERIAL_SECONDARY
#define MORA_IMPERIAL_DOMINANT MORA_IMPERIAL_BRAND
#define MORA_IMPERIAL_ON_DOMINANT MORA_IMPERIAL_ON_BRAND
#define MORA_IMPERIAL_OLIVE RGB(143,198,160)
#define MORA_IMPERIAL_ON_OLIVE RGB(33,24,15)

/* Premium structural details: thin edge light only; do not use behind data. */
#define MORA_IMPERIAL_CHASSIS RGB(9,8,7)
#define MORA_IMPERIAL_METAL RGB(90,73,55)
#define MORA_IMPERIAL_METAL_EDGE RGB(216,201,182)
#define MORA_IMPERIAL_CYAN RGB(134,185,213)
#define MORA_IMPERIAL_BRASS RGB(241,211,154)
#define MORA_IMPERIAL_GLASS RGB(24,21,17)
#define MORA_IMPERIAL_GLASS_ELEVATED RGB(37,32,26)
#define MORA_IMPERIAL_GLASS_EDGE RGB(90,73,55)
#define MORA_IMPERIAL_GOLD_GLOW RGB(232,190,118)
#define MORA_IMPERIAL_PROGRESS_TRACK RGB(60,51,42)

/* Native Win32 warm paper profile: plaster, timber and ink. */
#define MORA_LIGHT_PAGE RGB(241,234,224)
#define MORA_LIGHT_HEADER RGB(48,36,27)
#define MORA_LIGHT_SURFACE RGB(251,247,240)
#define MORA_LIGHT_LOG RGB(245,239,230)
#define MORA_LIGHT_TEXT RGB(32,25,19)
#define MORA_LIGHT_SECONDARY RGB(75,59,45)
#define MORA_LIGHT_MUTED RGB(98,81,64)
#define MORA_LIGHT_BRAND RGB(128,80,44)
#define MORA_LIGHT_BRAND_HOVER RGB(112,67,35)
#define MORA_LIGHT_ON_BRAND RGB(255,255,255)
#define MORA_LIGHT_SIGNAL RGB(159,63,52)
#define MORA_LIGHT_ON_SIGNAL RGB(255,255,255)
#define MORA_LIGHT_SELECTION RGB(232,213,184)
#define MORA_LIGHT_BORDER RGB(204,189,170)
#define MORA_LIGHT_FOCUS RGB(128,80,44)
#define MORA_LIGHT_SUCCESS RGB(55,106,72)
#define MORA_LIGHT_WARNING RGB(121,85,35)
#define MORA_LIGHT_ERROR RGB(159,63,52)
#define MORA_LIGHT_INFO RGB(48,93,114)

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
