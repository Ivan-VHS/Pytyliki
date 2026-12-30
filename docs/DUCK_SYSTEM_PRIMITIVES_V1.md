# Duck OS system primitives — Pytyliki baseline v1

**Target:** 56,783 distinct system programs for Duck  
**Primary source language:** Pytyliki  
**Source profile:** Pytyliki Core function-first v1, x86_64  
**Delivery state:** source checker plus a narrowly qualified DABI64 ELF object backend; not a linked or installed OS package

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

No placeholder catalogue row counts as an implemented program. This baseline contains **16 system primitive source functions plus two codegen fixtures; only the pure i64 identity-function subset is currently lowered to DABI64 ELF objects. It contributes zero linked or installed Duck programs** toward the 56,783-program target.

## First machine-code generation slice

The new pytyliki-dabi64-compile tool parses a source module, selects one function and emits an x86_64 ELF64 ET_REL object carrying EI_OSABI=0xD5 and a .note.duckos.abi record. The object writer is deterministic and bounded; it does not execute code.

The first backend accepts only pure i64 functions with one or more i64 parameters, no locals, and exactly one return-parameter statement. It reads the chosen argument payload from the DABI64 v1 call frame in R10, writes an I64 DuckValue through R11, sets the status return register to success and returns. The caller must validate the call frame, argument count, I64 tags/flags, pointer alignment and result pointer before entry.

This is real source-to-machine-code lowering for a deliberately tiny subset. It is not a general code generator: checked arithmetic, atomics, memory intrinsics, branches, loops, local values, multiple blocks, relocations and object linking are not yet implemented by this backend. The DABI64 object is relocatable and is not yet accepted as a bootable/user executable by Duck's current ELF image loader.

## Next qualification gates

1. Run the parser, encoder, DABI64 object and negative tests in Linux/Windows CI.
2. Add a typed intermediate representation between the Pytyliki source AST and machine-code backend.
3. Add checked arithmetic, local values, control flow, branch fixups, stack-frame layout and ABI-preserving calls, with differential tests.
4. Implement a DABI64 static linker for the documented relocation subset and reject unsupported relocation types.
5. Add loader-side .note.duckos.abi, EI_OSABI, segment, permissions and entry-point validation for linked user programs.
6. Wire validated user processes and service launch through Duck's kernel capability/syscall boundary.
7. Package only linked and verified executables; build a Duck image, boot the declared QEMU target, execute a smoke program and preserve the boot/test evidence.

MMIO, DMA, firmware writes, driver binding, device configuration and power changes remain outside this initial read-only integration. They require separate capability grants, target qualification, recovery paths and negative tests.
