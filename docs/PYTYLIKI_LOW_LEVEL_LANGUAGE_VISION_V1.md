# Pytyliki Core — low-level systems language vision v1

**Language identity:** Pytyliki  
**Source suffix:** `.ptl`  
**Primary workstream:** Language Engineering  
**Current source contract:** Pytyliki Core 1.1  
**Current bootstrap target:** `x86_64`  
**Status:** normative design direction with a deliberately bounded implemented frontend; this document does not claim a native compiler, VM or executable hardware backend.

## 1. Language character

Pytyliki is a low-level systems language for code whose data layout, machine width, memory access, side effects and target ABI must be inspectable. Its design should feel compact and direct: a small number of orthogonal rules, concrete types, explicit machine boundaries and predictable translation.

The visual vocabulary behind the language is useful as a design test, not as a collection of novelty keywords:

| Motif | Engineering meaning | Language consequence |
|---|---|---|
| **Oval** | A value has a finite, inspectable shape | Every scalar and aggregate has a specified size, alignment, field order and representation. |
| **Cable** | A connection between an address and a typed object | Pointers carry mutability, address space and lifetime/ownership rules. A pointer is not an integer and a device address is not an ordinary pointer. |
| **Zero** | A bit pattern with an exact meaning | Zero initialization, nullability, uninitialized storage and invalid data are distinct states. |
| **Cartesian** | Coordinates and lanes are explicit dimensions | Vector and matrix values have declared lane count, element type, alignment and operation order. |
| **Hunter** | A bounded search through a finite region | Scans are explicit about length, bounds, result and early termination. |
| **Vyun** | A light, zero-copy movement through a byte stream | A cursor is a view plus an offset; it does not own or silently copy the source. |
| **Warrior** | A state transition under contention | Atomic operations require an explicit memory order and expose success/failure. |
| **Soldier** | A fixed position in a machine word or register | Bit fields and register layouts use numeric widths and offsets, not compiler-dependent packing. |
| **Jing / Freaks** | Deterministic machine-level transformation | Optimizer passes may rearrange representation only when the observable semantics and declared effects are preserved. |
| **Baby steps** | A beginner can read and predict each operation | Start with one named function, one type per parameter, one explicit result and one declared effect set. Add control flow only after its verifier exists. |
| **Creative minimalism** | Memorable concepts without syntax clutter | Put expressive ideas in standard-library names and examples; keep the grammar small, regular and ASCII-first. |

These motifs describe standard, auditable systems concepts. They do not create alternate spellings for fundamental syntax, and they do not authorize hidden host or hardware access.

### 1.1 The beginner rule

The first lesson should fit on one screen: declare a module, declare a target, declare a function signature, state its effects, call one named operation and return the result. No invisible coercions, hidden allocations, operator precedence surprises or context-dependent machine widths. A novice should be able to predict what memory is read, what memory may be written and what error can be returned from the signature alone.

## 2. Design laws

1. **Machine facts are explicit.** Width, signedness, alignment, byte order, address space, calling convention and target are never guessed from the host compiler.
2. **No implicit ownership.** A byte view does not allocate or own memory. A pointer does not extend a lifetime. An ABI handle is not an ambient capability.
3. **No silent effects.** Every function declares its effect set. Calls propagate effects. Missing effects are rejected before lowering.
4. **No undefined arithmetic by accident.** Checked operations return a result carrier. Wrapping and saturating arithmetic, when added, must have different names.
5. **No hidden hardware execution.** Describing an MMIO region, IRQ or DMA buffer is not permission to access it. Physical actions belong to separately qualified platform adapters.
6. **One source of truth per contract.** The grammar, AST, intrinsic IDs, target layout, diagnostics, fixtures and code generator must advance together.
7. **The scalar reference defines behavior.** SIMD and architecture-specific implementations must preserve scalar results, edge cases and memory effects.
8. **Small syntax, rich types.** Prefer composable types and intrinsics over a large collection of special statements.
9. **Deterministic builds.** Identical source, compiler revision, target profile and options should produce reproducible diagnostics and object output.
10. **Maturity follows evidence.** A parser is not a compiler; an IR is not an executable; an emulator smoke test is not physical target qualification.

