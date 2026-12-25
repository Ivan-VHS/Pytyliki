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
| 56 | PARTIAL | Added modules/kremniy_x86_64: deterministic fixed-subset x86-64 encoder with register, base+disp32, RIP-relative and rel32 branch forms; golden-byte, range/error and transactional-output tests are in CTest. This is not a complete assembler, source backend, relocation resolver or ARM64/RISC-V implementation. |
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


## Second source checklist: x86-64 machine code and assembler (200 points)

Source: user-provided "Дорожная карта: 200 шагов от нуля до 100% production-ready на самом низком уровне (Машинный код / Ассемблер x86_64)".

### Evidence added in this increment

- modules/kremniy_x86_64 is a fixed-capacity, allocation-free x86-64 instruction encoder.
- Golden byte fixtures cover supported GPR, base+disp32/SIB, RIP-relative and rel32 branch forms.
- Negative and boundary fixtures cover invalid registers/operands, signed displacement limits, instruction-count limits and transactional output.
- Root CMake builds, links, installs and tests the new module.
- The emitted bytes are not executed by this module or its tests.

### Requirement status by area

| Checklist range | Status | Evidence boundary |
|---|---|---|
| 1–25: ISA, instruction encoding, registers, addressing, ABI and processor behavior | PARTIAL | The encoder implements a deliberately small x86-64 subset. CPUID assembly probes exist elsewhere, but feature negotiation is not connected to this encoder. Full REX/VEX/EVEX, SIMD, memory ordering and ABI conformance are not complete. |
| 26–50: assembler/linker, ELF/PE, hardening flags and reproducible build | PARTIAL / AUDIT REQUIRED | ELF64 object-writing code and assembly sources exist. No general assembler, label/relocation/linker pipeline, PE/COFF writer or hardened executable-release qualification is added here. |
| 51–75: modular architecture, memory, allocation and error contracts | PARTIAL / EXISTING, AUDIT REQUIRED | Existing checked arithmetic, arena/pool APIs and explicit copy/move/zeroize contracts provide related native mechanisms. Full ownership/resource lifecycle and no-heap source-compiler enforcement are not established. |
| 76–100: exploit mitigation, sandbox, signatures and security review | NOT IMPLEMENTED / AUDIT REQUIRED | No security claim is made for CET, CFI, constant-time coverage, syscall sandboxing, privilege dropping, speculative-execution mitigation, signing, complete SBOM or independent review. |
| 101–125: testing, differential verification and determinism | PARTIAL | Encoder golden-byte, negative, boundary and transactional-output tests are added. Independent assembler differential tests, fuzzing, soak/stress, unwind and formal verification remain open. |
| 126–150: performance and optimization | EXISTING, AUDIT REQUIRED | Repository measurement facilities exist. No x86-64 encoder performance baseline, SLO or regression threshold is claimed. |
| 151–175: telemetry, operations and release | EXISTING, AUDIT REQUIRED | Repository workflows and evidence components exist; production runbook, canary/rollback and SLO evidence for this encoder remain absent. |
| 176–200: long-term maintenance and production readiness | PARTIAL / NOT IMPLEMENTED | General repository CI and architecture contracts exist. LTS, incident response, ISA errata tracking, sustained fuzzing and a complete production release gate are not established. |

### Current encoder limits

- Maximum 256 instructions and 4096 output bytes per call.
- No heap allocation, system calls, executable memory allocation or code execution.
- Register ids 0–15 map to architectural GPR encodings.
- Memory operands use a base register and signed disp32; RSP/R12 use SIB.
- RIP-relative and direct branches take caller-supplied signed rel32 displacements from instruction end.
- There is no label table, symbol resolver, fixup pass, relocation writer, parser, macro system, disassembler or full assembler syntax.

### Release boundary

This increment is a tested encoder slice, not "200/200 complete" and not a production-ready standalone assembler or OS toolchain. Each requirement must be implemented and independently verified before promotion.
