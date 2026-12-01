# Changelog

All notable changes are recorded here. Versions follow Semantic Versioning.

## Unreleased — ABI/Layout and KREMNIY v1.0 candidate

- Added the bounded C11 `pytyliki.abi-layout/v1` reference implementation for scalar, array, struct and union layout.
- Added explicit offsets, packing, aggregate alignment, tail padding, checked arithmetic, stable `KREM-ABI-*` diagnostics and caller-owned output storage.
- Added the x86_64 LP64/little-endian/SYSV64/ELF64/freestanding/no_alloc target profile and compile-time layout fixtures.
- Added positive/negative layout cases, CTest integration, low-level MMIO/fence/IRQ regressions, and deterministic ELF64/no-undefined-symbol checks.
- Defined KREMNIY as the hardware-first Pytyliki profile; source-level `.ptl` lowering, bit-fields and a native ELF writer/linker remain experimental or unimplemented.

This section describes an open pull-request candidate. It is not a published release or a claim of full Pytyliki language/compiler conformance.
