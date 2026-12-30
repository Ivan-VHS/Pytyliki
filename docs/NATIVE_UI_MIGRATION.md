# Native UI migration — Pytyliki

**Branch:** `native-ui/migration-20261228`  
**Inventory:** 5 HTML, 14 CSS, 14 JavaScript, 3 TypeScript files.

## HTML entry points

- `PROJECT_ATLAS.html` — generated project map; source of truth remains `project-atlas/atlas.json`.
- `control-center/index.html` — repository catalogue and embedded-app selector.
- `docs/resource-allocation-500-uah.html` — interactive budget-model demonstration.
- `mini-apps/index.html` — mini-app catalogue.
- `site/index.html` — public product page.

## Native destination

- **C11 / Win32:** extend the existing native Workbench and function-access GUI under `native/function_access/`; keep its registry and action catalog as the source of truth.
- **C11 core:** expose diagnostics, bounded measurements, reports and Embedded C operations through typed APIs; UI code must not duplicate those rules.
- **Docs and atlas:** move explanatory content to Markdown and keep machine-readable data in JSON. Convert previews to SVG/PNG assets, not embedded browser surfaces.

## Migration rules

1. No WebView, WebEngine, embedded browser, or HTML-to-native wrapper in the shipped Workbench.
2. Preserve search, filters, selected-project state, safe-launch boundaries and file/export behavior.
3. Keep the budget page explicitly a local demonstration; it must not imply bank access.
4. Do not delete an HTML page until its native replacement has matching behavior and a passing smoke test.

**Status:** inventory complete; native target identified; remaining pages are legacy until their individual replacements are verified.
