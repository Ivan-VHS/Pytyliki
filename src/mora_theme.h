#ifndef PYTYLIKI_MORA_THEME_H
#define PYTYLIKI_MORA_THEME_H

/* Technical Atlas palette for the native Win32 processor workstation.
 * Include after windows.h so RGB is available. Optional backdrop APIs retain
 * a solid, opaque fallback; no transparency is required for readability.
 */
#define MORA_GLASS_BACKDROP_ATTRIBUTE 38
#define MORA_GLASS_BACKDROP_MAIN_WINDOW 2

/* Teal Industrial semantic palette for native Win32 workstation surfaces.
 * The five product colors own application chrome. Diagnostic/status colors
 * keep their established meaning and are intentionally not brand-recolored.
 * Include after windows.h so RGB is available.
 */
#define MORA_IMPERIAL_PAGE RGB(4,4,4)
#define MORA_IMPERIAL_HEADER RGB(4,4,4)
#define MORA_IMPERIAL_SURFACE RGB(19,80,91)
#define MORA_IMPERIAL_LOG RGB(8,28,32)
#define MORA_IMPERIAL_TEXT RGB(215,217,206)
#define MORA_IMPERIAL_SECONDARY RGB(215,217,206)
#define MORA_IMPERIAL_MUTED RGB(215,217,206)
#define MORA_IMPERIAL_BRAND RGB(17,157,164)
#define MORA_IMPERIAL_BRAND_HOVER RGB(12,116,137)
#define MORA_IMPERIAL_ON_BRAND RGB(4,4,4)
#define MORA_IMPERIAL_SIGNAL RGB(255,119,119)
#define MORA_IMPERIAL_ON_SIGNAL RGB(4,4,4)
#define MORA_IMPERIAL_SELECTION RGB(19,80,91)
#define MORA_IMPERIAL_BORDER RGB(12,116,137)
#define MORA_IMPERIAL_FOCUS RGB(17,157,164)
#define MORA_IMPERIAL_SUCCESS RGB(110,218,163)
#define MORA_IMPERIAL_WARNING RGB(255,215,0)
#define MORA_IMPERIAL_ERROR RGB(255,119,119)
#define MORA_IMPERIAL_INFO RGB(121,184,255)

/* Audio-derived semantic aliases remain stable for existing consumers. */
#define MORA_IMPERIAL_TONIC MORA_IMPERIAL_PAGE
#define MORA_IMPERIAL_MEDIANT MORA_IMPERIAL_SECONDARY
#define MORA_IMPERIAL_DOMINANT MORA_IMPERIAL_BRAND
#define MORA_IMPERIAL_ON_DOMINANT MORA_IMPERIAL_ON_BRAND
#define MORA_IMPERIAL_OLIVE RGB(110,218,163)
#define MORA_IMPERIAL_ON_OLIVE RGB(4,4,4)

/* Premium structural details: thin edge light only; never behind data. */
#define MORA_IMPERIAL_CHASSIS RGB(4,4,4)
#define MORA_IMPERIAL_METAL RGB(19,80,91)
#define MORA_IMPERIAL_METAL_EDGE RGB(215,217,206)
#define MORA_IMPERIAL_CYAN RGB(17,157,164)
#define MORA_IMPERIAL_BRASS RGB(12,116,137)
#define MORA_IMPERIAL_GLASS RGB(8,28,32)
#define MORA_IMPERIAL_GLASS_ELEVATED RGB(19,80,91)
#define MORA_IMPERIAL_GLASS_EDGE RGB(12,116,137)
#define MORA_IMPERIAL_GOLD_GLOW RGB(17,157,164)
#define MORA_IMPERIAL_PROGRESS_TRACK RGB(19,80,91)

/* Light Teal Industrial profile: dust-grey canvas, dark text and teal actions. */
#define MORA_LIGHT_PAGE RGB(215,217,206)
#define MORA_LIGHT_HEADER RGB(215,217,206)
#define MORA_LIGHT_SURFACE RGB(230,232,223)
#define MORA_LIGHT_LOG RGB(239,240,233)
#define MORA_LIGHT_TEXT RGB(4,4,4)
#define MORA_LIGHT_SECONDARY RGB(19,80,91)
#define MORA_LIGHT_MUTED RGB(19,80,91)
#define MORA_LIGHT_BRAND RGB(19,80,91)
#define MORA_LIGHT_BRAND_HOVER RGB(19,80,91)
#define MORA_LIGHT_ON_BRAND RGB(215,217,206)
#define MORA_LIGHT_SIGNAL RGB(150,56,47)
#define MORA_LIGHT_ON_SIGNAL RGB(255,255,255)
#define MORA_LIGHT_SELECTION RGB(17,157,164)
#define MORA_LIGHT_BORDER RGB(12,116,137)
#define MORA_LIGHT_FOCUS RGB(19,80,91)
#define MORA_LIGHT_SUCCESS RGB(55,98,71)
#define MORA_LIGHT_WARNING RGB(129,92,46)
#define MORA_LIGHT_ERROR RGB(150,56,47)
#define MORA_LIGHT_INFO RGB(53,94,112)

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
