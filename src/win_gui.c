#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winreg.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "core.h"
#include "processor.h"
#include "dsp.h"
#include "metric_geometry.h"
#include "metric_registry.h"
#include "embedded.h"
#include "ui_ux_policy.h"
#include "mora_theme.h"

#ifndef WM_DPICHANGED
#define WM_DPICHANGED 0x02E0
#endif

#define ID_PROFILE 1001
#define ID_SUITE 1002
#define ID_REVIEW 1003
#define ID_LOAD_WAV 1004
#define ID_TONE 1005
#define ID_LOWPASS 1006
#define ID_COMPRESS 1007
#define ID_SATURATE 1008
#define ID_MEASURE 1009
#define ID_EXPORT 1010
#define ID_GAIN 1011
#define ID_CLEAR 1012
#define ID_SAVE_REPORT 1013
#define ID_METRIC_LAB 1014
#define ID_EMBEDDED 1015
#define ID_THEME 1016
#define ID_MOTION 1017
#define ID_CUTOFF 1101
#define ID_THRESHOLD 1102
#define ID_RATIO 1103
#define ID_DRIVE 1104
#define ID_GAIN_VALUE 1105
#define ID_MOTION_REDUCE 1301
#define ID_MOTION_ECO 1302
#define ID_MOTION_SYNC 1303
#define ID_MOTION_SAVE 1304
#define ID_MOTION_EXPRESSIVE 1306
#define ID_MOTION_CANCEL 1305
#define ID_MOTION_MODE 1306
#define ID_HOTKEY_SCAN 1401
#define ID_HOTKEY_SUITE 1402
#define ID_HOTKEY_SAVE 1403
#define ID_HOTKEY_CLEAR 1404
#define ID_HOTKEY_MOTION 1405
#define ID_HOTKEY_ZOOM_IN 1406
#define ID_HOTKEY_ZOOM_OUT 1407
#define ID_HOTKEY_ZOOM_RESET 1408

static HWND g_log;
static HWND g_main;
static HFONT g_font;
static HFONT g_log_font;
static int g_log_font_size = 14;
static HFONT g_brand_font;
static HBRUSH g_page_brush, g_input_brush, g_log_brush;
typedef struct py_theme_palette {
    COLORREF page, header, surface, log, text, secondary, muted;
    COLORREF brand, brand_hover, on_brand, signal, on_signal;
    COLORREF selection, border, focus;
} py_theme_palette;

static const py_theme_palette g_natural_palettes[9] = {
    {RGB(10,11,14),RGB(18,19,23),RGB(33,34,37),RGB(33,34,37),RGB(255,255,255),RGB(226,226,226),RGB(182,182,183),RGB(255,184,0),RGB(235,169,0),RGB(0,0,0),RGB(255,123,123),RGB(0,0,0),RGB(71,54,10),RGB(76,77,79),RGB(255,184,0)},
    {RGB(13,27,42),RGB(20,37,54),RGB(34,47,62),RGB(34,47,62),RGB(255,255,255),RGB(226,228,229),RGB(182,187,191),RGB(255,107,53),RGB(255,119,69),RGB(0,0,0),RGB(255,123,123),RGB(0,0,0),RGB(74,47,45),RGB(72,84,97),RGB(255,107,53)},
    {RGB(17,34,27),RGB(23,42,34),RGB(40,55,48),RGB(40,55,48),RGB(255,255,255),RGB(226,228,228),RGB(184,189,187),RGB(242,169,0),RGB(243,176,20),RGB(0,0,0),RGB(255,123,123),RGB(0,0,0),RGB(73,68,20),RGB(81,93,86),RGB(242,169,0)},
    {RGB(248,250,252),RGB(239,243,248),RGB(225,227,231),RGB(225,227,231),RGB(0,0,0),RGB(30,30,30),RGB(74,75,76),RGB(0,102,255),RGB(20,114,255),RGB(255,255,255),RGB(165,42,42),RGB(255,255,255),RGB(186,213,253),RGB(183,186,193),RGB(0,102,255)},
    {RGB(250,246,240),RGB(241,236,229),RGB(228,224,219),RGB(228,224,219),RGB(0,0,0),RGB(30,30,29),RGB(75,74,72),RGB(217,78,52),RGB(220,92,68),RGB(0,0,0),RGB(165,42,42),RGB(255,255,255),RGB(242,204,193),RGB(190,186,182),RGB(217,78,52)},
    {RGB(238,244,242),RGB(227,235,232),RGB(216,223,222),RGB(216,223,222),RGB(0,0,0),RGB(29,29,29),RGB(71,73,73),RGB(255,79,94),RGB(255,93,107),RGB(0,0,0),RGB(165,42,42),RGB(255,255,255),RGB(242,203,205),RGB(178,186,187),RGB(255,79,94)},
    {RGB(6,18,30),RGB(17,33,46),RGB(28,41,51),RGB(28,41,51),RGB(255,255,255),RGB(225,227,228),RGB(180,184,188),RGB(0,229,168),RGB(0,211,155),RGB(0,0,0),RGB(255,123,123),RGB(0,0,0),RGB(4,71,64),RGB(69,81,89),RGB(0,229,168)},
    {RGB(27,16,38),RGB(39,28,54),RGB(49,39,58),RGB(49,39,58),RGB(255,255,255),RGB(228,226,229),RGB(187,183,190),RGB(245,183,0),RGB(225,168,0),RGB(0,0,0),RGB(255,123,123),RGB(0,0,0),RGB(82,58,28),RGB(89,80,95),RGB(245,183,0)},
    {RGB(12,15,13),RGB(20,24,21),RGB(35,38,36),RGB(35,38,36),RGB(255,255,255),RGB(226,226,226),RGB(182,183,182),RGB(163,230,53),RGB(150,212,49),RGB(0,0,0),RGB(255,123,123),RGB(0,0,0),RGB(50,69,23),RGB(76,79,77),RGB(163,230,53)}
};
static const char *const g_theme_labels[9] = {
    "01 VOLCANIC AMBER", "02 FJORD COPPER", "03 PINE SAFFRON",
    "04 ALPINE COBALT", "05 DUNE TERRACOTTA", "06 EUCALYPTUS CORAL",
    "07 OCEAN BIOLUMINESCENCE", "08 FIG NECTAR", "09 BASALT MOSS"
};
static int g_theme_index = 0;

