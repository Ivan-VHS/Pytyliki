# Contributing to Pytyliki

Pytyliki is a native C11 processor-systems workstation. Contributions should keep hardware inspection read-only, numerical work bounded and public contracts evidence-backed.

## Source of truth

- Native libraries, executables and CTest registration: `CMakeLists.txt`.
- Public C interface and ABI: versioned headers and ABI tests.
- Product scope, safety and quick start: `README.md` and focused contracts.
- Component ownership: `docs/ARCHITECTURE.md` and [ADRs](docs/adr/README.md).
- Mathematical contracts: [math index](math/README.md).

See [engineering governance v1](docs/ENGINEERING_GOVERNANCE_V1.md). Update the owner file first and synchronize documentation and CI in the same PR; do not duplicate toolchain versions in separate guides.

## Before opening a pull request

1. Describe the user-visible problem and provide a minimal reproduction, host OS and compiler version.
2. Do not add implicit register writes, firmware changes, CPU affinity changes, clock/voltage control or hardware deployment.
3. Validate malformed input, numeric limits, allocation sizes and error paths.
4. Preserve the public C ABI unless the change explicitly versions it; add tests for public contract changes.
5. Distinguish measured host data from synthetic fixtures, estimates and reference models.
6. Update affected English, Ukrainian, Russian and Simplified Chinese documentation.

## Local verification

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
python scripts/validate_errors.py
git diff --check
~~~

Optional sanitizer build on supported GCC/Clang toolchains:

~~~sh
cmake -S . -B build-sanitized -DBUILD_TESTING=ON -DPYTYLIKI_ENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-sanitized --parallel
ctest --test-dir build-sanitized --output-on-failure
~~~

## Architecture decisions and mathematical traceability

Add or update an ADR when changing module ownership, platform capability, ABI, memory/resource contracts or a federation boundary. Use `@math-ref MATH-PYTYLIKI-<DOMAIN>-<NNN>` only for non-trivial algorithms; link assumptions, domains, units, precision, bounds, implementation and tests. Property-style fixtures are finite executable checks, not universal proofs or hardware qualification.

## Pull request expectations

Explain the affected layer, compatibility impact, resource bounds, safety implications and test evidence. Attach screenshots only for real application captures; label authored diagrams as illustrations. Keep claims aligned with [FEATURES.md](docs/FEATURES.md) and [DOCUMENTATION_CONTROL.md](docs/DOCUMENTATION_CONTROL.md).

## Security

Do not include private hardware identifiers, secrets or personal machine data in fixtures. See [SECURITY.md](SECURITY.md) for the repository security policy.

## Naming review

For a naming change, follow [the Infernal naming standard](docs/INFERNAL_NAMING_STANDARD.md). Include the current name, A/B/C alternatives, selected canonical name (or a reason to retain the existing name), semantic rationale, compatibility impact and exact verification evidence in the PR. Keep naming-only changes focused and do not silently break public, persisted or cross-repository contracts.