## 3. Source form and syntax policy

First-party syntax is ASCII-first: lower-case English keywords, ordinary identifiers and ordinary keyboard punctuation. Comments and quoted strings may be UTF-8. There are no required Unicode operators, case-only distinctions or decorative punctuation sequences.

A source module begins with a qualified module name and an explicit target:

```pytyliki
module memory.copy;
target x86_64;

fn copy_bytes(target: mut_bytes, source: bytes, count: usize)
    -> result_void effects(memory_read, memory_write) {
    return memory.copy(target, source, count);
}
```

The current accepted frontend grammar is a bounded function-first subset:

```ebnf
translation_unit = "module", qualified_name, ";",
                   "target", "x86_64", ";", { function } ;

function = [ "comptime" ], "fn", identifier, "(",
           [ parameters ], ")", "->", type,
           "effects", "(", effect_set, ")",
           "{", { statement }, "}" ;

parameters = parameter, { ",", parameter } ;
parameter = identifier, ":", type ;
effect_set = "pure" | effect, { ",", effect } ;

statement = "let", identifier, ":", type, "=", call, ";"
          | call, ";"
          | "return", call, ";"
          | "return", identifier, ";"
          | "return", ";" ;

call = qualified_name, "(", [ value, { ",", value } ], ")" ;
value = integer | "-", integer | string | boolean
      | memory_order | identifier ;
```

The grammar above is what the current bootstrap parser is intended to accept. It is intentionally not an expression language yet: no infix precedence, blocks as expressions, implicit conversions, inferred return types or arbitrary nested expressions.

### 3.1 Source-language numeric rules

The integer families are fixed-width:

| Type | Width | Range |
|---|---:|---|
| `u8` | 8 | 0..255 |
| `u16` | 16 | 0..65535 |
| `u32` | 32 | 0..4294967295 |
| `u64` | 64 | 0..18446744073709551615 |
| `i8` | 8 | -128..127 |
| `i16` | 16 | -32768..32767 |
| `i32` | 32 | -2147483648..2147483647 |
| `i64` | 64 | -9223372036854775808..9223372036854775807 |
| `usize` | target pointer width | 0..2^pointer_width-1 |

An integer literal has no implicit machine width. Its use is checked against the exact expected parameter type. Negative values are represented as a sign plus an unsigned magnitude in the bootstrap AST; the checker does not perform an out-of-range unsigned-to-signed cast.

A future literal suffix may be considered only after inference and overload rules are specified. The preferred rule is that a literal is context-typed by a declared parameter or field, not that a large family of suffixed spellings is added.

Checked arithmetic is explicit:

```pytyliki
fn sum(left: i64, right: i64) -> result_i64 effects(pure) {
    return checked.add_i64(left, right);
}

fn quotient(left: i64, right: i64) -> result_i64 effects(pure) {
    return checked.div_i64(left, right);
}
```

The checked signed operations must report overflow and division by zero, including `INT64_MIN / -1`. They must not wrap, saturate or rely on undefined signed overflow. The current frontend verifies signatures and literal ranges; it does not execute these operations.

## 4. Semantic type families

The following is the intended type system. The status column separates current parser support from future language work.

