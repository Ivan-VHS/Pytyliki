# Pytyliki: C11 Processor Systems Workbench

> **Project Atlas:** [Interactive module explorer](PROJECT_ATLAS.html) · [Architecture map](PROJECT_ATLAS.md) · [Control Center](control-center/index.html)

Pytyliki is the low-level systems language track of the Ivan-VHS ecosystem and a local processor-systems workstation built around a focused C11 core. It brings hardware discovery, repeatable CPU and memory measurements, source diagnostics and numerical tools into one deliberate workspace—so you can move beyond a spec sheet and work with evidence from the machine in front of you. The current C11 core and bounded syntax surfaces do not yet constitute a complete end-to-end Pytyliki compiler or physical hardware backend.

<p align="center"><strong>Native C11 workstation for host inspection, bounded measurements, and Embedded C workflows.</strong></p>
<!-- README_LANGUAGE_SWITCHER -->
<p align="center">[English](README.md) · [简体中文](README.zh-CN.md) · [Русский](README.ru.md) · [Українська](README.uk.md)</p>
<!-- /README_LANGUAGE_SWITCHER -->

Compact navigation by function; all source paths remain unchanged.

- **Core:** [src/](src/) · [include/](include/) · [adapters/](adapters/) · [native/](native/)
- **Apps:** [desktop/](desktop/) · [control-center/](control-center/) · [ui/](ui/) · [mobile/](mobile/) · [mini-apps/](mini-apps/)
- **Contracts:** [contracts/](contracts/) · [schemas/](schemas/) · [data/](data/) · [spec/](spec/) · [language/](language/) · [reaper/](reaper/)
- **QA + docs:** [tests/](tests/) · [conformance/](conformance/) · [fixtures/](fixtures/) · [examples/](examples/) · [docs/](docs/)
- **Design + integration:** [assets/](assets/) · [design-system/](design-system/) · [integrations/](integrations/) · [federation/](federation/) · [frameworks/](frameworks/)
- **Engineering:** [.github/](.github/) · [cmake/](cmake/) · [scripts/](scripts/) · [tools/](tools/) · [.architecture/](.architecture/) · [.vhs/](.vhs/)
## What Pytyliki does

![PYTYLIKI — visual concept board](docs/uiux/concept-board.svg)

> **Visual concept:** [Open board](docs/uiux/concept-board.svg) · [Refresh specification](docs/uiux/CONCEPT_REFRESH_2026.md) — concept reference, not a live build screenshot.

**Unified UI/UX 2026:** shared components, accessibility and motion contract; [50-pattern product UX specification](docs/UTKA_UNIFIED_UI_UX_2026.md) (design inventory, not an implementation-status claim). The current desktop shell's seven-page implementation and exact window inventory are documented in [Imperial Noir Workbench redesign](docs/PYTYLIKI_WORKBENCH_IMPERIAL_NOIR_2026.md).

- Read CPU topology, memory, and reported ISA capabilities.
- Build and inspect the Duck System Suite: 563 stable user-space program IDs, with native, DAK-delegated, and specified maturity states kept explicit.
- Run bounded CPU, memory, and numerical measurements with checksums.
- Provide a SIMD/parallel CPU Software GPU with depth/blend rasterization, plus optional native CUDA Driver API, Vulkan and Direct3D 12/WARP providers.
- Inspect results as versioned pytyliki.report.v1 JSON.
- Work with Embedded C projects, targets, builds, and linker memory reports.

The repository includes a bounded, function-first Pytyliki Core frontend and an experimental native compiler bootstrap. The frontend checks explicit function signatures, intrinsic types, effects, acyclic calls, atomic ordering, constant bit ranges and limited compile-time data generation. The compiler currently lowers one pure scalar function to x86_64 and can emit raw code, ELF64/SysV or COFF64/Win64 objects without LLVM.

