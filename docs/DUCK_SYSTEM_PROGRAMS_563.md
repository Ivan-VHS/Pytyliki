# Duck system programs — Pytyliki source package v1

**Canonical owner:** `Ivan-VHS/Pytyliki`  
**Target OS:** **Duck**  
**Language:** **Pytyliki**  
**Catalogue size:** 563 unique system-program contracts

## What is delivered

- A versioned catalogue of exactly 563 distinct system-program contracts across 20 system domains.
- A 16-function Pytyliki Core foundation module covering checked arithmetic, bit operations, bounded memory views, UTF-8/text inspection, explicit I/O handles, atomics and telemetry.
- A typed IR v1 builder and independent verifier.
- A bounded x86_64/DABI64 v1 code-generation slice for pure scalar i64 arithmetic.
- CMake/CTest tests for the source checker, typed IR and generated-code smoke harness.
- A DAK-side ID projection and a separate deny-by-default syscall-adapter contract.

## Current compiler maturity

Pytyliki now has a first executable compilation slice:

`source (.ptl) → checked source module → typed IR v1 → independent IR verifier → DABI64 x86_64 assembly → ELF64 ET_REL → host execution smoke tests`.

The compiler currently lowers only pure functions with i64 parameters/locals, i64 or unit results, and `i64.add`, `i64.sub`, `i64.mul`, `i64.div`. It emits the actual DABI64 v1 function-call registers `R10` (call frame), `R11` (result) and returns status in `RAX`. The host smoke harness checks results and malformed-frame/error cases.

This is not yet a complete production compiler:
- there is no branch/loop/control-flow lowering, general user-function call lowering or optimizer;
- there is no full runtime for strings, memory views, atomics, I/O handles, ownership or native error propagation (only scalar reference semantics are implemented);
- the assembler object is not yet linked into a DuckOS executable or loaded as a Duck process;
- the generated code does not issue system calls and has no implicit kernel/device authority.

The generated object has an ELF64 relocatable format and a `.note.duckos.abi` note. Duck's final linker/loader must still apply the DuckOS ELF identity, including `EI_OSABI=0xD5`, validate the note and perform the defined relocations. The host smoke test is not QEMU/boot evidence.

## Syscall adapter status

DABI64 function calls and kernel syscalls are separate interfaces. DAK's current active syscall path uses `int 0x80`; the live registry currently implements `io.write`, `io.read`, `fs.open`, `fs.close` and `scheduler.yield`. Registry numbers for process, IPC, network, clock and memory remain planned.

The syscall policy currently checks maturity and pointer/length shape, but it is not connected to the DAK capability broker for per-task authorization. The Pytyliki syscall adapter therefore remains disconnected, unqualified and disabled. Do not execute I/O from Pytyliki until kernel-side capability authorization, safe user-buffer handling, stable error mapping and negative/QEMU tests are in place.

## The 563 programs are still not executable packages

All 563 catalogue records remain marked `contract_only`, with `runtime_adapter=not_connected`, `native_emission=not_available` and `execution_policy=deny`. The current backend cannot compile these utility contracts as a class. The 16-function system foundation is source-checked; the scalar arithmetic fixture is the only generated-code sample in this compiler slice.

DAK registers the catalogue and contracts only. It does not install 563 binaries, add runnable commands or start services.

## Safety boundary

All host interaction must arrive through explicit capability handles. Catalogue membership and source annotations do not grant authority. MMIO writes, DMA mapping, firmware writes, kernel-module loading, unattended package installation, automatic filesystem repair and unattended reboot remain forbidden. Read-only inventory and planning are the first integration stage; future mutations require a separately granted capability, target-specific evidence, an audit trail and recovery plan.

## Domains and counts

| Domain | Programs |
|---|---:|
| boot-recovery | 24 |
| process-job-control | 32 |
| memory-management | 28 |
| storage-filesystem | 38 |
| package-management | 22 |
| security-identity | 34 |
| networking | 36 |
| hardware-device | 36 |
| system-diagnostics | 36 |
| configuration-environment | 28 |
| user-session | 22 |
| desktop-input | 24 |
| text-data | 32 |
| backup-integrity | 20 |
| developer-build | 32 |
| resource-power | 28 |
| virtualization-isolation | 22 |
| service-ipc | 26 |
| archive-compression | 20 |
| system-management | 23 |
| **Total** | **563** |

## Build and verify

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-source-check pytyliki-tir-tests pytyliki-compile pytyliki-dabi64-generated-smoke
ctest --test-dir build --output-on-failure -R 'duck-system-foundation|pytyliki-typed-ir-v1|pytyliki-dabi64-generated-code-smoke'
readelf -h build/pytyliki_dabi64_generated.o
readelf -n build/pytyliki_dabi64_generated.o
```

The focused workflow must pass before the host code-generation slice is treated as qualified. See [Pytyliki Compiler and DABI64 v1](PYTYLIKI_COMPILER_AND_DABI64_V1.md) for the current support matrix and next gates.

## Promotion gates for the 563 utilities

1. Add bounded control flow, general function calls, signed/unsigned conversions and structured result/error propagation.
2. Complete the runtime ABI: ownership, byte/string views, opaque handles, allocation, startup, panic and process exit.
3. Implement deterministic object/linker/relocation output and DAK loader verification, then prove execution under QEMU.
4. Select the active syscall interface, connect current-task identity and scoped capability checks through the DAK broker, and pass negative pointer/capability tests.
5. Implement each service adapter separately and test its actual behavior, failure paths, resource limits and sandbox.
6. Promote individual utilities only after per-program build, runtime and target-specific evidence.

Catalogue count alone never promotes maturity.
