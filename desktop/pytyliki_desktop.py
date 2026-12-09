"""Pytyliki desktop workbench backed by the verified native CLI.

The UI only exposes read-only processor inspection and bounded measurements.
It never changes firmware, voltage, clocks, affinity, scheduling or devices.
"""
from __future__ import annotations

import json
import os
from pathlib import Path
import queue
import shutil
import subprocess
import sys
import threading
import tkinter as tk
from tkinter import filedialog, messagebox, ttk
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


class PytylikiWorkbench(tk.Tk):
    def __init__(self) -> None:
        super().__init__()
        self.title("Pytyliki Workbench")
        self.geometry("1120x760")
        self.minsize(820, 560)
        self._apply_ivhs_theme()
        self._cli = find_cli()
        self._results: queue.Queue[tuple[str, int, str, str]] = queue.Queue()
        self._busy = False
        self._last_json: object | None = None
        self._build_ui()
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
        self.status = tk.StringVar(value="Ready · local read-only session")
        ttk.Label(actions, textvariable=self.status).pack(side="right")
        ttk.Label(
            root,
            text="Read-only host inspection. Measurements are evidence for this machine and run, not a universal ranking.",
            wraplength=1000,
        ).pack(anchor="w", pady=(0, 10))
        self.output = ScrolledText(root, wrap="word", font=("Cascadia Mono", 10), undo=False)
        self.output.pack(fill="both", expand=True)
        self.output.configure(background="#0A0A0A", foreground="#FFFFFF", insertbackground="#FFE600", selectbackground="#CCA000", selectforeground="#0A0A0A", relief="flat", highlightthickness=2, highlightbackground="#4A4A4A", highlightcolor="#F7FF00", takefocus=True)
        foot = ttk.Frame(root)
        foot.pack(fill="x", pady=(10, 0))
        ttk.Label(foot, text="No hardware tuning · No driver changes · Bounded workloads").pack(side="left")
        self.clear_button = ttk.Button(foot, text="Clear output · Ctrl+L", command=self.clear_output, takefocus=True)
        self.clear_button.pack(side="right")

        self.bind_all("<F5>", lambda event: self._run_shortcut(event, self.inspect_profile), add="+")
        self.bind_all("<Control-F5>", lambda event: self._run_shortcut(event, self.run_suite), add="+")
        self.bind_all("<Control-s>", lambda event: self._run_shortcut(event, self.save_report), add="+")
        self.bind_all("<Control-l>", lambda event: self._run_shortcut(event, self.clear_output), add="+")
        self.profile_button.focus_set()

    def _run_shortcut(self, _event: tk.Event, action: object) -> str:
        """Dispatch a window-level shortcut without leaking its key to child controls."""
        if callable(action):
            action()
        return "break"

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
        self._run("Bounded measurement suite", ["--suite", "--repeat", "3", "--json"], 180)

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
