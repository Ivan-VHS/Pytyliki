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


def _capability_catalog_path() -> Path | None:
    candidates: list[Path] = []
    bundle_root = getattr(sys, "_MEIPASS", None)
    if bundle_root:
        candidates.append(Path(bundle_root) / "catalogs" / "workbench-capabilities.v1.json")
    source_root = Path(__file__).resolve().parents[1]
    candidates.append(source_root / "catalogs" / "workbench-capabilities.v1.json")
    return next((path for path in candidates if path.is_file()), None)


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
        ttk.Label(actions, textvariable=self.status).pack(side="right")
        ttk.Label(
            root,
            text="Read-only host inspection. Measurements are evidence for this machine and run, not a universal ranking.",
            wraplength=1000,
        ).pack(anchor="w", pady=(0, 10))
        self.output = ScrolledText(root, wrap="word", font=("Cascadia Mono", 10), undo=False)
        self.output.pack(fill="both", expand=True)
        self.output.configure(background="#0A0A0A", foreground="#FFFFFF", insertbackground="#FFE600", selectbackground="#CCA000", selectforeground="#0A0A0A", relief="flat", highlightthickness=1, highlightbackground="#4A4A4A", highlightcolor="#F7FF00")
        foot = ttk.Frame(root)
        foot.pack(fill="x", pady=(10, 0))
        ttk.Label(foot, text="No hardware tuning · No driver changes · Bounded workloads").pack(side="left")
        ttk.Button(foot, text="Clear output", command=self.clear_output).pack(side="right")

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
        self.memory_button.configure(state="disabled")
        self.files_button.configure(state="disabled")
        self.inspect_button.configure(state="disabled")
        self.memory_button.configure(state="disabled")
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
        self._append(f"\\n$ Memory Insights ({script.name}) {' '.join(args)}\\n")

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
            candidates.append(Path(bundle_root) / "tools" / "pytyliki_watch.py")
        source_root = Path(__file__).resolve().parents[1]
        candidates.append(source_root / "tools" / "pytyliki_watch.py")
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

    def run_suite(self) -> None:
        self._run("Bounded measurement suite", ["--suite", "--repeat", str(self.repeat_count), "--json"], 180)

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
