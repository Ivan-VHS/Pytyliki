# Pytyliki — Unified Master Roadmap 2027

**Document ID:** PYTYLIKI-MASTER-ROADMAP/2.0.0  
**Role:** Modular native C11 systems workbench for read-only hardware discovery, bounded measurements, binary/source inspection and ABI mechanisms.

## 0. Authority and safety boundary

This is the single combined Pytyliki roadmap. Pytyliki owns native C11 mechanisms and evidence gathering. Reaper owns higher-level language/policy/orchestration. DAK owns privileged OS mechanisms and enforcement. OPlague owns device and driver-package evidence. VentuSample is the only audio/DSP product owner.

The workbench is not an OS management console. Processor discovery, source inspection, binary/file analysis and measurements are read-only by default. A plan cannot change affinity, clocks, voltage, power limits, firmware, MSRs, drivers or kernel state. Hardware evidence is distinct from a policy decision or host action.

## 1. Product architecture

One product with modular C11 core and multiple front ends: portable CLI, Win32 desktop workbench and bounded provider adapters. Shared behavior belongs in pytyliki_core; UI/CLI cannot fork domain logic. Keep portable modules separate from platform-specific Windows/Linux adapters. Public headers are small versioned module contracts. No extra services or frameworks without concrete owner and test need.

## 2. Current baseline and maturity

Documented 0.5 foundation includes native C11 core, portable CLI, Win32 GUI, bounded local CPU benchmark, CPU vendor/brand/family/model decoding, read-only heuristic source scan, JSON diagnostics, local deny-by-default role/action policy, deterministic workflow planning and Windows/Linux CI definitions. Existing source scan is heuristic and not a full parser-backed C subset.

| Track | Current boundary | Next acceptance
|---|---|---|
| Core/CLI/GUI | Shared C11 core and Windows/Linux builds | Same semantics and bounded failure handling on declared hosts
| Processor topology | Read-only Linux sysfs and Windows processor-group/topology APIs | Unknown values stay unknown; no silent topology truncation
| ISA features | Hardware presence separated from OS usability (e.g. AVX state) | Tri-state feature detection and architecture fixtures
| Processor Fabric | Graph and advisory placement contracts, 256 logical CPUs, four 64-bit affinity words | Sparse ID and NUMA/cache locality tests; no real scheduling action
| Benchmarks | Bounded deterministic workloads and measurements | Provenance, warm-up/repetition, overflow and environment metadata
| Memory/system tools | Arenas, pools, file/host metrics and bounded telemetry | Allocation failure, caps, privacy and platform adapter tests
| Source inspection | Bounded lexical heuristic | Parser-backed limited C subset, stable rule IDs and false-positive/negative fixtures
| Native ABI | Versioned C ABI/layout contracts | Size/align/offset/endian and major-version compatibility tests

## 3. Main development roadmap P0–P8

**P0 Reproducible baseline:** inventory CMake targets, compilers, platform profiles, tests, diagnostics and ABI. Record compiler/version/flags/host/workload/seed with each measurement. Gate: clean build and CTest for every declared host.

**P1 Stable diagnostics:** error registry, source coordinates, severity, remediation, JSON/human rendering and stable IDs. Gate: malformed/boundary/overflow/regression fixtures.

**P2 Bounded measurements:** processor/memory topology, workloads, cancellation, timeout, overflow guards and environment metadata. Gate: resource ceilings and deterministic workload records.

**P3 Native ABI and DAK boundary:** record layouts, alignment, errors, capability references and compatibility. Gate: ABI tests, mismatch denial and cross-platform fixture.

**P4 Workbench tools:** Process Observatory, File Integrity, Memory Insights, Runtime & Boot, IPC & Network Lab, Security Posture, Device & Storage Evidence (OPlague owner) and System Events. Gate: every action routes to a real module or remains disabled/planned.

**P5 Robustness:** fuzz parsers, allocation failures, malformed buffers, numeric extremes, bounded output and cleanup. Gate: sanitizer lane plus reproducible fuzz corpus.

**P6 Host integration:** Win32 session, DPI, accessibility, keyboard/focus, shell completion, read-only file/binary inspection and local exports. Gate: native Windows/Linux GUI/CLI smoke.

**P7 Performance and scaling:** repeatable benchmarks, allocation and cache analysis, target profiles, bounded parallelism, NUMA advisory placement and telemetry provenance. Gate: per-host workload evidence; no universal speedup claims.

**P8 Release:** reproducible native packages, checksums, toolchain manifests, license/SBOM notes, compatibility and Windows release qualification. Gate: exact candidate, artifact receipt and clean-machine smoke.

## 4. P7–P14 second-wave closure

