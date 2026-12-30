# Pytyliki: C11 Processor Systems Workbench

**Know your machine. Measure within explicit bounds. Trust only traceable evidence.**

Pytyliki is a local processor-systems workstation built around a native C11 core. It turns machine discovery, bounded measurements and source inspection into structured results that can be reproduced, compared and inspected.

Its design principle is simple: **observe → measure → explain**. Every capability has a declared scope; a reference contract is never presented as a shipped hardware feature.

[Quick start](docs/ONBOARDING.md) · [Features and maturity](docs/FEATURES.md) · [Architecture](docs/ARCHITECTURE.md) · [TRACE ledger](docs/PYTYLIKI_TRACE_LEDGER_V1.md) · [Security boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Documentation index](docs/README.md)

[Technical Atlas UI standard](https://github.com/Ivan-VHS/DAK/blob/main/docs/TECHNICAL_ATLAS_VISUAL_SYSTEM_V1.md) · [Quick start](docs/ONBOARDING.md) · [Feature matrix](docs/FEATURES.md) · [TRACE ledger](docs/PYTYLIKI_TRACE_LEDGER_V1.md) · [Architecture](docs/ARCHITECTURE.md) · [Trust boundaries](docs/SECURITY_AND_TRUST_BOUNDARIES.md) · [Documentation](docs/README.md)

## Workstation visual language

The native Win32 workbench follows the shared [Technical Atlas visual standard](https://github.com/Ivan-VHS/DAK/blob/main/docs/TECHNICAL_ATLAS_VISUAL_SYSTEM_V1.md): precise technical labels, aligned measurement surfaces, blueprint-blue navigation, readable evidence tables and explicit status semantics. This presentation layer does not change the read-only hardware-inspection boundary or benchmark methodology.

- **Discover the processor.** Inspect CPU identity, logical topology, memory totals and reported instruction-set capabilities.
- **Validate usable vector state.** AVX-family availability accounts for operating-system-managed XCR0 state; reporting does not execute SIMD instructions.
- **Measure bounded workloads.** Run CPU, memory and matrix suites with explicit repeat counts, separate warm-up runs, checksums and integrity flags.
- **Preserve measurement evidence.** The TRACE ledger records validated runs and compares compatible observations without silently polling hardware or writing files.
- **Inspect source without running it.** Static diagnostics and QCS checks analyze source structure; they do not execute or rewrite the inspected program.
- **Use native foundations.** Work with typed memory views, checked slices, bounded arenas, fixed-block pools and numerical primitives.
- **Compute with Kaskad K3.** The standalone `pytyliki-k3` C11 program provides strict radix-1000 parsing, canonical formatting and checked arithmetic bounded to signed `int64`.
- **Exchange structured results.** Versioned JSON reports and the versioned C ABI use explicit schemas and caller-owned buffers.

## Delivered scope and limits

| Area | Current status | What the status means |
|---|---|---|
| C11 processor discovery, bounded CPU/memory workloads, memory and numerical primitives, static diagnostics, versioned C ABI | **DONE** | Shipped local inspection and native interoperability |
| Embedded workbench and low-level hardware contracts | **PARTIAL** | Reference contracts and fake/test backend; not physical MMIO or DMA |
| Kaskad K3 native integer engine and CLI | **IMPLEMENTED** | Exact syntax and checked arithmetic within signed `int64` |
| Offline audio analysis | **PARTIAL** | Read-only in-memory mono/stereo buffers |
| Physical device access, firmware programming and a Pytyliki source compiler | **NOT SHIPPED** | Not implied by catalogs, contracts or roadmap entries |

A feature is **DONE** only when implementation and relevant verification exist. **PARTIAL** describes only the delivered slice. **STUB**, **MISSING** and **DEPRECATED** retain their literal meanings. See the [feature matrix](docs/FEATURES.md) and [engineering gates](docs/ENGINEERING.md).

## Build and verify

**Requirements:** CMake 3.16 or newer, a C11 compiler (MSVC, GCC or Clang), and Git. The native core and CLI are portable; the desktop GUI is a Windows/Win32 application.

### Linux

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/pytyliki --profile
./build/pytyliki --suite --repeat 3
./build/pytyliki --profile --suite --repeat 3 --json
./build/pytyliki-k3 parse 50k0k
```

### Windows (MSVC)

```powershell
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pytyliki.exe --profile
.\build\Release\pytyliki.exe --suite --repeat 3
```

For sanitizer-enabled GCC/Clang builds, configure with `-DPYTYLIKI_ENABLE_SANITIZERS=ON`. Follow [CONTRIBUTING.md](CONTRIBUTING.md) for the canonical development workflow.

## Trust and safety boundaries

- Processor discovery is read-only. Pytyliki does not change CPU registers, scheduling, affinity, voltage or frequency.
- It does not install, update or reconfigure drivers, flash firmware, or modify device configuration.
- Core diagnostics are local and do not send automatic telemetry. Optional integrations require explicit selection and configuration.
- Workloads and parsers use declared bounds. A benchmark is an observation of one run on one machine, not a universal performance ranking.
- Simulated MMIO/register examples use fake or test backends. They do not establish physical hardware access.
- Imported profiles and inspected source are untrusted inputs; tools are not silently installed or launched.

## Project map

| Area | Entry point |
|---|---|
| First run and CLI workflow | [Onboarding](docs/ONBOARDING.md) |
| Capabilities and implementation status | [Feature matrix](docs/FEATURES.md) |
| Module ownership and native architecture | [Architecture](docs/ARCHITECTURE.md) |
| Measurement provenance | [TRACE ledger](docs/PYTYLIKI_TRACE_LEDGER_V1.md) |
| C ABI and report formats | [Report envelope](docs/REPORT_ENVELOPE.md) |
| Mathematical and numerical contracts | [Math index](math/README.md) |
| Design decisions | [ADRs](docs/adr/README.md) |

## Workstation interface

The image below is a capture of the Pytyliki workstation UI. It shows the host application surface; it does not imply kernel privileges or physical device-control capabilities.

![Pytyliki workstation UI screenshot](assets/screenshots/pytyliki-workstation.png)

The [workstation preview](assets/pytyliki-workstation-preview.svg) and [dashboard visual](assets/readme/dashboard.svg) provide additional interface context.

The Kaskad K3 component retains its separate Apache-2.0 provenance; the remainder of Pytyliki is distributed under the [MIT License](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md). Read [CONTRIBUTING.md](CONTRIBUTING.md) before proposing changes and use [SECURITY.md](SECURITY.md) for vulnerability reports.

**Know your machine. Measure with bounds. Trust only evidence.**
