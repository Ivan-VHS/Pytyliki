"""Pytyliki desktop workbench backed by the verified native CLI.

The UI only exposes read-only processor inspection and bounded measurements.
It never changes firmware, voltage, clocks, affinity, scheduling or devices.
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
    """Open a centered 16:9 work area while respecting the current display."""
    window.update_idletasks()
    screen_width = max(640, int(window.winfo_screenwidth()))
    screen_height = max(480, int(window.winfo_screenheight()))
    height_limit = min(int(screen_height * 0.82), 1440)
    width = min(int(screen_width * 0.82), 2560, int(height_limit * 16 / 9))
    width = max(640, width)
    height = max(360, min(height_limit, int(width * 9 / 16)))
    width = int(height * 16 / 9)
    x = max(0, (screen_width - width) // 2)
    y = max(0, (screen_height - height) // 2)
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
        self.repeat_count = 3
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
        self.option_add("*Font", ("Segoe UI", 10))
        style = ttk.Style(self)
        try:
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
        style.configure("Horizontal.TProgressbar", background=palette["accent"], troughcolor=palette["inset"], bordercolor=palette["border"])
        self.option_add("*Text.background", palette["inset"])
        self.option_add("*Text.foreground", palette["text"])
        self.option_add("*Text.insertBackground", palette["accent"])
        self.option_add("*Text.selectBackground", palette["selection"])
        self.option_add("*Text.selectForeground", palette["accent"])

    def _build_ui(self) -> None:
        root = ttk.Frame(self, padding=18)
        root.pack(fill="both", expand=True)

        header = ttk.Frame(root)
        header.pack(fill="x", pady=(0, 14))
        identity = ttk.Frame(header)
        identity.pack(side="left", fill="x", expand=True)
        ttk.Label(identity, text="PYTYLIKI", style="Title.TLabel").pack(anchor="w")
        ttk.Label(
            identity,
            text="PROCESSOR PROFILE  /  BOUNDED MEASUREMENTS  /  EVIDENCE",
            style="Eyebrow.TLabel",
        ).pack(anchor="w", pady=(3, 0))
        self.status = tk.StringVar(value="READY · LOCAL READ-ONLY SESSION")
        ttk.Label(header, textvariable=self.status, style="Status.TLabel").pack(side="right", anchor="center")

        actions = ttk.Frame(root)
        actions.pack(fill="x", pady=(0, 14))
        self.profile_button = ttk.Button(
            actions, text="Inspect processor", command=self.inspect_profile, style="Accent.TButton"
        )
        self.profile_button.pack(side="left")
        self.suite_button = ttk.Button(
            actions, text="Run measurement suite", command=self.run_suite, style="Accent.TButton"
        )
        self.suite_button.pack(side="left", padx=(9, 0))
        self.save_button = ttk.Button(
            actions, text="Save JSON report…", command=self.save_report, state="disabled"
        )
        self.save_button.pack(side="left", padx=(9, 0))
        ttk.Button(actions, text="Measurement limits…", command=self.configure_measurements).pack(side="right")

        workspace = ttk.Panedwindow(root, orient="horizontal")
        workspace.pack(fill="both", expand=True)

        context = ttk.Frame(workspace, padding=(0, 0, 10, 0))
        output_panel = ttk.Frame(workspace, padding=(10, 0, 0, 0))
        workspace.add(context, weight=1)
        workspace.add(output_panel, weight=3)

        identity_card = ttk.LabelFrame(context, text="HOST PROFILE", padding=13)
        identity_card.pack(fill="x", pady=(0, 10))
        ttk.Label(identity_card, text="No profile loaded", font=("Segoe UI Semibold", 13)).pack(anchor="w")
        ttk.Label(
            identity_card,
            text="The profile is collected from the current host only when you request an inspection.",
            style="Muted.TLabel",
            wraplength=240,
            justify="left",
        ).pack(anchor="w", pady=(6, 0))

        suite_card = ttk.LabelFrame(context, text="MEASUREMENT SUITE", padding=13)
        suite_card.pack(fill="x", pady=(0, 10))
        for number, label in (
            ("01", "CPU workloads"),
            ("02", "Memory workloads"),
            ("03", "Numerical workloads"),
        ):
            row = ttk.Frame(suite_card)
            row.pack(fill="x", pady=3)
            ttk.Label(row, text=number, foreground="#FFE600", font=("Cascadia Mono", 9, "bold")).pack(side="left")
            ttk.Label(row, text=label).pack(side="left", padx=(10, 0))

        safety_card = ttk.LabelFrame(context, text="SAFETY BOUNDARY", padding=13)
        safety_card.pack(fill="both", expand=True)
        ttk.Label(
            safety_card,
            text="READ ONLY",
            foreground="#FFE600",
            font=("Cascadia Mono", 10, "bold"),
        ).pack(anchor="w")
        ttk.Label(
            safety_card,
            text=(
                "No firmware, voltage, clock, affinity, scheduling or device changes. "
                "Measurements are bounded and describe this host and run; they are not a universal score."
            ),
            style="Muted.TLabel",
            wraplength=245,
            justify="left",
        ).pack(anchor="w", pady=(7, 0))

        output_heading = ttk.Frame(output_panel)
        output_heading.pack(fill="x", pady=(0, 7))
        ttk.Label(output_heading, text="MEASUREMENT CONSOLE", style="Eyebrow.TLabel").pack(side="left")
        ttk.Label(output_heading, text="REAL CLI OUTPUT", style="Muted.TLabel").pack(side="right")
        self.output = ScrolledText(
            output_panel,
            wrap="word",
            font=("Cascadia Mono", 10),
            undo=False,
            padx=14,
            pady=12,
            relief="flat",
            borderwidth=0,
            highlightthickness=1,
            highlightbackground="#4A4A4A",
            highlightcolor="#F7FF00",
        )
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

    def _build_menu(self) -> None:
        menu = tk.Menu(self)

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
        self._run("Bounded measurement suite", ["--suite", "--repeat", str(self.repeat_count), "--json"], 180)

    def _poll_results(self) -> None:
        try:
            while True:
                label, code, stdout, stderr = self._results.get_nowait()
                self._busy = False
                self.profile_button.configure(state="normal")
                self.suite_button.configure(state="normal")
                self.status.set(f"{label}: {'complete' if code == 0 else f'exit {code}'}")
                if stdout:
                    try:
                        self._last_json = json.loads(stdout)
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


if __name__ == "__main__":
    if "--smoke-test" in sys.argv:
        raise SystemExit(run_package_smoke_test())
    PytylikiWorkbench().mainloop()
