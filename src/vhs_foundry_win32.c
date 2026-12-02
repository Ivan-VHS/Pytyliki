#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "vhs_language_host.h"

#define ID_LANGUAGE_LIST 1001
#define ID_DETAILS 1002
#define ID_DISCOVER 1003
#define ID_TOOLCHAIN_REPORT 1004
#define ID_STATUS 1005

typedef struct {
    const char *id;
    const char *name;
    const char *extensions;
} foundry_language_row;

static const foundry_language_row LANGUAGES[] = {
    {"reaper", "Reaper", ".rpr"},
    {"pytyliki", "Pytyliki", ".ptl"},
    {"c", "C", ".c .h"},
    {"cpp20", "C++20", ".cpp .cc .cxx .hpp"},
    {"rust", "Rust", ".rs"},
    {"python", "Python", ".py"},
    {"javascript", "JavaScript", ".js .mjs .cjs"},
    {"typescript", "TypeScript", ".ts .tsx"},
    {"go", "Go", ".go"},
    {"java", "Java", ".java"},
    {"csharp", "C#", ".cs"},
    {"swift", "Swift", ".swift"},
    {"kotlin", "Kotlin", ".kt .kts"},
    {"zig", "Zig", ".zig"},
    {"lua", "Lua", ".lua"},
    {"ruby", "Ruby", ".rb"},
    {"php", "PHP", ".php"},
    {"fortran", "Fortran", ".f .f90 .f95"},
    {"julia", "Julia", ".jl"},
    {"haskell", "Haskell", ".hs"},
    {"ocaml", "OCaml", ".ml .mli"},
    {"erlang", "Erlang", ".erl .hrl"},
    {"elixir", "Elixir", ".ex .exs"},
    {"dart", "Dart", ".dart"},
    {"scala", "Scala", ".scala .sc"},
    {"bash", "Bash", ".sh .bash"},
    {"powershell", "PowerShell", ".ps1 .psm1"},
    {"sql", "SQL", ".sql"},
    {"wasm", "WebAssembly", ".wasm"}
};

static const char *TOOLCHAINS[] = {
    "clang.exe", "clang++.exe", "gcc.exe", "g++.exe", "cl.exe",
    "rustc.exe", "python.exe", "node.exe", "go.exe", "javac.exe",
    "java.exe", "dotnet.exe", "swiftc.exe", "lua.exe", "ruby.exe",
    "php.exe", "gfortran.exe", "julia.exe", "ghc.exe", "ocamlc.exe",
    "erlc.exe", "elixir.exe", "dart.exe", "scala.exe", "scalac.exe",
    "bash.exe", "pwsh.exe", "sqlite3.exe", "wasmtime.exe", "wasmer.exe",
    "zig.exe"
};

static HINSTANCE g_instance;
static HWND g_language_list;
static HWND g_details;
static HWND g_toolchain_report;
static HWND g_status;

static void set_status(const wchar_t *message) {
    if (g_status != NULL) SetWindowTextW(g_status, message);
}

static void show_language(size_t index) {
    wchar_t text[2048];
    const foundry_language_row *language;
    if (index >= sizeof(LANGUAGES) / sizeof(LANGUAGES[0])) return;
    language = &LANGUAGES[index];
    (void)swprintf(text, sizeof(text) / sizeof(text[0]),
        L"LANGUAGE ID: %S\r\n"
        L"NAME: %S\r\n"
        L"EXTENSIONS: %S\r\n\r\n"
        L"REGISTRY STATE: CATALOGUED\r\n"
        L"ADAPTER STATE: NOT VERIFIED\r\n"
        L"EXECUTION: DISABLED\r\n\r\n"
        L"To enable execution, install a signed adapter, pass positive, negative "
        L"and boundary conformance cases, resolve a compatible toolchain, and "
        L"obtain an isolated host execution plan.",
        language->id, language->name, language->extensions);
    SetWindowTextW(g_details, text);
}

static void discover_toolchains(void) {
    wchar_t report[4096];
    size_t used = 0u;
    size_t i;
    report[0] = L'\0';
    for (i = 0u; i < sizeof(TOOLCHAINS) / sizeof(TOOLCHAINS[0]); ++i) {
        const char *candidate[1] = { TOOLCHAINS[i] };
        char path[PL_VLF_PATH_CAP];
        pl_vlf_status status = pl_vlf_toolchain_discover(candidate, 1u, path, sizeof(path));
        wchar_t line[1024];
        if (status == PL_VLF_OK) {
            char digest[PL_VLF_DIGEST_CAP];
            pl_vlf_status digest_status = pl_vlf_toolchain_digest(path, digest);
            if (digest_status == PL_VLF_OK) {
                (void)swprintf(line, sizeof(line) / sizeof(line[0]),
                               L"[FOUND / HASHED] %S\r\n       %S\r\n       SHA-256: %S\r\n",
                               TOOLCHAINS[i], path, digest);
            } else {
                (void)swprintf(line, sizeof(line) / sizeof(line[0]),
                               L"[FOUND / UNVERIFIED] %S\r\n       %S\r\n",
                               TOOLCHAINS[i], path);
            }
        } else {
            (void)swprintf(line, sizeof(line) / sizeof(line[0]),
                           L"[NOT FOUND] %S\r\n", TOOLCHAINS[i]);
        }
        if (used + wcslen(line) + 1u >= sizeof(report) / sizeof(report[0])) break;
        (void)wcscat(report, line);
        used = wcslen(report);
    }
    SetWindowTextW(g_toolchain_report, report);
    set_status(L"Read-only discovery and SHA-256 only. No version probe, install or execution occurs.");
}

