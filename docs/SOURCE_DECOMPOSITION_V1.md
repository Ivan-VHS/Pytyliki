# Pytyliki source decomposition v2

**Status:** seven-owner C11 core compilation split; duplicate translation-unit ownership gate added; audio-owned code removed from Pytyliki.  
**Compatibility:** `pytyliki_core` remains the public aggregate and `pytyliki_ffi` remains the versioned native boundary.

## 1. Core ownership groups

| CMake OBJECT target | Canonical responsibility | Selected owner notes |
|---|---|---|
| `pytyliki_foundation_objects` | embedded boundary, low-level contracts, native foundations, core buffers and error implementation | `src/errors.c` is owned here only. |
| `pytyliki_processor_objects` | processor API, facade, catalog, CPU suite and hardware rules | Processor discovery and capability evidence have one owner. |
| `pytyliki_compute_objects` | compute operations, metric geometry/registry and accelerator/system kernels | No audio render-profile source is part of this group. |
| `pytyliki_measurement_objects` | measurement engine | Owns measurement mechanics, not domain-specific audio workloads. |
| `pytyliki_flow_runtime_objects` | backend runtime, flow contract, PFL dependency, pipeline/policy, transactions, snapshots, arrays and workframes | One bounded local runtime contract. |
| `pytyliki_evolution_objects` | improvement/evolution, APSIA, syntax, Berry, MTTE, Ironclad, Forge66, Trimatrix and linguistic systems | `src/godra.c` and `src/hmga_v3.c` are owned here only. |
| `pytyliki_native_contract_objects` | ABI layout, evidence, integrity, hardware resources, processor control/evidence/topology and native platform contracts | Must not recompile foundation or evolution source files. |

## 2. Single-source ownership gate

The root `CMakeLists.txt` enumerates the seven OBJECT groups and resolves every registered source path. If a C file appears in more than one group, configuration stops with a fatal error naming the path and conflicting group.

The first audit found repeated ownership of:

- `src/errors.c` — retained in the foundation group only;
- `src/godra.c` — retained in the evolution group only;
- `src/hmga_v3.c` — retained in the evolution group only.

The native-contract group no longer compiles those translation units. This is an ownership correction, not a rewrite of their algorithms or public APIs.

## 3. Independent leaves and compatibility

The memory leaf owns typed views, checked slices, arenas, checkpoints and fixed-block pools. Other narrow native leaves retain their existing boundaries (division, locale tags, QCS, exact/numeric helpers, trace, budget, self-product, architecture catalogue, software compute and offline tensor).

`pytyliki_core` aggregates the core OBJECT groups and publicly links required leaves to preserve the established consumer link contract. `pytyliki_ffi` depends on the aggregate core and preserves the versioned C ABI. Further conversion of OBJECT groups into independent static libraries requires include/symbol graph evidence, direct module tests and a verified acyclic link graph.

## 4. Audio ownership retirement

Audio-specific render-profile and workload-budget code was removed from Pytyliki:

- `src/audio_render_profile.c/.h`;
- `src/audio_workload_budget.c/.h`;
- their dedicated CTest source files;
- their CMake core-source and test registrations.

Audio production, sample generation, DSP, audio render planning and audio workload policy belong to **VentuSample**. Pytyliki may publish generic CPU/memory capability evidence through its normal measurement contracts, but it must not own audio-specific policy or an audio engine.

## 5. Verification gates

- Configure the exact PR checkout with `cmake -S . -B build -DBUILD_TESTING=ON`; the unique-source-owner gate must pass.
- Build the native aggregate and FFI with the repository's supported compiler matrix.
- Run the full configured CTest suite, including the native leaves.
- Run sanitizer configuration for supported GCC/Clang builds.
- Verify ABI layout and diagnostics compatibility for existing consumers.
- Do not claim that Python compatibility/support tools, every backend or all native submodules have been retired merely because the core object split succeeds.

The public aggregate remains in place until each independently extracted replacement passes direct tests and downstream integration checks.
