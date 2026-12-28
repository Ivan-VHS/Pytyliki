# Engineering Standard 2027 — Pytyliki adoption

**Baseline:** [Ivan-VHS Engineering Standard 2027](https://github.com/Ivan-VHS/Reaper/blob/main/.github/ENGINEERING_STANDARD_2027.md), v1.0, 2026-12-28.  
**Scope:** native C11 systems language/toolchain, ABI, host supervision and bounded low-level mechanisms. This file supplements `AGENTS.md`, the workstream router and the mandatory C001–C100 continuity doctrine; it does not override them.

## Repository-specific acceptance rules

1. Keep new general policy and product orchestration in Reaper; keep bounded native mechanisms and qualified hardware operations here. A cross-repo task must name one primary owner.
2. Preserve C11 ABI, calling conventions, integer widths, memory layout, ownership and error behavior. Add ABI conformance fixtures for every public boundary change.
3. For native changes, test empty/malformed/overflow inputs and allocation failures. Run ASan/UBSan/LSan where supported; add fuzzing for parsers, binary formats and command inputs.
4. Separate hardware inventory from privileged writes. Discovery remains read-only unless a target-specific capability, authorization, recovery and evidence contract is verified.
5. Do not promote a parser, metadata catalogue, fake backend or schema to “working compiler/hardware backend” without execution evidence on the declared target.
6. Keep Python/bootstrap and legacy implementations inside their documented migration boundaries; do not add new third-language product logic or remove old paths without parity evidence.
7. Qualify cross-platform toolchains and supported architectures separately. A host build is not evidence of physical-device support.

## Existing verification and first improvements

- Recursive tree snapshot: **2,052 entries**; **117** workflow definitions.
- `.github/workflows/ci.yml` builds and tests the Release preset. Its sanitizer job is currently restricted to scheduled/manual runs; create a focused PR sanitizer lane for affected native code before using sanitizer status as a merge gate.
- Preserve the existing CMake/CTest and ABI/architecture-contract checks. Consolidate repeated workflows only after mapping their triggers, status contexts and unique coverage.
- Audit action references, workflow permissions, dependency lockfiles, fuzz targets and secret scanning against rules 31–40 of the shared baseline.

## GitHub protection gap observed

The active API-visible main ruleset contains only the branch-deletion prohibition. It does not itself declare PR requirements, required status checks or a non-fast-forward prohibition. Classic branch protection could not be read by the connected integration (HTTP 403), so separate protection may exist and remains unverified.

**Required settings follow-up:** protect `main` with PR-based changes, non-fast-forward/force-push prevention and one or more real, uniquely named required checks. Select check names only after the relevant jobs have passed on this repository. Do not require an approval count that blocks the sole maintainer; use independent review where available and never bypass checks.
