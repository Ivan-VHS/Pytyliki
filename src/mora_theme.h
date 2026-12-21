#ifndef PYTYLIKI_MORA_THEME_H
#define PYTYLIKI_MORA_THEME_H

/* Technical Atlas palette for the native Win32 processor workstation.
 * Include after windows.h so RGB is available. Optional backdrop APIs retain
 * a solid, opaque fallback; no transparency is required for readability.
 */
#define MORA_GLASS_BACKDROP_ATTRIBUTE 38
#define MORA_GLASS_BACKDROP_MAIN_WINDOW 2

/* MORA 2026 native Win32 semantic palette.
 * Include after windows.h so RGB is available. Keep these values presentation-only.
 * Brushed metal/chrome are structural details; status hues retain fixed meaning.
 */
#define MORA_IMPERIAL_PAGE RGB(33,25,19)
#define MORA_IMPERIAL_HEADER RGB(45,33,27)
#define MORA_IMPERIAL_SURFACE RGB(58,43,33)
#define MORA_IMPERIAL_LOG RGB(23,17,13)
#define MORA_IMPERIAL_TEXT RGB(248,250,252)
#define MORA_IMPERIAL_SECONDARY RGB(231,210,184)
#define MORA_IMPERIAL_MUTED RGB(196,169,138)
#define MORA_IMPERIAL_BRAND RGB(0,82,204)
#define MORA_IMPERIAL_BRAND_HOVER RGB(31,111,218)
#define MORA_IMPERIAL_ON_BRAND RGB(255,249,241)
#define MORA_IMPERIAL_SIGNAL RGB(196,58,69)
#define MORA_IMPERIAL_ON_SIGNAL RGB(255,249,241)
#define MORA_IMPERIAL_SELECTION RGB(58,74,94)
#define MORA_IMPERIAL_BORDER RGB(92,69,57)
#define MORA_IMPERIAL_FOCUS RGB(31,111,218)
#define MORA_IMPERIAL_SUCCESS RGB(46,173,104)
#define MORA_IMPERIAL_WARNING RGB(222,166,79)
#define MORA_IMPERIAL_ERROR RGB(255,107,114)
#define MORA_IMPERIAL_INFO RGB(108,168,255)
#define MORA_IMPERIAL_OLIVE RGB(46,173,104)
#define MORA_IMPERIAL_ON_OLIVE RGB(255,249,241)

/* Premium structural details: thin edge light only; do not use behind data. */
#define MORA_IMPERIAL_CHASSIS RGB(23,17,13)
#define MORA_IMPERIAL_METAL RGB(45,33,27)
#define MORA_IMPERIAL_METAL_EDGE RGB(138,98,66)
#define MORA_IMPERIAL_CYAN RGB(108,168,255)
#define MORA_IMPERIAL_BRASS RGB(216,192,160)

/* Native Win32 light / XP-inspired profile. */
#define MORA_LIGHT_PAGE RGB(245,240,232)
#define MORA_LIGHT_HEADER RGB(92,69,57)
#define MORA_LIGHT_SURFACE RGB(255,249,241)
#define MORA_LIGHT_LOG RGB(233,224,211)
#define MORA_LIGHT_TEXT RGB(45,33,27)
#define MORA_LIGHT_SECONDARY RGB(92,69,57)
#define MORA_LIGHT_MUTED RGB(138,98,66)
#define MORA_LIGHT_BRAND RGB(0,57,166)
#define MORA_LIGHT_BRAND_HOVER RGB(0,43,120)
#define MORA_LIGHT_ON_BRAND RGB(255,249,241)
#define MORA_LIGHT_SIGNAL RGB(184,44,55)
#define MORA_LIGHT_ON_SIGNAL RGB(255,249,241)
#define MORA_LIGHT_SELECTION RGB(220,232,244)
#define MORA_LIGHT_BORDER RGB(215,200,183)
#define MORA_LIGHT_FOCUS RGB(0,57,166)
#define MORA_LIGHT_SUCCESS RGB(24,122,69)
#define MORA_LIGHT_WARNING RGB(138,90,0)
#define MORA_LIGHT_ERROR RGB(184,44,55)
#define MORA_LIGHT_INFO RGB(0,57,166)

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