static LRESULT CALLBACK foundry_window_proc(HWND window, UINT message,
                                             WPARAM wparam, LPARAM lparam) {
    switch (message) {
        case WM_CREATE: {
            size_t i;
            CreateWindowW(L"STATIC", L"VHS FOUNDRY  /  LANGUAGE WORKSPACE",
                WS_CHILD | WS_VISIBLE, 24, 18, 700, 34, window, NULL, g_instance, NULL);
            CreateWindowW(L"STATIC", L"LANGUAGE REGISTRY",
                WS_CHILD | WS_VISIBLE, 24, 68, 260, 22, window, NULL, g_instance, NULL);
            g_language_list = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", NULL,
                WS_CHILD | WS_VISIBLE | LBS_NOTIFY | WS_VSCROLL | LBS_NOINTEGRALHEIGHT,
                24, 94, 290, 470, window, (HMENU)(INT_PTR)ID_LANGUAGE_LIST, g_instance, NULL);
            g_details = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", NULL,
                WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL |
                WS_VSCROLL,
                334, 94, 650, 260, window, (HMENU)(INT_PTR)ID_DETAILS, g_instance, NULL);
            CreateWindowW(L"STATIC", L"TOOLCHAIN DISCOVERY",
                WS_CHILD | WS_VISIBLE, 334, 370, 300, 22, window, NULL, g_instance, NULL);
            g_toolchain_report = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", NULL,
                WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL |
                WS_VSCROLL,
                334, 396, 650, 168, window, (HMENU)(INT_PTR)ID_TOOLCHAIN_REPORT,
                g_instance, NULL);
            CreateWindowW(L"BUTTON", L"Discover toolchains",
                WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                24, 580, 190, 34, window, (HMENU)(INT_PTR)ID_DISCOVER, g_instance, NULL);
            g_status = CreateWindowW(L"STATIC",
                L"Inspect mode. Imported code is never executed during intake.",
                WS_CHILD | WS_VISIBLE,
                24, 632, 960, 24, window, (HMENU)(INT_PTR)ID_STATUS, g_instance, NULL);

            for (i = 0u; i < sizeof(LANGUAGES) / sizeof(LANGUAGES[0]); ++i) {
                wchar_t label[160];
                (void)swprintf(label, sizeof(label) / sizeof(label[0]),
                               L"%S  —  %S", LANGUAGES[i].id, LANGUAGES[i].name);
                (void)SendMessageW(g_language_list, LB_ADDSTRING, 0, (LPARAM)label);
            }
            (void)SendMessageW(g_language_list, LB_SETCURSEL, 0, 0);
            show_language(0u);
            discover_toolchains();
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wparam) == ID_DISCOVER) {
                discover_toolchains();
                return 0;
            }
            if (LOWORD(wparam) == ID_LANGUAGE_LIST && HIWORD(wparam) == LBN_SELCHANGE) {
                LRESULT selected = SendMessageW(g_language_list, LB_GETCURSEL, 0, 0);
                if (selected != LB_ERR) show_language((size_t)selected);
                return 0;
            }
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(window, message, wparam, lparam);
    }
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR command_line, int show) {
    WNDCLASSW window_class;
    HWND window;
    MSG message;
    INITCOMMONCONTROLSEX controls;
    (void)previous;
    (void)command_line;
    g_instance = instance;

    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_STANDARD_CLASSES;
    (void)InitCommonControlsEx(&controls);

    memset(&window_class, 0, sizeof(window_class));
    window_class.lpfnWndProc = foundry_window_proc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursorW(NULL, IDC_ARROW);
    window_class.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    window_class.lpszClassName = L"VhsFoundryWindow";
    if (!RegisterClassW(&window_class)) return 1;

    window = CreateWindowExW(0, window_class.lpszClassName, L"VHS Foundry",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 1030, 720,
        NULL, NULL, instance, NULL);
    if (window == NULL) return 1;
    ShowWindow(window, show);
    UpdateWindow(window);

    while (GetMessageW(&message, NULL, 0u, 0u) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return (int)message.wParam;
}
