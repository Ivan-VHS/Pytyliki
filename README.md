# Pytyliki

<p align="center"><strong>Native C11 workstation for host inspection, bounded measurements, and Embedded C workflows.</strong></p>
<p align="center">[English (US)](README.md) · [Українська](README.uk.md) · [简体中文](README.zh-CN.md) · [Русский](README.ru.md)</p>

<p align="center"><img src="assets/pytyliki-workstation-preview.svg" alt="Pytyliki Workbench" width="100%"></p>

[![C11 CI](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/ci.yml) [![Desktop build](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/desktop-build.yml) [![CodeQL](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml/badge.svg?branch=main)](https://github.com/Ivan-VHS/Pytyliki/actions/workflows/codeql.yml)

[Project Atlas](https://cdn.jsdelivr.net/gh/Ivan-VHS/Pytyliki@main/PROJECT_ATLAS.html) · [Machine-readable manifest](project-atlas/atlas.json) · [Atlas builder and validator](tools/project_atlas.py)

## Overview

Pytyliki combines a native C11 core, host-inspection utilities, bounded benchmark workloads, structured reports, and a Windows desktop Workbench. Its Embedded C workspace connects projects to toolchains installed and maintained by the developer. The product makes host capabilities, measurement assumptions, and limitations visible instead of reducing them to opaque benchmark scores.

## Core capabilities

- Inspect CPU topology, memory information, and ISA capabilities reported by the host.
- Run bounded CPU, memory, and numerical workloads with result checksums.
- Use a CPU-only Software GPU fallback for bounded vector/matrix calculations and RGBA8 rasterization.
- Export versioned `pytyliki.report.v1` JSON for downstream inspection.
- Manage Embedded C projects, targets, build profiles, and linker memory reports.

## End-to-end workflow

A typical measurement session begins with host inventory, continues with a selected workload and explicit bounds, and ends with a structured report plus a checksum. Compare results only when hardware, operating conditions, build configuration, and workload parameters are understood. For Embedded C, inspect the selected target and toolchain before building; linker memory reports describe the current build, not the physical board.

## Architecture and data boundaries

The C11 core owns portable inspection and bounded measurement logic. The Workbench is the user-facing layer for reviewing host information, launching supported workloads, and managing Embedded C projects. Reports use a versioned schema so consumers can validate fields before processing them. Hardware capabilities are reported only when the host exposes evidence for them; a software fallback is never presented as a physical GPU.

### Use the report contract

The `pytyliki.report.v1` JSON format is a boundary between measurement and later analysis. Consumers should check the schema version, field presence, units, and provenance before aggregating or comparing results. Store the host context and workload configuration alongside the report. A missing hardware field means that the capability was not established by the current inspection path; it must not be silently inferred.

### Host-profile integration

The Reaper host-profile work order consumes supplied host evidence, evaluates compiler and target profiles, and plans bounded measurement workloads. It is an integration contract, not a substitute for the native Pytyliki inspection path or a guarantee that a proposed target is physically available.

## Build and test

Requires CMake and a C11 compiler such as GCC, Clang, or MSVC.

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

## Verification checklist

- Start from a clean checkout and record the revision under test.
- Configure the build with the documented compiler and options.
- Run the full test command and review warnings as well as the exit status.
- Inspect structured reports and validate their schema before downstream use.
- Repeat a measurement only after recording its inputs and environment.

## Measurement quality and reproducibility

Use reproducible workloads, explicit limits, and checksums to make measurements inspectable. Keep host inventory separate from benchmark interpretation: reported CPU features do not prove that every feature is enabled for the current process. Preserve the build configuration with each result. Treat missing telemetry as unavailable rather than filling gaps with estimated GPU, VRAM, thermal, or timing values.

## Status and limitations

The Pytyliki Core frontend is a bounded bootstrap parser/type checker, not yet a native compiler or runtime. Embedded MMIO/DMA examples are test models; no physical hardware programmer or board-specific driver is included. Measurements describe the tested host and run. A successful software test does not certify a board, firmware image, or device driver.

This README is an entry point, not a substitute for the detailed architecture, security, feature, and release documents. Feature availability depends on the checked-out revision and its configured dependencies. Consult linked source files and tests before relying on a capability in automation or production.

## Contribution guidelines

Keep changes focused and preserve the C11 portability boundary. Add a regression test for each corrected behavior, validate both accepted and rejected inputs, and update the relevant feature documentation. Do not commit generated reports tied to a personal machine, local caches, compiler binaries, credentials, or private keys. In change descriptions, state the platform and compiler used and separate verified behavior from hardware-dependent work that remains untested.

## Documentation and project map

[Architecture](docs/ARCHITECTURE.md) · [Feature boundaries](docs/FEATURES.md) · [Embedded Workbench guide](docs/EMBEDDED_WORKBENCH_V1.md) · [Reaper host-profile integration](reaper-ops/host_profile.rpr) · [Releases](https://github.com/Ivan-VHS/Pytyliki/releases) · [License](LICENSE) · [Licensing & collaboration](LICENSING_AND_COLLABORATION.md)

For a useful bug report, include the operating system, compiler/version, CMake generator, relevant configuration, exact command, exit code, and a minimal reproducer. Redact host identifiers or private project data when sharing reports publicly.

---

<p align="center"><sub>Pytyliki · Native C11 · Host inspection · Embedded C · Documentation available in four languages</sub></p>
