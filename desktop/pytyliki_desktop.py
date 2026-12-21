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
        """Apply the shared technical shell without flattening product semantics."""
        palette = {
            "page": "#090B0E",
            "surface": "#11151B",
            "raised": "#171D25",
            "active": "#222B36",
            "ink": "#090B0E",
            "text": "#F4F6F8",
            "secondary": "#D6DCE2",
            "muted": "#9BA6B2",
            "border": "#2A3440",
            "accent": "#FFE45C",
            "hover": "#F1CE35",
            "warning": "#F0BE64",
            "selection": "#2A3440",
        }
        self._palette = palette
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
        style.configure("Page.TFrame", background=palette["page"])
        style.configure("Surface.TFrame", background=palette["surface"])
        style.configure("Raised.TFrame", background=palette["raised"])
        style.configure(
            "Hero.TLabel",
            background=palette["page"],
            foreground=palette["text"],
            font=("Segoe UI Semibold", 24),
        )
        style.configure(
            "Eyebrow.TLabel",
            background=palette["page"],
            foreground=palette["accent"],
            font=("Segoe UI", 9, "bold"),
        )
        style.configure(
            "Section.TLabel",
            background=palette["surface"],
            foreground=palette["secondary"],
            font=("Segoe UI Semibold", 10),
        )
        style.configure(
            "Muted.TLabel",
            background=palette["surface"],
            foreground=palette["muted"],
        )
        style.configure(
            "TButton",
            background=palette["raised"],
            foreground=palette["text"],
            bordercolor=palette["border"],
            padding=(14, 9),
            focusthickness=2,
            focuscolor=palette["accent"],
        )
        style.map(
            "TButton",
            background=[
                ("disabled", palette["active"]),
                ("pressed", palette["hover"]),
                ("active", palette["active"]),
            ],
            foreground=[
                ("disabled", palette["muted"]),
                ("active", palette["text"]),
            ],
        )
        style.configure(
            "Accent.TButton",
            background=palette["accent"],
            foreground=palette["ink"],
            bordercolor=palette["accent"],
            font=("Segoe UI Semibold", 10),
            padding=(16, 10),
        )
        style.map(
            "Accent.TButton",
            background=[("pressed", palette["hover"]), ("active", palette["hover"])],
            foreground=[("disabled", palette["muted"])],
        )
        style.configure(
            "TEntry",
            fieldbackground=palette["raised"],
            foreground=palette["text"],
            insertcolor=palette["accent"],
            bordercolor=palette["border"],
            padding=(10, 8),
        )
        style.configure(
            "TCombobox",
            fieldbackground=palette["raised"],
            background=palette["raised"],
            foreground=palette["text"],
            arrowcolor=palette["accent"],
            padding=(8, 7),
        )
        style.map(
            "TCombobox",
            fieldbackground=[("readonly", palette["raised"])],
            foreground=[("readonly", palette["text"])],
        )
        style.configure(
            "Treeview",
            background=palette["surface"],
            fieldbackground=palette["surface"],
            foreground=palette["text"],
            bordercolor=palette["border"],
            rowheight=34,
            font=("Segoe UI", 10),
        )
        style.configure(
            "Treeview.Heading",
            background=palette["raised"],
            foreground=palette["secondary"],
            relief="flat",
            font=("Segoe UI Semibold", 9),
            padding=(8, 8),
        )
        style.map(
            "Treeview",
            background=[("selected", palette["selection"])],
            foreground=[("selected", palette["accent"])],
        )
        style.configure("TNotebook", background=palette["page"], bordercolor=palette["border"])
        style.configure(
            "TNotebook.Tab",
            background=palette["raised"],
            foreground=palette["secondary"],
            padding=(14, 9),
        )
        style.map(
            "TNotebook.Tab",
            background=[("selected", palette["active"])],
            foreground=[("selected", palette["accent"])],
        )
    def _build_ui(self) -> None:
        palette = self._palette
        root = tk.Frame(self, background=palette["page"], padx=24, pady=20)
        root.pack(fill="both", expand=True)

        header = tk.Frame(root, background=palette["page"])
        header.pack(fill="x", pady=(0, 18))
        brand_mark = tk.Frame(header, background=palette["accent"], width=5, height=42)
        brand_mark.pack(side="left", fill="y", padx=(0, 12))
        brand_mark.pack_propagate(False)
        title_stack = tk.Frame(header, background=palette["page"])
        title_stack.pack(side="left", anchor="w")
        ttk.Label(title_stack, text="PYTYLIKI", style="Hero.TLabel").pack(anchor="w")
        ttk.Label(
            title_stack,
            text="PROCESSOR DIAGNOSTICS  /  REPEATABLE MEASUREMENT",
            style="Eyebrow.TLabel",
        ).pack(anchor="w", pady=(2, 0))
        ttk.Label(
            header,
            text="LOCAL SESSION  ·  READ ONLY",
            style="Eyebrow.TLabel",
        ).pack(side="right", anchor="center", padx=(12, 0))

        command_card = tk.Frame(
            root,
            background=palette["surface"],
            highlightthickness=1,
            highlightbackground=palette["border"],
            padx=16,
            pady=14,
        )
        command_card.pack(fill="x", pady=(0, 14))
        command_header = tk.Frame(command_card, background=palette["surface"])
        command_header.pack(fill="x", pady=(0, 10))
        ttk.Label(command_header, text="WORKSPACE ACTIONS", style="Section.TLabel").pack(side="left")
        self.status = tk.StringVar(value="Ready · local read-only session")
        ttk.Label(command_header, textvariable=self.status, style="Muted.TLabel").pack(side="right")

        actions = tk.Frame(command_card, background=palette["surface"])
        actions.pack(fill="x")
        self.profile_button = ttk.Button(
            actions,
            text="Inspect processor",
            command=self.inspect_profile,
            style="Accent.TButton",
        )
        self.profile_button.pack(side="left")
        self.suite_button = ttk.Button(
            actions,
            text="Run measurement suite",
            command=self.run_suite,
            style="Accent.TButton",
        )
        self.suite_button.pack(side="left", padx=(8, 0))
        self.save_button = ttk.Button(
            actions,
            text="Save JSON report…",
            command=self.save_report,
            state="disabled",
        )
        self.save_button.pack(side="left", padx=(8, 0))

        workspace = tk.Frame(root, background=palette["page"])
        workspace.pack(fill="both", expand=True)
        workspace.grid_columnconfigure(0, weight=4)
        workspace.grid_columnconfigure(1, weight=1, minsize=230)
        workspace.grid_rowconfigure(0, weight=1)

        output_card = tk.Frame(
            workspace,
            background=palette["surface"],
            highlightthickness=1,
            highlightbackground=palette["border"],
            padx=14,
            pady=12,
        )
        output_card.grid(row=0, column=0, sticky="nsew", padx=(0, 12))
        output_heading = tk.Frame(output_card, background=palette["surface"])
        output_heading.pack(fill="x", pady=(0, 8))
        ttk.Label(output_heading, text="SESSION OUTPUT", style="Section.TLabel").pack(side="left")
        ttk.Label(
            output_heading,
            text="Captured host facts and measured results",
            style="Muted.TLabel",
        ).pack(side="right")
        ttk.Label(
            output_card,
            text="Measurements describe this host, configuration and run. They are not a universal ranking.",
            style="Muted.TLabel",
            wraplength=900,
        ).pack(anchor="w", pady=(0, 8))
        self.output = ScrolledText(
            output_card,
            wrap="word",
            font=("Cascadia Mono", 10),
            undo=False,
            padx=12,
            pady=10,
            relief="flat",
            borderwidth=0,
            highlightthickness=1,
            highlightbackground=palette["border"],
            highlightcolor=palette["accent"],
        )
        self.output.pack(fill="both", expand=True)
        self.output.configure(
            background="#0B0E12",
            foreground=palette["text"],
            insertbackground=palette["accent"],
            selectbackground="#61572B",
            selectforeground="#FFFFFF",
        )

        inspector = tk.Frame(
            workspace,
            background=palette["surface"],
            highlightthickness=1,
            highlightbackground=palette["border"],
            padx=16,
            pady=14,
        )
        inspector.grid(row=0, column=1, sticky="nsew")
        ttk.Label(inspector, text="EVIDENCE MODEL", style="Section.TLabel").pack(anchor="w")
        ttk.Label(
            inspector,
            text="01  Host profile",
            style="Eyebrow.TLabel",
        ).pack(anchor="w", pady=(14, 3))
        ttk.Label(
            inspector,
            text="Read-only CPU identity, memory and reported instruction-set capabilities.",
            style="Muted.TLabel",
            wraplength=220,
        ).pack(anchor="w")
        ttk.Label(
            inspector,
            text="02  Bounded workloads",
            style="Eyebrow.TLabel",
        ).pack(anchor="w", pady=(18, 3))
        ttk.Label(
            inspector,
            text="CPU, memory and numerical measurements with recorded settings and checksums.",
            style="Muted.TLabel",
            wraplength=220,
        ).pack(anchor="w")
        ttk.Label(
            inspector,
            text="03  Report envelope",
            style="Eyebrow.TLabel",
        ).pack(anchor="w", pady=(18, 3))
        ttk.Label(
            inspector,
            text="Versioned JSON evidence. Export only after a real result has been captured.",
            style="Muted.TLabel",
            wraplength=220,
        ).pack(anchor="w")
        ttk.Separator(inspector).pack(fill="x", pady=16)
        ttk.Label(inspector, text="SAFETY BOUNDARY", style="Section.TLabel").pack(anchor="w")
        ttk.Label(
            inspector,
            text="No firmware, voltage, clock, driver, affinity or device changes. Workloads stay bounded.",
            style="Muted.TLabel",
            wraplength=220,
        ).pack(anchor="w", pady=(7, 0))

        footer = tk.Frame(root, background=palette["page"])
        footer.pack(fill="x", pady=(12, 0))
        ttk.Label(
            footer,
            text="PYTYLIKI WORKBENCH  ·  LOCAL EVIDENCE  ·  NO HARDWARE TUNING",
            style="Eyebrow.TLabel",
        ).pack(side="left")
        ttk.Button(footer, text="Clear output", command=self.clear_output).pack(side="right")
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
