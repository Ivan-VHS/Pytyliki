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
import threading
import tkinter as tk
from tkinter import filedialog, messagebox, simpledialog, ttk
from tkinter.scrolledtext import ScrolledText


def _candidate_cli_paths() -> list[Path]:
    candidates: list[Path] = []
    executable_names = ("pytyliki-workbench-cli.exe", "pytyliki-workbench-cli", "pytyliki.exe", "pytyliki")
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
    return shutil.which("pytyliki")


def _fit_window_16_9(window: tk.Tk) -> None:
    """Center a 16:9 workspace inside the monitor work area, not behind the taskbar."""
    window.update_idletasks()
    left = top = 0
    screen_width = max(640, int(window.winfo_screenwidth()))
    screen_height = max(480, int(window.winfo_screenheight()))
    work_width, work_height = screen_width, screen_height

    if os.name == "nt":
        class _Rect(ctypes.Structure):
            _fields_ = [
                ("left", ctypes.c_long), ("top", ctypes.c_long),
                ("right", ctypes.c_long), ("bottom", ctypes.c_long),
            ]

        rect = _Rect()
        try:
            get_work_area = ctypes.windll.user32.SystemParametersInfoW
            if get_work_area(0x0030, 0, ctypes.byref(rect), 0):
                left, top = int(rect.left), int(rect.top)
                work_width = max(640, int(rect.right - rect.left))
                work_height = max(480, int(rect.bottom - rect.top))
        except (AttributeError, OSError, TypeError):
            pass

    max_width = min(int(work_width * 0.94), 2560)
    max_height = min(int(work_height * 0.92), 1440)
    # Choose whole 16:9 units so the initial geometry has no rounding drift.
    units = max(40, min(max_width // 16, max_height // 9))
    width, height = 16 * units, 9 * units
    x = left + max(0, (work_width - width) // 2)
    y = top + max(0, (work_height - height) // 2)
    window.geometry(f"{width}x{height}+{x}+{y}")


def _set_windows_dpi_awareness() -> None:
    """Use per-monitor-v2 DPI awareness before Tk creates native windows."""
    if os.name != "nt":
        return
    try:
        setter = getattr(ctypes.windll.user32, "SetProcessDpiAwarenessContext", None)
        if setter is not None and setter(ctypes.c_void_p(-4)):
            return
        shcore = getattr(ctypes, "windll", None)
        if shcore is not None:
            try:
                shcore.shcore.SetProcessDpiAwareness(2)
                return
            except (AttributeError, OSError):
                pass
        ctypes.windll.user32.SetProcessDPIAware()
    except (AttributeError, OSError):
        return


class PytylikiWorkbench(tk.Tk):
    def __init__(self) -> None:
        _set_windows_dpi_awareness()
        super().__init__()
        self.title("Pytyliki Workbench")
        self.minsize(820, 560)
        _fit_window_16_9(self)
        self._apply_ivhs_theme()
        self._cli = find_cli()
        self._results: queue.Queue[tuple[str, int, str, str]] = queue.Queue()
        self._busy = False
        self._last_json: object | None = None
        self._affinity_options: dict[str, tuple[int, int]] = {}
        self._pin_affinity = tk.BooleanVar(self, value=False)
        self._affinity_choice = tk.StringVar(self, value="")
        self._build_ui()
        self._build_menu()
        self.after(100, self._poll_results)
        if not self._cli:
            self._append(
                "Native CLI not found.\n"
                "Build the Pytyliki CMake targets or place pytyliki.exe in a bin folder "
                "beside the workbench. You can also set PYTYLIKI_CLI.\n"
            )

    def _apply_ivhs_theme(self) -> None:
        palette = {
            "page": "#050505", "surface": "#141414", "raised": "#1F1F1F",
            "active": "#2E2E2E", "ink": "#0A0A0A", "text": "#FFFFFF",
            "secondary": "#F5EED6", "muted": "#D4D4D4", "border": "#4A4A4A",
            "accent": "#FFE600", "hover": "#E09F00", "warning": "#FFC400",
            "selection": "#2E2E2E",
        }
        self.configure(background=palette["page"])
        self.option_add("*Font", ("Segoe UI", 10))
        style = ttk.Style(self)
        try:
            style.theme_use("clam")
        except tk.TclError:
            pass
        style.configure(".", background=palette["surface"], foreground=palette["text"])
        style.configure("TFrame", background=palette["surface"])
        style.configure("TLabel", background=palette["surface"], foreground=palette["text"])
        style.configure("TLabelFrame", background=palette["surface"], foreground=palette["accent"], bordercolor=palette["border"])
        style.configure("TLabelFrame.Label", background=palette["surface"], foreground=palette["accent"])
        style.configure("TButton", background=palette["raised"], foreground=palette["text"], bordercolor=palette["border"], padding=(12, 10), focusthickness=2, focuscolor=palette["accent"])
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

    def _build_ui(self) -> None:
        root = ttk.Frame(self, padding=18)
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
                completed = subprocess.run(
                    [self._cli, *args],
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
                self._results.put((label, 124, "", f"Command exceeded the {timeout}s time limit."))
            except OSError as exc:
                self._results.put((label, 127, "", f"Could not start native CLI: {exc}"))

        threading.Thread(target=worker, name="pytyliki-cli", daemon=True).start()

    def inspect_profile(self) -> None:
        self._run("Processor profile", ["--profile", "--json"], 30)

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
                        self.save_button.configure(state="normal")
                    except json.JSONDecodeError:
                        self._last_json = None
                        rendered = stdout
                    self._append(rendered + ("" if rendered.endswith("\n") else "\n"))
                if stderr:
                    self._append("\n[stderr]\n" + stderr + ("" if stderr.endswith("\n") else "\n"))
                if code != 0:
                    messagebox.showwarning("Measurement did not complete", f"{label} exited with code {code}. See the report pane.")
        except queue.Empty:
            pass
        self.after(100, self._poll_results)

    def save_report(self) -> None:
        if self._last_json is None:
            return
        target = filedialog.asksaveasfilename(
            title="Save Pytyliki JSON report",
            defaultextension=".json",
            filetypes=(("JSON report", "*.json"), ("All files", "*.*")),
        )
        if not target:
            return
        try:
            Path(target).write_text(
                json.dumps(self._last_json, ensure_ascii=False, indent=2, sort_keys=True) + "\n",
                encoding="utf-8",
            )
        except OSError as exc:
            messagebox.showerror("Cannot save report", str(exc))
            return
        self.status.set(f"Saved {Path(target).name}")


def run_package_smoke_test() -> int:
    """Verify the frozen desktop package can execute its bundled native CLI."""
    cli = find_cli()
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
