"""Pytyliki desktop workbench backed by the verified native CLI.

Optional CPU placement is limited to the benchmark thread and restored by the
native affinity lease before a successful result is returned.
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


def _candidate_cli_paths() -> list[Path]:
    candidates: list[Path] = []
    executable_names = (
        "pytyliki-workbench-cli.exe", "pytyliki-workbench-cli",
        "pytyliki.exe", "pytyliki",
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
    return shutil.which("pytyliki-workbench-cli")


def _fallback_workspace_layout(viewport_width: int) -> dict[str, object]:
    """Keep the desktop usable when an older or missing CLI has no layout command."""
    if viewport_width >= 1000:
        navigation = {"visible": True, "width": 224}
        inspector = {"visible": True, "width": 256}
    elif viewport_width >= 708:
        navigation = {"visible": True, "width": 188}
        inspector = {"visible": False, "width": 0}
    elif viewport_width >= 520:
        navigation = {"visible": False, "width": 0}
        inspector = {"visible": False, "width": 0}
    else:
        raise ValueError("Workspace viewport must be at least 520 pixels.")
    return {
        "schema": "pytyliki.workspace-layout.v1",
        "viewport_width": viewport_width,
        "navigation": navigation,
        "workspace": {
            "width": viewport_width - int(navigation["width"]) - int(inspector["width"])
        },
        "inspector": inspector,
    }


def validate_workspace_layout(payload: object, viewport_width: int) -> dict[str, object]:
    """Validate the native C11 planner response before it affects widget layout."""
    if not isinstance(payload, dict) or payload.get("schema") != "pytyliki.workspace-layout.v1":
        raise ValueError("Unsupported native workspace layout schema.")
    if payload.get("viewport_width") != viewport_width:
        raise ValueError("Native workspace layout returned a different viewport width.")

    for panel_name in ("navigation", "inspector"):
        panel = payload.get(panel_name)
        if not isinstance(panel, dict):
            raise ValueError(f"Missing workspace panel: {panel_name}.")
        visible = panel.get("visible")
        width = panel.get("width")
        if type(visible) is not bool or not isinstance(width, int) or isinstance(width, bool):
            raise ValueError(f"Invalid geometry for workspace panel: {panel_name}.")
        if width < 0 or (not visible and width != 0) or (visible and width == 0):
            raise ValueError(f"Inconsistent visibility and width for {panel_name}.")

    workspace = payload.get("workspace")
    if not isinstance(workspace, dict):
        raise ValueError("Missing central workspace geometry.")
    workspace_width = workspace.get("width")
    if not isinstance(workspace_width, int) or isinstance(workspace_width, bool) or workspace_width < 520:
        raise ValueError("Central workspace must remain at least 520 pixels wide.")
    used_width = (
        int(payload["navigation"]["width"])
        + workspace_width
        + int(payload["inspector"]["width"])
    )
    if used_width > viewport_width:
        raise ValueError("Native panel geometry exceeds the viewport.")
    return payload


def load_workspace_layout(cli: str | None, viewport_width: int = 1280) -> dict[str, object]:
    """Ask the native C11 workbench CLI for panel geometry, with a safe UI fallback."""
    fallback = _fallback_workspace_layout(viewport_width)
    if not cli:
        return fallback
    try:
        completed = subprocess.run(
            [cli, "--shell-layout", "--width", str(viewport_width)],
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            timeout=4,
            check=False,
            shell=False,
        )
        if completed.returncode != 0:
            return fallback
        return validate_workspace_layout(json.loads(completed.stdout), viewport_width)
    except (OSError, subprocess.TimeoutExpired, json.JSONDecodeError, TypeError, ValueError):
        return fallback


class PytylikiWorkbench(tk.Tk):
    """Single-window workbench with seven in-window work areas."""

    def __init__(self) -> None:
        _set_windows_dpi_awareness()
        super().__init__()
        self.title("Pytyliki Workbench")
        self.geometry("1280x820")
        self.minsize(820, 560)
        _fit_window_16_9(self)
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
        self._affinity_options: dict[str, tuple[int, int]] = {}
        self._pin_affinity = tk.BooleanVar(self, value=False)
        self._affinity_choice = tk.StringVar(self, value="")
        self._build_ui()
        self._apply_theme()
        self.after(100, self._poll_results)

        if not self._cli:
            self._append_host(
                "Native diagnostics CLI not found. Embedded C project management and external "
                "toolchain builds remain available. Build the native CMake workbench target "
                "to enable host processor inspection and benchmarks.\n"
            )
            self.status.set("CLI НЕ НАЙДЕН · просмотр доступен, запуск отключён")

    def _apply_ivhs_theme(self) -> None:
        """Apply the shared black / white / signal-yellow shell to every work area."""
        palette = {
            "page": "#FCFBF7", "surface": "#FFFFFF", "raised": "#F2F2F0",
            "active": "#FFF9B0", "ink": "#0A0A0A", "text": "#0A0A0A",
            "secondary": "#2E2E2E", "muted": "#4A4A4A", "border": "#D4D4D4",
            "accent": "#FFE600", "hover": "#E09F00", "warning": "#FFC400",
            "selection": "#FFF9B0",
        }
        self._palette = palette
        self.configure(background=palette["page"])
        self.option_add("*Font", ("Segoe UI", self._font_size))
        self.option_add("*Text.background", palette["surface"])
        self.option_add("*Text.foreground", palette["text"])
        self.option_add("*Text.insertBackground", palette["accent"])
        self.option_add("*Text.selectBackground", palette["selection"])
        self.option_add("*Text.selectForeground", palette["text"])
        self.option_add("*Listbox.background", palette["surface"])
        self.option_add("*Listbox.foreground", palette["text"])
        self.option_add("*Listbox.selectBackground", palette["selection"])
        self.option_add("*Listbox.selectForeground", palette["text"])

        style = ttk.Style(self)
        try:
            if "clam" in style.theme_names():
                style.theme_use("clam")
        except tk.TclError:
            pass

        # Apply the shared component baseline first; product tokens below win
        # when a native widget needs the Pytyliki engineering hierarchy.
        apply_concept_tk(self, style, "chronos")

        style.configure(".", background=palette["surface"], foreground=palette["text"])
        style.configure("TFrame", background=palette["surface"])
        style.configure("Pane.TFrame", background=palette["surface"],
                        borderwidth=1, relief="solid")
        style.configure("Card.TFrame", background=palette["raised"],
                        borderwidth=1, relief="solid")
        style.configure("TLabel", background=palette["surface"], foreground=palette["text"])
        style.configure("TLabelFrame", background=palette["surface"], foreground=palette["ink"], bordercolor=palette["border"])
        style.configure("TLabelFrame.Label", background=palette["surface"], foreground=palette["ink"])
        style.configure("TButton", background=palette["raised"], foreground=palette["ink"], bordercolor=palette["border"], padding=(14, 15), focusthickness=3, focuscolor=palette["ink"])
        style.map("TButton", background=[("disabled", palette["active"]), ("pressed", palette["hover"]), ("active", palette["active"])], foreground=[("disabled", palette["muted"]), ("active", palette["ink"])])
        style.configure("Accent.TButton", background=palette["accent"], foreground=palette["ink"], bordercolor=palette["accent"], font=("Segoe UI Semibold", 10))
        style.map("Accent.TButton", background=[("pressed", palette["hover"]), ("active", palette["hover"])], foreground=[("disabled", palette["muted"])])
        style.configure("TEntry", fieldbackground=palette["surface"], foreground=palette["text"], insertcolor=palette["accent"], bordercolor=palette["border"])
        style.configure("TCombobox", fieldbackground=palette["surface"], background=palette["surface"], foreground=palette["text"], arrowcolor=palette["ink"], padding=(10, 12))
        style.map("TCombobox", fieldbackground=[("readonly", palette["surface"])], foreground=[("readonly", palette["text"])])
        style.configure("Treeview", background=palette["surface"], fieldbackground=palette["surface"], foreground=palette["text"], bordercolor=palette["border"], rowheight=40)
        style.configure("Treeview.Heading", background=palette["raised"], foreground=palette["secondary"], relief="flat")
        style.map("Treeview", background=[("selected", palette["selection"])], foreground=[("selected", palette["ink"])])
        style.configure("TNotebook", background=palette["page"], bordercolor=palette["border"])
        style.configure("TNotebook.Tab", background=palette["raised"], foreground=palette["secondary"], padding=(12, 13))
        style.map("TNotebook.Tab", background=[("selected", palette["active"])], foreground=[("selected", palette["ink"])])

    def _build_ui(self) -> None:
        root = ttk.Frame(self, padding=16)
        root.pack(fill="both", expand=True)

        heading = ttk.Frame(root)
        heading.pack(fill="x")
        ttk.Label(heading, text="PYTYLIKI", font=("Segoe UI Semibold", 20)).pack(side="left")
        ttk.Label(heading, text="PROCESSOR SYSTEMS / NATIVE WORKBENCH", font=("Segoe UI", 9)).pack(
            side="left", padx=(14, 0), pady=(9, 0)
        )
        self.status = tk.StringVar(value="Ready · local read-only session")
        ttk.Label(heading, textvariable=self.status).pack(side="right", pady=(8, 0))

        actions = ttk.Frame(root)
        actions.pack(fill="x", pady=(12, 10))
        self.profile_button = ttk.Button(
            actions, text="Inspect processor", command=self.inspect_profile, style="Accent.TButton"
        )
        self.profile_button.pack(side="left")
        self.suite_button = ttk.Button(
            actions, text="Run measurement suite", command=self.run_suite, style="Accent.TButton"
        )
        self.suite_button.pack(side="left", padx=8)
        self.save_button = ttk.Button(
            actions, text="Save JSON report…", command=self.save_report, state="disabled"
        )
        self.save_button.pack(side="left", padx=8)

        shell = ttk.Panedwindow(root, orient="horizontal")
        shell.pack(fill="both", expand=True, pady=(0, 10))
        self._shell_panes = shell
        self._shell_navigation = None
        self._shell_inspector = None
        self._shell_navigation_visible = False
        self._shell_inspector_visible = False

        navigation = ttk.Frame(shell, width=int(self._shell_layout["navigation"]["width"]))
        if self._shell_layout["navigation"]["visible"]:
            shell.add(navigation, weight=1)
            self._shell_navigation_visible = True
        self._shell_navigation = navigation
        ttk.Label(navigation, text="NAVIGATION", font=("Segoe UI Semibold", 9)).pack(
            anchor="w", padx=8, pady=(8, 6)
        )
        ttk.Button(navigation, text="Processor profile", command=self.inspect_profile).pack(
            fill="x", padx=6, pady=3
        )
        ttk.Button(navigation, text="Measurement suite", command=self.run_suite).pack(
            fill="x", padx=6, pady=3
        )
        ttk.Button(navigation, text="Open report…", command=self.open_report).pack(
            fill="x", padx=6, pady=3
        )
        ttk.Button(navigation, text="Measurement settings…", command=self.configure_measurements).pack(
            fill="x", padx=6, pady=3
        )
        ttk.Separator(navigation).pack(fill="x", padx=6, pady=(12, 5))
        ttk.Label(
            navigation,
            text="READ-ONLY\nCPU · MEMORY · ISA\nBOUNDED WORKLOADS",
            justify="left",
        ).pack(anchor="w", padx=8, pady=5)

        workspace = ttk.Frame(shell)
        shell.add(workspace, weight=5)
        ttk.Label(
            workspace,
            text="Host inspection is read-only. Measurements describe this machine and this run.",
            wraplength=760,
        ).pack(anchor="w", pady=(5, 9))
        self.output = ScrolledText(workspace, wrap="word", font=("Cascadia Mono", 10), undo=False)
        self.output.pack(fill="both", expand=True)
        self.output.configure(
            background="#0A0A0A",
            foreground="#FFFFFF",
            insertbackground="#FFE600",
            selectbackground="#CCA000",
            selectforeground="#0A0A0A",
            relief="flat",
            highlightthickness=1,
            highlightbackground="#4A4A4A",
            highlightcolor="#F7FF00",
        )

        self.inspector_cli = tk.StringVar(value="Available" if self._cli else "Not found")
        self.inspector_mode = tk.StringVar(value="Local · read-only")
        self.inspector_repeat = tk.StringVar(value=str(self.repeat_count))
        self.inspector_operation = tk.StringVar(value=self._last_operation)
        self.inspector_report = tk.StringVar(value=self._last_report)
        inspector = ttk.Frame(shell, width=int(self._shell_layout["inspector"]["width"]))
        if self._shell_layout["inspector"]["visible"]:
            shell.add(inspector, weight=1)
            self._shell_inspector_visible = True
        self._shell_inspector = inspector
        if self._shell_layout["inspector"]["visible"]:
            ttk.Label(inspector, text="INSPECTOR", font=("Segoe UI Semibold", 9)).pack(
                anchor="w", padx=8, pady=(8, 6)
            )
            inspector_body = ttk.Frame(inspector, padding=(10, 4))
            inspector_body.pack(fill="both", expand=True)
            for label, variable in (
                ("NATIVE CLI", self.inspector_cli),
                ("EXECUTION POLICY", self.inspector_mode),
                ("REPEAT COUNT", self.inspector_repeat),
                ("LAST OPERATION", self.inspector_operation),
                ("REPORT", self.inspector_report),
            ):
                ttk.Label(inspector_body, text=label, foreground="#FFE600").pack(
                    anchor="w", pady=(10, 2)
                )
                ttk.Label(inspector_body, textvariable=variable, wraplength=220, justify="left").pack(
                    anchor="w", fill="x"
                )
            ttk.Separator(inspector_body).pack(fill="x", pady=14)
            ttk.Label(
                inspector_body,
                text="No firmware tuning\nNo driver changes\nNo clock or voltage writes",
                wraplength=220,
                justify="left",
            ).pack(anchor="w")

        foot = ttk.Frame(root)
        foot.pack(fill="x")
        ttk.Label(foot, text="No hardware tuning · No driver changes · Bounded workloads").pack(side="left")
        ttk.Button(foot, text="Clear output", command=self.clear_output).pack(side="right")
        shell.bind("<Configure>", self._on_shell_resize, add="+")

    def _on_shell_resize(self, event: tk.Event) -> None:
        """Collapse the inspector first, then navigation, while preserving the work area."""
        if event.widget is not self._shell_panes:
            return
        width = int(getattr(event, "width", 0))
        try:
            layout = _fallback_workspace_layout(width)
        except ValueError:
            return

        show_navigation = bool(layout["navigation"]["visible"])
        show_inspector = bool(layout["inspector"]["visible"])
        shell = self._shell_panes
        self._shell_navigation.configure(width=int(layout["navigation"]["width"]))
        self._shell_inspector.configure(width=int(layout["inspector"]["width"]))

        if self._shell_navigation_visible and not show_navigation:
            shell.forget(self._shell_navigation)
            self._shell_navigation_visible = False
        elif show_navigation and not self._shell_navigation_visible:
            shell.insert(0, self._shell_navigation, weight=1)
            self._shell_navigation_visible = True

        if self._shell_inspector_visible and not show_inspector:
            shell.forget(self._shell_inspector)
            self._shell_inspector_visible = False
        elif show_inspector and not self._shell_inspector_visible:
            shell.add(self._shell_inspector, weight=1)
            self._shell_inspector_visible = True

        self._shell_layout = layout

    def _refresh_inspector(self) -> None:
        if not hasattr(self, "inspector_cli"):
            return
        self.inspector_cli.set("Available" if self._cli else "Not found")
        self.inspector_repeat.set(str(self.repeat_count))
        self.inspector_operation.set(self._last_operation)
        self.inspector_report.set(self._last_report)

    def _update_affinity_controls(self) -> None:
        has_targets = bool(self._affinity_options)
        self.affinity_check.configure(state="normal" if has_targets and not self._busy else "disabled")
        enabled = self._pin_affinity.get() and has_targets and not self._busy
        self.affinity_combo.configure(state="readonly" if enabled else "disabled")
        if not has_targets:
            self.affinity_hint.set("Inspect processor to discover the CPUs allowed by the operating system.")
        elif self._pin_affinity.get():
            self.affinity_hint.set("Pinned for this bounded run only; previous thread affinity is restored.")
        else:
            self.affinity_hint.set("Choose only from the current thread's OS-permitted CPU set.")

        file_menu = tk.Menu(menu, tearoff=False)
        file_menu.add_command(label="Открыть отчёт…", command=self.open_report, accelerator="Ctrl+O")
        file_menu.add_command(label="Сохранить отчёт JSON…", command=self.save_report, accelerator="Ctrl+Shift+S")
        file_menu.add_separator()
        file_menu.add_command(label="Выход", command=self.destroy)
        menu.add_cascade(label="Файл", menu=file_menu)

        edit_menu = tk.Menu(menu, tearoff=False)
        edit_menu.add_command(
            label="Копировать выделенное",
            command=lambda: self.output.event_generate("<<Copy>>"),
            accelerator="Ctrl+C",
        )
        edit_menu.add_command(
            label="Выделить всё",
            command=lambda: self.output.tag_add("sel", "1.0", "end-1c"),
            accelerator="Ctrl+A",
        )
        menu.add_cascade(label="Изменить", menu=edit_menu)

        view_menu = tk.Menu(menu, tearoff=False)
        view_menu.add_command(label="Перейти к последним результатам", command=self._show_latest_output)
        view_menu.add_command(label="Фокус на журнале", command=self.output.focus_set)
        menu.add_cascade(label="Вид и навигация", menu=view_menu)

        process_menu = tk.Menu(menu, tearoff=False)
        process_menu.add_command(
            label="Запустить серию измерений",
            command=self.run_suite,
        )
        menu.add_cascade(label="Процесс и выполнение", menu=process_menu)

        diagnostics_menu = tk.Menu(menu, tearoff=False)
        diagnostics_menu.add_command(
            label="Снять профиль процессора",
            command=self.inspect_profile,
        )
        diagnostics_menu.add_command(label="Очистить журнал", command=self.clear_output)
        menu.add_cascade(label="Диагностика и анализ", menu=diagnostics_menu)

        object_menu = tk.Menu(menu, tearoff=False)
        object_menu.add_command(
            label="Количество повторов измерения…",
            command=self.configure_measurements,
        )
        menu.add_cascade(label="Параметры объекта", menu=object_menu)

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

        self.configure(menu=menu)

    def _show_latest_output(self) -> None:
        self.output.see("end")
        self.output.focus_set()

    def configure_measurements(self) -> None:
        value = simpledialog.askinteger(
            "Параметры измерений",
            "Количество повторов для каждого замера (1–20):",
            parent=self,
            initialvalue=self.repeat_count,
            minvalue=1,
            maxvalue=20,
        )
        if value is None:
            return
        self.repeat_count = value
        self.status.set(f"Measurement repetitions: {self.repeat_count}")
        self._refresh_inspector()

    def open_report(self) -> None:
        source = filedialog.askopenfilename(
            title="Open a Pytyliki report",
            filetypes=(("JSON and text reports", "*.json *.txt *.log"), ("All files", "*.*")),
        )
        if not source:
            return
        try:
            raw = Path(source).read_text(encoding="utf-8")
        except OSError as exc:
            messagebox.showerror("Cannot open report", str(exc), parent=self)
            return
        try:
            self._last_json = json.loads(raw)
            rendered = json.dumps(self._last_json, ensure_ascii=False, indent=2, sort_keys=True)
            self.save_button.configure(state="normal")
        except json.JSONDecodeError:
            self._last_json = None
            rendered = raw
            self.save_button.configure(state="disabled")
        self.output.delete("1.0", "end")
        self.output.insert("1.0", rendered)
        self.status.set(f"Opened {Path(source).name}")
        self._last_report = Path(source).name
        self._last_operation = "Report opened"
        self._refresh_inspector()

    def _append(self, value: str) -> None:
        self.output.configure(state="normal")
        self.output.insert("end", value)
        self.output.see("end")

    def clear_output(self) -> None:
        self.output.delete("1.0", "end")
        self._last_json = None
        self.save_button.configure(state="disabled")

    def _run(self, label: str, args: list[str], timeout: int) -> None:
        if self._busy:
            return
        if not self._cli:
            messagebox.showerror("Pytyliki CLI unavailable", "Build or locate the pytyliki executable first.")
            return
        self._busy = True
        self.profile_button.configure(state="disabled")
        self.suite_button.configure(state="disabled")
        self.save_button.configure(state="disabled")
        self._update_affinity_controls()
        self.status.set(f"Running {label.lower()}…")
        self._last_operation = f"Running {label}"
        self._refresh_inspector()
        self._append(f"\n$ pytyliki {' '.join(args)}\n")

        def worker() -> None:
            try:
                report = embedded.build_project(project_root, cancel_event=cancel_event)
                self._embedded_results.put(("build", report))
            except (embedded.WorkbenchError, OSError) as exc:
                self._embedded_results.put(("build_error", str(exc)))

        threading.Thread(target=worker, name="pytyliki-embedded-build", daemon=True).start()

    def cancel_build(self) -> None:
        if self._build_cancel:
            self._build_cancel.set()
            self.status.set("Build cancellation requested…")

    def _handle_build_report(self, report: dict) -> None:
        self._build_busy = False
        self.cancel_button.configure(state="disabled")
        self._build_report = report
        self._append_build(json.dumps(report, ensure_ascii=False, indent=2) + "\n")
        self._render_memory(report.get("memory", {}))
        self._refresh_project_state()
        self.tabs.select(1)
        self.status.set("Build completed" if report.get("success") else "Build failed · see diagnostics")
        if report.get("success"):
            self._append_build("\nBUILD SUCCESS · artifact and command evidence recorded\n")
        else:
            self._append_build("\nBUILD FAILED · no successful artifact is claimed\n")

    def _render_memory(self, memory: dict) -> None:
        self.memory_tree.delete(*self.memory_tree.get_children())
        regions = memory.get("regions", [])
        for region in regions:
            self.memory_tree.insert(
                "", "end",
                values=(
                    region["name"],
                    f"{region['used_bytes']:,}",
                    f"{region['capacity_bytes']:,}",
                    f"{region['usage_percent']:.2f}%",
                    ("N/A" if not region.get("accounted") else ("FITS" if region["fits"] else "OVERFLOW")),
                ),
            )
        if memory.get("status") in ("analyzed", "partial"):
            if memory.get("status") == "partial":
                summary = "Memory accounting is incomplete; one or more output sections are not assigned to a region."
            else:
                summary = (
                    "All configured regions fit."
                    if memory.get("all_regions_fit")
                    else "A region overflowed or one or more mapped sections fall outside their declared address range."
                )
            unmapped = memory.get("unmapped_sections", [])
            misplaced = sum(len(region.get("misplaced_sections", [])) for region in regions)
            if unmapped:
                summary += f" Unmapped output sections: {len(unmapped)}."
            if misplaced:
                summary += f" Sections outside declared region ranges: {misplaced}."
            self.memory_summary.set(summary + " Inspect the build report for section addresses.")
        elif memory.get("status") == "map_unavailable":
            self.memory_summary.set("Link succeeded, but the selected toolchain did not produce a linker map. Memory usage is unknown.")
        elif memory.get("status") == "map_unrecognized":
            self.memory_summary.set("Link succeeded, but the linker map contained no recognized GNU output-section rows. Memory usage is unknown.")
        elif memory.get("status") == "analysis_error":
            self.memory_summary.set("Link succeeded, but linker map analysis failed: " + str(memory.get("error", "unknown parser error")))
        else:
            self.memory_summary.set("No memory budget is configured for this target profile.")

    def inspect_profile(self) -> None:
        self._run_host("Processor profile", ["--profile", "--json"], 30)

    def run_suite(self) -> None:
        arguments = ["--suite", "--repeat", "3"]
        if self._pin_affinity.get():
            selected = self._affinity_options.get(self._affinity_choice.get())
            if selected is None:
                messagebox.showwarning("CPU target unavailable", "Inspect the processor and choose an allowed logical CPU.")
                return
            group, processor = selected
            approved = messagebox.askyesno(
                "Apply scoped CPU affinity?",
                f"Limit only the benchmark thread to logical CPU {processor} in group {group}?\n\n"
                "Its previous affinity will be restored when the measurement finishes. "
                "No clock, voltage, firmware or device setting will be changed.",
            )
            if not approved:
                return
            arguments.extend(["--affinity-group", str(group), "--affinity-cpu", str(processor)])
        arguments.append("--json")
        self._run("Bounded measurement suite", arguments, 180)

    def _poll_results(self) -> None:
        try:
            while True:
                label, code, stdout, stderr = self._results.get_nowait()
                self._busy = False
                self.profile_button.configure(state="normal")
                self.suite_button.configure(state="normal")
                self._update_affinity_controls()
                self.status.set(f"{label}: {'complete' if code == 0 else f'exit {code}'}")
                self._last_operation = f"{label}: {'complete' if code == 0 else f'exit {code}'}"
                if stdout:
                    try:
                        self._last_json = json.loads(stdout)
                        if label == "Processor profile" and code == 0:
                            profile = self._last_json.get("profile", {}) if isinstance(self._last_json, dict) else {}
                            self._set_affinity_choices(profile)
                        rendered = json.dumps(self._last_json, ensure_ascii=False, indent=2, sort_keys=True)
                        valid_report = (
                            isinstance(self._last_json, dict)
                            and self._last_json.get("schema") == "pytyliki.report.v1"
                            and self._last_json.get("ok") is not False
                        )
                        self.save_button.configure(state="normal" if valid_report else "disabled")
                    except json.JSONDecodeError:
                        self._last_json = None
                        rendered = stdout
                    self._append_host(rendered + ("" if rendered.endswith("\n") else "\n"))
                if stderr:
                    self._append("\n[stderr]\n" + stderr + ("" if stderr.endswith("\n") else "\n"))
                if self._last_json is not None:
                    self._last_report = "JSON report available"
                self._refresh_inspector()
                if code != 0:
                    messagebox.showwarning("Host operation did not complete", f"{label} exited with code {code}. See Host processor tab.")
        except queue.Empty:
            pass
        try:
            while True:
                kind, payload = self._embedded_results.get_nowait()
                if kind == "build":
                    self._handle_build_report(payload)  # type: ignore[arg-type]
                elif kind == "build_error":
                    self._build_busy = False
                    self.cancel_button.configure(state="disabled")
                    self._append_build(f"\nBUILD ERROR\n{payload}\n")
                    self._refresh_project_state()
                    self.status.set("Build could not start")
                    messagebox.showerror("Embedded C build failed", str(payload))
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
        self.status.set(f"Saved {Path(target).name}")
        self._last_report = Path(target).name
        self._last_operation = "Report saved"
        self._refresh_inspector()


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
        ("bounded measurement suite", ["--suite", "--repeat", "3", "--json"]),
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
            print(
                f"PYTYLIKI_DESKTOP_PACKAGE_SMOKE: {label} exited {completed.returncode}: "
                f"{completed.stderr[-2000:]}",
                file=sys.stderr,
            )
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
            if suite.get("measured_runs") != 3 or suite.get("integrity_ok") is not True:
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
