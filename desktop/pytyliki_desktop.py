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


def _capability_catalog_path() -> Path | None:
    candidates: list[Path] = []
    bundle_root = getattr(sys, "_MEIPASS", None)
    if bundle_root:
        candidates.append(Path(bundle_root) / "catalogs" / "workbench-capabilities.v1.json")
    source_root = Path(__file__).resolve().parents[1]
    candidates.append(source_root / "catalogs" / "workbench-capabilities.v1.json")
    return next((path for path in candidates if path.is_file()), None)


def _load_capability_catalog() -> dict[str, object]:
    """Load the canonical capability registry; the catalogue is never executable code."""
    path = _capability_catalog_path()
    if path is None:
        raise RuntimeError("catalogs/workbench-capabilities.v1.json is missing from this build")
    try:
        payload = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as exc:
        raise RuntimeError(f"Cannot load the capability catalogue: {exc}") from exc
    if not isinstance(payload, dict) or payload.get("schema") != "pytyliki.integrated-workbench-capabilities.v1":
        raise RuntimeError("Unsupported capability catalogue schema.")
    suites = payload.get("suites")
    capabilities = payload.get("capabilities")
    if not isinstance(suites, list) or not isinstance(capabilities, list):
        raise RuntimeError("The capability catalogue is missing suites or capabilities.")
    suite_ids = {item.get("id") for item in suites if isinstance(item, dict)}
    capability_ids = [item.get("id") for item in capabilities if isinstance(item, dict)]
    if len(suite_ids) != len(suites) or len(capability_ids) != len(capabilities):
        raise RuntimeError("The capability catalogue contains malformed records.")
    if len(capability_ids) != len(set(capability_ids)):
        raise RuntimeError("The capability catalogue contains duplicate capability IDs.")
    for item in capabilities:
        if item.get("suite") not in suite_ids:
            raise RuntimeError(f"Capability {item.get('id')} references an unknown suite.")
        if type(item.get("enabled")) is not bool:
            raise RuntimeError(f"Capability {item.get('id')} has no explicit enabled state.")
        if not isinstance(item.get("maturity"), str):
            raise RuntimeError(f"Capability {item.get('id')} has no maturity state.")
    return payload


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
MIN_REPEAT = 1
DEFAULT_REPEAT = 3
MAX_REPEAT = 10


def _ui_preferences_path() -> Path:
    if os.name == "nt":
        root = Path(os.environ.get("APPDATA", Path.home() / "AppData" / "Roaming"))
    else:
        root = Path(os.environ.get("XDG_CONFIG_HOME", Path.home() / ".config"))
    return root / "Ivan-VHS" / "Pytyliki" / "ui-preferences.json"


