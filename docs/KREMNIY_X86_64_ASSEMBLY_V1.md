# KREMNIY x86-64 encoder and ELF64 object writer v1

## Scope

KREMNIY now exposes a fixed-capacity, no-allocation x86-64 encoding API and
an ELF64 ET_REL writer that packages caller-supplied machine-code bytes into
a relocatable object containing:

- an executable .text section;
- a null symbol, a section symbol and one global STT_FUNC symbol;
- .symtab, .strtab and .shstrtab sections;
- deterministic little-endian ELF64 metadata.

The encoder uses architectural register numbers RAX=0 through R15=15 and
returns bytes in a caller-owned 4 KiB output record. It currently supports the
explicit opcode set in kremniy_x86_64.h (register/immediate moves, selected
integer ALU operations, push/pop, indirect call/jump, syscall, int3, leave,
nop and ret).

## Safety and limits

- At most 256 typed instructions and 4096 encoded bytes per call.
- No heap allocation, file access, instruction execution, syscalls or MMIO.
- Invalid registers, unsupported operations and out-of-range immediates return
  stable status codes.
- ELF text is limited to 64 KiB; symbol names are limited to 128 bytes.
- The ELF writer accepts a caller-owned byte slice and a bounded ASCII symbol
  name. Callers must not overlap input and output buffers.
- Insufficient output capacity is reported before output is modified.

## Deliberate boundary

This is a tested native encoding/object-emission subset, not a complete
NASM/GAS replacement, x86 ISA database or general-purpose linker. It does not
yet parse source text, resolve labels, emit relocation records, support all
addressing modes, SIMD/FPU instruction sets or all privilege extensions.
Source-level assembly semantics remain outside the Pytyliki native mechanism
boundary.


## v1.1 — bounded address and relative-control-flow forms

The native encoder additionally supports:

| Form | Instruction record | Encoding contract |
|---|---|---|
| Register load | `MOV_REG_MEM_BASE_DISP32` | `destination = data register`, `source = base register`, `immediate = signed disp32` |
| Register store | `MOV_MEM_BASE_DISP32_REG` | Same register fields; stores the data register to the addressed memory operand |
| Address calculation | `LEA_REG_BASE_DISP32` | Same base-plus-displacement fields |
| RIP-relative load | `MOV_REG_RIP_DISP32` | `destination = data register`, `source = 0`, signed disp32 from the end of the instruction |
| RIP-relative address | `LEA_REG_RIP_DISP32` | Same RIP-relative displacement rule |
| Direct control flow | `JMP_REL32`, `CALL_REL32`, `JZ_REL32`, `JNZ_REL32` | Signed rel32 from the end of the encoded instruction |

Base addressing uses ModR/M with a deterministic disp32 and emits SIB when the base is RSP/R12. RBP/R13 are encoded with the explicit disp32 form. REX.W/R/B bits are derived from the selected 64-bit data and base registers. Displacements outside the signed 32-bit range are rejected with `KREMNIY_X86_64_IMMEDIATE_RANGE`.

The instruction record layout and existing opcode values are unchanged. Encoding remains fixed-capacity, allocation-free and transactional: a rejected instruction does not modify the caller's output record. The bytes are returned as data and are never executed by the encoder.

### Roadmap evidence boundary

This increment supplies a tested portion of the uploaded machine-code roadmap: instruction-byte encoding, REX/ModR/M/SIB construction, base-plus-displacement addressing, RIP-relative addressing, rel32 control flow, explicit range rejection and deterministic regression vectors.

It does **not** implement an assembly text parser, label resolution, relocation records, a complete linker, SIMD/FPU encodings, PE/COFF output, executable loading, ABI/unwind validation, runtime instruction dispatch, hardware execution, signing or production-release attestation. The existing ELF64 writer remains a separate bounded ET_REL emitter that accepts caller-supplied bytes; this encoder increment does not silently connect or expand its relocation semantics.