static const py_theme_palette *active_palette(void) {
    const int index = g_theme_index < 0 || g_theme_index >= 9 ? 0 : g_theme_index;
    return &g_natural_palettes[index];
}
static COLORREF page_color(void) { return active_palette()->page; }
static COLORREF header_color(void) { return active_palette()->header; }
static COLORREF contrast_safe_text(COLORREF proposed, COLORREF background) {
    if (pl_ui_text_contrast_meets(
        GetRValue(proposed), GetGValue(proposed), GetBValue(proposed),
        GetRValue(background), GetGValue(background), GetBValue(background), 0))
        return proposed;
    const COLORREF black = RGB(0,0,0);
    const COLORREF white = RGB(255,255,255);
    const double black_ratio = pl_ui_contrast_ratio_rgb(
        0,0,0,GetRValue(background),GetGValue(background),GetBValue(background));
    const double white_ratio = pl_ui_contrast_ratio_rgb(
        255,255,255,GetRValue(background),GetGValue(background),GetBValue(background));
    return black_ratio >= white_ratio ? black : white;
}
static COLORREF text_color(void) {
    return contrast_safe_text(active_palette()->text, page_color());
}
static COLORREF input_color(void) { return active_palette()->surface; }
static COLORREF log_color(void) { return active_palette()->log; }
static COLORREF blue_color(void) { return active_palette()->brand; }
static COLORREF blue_hover_color(void) { return active_palette()->brand_hover; }
static COLORREF red_color(void) { return active_palette()->signal; }
static COLORREF red_hover_color(void) { return active_palette()->signal; }
static COLORREF border_color(void) { return active_palette()->border; }
static COLORREF button_ink(int primary, int danger) {
    if (primary) return active_palette()->on_brand;
    if (danger) return active_palette()->on_signal;
    return active_palette()->secondary;
}
static int primary_button(UINT id) {
    return id==ID_PROFILE || id==ID_SUITE || id==ID_REVIEW || id==ID_SAVE_REPORT;
}
static int primary_button(UINT id) {
    return id==ID_PROFILE || id==ID_SUITE || id==ID_REVIEW || id==ID_SAVE_REPORT;
}
static void request_dpi_awareness(void) {
    HMODULE user32=GetModuleHandleA("user32.dll");
    if (user32) {
        typedef BOOL (WINAPI *dpi_context_fn)(HANDLE);
        dpi_context_fn set_context=(dpi_context_fn)GetProcAddress(user32,"SetProcessDpiAwarenessContext");
        if (set_context) { (void)set_context((HANDLE)(LONG_PTR)-4); return; }
    }
    SetProcessDPIAware();
}

static int apply_native_backdrop(HWND window) {
    HMODULE dwmapi = LoadLibraryA("dwmapi.dll");
    if (!dwmapi) return 0;

    typedef HRESULT (WINAPI *dwm_set_window_attribute_fn)(
        HWND, DWORD, LPCVOID, DWORD
    );
    dwm_set_window_attribute_fn set_attribute =
        (dwm_set_window_attribute_fn)GetProcAddress(dwmapi, "DwmSetWindowAttribute");
    if (!set_attribute) {
        FreeLibrary(dwmapi);
        return 0;
    }

    const DWORD backdrop_type = MORA_GLASS_BACKDROP_MAIN_WINDOW;
    const HRESULT result = set_attribute(
        window, MORA_GLASS_BACKDROP_ATTRIBUTE, &backdrop_type, sizeof(backdrop_type)
    );
    FreeLibrary(dwmapi);
    return result >= 0;
}
static void apply_theme_mode(int mode) {
    g_theme_index = mode < 0 || mode >= 9 ? 0 : mode;
}
static void load_theme_settings(void) {
    HKEY key;
    DWORD value = 0, size = sizeof(value), type = REG_DWORD;
    if (RegOpenKeyExA(HKEY_CURRENT_USER,
        "Software\\Ivan-VHS\\Pytyliki\\UI", 0, KEY_QUERY_VALUE, &key) == ERROR_SUCCESS) {
        if (RegQueryValueExA(key, "NaturalTriad", NULL, &type, (LPBYTE)&value, &size) == ERROR_SUCCESS
            && type == REG_DWORD && value < 9u) {
            apply_theme_mode((int)value);
        } else if (RegQueryValueExA(key, "ThemeMode", NULL, &type, (LPBYTE)&value, &size) == ERROR_SUCCESS
                   && type == REG_DWORD && value <= 2u) {
            apply_theme_mode(value == 0u ? 3 : value == 1u ? 0 : 0);
        }
        RegCloseKey(key);
    }

    char theme[64] = {0};
    DWORD length = GetEnvironmentVariableA("MORA_THEME_PALETTE", theme, (DWORD)sizeof(theme));
    if (length > 0 && length < sizeof(theme)) {
        int index = -1;
        for (int i = 0; i < 9; ++i) {
            char expected[8];
            (void)snprintf(expected, sizeof(expected), "%d", i + 1);
            if (lstrcmpiA(theme, expected) == 0) index = i;
        }
        if (index >= 0) apply_theme_mode(index);
        return;
    }
    length = GetEnvironmentVariableA("MORA_THEME_MODE", theme, (DWORD)sizeof(theme));
    if (length == 0 || length >= sizeof(theme)) return;
    if (lstrcmpiA(theme, "light") == 0) apply_theme_mode(3);
    else if (lstrcmpiA(theme, "mora") == 0 || lstrcmpiA(theme, "amber") == 0
             || lstrcmpiA(theme, "dark") == 0) apply_theme_mode(0);
}
static void save_theme_settings(void) {
    HKEY key;
    DWORD disposition = 0;
    if (RegCreateKeyExA(HKEY_CURRENT_USER,
        "Software\\Ivan-VHS\\Pytyliki\\UI", 0, NULL, 0,
        KEY_SET_VALUE, NULL, &key, &disposition) != ERROR_SUCCESS) return;
    const DWORD value = (DWORD)g_theme_index;
    RegSetValueExA(key, "NaturalTriad", 0, REG_DWORD, (const BYTE*)&value, sizeof(value));
    RegCloseKey(key);
}
static const char *theme_button_label(void) {
    return g_theme_labels[g_theme_index < 0 || g_theme_index >= 9 ? 0 : g_theme_index];
}

