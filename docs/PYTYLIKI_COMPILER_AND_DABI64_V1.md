# Pytyliki Core compiler and Duck DABI64 backend v1

**Owner:** `Ivan-VHS/Pytyliki`  
**Target OS:** `Duck`  
**Target architecture:** x86_64  
**ABI boundary:** DABI64 v1  
**Status:** first executable host-qualified slice; not a complete production compiler/runtime.

## 1. Pipeline

The compiler slice is now a real, separately testable pipeline:

```text
Pytyliki Core v1 source (.ptl)
  -> bounded lexer/parser and source/type/effect validation
  -> source module AST
  -> typed IR v1 builder
  -> independent typed IR verifier
  -> DABI64 x86_64 assembly emitter
  -> GNU assembler
  -> ELF64 ET_REL object with .note.duckos.abi
  -> host smoke harness using the DABI64 register bridge
```

The source frontend remains the C11 bootstrap implementation. It is not self-hosted. The new IR and backend are implemented as bounded C11 compiler stages under the existing bootstrap/compatibility policy. A first host runtime-reference ABI now defines scalar values, structured errors, borrowed byte-view validation, fuel/memory accounting, call-depth limits and checked i64 arithmetic.

## 2. Typed IR v1

The public compiler surface is `src/pytyliki_tir.h` and `src/pytyliki_tir.c`.

The IR records:
- function and module identities, fixed-width source types and explicit effect masks;
- parameter/local slots and typed operands (slot, integer, string, boolean and memory-order constants);
- stable intrinsic IDs, function-call indices, typed result slots and terminators;
- byte/line/column source provenance for functions and instructions;
- a versioned structure-size/ABI contract.

`pytyliki_tir_build_v1` lowers the already checked Core v1 source module. `pytyliki_tir_verify_v1` independently validates the IR before any backend consumes it. The verifier checks source spans, slot definitions and use-before-definition, types, intrinsic signatures, function-call arity/types, result slots, effect propagation, final return rules, module counts and recursive call graphs.

The current IR remains fixed-capacity and supports the existing Core v1 straight-line function model. It does not claim branch/loop control-flow, general SSA phi nodes, aggregate/user-defined types, ownership/borrow checking, relocatable symbol imports or an optimizing pass pipeline.

## 3. First executable language slice

Four source intrinsics were added to Core v1:

- `i64.add(i64, i64) -> i64`
- `i64.sub(i64, i64) -> i64`
- `i64.mul(i64, i64) -> i64`
- `i64.div(i64, i64) -> i64`

The source parser rejects positive integer literals outside the signed i64 range when used as i64 values. Negative values can be produced through arithmetic; unary signed literals are not yet part of this grammar revision.

The backend accepts pure, non-comptime functions with i64 parameters/locals and i64 or unit result. It lowers the four arithmetic intrinsics, including explicit overflow and divide-by-zero status returns. User-function calls, I/O, memory views, atomics, telemetry, strings, other integer widths, and effects are deliberately rejected by this backend slice rather than silently ignored.

## 4. DABI64 v1 function-call ABI

The emitted function uses the actual public Duck header contract in `Ivan-VHS/DAK/include/duckos/abi/dabi64.h`:

| Boundary | Contract |
|---|---|
| Entry `R10` | pointer to 48-byte `DuckCallFrame` |
| Entry `R11` | pointer to 16-byte `DuckCallResult` |
| Return `RAX` | `DuckAbiStatus` |
| `DuckValue` | payload u64, kind u32, flags u32 |
| `DuckValue` i64 tag | 1 |
| Frame/result/value alignment | 16 bytes |
| Caller stack alignment before CALL | 32 bytes |
| ABI major/minor | 1.0 |

The backend validates pointer presence/alignment, magic, ABI version, frame size, argument count, capture count, flags/reserved fields, argument-array alignment, and each argument's i64 tag/flags. On success it writes one i64 or unit result. On failure it leaves the result slot unchanged.

The object carries `.note.duckos.abi` with the DABI64 owner and version descriptor. The assembler output is ELF64 ET_REL; the final Duck linker must still produce the OS-qualified executable identity, including `EI_OSABI=0xD5`, perform relocations and validate the note at link/load time.

