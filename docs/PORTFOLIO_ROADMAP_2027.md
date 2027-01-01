# Pytyliki — Portfolio Roadmap 2027

**Task:** 2027-01-01-portfolio-roadmap-auto-realization
**Role:** C11 systems workbench, hardware discovery and bounded native diagnostics.

## Baseline
Pytyliki owns read-only processor/memory discovery, bounded measurements, static source diagnostics, arenas/pools and versioned native C ABI. Reaper owns higher-level workflow policy. Hardware-facing work stays explicit and bounded.

## Stages
1. **P0 — Reproducible baseline.** Inventory CMake targets, compiler profiles, tests, diagnostics and ABI surfaces. Record compiler, flags, host, seed and workload with each measurement. Gate: clean build and CTest on each declared host lane.
2. **P1 — Stable diagnostics.** Consolidate error IDs, source coordinates, severity, remediation hints and machine-readable output. Keep inspection static. Gate: positive, malformed-input, boundary and stable-code regression tests.
3. **P2 — Bounded measurements.** Add workload budgets, cancellation, overflow guards and repeatable fixtures. Gate: resource ceilings and reproducible environment receipts.
4. **P3 — Native ABI / DAK bridge.** Version record layouts, alignment, error codes and compatibility. Provide diagnostics adapters without kernel/device write authority. Gate: ABI layout, mismatch-denial and cross-platform tests.
5. **P4 — Robustness.** Fuzz parsers, test allocation failures and verify bounded output/cleanup. Gate: reproducible corpus and sanitizer lane.
6. **P5 — Release.** Reproducible packages, checksums, toolchain manifests and hardware-profile notes. Gate: verified artifacts and documented target matrix.

## First slice
Inventory the real hardware/ABI surface; normalize unstable diagnostics; add a bounded workload golden fixture; wire narrow tests into existing CI.

## Cross-repository boundaries
Reaper owns policy and portfolio receipts. DAK owns OS mechanisms. OPlague owns authorized device-package management. Builder-UPT owns guarded build execution and artifact hashes.

## Completion
A stage is verified only when implementation, tests and a revision-bound receipt agree. A benchmark without its environment is not evidence.