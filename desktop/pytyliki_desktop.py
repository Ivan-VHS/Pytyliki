"""Pytyliki Workbench — native CLI-backed desktop interface.

The desktop shell exposes only capabilities implemented by the verified
workbench CLI: read-only processor inspection and bounded measurement runs.
All presentation remains separate from the native measurement path.
"""
from __future__ import annotations

import ctypes
import json
import os
from pathlib import Path
import queue
import shutil
import subprocess
import sys
import tempfile
import threading


def _enable_windows_per_monitor_v2() -> None:
    """Set PMv2 before Tk creates an HWND; reject silent system-DPI fallback."""
    if os.name != "nt":
        return
    try:
        user32 = ctypes.WinDLL("user32", use_last_error=True)
        setter = user32.SetProcessDpiAwarenessContext
        setter.argtypes = [ctypes.c_void_p]
        setter.restype = ctypes.c_bool
        if not setter(ctypes.c_void_p(-4)):  # DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2
            error = ctypes.get_last_error()
            if error != 5:  # ERROR_ACCESS_DENIED: a manifest or earlier bootstrap set it.
                raise OSError(error, "SetProcessDpiAwarenessContext failed")
    except AttributeError as exc:
        raise RuntimeError("This Windows build requires the Per-Monitor-V2 DPI API.") from exc


_enable_windows_per_monitor_v2()

import tkinter as tk
from tkinter import filedialog, messagebox, simpledialog, ttk
from tkinter.scrolledtext import ScrolledText

from control_center import ControlCenterWindow
from native_theme import palette_for
from sovereign_tk import apply_sovereign_ttk


DEFAULT_REPEAT = 3
MIN_REPEAT = 1
MAX_REPEAT = 10  # Must match src/workbench_cli.c.

PALETTE = {
    "page": "#050505",
    "sidebar": "#090909",
    "surface": "#141414",
    "raised": "#1F1F1F",
    "raised_hover": "#292929",
    "text": "#FFFFFF",
    "secondary": "#F5EED6",
    "muted": "#929292",
    "border": "#3B3B3A",
    "accent": "#FFE600",
    "accent_hover": "#E09F00",
    "selection": "#343018",
    "ink": "#050505",
}

PAGE_META = {
    "overview": ("Обзор", "СОСТОЯНИЕ РАБОЧЕЙ СЕССИИ", "Монолитная панель диагностики процессора"),
    "processor": ("Процессор", "HOST PROFILE / READ-ONLY", "Идентичность, топология памяти и наборы инструкций"),
    "measurements": ("Измерения", "BOUNDED MEASUREMENT SUITE", "Повторяемые локальные тесты CPU, памяти и матриц"),
    "reports": ("Отчёты", "REPORT INSPECTOR", "Просмотр и сохранение машинных отчётов"),
    "console": ("Журнал", "SESSION CONSOLE", "Вывод нативного CLI и диагностические сообщения"),
    "capabilities": ("Возможности", "IMPLEMENTATION BOUNDARY", "Реальные функции Workbench и границы доступа"),
    "settings": ("Параметры", "WORKBENCH CONFIGURATION", "Параметры текущей сессии и подключения CLI"),
}


def _candidate_cli_paths() -> list[Path]:
    candidates: list[Path] = []
    executable_names = ("pytyliki-workbench-cli.exe", "pytyliki-workbench-cli")
    bundle_root = getattr(sys, "_MEIPASS", None)
    if bundle_root:
        candidates.extend(Path(bundle_root) / "bin" / name for name in executable_names)
    executable_dir = Path(sys.executable if getattr(sys, "frozen", False) else __file__).resolve().parent
    candidates.extend(executable_dir / "bin" / name for name in executable_names)
    source_root = Path(__file__).resolve().parents[1]
    candidates.extend(source_root / "build" / "Release" / name for name in executable_names)
    candidates.extend(source_root / "build" / name for name in executable_names)
    return candidates


def find_cli() -> str | None:
    configured = os.environ.get("PYTYLIKI_CLI", "").strip()
    if configured and Path(configured).is_file():
        return configured
    for candidate in _candidate_cli_paths():
        if candidate.is_file():
            return str(candidate)
    return shutil.which("pytyliki-workbench-cli")


def _capability_catalog_path() -> Path | None:
    candidates: list[Path] = []
    bundle_root = getattr(sys, "_MEIPASS", None)
    if bundle_root:
        candidates.append(Path(bundle_root) / "catalogs" / "workbench-capabilities.v1.json")
    source_root = Path(__file__).resolve().parents[1]
    candidates.append(source_root / "catalogs" / "workbench-capabilities.v1.json")
    return next((path for path in candidates if path.is_file()), None)


def format_report_summary(payload: object | None) -> str:
    """Render a compact, evidence-conscious summary from a report envelope."""
    if not isinstance(payload, dict):
        return (
            "This file is not a structured pytyliki.report.v1 JSON record.\n"
            "The original content remains available in the Raw report tab."
        )

    def value_text(value: object) -> str:
        if isinstance(value, bool):
            return "yes" if value else "no"
        if value is None:
            return "not reported"
        if isinstance(value, dict):
            return f"{len(value)} fields"
        if isinstance(value, list):
            return f"{len(value)} items"
        return str(value)

    lines = [
        "PYTYLIKI  /  EVIDENCE SUMMARY",
        "",
        f"Schema: {value_text(payload.get('schema'))}",
        f"Report status: {value_text(payload.get('ok', 'not supplied'))}",
    ]
    for section_name, title in (("profile", "HOST PROFILE"), ("suite", "MEASUREMENT SUITE")):
        section = payload.get(section_name)
        if not isinstance(section, dict):
            continue
        lines.extend(("", title))
        preferred = (
            ("architecture", "Architecture"),
            ("measured_runs", "Measured runs"),
            ("integrity_ok", "Integrity checks"),
        )
        used: set[str] = set()
        for key, label in preferred:
            if key in section:
                lines.append(f"{label}: {value_text(section[key])}")
                used.add(key)
        for key in sorted(section):
            if key in used:
                continue
            item = section[key]
            if isinstance(item, (str, int, float, bool)) or item is None:
                lines.append(f"{key.replace('_', ' ').title()}: {value_text(item)}")
            elif isinstance(item, (dict, list)):
                lines.append(f"{key.replace('_', ' ').title()}: {value_text(item)}")
    if len(lines) == 4:
        lines.extend(("", "No profile or suite section was present in this JSON record."))
    lines.extend(
        (
            "",
            "INTERPRETATION",
            "Facts and measurements belong to this host, build and run.",
            "Compare only compatible workloads and preserve the original receipt.",
            "The report is diagnostic evidence, not a universal hardware ranking.",
        )
    )
    return "\n".join(lines)


_UI_PREFERENCES_VERSION = 1


def _ui_preferences_path() -> Path:
    if os.name == "nt":
        root = Path(os.environ.get("APPDATA", Path.home() / "AppData" / "Roaming"))
    else:
        root = Path(os.environ.get("XDG_CONFIG_HOME", Path.home() / ".config"))
    return root / "Ivan-VHS" / "Pytyliki" / "ui-preferences.json"