## 5. Build and host execution tests

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-source-check pytyliki-tir-tests pytyliki-compile pytyliki-dabi64-generated-smoke
ctest --test-dir build --output-on-failure -R 'duck-system-foundation|pytyliki-typed-ir-v1|pytyliki-dabi64-generated-code-smoke'
readelf -h build/pytyliki_dabi64_generated.o
readelf -n build/pytyliki_dabi64_generated.o
```

The generated-code smoke test executes compiled x86_64 code through a narrow test bridge which loads `R10`/`R11` and obeys the 32-byte pre-call stack rule. It checks add/subtract/multiply/divide and a local-value chain, as well as overflow, division by zero, bad magic, invalid argument layout, invalid flags, wrong argument count and null call pointers. Error cases check that the result slot remains unchanged.

This is host execution evidence for the emitted scalar DABI64 functions. It is **not** proof of execution as a Duck process, kernel entry, DAK loader acceptance, or real hardware/boot integration. The new workflow must pass before this slice is promoted.

## 6. Runtime ABI v1 reference surface

The host reference runtime in `src/pytyliki_runtime.h` / `.c` defines a 16-byte scalar value compatible with DABI64 UNIT/I64/BOOL tags, a separate structured error record, borrowed byte-view validation and fixed resource accounting. It implements deterministic checked i64 add/subtract/multiply/divide semantics, fuel consumption, memory budget reserve/release and call-depth bounds. The test suite covers layout, arithmetic boundaries, fuel exhaustion and malformed views.

This is not yet a production execution runtime: it has no allocator, owned objects, borrow checker, arrays/iterators, async scheduler, panic/unwind, general error propagation or native call dispatcher. It performs no I/O and grants no host effect. See [Pytyliki Runtime ABI v1](PYTYLIKI_RUNTIME_ABI_V1.md).

## 7. Syscalls and capability adapters: not yet qualified

DABI64 function entry and a kernel system-call interface are different boundaries. The backend in this revision emits only pure scalar arithmetic and contains no syscall operation. It cannot open files, read/write streams, spawn processes, access devices, map DMA, change clocks or load drivers.

The currently implemented DAK kernel syscall registry is the authoritative live surface:

| Number | Operation | Current registry state |
|---:|---|---|
| 1 | `io.write` | implemented |
| 2 | `io.read` | implemented |
| 3 | `fs.open` | implemented |
| 4 | `fs.close` | implemented |
| 5 | `scheduler.yield` | implemented |
| 6–13 | process, IPC, network, clock, memory | planned |

The live kernel path uses the existing `int 0x80` register interface described by DAK's syscall implementation and registry, not the proposed typed DABI64 syscall frame described in earlier ABI notes. The current syscall policy checks pointer/length shapes; it does not yet authorize each call through the DAK capability broker. Therefore a syscall adapter is **not connected or qualified**, and no runtime function may treat these syscall numbers as capability grants.

The next integration must select and freeze one versioned kernel entry convention, connect task identity and scoped capabilities at the kernel boundary, validate/copy user buffers, map stable errors, audit denials, and pass negative, boundary and QEMU process tests before any Pytyliki I/O or OS utility is enabled.

## 8. Remaining compiler/runtime gates

1. General Core v1 AST/IR hardening, negative corpus and fuzzing; then bounded control flow and verified basic blocks.
2. Explicit signed/unsigned conversions, arithmetic semantics, result/error propagation and stable diagnostic codes.
3. Runtime ABI for borrowed/owned values, byte/string views, opaque handles, typed errors and version negotiation.
4. Native object finalization, relocations, symbol table/linker integration and deterministic reproducible artifacts.
5. DAK startup object, loader, relocation validation, process-frame setup and DABI64 call dispatch.
6. Capability-backed syscall adapters for the *actual* implemented DAK syscall registry, after a reviewed syscall/capability design.
7. Per-utility adapters, executable behavior tests, sandbox/resource budgets and QEMU boot/process evidence.

The 563-system-program catalogue remains contract-only until each program has a verified IR path, a supported backend/runtime adapter, independent DAK authorization and its own executable tests. No catalogue record is promoted by the presence of a compiler, emitter or manifest alone.
