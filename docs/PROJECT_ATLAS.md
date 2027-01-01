# Project Atlas — Pytyliki

> A single navigation and delivery map for the Workbench, native measurement core, evidence records and verification path.

**Mission.** Native C11 processor diagnostics and repeatable measurement toolkit with a desktop Workbench, bounded benchmark workloads and evidence-backed comparisons.

## Start here
[README](README.md) · [Architecture](ARCHITECTURE.md) · [Getting Started](GETTING_STARTED.md) · [Control Center](control-center/index.html) · [Knowledge graph](.knowledge/graph.json) · [CI](https://github.com/Ivan-VHS/Pytyliki/actions)

## End-to-end measurement path

The atlas shows the intended operator journey from session setup to a comparable, evidence-backed result. A listed module is not automatically proof that every future capability is complete.

```mermaid
flowchart LR
    N0["Workbench / operator session"]
    N1["Architecture and host profile"]
    N2["Measurement engine"]
    N3["Bounded CPU workloads"]
    N4["Evidence receipts"]
    N5["Compatible run comparison"]
    N6["Conformance and CI"]
    N0 --> N1
    N1 --> N2
    N2 --> N3
    N3 --> N4
    N4 --> N5
    N5 --> N6
```

| Stage | Source | Responsibility |
|---|---|---|
| Workbench / operator session | [`desktop/pytyliki_desktop.py`](desktop/pytyliki_desktop.py) | Project workspace, runbooks and result review. |
| Architecture and host profile | [`src/architecture_atlas.c`](src/architecture_atlas.c) | CPU facts and host context used to qualify a run. |
| Measurement engine | [`src`](src) | Clock, warm-up, repetitions, affinity and measurement control. |
| Bounded CPU workloads | [`src/cpu_suite.c`](src/cpu_suite.c) | Deterministic workloads with explicit inputs and checksums. |
| Evidence receipts | [`src/evidence_record.c`](src/evidence_record.c) | Capture parameters, environment, versions, hashes and validity. |
| Compatible run comparison | [`scripts/compare_benchmarks.py`](scripts/compare_benchmarks.py) | Compare only compatible workloads and host conditions. |
| Conformance and CI | [`conformance`](conformance) | Validate declared contracts and keep required verification visible. |

## Component constellation

The [Control Center catalogue](control-center/catalog.json) is the authoritative component inventory and maturity register. It links Workbench, native CLI, benchmark suite, host profile, measurement engine, receipt store, comparison tools, CMake build, conformance, design system and CI.

The source-of-truth catalogue also carries per-component maturity labels. Keep **primary**, **host**, **partial**, **docs** and **tool** distinct; do not promote a module because it appears in this diagram.

## Verification route

- `python control-center/validate.py` — validate the interactive component catalogue.
- `python tools/verify_repository_completeness.py` — validate repository completeness contracts.
- `cmake -S . -B build -DBUILD_TESTING=ON` and `cmake --build build --config Release` — configure and build the native targets.
- `ctest --test-dir build -C Release --output-on-failure` — execute the configured native tests.

For performance claims, preserve the workload, bounds, machine context, validity flags and receipt hash. A benchmark result without compatible conditions must not be presented as a like-for-like comparison.

---
*Atlas schema: v1 · Repository: `Ivan-VHS/Pytyliki` · Updated: 2026-12-27*