def _load_ui_preferences() -> dict[str, object]:
    defaults: dict[str, object] = {"version": _UI_PREFERENCES_VERSION, "theme": "dark", "font_size": 10, "repeat_count": 3}
    try:
        data = json.loads(_ui_preferences_path().read_text(encoding="utf-8"))
        if not isinstance(data, dict) or data.get("version") != _UI_PREFERENCES_VERSION:
            return defaults
        theme = data.get("theme")
        font_size = data.get("font_size")
        repeat_count = data.get("repeat_count")
        if theme in {"dark", "paper"}:
            defaults["theme"] = theme
        if isinstance(font_size, int) and not isinstance(font_size, bool) and 9 <= font_size <= 16:
            defaults["font_size"] = font_size
        if isinstance(repeat_count, int) and not isinstance(repeat_count, bool) and 1 <= repeat_count <= 20:
            defaults["repeat_count"] = repeat_count
    except (OSError, json.JSONDecodeError, TypeError, ValueError):
        pass
    return defaults


def _save_ui_preferences(preferences: dict[str, object]) -> bool:
    path = _ui_preferences_path()
    temporary: Path | None = None
    try:
        path.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(
            mode="w", encoding="utf-8", prefix=".pytyliki-ui-", suffix=".tmp",
            dir=path.parent, delete=False,
        ) as stream:
            temporary = Path(stream.name)
            json.dump(preferences, stream, ensure_ascii=False, indent=2, sort_keys=True)
            stream.write("\n")
            stream.flush()
            os.fsync(stream.fileno())
        os.replace(temporary, path)
        temporary = None
        return True
    except OSError:
        return False
    finally:
        if temporary is not None:
            try:
                temporary.unlink(missing_ok=True)
            except OSError:
                pass


