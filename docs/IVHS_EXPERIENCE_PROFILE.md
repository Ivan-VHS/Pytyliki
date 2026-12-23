# Pytyliki — IVHS Experience Profile

**Product role:** C11 processor diagnostics, repeatable measurements and evidence workbench.  
**Shared authority:** [IVHS Design System 2027](https://github.com/Ivan-VHS/Reaper/blob/chore/ivhs-experience-system-2026-12/docs/IVHS_DESIGN_SYSTEM_2027.md).  
**Local detailed contract:** [UTKA Unified UI/UX 2026](UTKA_UNIFIED_UI_UX_2026.md).

## Experience direction

**Precision Instrument Lab.** Use the shared Noir / white / signal-yellow shell with compact technical navigation, stable measurement tables, clear units, exact values and a focused contextual inspector. The interface should feel like a modern instrument bench: calm, dense and immediately legible.

## Local rules

- Yellow marks selected navigation, primary actions, active measurement context and focus—not measured data.
- Preserve units, source attribution, uncertainty, bounds and raw evidence exactly. Never recolor a measurement to decorate a chart.
- Keep destructive or host-affecting actions separate from read-only diagnostics and show explicit scope before confirmation.
- Use IBM Plex Sans for technical UI and JetBrains Mono for code, paths, IDs and aligned values.
- Prefer opaque surfaces for reports, logs and measurement tables. Keep the existing native C11 / Tk workbench boundaries intact.
- Preserve the documented distinction between the bootstrap Core parser/type checker and a completed compiler/runtime.

## Primary composition

A compact application shell, task-first navigation, one dominant diagnostics/results surface and a contextual details panel. Long reports may expand into a full-width reading view. The HTML preview remains an optional presentation surface, not a substitute for the native Workbench.

## Do not

Do not add unrelated audio functionality, invent hardware capabilities, imply a diagnostic is a fix, or describe an inventory/design pattern as implemented without code and test evidence.