static void rebuild_brushes(void) {
    if (g_page_brush) DeleteObject(g_page_brush);
    if (g_input_brush) DeleteObject(g_input_brush);
    if (g_log_brush) DeleteObject(g_log_brush);
    g_page_brush = CreateSolidBrush(page_color());
    g_input_brush = CreateSolidBrush(input_color());
    g_log_brush = CreateSolidBrush(log_color());
}
static pl_audio_buffer g_audio = {0};

static void log_format(const char *fmt, ...);
static void apply_font(HWND control);

static void load_motion_settings(void) {
    HKEY key;
    DWORD value = 0, size = sizeof(value), type = REG_DWORD;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Ivan-VHS\\Pytyliki\\UI", 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS)
        return;
    size = sizeof(value);
    if (RegQueryValueExA(key, "ReduceMotion", NULL, &type, (LPBYTE)&value, &size) == ERROR_SUCCESS && type == REG_DWORD)
        g_reduce_motion = value != 0;
    value = 0; size = sizeof(value); type = REG_DWORD;
    if (RegQueryValueExA(key, "EcoVisuals", NULL, &type, (LPBYTE)&value, &size) == ERROR_SUCCESS && type == REG_DWORD)
        g_eco_visuals = value != 0;
    value = 0; size = sizeof(value); type = REG_DWORD;
    if (RegQueryValueExA(key, "MotionMode", NULL, &type, (LPBYTE)&value, &size) == ERROR_SUCCESS && type == REG_DWORD)
        g_motion_mode = value > 2 ? 0 : (int)value;
    if (g_reduce_motion) g_motion_mode = 2;
    RegCloseKey(key);
}

static void save_motion_settings(void) {
    HKEY key;
    DWORD disposition = 0;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, "Software\\Ivan-VHS\\Pytyliki\\UI", 0, NULL, 0,
        KEY_SET_VALUE, NULL, &key, &disposition) != ERROR_SUCCESS)
        return;
    g_reduce_motion = (g_motion_mode == 2);
    DWORD reduce = g_reduce_motion ? 1u : 0u;
    DWORD eco = g_eco_visuals ? 1u : 0u;
    DWORD mode = (DWORD)g_motion_mode;
    RegSetValueExA(key, "ReduceMotion", 0, REG_DWORD, (const BYTE*)&reduce, sizeof(reduce));
    RegSetValueExA(key, "EcoVisuals", 0, REG_DWORD, (const BYTE*)&eco, sizeof(eco));
    RegSetValueExA(key, "MotionMode", 0, REG_DWORD, (const BYTE*)&mode, sizeof(mode));
    RegCloseKey(key);
}

static void close_motion_dialog(HWND dialog) {
    if (IsWindow(dialog)) DestroyWindow(dialog);
}

static LRESULT CALLBACK motion_dialog_proc(HWND dialog, UINT message, WPARAM wparam, LPARAM lparam) {
    (void)lparam;
    switch (message) {
    case WM_CREATE: {
        HWND mode_label = CreateWindowExA(0, "STATIC", "Motion intensity",
            WS_CHILD | WS_VISIBLE | SS_LEFT, 22, 18, 430, 22,
            dialog, NULL, GetModuleHandleA(NULL), NULL);
        g_motion_mode_combo = CreateWindowExA(0, "COMBOBOX", "",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL,
            22, 42, 430, 120, dialog, (HMENU)(INT_PTR)ID_MOTION_MODE, GetModuleHandleA(NULL), NULL);
        SendMessageA(g_motion_mode_combo, CB_ADDSTRING, 0, (LPARAM)"Normal");
        SendMessageA(g_motion_mode_combo, CB_ADDSTRING, 0, (LPARAM)"Expressive");
        SendMessageA(g_motion_mode_combo, CB_ADDSTRING, 0, (LPARAM)"Reduced Motion");
        SendMessageA(g_motion_mode_combo, CB_SETCURSEL, (WPARAM)g_motion_mode, 0);
        g_motion_eco_check = CreateWindowExA(0, "BUTTON", "Eco / Low-CPU Visuals - suppress nonessential effects",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, 22, 82, 430, 44,
            dialog, (HMENU)(INT_PTR)ID_MOTION_ECO, GetModuleHandleA(NULL), NULL);
        g_motion_expressive_check = CreateWindowExA(0, "BUTTON", "Expressive Motion - stronger native spring-like presentation",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, 22, 94, 430, 28,
            dialog, (HMENU)(INT_PTR)ID_MOTION_EXPRESSIVE, GetModuleHandleA(NULL), NULL);
        HWND sync = CreateWindowExA(0, "BUTTON", "Sync to Transport / BPM (unavailable: no audio transport)",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, 22, 132, 430, 44,
            dialog, (HMENU)(INT_PTR)ID_MOTION_SYNC, GetModuleHandleA(NULL), NULL);
        HWND note = CreateWindowExA(0, "STATIC",
            "Normal: balanced motion. Expressive: longer window entrance. Reduced Motion: no spatial transition. BPM sync is unavailable in this workstation.",
            WS_CHILD | WS_VISIBLE | SS_LEFT, 22, 184, 430, 46, dialog, NULL, GetModuleHandleA(NULL), NULL);
        HWND save = CreateWindowExA(0, "BUTTON", "Save", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
            270, 242, 82, (int)pl_ui_preferred_target_px(), dialog, (HMENU)(INT_PTR)ID_MOTION_SAVE, GetModuleHandleA(NULL), NULL);
        HWND cancel = CreateWindowExA(0, "BUTTON", "Cancel", WS_CHILD | WS_VISIBLE | WS_TABSTOP,
            362, 242, 82, (int)pl_ui_preferred_target_px(), dialog, (HMENU)(INT_PTR)ID_MOTION_CANCEL, GetModuleHandleA(NULL), NULL);
        apply_font(mode_label); apply_font(g_motion_mode_combo); apply_font(g_motion_eco_check);
        apply_font(sync); apply_font(note); apply_font(save); apply_font(cancel);
        SendMessageA(g_motion_eco_check, BM_SETCHECK, g_eco_visuals ? BST_CHECKED : BST_UNCHECKED, 0);
        SendMessageA(g_motion_expressive_check, BM_SETCHECK, g_expressive_motion ? BST_CHECKED : BST_UNCHECKED, 0);
        EnableWindow(sync, FALSE);
        SetFocus(g_motion_mode_combo);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wparam) == ID_MOTION_SAVE) {
            LRESULT selected = SendMessageA(g_motion_mode_combo, CB_GETCURSEL, 0, 0);
            g_motion_mode = selected >= 0 && selected <= 2 ? (int)selected : 0;
            g_reduce_motion = (g_motion_mode == 2);
            g_eco_visuals = SendMessageA(g_motion_eco_check, BM_GETCHECK, 0, 0) == BST_CHECKED;
            g_expressive_motion = SendMessageA(g_motion_expressive_check, BM_GETCHECK, 0, 0) == BST_CHECKED;
            save_motion_settings();
            log_format("[UI MOTION] Mode %s | Eco Visuals %s | BPM sync unavailable without transport.\\r\\n",
                g_motion_mode == 2 ? "REDUCED" : g_motion_mode == 1 ? "EXPRESSIVE" : "NORMAL",
                g_eco_visuals ? "ON" : "OFF");
            close_motion_dialog(dialog);
            return 0;
        }
        if (LOWORD(wparam) == ID_MOTION_CANCEL) {
            close_motion_dialog(dialog);
            return 0;
        }
        break;
    case WM_KEYDOWN:
        if (wparam == VK_ESCAPE) {
            close_motion_dialog(dialog);
            return 0;
        }
        break;
    case WM_CLOSE:
        close_motion_dialog(dialog);
        return 0;
    case WM_NCDESTROY:
        g_motion_dialog = NULL;
        g_motion_mode_combo = NULL;
        g_motion_eco_check = NULL;
        g_motion_expressive_check = NULL;
        EnableWindow(g_main, TRUE);
        SetForegroundWindow(g_main);
        return 0;
    }
    return DefWindowProcA(dialog, message, wparam, lparam);
}

