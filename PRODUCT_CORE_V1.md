# Pytyliki — Processor Evidence Workbench

**Document type:** Product Core contract v1  
**Status:** Architecture target and consolidation guide; not a claim that every listed flow is already implemented or hardware-qualified.

## Signature feature

Pytyliki turns local hardware and supported source inputs into bounded, inspectable engineering evidence. Its defining feature is the **Processor Evidence Workbench**: discovery, controlled measurement, static diagnostics and memory tooling share one native C11 core.

## Canonical product flow

1. Discover CPU, memory and usable instruction-set capabilities without changing host configuration.
2. Normalize the discovered facts into one typed capability snapshot.
3. Validate a bounded workload or diagnostic request against explicit admission rules.
4. Run only the selected, bounded observation or analysis.
5. Return a structured result with limits, provenance and failure context.
6. Present the same result through the CLI, desktop workbench and versioned native ABI.

## One product core

- **C11 domain core:** owns capability discovery, measurement limits, diagnostic semantics, memory arenas/checkpoints/pools and stable result types.
- **CLI and desktop workbench:** are entry points over the same core; neither owns a second implementation of discovery or measurement policy.
- **Python support tools:** handle repository/build/test automation, not a competing runtime implementation of the hardware core.
- **Optional integrations:** Rust EDAC and Reaper adapters remain explicit, versioned edges. They must not fork the canonical result model.

## Integration rules

- Keep observation, validation and privileged host control as different operations.
- Missing hardware providers or unsupported measurements produce explicit unavailable states, never fabricated values.
- Bound every workload by time, memory and input size; record the bound in the result.
- Preserve C ABI versioning and make UI/CLI parity testable from shared fixtures.
- Reuse existing discovery, allocator and diagnostic modules before adding a new subsystem.

## Acceptance gates

- The same input fixture yields semantically equivalent CLI and GUI results.
- Hardware probing does not change host topology, affinity or privileged settings.
- Invalid or oversized plans fail before execution.
- Diagnostic output preserves source location and actionable failure context.
- Native ABI compatibility is checked independently from optional adapters.

## Product boundary

Pytyliki is an evidence and measurement workbench, not a CPU overclocking utility, firmware flasher, device programmer or automatic host-tuning service. Embedded profiles remain reference models unless a separately qualified hardware adapter exists.
