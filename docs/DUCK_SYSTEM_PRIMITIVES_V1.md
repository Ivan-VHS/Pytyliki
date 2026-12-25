# Duck OS system primitives — Pytyliki baseline v1

**Target:** 56,783 distinct system programs for Duck  
**Primary source language:** Pytyliki  
**Source profile:** Pytyliki Core function-first v1, x86_64  
**Delivery state:** source module submitted for source checking; not an executable OS package

## What this delivery contains

The first source module is `examples/function-first/duck_system_primitives.ptl`. It contains 16 functions that use only the currently registered Core v1 types, effects and intrinsics:

| Family | Functions |
|---|---|
| Checked arithmetic | `checked_add`, `checked_sub`, `checked_mul`, `checked_div` |
| Bit operations | `extract_bits`, `insert_bits`, `rotate_bits` |
| Bounded memory views | `copy_region`, `fill_region`, `compare_region`, `slice_region` |
| Text validation | `validate_utf8`, `byte_length` |
| Atomic operations | `atomic_load`, `atomic_store`, `atomic_fetch_add` |

Every function declares its result type and effects. Memory operations use explicit caller-owned views. Atomic operations require an explicit constant memory order. The module does not declare filesystem, process, network, syscall, device, MMIO, DMA, firmware, boot-write or power-control authority.

## Important maturity boundary

The C11 bootstrap frontend parses and type/effect checks this source. It does **not** generate a machine-code object, link it, run it, load it into Duck, or grant kernel capabilities. The checked source functions are native-language building blocks, not standalone system programs.

The CMake integration adds the existing frontend and its existing regression test to the standard Pytyliki build. CI can therefore verify that the new module remains accepted by the actual parser. That result is source conformance evidence only.

## The 56,783-program target

The target count refers to 56,783 distinct, useful, independently identifiable programs—not 56,783 filenames or repeated wrappers. A delivered program must have:

1. a stable identifier and one canonical source owner;
2. a defined input/output contract and explicit effect set;
3. a dependency and capability declaration;
4. implementation source in the accepted Pytyliki language profile;
5. positive, negative and boundary tests;
6. a reproducible build artifact and installation manifest;
7. target-specific integration evidence before it is called part of Duck.

Domains for the programme include boot and platform discovery, kernel and memory, CPU and scheduling, processes and IPC, storage and filesystems, networking, device discovery and drivers, security and capabilities, system services, diagnostics, package and update management, recovery, power and thermal observation, compatibility, virtualization, developer tools, and desktop/session support.

No placeholder catalogue row counts as an implemented program. This baseline currently contributes **16 source functions submitted for checking and zero executable Pytyliki programs** toward the 56,783-program target.

## Next qualification gates

1. Keep the bounded Core v1 source checker and regression fixtures green.
2. Complete Pytyliki control-flow, module/import and ownership/effect semantics.
3. Implement and test code generation and relocations for the supported x86_64 subset.
4. Define a fixed-width, versioned DABI64/native-call boundary and differential tests against qualified native reference functions.
5. Integrate only through the DAK-owned capability and syscall boundary; keep ordinary discovery read-only.
6. Build an image, boot the documented QEMU target, and verify the relevant service/process path before describing a program as installed in Duck.

MMIO, DMA, firmware writes, driver binding, device configuration and power changes remain outside this initial read-only integration. They require separate capability grants, target qualification, recovery paths and negative tests.
