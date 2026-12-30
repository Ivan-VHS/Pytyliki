# Pytyliki — Documentation Profile v1

> **Purpose:** make every Pytyliki document independently understandable without weakening the repository's C11, hardware-observation, measurement or Embedded C contracts.
>
> **Role:** repository-specific editorial profile. The shared normative rules live in [Ivan-VHS Unified Documentation and Semantics Standard v1.3](https://github.com/Ivan-VHS/DAK/blob/docs/standalone-visual-documentation-v1/docs/UNIFIED_DOCUMENTATION_STANDARD.md).

## Reader context

Pytyliki is a native C11 processor-systems workbench for host inspection, bounded measurements and Embedded C workflows. A page must say which layer it describes: CLI, desktop workbench, C11 core, host adapter, hardware provider, Embedded C workflow, schema or research proposal.

## Facts every relevant page must keep explicit

- **Observation versus control:** reading CPU topology, memory or reported ISA capabilities is not the same as controlling hardware. A measurement request is not proof that a measurement ran.
- **Bounded execution:** name input limits, sample counts, timeouts, buffer sizes, numerical ranges and checksum or validation behavior when applicable.
- **Host versus native:** distinguish host-provided information, native C11 implementation, optional provider and platform-specific behavior.
- **Compiler maturity:** state the exact supported language/backend slice. A frontend or single-function encoder is not a complete or self-hosted compiler.
- **Embedded C:** identify target descriptor, compiler/linker provider, memory report source, artifact format and what is actually verified.
- **Reports and schemas:** retain exact schema identifiers, field names, units, versioning and validation rules.

## Recommended visual treatment

| Document subject | Useful visual |
|---|---|
| Workbench architecture | Context diagram separating UI, C11 core, host adapters and optional providers. |
| Measurement procedure | Input → preflight → bounded execution → validation → report flow. |
| Compiler/backend | Stage matrix showing implemented, partial and planned stages separately. |
| Embedded target | Target/compiler/linker/artifact pipeline and a memory-region table. |
| ABI or report schema | Field table with type, unit, range, ownership and compatibility notes. |

## Self-contained page pattern

1. At a glance: purpose, page role, status, supported host/target and revision.
2. Scope and prerequisites: exact toolchain, platform and required capabilities.
3. Contract: inputs, outputs, units, ownership, bounds and failure behavior.
4. Execution: steps and a valid example with expected output.
5. Evidence: source, schema, tests and the precise claim each proves.
6. Limits: unsupported targets, unimplemented providers and non-goals.

## Acceptance

- [ ] The page distinguishes inspection, measurement and hardware control.
- [ ] All numeric bounds, units, types, identifiers and platform limits are preserved.
- [ ] Optional providers and experimental compiler slices are not presented as universal capabilities.
- [ ] A reader can reproduce the described command or knows why a host capability is required.
- [ ] One diagram or table is used when it clarifies the data path or maturity boundary; no decorative mock-up is presented as runtime evidence.
