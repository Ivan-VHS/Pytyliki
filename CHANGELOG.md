# Changelog

All notable changes to Pytyliki and KREMNIY are documented here.

## [Unreleased]

### Added
- Normative `pytyliki.ptl/v1` / `pytyliki.kremniy/v1` profile for the `x86_64-sysv64-lp64` freestanding target.
- Caller-owned, no-allocation C11 layout validator for scalar/array/struct/union layouts, packed and over-aligned types, field offsets, bit ranges, overflow and overlap checks.
- Bounded C11 `.ptl` frontend subset for type/layout contracts, `phys`/`virt`/`mmio`/`port`/`dma` region declarations, IRQ metadata and memory-order barriers.
- Deterministic fixed-probe ELF64 ET_REL writer with `.text`, `.symtab`, `.strtab` and `.shstrtab`, plus `readelf`/`objdump` and repeatability checks.
- Positive/negative source and native conformance fixtures, CTest targets, dedicated GitHub Actions workflow and RFC template.

### Compatibility and maturity
- Existing Pytyliki C ABI, low-level flow contracts and privileged DAK hardware boundary remain separate.
- The `.ptl` frontend is a bounded implemented subset, not full language v1 conformance; AST/SourceMap, module/import semantics, transitive effect analysis and Reaper adapter remain open.
- The ELF64 writer emits a fixed bootstrap probe; it is not yet a `.ptl` source-to-object backend and emits no relocations.
- This work is not yet a `Spec-Compliant v1.0` release. No `v1.0.0` tag has been created.
