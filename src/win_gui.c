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
#define ID_CUTOFF 1101
#define ID_THRESHOLD 1102
#define ID_RATIO 1103
#define ID_DRIVE 1104
#define ID_GAIN_VALUE 1105

static HWND g_log;
static HWND g_main;
static HFONT g_font;
static pl_audio_buffer g_audio = {0};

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

static LRESULT CALLBACK wndproc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    (void)wparam;
    (void)lparam;

    if (message == WM_CREATE) {
        pl_cpu_info cpu;
        pl_benchmark benchmark = {0};
        char text[768];
        char *stored;
        (void)pl_cpu_profile(&cpu);
        (void)pl_run_benchmark(UINT64_C(1000000), &benchmark);
        (void)snprintf(text, sizeof(text),
                       "CPU vendor: %s\nCPU model: %s\nLogical processors: %u\n"
                       "Family / model: %u / %u\n\n"
                       "Bounded local benchmark: %.2f ms (1,000,000 iterations)\n\n"
                       "Static review is read-only. No firmware, BIOS, voltage, clock, "
                       "or CPU-control changes are performed.",
                       cpu.vendor, cpu.model, cpu.logical_cpus, cpu.family,
                       cpu.model_id, benchmark.elapsed_ms);
        stored = (char *)GlobalAlloc(GPTR, strlen(text) + 1u);
        if (stored != NULL) {
            (void)lstrcpyA(stored, text);
            SetWindowLongPtrA(window, GWLP_USERDATA, (LONG_PTR)stored);
        }
        return 0;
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

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command, int show) {
    WNDCLASSA wc;
    HWND window;
    MSG message;
    (void)previous;
    (void)command;

    memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = wndproc;
    wc.hInstance = instance;
    wc.lpszClassName = "PytylikiCpuLab";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    if (!RegisterClassA(&wc)) return 1;

    window = CreateWindowA(wc.lpszClassName, "Pytyliki CPU Lab 0.5.0",
                           WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           760, 520, NULL, NULL, instance, NULL);
    if (window == NULL) return 1;
    ShowWindow(window, show);
    while (GetMessageA(&message, NULL, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
    return (int)message.wParam;
}
