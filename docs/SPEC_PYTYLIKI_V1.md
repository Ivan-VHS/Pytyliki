# SPEC-PYTYLIKI-v1 — KREMNIY hardware profile

**Language contract:** `pytyliki.ptl/v1`  
**Hardware profile:** `pytyliki.kremniy/v1`  
**Implementation owner:** Pytyliki C11 core  
**Baseline target:** `x86_64-sysv64-lp64`  
**Status:** normative profile and native layout validator; source frontend and ELF emitter remain explicit compiler gates

## 1. Authority and boundary

Pytyliki owns bounded native validation, target descriptions, binary layout contracts and hardware-facing primitives. KREMNIY is the hardware-first declarative profile of Pytyliki Lang (`.ptl`), not a competing general-purpose language and not an authorization mechanism.

Reaper owns source-level policy, dependency/state-transition planning, typed semantic intent and compatibility decisions. Reaper may emit a versioned plan that Pytyliki validates. Pytyliki does not infer policy from Reaper source and does not grant privilege.

DAK and its trusted drivers own privileged execution. A declaration of `phys`, `virt`, `mmio`, `port`, `dma`, an IRQ or a barrier is descriptive until a trusted target adapter validates capabilities and performs the operation. Parsing or validating a file must never read/write a device or install a driver.

Normative sources for this profile are this document, `contracts/pytyliki-layout.v1.json`, the C11 API in `src/layout_contract.h`, and the native layout conformance tests.

## 2. v1 target profile

The only standard target tuple in v1 is:

| Property | Required value |
|---|---|
| ISA | `x86_64` |
| Data model | `LP64` (`int` 32, `long` 64, pointer 64) |
| Calling convention | System V AMD64 ABI (`sysv64`) |
| Byte order | little-endian |
| Object format | ELF64, class 64, machine x86-64 |
| Execution model | freestanding |
| Allocation | `no_alloc` in the hardware-validation and interrupt-safe subset |
| Integer widths | fixed-width `u8/u16/u32/u64` and `i8/i16/i32/i64` |

A target profile must declare every property. Host defaults are not a substitute for target selection. A compiler must reject a target tuple it does not implement rather than silently using the host ABI.

The CI ABI probe verifies the host toolchain's x86-64 LP64 layout and emits a freestanding ELF64 object for inspection. This probe is evidence about the C ABI fixture, not evidence that a .ptl compiler or ELF object writer exists.

## 3. Address domains

The v1 address-domain names are distinct types:

| Domain | Meaning | Restrictions |
|---|---|---|
| `phys<T>` | Physical address | Opaque integer-like address; dereference only through a trusted map/adapter |
| `virt<T>` | Virtual address | Valid only inside the declared address-space and lifetime contract |
| `mmio<T>` | Device memory register | Volatile access, width/alignment validation, capability gate and target fence |
| `port<T>` | x86 I/O-port address | Separate from memory addresses; privileged `in/out` only through a DAK driver |
| `dma<T>` | DMA-visible buffer or address | Requires explicit device, direction, extent, alignment and lifetime; physical contiguity is not inferred |

There is no implicit cast between domains. A conversion must name the source domain, destination domain, extent and owning adapter contract. Integer arithmetic on a domain value does not manufacture a valid mapping.

The native low-level contract already models non-overlapping memory regions, permissions, access alignment, MMIO capabilities, fences, IRQ registrations and bounded registries. Those APIs validate descriptors; their backend callbacks remain the trusted boundary.

## 4. .ptl declarative grammar

The following EBNF freezes the v1 source surface. It is a specification of the intended frontend; the current repository does not yet contain a complete .ptl lexer/parser. Until that frontend and its corpus runner exist, source fixtures are specification fixtures and must not be labeled parser-conformant.

```ebnf
translation-unit = module-declaration, target-declaration,
                   { declaration } ;

module-declaration = "module", qualified-name, newline ;
target-declaration = "target", target-name, "{",
                     "isa", "x86_64", ";",
                     "abi", "sysv64", ";",
                     "model", "LP64", ";",
                     "endian", "little", ";",
                     "mode", "freestanding", ";",
                     "no_alloc", ";",
                     "}" ;

declaration = region-declaration | type-declaration
            | contract-declaration | irq-declaration
            | barrier-declaration ;

region-declaration = "region", identifier, ":",
                     address-domain, "<", scalar-type, ">",
                     "at", integer, "size", integer,
                     "align", integer, permission-set, ";" ;

address-domain = "phys" | "virt" | "mmio" | "port" | "dma" ;
permission-set = "ro" | "rw" | "rx" | "device-r" | "device-rw" ;

type-declaration = "type", identifier, "=",
                   ( struct-type | union-type | array-type ), ";" ;
struct-type = "struct", [ "packed" | "align", "(", integer, ")" ],
              "{", { field-declaration }, "}" ;
union-type = "union", [ "packed" | "align", "(", integer, ")" ],
             "{", { field-declaration }, "}" ;
array-type = "[", integer, "]", scalar-type ;
field-declaration = identifier, ":", scalar-type,
                    "@offset", "(", integer, ")",
                    [ bit-field ], ";" ;
bit-field = "@bits", "(", integer, ",", integer, ")" ;

contract-declaration = "contract", identifier, ":",
                       contract-expression, ";" ;
contract-expression = "sizeof", "(", qualified-name, ")", comparison, integer
                    | "alignof", "(", qualified-name, ")", comparison, integer
                    | "offsetof", "(", qualified-name, ",", identifier, ")",
                      comparison, integer
                    | "static_assert", "(", boolean-expression, ")" ;

irq-declaration = "irq", "handler", identifier, "vector", integer,
                  "bounded", "no_block", "no_alloc", ";" ;
barrier-declaration = "barrier", "memory", memory-order, ";" ;
memory-order = "relaxed" | "acquire" | "release" | "acq_rel" | "seq_cst" ;

scalar-type = "u8" | "u16" | "u32" | "u64"
            | "i8" | "i16" | "i32" | "i64" ;
comparison = "==" | "!=" | "<" | "<=" | ">" | ">=" ;
```