| Family | Canonical forms | Semantic contract | Status |
|---|---|---|---|
| Unit and booleans | `unit`, `bool` | `unit` has no payload; `bool` has a canonical logical value | Parsed |
| Integers | `u8/u16/u32/u64`, `i8/i16/i32/i64`, `usize` | Exact width, sign and overflow rules | Parsed; signed literal validation added in Core 1.1 |
| Byte/text views | `bytes`, `mut_bytes`, `str`, `const_bytes` | Non-owning pointer-length view; text encoding and mutability are explicit | Parsed; lifetime checking is future |
| Checked results | `result_void`, `result_u64`, `result_i64`, `result_usize`, `result_bytes` | Success or a stable error; no hidden exception channel | Type checked; runtime ABI is future |
| Atomics | `atomic_u32`, `memory_order` | Atomic storage and explicit ordering; only valid order combinations accepted | Parsed and statically checked |
| Host capabilities | `io_reader`, `io_writer`, `telemetry_sink` | Opaque caller-provided handles; no ambient file/device/network authority | Parsed; adapters are future |
| Pointers | `ptr<T, space>`, `mut_ptr<T, space>` | Typed address, mutability and address space | Planned |
| Aggregates | `record`, `union`, `enum` | Explicit representation and stable field/tag layout | Planned |
| Arrays | `[T; N]`, `slice<T>` | Fixed-size array versus non-owning view | Planned |
| Vectors | `vec<T, N>`, `mask<N>` | Fixed lane count, lane order and alignment | Planned |
| Function values | `fn(T) -> U` | Explicit code pointer and calling convention | Planned |

### 4.1 OVAL: deterministic object shape

An aggregate's object representation must be queryable without invoking a host compiler. The layout record defines:

- target ABI and data-layout revision;
- field declaration order and byte offsets;
- size, alignment and tail padding;
- explicit packed/aligned representation where supported;
- enum tag width and union storage size;
- whether a type is ABI-safe, FFI-safe or only source-internal.

The source-level `record` form is a future grammar addition. It must not silently adopt host C layout or allow accidental bit-field packing. Layout changes require a versioned ABI and golden offset fixtures.

### 4.2 CABLE: typed address and borrow model

A future pointer model uses distinct pointer types for element type, access permission and address space. Proposed address spaces are `stack`, `static`, `heap`, `host` and `device`. `device` is descriptive until a platform adapter supplies a separately authorized capability.

The semantic rules are:

- an address is not dereferenceable merely because it fits in `usize`;
- mutable and immutable access are distinct;
- pointer arithmetic is scaled by the pointed-to element size and must be checked;
- slices retain an explicit length and are preferred for bounded bulk operations;
- borrow/lifetime analysis must prevent references from outliving their owner;
- address-space conversion is explicit and may be rejected for a target;
- a raw pointer escape requires an explicit unsafe boundary with a local reason and effect.

The language must not pretend that a parser-only ownership annotation prevents use-after-free. Such a claim requires a sound borrow checker or a runtime contract with executable tests.

### 4.3 ZERO: initialization and nullability

The future `zero<T>()` form means that the target type has a defined all-zero representation. It is not a universal constructor. A separate `null` value exists only for nullable pointer types. Uninitialized storage is a third, explicit state and cannot be read until initialized.

For each type, the compiler must know whether all-zero bits represent a valid value. This avoids the common low-level mistake of treating zero bytes, integer zero, a null pointer and a default value as interchangeable.

### 4.4 Cartesian data and vectors

A vector is a value with a fixed element type, lane count and alignment. A two-coordinate `vec<i32, 2>` has two ordered lanes; it is not a dynamically sized list. Operations specify lane-wise or horizontal behavior. A target-specific SIMD implementation must match the scalar reference for overflow, NaN, masks, alignment and tail handling.

Matrix and coordinate types should be library-level compositions over fixed vectors until a hardware use case justifies dedicated syntax.

## 5. The low-level standard library vocabulary

The themed names are library concepts and examples, not special parser keywords:

- **Hunter / `scan.*`:** bounded search, byte matching, first/last index, and prefix comparison. Every operation accepts an explicit view and length.
- **Vyun / `stream.*`:** a zero-copy cursor over a byte view with checked advance, peek, take and remaining-length operations. The cursor does not allocate or own the bytes.
- **Warrior / `atomic.*`:** compare/exchange and state-transition primitives with explicit success and failure memory orders.
- **Soldier / `bits.*` and `layout.*`:** fixed-width fields, masks, register maps and target layout descriptors. A descriptor cannot execute an MMIO access.
- **Jing / `opt.*`:** deterministic, semantics-preserving compiler transformations. Optimization metadata is never a substitute for conformance tests.