static void show_motion_settings(void) {
    if (g_motion_dialog && IsWindow(g_motion_dialog)) {
        SetForegroundWindow(g_motion_dialog);
        return;
    }
    EnableWindow(g_main, FALSE);
    g_motion_dialog = CreateWindowExA(WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT, "PytylikiMotionSettings",
        "UI Motion Settings", WS_CAPTION | WS_SYSMENU | WS_POPUP,
        CW_USEDEFAULT, CW_USEDEFAULT, 490, 320, g_main, NULL, GetModuleHandleA(NULL), NULL);
    if (!g_motion_dialog) {
        EnableWindow(g_main, TRUE);
        SetForegroundWindow(g_main);
        return;
    }
    ShowWindow(g_motion_dialog, SW_SHOW);
    UpdateWindow(g_motion_dialog);
}


static void log_text(const char *text) {
    if (!g_log || !text) return;
    SendMessageA(g_log, EM_SETSEL, (WPARAM)-1, (LPARAM)-1);
    SendMessageA(g_log, EM_REPLACESEL, FALSE, (LPARAM)text);
    SendMessageA(g_log, EM_SCROLLCARET, 0, 0);
}
static void log_format(const char *fmt, ...) {
    char buffer[2048]; va_list args; va_start(args, fmt);
    _vsnprintf(buffer, sizeof(buffer)-1, fmt, args); buffer[sizeof(buffer)-1] = '\0';
    va_end(args); log_text(buffer);
}
static void apply_font(HWND control) { if (g_font) SendMessageA(control, WM_SETFONT, (WPARAM)g_font, TRUE); }
static HWND add_label(HWND parent, const char *label, int id) {
    HWND h=CreateWindowExA(0,"STATIC",label,WS_CHILD|WS_VISIBLE|SS_LEFT,0,0,10,10,parent,(HMENU)(INT_PTR)id,GetModuleHandleA(NULL),NULL);
    apply_font(h); return h;
}
static HWND add_edit(HWND parent, const char *value, int id) {
    HWND h=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT",value,WS_CHILD|WS_VISIBLE|WS_TABSTOP|ES_AUTOHSCROLL|ES_LEFT,0,0,10,10,parent,(HMENU)(INT_PTR)id,GetModuleHandleA(NULL),NULL);
    apply_font(h); return h;
}
static double read_parameter(int id, double fallback) {
    char text[64], *end=NULL; GetWindowTextA(GetDlgItem(g_main,id),text,(int)sizeof(text));
    double value=strtod(text,&end);
    if (!text[0] || !end || *end || value!=value) return fallback;
    return value;
}
static HWND add_button(HWND parent, const char *label, int id) {
    HWND h=CreateWindowExA(0,"BUTTON",label,WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_PUSHBUTTON,0,0,10,10,parent,(HMENU)(INT_PTR)id,GetModuleHandleA(NULL),NULL);
    apply_font(h); return h;
}
static void show_profile(void) {
    pl_processor_snapshot p;
    if (pl_processor_scan(&p)!=0) { log_text("[CPU SCAN] Processor capability scan failed.\r\n"); return; }
    log_format("\r\n[PROCESSOR PROFILE] %s / %s\r\nVendor: %s | logical threads: %u | family/model: %u/%u\r\nPhysical memory: %llu MiB | available: %llu MiB\r\n",
         p.architecture,p.base.model,p.base.vendor,p.base.logical_cpus,p.base.family,p.base.model_id,
         (unsigned long long)p.physical_memory_mib,(unsigned long long)p.available_memory_mib);
    log_format("ISA: SSE2=%u SSE4.2=%u AVX-HW=%u OSXSAVE=%u AVX-OS=%u AVX-usable=%u AVX2-usable=%u AVX512F-usable=%u AES=%u FMA-usable=%u | virtualization=%u\r\n",
         p.sse2,p.sse42,p.avx_hw,p.osxsave,p.avx_os_state,p.avx,p.avx2,p.avx512f,p.aes,p.fma,p.virtualization);
    log_text("AVX-family usable flags include OS-managed XCR0 state validation. Capability reporting does not execute SIMD instructions or modify firmware/clock settings.\r\n");
}
static void run_suite(void) {
    pl_suite_result r;
    int rc=pl_processor_benchmark_suite(UINT64_C(12000000),8,4,&r);
    if(rc!=0) { log_format("[BENCHMARK] Suite failed (%d).\r\n",rc); return; }
    log_format("\r\n[PROCESSOR SUITE] integer %.2f ms | memory %.2f ms (%u MiB x %u passes) | matrix %.2f ms\r\nchecksum=%llu | integrity=%s\r\n",
         r.integer_ms,r.memory_ms,r.memory_mib,r.passes,r.matrix_ms,(unsigned long long)r.checksum,r.integrity_ok?"PASS":"CHECK");
    log_text("Scores are local comparative measurements, not processor certification. Close other high-load applications for more repeatable runs.\r\n");
}
static int choose_file(char *path,size_t cap,int save) {
    OPENFILENAMEA ofn; memset(&ofn,0,sizeof(ofn)); path[0]='\0';
    ofn.lStructSize=sizeof(ofn); ofn.hwndOwner=GetActiveWindow(); ofn.lpstrFile=path; ofn.nMaxFile=(DWORD)cap;
    ofn.lpstrFilter="DSP test vectors (*.wav)\0*.wav\0C/C++/Rust source (*.c;*.h;*.cpp;*.rs)\0*.c;*.h;*.cpp;*.rs\0All files (*.*)\0*.*\0";
    ofn.nFilterIndex=save?1:3; ofn.lpstrDefExt=save?"wav":NULL; ofn.Flags=OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR|(save?(OFN_OVERWRITEPROMPT|OFN_EXPLORER):(OFN_FILEMUSTEXIST|OFN_EXPLORER));
    return save?GetSaveFileNameA(&ofn):GetOpenFileNameA(&ofn);
}
static int choose_report(char *path,size_t cap) {
    OPENFILENAMEA ofn; memset(&ofn,0,sizeof(ofn)); path[0]='\0';
    ofn.lStructSize=sizeof(ofn); ofn.hwndOwner=g_main; ofn.lpstrFile=path; ofn.nMaxFile=(DWORD)cap;
    ofn.lpstrFilter="JSON diagnostic report (*.json)\0*.json\0All files (*.*)\0*.*\0";
    ofn.nFilterIndex=1; ofn.Flags=OFN_PATHMUSTEXIST|OFN_OVERWRITEPROMPT|OFN_EXPLORER;
    return GetSaveFileNameA(&ofn);
}
static void save_report(void) {
    char path[1024]; if(!choose_report(path,sizeof(path))) return;
    pl_cpu_info cpu; pl_benchmark bench={0}; pl_analysis analysis={0};
    if(pl_cpu_profile(&cpu)!=0 || pl_run_benchmark(UINT64_C(10000000),&bench)!=0 || pl_write_json(path,&cpu,&bench,&analysis)!=0) {
        log_format("[REPORT] Could not create report: %s\r\n",path); return;
    }
    log_format("[REPORT] Saved CPU snapshot and bounded benchmark JSON: %s\r\n",path);
}
static void review_source(void) {
    char path[1024]; if(!choose_file(path,sizeof(path),0)) return;
    pl_analysis a={0}; char details[8192]={0};
    if(pl_analyze_file(path,&a,details,sizeof(details))!=0) { log_format("[PROCESSOR CODE REVIEW] Could not read: %s\r\n",path); return; }
    log_format("\r\n[PROCESSOR CODE REVIEW] %s\r\nFiles: %u | review flags: %u | read errors: %u\r\n%s",
         path,a.files_scanned,a.findings,a.read_errors,details[0]?details:"No heuristic flags found.\r\n");
    log_text("Flags are review prompts, not vulnerability verdicts. Source files are never executed or modified.\r\n");
}
static void load_wav(void) {
    char path[1024]; if(!choose_file(path,sizeof(path),0)) return;
    int rc=pl_audio_load_wav(path,&g_audio);
    if(rc!=0) { log_format("[DSP VECTOR IMPORT] WAV load failed (%d). Expected PCM 16-bit mono/stereo WAV, 8–192 kHz, bounded file size.\r\n",rc); return; }
    log_format("\r\n[DSP TEST-VECTOR IMPORT] %s | %u Hz | %u channel(s) | %lu frames\r\n",path,g_audio.sample_rate,g_audio.channels,(unsigned long)g_audio.frames);
    pl_audio_stats s; if(pl_audio_measure(&g_audio,&s)==0) log_format("Peak %.4f | RMS %.4f | crest %.2f dB | clipped samples %lu\r\n",s.peak,s.rms,s.crest_db,(unsigned long)s.clipped_samples);
}
static void generate_tone(void) {
    int rc=pl_audio_generate_tone(&g_audio,48000,2,440.0,3.0);
    if(rc!=0) { log_format("[DSP VECTOR GENERATOR] Tone generation failed (%d).\r\n",rc); return; }
    log_text("\r\n[DSP VECTOR GENERATOR] Created 440 Hz stereo test tone, 48 kHz, 3 seconds, -3.1 dBFS peak.\r\n");
}
static void audio_effect(int id) {
    if(!g_audio.samples) { log_text("[DSP] Load a DSP test vector or generate a test vector first.\r\n"); return; }
    int rc=0; const char *name="";
    if(id==ID_LOWPASS) { double cutoff=read_parameter(ID_CUTOFF,5000.0); rc=pl_audio_apply_lowpass(&g_audio,cutoff); log_format("[DSP PROCESS] One-pole low-pass %.1f Hz: %s\r\n",cutoff,rc==0?"applied":"invalid parameter"); return; }
    else if(id==ID_COMPRESS) { double threshold=read_parameter(ID_THRESHOLD,-12.0), ratio=read_parameter(ID_RATIO,4.0); rc=pl_audio_apply_compressor(&g_audio,threshold,ratio); log_format("[DSP PROCESS] Compressor %.1f dB / %.2f:1: %s\r\n",threshold,ratio,rc==0?"applied":"invalid parameter"); return; }
    else if(id==ID_SATURATE) { double drive=read_parameter(ID_DRIVE,1.8); rc=pl_audio_apply_saturation(&g_audio,drive); log_format("[DSP PROCESS] Soft saturation %.2fx: %s\r\n",drive,rc==0?"applied":"invalid parameter"); return; }
    else if(id==ID_GAIN) { double gain=read_parameter(ID_GAIN_VALUE,-3.0); rc=pl_audio_apply_gain(&g_audio,gain); log_format("[DSP PROCESS] Gain %.1f dB: %s\r\n",gain,rc==0?"applied":"invalid parameter"); return; }
    if(rc==0) log_format("[DSP PROCESS] Applied %s.\r\n",name); else log_format("[DSP PROCESS] %s rejected the current buffer.\r\n",name);
}
static void measure_audio(void) {
    pl_audio_stats s; if(pl_audio_measure(&g_audio,&s)!=0) { log_text("[DSP METER] No valid audio buffer.\r\n"); return; }
    log_format("\r\n[DSP METER] Peak %.5f | RMS %.5f | DC %.6f | crest %.2f dB | clipped %lu\r\n",
         s.peak,s.rms,s.dc,s.crest_db,(unsigned long)s.clipped_samples);
}
static void export_wav(void) {
    if(!g_audio.samples) { log_text("[DSP VECTOR EXPORT] No audio buffer to export.\r\n"); return; }
    char path[1024]; if(!choose_file(path,sizeof(path),1)) return;
    if(pl_audio_write_wav(path,&g_audio)==0) log_format("[DSP VECTOR EXPORT] Wrote PCM16 WAV: %s\r\n",path);
    else log_format("[DSP VECTOR EXPORT] Write failed: %s\r\n",path);
}

