# Pytyliki low-level language — 200-point realization v1

**Source checklist:** user-provided "200 пунктов: как сделать низкоуровневый язык лучше конкурентов".  
**Primary workstream:** Language Engineering.  
**Primary language:** Pytyliki.  
**Native bootstrap:** C11, retained only while the source-language migration is incomplete.

## Status contract

- **IMPLEMENTED (native API):** source, tests and a native API exist; this does not imply Pytyliki source lowering.
- **PARTIAL (source frontend):** syntax and type/effect checking exist; no source execution or native code generation is implied.
- **EXISTING, AUDIT REQUIRED:** related repository components exist, but the complete acceptance criteria have not been re-audited here.
- **PLANNED / NOT IMPLEMENTED:** no verified implementation evidence is claimed.

## Executed in this increment

| Checklist point | Status | Evidence / limit |
|---:|---|---|
| 2 | IMPLEMENTED (native API); PARTIAL (source frontend) | Explicit non-overlapping copy and overlapping move APIs; typed source intrinsics and effect checks. Runtime source lowering remains absent. |
| 13 | IMPLEMENTED (native API); PARTIAL (source frontend) | `pl_memory_zeroize` wipes caller-owned bytes using volatile stores; typed source intrinsic is checked. Runtime source lowering remains absent. |
| 3 | IMPLEMENTED (native API, u64) / PARTIAL (source frontend) | New C11 module implements checked add/subtract/multiply/divide, wrapping add/subtract/multiply and saturating add/subtract/multiply for u64 with boundary tests. Source intrinsics remain type/effect checked only; lowering/execution, other integer widths, signed semantics and trapping remain incomplete. |
| 5 | EXISTING, AUDIT REQUIRED | Arena and pool APIs exist; a complete allocator interface including stack/heap and lifetime parity remains unverified. |
| 6 | PARTIAL | A freestanding/no-allocation target descriptor exists; end-to-end enforcement by a complete compiler is not present. |
| 20 | PARTIAL | Built-in layout queries and KREMNIY layout checks exist; user-defined source types and layout manifests remain incomplete. |
| 29 | PARTIAL | KREMNIY has typed address regions; a canonical cross-target memory-map export remains to be qualified. |
| 45 | PARTIAL | Function-level effects exist in the bootstrap frontend; no_alloc/no_panic/no_io/rt_safe are not fully implemented. |
| 56 | PARTIAL | x86-64 native encoding exists in a bounded subset; end-to-end ARM64/RISC-V source backends do not. |
| 57 | PARTIAL | RIP-relative instruction encoding exists; a complete PIC compiler/linker pipeline does not. |
| 60 | PARTIAL | Deterministic test vectors exist for selected encoders/objects; whole-compiler deterministic output is not established. |
| 74 | PARTIAL | Reproducibility tooling exists for selected artifacts; compiler-wide build-id and release provenance remain. |
| 86 | PARTIAL | A stable native C ABI exists; source-language ABI lowering across targets remains incomplete. |
| 97 | EXISTING, AUDIT REQUIRED | SHA-256 and artifact-manifest facilities exist; a first-class language-level API is not implied. |
| 106 | PARTIAL | Source spans and stable error codes exist; fix-it diagnostics and full multi-error recovery remain incomplete. |
| 116 | PARTIAL | The source-only checker verifies signatures/effects/constants/call graph; this is not a native compiler. |
| 128 | EXISTING, AUDIT REQUIRED | ASan/UBSan build profiles exist; MSan/TSan/LSan and cross-target coverage require separate evidence. |
| 146 | PARTIAL | Two-pass reproducibility checks exist for selected native artifacts; the whole language toolchain is not covered. |
| 176 | EXISTING, AUDIT REQUIRED | CLI tools exist; a single canonical build/test/bench/audit/fmt/check driver is not established. |
| 183 | EXISTING, AUDIT REQUIRED | GitHub Actions gates exist; complete template coverage and required-rule enforcement need audit. |
| 185 | PARTIAL | Versioned language/ABI contracts and conformance tests exist; full-language formal conformance is not established. |
| 191 | EXISTING | CMake is the repository build graph; independent Ninja/Make acceptance remains to be checked. |
| 195 | PARTIAL | The C11 bootstrap and Pytyliki source-checker migration path exist; source code does not yet replace the C runtime. |
| 196 | EXISTING | Ownership documents separate language core from GUI/domain application layers; ongoing enforcement remains a review gate. |

All other checklist points are **AUDIT REQUIRED** or **PLANNED** until their exact acceptance criteria are mapped to a canonical owner, implementation, negative/boundary tests and target-specific evidence. The checklist is a requirements catalogue, not proof of implementation.

## Current source-language acceptance

The function-first frontend accepts at most 65,536 source bytes, 16 functions, 12 parameters per function, 24 locals, 32 operations, five call arguments and 256 bytes of generated compile-time data. It type/effect-checks a straight-line function subset for x86-64. It does not compile objects, link, execute code, allocate at runtime, access devices, or lower the new memory intrinsics.

The root CMake graph now builds and installs the frontend library, the source-check CLI and its public header. CTest invokes the frontend unit tests and both source examples. This closes a build-graph omission; it does not upgrade frontend maturity.

## Next blocking gates

1. Specify and test the source-value/error ABI before adding an interpreter or runtime bridge.
2. Add explicit lifetime/ownership and alias-region semantics before claiming source-level borrow/noalias guarantees.
3. Add canonical typed IR and independent verification before branch/loop lowering.
4. Connect source intrinsics to native implementations through a versioned, capability-bounded ABI and differential tests.
5. Add object emission and relocation/linker support only after target-specific ABI fixtures pass.
6. Promote each of the 200 requirements independently; never bulk-promote statuses by documentation or catalogue count.
