# RFC-NNNN: <short title>

- **Status:** Draft | Proposed | Accepted | Rejected | Superseded
- **Author:** <GitHub handle>
- **Created:** YYYY-MM-DD
- **Target release:** <SemVer or none>
- **Affected contracts:** .ptl grammar / KREMNIY profile / C ABI / layout ABI / ELF profile
- **Supersedes:** <RFC IDs or none>

## Summary

Describe the proposed behavior and the hardware/toolchain contract it changes.

## Motivation and evidence

Link source, failing fixtures, hardware manuals, ABI specifications or measured behavior. Separate observed evidence from assumptions.

## Scope and non-goals

### In scope
- <precise syntax, layout, memory, target or object behavior>

### Out of scope
- <unimplemented or separately owned behavior>

## Normative semantics

Define tokens, EBNF, scalar widths, address domains, memory ordering, field layout, alignment, bit ranges, calling convention, emitted sections/relocations and diagnostics. Specify overflow and invalid-state behavior.

## Target and privilege boundary

| Concern | Owner | Requirement |
|---|---|---|
| Policy and lifecycle plan | Reaper | <contract> |
| Layout and bounded validation | Pytyliki | <contract> |
| Physical/MMIO/DMA/IRQ execution | DAK | <trusted adapter requirement> |

Explain how phys, virt, mmio, port and dma remain distinct. State whether the proposal is valid in freestanding and no_alloc contexts.

## Compatibility and versioning

Version .ptl language, KREMNIY profile, layout descriptor ABI, C ABI and ELF target profile independently. Describe source migrations and fail-closed behavior.

## Safety, boundedness and determinism

Document buffer bounds, allocation behavior, interrupt constraints, side effects, device/network access and determinism.

## Conformance plan

List valid source fixtures and expected layout values; invalid source fixtures and exact error codes; sizeof/alignof/offsetof/static_assert cases; overlap/misalignment/packing/over-alignment/bitfield cases; target ABI assertions; object sections/symbols/relocations/byte hashes/readelf/objdump checks; cross-repository Reaper/DAK tests.

## Implementation evidence

List source/test paths, compiler flags, CI workflow, toolchain identity and artifact hashes. State what remains specification-only or experimental.

## Alternatives considered

Explain alternatives and trade-offs.

## Acceptance checklist

- [ ] Spec and machine-readable contract updated
- [ ] Frontend and native implementation agree
- [ ] Positive and negative fixtures assert exact results
- [ ] no_alloc / IRQ / hardware boundaries reviewed
- [ ] ABI and ELF output checked independently
- [ ] Reaper and DAK integration reviewed
- [ ] CI evidence and release notes attached
