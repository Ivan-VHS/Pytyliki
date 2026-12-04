# NEXT-10 — Pytyliki visual profile 2026

## Outcome
Upgrade the native measurement workstation's visual surfaces with MORA 2026 industrial-luxury hierarchy while preserving processor identity, measured data and Win32 behavior.

## Ten stages
1. **Audit native surfaces** — trace src/ui_theme.h, src/mora_theme.h, call sites, resize/DPI behavior and UI tests; gate: every consumed token is mapped.
2. **Resolve token ownership** — map portable MORA values to Win32 macros without breaking compatibility aliases; gate: no duplicate or conflicting source of truth.
3. **Instrument frame hierarchy** — title, module navigation, parameter area, evidence area and log; gate: each zone has a distinct role.
4. **Tune density** — 4 px grid and readable tabular telemetry; gate: measurement labels and units remain legible.
5. **Focus and keyboard pass** — selected rows, focus ring, menu and button states; gate: complete keyboard route.
6. **Material limits** — opaque measurement surfaces, restrained edge light, no blur over data; gate: data contrast unaffected.
7. **Evidence semantics** — Unknown, Not measured, Stale, Partial and Simulated; gate: no fabricated numeric state.
8. **Native scaling** — 100–200% DPI/text scaling and resize; gate: no clipped labels or unreachable controls.
9. **Validation** — visual canon, native tests and build where toolchain exists; gate: exact command/result recorded.
10. **Capture and PR** — real workstation screenshot and reviewable branch; gate: concept assets are not described as real capture.

## Known / Inferred / Unknown
- Known: native Win32 theme headers and measurement-specific visual profile exist.
- Inferred: additive semantic token updates are safer than a broad layout rewrite.
- Unknown: current native screenshot and full local build/test availability.

## Boundaries
No animation in precision operations; no changes to CPU measurement, workers, ABI, reports or evidence provenance.