class PytylikiWorkbench(tk.Tk):
    """Single-window workbench with seven in-window work areas."""

    def __init__(self) -> None:
        _set_windows_dpi_awareness()
        super().__init__()
        self.title("Pytyliki Workbench")
        self.geometry("1120x760")
        self.minsize(820, 560)
        self._ui_preferences = _load_ui_preferences()
        self._theme_mode = str(self._ui_preferences["theme"])
        self._font_size = int(self._ui_preferences["font_size"])
        self._apply_ivhs_theme()
        self._cli = find_cli()
        self._shell_layout = load_workspace_layout(self._cli, 1280)
        self._last_operation = "No measurements yet"
        self._last_report = "No report loaded"
        self._results: queue.Queue[tuple[str, int, str, str]] = queue.Queue()
        self._embedded_results: queue.Queue[tuple[str, object]] = queue.Queue()
        self._busy = False
        self._build_busy = False
        self._build_cancel: threading.Event | None = None
        self._last_json: object | None = None
        self.repeat_count = int(self._ui_preferences["repeat_count"])
        self._build_ui()
        self._build_menu()
        self.bind_all("<Control-k>", self._command_palette_shortcut, add="+")
        self.after(100, self._poll_results)

        if not self._cli:
            self._append(
                "Native Workbench CLI not found.\n"
                "Build pytyliki-workbench-cli or place it in a bin folder beside the app.\n"
                "You can also set PYTYLIKI_CLI to an explicit executable path.\n"
            )
            self.status.set("CLI НЕ НАЙДЕН · просмотр доступен, запуск отключён")

    def _apply_ivhs_theme(self) -> None:
        """Apply the 2027 instrument-workbench treatment without recolouring measurements."""
        palette = {
            "page": "#090909",
            "surface": "#141414",
            "raised": "#202020",
            "inset": "#0D0E0F",
            "active": "#2E2E2E",
            "ink": "#0A0A0A",
            "text": "#FFFFFF",
            "secondary": "#F5EED6",
            "muted": "#B8B8B8",
            "border": "#4A4A4A",
            "accent": "#FFE600",
            "accent_hover": "#E09F00",
            "selection": "#292500",
            "disabled": "#737373",
        }
        self._ui_palette = palette
        self.configure(background=palette["page"])
        self.option_add("*Font", ("Segoe UI", self._font_size))
        style = ttk.Style(self)
        try:
            if "clam" in style.theme_names():
                style.theme_use("clam")
        except tk.TclError:
            pass

        style.configure(".", background=palette["page"], foreground=palette["text"], font=("Segoe UI", 10))
        style.configure("TFrame", background=palette["page"])
        style.configure("Panel.TFrame", background=palette["surface"], borderwidth=1, relief="solid")
        style.configure("Inset.TFrame", background=palette["inset"], borderwidth=1, relief="sunken")
        style.configure("TLabel", background=palette["page"], foreground=palette["text"])
        style.configure("Title.TLabel", background=palette["page"], foreground=palette["text"], font=("Segoe UI Semibold", 23))
        style.configure("Eyebrow.TLabel", background=palette["page"], foreground=palette["accent"], font=("Cascadia Mono", 9, "bold"))
        style.configure("Muted.TLabel", background=palette["page"], foreground=palette["muted"], font=("Segoe UI", 9))
        style.configure("PanelTitle.TLabel", background=palette["surface"], foreground=palette["secondary"], font=("Segoe UI Semibold", 10))
        style.configure("Status.TLabel", background=palette["raised"], foreground=palette["secondary"], font=("Cascadia Mono", 9), padding=(10, 7))
        style.configure(
            "TButton",
            background=palette["raised"],
            foreground=palette["text"],
            bordercolor=palette["border"],
            lightcolor="#555555",
            darkcolor="#080808",
            borderwidth=1,
            relief="raised",
            focusthickness=2,
            focuscolor=palette["accent"],
            padding=(12, 9),
            font=("Segoe UI Semibold", 9),
        )
        style.map(
            "TButton",
            background=[("disabled", palette["surface"]), ("pressed", palette["active"]), ("active", palette["active"])],
            foreground=[("disabled", palette["disabled"]), ("active", palette["accent"])],
            bordercolor=[("focus", palette["accent"]), ("active", palette["accent"])],
        )
        style.configure(
            "Accent.TButton",
            background=palette["accent"],
            foreground=palette["ink"],
            bordercolor=palette["accent"],
            lightcolor="#FFF7A3",
            darkcolor="#9B8100",
            relief="raised",
            padding=(13, 10),
            font=("Segoe UI Semibold", 9),
        )
        style.map(
            "Accent.TButton",
            background=[("pressed", palette["accent_hover"]), ("active", "#FFF27A"), ("disabled", palette["active"])],
            foreground=[("disabled", palette["disabled"]), ("!disabled", palette["ink"])],
        )
        style.configure(
            "TEntry",
            fieldbackground=palette["inset"],
            foreground=palette["text"],
            insertcolor=palette["accent"],
            bordercolor=palette["border"],
            padding=7,
        )
        style.configure(
            "TCombobox",
            fieldbackground=palette["inset"],
            background=palette["raised"],
            foreground=palette["text"],
            arrowcolor=palette["accent"],
            bordercolor=palette["border"],
            padding=6,
        )
        style.map("TCombobox", fieldbackground=[("readonly", palette["inset"])], foreground=[("readonly", palette["text"])])
        style.configure(
            "Treeview",
            background=palette["surface"],
            fieldbackground=palette["surface"],
            foreground=palette["text"],
            bordercolor=palette["border"],
            rowheight=30,
        )
        style.configure("Treeview.Heading", background=palette["raised"], foreground=palette["secondary"], relief="flat", padding=(8, 7))
        style.map("Treeview", background=[("selected", palette["selection"])], foreground=[("selected", palette["accent"])])
        style.configure("TNotebook", background=palette["page"], bordercolor=palette["border"])
        style.configure("TNotebook.Tab", background=palette["raised"], foreground=palette["secondary"], padding=(13, 8))
        style.map("TNotebook.Tab", background=[("selected", palette["active"])], foreground=[("selected", palette["accent"])])
        # Premium instrument-panel details: calm hierarchy, tactile inputs and
        # consistent states without changing the read-only/domain workflows.
        style.configure("Panel.TFrame", background=palette["surface"], borderwidth=1, relief="solid")
        style.configure("Card.TFrame", background=palette["raised"], borderwidth=1, relief="raised")
        style.configure("Title.TLabel", background=palette["surface"], foreground=palette["text"], font=("Segoe UI Semibold", 20))
        style.configure("Section.TLabel", background=palette["surface"], foreground=palette["text"], font=("Segoe UI Semibold", 11), padding=(2, 5))
        style.configure("Muted.TLabel", background=palette["surface"], foreground=palette["muted"], font=("Segoe UI", 9))
        style.configure("Status.TLabel", background=palette["raised"], foreground=palette["secondary"], font=("Cascadia Mono", 9), padding=(8, 5))
        style.configure("TCombobox", fieldbackground=palette["raised"], background=palette["raised"], foreground=palette["text"], arrowcolor=palette["accent"], bordercolor=palette["border"], padding=(10, 7), relief="sunken")
        style.map("TCombobox", fieldbackground=[("readonly", palette["raised"]), ("disabled", palette["active"])], foreground=[("readonly", palette["text"]), ("disabled", palette["muted"])], bordercolor=[("focus", palette["accent"])])
        style.configure("TSpinbox", fieldbackground=palette["raised"], background=palette["raised"], foreground=palette["text"], arrowcolor=palette["accent"], bordercolor=palette["border"], padding=(9, 6), relief="sunken")
        style.map("TSpinbox", fieldbackground=[("focus", palette["raised"]), ("disabled", palette["active"])], foreground=[("disabled", palette["muted"])], bordercolor=[("focus", palette["accent"])])
        for control in ("TCheckbutton", "TRadiobutton"):
            style.configure(control, background=palette["surface"], foreground=palette["text"], padding=(5, 5), focuscolor=palette["accent"], font=("Segoe UI", 9))
            style.map(control, background=[("active", palette["active"]), ("!active", palette["surface"])], foreground=[("disabled", palette["muted"]), ("active", palette["text"])])
        style.configure("TScale", background=palette["surface"], troughcolor=palette["active"], sliderlength=20, bordercolor=palette["border"])
        style.configure("Horizontal.TProgressbar", background=palette["accent"], troughcolor=palette["active"], thickness=10)
        style.configure("Vertical.TScrollbar", background=palette["raised"], troughcolor=palette["page"], bordercolor=palette["border"], arrowcolor=palette["muted"], width=12)
        style.configure("Horizontal.TScrollbar", background=palette["raised"], troughcolor=palette["page"], bordercolor=palette["border"], arrowcolor=palette["muted"], width=12)

        style.configure("Hero.TFrame", background=palette["surface"], borderwidth=1, bordercolor=palette["border"], relief="solid", padding=(18, 14))
        style.configure("Card.TFrame", background=palette["raised"], borderwidth=1, bordercolor=palette["border"], relief="solid", padding=(14, 12))
        style.configure("Toolbar.TFrame", background=palette["raised"], borderwidth=1, bordercolor=palette["border"], relief="raised", padding=(10, 8))
        style.configure("HeroTitle.TLabel", background=palette["surface"], foreground=palette["text"], font=("Segoe UI Semibold", 22))
        style.configure("Eyebrow.TLabel", background=palette["surface"], foreground=palette["accent"], font=("Cascadia Mono", 9, "bold"))
        style.configure("Section.TLabel", background=palette["surface"], foreground=palette["accent"], font=("Segoe UI Semibold", 11), padding=(2, 4))
        style.configure("Muted.TLabel", background=palette["surface"], foreground=palette["muted"], font=("Segoe UI", 9))
        style.configure("Status.TLabel", background=palette["raised"], foreground=palette["secondary"], font=("Cascadia Mono", 9), padding=(8, 5))
        style.configure("Result.TLabel", background=palette["raised"], foreground=palette["accent"], font=("Cascadia Mono", 14, "bold"), padding=(10, 8))
        style.configure("TButton", padding=(14, 9), relief="raised", focusthickness=2, focuscolor=palette["accent"], font=("Segoe UI Semibold", 10))
        style.map("TButton", relief=[("pressed", "sunken"), ("!pressed", "raised")])
        style.configure("TEntry", padding=(10, 8), borderwidth=1, relief="sunken")
        style.configure("TCombobox", padding=(9, 7), borderwidth=1, relief="sunken")
        style.configure("TLabelFrame", borderwidth=1, relief="solid", padding=(14, 12))
        style.configure("Treeview", rowheight=34, borderwidth=0, font=("Segoe UI", 10))
        style.configure("Treeview.Heading", padding=(10, 8), font=("Segoe UI Semibold", 9))
        style.configure("TNotebook.Tab", padding=(16, 10), font=("Segoe UI Semibold", 9))
        style.configure("Vertical.TScrollbar", background=palette["raised"], troughcolor=palette["page"], bordercolor=palette["border"])


    def _build_ui(self) -> None:
        root = ttk.Frame(self, padding=18)
        root.pack(fill="both", expand=True)
        heading = ttk.Frame(root, style="Hero.TFrame")
        heading.pack(fill="x")
        ttk.Label(heading, text="PYTYLIKI", style="HeroTitle.TLabel").pack(side="left")
        ttk.Label(heading, text="PROCESSOR LAB  /  NATIVE C11", style="Eyebrow.TLabel").pack(
            side="left", padx=(16, 0), pady=(10, 0)
        )
        actions = ttk.Frame(root, style="Toolbar.TFrame")
        actions.pack(fill="x", pady=(12, 12))
        self.profile_button = ttk.Button(actions, text="Inspect processor", command=self.inspect_profile, style="Accent.TButton")
        self.profile_button.pack(side="left")
        self.suite_button = ttk.Button(actions, text="Run measurement suite", command=self.run_suite, style="Accent.TButton")
        self.suite_button.pack(side="left", padx=8)
        self.memory_button = ttk.Button(actions, text="Memory Insights", command=self.run_memory_insights)
        self.memory_button.pack(side="left", padx=4)
        self.files_button = ttk.Button(actions, text="Compare files…", command=self.compare_files)
        self.files_button.pack(side="left", padx=4)
        self.inspect_button = ttk.Button(actions, text="Inspect file…", command=self.inspect_file)
        self.inspect_button.pack(side="left", padx=4)
        self.capabilities_button = ttk.Button(actions, text="Capability map…", command=self.show_capabilities)
        self.capabilities_button.pack(side="left", padx=4)
        self.save_button = ttk.Button(actions, text="Save JSON report…", command=self.save_report, state="disabled")
        self.save_button.pack(side="left", padx=4)
        self.status = tk.StringVar(value="Ready · local read-only session")
        ttk.Label(actions, textvariable=self.status, style="Status.TLabel").pack(side="right")
        ttk.Label(
            root,
            text="Read-only host inspection. Measurements are evidence for this machine and run, not a universal ranking.",
            wraplength=1000, style="Muted.TLabel",
        ).pack(anchor="w", pady=(0, 10))
        self.output = ScrolledText(root, wrap="word", font=("Cascadia Mono", 10), undo=False)
        self.output.pack(fill="both", expand=True)
        palette = self._ui_palette
        self.output.configure(
            background=palette["inset"],
            foreground=palette["text"],
            insertbackground=palette["accent"],
            selectbackground=palette["selection"],
            selectforeground=palette["accent"],
            relief="flat",
            highlightthickness=1,
            highlightbackground=palette["border"],
            highlightcolor=palette["accent"],
        )

        footer = ttk.Frame(root)
        footer.pack(fill="x", pady=(10, 0))
        ttk.Label(
            footer,
            text="C11 WORKBENCH  ·  BOUNDED RUNS  ·  JSON EVIDENCE",
            style="Muted.TLabel",
        ).pack(side="left")
        ttk.Button(footer, text="Clear console", command=self.clear_output).pack(side="right")

    def _draw_processor_map(self, _event: object | None = None) -> None:
        canvas = self.visual
        canvas.delete("all")
        width = max(canvas.winfo_width(), 520)
        height = max(canvas.winfo_height(), 70)
        mid_y = height // 2
        canvas.create_text(18, 17, anchor="w", fill="#FFE600",
                           font=("Segoe UI", 8, "bold"), text="PROCESSOR / SIGNAL PATH")
        labels = ("HOST", "CPU", "CACHE", "SIMD", "RESULT")
        left = 20
        available = width - 40
        step = available / len(labels)
        for index, label in enumerate(labels):
            x = left + step * index + step * 0.5
            if index:
                previous = left + step * (index - 1) + step * 0.5
                canvas.create_line(previous + 22, mid_y + 1, x - 22, mid_y + 1,
                                   fill="#686868", width=1)
            canvas.create_rectangle(x - 23, mid_y - 10, x + 23, mid_y + 12,
                                    outline="#686868", fill="#171717", width=1)
            canvas.create_text(x, mid_y + 1, fill="#F5EED6",
                               font=("Cascadia Mono", 8), text=label)
            canvas.create_oval(x - 3, mid_y - 27, x + 3, mid_y - 21,
                               outline="", fill="#FFE600" if index == 1 else "#777777")
        canvas.create_text(width - 18, height - 10, anchor="e", fill="#777777",
                           font=("Cascadia Mono", 7), text="READ-ONLY  /  BOUNDED MEASUREMENTS")

    def _build_menu(self) -> None:
        menu = tk.Menu(self, tearoff=False, background=PALETTE["surface"], foreground=PALETTE["text"], activebackground=PALETTE["selection"], activeforeground=PALETTE["accent"], borderwidth=0)

        file_menu = tk.Menu(menu, tearoff=False, background=PALETTE["surface"], foreground=PALETTE["text"], activebackground=PALETTE["selection"], activeforeground=PALETTE["accent"])
        file_menu.add_command(label="Открыть отчёт…", command=self.open_report, accelerator="Ctrl+O")
        file_menu.add_command(label="Сохранить отчёт JSON…", command=self.save_report, accelerator="Ctrl+Shift+S")
        file_menu.add_separator()
        file_menu.add_command(label="Выход", command=self.destroy)
        menu.add_cascade(label="Файл", menu=file_menu)

        edit_menu = tk.Menu(menu, tearoff=False, background=PALETTE["surface"], foreground=PALETTE["text"], activebackground=PALETTE["selection"], activeforeground=PALETTE["accent"])
        edit_menu.add_command(label="Копировать выделенное", command=self.copy_selection, accelerator="Ctrl+C")
        edit_menu.add_command(label="Выделить всё", command=self.select_all, accelerator="Ctrl+A")
        edit_menu.add_command(label="Копировать JSON отчёта", command=self.copy_report)
        menu.add_cascade(label="Изменить", menu=edit_menu)

        view_menu = tk.Menu(menu, tearoff=False, background=PALETTE["surface"], foreground=PALETTE["text"], activebackground=PALETTE["selection"], activeforeground=PALETTE["accent"])
        view_menu.add_command(label="Последние результаты", command=self._show_latest_output)
        view_menu.add_command(label="Фокус на журнале", command=lambda: self._navigate("console"))
        menu.add_cascade(label="Вид", menu=view_menu)

        process_menu = tk.Menu(menu, tearoff=False, background=PALETTE["surface"], foreground=PALETTE["text"], activebackground=PALETTE["selection"], activeforeground=PALETTE["accent"])
        process_menu.add_command(label="Запустить серию измерений", command=self.run_suite)
        menu.add_cascade(label="Процесс", menu=process_menu)

        diagnostics_menu = tk.Menu(menu, tearoff=False)
        diagnostics_menu.add_command(
            label="Снять профиль процессора",
            command=self.inspect_profile,
        )
        diagnostics_menu.add_command(label="Очистить журнал", command=self.clear_output)
        diagnostics_menu.add_separator()
        diagnostics_menu.add_command(label="Memory Insights — CPU / RAM / swap", command=self.run_memory_insights)
        diagnostics_menu.add_command(label="Карта встроенных возможностей", command=self.show_capabilities)
        menu.add_cascade(label="Диагностика и анализ", menu=diagnostics_menu)

        file_integrity_menu = tk.Menu(menu, tearoff=False)
        file_integrity_menu.add_command(label="Сравнить два файла…", command=self.compare_files)
        menu.add_cascade(label="Целостность файлов", menu=file_integrity_menu)

        object_menu = tk.Menu(menu, tearoff=False)
        object_menu.add_command(
            label="Количество повторов измерения…",
            command=self.configure_measurements,
        )
        menu.add_cascade(label="Параметры объекта", menu=object_menu)

        settings_menu = tk.Menu(menu, tearoff=False)
        settings_menu.add_command(label="Внешний вид и параметры измерений…", command=self.show_preferences)
        menu.add_cascade(label="Настройки", menu=settings_menu)

        help_menu = tk.Menu(menu, tearoff=False)
        help_menu.add_command(
            label="О Pytyliki Workbench",
            command=lambda: messagebox.showinfo(
                "Pytyliki Workbench",
                "Локальная диагностика процессора и ограниченные измерения. "
                "Приложение работает только на чтение: прошивка, напряжения, "
                "частоты, привязка потоков и устройства не изменяются.",
                parent=self,
            ),
        )
        menu.add_cascade(label="Справка и система", menu=help_menu)

        help_menu = tk.Menu(menu, tearoff=False, background=PALETTE["surface"], foreground=PALETTE["text"], activebackground=PALETTE["selection"], activeforeground=PALETTE["accent"])
        help_menu.add_command(label="О Pytyliki Workbench", command=self._show_about)
        menu.add_cascade(label="Справка", menu=help_menu)
        self.configure(menu=menu)

    def _command_palette_shortcut(self, _event: object = None) -> str:
        self.show_command_palette()
        return "break"

    def show_command_palette(self) -> None:
        """Search the bounded diagnostic and report actions exposed by the workbench."""
        window = tk.Toplevel(self)
        window.title("Pytyliki · Command palette")
        window.transient(self)
        window.geometry("620x420")
        panel = ttk.Frame(window, padding=14)
        panel.pack(fill="both", expand=True)
        ttk.Label(panel, text="QUICK ACTIONS", font=("Segoe UI Semibold", 11)).pack(anchor="w", pady=(0, 8))
        query = tk.StringVar()
        search = ttk.Entry(panel, textvariable=query)
        search.pack(fill="x", pady=(0, 8))
        results = tk.Listbox(
            panel, height=12, activestyle="none", exportselection=False,
            background="#141414", foreground="#FFFFFF",
            selectbackground="#FFE600", selectforeground="#0A0A0A",
            borderwidth=0, highlightthickness=1,
            highlightbackground="#4A4A4A",
        )
        results.pack(fill="both", expand=True)
        ttk.Label(panel, text="Enter — run · ↑/↓ — navigate · Esc — close").pack(anchor="w", pady=(8, 0))

        commands = [
            ("Inspect processor profile", self.inspect_profile),
            ("Run bounded measurement suite", self.run_suite),
            ("Save JSON report", self.save_report),
            ("Open previous report", self.open_report),
            ("Configure measurement repeats", self.configure_measurements),
            ("Clear result log", self.clear_output),
            ("Focus latest results", self._show_latest_output),
        ]
        visible: list[tuple[str, object]] = []

        def refresh_results(*_args: object) -> None:
            term = query.get().strip().casefold()
            visible.clear()
            results.delete(0, "end")
            for command in commands:
                if term and term not in command[0].casefold():
                    continue
                visible.append(command)
                results.insert("end", command[0])
            if visible:
                results.selection_set(0)
                results.activate(0)

        def run_selected(_event: object = None) -> str:
            selection = results.curselection()
            if not selection or selection[0] >= len(visible):
                return "break"
            action = visible[selection[0]][1]
            window.destroy()
            self.after_idle(action)  # type: ignore[arg-type]
            return "break"

        def focus_results(_event: object = None) -> str:
            if results.size():
                results.focus_set()
                results.selection_clear(0, "end")
                results.selection_set(0)
                results.activate(0)
            return "break"

        query.trace_add("write", refresh_results)
        search.bind("<Return>", run_selected)
        search.bind("<Down>", focus_results)
        results.bind("<Return>", run_selected)
        results.bind("<Double-Button-1>", run_selected)
        window.bind("<Escape>", lambda _event: window.destroy())
        refresh_results()
        search.focus_set()
        window.grab_set()

    def _show_latest_output(self) -> None:
        self.output.see("end")

    def _build_capabilities(self) -> None:
        root = self.page_container
        root.columnconfigure((0, 1), weight=1, uniform="capabilities")
        connected = self._card(root, "Подключено в Workbench", "IMPLEMENTED IN DESKTOP ADAPTER", "Эти действия доступны из текущего интерфейса через проверенный нативный CLI.")
        connected.grid(row=0, column=0, sticky="nsew", padx=(0, 10), pady=(0, 14))
        for title, detail in (
            ("Processor profile", "--profile --json · read-only host inspection"),
            ("Bounded measurement suite", f"--suite --repeat {MIN_REPEAT}..{MAX_REPEAT} --json"),
            ("Report handling", "Open JSON / TXT / LOG; save valid JSON report"),
            ("Session journal", "View, copy, select and clear local output"),
            ("Run configuration", "Set bounded repeat count for current session"),
        ):
            ttk.Label(connected, text=title, style="CardAccent.TLabel", font=("Segoe UI", 9, "bold")).pack(anchor="w", pady=(12, 1))
            ttk.Label(connected, text=detail, style="Mono.TLabel", wraplength=475).pack(anchor="w")

        boundaries = self._card(root, "Границы реализации", "NOT EXPOSED BY THIS WORKBENCH")
        boundaries.grid(row=0, column=1, sticky="nsew", padx=(10, 0), pady=(0, 14))
        ttk.Label(boundaries, text="В репозитории есть дополнительные подсистемы и CLI-инструменты, но они не подключены к поддерживаемому desktop adapter. Здесь они не показываются как активные действия и не запускаются скрытно.", style="CardMuted.TLabel", wraplength=475, justify="left").pack(anchor="w", pady=(12, 10))
        ttk.Label(boundaries, text="НЕ ВХОДИТ В ЭТОТ DESKTOP WORKBENCH", style="CardAccent.TLabel", font=("Cascadia Mono", 8, "bold")).pack(anchor="w", pady=(4, 8))
        for item in ("Изменение частоты / напряжения / прошивки", "Установка драйверов и управление устройствами", "Глобальное изменение affinity или scheduler", "Историческое объединение всех CLI-команд в один UI", "Физический MMIO / DMA доступ из тестовых примеров"):
            ttk.Label(boundaries, text="—  " + item, style="Card.TLabel", wraplength=455).pack(anchor="w", pady=4)

        inventory = self._card(root, "Структура приложения", "WINDOW & SURFACE INVENTORY")
        inventory.grid(row=1, column=0, columnspan=2, sticky="nsew")
        ttk.Label(inventory, text="1 главное окно  ·  7 внутренних рабочих областей  ·  системные диалоги открытия и сохранения  ·  1 окно справки About.", style="Card.TLabel", font=("Cascadia Mono", 9), wraplength=950).pack(anchor="w", pady=(12, 3))
        ttk.Label(inventory, text="Навигация не создаёт дубликаты окон: все рабочие процессы остаются в одном Workbench shell.", style="CardMuted.TLabel", wraplength=950).pack(anchor="w")

    def _build_settings(self) -> None:
        root = self.page_container
        root.columnconfigure((0, 1), weight=1, uniform="settings")
        config = self._card(root, "Параметры измерений", "SESSION SETTINGS", "Повторения передаются нативному CLI при каждом запуске серии.")
        config.grid(row=0, column=0, sticky="nsew", padx=(0, 10), pady=(0, 14))
        ttk.Label(config, text="Повторов", style="Card.TLabel").pack(anchor="w", pady=(14, 5))
        spin = ttk.Spinbox(config, from_=MIN_REPEAT, to=MAX_REPEAT, width=8, textvariable=self._repeat_var, justify="center")
        spin.pack(anchor="w")
        ttk.Label(config, text=f"Допустимый диапазон: {MIN_REPEAT}–{MAX_REPEAT}. Значение по умолчанию: {DEFAULT_REPEAT}. Первый проход — прогрев.", style="CardMuted.TLabel", wraplength=460).pack(anchor="w", pady=(10, 0))
        ttk.Button(config, text="СОХРАНИТЬ ДЛЯ СЕССИИ", command=self._apply_repeat).pack(anchor="w", pady=(16, 0))

        backend = self._card(root, "Подключение нативного backend", "C11 EXECUTION")
        backend.grid(row=0, column=1, sticky="nsew", padx=(10, 0), pady=(0, 14))
        ttk.Label(backend, text="СТАТУС", style="CardMuted.TLabel", font=("Segoe UI", 8, "bold")).pack(anchor="w", pady=(14, 2))
        ttk.Label(backend, text="CONNECTED" if self._cli else "NOT FOUND", style="CardTitle.TLabel", foreground=PALETTE["accent"] if self._cli else PALETTE["muted"], font=("Cascadia Mono", 12, "bold")).pack(anchor="w")
        ttk.Label(backend, text=self._cli or "Исполняемый файл не найден. Соберите pytyliki-workbench-cli или задайте PYTYLIKI_CLI.", style="Mono.TLabel", wraplength=470).pack(anchor="w", pady=(8, 0))
        ttk.Button(backend, text="ПОВТОРНО НАЙТИ CLI", command=self._rediscover_cli).pack(anchor="w", pady=(16, 0))

        appearance = self._card(root, "Визуальная система", "IMPERIAL NOIR")
        appearance.grid(row=1, column=0, columnspan=2, sticky="nsew")
        ttk.Label(appearance, text="MONOLITHIC  ·  INDUSTRIAL  ·  PRECISE  ·  MINIMALIST  ·  HIGH-CONTRAST", style="CardAccent.TLabel", font=("Cascadia Mono", 8, "bold")).pack(anchor="w", pady=(12, 5))
        ttk.Label(appearance, text="Обсидиановая поверхность, белая типографика и редкий Solar Punch accent. Интерфейс использует Segoe UI для элементов управления и Cascadia Mono для идентификаторов и числовых данных. Отдельные цветовые темы пока не заявлены.", style="CardMuted.TLabel", wraplength=930, justify="left").pack(anchor="w")

    # --------------------------------------------------------------- operations
    def _set_status(self, value: str) -> None:
        self.status.set(value)

    def _apply_repeat(self) -> None:
        try:
            value = int(self._repeat_var.get())
        except (tk.TclError, TypeError, ValueError):
            messagebox.showwarning("Некорректное значение", f"Введите целое число от {MIN_REPEAT} до {MAX_REPEAT}.", parent=self)
            self._repeat_var.set(DEFAULT_REPEAT)
            return
        if not MIN_REPEAT <= value <= MAX_REPEAT:
            messagebox.showwarning("Предел повторов", f"Нативный Workbench поддерживает от {MIN_REPEAT} до {MAX_REPEAT} повторов.", parent=self)
            self._repeat_var.set(max(MIN_REPEAT, min(MAX_REPEAT, value)))
            return
        self._repeat_var.set(value)
        self._set_status(f"ПАРАМЕТР ПРИМЕНЁН · {value} ПОВТОРОВ В ТЕКУЩЕЙ СЕССИИ")

    def configure_measurements(self) -> None:
        try:
            current = int(self._repeat_var.get())
        except (tk.TclError, TypeError, ValueError):
            current = DEFAULT_REPEAT
        value = simpledialog.askinteger(
            "Параметры измерений",
            f"Количество повторов для каждого замера ({MIN_REPEAT}–{MAX_REPEAT}):",
            parent=self,
            initialvalue=current,
            minvalue=MIN_REPEAT,
            maxvalue=MAX_REPEAT,
        )
        if value is None:
            return
        self._repeat_var.set(value)
        self._apply_repeat()

    def inspect_profile(self) -> None:
        self._run("Processor profile", ["--profile", "--json"], 30)

    def run_suite(self) -> None:
        try:
            repeat = int(self._repeat_var.get())
        except (tk.TclError, TypeError, ValueError):
            repeat = DEFAULT_REPEAT
            self._repeat_var.set(repeat)
        if not MIN_REPEAT <= repeat <= MAX_REPEAT:
            messagebox.showwarning("Предел повторов", f"Нативный Workbench поддерживает от {MIN_REPEAT} до {MAX_REPEAT} повторов.", parent=self)
            return
        self._run("Bounded measurement suite", ["--suite", "--repeat", str(repeat), "--json"], 180)

    def _run(self, label: str, args: list[str], timeout: int) -> None:
        if self._busy:
            return
        if not self._cli:
            messagebox.showerror("Нативный CLI недоступен", "Сначала соберите или укажите исполняемый файл pytyliki-workbench-cli.", parent=self)
            return

        self._busy = True
        self.profile_button.configure(state="disabled")
        self.suite_button.configure(state="disabled")
        self.memory_button.configure(state="disabled")
        self.files_button.configure(state="disabled")
        self.inspect_button.configure(state="disabled")
        self.save_button.configure(state="disabled")
        self.status.set(f"Running {label.lower()}…")
        self._append(f"\n$ pytyliki-workbench-cli {' '.join(args)}\n")

        def worker() -> None:
            try:
                report = embedded.build_project(project_root, cancel_event=cancel_event)
                self._embedded_results.put(("build", report))
            except (embedded.WorkbenchError, OSError) as exc:
                self._embedded_results.put(("build_error", str(exc)))

        threading.Thread(target=worker, name="pytyliki-workbench-cli", daemon=True).start()

    def _run_python(self, label: str, script: Path, args: list[str], timeout: int) -> None:
        if self._busy:
            return
        if not script.is_file():
            messagebox.showerror(
                "Memory Insights unavailable",
                f"The bundled read-only telemetry module was not found: {script}",
                parent=self,
            )
            return

        self._busy = True
        for button in (
            self.profile_button, self.suite_button, self.memory_button,
            self.files_button, self.inspect_button, self.save_button,
        ):
            button.configure(state="disabled")
        self.status.set(f"Running {label.lower()}…")
        self._append(f"\n$ Memory Insights ({script.name}) {' '.join(args)}\n")

        def worker() -> None:
            try:
                completed = subprocess.run(
                    [sys.executable, str(script), *args],
                    capture_output=True,
                    text=True,
                    encoding="utf-8",
                    errors="replace",
                    timeout=timeout,
                    check=False,
                    shell=False,
                )
                self._results.put((label, completed.returncode, completed.stdout, completed.stderr))
            except subprocess.TimeoutExpired:
                self._results.put((label, 124, "", f"Telemetry session exceeded the {timeout}s time limit."))
            except OSError as exc:
                self._results.put((label, 127, "", f"Could not start the telemetry module: {exc}"))

        threading.Thread(target=worker, name="pytyliki-memory-insights", daemon=True).start()

    def run_memory_insights(self) -> None:
        bundle_root = getattr(sys, "_MEIPASS", None)
        candidates = []
        if bundle_root:
            candidates.append(Path(bundle_root) / "tools" / "memory_insights.py")
        source_root = Path(__file__).resolve().parents[1]
        candidates.append(source_root / "tools" / "memory_insights.py")
        script = next((path for path in candidates if path.is_file()), candidates[0])
        self._run_python(
            "Memory Insights",
            script,
            ["--count", "3", "--interval", "0.5", "--format", "table"],
            15,
        )

    def compare_files(self) -> None:
        selected = filedialog.askopenfilenames(
            title="Select two files for read-only comparison",
            filetypes=(("All files", "*.*"),),
        )
        if not selected:
            return
        if len(selected) != 2:
            messagebox.showinfo("Select two files", "Choose exactly two files to compare.", parent=self)
            return
        self._run(
            "File integrity comparison",
            ["--files", "compare", "--left", selected[0], "--right", selected[1], "--max-rows", "64"],
            300,
        )

    def inspect_file(self) -> None:
        selected = filedialog.askopenfilename(
            title="Select a file for read-only inspection",
            filetypes=(("All files", "*.*"),),
        )
        if not selected:
            return
        self._run("File format and text-marker inspection", ["--files", "inspect", "--path", selected], 300)

    def show_capabilities(self) -> None:
        source = _capability_catalog_path()
        if source is None:
            messagebox.showerror(
                "Capability map unavailable",
                "The integrated workbench capability catalogue was not found.",
                parent=self,
            )
            return
        try:
            payload = json.loads(source.read_text(encoding="utf-8"))
        except (OSError, json.JSONDecodeError) as exc:
            messagebox.showerror("Cannot read capability map", str(exc), parent=self)
            return

        window = tk.Toplevel(self)
        window.title("Integrated Workbench Capabilities")
        window.geometry("980x640")
        window.configure(background="#050505")
        frame = ttk.Frame(window, padding=14)
        frame.pack(fill="both", expand=True)
        summary = payload.get("summary", {})
        ttk.Label(
            frame,
            text=(
                f"INTEGRATED CAPABILITIES  ·  {summary.get('total_capabilities', 0)} primary entries  ·  "
                f"{summary.get('additional_subcapabilities', 0)} nested actions  ·  "
                f"{summary.get('implemented_or_existing', 0)} available  ·  "
                f"{summary.get('pending', 0)} primary planned"
            ),
            font=("Segoe UI Semibold", 11),
        ).pack(anchor="w", pady=(0, 10))
        search = tk.StringVar()
        ttk.Label(frame, text="Filter by application, capability or owner").pack(anchor="w")
        entry = ttk.Entry(frame, textvariable=search)
        entry.pack(fill="x", pady=(0, 10))
        columns = ("application", "capability", "owner", "status")
        tree = ttk.Treeview(frame, columns=columns, show="headings", height=22)
        tree.heading("application", text="APPLICATION")
        tree.heading("capability", text="CAPABILITY")
        tree.heading("owner", text="OWNER")
        tree.heading("status", text="STATUS")
        tree.column("application", width=220, anchor="w")
        tree.column("capability", width=300, anchor="w")
        tree.column("owner", width=210, anchor="w")
        tree.column("status", width=130, anchor="center")
        tree.pack(side="left", fill="both", expand=True)
        scrollbar = ttk.Scrollbar(frame, orient="vertical", command=tree.yview)
        scrollbar.pack(side="right", fill="y")
        tree.configure(yscrollcommand=scrollbar.set)

        suites = {item["id"]: item for item in payload.get("suites", [])}
        capabilities = payload.get("capabilities", [])
        rows: list[dict[str, object]] = []
        for item in capabilities:
            rows.append(item)
            for child in item.get("subcapabilities", []):
                rows.append({
                    "suite": item.get("suite"),
                    "name": f"{item.get('name', 'Capability')} / {child.get('name', 'Planned action')}",
                    "owner": item.get("owner"),
                    "maturity": child.get("maturity", "planned"),
                })

        def refresh(*_args: object) -> None:
            needle = search.get().strip().casefold()
            tree.delete(*tree.get_children())
            for item in rows:
                suite = suites.get(item.get("suite"), {})
                application = suite.get("name", item.get("suite", "Unknown"))
                fields = (application, item.get("name", ""), item.get("owner", ""), item.get("maturity", "planned"))
                if needle and not any(needle in str(value).casefold() for value in fields):
                    continue
                tree.insert("", "end", values=fields)

        entry.bind("<KeyRelease>", refresh)
        refresh()
        entry.focus_set()

    def inspect_profile(self) -> None:
        self._run("Processor profile", ["--profile", "--json"], 30)

    def _sync_run_buttons(self) -> None:
        buttons = list(getattr(self, "_header_run_buttons", [])) + self._run_buttons
        for button in buttons:
            try:
                button.configure(state="disabled" if self._busy or not self._cli else "normal")
            except tk.TclError:
                pass

    def _record_report(self, report: object) -> None:
        self._last_json = report
        self._report_preview_text = json.dumps(report, ensure_ascii=False, indent=2, sort_keys=True)
        if isinstance(report, dict):
            profile = report.get("profile")
            suite = report.get("suite")
            if isinstance(profile, dict):
                self._profile_data = profile
            if isinstance(suite, dict):
                self._suite_data = suite

    def _poll_results(self) -> None:
        try:
            while True:
                label, code, stdout, stderr = self._results.get_nowait()
                self._busy = False
                self.profile_button.configure(state="normal")
                self.suite_button.configure(state="normal")
                self.memory_button.configure(state="normal")
                self.files_button.configure(state="normal")
                self.inspect_button.configure(state="normal")
                self.status.set(f"{label}: {'complete' if code == 0 else f'exit {code}'}")
                if stdout:
                    try:
                        self._record_report(json.loads(stdout))
                    except json.JSONDecodeError:
                        self._last_json = None
                        self._report_preview_text = stdout
                    self._append(stdout if stdout.endswith("\n") else stdout + "\n")
                if stderr:
                    self._append("\n[stderr]\n" + (stderr if stderr.endswith("\n") else stderr + "\n"))
                state = "COMPLETE" if code == 0 else f"EXIT {code}"
                self._set_status(f"{label.upper()} · {state}")
                self._render_page()
                self._sync_run_buttons()
                if code != 0:
                    messagebox.showwarning("Измерение не завершено", f"{label} завершился с кодом {code}. Подробности доступны в журнале.", parent=self)
        except queue.Empty:
            pass
        self.after(100, self._poll_results)

    def _append(self, value: str) -> None:
        self._log_text += value
        if self.output is not None:
            try:
                self.output.configure(state="normal")
                self.output.insert("end", value)
                self.output.see("end")
            except tk.TclError:
                self.output = None

    def clear_output(self) -> None:
        self._log_text = ""
        if self.output is not None:
            try:
                self.output.delete("1.0", "end")
            except tk.TclError:
                self.output = None
        self._set_status("ЖУРНАЛ ОЧИЩЕН · ДАННЫЕ ОТЧЁТА СОХРАНЕНЫ")

    def open_report(self) -> None:
        source = filedialog.askopenfilename(
            title="Открыть отчёт Pytyliki",
            filetypes=(("JSON и текстовые отчёты", "*.json *.txt *.log"), ("Все файлы", "*.*")),
            parent=self,
        )
        if not source:
            return
        try:
            raw = Path(source).read_text(encoding="utf-8")
        except OSError as exc:
            messagebox.showerror("Не удалось открыть отчёт", str(exc), parent=self)
            return
        try:
            report = json.loads(raw)
            self._record_report(report)
        except json.JSONDecodeError:
            self._last_json = None
            self._report_preview_text = raw
        self._set_status(f"ОТЧЁТ ОТКРЫТ · {Path(source).name}")
        self._navigate("reports")

    def save_report(self) -> None:
        if self._last_json is None:
            messagebox.showinfo("Нет JSON отчёта", "Сначала получите или откройте корректный JSON-отчёт.", parent=self)
            return
        target = filedialog.asksaveasfilename(
            title="Сохранить JSON отчёт Pytyliki",
            defaultextension=".json",
            filetypes=(("JSON report", "*.json"), ("All files", "*.*")),
            parent=self,
        )
        if not target:
            return
        try:
            Path(target).write_text(json.dumps(self._last_json, ensure_ascii=False, indent=2, sort_keys=True) + "\n", encoding="utf-8")
        except OSError as exc:
            messagebox.showerror("Не удалось сохранить отчёт", str(exc), parent=self)
            return
        self._set_status(f"ОТЧЁТ СОХРАНЁН · {Path(target).name}")

    def copy_report(self) -> None:
        if self._last_json is None:
            messagebox.showinfo("Нет JSON отчёта", "Корректный JSON-отчёт ещё не загружен.", parent=self)
            return
        value = json.dumps(self._last_json, ensure_ascii=False, indent=2, sort_keys=True)
        self.clipboard_clear()
        self.clipboard_append(value)
        self._set_status("JSON ОТЧЁТ СКОПИРОВАН")

    def copy_selection(self) -> None:
        widget = self.focus_get()
        if widget is not None:
            try:
                widget.event_generate("<<Copy>>")
            except tk.TclError:
                pass

    def select_all(self) -> None:
        widget = self.focus_get()
        if isinstance(widget, (tk.Text, ScrolledText)):
            widget.tag_add("sel", "1.0", "end-1c")
            widget.mark_set("insert", "1.0")
            widget.see("insert")
        elif isinstance(widget, (tk.Entry, ttk.Entry, ttk.Spinbox)):
            widget.select_range(0, "end")
            widget.icursor("end")

    def _show_latest_output(self) -> None:
        self._navigate("console")
        if self.output is not None:
            self.output.see("end")
            self.output.focus_set()

    def _rediscover_cli(self) -> None:
        self._cli = find_cli()
        if self._cli:
            self._set_status(f"NATIVE CLI CONNECTED · {Path(self._cli).name}")
        else:
            self._set_status("NATIVE CLI NOT FOUND")
        self._render_page()
        self._sync_run_buttons()

    def _show_about(self) -> None:
        messagebox.showinfo(
            "О Pytyliki Workbench",
            "Pytyliki Workbench — локальная диагностика процессора и ограниченные измерения.\n\n"
            "Поддерживаемые действия: read-only processor profile и bounded measurement suite.\n\n"
            "Приложение не изменяет прошивку, напряжение, частоты, affinity, драйверы или устройства.\n"
            "Измерения описывают только конкретную машину и конкретный запуск.",
            parent=self,
        )


