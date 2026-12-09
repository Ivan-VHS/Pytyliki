"""Pytyliki Processor Engineering Workbench desktop application."""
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
from tkinter import filedialog, messagebox, simpledialog, ttk
from tkinter.scrolledtext import ScrolledText

import pytyliki_embedded as embedded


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
    return shutil.which("pytyliki")


class PytylikiWorkbench(tk.Tk):
    def __init__(self) -> None:
        super().__init__()
        self.title("Pytyliki Processor Engineering Workbench")
        self.geometry("1480x900")
        self.minsize(1040, 680)
        self._apply_ivhs_theme()
        self._cli = find_cli()
        self._results: queue.Queue[tuple[str, int, str, str]] = queue.Queue()
        self._embedded_results: queue.Queue[tuple[str, object]] = queue.Queue()
        self._busy = False
        self._build_busy = False
        self._build_cancel: threading.Event | None = None
        self._last_json: object | None = None
        self._project_root: Path | None = None
        self._project_manifest: dict | None = None
        self._source_path: Path | None = None
        self._build_report: dict | None = None
        self._build_ui()
        self.after(100, self._poll_results)
        if not self._cli:
            self._append_host(
                "Native diagnostics CLI not found. Embedded C project management and external "
                "toolchain builds remain available. Build the native CMake workbench target "
                "to enable host processor inspection and benchmarks.\n"
            )

    def _apply_ivhs_theme(self) -> None:
        palette = {
            "page": "#050505", "surface": "#141414", "raised": "#1F1F1F",
            "active": "#2E2E2E", "ink": "#0A0A0A", "text": "#FFFFFF",
            "secondary": "#F5EED6", "muted": "#D4D4D4", "border": "#4A4A4A",
            "accent": "#FFE600", "hover": "#E09F00", "warning": "#FFC400",
            "selection": "#2E2E2E",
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
        style.configure("TLabelFrame", background=palette["surface"], foreground=palette["accent"], bordercolor=palette["border"])
        style.configure("TLabelFrame.Label", background=palette["surface"], foreground=palette["accent"])
        style.configure("TButton", background=palette["raised"], foreground=palette["text"], bordercolor=palette["border"], padding=(10, 7))
        style.map("TButton", background=[("disabled", palette["active"]), ("pressed", palette["hover"]), ("active", palette["active"])], foreground=[("disabled", palette["muted"]), ("active", palette["accent"])])
        style.configure("Accent.TButton", background=palette["accent"], foreground=palette["ink"], bordercolor=palette["accent"], font=("Segoe UI Semibold", 10))
        style.map("Accent.TButton", background=[("pressed", palette["hover"]), ("active", palette["hover"])], foreground=[("disabled", palette["muted"])])
        style.configure("TEntry", fieldbackground=palette["raised"], foreground=palette["text"], insertcolor=palette["accent"], bordercolor=palette["border"])
        style.configure("TCombobox", fieldbackground=palette["raised"], background=palette["raised"], foreground=palette["text"], arrowcolor=palette["accent"])
        style.map("TCombobox", fieldbackground=[("readonly", palette["raised"])], foreground=[("readonly", palette["text"])])
        style.configure("Treeview", background=palette["surface"], fieldbackground=palette["surface"], foreground=palette["text"], bordercolor=palette["border"], rowheight=25)
        style.configure("Treeview.Heading", background=palette["raised"], foreground=palette["secondary"], relief="flat")
        style.map("Treeview", background=[("selected", palette["selection"])], foreground=[("selected", palette["accent"])])
        style.configure("TNotebook", background=palette["page"], bordercolor=palette["border"])
        style.configure("TNotebook.Tab", background=palette["raised"], foreground=palette["secondary"], padding=(12, 7))
        style.map("TNotebook.Tab", background=[("selected", palette["active"])], foreground=[("selected", palette["accent"])])

    def _build_ui(self) -> None:
        root = ttk.Frame(self, padding=14)
        root.pack(fill="both", expand=True)

        heading = ttk.Frame(root)
        heading.pack(fill="x")
        ttk.Label(heading, text="PYTYLIKI", font=("Segoe UI Semibold", 20)).pack(side="left")
        ttk.Label(
            heading,
            text="PROCESSOR ENGINEERING / EMBEDDED C WORKBENCH",
            font=("Segoe UI", 9),
        ).pack(side="left", padx=(14, 0), pady=(8, 0))
        self.status = tk.StringVar(value="Ready · local engineering workspace")
        ttk.Label(heading, textvariable=self.status).pack(side="right")

        toolbar = ttk.Frame(root)
        toolbar.pack(fill="x", pady=(14, 10))
        self._toolbar_button(toolbar, "New project", self.create_project, "Accent.TButton")
        self._toolbar_button(toolbar, "Open project", self.open_project)
        self._toolbar_button(toolbar, "Import target profile", self.import_target)
        self._toolbar_button(toolbar, "Configure toolchain", self.configure_toolchain)
        self._toolbar_button(toolbar, "Import provider", self.import_provider)
        self._toolbar_button(toolbar, "Set linker script", self.select_linker_script)
        ttk.Label(toolbar, text="C mode").pack(side="left", padx=(4, 4))
        self.standard_var = tk.StringVar(value="c11")
        self.standard_box = ttk.Combobox(
            toolbar, textvariable=self.standard_var,
            values=("c11", "c17", "gnu11", "gnu17", "none"),
            state="readonly", width=7,
        )
        self.standard_box.pack(side="left", padx=(0, 8))
        self.standard_box.bind("<<ComboboxSelected>>", self.change_language_standard)
        self.build_button = self._toolbar_button(toolbar, "Build project", self.start_build, "Accent.TButton")
        self.cancel_button = self._toolbar_button(toolbar, "Cancel build", self.cancel_build)
        self.cancel_button.configure(state="disabled")
        self._toolbar_button(toolbar, "Inspect host CPU", self.inspect_profile)
        self._toolbar_button(toolbar, "Run CPU suite", self.run_suite)
        self._toolbar_button(toolbar, "Save host report", self.save_report)

        self.project_context = tk.StringVar(value="No Embedded C project open")
        ttk.Label(root, textvariable=self.project_context, foreground=self._palette["accent"]).pack(
            anchor="w", pady=(0, 8)
        )

        deck = ttk.Panedwindow(root, orient="horizontal")
        deck.pack(fill="both", expand=True)

        left = ttk.Frame(deck, padding=8)
        center = ttk.Frame(deck, padding=8)
        right = ttk.Frame(deck, padding=8)
        deck.add(left, weight=1)
        deck.add(center, weight=4)
        deck.add(right, weight=1)

        ttk.Label(left, text="EXPLORER & CAPABILITY INDEX", font=("Segoe UI Semibold", 9)).pack(anchor="w", pady=(0, 8))
        self.project_tree = ttk.Treeview(left, show="tree", selectmode="browse")
        self.project_tree.pack(fill="both", expand=True)
        self.project_tree.bind("<Double-1>", self._on_tree_open)
        left_actions = ttk.Frame(left)
        left_actions.pack(fill="x", pady=(8, 0))
        ttk.Button(left_actions, text="Add source", command=self.add_source).pack(side="left", fill="x", expand=True)
        ttk.Button(left_actions, text="Save source", command=self.save_source).pack(side="left", fill="x", expand=True, padx=(6, 0))

        ttk.Label(center, text="CONTEXT WORKBENCH", font=("Segoe UI Semibold", 9)).pack(anchor="w", pady=(0, 8))
        self.tabs = ttk.Notebook(center)
        self.tabs.pack(fill="both", expand=True)
        source_tab = ttk.Frame(self.tabs)
        build_tab = ttk.Frame(self.tabs)
        memory_tab = ttk.Frame(self.tabs)
        host_tab = ttk.Frame(self.tabs)
        self.tabs.add(source_tab, text="Embedded C source")
        self.tabs.add(build_tab, text="Build & diagnostics")
        self.tabs.add(memory_tab, text="Memory analysis")
        self.tabs.add(host_tab, text="Host processor")

        source_header = ttk.Frame(source_tab)
        source_header.pack(fill="x", pady=(4, 8))
        self.source_label = tk.StringVar(value="No source file selected")
        ttk.Label(source_header, textvariable=self.source_label).pack(side="left")
        ttk.Button(source_header, text="Save changes", command=self.save_source).pack(side="right")
        self.source_editor = tk.Text(
            source_tab, wrap="none", undo=True, font=("Cascadia Mono", 10),
            background="#0A0A0A", foreground="#FFFFFF", insertbackground="#FFE600",
            selectbackground="#CCA000", selectforeground="#0A0A0A",
            relief="flat", highlightthickness=1, highlightbackground="#4A4A4A",
        )
        self.source_editor.pack(fill="both", expand=True)

        self.build_output = ScrolledText(build_tab, wrap="word", font=("Cascadia Mono", 9), undo=False)
        self.build_output.pack(fill="both", expand=True)
        self.build_output.configure(background="#0A0A0A", foreground="#FFFFFF", insertbackground="#FFE600", relief="flat")

        self.memory_tree = ttk.Treeview(
            memory_tab,
            columns=("kind", "used", "capacity", "percent", "status"),
            show="headings",
        )
        for column, title, width in (
            ("kind", "Region", 150), ("used", "Used bytes", 120),
            ("capacity", "Capacity", 120), ("percent", "Usage", 90),
            ("status", "Result", 100),
        ):
            self.memory_tree.heading(column, text=title)
            self.memory_tree.column(column, width=width, anchor="w")
        self.memory_tree.pack(fill="both", expand=True)
        self.memory_summary = tk.StringVar(value="Build an Embedded C project to inspect linker sections and memory budgets.")
        ttk.Label(memory_tab, textvariable=self.memory_summary, wraplength=850).pack(anchor="w", pady=(10, 0))

        self.host_output = ScrolledText(host_tab, wrap="word", font=("Cascadia Mono", 9), undo=False)
        self.host_output.pack(fill="both", expand=True)
        self.host_output.configure(background="#0A0A0A", foreground="#FFFFFF", insertbackground="#FFE600", relief="flat")

        ttk.Label(right, text="LIVE STATE / SCHEMA / LOG", font=("Segoe UI Semibold", 9)).pack(anchor="w", pady=(0, 8))
        self.live_state = ScrolledText(right, wrap="word", font=("Cascadia Mono", 9), width=30, height=24, undo=False)
        self.live_state.pack(fill="both", expand=True)
        self.live_state.configure(background="#0A0A0A", foreground="#FFFFFF", insertbackground="#FFE600", relief="flat")
        ttk.Label(
            right,
            text="External tools run as argument vectors. No shell command composition. Physical device actions are not part of this build stage.",
            wraplength=260,
        ).pack(anchor="w", pady=(8, 0))

        footer = ttk.Frame(root)
        footer.pack(fill="x", pady=(8, 0))
        ttk.Label(footer, text="C11 core · C11/C17 project modes via selected toolchain · target profiles are data, not code").pack(side="left")
        ttk.Button(footer, text="Clear host output", command=self.clear_host_output).pack(side="right")
        self._refresh_project_state()

    @staticmethod
    def _toolbar_button(parent: ttk.Frame, label: str, command, style: str | None = None) -> ttk.Button:
        button = ttk.Button(parent, text=label, command=command, style=style or "TButton")
        button.pack(side="left", padx=(0, 6))
        return button

    def _append_host(self, value: str) -> None:
        self.host_output.configure(state="normal")
        self.host_output.insert("end", value)
        self.host_output.see("end")

    def _append_build(self, value: str) -> None:
        self.build_output.configure(state="normal")
        self.build_output.insert("end", value)
        self.build_output.see("end")

    def clear_host_output(self) -> None:
        self.host_output.delete("1.0", "end")
        self._last_json = None

    def _refresh_project_state(self) -> None:
        if not self._project_root or not self._project_manifest:
            self.project_context.set("No Embedded C project open")
            self.live_state.delete("1.0", "end")
            self.live_state.insert("end", "PROJECT\nNot open\n\nTARGET\nNot selected\n\nTOOLCHAIN\nNot configured\n")
            self.build_button.configure(state="disabled")
            return
        manifest = self._project_manifest
        target = None
        target_error = ""
        provider = None
        try:
            target = embedded.load_project_target(self._project_root, manifest)
        except embedded.WorkbenchError as exc:
            target_error = str(exc)
        provider_path = embedded.toolchain_profile_path(self._project_root)
        if provider_path.is_file():
            try:
                provider = embedded.validate_toolchain_profile(embedded._read_json(provider_path))
            except embedded.WorkbenchError as exc:
                target_error = str(exc)
        context = f"{manifest['name']}  ·  {self._project_root}  ·  {len(manifest['sources'])} source file(s)"
        if target:
            context += f"  ·  {target['architecture']} / {target['id']}"
        self.project_context.set(context)
        self.standard_var.set(manifest.get("language_standard", "c11"))
        self.live_state.delete("1.0", "end")
        self.live_state.insert(
            "end",
            "PROJECT\n"
            f"{manifest['name']}\n{self._project_root}\n\n"
            "TARGET\n"
            + (
                f"{target['name']}\nArchitecture: {target['architecture']}\n"
                f"Word/address: {target['word_bits']}/{target['address_bits']} bit\n"
                f"Endian: {target['byte_order']}\nABI: {target['abi'] or 'not declared'}\n"
                f"Memory regions: {len(target['memory_regions'])}\n"
                if target else (target_error or "Not selected") + "\n"
            )
            + "\nTOOLCHAIN\n"
            + (
                f"{provider['name']}\nDriver: {provider['driver']}\nCompiler: {provider['compiler']}\n"
                f"Version: {provider.get('version', 'not probed')}\n"
                if provider else "Not configured\n"
            )
            + "\nBUILD\n"
            + ("Last result: " + ("success" if self._build_report.get("success") else "failed") + "\n"
               if self._build_report else "No build performed in this session\n"),
        )
        ready = bool(target and provider and not self._build_busy)
        self.build_button.configure(state="normal" if ready else "disabled")

    def _refresh_tree(self) -> None:
        self.project_tree.delete(*self.project_tree.get_children())
        if not self._project_root or not self._project_manifest:
            return
        root_id = self.project_tree.insert("", "end", text=self._project_manifest["name"], open=True, values=("root",))
        sources_id = self.project_tree.insert(root_id, "end", text="Source files", open=True, values=("folder",))
        for relative in self._project_manifest["sources"]:
            self.project_tree.insert(sources_id, "end", text=relative, values=("source", relative))
        target_id = self.project_tree.insert(root_id, "end", text="Processor target", open=True, values=("folder",))
        if self._project_manifest.get("target_profile"):
            self.project_tree.insert(target_id, "end", text=self._project_manifest["target_profile"], values=("target",))
        else:
            self.project_tree.insert(target_id, "end", text="No target selected", values=("empty",))
        linker_script = self._project_manifest.get("linker_script")
        if not linker_script and self._project_manifest.get("target_profile"):
            try:
                target = embedded.load_project_target(self._project_root, self._project_manifest)
                linker_script = target.get("linker_script") or None
            except embedded.WorkbenchError:
                linker_script = None
        if linker_script:
            self.project_tree.insert(root_id, "end", text=f"Linker script · {linker_script}", values=("linker", linker_script))
        self.project_tree.item(root_id, open=True)

    def create_project(self) -> None:
        parent = filedialog.askdirectory(title="Choose a parent folder for the new Embedded C project")
        if not parent:
            return
        name = simpledialog.askstring("New Embedded C project", "Project name:", parent=self)
        if not name:
            return
        slug = re_slug(name)
        try:
            self._project_root, self._project_manifest = embedded.create_project(Path(parent) / slug, name)
            self._source_path = None
            self._build_report = None
            self._refresh_tree()
            self._open_source(self._project_root / "src" / "main.c")
            self._refresh_project_state()
            self.status.set("Project created · import a target profile and configure a toolchain")
        except (embedded.WorkbenchError, OSError) as exc:
            messagebox.showerror("Cannot create project", str(exc))

    def open_project(self) -> None:
        selected = filedialog.askopenfilename(
            title="Open Pytyliki Embedded C project",
            filetypes=(("Pytyliki project", "pytyliki-project.json"), ("JSON", "*.json")),
        )
        if not selected:
            return
        try:
            self._project_root, self._project_manifest = embedded.load_project(selected)
            self._source_path = None
            self._build_report = None
            self._refresh_tree()
            if self._project_manifest["sources"]:
                self._open_source(embedded._resolve_project_path(self._project_root, self._project_manifest["sources"][0]))
            self._refresh_project_state()
            self.status.set("Project opened")
        except (embedded.WorkbenchError, OSError) as exc:
            messagebox.showerror("Cannot open project", str(exc))

    def import_target(self) -> None:
        if not self._project_root:
            messagebox.showinfo("Open a project first", "Create or open an Embedded C project before importing its target profile.")
            return
        selected = filedialog.askopenfilename(
            title="Import processor target profile",
            filetypes=(("Processor target JSON", "*.json"), ("All files", "*.*")),
        )
        if not selected:
            return
        try:
            target = embedded.import_target_profile(self._project_root, selected)
            _, self._project_manifest = embedded.load_project(self._project_root)
            self._refresh_tree()
            self._refresh_project_state()
            self.status.set(f"Target imported · {target['architecture']} / {target['id']}")
        except embedded.WorkbenchError as exc:
            messagebox.showerror("Target profile rejected", str(exc))

    def configure_toolchain(self) -> None:
        if not self._project_root:
            messagebox.showinfo("Open a project first", "Create or open an Embedded C project before configuring its compiler.")
            return
        compiler = simpledialog.askstring(
            "Configure Embedded C toolchain",
            "Compiler executable or absolute path (for example arm-none-eabi-gcc):",
            parent=self,
        )
        if not compiler:
            return
        try:
            profile = embedded.configure_toolchain(self._project_root, compiler.strip())
            _, self._project_manifest = embedded.load_project(self._project_root)
            self._refresh_project_state()
            self.status.set(f"Toolchain ready · {profile.get('version', profile['compiler'])}")
            messagebox.showinfo("Toolchain configured", f"{profile['name']}\n{profile.get('version', profile['compiler'])}")
        except embedded.WorkbenchError as exc:
            messagebox.showerror("Toolchain configuration failed", str(exc))

    def import_provider(self) -> None:
        if not self._project_root:
            messagebox.showinfo("Open a project first", "Create or open an Embedded C project before importing a toolchain provider.")
            return
        selected = filedialog.askopenfilename(
            title="Import toolchain provider profile",
            filetypes=(("Pytyliki toolchain JSON", "*.json"), ("All files", "*.*")),
        )
        if not selected:
            return
        try:
            provider = embedded.import_toolchain_profile(self._project_root, selected)
            _, self._project_manifest = embedded.load_project(self._project_root)
            self._refresh_project_state()
            self.status.set(f"Provider imported · {provider['name']}")
        except embedded.WorkbenchError as exc:
            messagebox.showerror("Toolchain provider rejected", str(exc))

    def change_language_standard(self, _event=None) -> None:
        if not self._project_root or not self._project_manifest:
            return
        standard = self.standard_var.get()
        if standard not in ("c11", "c17", "gnu11", "gnu17", "none"):
            return
        self._project_manifest["language_standard"] = standard
        try:
            embedded.save_project(self._project_root, self._project_manifest)
            _, self._project_manifest = embedded.load_project(self._project_root)
            self.status.set(f"Project language mode · {standard}")
            self._refresh_project_state()
        except embedded.WorkbenchError as exc:
            messagebox.showerror("Cannot update C language mode", str(exc))

    def select_linker_script(self) -> None:
        if not self._project_root or not self._project_manifest:
            messagebox.showinfo("Open a project first", "Create or open an Embedded C project before selecting its linker script.")
            return
        selected = filedialog.askopenfilename(
            title="Select target linker script",
            filetypes=(
                ("Linker scripts", "*.ld *.lds *.icf *.sct"),
                ("All files", "*.*"),
            ),
        )
        if not selected:
            return
        source_path = Path(selected)
        relative = Path("linker") / source_path.name
        destination = (self._project_root / relative).resolve()
        try:
            destination.relative_to(self._project_root.resolve())
            destination.parent.mkdir(parents=True, exist_ok=True)
            if destination.exists() and not messagebox.askyesno(
                "Replace linker script?",
                f"{relative.as_posix()} already exists. Replace it?",
            ):
                return
            shutil.copy2(source_path, destination)
            self._project_manifest["linker_script"] = relative.as_posix()
            embedded.save_project(self._project_root, self._project_manifest)
            _, self._project_manifest = embedded.load_project(self._project_root)
            self._refresh_tree()
            self._refresh_project_state()
            self._open_source(destination)
            self.status.set(f"Linker script selected · {relative.as_posix()}")
        except (OSError, ValueError, embedded.WorkbenchError) as exc:
            messagebox.showerror("Cannot set linker script", str(exc))

    def add_source(self) -> None:
        if not self._project_root or not self._project_manifest:
            messagebox.showinfo("Open a project first", "Create or open a project before adding source files.")
            return
        relative = simpledialog.askstring(
            "Add source file", "Project-relative source path (for example src/driver.c):", parent=self
        )
        if not relative:
            return
        try:
            self._project_manifest = embedded.add_source_file(self._project_root, self._project_manifest, relative)
            self._refresh_tree()
            self._open_source(embedded._resolve_project_path(self._project_root, relative))
            self._refresh_project_state()
        except (embedded.WorkbenchError, OSError) as exc:
            messagebox.showerror("Cannot add source", str(exc))

    def _on_tree_open(self, _event=None) -> None:
        selected = self.project_tree.selection()
        if not selected:
            return
        values = self.project_tree.item(selected[0], "values")
        if len(values) >= 2 and values[0] in ("source", "linker") and self._project_root:
            try:
                self._open_source(embedded._resolve_project_path(self._project_root, values[1]))
            except (embedded.WorkbenchError, OSError) as exc:
                messagebox.showerror("Cannot open source", str(exc))

    def _open_source(self, path: Path) -> None:
        if path.stat().st_size > 8 * 1024 * 1024:
            raise embedded.WorkbenchError("Source file exceeds the 8 MiB editor limit")
        try:
            source = path.read_text(encoding="utf-8")
        except (OSError, UnicodeError) as exc:
            raise embedded.WorkbenchError(f"Cannot open source file: {exc}") from exc
        self.source_editor.delete("1.0", "end")
        self.source_editor.insert("1.0", source)
        self._source_path = path.resolve()
        self.source_label.set(str(path.relative_to(self._project_root)) if self._project_root else str(path))
        self.tabs.select(0)

    def save_source(self) -> bool:
        if not self._project_root or not self._source_path:
            return False
        try:
            self._source_path.relative_to(self._project_root.resolve())
            source = self.source_editor.get("1.0", "end-1c")
            if len(source.encode("utf-8")) > 8 * 1024 * 1024:
                raise embedded.WorkbenchError("Source file exceeds the 8 MiB editor limit")
            self._source_path.write_text(source, encoding="utf-8", newline="\n")
            self.status.set(f"Saved source · {self._source_path.name}")
            return True
        except (ValueError, OSError, embedded.WorkbenchError) as exc:
            messagebox.showerror("Cannot save source", str(exc))
            return False

    def start_build(self) -> None:
        if not self._project_root:
            return
        if self._build_busy:
            return
        if self._source_path and not self.save_source():
            return
        try:
            embedded.load_project(self._project_root)
        except embedded.WorkbenchError as exc:
            messagebox.showerror("Project validation failed", str(exc))
            return
        project_root = self._project_root
        cancel_event = threading.Event()
        self._build_busy = True
        self._build_cancel = cancel_event
        self.build_button.configure(state="disabled")
        self.cancel_button.configure(state="normal")
        self.status.set("Building Embedded C project…")
        self._append_build("\n=== Pytyliki Embedded C build started ===\n")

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
        self._run_host("Bounded measurement suite", ["--suite", "--repeat", "3", "--json"], 180)

    def _run_host(self, label: str, args: list[str], timeout: int) -> None:
        if self._busy:
            return
        if not self._cli:
            messagebox.showerror("Pytyliki CLI unavailable", "Build the native CMake workbench target to enable host inspection.")
            return
        self._busy = True
        self.status.set(f"Running {label.lower()}…")
        self._append_host(f"\n$ pytyliki {' '.join(args)}\n")

        def worker() -> None:
            try:
                completed = subprocess.run(
                    [self._cli, *args],
                    capture_output=True, text=True, encoding="utf-8",
                    errors="replace", timeout=timeout, check=False, shell=False,
                )
                self._results.put((label, completed.returncode, completed.stdout, completed.stderr))
            except subprocess.TimeoutExpired:
                self._results.put((label, 124, "", f"Command exceeded the {timeout}s time limit."))
            except OSError as exc:
                self._results.put((label, 127, "", f"Could not start native CLI: {exc}"))

        threading.Thread(target=worker, name="pytyliki-host-cli", daemon=True).start()

    def _poll_results(self) -> None:
        try:
            while True:
                label, code, stdout, stderr = self._results.get_nowait()
                self._busy = False
                self.status.set(f"{label}: {'complete' if code == 0 else f'exit {code}'}")
                if stdout:
                    try:
                        self._last_json = json.loads(stdout)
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
    if not app._cli:
        print("PYTYLIKI_DESKTOP_PACKAGE_SMOKE: native CLI is missing", file=sys.stderr)
        return 1
    return app._smoke_commands()


if __name__ == "__main__":
    if "--smoke-test" in sys.argv:
        raise SystemExit(run_package_smoke_test())
    PytylikiWorkbench().mainloop()
