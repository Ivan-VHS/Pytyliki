# Pytyliki UI/UX system — supported Workbench

**Supported frontend:** one native Tk/ttk application in `desktop/pytyliki_desktop.py`, backed by the C11 `pytyliki-workbench-cli`. The retired Win32 Processor Systems Workstation is not a supported product surface and must not be recreated.

## Product hierarchy

The application is one main window with seven in-window work areas: Overview, Processor, Measurements, Reports, Console, Capabilities and Settings. Navigation changes the current work area; it does not open duplicate workbench windows. The persistent hierarchy is task-first: identify the host, select a supported operation, configure bounded work, inspect actual output and preserve report provenance.

See [UI_UX_2026_CONVERGENCE.md](UI_UX_2026_CONVERGENCE.md) for shared semantic tokens, accessibility, responsive behavior and motion budgets. Native Win32 and product-specific constraints above remain authoritative.


## Technical Atlas adapter

The shared [Ivan-VHS Technical Atlas Visual System](https://github.com/Ivan-VHS/DAK/blob/main/docs/TECHNICAL_ATLAS_VISUAL_SYSTEM_V1.md) supplies the grid, type, semantic states and light/dark color roles. Pytyliki keeps its processor-workstation hierarchy and opaque numeric/log surfaces; the new palette is presentation-only. The existing live Win32 screenshot workflow remains the source of README captures.