def _load_ui_preferences() -> dict[str, object]:
    defaults: dict[str, object] = {"version": _UI_PREFERENCES_VERSION, "theme": "dark", "font_size": 10, "repeat_count": DEFAULT_REPEAT}
    try:
        data = json.loads(_ui_preferences_path().read_text(encoding="utf-8"))
        if not isinstance(data, dict) or data.get("version") != _UI_PREFERENCES_VERSION:
            return defaults
        theme = data.get("theme")
        font_size = data.get("font_size")
        repeat_count = data.get("repeat_count")
        if theme in {"dark", "paper", "studio"}:
            defaults["theme"] = theme
        if isinstance(font_size, int) and not isinstance(font_size, bool) and 9 <= font_size <= 16:
            defaults["font_size"] = font_size
        if isinstance(repeat_count, int) and not isinstance(repeat_count, bool) and MIN_REPEAT <= repeat_count <= MAX_REPEAT:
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
        self.title("Pytyliki Processor Engineering Workbench")
        screen_width = self.winfo_screenwidth()
        screen_height = self.winfo_screenheight()
        target_width = min(
            1600,
            int(screen_width * 0.94),
            int(screen_height * 0.90 * 16 / 9),
        )
        target_width = max(800, target_width)
        target_height = round(target_width * 9 / 16)
        minimum_width = min(960, target_width)
        minimum_height = round(minimum_width * 9 / 16)
        left = max(0, (screen_width - target_width) // 2)
        top = max(0, (screen_height - target_height) // 2)
        self.geometry(f"{target_width}x{target_height}+{left}+{top}")
        self.minsize(minimum_width, minimum_height)
        try:
            self.aspect(16, 9, 16, 9)
        except tk.TclError:
            # Keep the 16:9 launch geometry when the window manager lacks aspect hints.
            pass
        self._ui_preferences = _load_ui_preferences()
        self.repeat_count = int(self._ui_preferences.get("repeat_count", DEFAULT_REPEAT))
        self._font_size = int(self._ui_preferences.get("font_size", 10))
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
            "page": "#040404",
            "surface": "#13505B",
            "raised": "#0D353D",
            "active": "#081C20",
            "ink": "#040404",
            "text": "#D7D9CE",
            "secondary": "#D7D9CE",
            "muted": "#AEB7AD",
            "border": "#0C7489",
            "accent": "#119DA4",
            "hover": "#0C7489",
            "warning": "#F0BE64",
            "selection": "#13505B",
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
        style.configure("TLabelFrame", background=palette["surface"], foreground=palette["accent"], bordercolor=palette["border"])
        style.configure("TLabelFrame.Label", background=palette["surface"], foreground=palette["accent"])
        style.configure("TButton", background=palette["raised"], foreground=palette["text"], bordercolor=palette["border"], padding=(12, 10), focusthickness=2, focuscolor=palette["accent"])
        style.map("TButton", background=[("disabled", palette["active"]), ("pressed", palette["hover"]), ("active", palette["active"])], foreground=[("disabled", palette["muted"]), ("active", palette["accent"])])
        style.configure("Accent.TButton", background=palette["accent"], foreground=palette["ink"], bordercolor=palette["accent"], font=("Segoe UI Semibold", 10), padding=(16, 10), focusthickness=2, focuscolor=palette["text"])
        style.map("Accent.TButton", background=[("pressed", palette["hover"]), ("active", palette["hover"])], foreground=[("disabled", palette["muted"])])
        style.configure("TEntry", fieldbackground=palette["raised"], foreground=palette["text"], insertcolor=palette["accent"], bordercolor=palette["border"])
        style.configure("TCombobox", fieldbackground=palette["raised"], background=palette["raised"], foreground=palette["text"], arrowcolor=palette["accent"])
        style.map("TCombobox", fieldbackground=[("readonly", palette["raised"])], foreground=[("readonly", palette["text"])])
        style.configure("Treeview", background=palette["surface"], fieldbackground=palette["surface"], foreground=palette["text"], bordercolor=palette["border"], rowheight=38)
        style.configure("Treeview.Heading", background=palette["raised"], foreground=palette["secondary"], relief="flat")
        style.map("Treeview", background=[("selected", palette["selection"])], foreground=[("selected", palette["accent"])])
        style.configure("TNotebook", background=palette["page"], bordercolor=palette["border"])
        style.configure("TNotebook.Tab", background=palette["raised"], foreground=palette["secondary"], padding=(14, 9))
        style.map("TNotebook.Tab", background=[("selected", palette["active"])], foreground=[("selected", palette["accent"])])
        style.configure("TSeparator", background=palette["border"])
        apply_concept_tk(self, style, "voxel")
        apply_sovereign_ttk(self, style=style, accent=palette["accent"],
                            accent_secondary=palette.get("accent_secondary", "#78C8B8"))

    def _build_ui(self) -> None:
        root = ttk.Frame(self, padding=14)
        root.pack(fill="both", expand=True)

        heading = ttk.Frame(root)
        heading.pack(fill="x")
        ttk.Label(heading, text="PYTYLIKI", font=("Segoe UI Semibold", 19)).pack(side="left")
        ttk.Label(heading, text="PROCESSOR DIAGNOSTICS / MEASUREMENT", font=("Segoe UI", 9)).pack(
            side="left", padx=(14, 0), pady=(8, 0)
        )
        actions = ttk.Frame(root)
        actions.pack(fill="x", pady=(16, 12))
        self.profile_button = ttk.Button(actions, text="Inspect processor · F5", command=self.inspect_profile, style="Accent.TButton", takefocus=True)
        self.profile_button.pack(side="left")
        self.suite_button = ttk.Button(actions, text="Run measurement suite · Ctrl+F5", command=self.run_suite, style="Accent.TButton", takefocus=True)
        self.suite_button.pack(side="left", padx=8)
        self.save_button = ttk.Button(actions, text="Save JSON report · Ctrl+S", command=self.save_report, state="disabled", takefocus=True)
        self.save_button.pack(side="left", padx=8)
        self.status = tk.StringVar(value="Ready · local scoped-control session")
        ttk.Label(actions, textvariable=self.status).pack(side="right")

        affinity_panel = ttk.LabelFrame(root, text="Scoped CPU control", padding=10)
        affinity_panel.pack(fill="x", pady=(0, 10))
        self.affinity_check = ttk.Checkbutton(
            affinity_panel,
            text="Pin benchmark thread to one allowed logical CPU",
            variable=self._pin_affinity,
            command=self._update_affinity_controls,
            state="disabled",
        )
        self.affinity_check.pack(side="left")
        self.affinity_combo = ttk.Combobox(
            affinity_panel,
            textvariable=self._affinity_choice,
            state="disabled",
            width=22,
        )
        self.affinity_combo.pack(side="left", padx=(12, 10))
        self.affinity_hint = tk.StringVar(
            value="Inspect processor to discover the CPUs allowed by the operating system."
        )
        ttk.Label(affinity_panel, textvariable=self.affinity_hint).pack(side="left", fill="x", expand=True)
        ttk.Label(
            root,
            text="Inspection is read-only. CPU pinning is optional, affects only the benchmark thread, and is restored after the run.",
            wraplength=1000,
        ).pack(anchor="w", pady=(0, 10))
        self.output = ScrolledText(root, wrap="word", font=("Cascadia Mono", 10), undo=False)
        self.output.pack(fill="both", expand=True)
        self.output.configure(background="#0A0A0A", foreground="#FFFFFF", insertbackground="#FFE600", selectbackground="#CCA000", selectforeground="#0A0A0A", relief="flat", highlightthickness=2, highlightbackground="#4A4A4A", highlightcolor="#F7FF00", takefocus=True)
        foot = ttk.Frame(root)
        foot.pack(fill="x", pady=(10, 0))
        ttk.Label(foot, text="No voltage / clock / firmware writes · Thread-scoped CPU placement only").pack(side="left")
        ttk.Button(foot, text="Clear output", command=self.clear_output).pack(side="right")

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

    def _set_affinity_choices(self, profile: object) -> None:
        self._affinity_options.clear()
        if isinstance(profile, dict):
            info = profile.get("thread_affinity", {})
            if isinstance(info, dict) and info.get("supported") is True:
                group = info.get("current_group")
                processors = info.get("allowed_processors", [])
                if isinstance(group, int) and not isinstance(group, bool) and isinstance(processors, list):
                    for processor in processors:
                        if isinstance(processor, int) and not isinstance(processor, bool) and processor >= 0:
                            self._affinity_options[f"Group {group} · CPU {processor}"] = (group, processor)
        choices = list(self._affinity_options)
        self.affinity_combo.configure(values=choices)
        if choices:
            self._affinity_choice.set(choices[0])
        else:
            self._affinity_choice.set("")
            self._pin_affinity.set(False)
        self._update_affinity_controls()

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
                if stdout:
                    try:
                        self._last_json = json.loads(stdout)
                        if label == "Processor profile" and code == 0:
                            profile = self._last_json.get("profile", {}) if isinstance(self._last_json, dict) else {}
                            self._set_affinity_choices(profile)
                        rendered = json.dumps(self._last_json, ensure_ascii=False, indent=2, sort_keys=True)
                    except json.JSONDecodeError:
                        self._last_json = None
                        rendered = stdout
                    self._append_host(rendered + ("" if rendered.endswith("\n") else "\n"))
                if stderr:
                    self._append_host("\n[stderr]\n" + stderr + ("" if stderr.endswith("\n") else "\n"))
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

    def _smoke_commands(self) -> int:
        commands = (
            ("processor profile", ["--profile", "--json"]),
            ("bounded measurement suite", ["--suite", "--repeat", "3", "--json"]),
        )
        for label, arguments in commands:
            try:
                completed = subprocess.run(
                    [self._cli, *arguments], capture_output=True,
                    text=True, encoding="utf-8", errors="replace",
                    timeout=120, check=False, shell=False,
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
            if label == "processor profile" and not report.get("profile", {}).get("architecture"):
                print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: processor architecture is missing", file=sys.stderr)
                return 1
            if label == "bounded measurement suite":
                suite = report.get("suite", {})
                if suite.get("measured_runs") != 3 or suite.get("integrity_ok") is not True:
                    print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: suite integrity contract failed", file=sys.stderr)
                    return 1
        print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE:PASS")
        return 0


def re_slug(value: str) -> str:
    slug = "".join(ch.lower() if ch.isalnum() else "-" for ch in value).strip("-")
    while "--" in slug:
        slug = slug.replace("--", "-")
    return slug[:64] or "embedded-project"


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

    profile = profile_report.get("profile", {}) if isinstance(profile_report, dict) else {}
    affinity = profile.get("thread_affinity", {}) if isinstance(profile, dict) else {}
    allowed = affinity.get("allowed_processors", []) if isinstance(affinity, dict) else []
    group = affinity.get("current_group", 0) if isinstance(affinity, dict) else 0
    if isinstance(affinity, dict) and affinity.get("supported") is True and isinstance(allowed, list) and allowed:
        processor = allowed[0]
        if not isinstance(group, int) or isinstance(group, bool) or not isinstance(processor, int) or isinstance(processor, bool):
            print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: malformed affinity profile", file=sys.stderr)
            return 1
        try:
            pinned = subprocess.run(
                [cli, "--suite", "--repeat", "1", "--affinity-group", str(group),
                 "--affinity-cpu", str(processor), "--json"],
                capture_output=True, text=True, encoding="utf-8", errors="replace",
                timeout=120, check=False, shell=False,
            )
        except (OSError, subprocess.TimeoutExpired) as exc:
            print(f"PYTYLIKI_DESKTOP_PACKAGE_SMOKE: scoped affinity: {exc}", file=sys.stderr)
            return 1
        if pinned.returncode != 0:
            print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: pinned suite failed: " + pinned.stderr[-2000:], file=sys.stderr)
            return 1
        try:
            pinned_report = json.loads(pinned.stdout)
        except json.JSONDecodeError as exc:
            print(f"PYTYLIKI_DESKTOP_PACKAGE_SMOKE: pinned suite returned invalid JSON: {exc}", file=sys.stderr)
            return 1
        state = pinned_report.get("suite", {}).get("thread_affinity", {})
        if state.get("applied") is not True or state.get("restored") is not True:
            print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: affinity apply/restore contract failed", file=sys.stderr)
            return 1

    print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE:PASS")
    return 0


if __name__ == "__main__":
    if "--smoke-test" in sys.argv:
        raise SystemExit(run_package_smoke_test())
    PytylikiWorkbench().mainloop()