def run_package_smoke_test() -> int:
    """Verify the frozen package can import the Embedded C module and run its native CLI."""
    if embedded.PROJECT_SCHEMA != "pytyliki.embedded-project.v1":
        print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: Embedded C module is missing", file=sys.stderr)
        return 1
    app = PytylikiWorkbench.__new__(PytylikiWorkbench)
    app._cli = find_cli()
    cli = app._cli
    if not cli:
        print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: native CLI is missing", file=sys.stderr)
        return 1

    commands = (
        ("processor profile", ["--profile", "--json"]),
        ("bounded measurement suite", ["--suite", "--repeat", str(DEFAULT_REPEAT), "--json"]),
    )
    profile_report: dict[str, object] | None = None
    for label, arguments in commands:
        try:
            completed = subprocess.run(
                [cli, *arguments],
                capture_output=True,
                text=True,
                encoding="utf-8",
                errors="replace",
                timeout=120,
                check=False,
                shell=False,
            )
        except (OSError, subprocess.TimeoutExpired) as exc:
            print(f"PYTYLIKI_DESKTOP_PACKAGE_SMOKE: {label}: {exc}", file=sys.stderr)
            return 1
        if completed.returncode != 0:
            print(f"PYTYLIKI_DESKTOP_PACKAGE_SMOKE: {label} exited {completed.returncode}: {completed.stderr[-2000:]}", file=sys.stderr)
            return 1
        try:
            report = json.loads(completed.stdout)
        except json.JSONDecodeError as exc:
            print(f"PYTYLIKI_DESKTOP_PACKAGE_SMOKE: {label} returned invalid JSON: {exc}", file=sys.stderr)
            return 1
        if report.get("schema") != "pytyliki.report.v1":
            print(f"PYTYLIKI_DESKTOP_PACKAGE_SMOKE: {label} returned an unknown report schema", file=sys.stderr)
            return 1
        if label == "processor profile":
            profile_report = report
        if label == "processor profile" and not report.get("profile", {}).get("architecture"):
            print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: processor architecture is missing", file=sys.stderr)
            return 1
        if label == "bounded measurement suite":
            suite = report.get("suite", {})
            if suite.get("measured_runs") != DEFAULT_REPEAT or suite.get("integrity_ok") is not True:
                print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: suite integrity contract failed", file=sys.stderr)
                return 1

    # The same contract must describe command failures; the desktop must not
    # have to parse a second, human-only stderr protocol.
    try:
        rejected = subprocess.run(
            [cli, "--suite", "--repeat", "11", "--json"],
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            timeout=15,
            check=False,
            shell=False,
        )
        error_report = json.loads(rejected.stdout)
    except (OSError, subprocess.TimeoutExpired, json.JSONDecodeError) as exc:
        print(f"PYTYLIKI_DESKTOP_PACKAGE_SMOKE: error contract: {exc}", file=sys.stderr)
        return 1
    if (
        rejected.returncode == 0
        or error_report.get("schema") != "pytyliki.report.v1"
        or error_report.get("ok") is not False
        or error_report.get("error", {}).get("code") != "PYT-E0107"
    ):
        print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: command error contract failed", file=sys.stderr)
        return 1

    print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE:PASS")
    return 0


if __name__ == "__main__":
    if "--smoke-test" in sys.argv:
        raise SystemExit(run_package_smoke_test())
    PytylikiWorkbench().mainloop()
