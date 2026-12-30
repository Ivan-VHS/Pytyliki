# Pytyliki UI/UX system — supported Workbench

**Supported frontend:** one native Tk/ttk application in `desktop/pytyliki_desktop.py`, backed by the C11 `pytyliki-workbench-cli`. The retired Win32 Processor Systems Workstation is not a supported product surface and must not be recreated.

## Product hierarchy

The application is one main window with seven in-window work areas: Overview, Processor, Measurements, Reports, Console, Capabilities and Settings. Navigation changes the current work area; it does not open duplicate workbench windows. The persistent hierarchy is task-first: identify the host, select a supported operation, configure bounded work, inspect actual output and preserve report provenance.

## Visual system

- Use `desktop/native_theme.py` as the native Tk/ttk adapter for the canonical tokens in `design-system/ivhs-color-system-v1.json`.
- Support the existing dark and paper appearances; do not introduce a third ad-hoc palette.
- Keep measured values, processor identifiers, ISA evidence, status semantics and logs separate from decorative brand color.
- Use a clear 4 px base rhythm, restrained surfaces, legible labels and tabular/monospaced treatment for commands, hashes and measurements.
- Do not stretch a blank log or console region across the whole window when the current task does not require it. Maintain a readable work area and contextual details.
- Do not use a wall of equally weighted full-width buttons. Group actions by the task they perform and distinguish primary, secondary and destructive actions.

## Interaction and accessibility

- Every visible control must perform a real supported action or be visibly disabled with an explanation.
- Preserve native keyboard navigation, shortcuts, visible focus and readable text at supported scaling factors.
- Keep status understandable without color alone.
- Missing data is shown as unavailable/unknown; never invent hardware values, progress percentages or successful operations.
- UI work must not move processor benchmarks, native C11 work or data processing onto the UI event loop.

## Supported capabilities and boundaries

The desktop frontend exposes the C11 CLI's read-only processor profile and bounded CPU/memory/matrix suite, plus local report and console workflows. It does not imply firmware, clock, voltage, driver, device or system-scheduling control. A UI element must not advertise an operation until a supported backend is connected and tested.

## Mandatory change gate

Every visible UI change is subject to [DESIGN_REVIEW.md](../DESIGN_REVIEW.md) and [UI_NON_REGRESSION_POLICY_V1.md](UI_NON_REGRESSION_POLICY_V1.md). A UI-changing PR requires all eight DR attestations and a screenshot of the running application for the affected screen/state. The CI gate rejects the retired Win32 screen paths and distinctive legacy screen labels. A mockup alone is not proof of a working interface.
