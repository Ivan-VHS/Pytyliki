# Pytyliki motion policy — supported Tk/ttk Workbench

## Current implementation status

The supported desktop frontend is `desktop/pytyliki_desktop.py`, using Tk/ttk. The current Workbench does not expose Normal / Expressive / Reduced / Eco motion settings and does not depend on animated transitions for navigation or task completion. Do not document or recreate the retired Win32 registry preferences, owner-drawn animation controls or startup glide.

## Default rule

Prefer immediate state changes and native control feedback. Motion is optional feedback, never a carrier of essential information, status or task affordances. No perpetual animation, flashing, parallax, particles, blur overlays or decorative transitions over logs, measurements and source content.

## Requirements for any future motion change

1. Respect the operating-system reduced-motion preference where the toolkit exposes it.
2. Provide a no-motion path and test it in the running application.
3. Keep motion short, local to the changed control and non-blocking for keyboard or pointer input.
4. Cancel pending callbacks when their owning widget is destroyed.
5. Never run animation callbacks inside processor benchmarks, C11 workers, FFI or data-processing paths.
6. Include reduced-motion and normal-motion screenshots or recordings in the UI review evidence.
7. Update the UI quality policy only through a reviewed PR; do not add decorative motion as an unreviewed global default.

The UI quality floor and evidence requirements are defined in [UI_NON_REGRESSION_POLICY_V1.md](UI_NON_REGRESSION_POLICY_V1.md).