This is a **partial C11 bootstrap slice**, not a complete or self-hosted compiler/runtime: general CFG, calls, linear-scan allocation, emitted relocation sections, unwind metadata and the checked-result ABI are not implemented yet. See the [native compiler v1 boundary](docs/PYTYLIKI_NATIVE_COMPILER_V1.md). The existing KREMNIY hardware/layout profile remains separate.

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml)
[![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml)
[![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)



## Repository handbook

Russian-language manual: [start here](docs/handbook/index.md) · [learning path](docs/handbook/LEARNING_PATH.md) · [architecture](docs/handbook/ARCHITECTURE_MAP.md) · [quality gates](docs/handbook/QUALITY_AND_COMPLETION.md).

## Desktop application

> Portfolio map: [Ivan-VHS project portfolio](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVAN_VHS_PORTFOLIO_INDEX.md).

> **Shared experience system:** [IVHS Modern Editorial 2027](https://github.com/Ivan-VHS/Reaper/blob/main/docs/IVHS_MODERN_EDITORIAL_2027.md).
<p align="center"><img src="assets/ivan-vhs-brand.svg" alt="Ivan-VHS engineering portfolio — Pytyliki" width="100%"></p>

**Ivan-VHS brand standard:** use the shared `assets/ivan-vhs-brand.svg` lockup and keep the repository's first-party identity consistent with this standard.

**English** · [Українська](README.uk.md) · [Русский](README.ru.md) · [简体中文](README.zh-CN.md)

## What it does

- Discovers CPU, memory and usable instruction-set capabilities without changing host configuration.
- Runs bounded CPU, memory and matrix workloads for local, hardware-dependent comparisons.
- Inspects supported source files with static diagnostics; inspection does not execute or rewrite the source.
- Provides bounded memory arenas, checkpoints and fixed-block pools.
- Exposes a versioned native C ABI for explicitly configured integrations.
- Includes processor, embedded and hardware-language reference workbenches.

- [Function-first Core v1 specification](docs/PYTYLIKI_FUNCTION_FIRST_CORE_V1.md)
- [Native compiler integration v1](docs/PYTYLIKI_NATIVE_COMPILER_INTEGRATION_V1.md)
- [Function-first source example](examples/function-first/core_primitives.ptl)
- [Native compiler v1 and CLI](docs/PYTYLIKI_NATIVE_COMPILER_V1.md)
- [Native compiler examples](examples/native-compiler/)
- [Language maturity and feature boundaries](docs/FEATURES.md)

The native core uses C11 and CMake. Python 3 is used for supporting tools; Reaper integrations are explicit and optional. The project targets Windows and Linux, with the desktop workbench focused on Windows.

**Unified UI/UX 2026:** shared components, accessibility and motion contract; [50-pattern product UX specification](docs/UTKA_UNIFIED_UI_UX_2026.md) (design inventory, not an implementation-status claim). The current desktop shell's seven-page implementation and exact window inventory are documented in [Imperial Noir Workbench redesign](docs/PYTYLIKI_WORKBENCH_IMPERIAL_NOIR_2026.md). The desktop now uses the portfolio-wide black / chalk / signal-yellow token adapter for its work areas, controls, lists and selection states.

Requirements: CMake 3.16 or newer and a C11 compiler.

~~~bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

Optional Rust EDAC and Reaper integration features are controlled by CMake options. They are not required for the standard native build.

The Pytyliki Core frontend is a bounded bootstrap parser/type checker, not yet a native compiler or runtime. Embedded MMIO/DMA examples are test models; no physical hardware programmer is included. Optional GPU providers require the matching SDK/loader/driver, and each reports its actual device class; the current Vulkan/D3D12 adapters provide device/resource/transfer operations, not yet complete general graphics pipelines. Measurements describe the tested host and run.

**Explore:** [Architecture](docs/ARCHITECTURE.md) · [Feature boundaries](docs/FEATURES.md) · [Workbench guide](docs/EMBEDDED_WORKBENCH_V1.md) · [Releases](https://github.com/Ivan-VHS/Pytyliki/releases) · [License](LICENSE)
## Repository Atlas

A generated map of the product surfaces, module roots, architecture registries, entry points, tests and CI delivery paths.

Run `python tools/repository_atlas.py` to create `ATLAS.html` (interactive dashboard) and `ATLAS.md` (GitHub-renderable map). Run `python tools/repository_atlas.py --check` to validate discovered architecture JSON files.

The **Repository Atlas** GitHub Actions workflow publishes both reports as a downloadable artifact on pushes to `main`; it can also be started manually from Actions.

## Visual help and quick reference

Open the [Visual Help Atlas](VISUAL_HELP_ATLAS.md) for a compact project overview, the relevant visual reference or screenshot, a workflow diagram, first steps, and troubleshooting links.


## Growth and search visibility

| Option | Default | Purpose |
|---|---:|---|
| BUILD_TESTING | Project default | Configure test targets |
| PYTYLIKI_ENABLE_SANITIZERS | OFF | Enable ASan and UBSan with GCC or Clang |
| PYTYLIKI_ENABLE_RUST_EDAC | OFF | Enable the optional read-only Linux EDAC adapter |
| PYTYLIKI_BUILD_LEGACY_WIN32_GUI | OFF | Opt in to the superseded Win32 GUI source; it is not part of the supported workbench |
| REAPER_SOURCE_DIR | Empty | Explicit local Reaper checkout for the optional PytyRe bridge |

Optional peer integrations are not downloaded automatically. Supply a trusted local source path when enabling one.

## Architecture and documentation

- [Architecture](docs/ARCHITECTURE.md)
- [Feature matrix and implementation boundaries](docs/FEATURES.md)
- [First build and result interpretation](docs/ONBOARDING.md)
- [Security and trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md)
- [Documentation index](docs/README.md)
- [Contributing](CONTRIBUTING.md)

Pytyliki is distributed under [Apache-2.0](LICENSE).

## Shared visual system

This repository follows the [IVHS Triad 22 color system](design-system/IVHS_COLOR_SYSTEM_V1.md). Validate the canonical 22-color token contract with `python design-system/validate_palette.py`.


## New contributor resources

- [Getting started](GETTING_STARTED.md) — build, run, and verify the first supported workflow.
- [FAQ](FAQ.md) — answers to common beginner questions and project boundaries.

## Human Agency

[Human Agency implementation and verification](docs/HUMAN_AGENCY_V1.md)