| Wave | Workstream | Acceptance
|---|---|---|
| P7 | Stable diagnostics and error registry | Stable IDs (e.g. PYT-E0107), source location, severity and actionable description
| P8 | Self-test and repeatability | Self-test, smoke fixtures, unified option table and reproducible test plan
| P9 | Fuzz and boundary hardening | Malformed input, overflow, parser/ABI/binary limits, ASan/UBSan and allocation failure
| P10 | Measurement and telemetry evidence | Deterministic bounded workloads with host/compiler/seed provenance
| P11 | Win32 session/UI parity | Session, DPI, keyboard/focus, accessibility and scaling
| P12 | ABI/contracts/integration | Versioned C ABI/layout and DAK/Reaper adapter conformance
| P13 | Performance and packaging | Target benchmarks, reproducible Windows artifacts and manifest
| P14 | Release/compatibility | Cross-platform conformance and exact target qualification; unsupported operations remain unavailable

These stage names normalize recoverable requirements; they are not claimed as verbatim historical definitions.

## 5. Processor Fabric and control planning

Read-only topology collection keeps OS-specific CPU IDs, package/die/core/NUMA/cache relationships, online state, provider identity, generation and capture time. Linux sysfs and Windows processor-group APIs are separate adapters. Unknown parent IDs and missing attributes remain unknown. Bound topology at 256 logical processors, 128 cache records and 32 NUMA nodes; report limit errors rather than truncate silently.

Processor Fabric v2 widens affinity to four 64-bit words and preserves sparse processor IDs above 63. Advisory placement uses online/ISA/affinity/locality and load constraints; tie-breaking is deterministic. A zero pressure baseline is only a planner assumption, not live telemetry. Required-locality-unknown remains explicit.

pl_processor_control_evaluate_plan is a bounded planning/admission API. It does not pin threads or set affinity, change clocks/voltage, firmware, MSRs or drivers. A candidate revision or active revision is not activated by its plan.

## 6. Workbench capability catalogue

The integrated catalogue lists 96 unique top-level capability IDs plus four nested supplemental actions across eight application surfaces: Process Observatory (14), File Integrity (31), Memory Insights (15), Runtime & Boot (12, DAK owner), IPC & Network Lab (7), Security Posture (6, DAK/Reaper policy boundary), Device & Storage Evidence (8, OPlague owner) and System Events (3). The old standalone utility catalogue is retired; historical names are provenance only, not active CLI/UI commands.

Eight top-level capabilities have current or partial source-level evidence: host health monitoring, memory pressure/swap summary, file comparison, file-signature inspection, empty-file review, line-ending review and BOM/control-byte inspection (with the host health group counted separately as the source-backed capability set). All other rows remain planned/routed unless the named source, tests and platform evidence prove them.

Inspection is read-only. File compare uses bounded buffers and scans streams; file inspection recognizes only explicitly implemented signatures and does not authenticate a publisher or fully parse every executable format. No file is patched, renamed, deleted or overwritten by inspection.

## 7. The 66-rule autonomy and modularity contract

Preserve the six areas from ARCHITECTURE_66: one modular C11 product/core; bounded autonomy; discover→analyze→plan→verify→promote lifecycle; independent modules and integrations; resource governance; security/integrity/recovery; quality and evolution. The 66 rules are normative guardrails, not 66 completed features.

Every subsystem must be independently understandable and testable, dependencies acyclic, public interfaces versioned, external code pinned/licensed, workloads bounded, planning separate from execution, authorization explicit, errors observable, recovery reversible, and CI/maintainer review required before promotion. Unknown telemetry is not false; unavailability is not zero.

## 8. Domain-specific constraints

- Clinical workflow metadata/template ideas are not clinical decision support or recommendations. Any future clinical workflow requires source registry, jurisdiction/version provenance, clinical expert approval, privacy/regulatory review and separately approved use case.
- Hardware control, firmware, voltage, clocks, registers and driver writes remain prohibited from ordinary workbench flows.
- E2K/Elbrus and other ISA work is a target profile, not a support claim; require a real compiler, hardware and repeatable benchmarks.
- Audio/DSP source and plugins were retired from Pytyliki; VentuSample owns audio end to end.
- OPlague owns device/driver-package inspection; DAK owns privileged device lifecycle.

## 9. Source register and verification

- docs/ROADMAP.md — milestones 0.5–0.8, source analysis, IR, repository integration and clinical-workflow gates.
- docs/AUTOMATION_ROADMAP.md — 20 automation workstreams and safe CI/recovery controls.
- docs/PROCESSOR_CONTROL_PLAN.md — bounded non-privileged planning API.
- docs/PROCESSOR_FABRIC_IMPLEMENTATION_V2.md — topology collection, graph, NUMA/cache placement and typed resources/DMA ownership.
- docs/WORKBENCH_CAPABILITIES_V1.md and catalogs/workbench-capabilities.v1.json — 96 capability IDs, eight workbench surfaces and disabled plans.
- docs/ARCHITECTURE_66.md — one-product/modular-core and 66 engineering invariants.
- docs/UNIFIED_PROJECT_CONTRACT.md — capability/interface/safety/validation maturity semantics.
- docs/PORTFOLIO_ROADMAP_2027.md — previous summary, now compatibility index.
- README.md, CMake targets, tests and CI workflows — native usage and acceptance.

Candidate local lane: CMake configure/build plus CTest on Windows and Linux, automation roadmap validator, sanitizer/fuzz tests and GUI smoke on supported desktop target. A workflow definition or previous CI run is not a pass on the current PR head.