This vocabulary should make examples memorable while keeping the core language small. Public library APIs remain descriptive and stable; branding must not obscure widths, errors or side effects.

## 6. Effects, capabilities and concurrency

Functions declare effects through `effects(...)`. The current set is:

- `memory_read`
- `memory_write`
- `concurrency`
- `io_read`
- `io_write`
- `telemetry`
- `comptime`

The verifier checks local intrinsic effects and transitive callee effects. A call cannot hide an effect that is absent from its caller's signature. A `pure` function has no runtime effects.

Future additions such as `unsafe_memory`, `device_io`, `firmware` or `interrupt_control` must not be added as ordinary permissive flags. They require separate capability-bearing types, target qualification, authorization and recovery contracts.

The memory-order vocabulary follows the conventional relaxed/consume/acquire/release/acq_rel/seq_cst ordering family. The language validates the allowed order for each operation, including compare-exchange failure ordering. The compiler must not weaken an order silently.

## 7. Error and result semantics

A fallible operation returns an explicit result carrier. The intended model is:

- success carries a value of the declared type;
- failure carries a stable domain error code and optional bounded detail;
- failure does not publish partially initialized output unless the function contract explicitly permits it;
- callers must inspect or propagate failure before consuming the payload;
- error ABI layout is versioned and independent from the source checker diagnostic format.

The current parser recognizes result carrier types but does not provide a general `?` propagation operator, runtime error ABI or automatic unwinding. Those features must wait for an explicit ownership and cleanup model.

## 8. Control flow, functions and modules

The current frontend accepts straight-line functions and acyclic calls. The following constructs are planned in dependency order:

1. typed conditions and `if/else` with a definite-assignment analysis;
2. bounded `while` and range loops with explicit termination and resource limits;
3. `break` and `continue` with well-defined control-flow edges;
4. `match` over closed enums with exhaustive-case checking;
5. aggregate declarations and field projections;
6. imports, visibility and module dependency validation;
7. generic functions and compile-time type parameters with bounded evaluation.

Before branches are accepted, the compiler needs a real control-flow graph and dominance-based definite assignment. Before loops are accepted, the runtime/IR needs defined loop semantics, cancellation/resource bounds where relevant, and a verifier for control-flow integrity. A syntax-only branch keyword is not sufficient.

No implicit function overloading, dynamic dispatch, closures or hidden heap allocation is part of the initial design.

## 9. Machine model and ABI

The source target names the intended machine contract. The current frontend accepts only `x86_64`; it must not use the machine running the parser as an implicit target.

A target descriptor will eventually include:

- architecture and subarchitecture;
- pointer width and endianness;
- integer and vector alignment;
- register classes and reserved registers;
- stack alignment and red-zone policy;
- calling convention and argument/result classification;
- relocation and object format;
- permitted instruction-set features;
- OS-enabled vector-state requirements;
- target data layout and ABI revision.

The first executable backend should qualify one target end-to-end before claiming portability. ELF and PE/COFF are separate object-format contracts; neither is implied by parsing a source file. Reaper DABI64 and the existing Pytyliki C ABI remain distinct boundaries until an explicit adapter contract proves their compatibility.

## 10. Compiler and toolchain architecture

The intended compiler pipeline is:

```text
.ptl source
   |
   v
bounded lexer + parser
   |
   v
source AST + byte-accurate spans
   |
   v
name/type/effect/constant verification
   |
   v
typed Pytyliki IR (PIR)
   |
   v
control-flow and ownership verification
   |
   v
machine IR (MIR)
   |
   v
instruction selection + register allocation
   |
   v
ABI lowering + relocations
   |
   v
ELF or PE/COFF object
   |
   v
linker + executable
```

Each stage has a versioned input/output contract and a standalone verifier. The typed IR is the first stable lowering boundary; it must contain exact types, effects, target layout references, source spans and explicit memory operations. Machine IR then adds machine register classes, calling-convention locations and target instruction constraints.

