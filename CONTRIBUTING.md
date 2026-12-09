# Contributing to Pytyliki

Pytyliki is a C11 processor-systems and DSP workstation. Keep changes measurable, bounded and honest about which facts are detected, simulated, planned or described.

## Source of truth

- Native libraries, executables and CTest registration: `CMakeLists.txt`.
- Public C interface and ABI: versioned headers and ABI tests.
- Product scope, safety and quick start: `README.md` and focused contracts.
- Component ownership: `docs/ARCHITECTURE.md` and [ADRs](docs/adr/README.md).
- Mathematical contracts: [math index](math/README.md).

See [engineering governance v1](docs/ENGINEERING_GOVERNANCE_V1.md). Update the owner file first and synchronize documentation and CI in the same PR; do not duplicate toolchain versions in separate guides.

## Source of truth

- Native libraries, executables and CTest registration: CMakeLists.txt.
- Public C interface and ABI: versioned headers and ABI tests.
- Product scope, safety and quick start: README.md and focused contracts.
- Component ownership: docs/ARCHITECTURE.md and docs/adr/.
- Mathematical contracts: math/README.md.

See [engineering governance](docs/ENGINEERING_GOVERNANCE_V1.md). Update the owner file first and synchronize documentation and CI in the same PR.

## Architecture decisions and mathematical traceability

Use ADRs for module ownership, platform capability, ABI, memory/resource contracts and federation boundaries. Use `@math-ref MATH-PYTYLIKI-<DOMAIN>-<NNN>` only for non-trivial algorithms; link assumptions, units, precision, bounds, C11 owner and reference tests. Finite property tests are not universal proofs.

## Before opening a pull request

1. File an issue for a defect or substantial design change. Include the observed behaviour, host platform and a minimal reproduction.
2. Keep processor inspection read-only. Do not add implicit register writes, firmware changes, affinity changes, voltage or clock control.
3. Keep DSP work bounded and validate malformed WAV input, numeric limits and allocation sizes before processing.
4. Preserve the public C ABI unless the change explicitly versions it. Add a test for every new public contract.
5. Update English, Russian, Ukrainian and Simplified Chinese documentation when public behaviour changes.

## Local verification

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
python scripts/validate_errors.py
```

For memory-safety-sensitive changes, also use the repository sanitizer configuration where supported.

## Architecture decisions and mathematical traceability

Add or update an ADR when changing module ownership, platform capability, ABI, memory/resource contracts or a federation boundary. Use `@math-ref MATH-PYTYLIKI-<DOMAIN>-<NNN>` only for non-trivial algorithms; link assumptions, domains, units, precision, bounds, implementation and tests. Property-style fixtures are finite executable checks, not universal proofs or hardware qualification.

## Pull request expectations

Explain the user-visible result, compatibility impact, resource bounds and evidence for performance claims. Include CLI output or a screenshot when useful. Do not describe a roadmap item as implemented until code and tests are present. Maintainers decide issue closure after review.
## Shared report format

## Security

Do not include private hardware identifiers, secrets or personal machine data in fixtures. See [SECURITY.md](SECURITY.md) for the repository security policy.

## Independent approval

All non-trivial changes follow [the PNO independent approval protocol](docs/INDEPENDENT_APPROVAL_PROTOCOL.md). An automated CI pass is not independent approval. Reviews count only when they attest the exact current head commit, disclose conflicts and identify the inspected evidence. High-assurance paths require two independent approvals and at least one passed independent verification.

## Approval, budget and language policy

Follow [APPROVAL_BUDGET_LANGUAGE_POLICY_V1](docs/APPROVAL_BUDGET_LANGUAGE_POLICY_V1.md). C/C++/C# selection is module- and target-driven; keep current public ABI and ownership contracts. Non-zero spending remains disallowed until financial thresholds are explicitly configured. A green CI run is not independent approval.
