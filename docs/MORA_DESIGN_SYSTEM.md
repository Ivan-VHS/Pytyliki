# Mora Revival · Pytyliki

Pytyliki's Win32 workstation reads its desktop page, surface, header, log, selection, border and primary-action colors from `src/mora_theme.h`. The shared neutral surfaces align with DuckOS Imperial Noir & Glass; the processor/telemetry layer keeps its specialist cyan measurement identity.

## Semantic surfaces

| Role | Dark | Warm light |
|---|---|---|
| Workspace | `#050505` | `#F7F1E6` |
| Header | `#070707` | walnut `#231911` |
| Panel | `#101010` | `#FFFDF8` |
| Main text | `#FFFFFF` | `#2B2118` |
| Supporting text | `#D8D8D8` | `#514334` |
| Metadata | `#A3A3A3` | `#6D5E4E` |
| Primary action | `#FFD700` | `#805400` |
| Hover / focus | `#FFE36E` | `#966B24` |
| Critical | `#FF7777` | `#A63D36` |
| Structural edge | `#343434` | `#D6C6AE` |

## Visual foundation

The current default maps to near-black canvas/header, graphite work surfaces, white content and gold focus/primary action. Success, warning, error and information roles remain distinct and are always accompanied by explicit labels or symbols. Legacy `MORA_AMBER_*` macro names remain in place to avoid breaking native call sites; their values now represent the current desktop foundation.

## Implementation map

| Surface | Mora token |
|---|---|
| Main page | dark/light page |
| Window header | dark/light header |
| Input panels | dark/light surface |
| Log output | dark/light log |
| Primary actions | gold brand |
| Hover and keyboard selection | brand hover / selection |
| Borders | shared semantic border |

## Behavior and safety

The CPU measurement paths, benchmarks, reports, C11 execution, worker behavior, command IDs, source review and read-only safety boundaries are unchanged. Theme and motion remain presentation-only. Do not add browser blur, parallax or animation to precision controls or processor operations. Preserve native keyboard, DPI and text scaling.
