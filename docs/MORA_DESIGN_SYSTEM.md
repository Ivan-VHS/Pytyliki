# MORA — Pytyliki native visual adapter

Pytyliki uses the shared MORA 2026 semantic system through native Win32 drawing. The source token contract is `mora/fds-uptown-bounce.tokens.v1.json`; its presentation specification is `docs/MORA_FUTURE_DIRTY_SWAG_UPTOWN_BOUNCE_2026.md`.

## Dark and light profiles

- MORA Dark: `#050505` canvas, `#070707` header, `#111315` controls, `#1A1C20` raised planes, white/mineral text, `#FFD700` primary command accent.
- MORA Light: `#F4F1E8` canvas, `#231911` walnut header, `#FFFDF8` panels, `#EAE4D8` raised planes, dark mineral text and `#805400` accessible action accent.
- Critical actions use a deep red surface; success, warning, failure and information use separate semantic roles and visible text.

The native window and owner-drawn buttons use small corner radii, a thin top highlight and a darker lower edge. No backdrop blur is required; solid surfaces remain authoritative.

## Native ownership and constraints

The GUI remains a Windows native workstation. UI colors, focus and motion stay outside CPU measurement, C11 workers, FFI, benchmark and processor paths. The processor inventory remains read-only. Preserve command IDs, shortcut routing, DPI awareness, local settings and all ABI contracts. The existing legacy Amber/Dark macros are aliases to MORA Dark; MORA Light has its own explicit RGB definitions.

## Accessibility

Normal text targets 4.5:1 contrast, primary body copy targets 7:1 where practical, and controls retain keyboard focus and the 44 px preferred target. Reduced Motion and Eco override Expressive Motion; no motion is introduced into precision controls or measurement work.