static void show_embedded_profiles(void) {
    size_t i;
    log_text("\r\n[EMBEDDED C] Native MCU profile catalogue\r\n");
    for (i = 0u; i < pl_embedded_profile_count(); ++i) {
        const pl_embedded_profile *p = pl_embedded_profile_at(i);
        if (!p) continue;
        log_format("%s | %s | %s | %llu Hz | FLASH %llu B | SRAM %llu B | stack %llu B%s\r\n",
            p->id, p->architecture, p->compiler,
            (unsigned long long)p->clock_hz,
            (unsigned long long)p->flash.size_bytes,
            (unsigned long long)p->sram.size_bytes,
            (unsigned long long)p->stack_reserve_bytes,
            p->is_reference_profile ? " | reference" : "");
    }
    log_text("Profile catalogue is advisory. Verify exact MCU memory, startup and pin mapping before flashing.\r\n");
}
static void layout(HWND w) {
    RECT r; GetClientRect(w,&r);
    int width=r.right-r.left, height=r.bottom-r.top;
    int margin=width<900?16:22, gap=8, button_height=44, y=98;
    int top_ids[]={ID_PROFILE,ID_SUITE,ID_REVIEW,ID_METRIC_LAB,ID_EMBEDDED,ID_THEME,ID_MOTION};
    int top_columns=width>=1480?7:4;
    int top_rows=(7+top_columns-1)/top_columns;
    int top_width=(width-2*margin-(top_columns-1)*gap)/top_columns;
    for(int i=0;i<7;i++) {
        int row=i/top_columns, column=i%top_columns;
        MoveWindow(GetDlgItem(w,top_ids[i]),margin+column*(top_width+gap),y+row*(button_height+gap),top_width,button_height,TRUE);
    }
    y+=top_rows*(button_height+gap)+8;

    int audio_ids[]={ID_LOAD_WAV,ID_TONE,ID_LOWPASS,ID_COMPRESS,ID_SATURATE,ID_GAIN,ID_MEASURE,ID_EXPORT};
    for(int i=0;i<8;i++) { int row=i/4, c=i%4; MoveWindow(GetDlgItem(w,audio_ids[i]),margin+c*(audio_col+gap),y+row*(bh+gap),audio_col,bh,TRUE); }
    y+=2*(bh+gap)+5;
    int labels[]={1201,1202,1203,1204,1205}; int edits[]={ID_CUTOFF,ID_THRESHOLD,ID_RATIO,ID_DRIVE,ID_GAIN_VALUE};
    int group=(width-2*margin-260)/5;
    for(int i=0;i<5;i++) { int x=margin+i*group; MoveWindow(GetDlgItem(w,labels[i]),x,y,group-8,18,TRUE); MoveWindow(GetDlgItem(w,edits[i]),x,y+19,group-8,26,TRUE); }
    MoveWindow(GetDlgItem(w,ID_SAVE_REPORT),width-margin-250,y+8,118,30,TRUE);
    MoveWindow(GetDlgItem(w,ID_CLEAR),width-margin-122,y+8,100,30,TRUE);
    y+=54;
    MoveWindow(g_log,margin,y,width-2*margin,r.bottom-y-margin,TRUE);
}
static LRESULT CALLBACK wndproc(HWND w,UINT m,WPARAM p,LPARAM l) {
    switch(m) {
    case WM_CREATE: {
        g_main=w;
        g_font=CreateFontA(-16,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH|FF_DONTCARE,"Segoe UI");
        rebuild_brushes();
        add_button(w,"CPU CAPABILITY SCAN",ID_PROFILE); add_button(w,"RUN PROCESSOR SUITE",ID_SUITE); add_button(w,"REVIEW SOURCE FILE",ID_REVIEW); add_button(w,"METRIC LAB",ID_METRIC_LAB); add_button(w,"EMBEDDED C",ID_EMBEDDED); add_button(w,(char *)theme_button_label(),ID_THEME); add_button(w,"MOTION SETTINGS",ID_MOTION);
        add_button(w,"SAVE JSON REPORT",ID_SAVE_REPORT); add_button(w,"CLEAR LOG",ID_CLEAR);
        g_log=CreateWindowExA(WS_EX_CLIENTEDGE,"EDIT","Pytyliki desktop workstation initialized.\r\nDeveloper: Ivan-VHS\r\nCPU operations are read-only and bounded. DSP actions process a local in-memory audio buffer.\r\n",
            WS_CHILD|WS_VISIBLE|WS_VSCROLL|WS_HSCROLL|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY|ES_NOHIDESEL,0,0,10,10,w,NULL,GetModuleHandleA(NULL),NULL);
        g_log_font=CreateFontA(-14,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,FIXED_PITCH|FF_MODERN,"Consolas");
        if (g_log_font) SendMessageA(g_log,WM_SETFONT,(WPARAM)g_log_font,TRUE); else apply_font(g_log);
        return 0;
    }
    case WM_GETMINMAXINFO: {
        MINMAXINFO *limits=(MINMAXINFO *)l;
        limits->ptMinTrackSize.x=720; limits->ptMinTrackSize.y=560;
        return 0;
    }
    case WM_SIZE: layout(w); return 0;
    case WM_CTLCOLORSTATIC: {
        HDC dc=(HDC)p; SetBkMode(dc,TRANSPARENT); SetTextColor(dc,text_color());
        return (LRESULT)g_page_brush;
    }
    case WM_CTLCOLOREDIT: {
        HDC dc=(HDC)p; HWND control=(HWND)l;
        if (control==g_log) {
            SetTextColor(dc,active_palette()->secondary);
            SetBkColor(dc,log_color()); return (LRESULT)g_log_brush;
        }
        SetTextColor(dc,text_color()); SetBkColor(dc,input_color());
        return (LRESULT)g_input_brush;
    }
    case WM_DPICHANGED: {
        RECT *suggested=(RECT*)l;
        SetWindowPos(w,NULL,suggested->left,suggested->top,suggested->right-suggested->left,
            suggested->bottom-suggested->top,SWP_NOZORDER|SWP_NOACTIVATE);
        layout(w); InvalidateRect(w,NULL,TRUE); return 0;
    }
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *item=(DRAWITEMSTRUCT*)l;
        if(item && item->CtlType==ODT_BUTTON) {
            UINT id=(UINT)item->CtlID;
            int selected=(item->itemState & ODS_SELECTED)!=0;
            int hot=(item->itemState & ODS_HOTLIGHT)!=0;
            int danger=(id==ID_CLEAR), primary=primary_button(id);
            COLORREF fill=danger?((selected||hot)?red_hover_color():red_color()):
                primary?((selected||hot)?blue_hover_color():blue_color()):
                (selected||hot?active_palette()->selection:input_color());
            COLORREF ink=button_ink(primary,danger);
            HBRUSH brush=CreateSolidBrush(fill);
            HPEN pen=CreatePen(PS_SOLID,1,danger?red_color():primary?blue_color():border_color());
            HGDIOBJ old_brush=SelectObject(item->hDC,brush), old_pen=SelectObject(item->hDC,pen);
            RECT rc=item->rcItem;
            RoundRect(item->hDC,rc.left+1,rc.top+1,rc.right-1,rc.bottom-1,16,16);
            SetBkMode(item->hDC,TRANSPARENT); SetTextColor(item->hDC,ink);
            char label[256]={0}; GetWindowTextA(item->hwndItem,label,(int)sizeof(label));
            InflateRect(&rc,-7,-3);
            DrawTextA(item->hDC,label,-1,&rc,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
            if(item->itemState & ODS_FOCUS) { InflateRect(&rc,-3,-3); DrawFocusRect(item->hDC,&rc); }
            SelectObject(item->hDC,old_brush); SelectObject(item->hDC,old_pen);
            DeleteObject(brush); DeleteObject(pen); return TRUE;
        }
        break;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps; HDC dc=BeginPaint(w,&ps); RECT r; GetClientRect(w,&r);
        FillRect(dc,&r,g_page_brush);
        RECT header={0,0,r.right,82}; HBRUSH hb=CreateSolidBrush(header_color()); FillRect(dc,&header,hb); DeleteObject(hb);
        SetBkMode(dc,TRANSPARENT); SetTextColor(dc,MORA_IMPERIAL_TEXT);
        HFONT old=(HFONT)SelectObject(dc,g_font); RECT title={22,10,r.right-20,42}; DrawTextA(dc,"PYTYLIKI  /  PROCESSOR SYSTEMS WORKSTATION  /  IVAN-VHS",-1,&title,DT_LEFT|DT_VCENTER|DT_SINGLELINE);
        SetTextColor(dc,active_palette()->secondary); RECT sub={23,43,r.right-20,70}; DrawTextA(dc,"LOCAL-FIRST / READ-ONLY / EVIDENCE-LED    CPU diagnostics | metrics | source review",-1,&sub,DT_LEFT|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
        SelectObject(dc,old);
        {
            RECT accent_band = {0,82,r.right,86};
            HBRUSH accent_brush = CreateSolidBrush(blue_color());
            FillRect(dc,&accent_band,accent_brush);
            DeleteObject(accent_brush);
        }
        EndPaint(w,&ps); return 0;
    }
    case WM_COMMAND:
        switch(LOWORD(p)) {
            case ID_HOTKEY_SCAN: show_profile(); return 0;
            case ID_HOTKEY_SUITE: run_suite(); return 0;
            case ID_HOTKEY_SAVE: save_report(); return 0;
            case ID_HOTKEY_CLEAR: SetWindowTextA(g_log,"Session log cleared.\r\n"); return 0;
            case ID_HOTKEY_MOTION: show_motion_settings(); return 0;
            case ID_HOTKEY_ZOOM_IN: set_log_font_size(g_log_font_size+1); return 0;
            case ID_HOTKEY_ZOOM_OUT: set_log_font_size(g_log_font_size-1); return 0;
            case ID_HOTKEY_ZOOM_RESET: set_log_font_size(14); return 0;
            case ID_PROFILE: show_profile(); break;
            case ID_SUITE: run_suite(); break;
            case ID_REVIEW: review_source(); break;
            case ID_METRIC_LAB: show_metric_lab(); break;
            case ID_EMBEDDED: show_embedded_profiles(); break;
            case ID_MOTION: show_motion_settings(); break;
            case ID_LOAD_WAV: load_wav(); break;
            case ID_TONE: generate_tone(); break;
            case ID_LOWPASS: case ID_COMPRESS: case ID_SATURATE: case ID_GAIN: audio_effect(LOWORD(p)); break;
            case ID_MEASURE: measure_audio(); break;
            case ID_EXPORT: export_wav(); break;
            case ID_SAVE_REPORT: save_report(); break;
            case ID_CLEAR: SetWindowTextA(g_log,"Session log cleared.\r\n"); break;
            case ID_THEME:
                apply_theme_mode((g_theme_index + 1) % 9);
                save_theme_settings();
                rebuild_brushes();
                SetWindowTextA(GetDlgItem(w,ID_THEME),theme_button_label());
                InvalidateRect(w,NULL,TRUE);
                RedrawWindow(w,NULL,NULL,RDW_INVALIDATE|RDW_ALLCHILDREN);
                break;
        }
        return 0;
    case WM_DESTROY:
        pl_audio_free(&g_audio);
        if (g_font) DeleteObject(g_font);
        if (g_log_font) DeleteObject(g_log_font);
        if (g_page_brush) DeleteObject(g_page_brush);
        if (g_input_brush) DeleteObject(g_input_brush);
        if (g_log_brush) DeleteObject(g_log_brush);
        PostQuitMessage(0); return 0;
    }

    if (message == WM_ERASEBKGND) return 1;

    if (message == WM_PAINT) {
        PAINTSTRUCT paint;
        HDC dc = BeginPaint(window, &paint);
        RECT client;
        RECT header;
        RECT accent;
        RECT card;
        HBRUSH background = CreateSolidBrush(RGB(248, 250, 253));
        HBRUSH navy = CreateSolidBrush(RGB(20, 55, 105));
        HBRUSH blue = CreateSolidBrush(RGB(36, 105, 190));
        HBRUSH red = CreateSolidBrush(RGB(210, 40, 55));
        HBRUSH white = CreateSolidBrush(RGB(255, 255, 255));
        HBRUSH border = CreateSolidBrush(RGB(215, 225, 238));
        char *details = (char *)GetWindowLongPtrA(window, GWLP_USERDATA);

        GetClientRect(window, &client);
        FillRect(dc, &client, background);
        header.left = 0; header.top = 0; header.right = client.right; header.bottom = 92;
        FillRect(dc, &header, navy);
        accent.left = 0; accent.top = 92; accent.right = client.right; accent.bottom = 98;
        FillRect(dc, &accent, red);

        draw_text(dc, "PYTYLIKI", 28, 19, 320, 38, -31, FW_BOLD, RGB(255, 255, 255));
        draw_text(dc, "CPU LAB  |  NATIVE C11", 30, 58, 360, 24, -15, FW_NORMAL, RGB(220, 235, 255));

        card.left = 24; card.top = 120; card.right = client.right - 24; card.bottom = client.bottom - 24;
        FillRect(dc, &card, white);
        FrameRect(dc, &card, border);
        draw_text(dc, "SYSTEM PROFILE", 44, 138, 280, 26, -18, FW_BOLD, RGB(36, 105, 190));
        draw_text(dc, details != NULL ? details : "CPU profile unavailable.",
                  44, 174, client.right - 88, client.bottom - 205,
                  -16, FW_NORMAL, RGB(38, 48, 62));

        {
            RECT footer;
            footer.left = 24; footer.right = client.right - 24;
            footer.top = client.bottom - 18; footer.bottom = client.bottom - 12;
            FillRect(dc, &footer, blue);
        }
        if (background) DeleteObject(background);
        if (navy) DeleteObject(navy);
        if (blue) DeleteObject(blue);
        if (red) DeleteObject(red);
        if (white) DeleteObject(white);
        if (border) DeleteObject(border);
        EndPaint(window, &paint);
        return 0;
    }

    if (message == WM_DESTROY) {
        char *stored = (char *)GetWindowLongPtrA(window, GWLP_USERDATA);
        if (stored != NULL) GlobalFree(stored);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(window, message, wparam, lparam);
}
int WINAPI WinMain(HINSTANCE h,HINSTANCE prev,LPSTR cmd,int show) {
    (void)prev; (void)cmd;
    SetProcessDPIAware();
    WNDCLASSA wc; memset(&wc,0,sizeof(wc)); wc.lpfnWndProc=wndproc; wc.hInstance=h;
    wc.lpszClassName="PytylikiProcessorWorkstation"; wc.hCursor=LoadCursor(NULL,IDC_ARROW); wc.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);
    if(!RegisterClassA(&wc)) return 1;
    WNDCLASSA motion_wc; memset(&motion_wc,0,sizeof(motion_wc));
    motion_wc.lpfnWndProc=motion_dialog_proc; motion_wc.hInstance=h;
    motion_wc.lpszClassName="PytylikiMotionSettings"; motion_wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    motion_wc.hbrBackground=(HBRUSH)(COLOR_BTNFACE+1);
    if(!RegisterClassA(&motion_wc)) return 1;
    HWND w=CreateWindowA(wc.lpszClassName,"Pytyliki - Processor Systems Workstation",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
        CW_USEDEFAULT,CW_USEDEFAULT,1180,840,NULL,NULL,h,NULL); if(!w)return 1;
    (void)apply_native_backdrop(w);
    load_motion_settings();
    BOOL animations_enabled=(g_motion_mode == 2 || g_eco_visuals) ? FALSE : TRUE;
    char reduced_motion[8]={0};
    if(GetEnvironmentVariableA("UI_REDUCED_MOTION",reduced_motion,(DWORD)sizeof(reduced_motion))>0 &&
       (reduced_motion[0]=='1' || reduced_motion[0]=='t' || reduced_motion[0]=='T' ||
        reduced_motion[0]=='y' || reduced_motion[0]=='Y')) animations_enabled=FALSE;
#ifndef SPI_GETCLIENTAREAANIMATION
#define SPI_GETCLIENTAREAANIMATION 0x1042
#endif
    if(animations_enabled &&
       SystemParametersInfoA(SPI_GETCLIENTAREAANIMATION,0,&animations_enabled,0) &&
       animations_enabled) {
        const UINT intro_ms = g_motion_mode == 1 ? 240u : 140u;
        /* Expressive maps the paddle response to one native glide; no ambient loop. */
        const DWORD intro_flags = g_motion_mode == 1
            ? (AW_SLIDE | AW_VER_NEGATIVE | AW_ACTIVATE)
            : (AW_BLEND | AW_ACTIVATE);
        if(!AnimateWindow(w,intro_ms,intro_flags)) ShowWindow(w,show);
    } else {
        ShowWindow(w,show);
    }
    ACCEL shortcuts[] = {
        { FVIRTKEY, VK_F5, ID_HOTKEY_SCAN },
        { FVIRTKEY, VK_F6, ID_HOTKEY_SUITE },
        { FVIRTKEY|FCONTROL, 'S', ID_HOTKEY_SAVE },
        { FVIRTKEY|FCONTROL, 'L', ID_HOTKEY_CLEAR },
        { FVIRTKEY|FCONTROL, 'M', ID_HOTKEY_MOTION },
        { FVIRTKEY|FCONTROL, VK_OEM_PLUS, ID_HOTKEY_ZOOM_IN },
        { FVIRTKEY|FCONTROL, VK_OEM_MINUS, ID_HOTKEY_ZOOM_OUT },
        { FVIRTKEY|FCONTROL, '0', ID_HOTKEY_ZOOM_RESET }
    };
    HACCEL accelerator = CreateAcceleratorTableA(shortcuts, (int)(sizeof(shortcuts)/sizeof(shortcuts[0])));
    UpdateWindow(w);
    MSG msg;
    while(GetMessageA(&msg,NULL,0,0)>0) {
        if (!accelerator || !TranslateAcceleratorA(w,accelerator,&msg)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
    if (accelerator) DestroyAcceleratorTable(accelerator);
    return (int)msg.wParam;
}
