# UI/UX 2026 — Pytyliki convergence

**Product:** Pytyliki Processor Systems Workstation · **Shell:** Native Win32 · **Visual system:** Mora Revival

This is an operational engineering tool, not a marketing dashboard. The most useful next task must remain obvious; diagnostics, metrics, processor actions and evidence must be legible and immediately reachable. Mora supplies the graphite/gold frame while processor and telemetry colours remain domain-owned.

## Semantic palette

| Token | Dark | Warm light | Role |
|---|---|---|---|
| page | #050505 | #F7F1E6 | Workspace |
| surface | #101010 | #FFFDF8 | Panels |
| fg | #FFFFFF | #2B2118 | Primary text |
| secondary | #D8D8D8 | #514334 | Supporting text |
| muted | #A3A3A3 | #6D5E4E | Metadata |
| brand | #FFD700 | #805400 | Primary action |
| hover / focus | #FFE36E | #966B24 | Interaction |
| danger | #FF7777 | #A63D36 | Critical state |
| border | #343434 | #D6C6AE | Structural boundary |

## Hierarchy and geometry

- Put the primary processor action and diagnostic controls first; keep logs and reports in a distinct opaque panel.
- Use the 4/8/12/16/24/32/48 px spacing scale and 44 px minimum action targets.
- Use native system typography for controls and monospace typography for logs, hashes and numeric diagnostics.
- Preserve the compact native header and responsive layout; reflow control grids rather than shrinking labels.

## Accessibility and motion

Keep keyboard navigation, visible focus, native high-DPI behavior and text scaling. Target 4.5:1 contrast for normal text and 7:1 for primary body copy where practical. Status is always expressed with text/symbol as well as color. Reduced Motion overrides Expressive Motion; Eco suppresses nonessential effects. Motion never enters benchmark, C11 worker, FFI or DSP paths.

## Product-specific boundaries

Pytyliki's source-review and processor interfaces remain read-only where specified. No browser-only blur, parallax, external stylesheet or animated treatment is introduced into precision controls. This document states design and test targets; manual monitor review remains a release acceptance item.