The assembler and linker may initially be external, but commands must be passed as argument vectors without a shell, with a recorded tool identity, version, target and exit status. The compiler must never claim it emitted an object unless an object file was actually produced and validated.

## 11. Diagnostics and conformance

A diagnostic is a structured record with:

- stable code;
- phase (lex, parse, name, type, effect, constant, IR, ABI, backend, link);
- severity;
- primary source span and optional secondary spans;
- concise message;
- expected/found types when applicable;
- deterministic ordering.

The source checker already returns a stable status code plus line/column/message. Rich diagnostic IDs and source maps are a later compatible extension.

Each semantic feature must have positive, negative, malformed-input and boundary cases. Compiler-produced artifacts must additionally be checked by independent object inspection and executed against reference fixtures on a qualified target. Fuzzing must cover token boundaries, malformed numeric literals, string escapes, truncated input and maximum capacities.

## 12. Security and hardware boundaries

The default compiler and host utility are non-privileged. Source text cannot grant itself access to process memory, devices, MSRs, firmware or physical memory. MMIO and DMA require an explicit platform capability and a target-specific backend with ownership, bounds, ordering, authorization and recovery.

Discovery remains read-only. A `device` address-space type or register-layout declaration does not authorize reads or writes. Inline assembly, when introduced, must declare clobbers, inputs, outputs, target features and unsafe effects; it cannot bypass the capability model.

## 13. Implemented versus planned

| Capability | Current verified repository scope | Not yet claimed |
|---|---|---|
| Source grammar | Bounded function-first `.ptl` grammar | General expression/control-flow grammar |
| Lexing/parsing | C11 fixed-capacity bootstrap frontend | Self-hosted parser or compiler |
| Types | Fixed scalar/view/capability/result registry; Core 1.1 signed literal bounds | User-defined records, pointers, arrays, vectors or generics |
| Semantics | Function signatures, intrinsic typing, effects, acyclic calls, atomic-order checks, bit-range checks and bounded comptime forms | Full control-flow, borrow checking, runtime memory safety |
| Signed arithmetic | Signed literal checking and checked i64 intrinsic signatures | Native arithmetic execution or code generation |
| CLI/build | Standalone source checker and CTest wiring in this branch | Release qualification until CI passes |
| IR/backend | No source compiler IR/backend in this frontend | Native objects, relocations, linker or executable output |
| Runtime | Existing separate C11 native mechanisms | A Pytyliki source runtime or FFI parity |
| Hardware | Declarative KREMNIY profile and bounded test contracts | Physical MMIO/DMA/firmware execution |

## 14. Delivery sequence

| Stage | Deliverable | Acceptance evidence |
|---:|---|---|
| 1 | Source checker integrated into CMake and CI | CLI, unit tests and example smoke tests pass on supported toolchains |
| 2 | Signed numeric semantics and checked i64 contract | Full positive/negative width-boundary tests; stable IDs and layouts |
| 3 | Typed pointer, slice and address-space model | Ownership/lifetime rules and denied-address-space negative tests |
| 4 | Aggregate layout and explicit zero semantics | Golden size/alignment/offset fixtures for each qualified target |
| 5 | Structured diagnostics and canonical typed PIR | AST/IR invariants, malformed IR rejection and stable source maps |
| 6 | Branches, loops and definite assignment | Control-flow verifier and exhaustive branch/boundary tests |
| 7 | Result propagation and cleanup semantics | Runtime error ABI, error-path tests and resource-lifetime verification |
| 8 | x86_64 machine backend | Independent object inspection, ABI fixtures and executable parity |
| 9 | ELF and PE/COFF target contracts | Reproducible object output and separate platform toolchain CI |
| 10 | Self-hosting and broader ISA support | Bootstrap comparison, cross-target conformance and target-specific evidence |

The next correct milestone is not to add decorative syntax or claim a complete compiler. It is to make the existing frontend a real, tested build product, close the currently declared signed numeric gap, and then add typed memory semantics before code generation.
