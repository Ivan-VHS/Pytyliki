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
    executable_names = (
        "pytyliki-workbench-cli.exe",
        "pytyliki-workbench-cli",
        "pytyliki.exe",
        "pytyliki",
    )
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
    return shutil.which("pytyliki-workbench-cli") or shutil.which("pytyliki")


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
        self._bind_shortcuts()
        self._render_page()
        self.after(100, self._poll_results)

        if not self._cli:
            self._append(
                "Native Workbench CLI not found.\n"
                "Build pytyliki-workbench-cli or place it in a bin folder beside the app.\n"
                "You can also set PYTYLIKI_CLI to an explicit executable path.\n"
            )
            self.status.set("CLI НЕ НАЙДЕН · просмотр доступен, запуск отключён")

    def _apply_ivhs_theme(self) -> None:
        palettes = {
            "dark": {
                "page": "#080808", "surface": "#151515", "raised": "#222222",
                "active": "#303030", "ink": "#111111", "text": "#F7F4EA",
                "secondary": "#E7DFC9", "muted": "#B8B4A8", "border": "#45423B",
                "accent": "#E7BE45", "hover": "#C99D2F", "warning": "#DCA64B",
                "selection": "#3A3322",
            },
            "paper": {
                "page": "#F2EEE4", "surface": "#FBF8F0", "raised": "#E8E1D4",
                "active": "#DCD2C1", "ink": "#171612", "text": "#171612",
                "secondary": "#4C473D", "muted": "#686257", "border": "#C8BFAF",
                "accent": "#B88918", "hover": "#9A7113", "warning": "#9C5B16",
                "selection": "#E9DDBD",
            },
        }
        palette = palettes.get(self._theme_mode, palettes["dark"])
        self.configure(background=palette["page"])
        self.option_add("*Font", ("Segoe UI", self._font_size))
        style = ttk.Style(self)
        try:
            if "clam" in style.theme_names():
                style.theme_use("clam")
        except tk.TclError:
            pass
        style.configure(".", background=palette["surface"], foreground=palette["text"])
        style.configure("TFrame", background=palette["surface"])
        style.configure("TLabel", background=palette["surface"], foreground=palette["text"])
        style.configure("TRadiobutton", background=palette["surface"], foreground=palette["text"])
        style.map("TRadiobutton", background=[("active", palette["active"])], foreground=[("active", palette["accent"])])
        style.configure("TSpinbox", fieldbackground=palette["raised"], foreground=palette["text"], arrowcolor=palette["accent"])
        style.configure("Accent.TLabel", background=palette["surface"], foreground=palette["accent"], font=("Segoe UI Semibold", 11))
        style.configure("TLabelFrame", background=palette["surface"], foreground=palette["accent"], bordercolor=palette["border"])
        style.configure("TLabelFrame.Label", background=palette["surface"], foreground=palette["accent"])
        style.configure("TButton", background=palette["raised"], foreground=palette["text"], bordercolor=palette["border"], padding=(12, 8))
        style.map("TButton", background=[("disabled", palette["active"]), ("pressed", palette["hover"]), ("active", palette["active"])], foreground=[("disabled", palette["muted"]), ("active", palette["accent"])])
        style.configure("Accent.TButton", background=palette["accent"], foreground=palette["ink"], bordercolor=palette["accent"], font=("Segoe UI Semibold", 10))
        style.map("Accent.TButton", background=[("pressed", palette["hover"]), ("active", palette["hover"])], foreground=[("disabled", palette["muted"])])
        style.configure("TEntry", fieldbackground=palette["raised"], foreground=palette["text"], insertcolor=palette["accent"], bordercolor=palette["border"])
        style.configure("TCombobox", fieldbackground=palette["raised"], background=palette["raised"], foreground=palette["text"], arrowcolor=palette["accent"])
        style.map("TCombobox", fieldbackground=[("readonly", palette["raised"])], foreground=[("readonly", palette["text"])])
        style.configure("Treeview", background=palette["surface"], fieldbackground=palette["surface"], foreground=palette["text"], bordercolor=palette["border"], rowheight=28)
        style.configure("Treeview.Heading", background=palette["raised"], foreground=palette["secondary"], relief="flat")
        style.map("Treeview", background=[("selected", palette["selection"])], foreground=[("selected", palette["accent"])])
        style.configure("TNotebook", background=palette["page"], bordercolor=palette["border"])
        style.configure("TNotebook.Tab", background=palette["raised"], foreground=palette["secondary"], padding=(12, 7))
        style.map("TNotebook.Tab", background=[("selected", palette["active"])], foreground=[("selected", palette["accent"])])
        self._palette = palette
        if hasattr(self, "output"):
            self.output.configure(
                background=palette["page"], foreground=palette["text"],
                insertbackground=palette["accent"], selectbackground=palette["selection"],
                selectforeground=palette["text"], highlightbackground=palette["border"],
                highlightcolor=palette["accent"],
                font=("Cascadia Mono", self._font_size),
            )

    def show_preferences(self) -> None:
        window = tk.Toplevel(self)
        window.title("Pytyliki · Настройки рабочего места")
        window.resizable(False, False)
        window.transient(self)
        window.grab_set()
        panel = ttk.Frame(window, padding=18)
        panel.pack(fill="both", expand=True)
        ttk.Label(panel, text="Рабочая среда", style="Accent.TLabel").pack(anchor="w")
        ttk.Label(
            panel,
            text="Выберите спокойную поверхность и плотность текста. Настройки сохраняются локально и не меняют параметры оборудования.",
            wraplength=430,
        ).pack(anchor="w", pady=(4, 14))
        theme = tk.StringVar(value=self._theme_mode)
        ttk.Label(panel, text="Оформление").pack(anchor="w")
        themes = ttk.Frame(panel)
        themes.pack(fill="x", pady=(5, 12))
        ttk.Radiobutton(themes, text="Graphite · матовый тёмный", variable=theme, value="dark").pack(anchor="w", pady=2)
        ttk.Radiobutton(themes, text="Paper · тёплая светлая бумага", variable=theme, value="paper").pack(anchor="w", pady=2)
        font_size = tk.IntVar(value=self._font_size)
        repeats = tk.IntVar(value=self.repeat_count)
        controls = ttk.Frame(panel)
        controls.pack(fill="x", pady=6)
        ttk.Label(controls, text="Размер текста (9–16)").grid(row=0, column=0, sticky="w")
        ttk.Spinbox(controls, from_=9, to=16, textvariable=font_size, width=6).grid(row=0, column=1, sticky="e", padx=(18, 0))
        ttk.Label(controls, text="Повторов измерения (1–20)").grid(row=1, column=0, sticky="w", pady=(10, 0))
        ttk.Spinbox(controls, from_=1, to=20, textvariable=repeats, width=6).grid(row=1, column=1, sticky="e", padx=(18, 0), pady=(10, 0))
        controls.columnconfigure(0, weight=1)
        buttons = ttk.Frame(panel)
        buttons.pack(fill="x", pady=(16, 0))

        def apply() -> None:
            try:
                next_font = int(font_size.get())
                next_repeats = int(repeats.get())
            except (tk.TclError, ValueError):
                messagebox.showerror("Некорректные параметры", "Введите целые значения для размера текста и количества повторов.", parent=window)
                return
            if not 9 <= next_font <= 16 or not 1 <= next_repeats <= 20:
                messagebox.showerror("Пределы настроек", "Размер текста: 9–16. Повторы измерения: 1–20.", parent=window)
                return
            self._theme_mode = theme.get() if theme.get() in {"dark", "paper"} else "dark"
            self._font_size = next_font
            self.repeat_count = next_repeats
            self._ui_preferences = {
                "version": _UI_PREFERENCES_VERSION, "theme": self._theme_mode,
                "font_size": self._font_size, "repeat_count": self.repeat_count,
            }
            self._apply_ivhs_theme()
            if not _save_ui_preferences(self._ui_preferences):
                messagebox.showwarning(
                    "Настройки применены временно",
                    "Система не смогла сохранить настройки на диск. Они действуют только до закрытия приложения.",
                    parent=window,
                )
            self.status.set(f"Preferences · {self._theme_mode} · {self.repeat_count} repeats")
            window.destroy()

        ttk.Button(buttons, text="Отмена", command=window.destroy).pack(side="right")
        ttk.Button(buttons, text="Применить", command=apply, style="Accent.TButton").pack(side="right", padx=(0, 8))

    def _build_ui(self) -> None:
        root = ttk.Frame(self, padding=18)
        root.pack(fill="both", expand=True)
        heading = ttk.Frame(root)
        heading.pack(fill="x")
        ttk.Label(heading, text="PYTYLIKI", style="Title.TLabel").pack(side="left")
        ttk.Label(heading, text="PROCESSOR DIAGNOSTICS / MEASUREMENT", font=("Segoe UI", 9)).pack(
            side="left", padx=(14, 0), pady=(8, 0)
        )
        self.visual = tk.Canvas(
            root, height=82, background="#101010", highlightthickness=1,
            highlightbackground="#4A4A4A", borderwidth=0,
        )
        self.visual.pack(fill="x", pady=(14, 2))
        self.visual.bind("<Configure>", self._draw_processor_map)
        self.after_idle(self._draw_processor_map)
        actions = ttk.Frame(root)
        actions.pack(fill="x", pady=(16, 12))
        self.profile_button = ttk.Button(actions, text="Inspect processor", command=self.inspect_profile, style="Accent.TButton")
        self.profile_button.pack(side="left")
        self.suite_button = ttk.Button(actions, text="Run measurement suite", command=self.run_suite, style="Accent.TButton")
        self.suite_button.pack(side="left", padx=8)
        self.save_button = ttk.Button(actions, text="Save JSON report…", command=self.save_report, state="disabled")
        self.save_button.pack(side="left", padx=8)
        self.status = tk.StringVar(value="Ready · local read-only session")
        ttk.Label(actions, textvariable=self.status).pack(side="right")
        ttk.Label(
            root,
            text="Read-only host inspection. Measurements are evidence for this machine and run, not a universal ranking.",
            wraplength=1000,
        ).pack(anchor="w", pady=(0, 10))
        self.output = ScrolledText(root, wrap="word", font=("Cascadia Mono", 10), undo=False)
        self.output.pack(fill="both", expand=True)
        self.output.configure(relief="flat", highlightthickness=1)
        self._apply_ivhs_theme()
        foot = ttk.Frame(root)
        foot.pack(fill="x", pady=(10, 0))
        ttk.Label(foot, text="No hardware tuning · No driver changes · Bounded workloads").pack(side="left")
        ttk.Button(foot, text="Clear output", command=self.clear_output).pack(side="right")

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

        diagnostic_menu = tk.Menu(menu, tearoff=False, background=PALETTE["surface"], foreground=PALETTE["text"], activebackground=PALETTE["selection"], activeforeground=PALETTE["accent"])
        diagnostic_menu.add_command(label="Снять профиль процессора", command=self.inspect_profile)
        diagnostic_menu.add_command(label="Очистить журнал", command=self.clear_output)
        menu.add_cascade(label="Диагностика", menu=diagnostic_menu)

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

    def _bind_shortcuts(self) -> None:
        self.bind_all("<Control-o>", lambda _event: self.open_report())
        self.bind_all("<Control-Shift-S>", lambda _event: self.save_report())
        self.bind_all("<Control-c>", lambda _event: self.copy_selection())
        self.bind_all("<Control-a>", lambda _event: self.select_all())
        self.bind_all("<F5>", lambda _event: self.inspect_profile())
        self.bind_all("<F6>", lambda _event: self.run_suite())

    # --------------------------------------------------------------- navigation
    def _navigate(self, page: str) -> None:
        if page not in PAGE_META:
            return
        self._active_page = page
        self._render_page()

    def _render_page(self) -> None:
        for child in self.page_container.winfo_children():
            child.destroy()
        self._run_buttons = []
        title, eyebrow, subtitle = PAGE_META[self._active_page]
        self.page_title.configure(text=title)
        self.page_eyebrow.configure(text=eyebrow)
        self.page_subtitle.configure(text=subtitle)
        for page, button in self.nav_buttons.items():
            button.configure(style="NavActive.TButton" if page == self._active_page else "Nav.TButton")

        builders = {
            "overview": self._build_overview,
            "processor": self._build_processor,
            "measurements": self._build_measurements,
            "reports": self._build_reports,
            "console": self._build_console,
            "capabilities": self._build_capabilities,
            "settings": self._build_settings,
        }
        builders[self._active_page]()

    # --------------------------------------------------------------- components
    def _card(self, parent: ttk.Frame, title: str, eyebrow: str | None = None, subtitle: str | None = None) -> ttk.Frame:
        card = ttk.Frame(parent, style="Card.TFrame", padding=18)
        if eyebrow:
            ttk.Label(card, text=eyebrow.upper(), style="CardAccent.TLabel", font=("Cascadia Mono", 8, "bold")).pack(anchor="w")
        ttk.Label(card, text=title, style="CardTitle.TLabel").pack(anchor="w", pady=(5, 0))
        if subtitle:
            subtitle_label = ttk.Label(card, text=subtitle, style="CardMuted.TLabel", wraplength=420, justify="left")
            subtitle_label.pack(anchor="w", pady=(5, 0))
            card.bind("<Configure>", lambda event, label=subtitle_label: label.configure(wraplength=max(170, event.width - 42)), add="+")
        return card

    def _metric_card(self, parent: ttk.Frame, label: str, value: str, detail: str) -> ttk.Frame:
        card = ttk.Frame(parent, style="Card.TFrame", padding=16)
        ttk.Label(card, text=label.upper(), style="CardMuted.TLabel", font=("Segoe UI", 8, "bold")).pack(anchor="w")
        ttk.Label(card, text=value, style="Metric.TLabel").pack(anchor="w", pady=(8, 2))
        ttk.Label(card, text=detail, style="CardMuted.TLabel", wraplength=260).pack(anchor="w")
        return card

    def _key_value(self, parent: ttk.Frame, label: str, value: object, row: int, column: int = 0) -> None:
        block = ttk.Frame(parent, style="Card.TFrame")
        block.grid(row=row, column=column, sticky="ew", padx=(0, 14) if column == 0 else (8, 0), pady=8)
        ttk.Label(block, text=label.upper(), style="CardMuted.TLabel", font=("Segoe UI", 8, "bold")).pack(anchor="w")
        value_label = ttk.Label(block, text=str(value) if value not in (None, "") else "—", style="Card.TLabel", font=("Cascadia Mono", 10, "bold"), wraplength=230)
        value_label.pack(anchor="w", pady=(4, 0))
        block.bind("<Configure>", lambda event, label=value_label: label.configure(wraplength=max(130, event.width - 16)), add="+")

    def _empty_state(self, parent: ttk.Frame, title: str, detail: str, command=None, button_text: str | None = None) -> None:
        frame = ttk.Frame(parent, style="Card.TFrame", padding=24)
        frame.pack(fill="x", pady=(14, 0))
        ttk.Label(frame, text="NO CAPTURED DATA", style="CardAccent.TLabel", font=("Cascadia Mono", 8, "bold")).pack(anchor="w")
        ttk.Label(frame, text=title, style="CardTitle.TLabel", font=("Segoe UI", 15, "bold")).pack(anchor="w", pady=(8, 2))
        ttk.Label(frame, text=detail, style="CardMuted.TLabel", wraplength=760, justify="left").pack(anchor="w")
        if command and button_text:
            button = ttk.Button(frame, text=button_text, style="Accent.TButton", command=command)
            button.pack(anchor="w", pady=(16, 0))
            if command in (self.inspect_profile, self.run_suite):
                self._register_run_button(button)

    # --------------------------------------------------------------- page views
    def _build_overview(self) -> None:
        root = self.page_container
        root.columnconfigure((0, 1, 2), weight=1, uniform="metrics")
        root.rowconfigure(1, weight=1)

        processor_name = str((self._profile_data or {}).get("cpu") or "Не снят")
        profile_detail = str((self._profile_data or {}).get("architecture") or "Профиль ожидает запроса")
        run_count = str((self._suite_data or {}).get("measured_runs") or "—")
        suite_detail = "измеренных запусков" if self._suite_data else "серия ещё не выполнялась"
        report_status = "JSON готов" if self._last_json is not None else "Нет отчёта"
        report_detail = str((self._last_json or {}).get("schema", "Локальная сессия")) if isinstance(self._last_json, dict) else "Ожидание первого результата"

        self._metric_card(root, "Профиль CPU", processor_name, profile_detail).grid(row=0, column=0, sticky="nsew", padx=(0, 10), pady=(0, 16))
        self._metric_card(root, "Серия измерений", run_count, suite_detail).grid(row=0, column=1, sticky="nsew", padx=5, pady=(0, 16))
        self._metric_card(root, "Последний отчёт", report_status, report_detail).grid(row=0, column=2, sticky="nsew", padx=(10, 0), pady=(0, 16))

        left = ttk.Frame(root, style="Workspace.TFrame")
        left.grid(row=1, column=0, columnspan=2, sticky="nsew", padx=(0, 12))
        left.columnconfigure((0, 1), weight=1, uniform="actions")
        profile = self._card(left, "Снять профиль процессора", "01 / READ-ONLY PROBE", "Получить идентификатор CPU, архитектуру, логическую топологию, память и обнаруженные ISA-возможности.")
        profile.grid(row=0, column=0, sticky="nsew", padx=(0, 8), pady=(0, 12))
        profile_button = ttk.Button(profile, text="СНЯТЬ ПРОФИЛЬ  →", style="Accent.TButton", command=self.inspect_profile)
        profile_button.pack(anchor="w", pady=(18, 0))
        self._register_run_button(profile_button)

        suite = self._card(left, "Запустить серию измерений", "02 / BOUNDED WORKLOAD", "Выполнить ограниченные CPU, memory и matrix workloads с прогревом, повторениями, checksum и integrity check.")
        suite.grid(row=0, column=1, sticky="nsew", padx=(8, 0), pady=(0, 12))
        ttk.Label(suite, text=f"ПОВТОРЫ   {self._repeat_var.get()} / {MAX_REPEAT}", style="Mono.TLabel").pack(anchor="w", pady=(14, 0))
        suite_button = ttk.Button(suite, text="ЗАПУСТИТЬ СЕРИЮ  →", style="Accent.TButton", command=self.run_suite)
        suite_button.pack(anchor="w", pady=(10, 0))
        self._register_run_button(suite_button)

        report = self._card(left, "Работа с отчётами", "03 / EVIDENCE", "Открыть JSON / TXT / LOG, проверить структуру, сохранить JSON или скопировать результат.")
        report.grid(row=1, column=0, sticky="nsew", padx=(0, 8), pady=(0, 12))
        ttk.Button(report, text="ОТКРЫТЬ ОТЧЁТ  →", command=self.open_report).pack(anchor="w", pady=(18, 0))

        console = self._card(left, "Журнал сессии", "04 / OUTPUT", "Команды, результат выполнения, stderr и причины завершения остаются доступны в локальном журнале.")
        console.grid(row=1, column=1, sticky="nsew", padx=(8, 0), pady=(0, 12))
        ttk.Button(console, text="ОТКРЫТЬ ЖУРНАЛ  →", command=lambda: self._navigate("console")).pack(anchor="w", pady=(18, 0))

        right = self._card(root, "Контур безопасности", "BOUNDARIES", "Измерения остаются локальными. Workbench не управляет физическим состоянием оборудования.")
        right.grid(row=1, column=2, sticky="nsew", padx=(12, 0))
        for item in ("READ-ONLY PROCESSOR PROFILE", "NO FIRMWARE OR DRIVER WRITES", "NO VOLTAGE / CLOCK CHANGES", "BOUNDED LOCAL WORKLOADS", "NO AUTOMATIC TELEMETRY"):
            ttk.Label(right, text="•  " + item, style="Card.TLabel", font=("Cascadia Mono", 8), wraplength=245).pack(anchor="w", pady=7)
        ttk.Separator(right, orient="horizontal").pack(fill="x", pady=10)
        ttk.Label(right, text="Результат описывает конкретную машину, конфигурацию и запуск — это не универсальный рейтинг.", style="CardMuted.TLabel", wraplength=245, justify="left").pack(anchor="w")

    def _build_processor(self) -> None:
        root = self.page_container
        root.columnconfigure(0, weight=1)
        profile = self._profile_data
        if not profile:
            self._empty_state(root, "Профиль ещё не получен", "Workbench выполнит только read-only сбор сведений. Частоты, напряжение, прошивка, привязка потоков и устройства не изменяются.", self.inspect_profile, "СНЯТЬ ПРОФИЛЬ")
            return

        heading = ttk.Frame(root, style="Workspace.TFrame")
        heading.pack(fill="x", pady=(0, 16))
        ttk.Label(heading, text=str(profile.get("cpu") or "Неизвестная модель CPU"), style="Display.TLabel", font=("Segoe UI", 19, "bold")).pack(anchor="w")
        ttk.Label(heading, text=f"{profile.get('vendor') or 'Vendor не сообщён'}  ·  {profile.get('architecture') or 'Architecture не сообщена'}", style="Muted.TLabel", font=("Cascadia Mono", 9)).pack(anchor="w", pady=(4, 0))

        facts = ttk.Frame(root, style="Workspace.TFrame")
        facts.pack(fill="x")
        facts.columnconfigure((0, 1, 2), weight=1, uniform="facts")
        values = (
            ("ЛОГИЧЕСКИЕ ПРОЦЕССОРЫ", profile.get("logical_processors", "—")),
            ("ФИЗИЧЕСКАЯ ПАМЯТЬ", f"{profile.get('physical_memory_mib')} MiB" if profile.get("physical_memory_mib") is not None else "—"),
            ("ДОСТУПНАЯ ПАМЯТЬ", f"{profile.get('available_memory_mib')} MiB" if profile.get("available_memory_mib") is not None else "—"),
        )
        for index, (label, value) in enumerate(values):
            self._metric_card(facts, label, str(value), "Значение из последнего профиля хоста").grid(row=0, column=index, sticky="nsew", padx=(0 if index == 0 else 7, 0 if index == 2 else 7), pady=(0, 16))

        details = self._card(root, "Идентификаторы процессора", "HOST FACTS")
        details.pack(fill="x", pady=(0, 14))
        detail_grid = ttk.Frame(details, style="Card.TFrame")
        detail_grid.pack(fill="x", pady=(10, 0))
        detail_grid.grid_columnconfigure((0, 1, 2, 3), weight=1, uniform="cpu-details")
        detail_values = (("VENDOR", profile.get("vendor")), ("ARCHITECTURE", profile.get("architecture")), ("FAMILY", profile.get("family")), ("MODEL ID", profile.get("model_id")))
        for index, (label, value) in enumerate(detail_values):
            self._key_value(detail_grid, label, value, 0, index)

        isa_card = self._card(root, "Набор инструкций и возможности", "ISA / DETECTION")
        isa_card.pack(fill="both", expand=True)
        isa = profile.get("isa") if isinstance(profile.get("isa"), dict) else {}
        features = (
            ("SSE2", "sse2"), ("SSE 4.2", "sse4_2"), ("AVX hardware", "avx_hardware"),
            ("OSXSAVE", "osxsave"), ("AVX usable", "avx_usable"), ("AVX2 usable", "avx2_usable"),
            ("AVX-512F usable", "avx512f_usable"), ("AES", "aes"), ("FMA usable", "fma_usable"),
            ("Virtualization", "virtualization"),
        )
        isa_grid = ttk.Frame(isa_card, style="Card.TFrame")
        isa_grid.pack(fill="x", pady=(10, 0))
        isa_grid.columnconfigure((0, 1), weight=1, uniform="isa")
        for index, (label, key) in enumerate(features):
            row, column = divmod(index, 2)
            value = isa.get(key)
            state = "AVAILABLE" if value is True else "NOT AVAILABLE" if value is False else "NOT REPORTED"
            text_color = PALETTE["accent"] if value is True else PALETTE["muted"]
            line = ttk.Frame(isa_grid, style="Card.TFrame")
            line.grid(row=row, column=column, sticky="ew", padx=(0, 16), pady=5)
            ttk.Label(line, text=label, style="Card.TLabel").pack(side="left")
            ttk.Label(line, text=state, style="Card.TLabel", foreground=text_color, font=("Cascadia Mono", 8, "bold")).pack(side="right")

        self._register_run_button(ttk.Button(root, text="ОБНОВИТЬ ПРОФИЛЬ", style="Accent.TButton", command=self.inspect_profile)).pack(anchor="w", pady=(16, 0))

    def _build_measurements(self) -> None:
        root = self.page_container
        root.columnconfigure((0, 1), weight=1, uniform="measurements")
        config = self._card(root, "Конфигурация запуска", "REPEATABILITY")
        config.grid(row=0, column=0, sticky="nsew", padx=(0, 10), pady=(0, 16))
        ttk.Label(config, text="Количество повторов для каждого измерения", style="Card.TLabel").pack(anchor="w", pady=(14, 6))
        row = ttk.Frame(config, style="Card.TFrame")
        row.pack(anchor="w")
        self.repeat_spin = ttk.Spinbox(row, from_=MIN_REPEAT, to=MAX_REPEAT, width=6, textvariable=self._repeat_var, justify="center")
        self.repeat_spin.pack(side="left")
        ttk.Label(row, text=f"  Допустимо: {MIN_REPEAT}–{MAX_REPEAT}", style="CardMuted.TLabel").pack(side="left")
        ttk.Label(config, text="Первый проход — прогрев. Остальные запуски входят в измеренную серию. CLI не публикует процент выполнения — интерфейс не подменяет его выдуманным прогрессом.", style="CardMuted.TLabel", wraplength=470, justify="left").pack(anchor="w", pady=(14, 0))
        ttk.Button(config, text="ПРИМЕНИТЬ ПАРАМЕТР", command=self._apply_repeat).pack(anchor="w", pady=(16, 0))
        run = self._card(root, "Выполнить тестовый пакет", "CPU · MEMORY · MATRIX")
        run.grid(row=0, column=1, sticky="nsew", padx=(10, 0), pady=(0, 16))
        for label, desc in (
            ("INTEGER", "Ограниченная целочисленная нагрузка CPU"),
            ("MEMORY", "Локальный тест памяти с фиксированным объёмом"),
            ("MATRIX", "Численная матричная нагрузка"),
            ("INTEGRITY", "Контроль результата по checksum и integrity flag"),
        ):
            line = ttk.Frame(run, style="Card.TFrame")
            line.pack(fill="x", pady=5)
            ttk.Label(line, text=label, style="CardAccent.TLabel", font=("Cascadia Mono", 8, "bold")).pack(anchor="w")
            ttk.Label(line, text=desc, style="CardMuted.TLabel").pack(anchor="w", pady=(2, 0))
        button = ttk.Button(run, text="ЗАПУСТИТЬ СЕРИЮ  →", style="Accent.TButton", command=self.run_suite)
        button.pack(anchor="w", pady=(15, 0))
        self._register_run_button(button)

        result = self._card(root, "Последняя серия", "MEASURED RESULTS", "Значения отображаются только после получения реального JSON-отчёта от нативного CLI.")
        result.grid(row=1, column=0, columnspan=2, sticky="nsew", pady=(0, 10))
        self._render_suite_table(result)

    def _render_suite_table(self, parent: ttk.Frame) -> None:
        suite = self._suite_data
        if not suite:
            ttk.Label(parent, text="Нет результатов серии. Запустите bounded measurement suite.", style="CardMuted.TLabel").pack(anchor="w", pady=(12, 0))
            return
        summary = ttk.Frame(parent, style="Card.TFrame")
        summary.pack(fill="x", pady=(12, 10))
        ttk.Label(summary, text=f"ИЗМЕРЕННЫХ ЗАПУСКОВ  {suite.get('measured_runs', '—')}     ПРОГРЕВ  {suite.get('warmup_runs', '—')}     REPEAT  {suite.get('repeat', '—')}     INTEGRITY  {'PASS' if suite.get('integrity_ok') is True else 'CHECK'}", style="Mono.TLabel").pack(anchor="w")
        columns = ("run", "integer", "memory", "matrix", "checksum", "integrity")
        table = ttk.Treeview(parent, columns=columns, show="headings", height=min(5, max(2, len(suite.get("measurements", [])))))
        headings = (("run", "RUN"), ("integer", "INTEGER ms"), ("memory", "MEMORY ms"), ("matrix", "MATRIX ms"), ("checksum", "CHECKSUM"), ("integrity", "INTEGRITY"))
        for column, heading in headings:
            table.heading(column, text=heading)
            table.column(column, width=130 if column != "checksum" else 190, anchor="w")
        for run in suite.get("measurements", []) if isinstance(suite.get("measurements"), list) else []:
            table.insert("", "end", values=(run.get("run", "—"), run.get("integer_ms", "—"), run.get("memory_ms", "—"), run.get("matrix_ms", "—"), run.get("checksum", "—"), "PASS" if run.get("integrity_ok") is True else "CHECK"))
        table.pack(fill="x", pady=(0, 2))

    def _build_reports(self) -> None:
        root = self.page_container
        root.columnconfigure(0, weight=1)
        root.rowconfigure(1, weight=1)
        tools = ttk.Frame(root, style="Workspace.TFrame")
        tools.grid(row=0, column=0, sticky="ew", pady=(0, 14))
        ttk.Button(tools, text="ОТКРЫТЬ JSON / TXT / LOG", style="Accent.TButton", command=self.open_report).pack(side="left")
        self.save_report_button = ttk.Button(tools, text="СОХРАНИТЬ JSON", command=self.save_report, state="normal" if self._last_json is not None else "disabled")
        self.save_report_button.pack(side="left", padx=(8, 0))
        ttk.Button(tools, text="КОПИРОВАТЬ ОТЧЁТ", command=self.copy_report).pack(side="left", padx=(8, 0))

        meta = ttk.Frame(root, style="Card.TFrame", padding=(12, 9))
        meta.grid(row=1, column=0, sticky="nsew")
        meta.rowconfigure(1, weight=1)
        meta.columnconfigure(0, weight=1)
        schema = self._last_json.get("schema", "PLAIN TEXT / NO SCHEMA") if isinstance(self._last_json, dict) else "PLAIN TEXT / NO JSON SCHEMA"
        ttk.Label(meta, text=f"REPORT VIEW  ·  {schema}", style="CardAccent.TLabel", font=("Cascadia Mono", 8, "bold")).grid(row=0, column=0, sticky="w", pady=(0, 8))
        view = ScrolledText(meta, wrap="none", font=("Cascadia Mono", 9), undo=False, relief="flat", borderwidth=0, padx=14, pady=12)
        view.grid(row=1, column=0, sticky="nsew")
        view.configure(background=PALETTE["page"], foreground=PALETTE["secondary"], insertbackground=PALETTE["accent"], selectbackground=PALETTE["selection"], selectforeground=PALETTE["text"], highlightthickness=1, highlightbackground=PALETTE["border"])
        view.insert("1.0", self._report_preview_text)
        view.configure(state="disabled")
        self.report_view = view

    def _build_console(self) -> None:
        root = self.page_container
        root.columnconfigure(0, weight=1)
        root.rowconfigure(1, weight=1)
        toolbar = ttk.Frame(root, style="Workspace.TFrame")
        toolbar.grid(row=0, column=0, sticky="ew", pady=(0, 12))
        ttk.Label(toolbar, text="ЛОКАЛЬНЫЙ ВЫВОД · STDOUT / STDERR / SESSION", style="Eyebrow.TLabel").pack(side="left")
        ttk.Button(toolbar, text="КОПИРОВАТЬ", command=self.copy_selection).pack(side="right", padx=(8, 0))
        ttk.Button(toolbar, text="ВЫДЕЛИТЬ ВСЁ", command=self.select_all).pack(side="right")
        ttk.Button(toolbar, text="ОЧИСТИТЬ ЖУРНАЛ", command=self.clear_output).pack(side="right", padx=(0, 8))
        self.output = ScrolledText(root, wrap="word", font=("Cascadia Mono", 9), undo=False, relief="flat", padx=16, pady=14)
        self.output.grid(row=1, column=0, sticky="nsew")
        self.output.configure(background=PALETTE["page"], foreground=PALETTE["secondary"], insertbackground=PALETTE["accent"], selectbackground=PALETTE["selection"], selectforeground=PALETTE["text"], highlightthickness=1, highlightbackground=PALETTE["border"])
        if self._log_text:
            self.output.insert("1.0", self._log_text)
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
        self._sync_run_buttons()
        self._set_status(f"ВЫПОЛНЕНИЕ · {label.upper()} · НАТИВНЫЙ CLI")
        self._append(f"\n$ {Path(self._cli).name} {' '.join(args)}\n")
        self._navigate_if_needed_for_run(label)

        def worker() -> None:
            try:
                report = embedded.build_project(project_root, cancel_event=cancel_event)
                self._embedded_results.put(("build", report))
            except (embedded.WorkbenchError, OSError) as exc:
                self._embedded_results.put(("build_error", str(exc)))

        threading.Thread(target=worker, name="pytyliki-workbench-cli", daemon=True).start()

    def _navigate_if_needed_for_run(self, label: str) -> None:
        if label == "Processor profile":
            self._navigate("processor")
        else:
            self._navigate("measurements")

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
