# Pytyliki: C11 Processor Systems Workbench

> **Product experience:** [IVHS Modern Product System 2027](docs/IVHS_MODERN_PRODUCT_SYSTEM_2027.md)

> **Design system:** [Shared IVHS design system](design-system/README.md) · [Color](design-system/IVHS_COLOR_SYSTEM_V1.md) · [Typography](design-system/TYPOGRAPHY_SYSTEM_V1.md)


> **Experience system:** [IVHS Design System 2027](https://github.com/Ivan-VHS/Reaper/blob/chore/ivhs-experience-system-2026-12/docs/IVHS_DESIGN_SYSTEM_2027.md) · [Local product profile](docs/IVHS_EXPERIENCE_PROFILE.md)

> Portfolio map: [Ivan-VHS project portfolio](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_INDEX.md).

> **Shared experience system:** [IVHS Modern Editorial 2027](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVHS_MODERN_EDITORIAL_2027.md).
<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS engineering portfolio — Pytyliki" width="100%"></p>

**English** · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

## What it does

- Discovers CPU, memory and usable instruction-set capabilities without changing host configuration.
- Runs bounded CPU, memory and matrix workloads for local, hardware-dependent comparisons.
- Inspects supported source files with static diagnostics; inspection does not execute or rewrite the source.
- Provides bounded memory arenas, checkpoints and fixed-block pools.
- Exposes a versioned native C ABI for explicitly configured integrations.
- Includes processor, embedded and hardware-language reference workbenches.

## Technology and platforms

The native core uses C11 and CMake. Python 3 is used for supporting tools; Reaper integrations are explicit and optional. The project targets Windows and Linux, with the desktop workbench focused on Windows.

**Unified UI/UX 2026:** shared components, accessibility and motion contract; [50-pattern product UX specification](docs/UTKA_UNIFIED_UI_UX_2026.md) (design inventory, not an implementation-status claim). The current desktop shell's seven-page implementation and exact window inventory are documented in [Imperial Noir Workbench redesign](docs/PYTYLIKI_WORKBENCH_IMPERIAL_NOIR_2026.md). The desktop now uses the portfolio-wide black / chalk / signal-yellow token adapter for its work areas, controls, lists and selection states.

Requirements: CMake 3.16 or newer and a C11 compiler.

~~~bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

Optional Rust EDAC and Reaper integration features are controlled by CMake options. They are not required for the standard native build.

## Scope and limitations

Processor discovery and measurements are observational. The control-policy library validates bounded plans and admission rules; it does not reconfigure CPU topology, change affinity on its own or apply privileged host settings. Embedded profiles are reference models, not a physical-device programmer or firmware flasher.

## Documentation

- [Getting started](GETTING_STARTED.md)
- [Project contract](docs/UNIFIED_PROJECT_CONTRACT.md)
- [Architecture](ARCHITECTURE.md)

## Contributing and license

See [CONTRIBUTING.md](CONTRIBUTING.md) and [SECURITY.md](SECURITY.md). Licensing terms are in [LICENSE](LICENSE).