Identifiers and integer literals are ASCII in v1. Integer literals are unsigned decimal or `0x` hexadecimal without separators or suffixes. Comments start with `#` and end at LF. Newline is significant between top-level declarations; braces and semicolons delimit nested declarations. Unknown attributes and target properties are errors, not ignored extensions.

## 5. Layout semantics

The C11 layout validator implements the explicit-layout contract used by the frontend:

- scalar size is positive; alignment is a power of two and divides the scalar size;
- arrays use a positive count and element size; multiplication is checked for overflow;
- natural structs require each field offset to satisfy its declared alignment;
- a packed aggregate uses aggregate alignment 1 and does not silently rewrite caller-supplied offsets;
- struct members may not overlap; the final size is the maximum member end rounded up to aggregate alignment;
- unions place all fields at offset zero; size is the maximum member size rounded up to aggregate alignment;
- bitfields name their storage-unit offset/size and bit range explicitly; overlapping storage is allowed only for disjoint bit ranges in the same storage unit;
- every field must be inside the aggregate, field names must be unique, and all arithmetic is checked;
- `sizeof`, `alignof` and `offsetof` contracts compare against these validated values.

The layout API receives caller-owned descriptors and performs no allocation. It validates an already-lowered descriptor; it is not a .ptl parser or a C compiler layout oracle.

## 6. no_alloc and interrupt context

`no_alloc` is a static effect promise, not a hint. A code path declared `no_alloc` must not allocate directly or indirectly, including hidden allocator calls introduced by a runtime, standard library, logging or error path. The C11 layout validator itself uses bounded caller-owned memory only.

An IRQ handler must additionally be bounded and non-blocking. The profile rejects declarations that request allocation, blocking I/O, unbounded iteration or unreviewed runtime services in IRQ context. An actual compiler must propagate these effects through the call graph before it may claim IRQ or `no_alloc` conformance.

This repository change supplies executable validation for memory-map/IRQ primitives already present and for explicit type-layout descriptors. Full call-graph effect analysis is not claimed.

## 7. Error catalogue

The layout validator returns stable statuses:

| Code | Meaning |
|---|---|
| `PYT-LAYOUT-0000` | Valid layout |
| `PYT-LAYOUT-0001` | Invalid argument or uninitialized diagnostic |
| `PYT-LAYOUT-0002` | Unsupported descriptor ABI |
| `PYT-LAYOUT-0003` | Invalid type or aggregate |
| `PYT-LAYOUT-0004` | Invalid field descriptor |
| `PYT-LAYOUT-0005` | Misaligned field |
| `PYT-LAYOUT-0006` | Overlapping fields or bit ranges |
| `PYT-LAYOUT-0007` | Field outside aggregate |
| `PYT-LAYOUT-0008` | Integer overflow |
| `PYT-LAYOUT-0009` | Invalid bitfield storage/range |
| `PYT-LAYOUT-0010` | Declared aggregate size/alignment mismatch |

Machine status and field index are authoritative. Message text is explanatory and must not be parsed by callers.

## 8. Conformance and CI

`tests/test_layout_contract.c` exercises valid scalar/array/struct/packed/union/bitfield descriptors and invalid overlap, misalignment, out-of-bounds, overflow, ABI and bitfield cases. `tests/x86_64_abi_probe.c` contains compile-time size/alignment/offset assertions for the target profile.

The `Pytyliki KREMNIY Conformance v1` workflow compiles the C11 validator with strict diagnostics, runs the positive and negative native corpus, compiles a freestanding x86-64 object and checks its ELF64 class/machine with `readelf` and `objdump`.

The .ptl source fixtures are retained as grammar goldens, but their manifest marks them `requires_frontend`. They do not count as passed parser tests. A full release claim additionally requires a .ptl lexer/parser, AST/source spans, layout-expression evaluator, Reaper-to-Pytyliki contract adapter and a real ELF64 object emitter with objdump/readelf golden checks.

## 9. Compatibility and versioning

The layout descriptor ABI is additive and independently versioned as `pytyliki.layout-contract/v1`. Existing `pytyliki.c-abi.v1`, low-level bus and flow-plan APIs are unchanged. Incompatible descriptor changes require a new ABI major version. The `.ptl` language version, KREMNIY profile version, target profile version and emitted artifact ABI are separate identities.

Any semantic change requires synchronized updates to this specification, the JSON contract, positive/negative fixtures, C implementation, tests, CI and downstream DAK/Repository OS evidence.
