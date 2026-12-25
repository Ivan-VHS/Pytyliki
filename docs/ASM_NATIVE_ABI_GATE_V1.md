# Pytyliki Native ASM Gate v1

## Purpose

This gate adds one small, reviewable x86-64 assembly primitive to the Pytyliki native layer. Its public contract is independent of the object-file format: NASM emits ELF64 for Linux and Win64 COFF for Windows, while the register-level calling convention is selected explicitly for each target.

The routine is deliberately bounded. It does not probe hardware, access MMIO, perform DMA, patch code, allocate memory, call libc, use TLS, or maintain global state.

## Canonical ABI

    int asm_add_checked(uint64_t lhs, uint64_t rhs, uint64_t *out_value);

| Return | Meaning | Output pointer |
| --- | --- | --- |
| 0 | Addition succeeded | Receives the exact sum |
| 1 | Unsigned 64-bit overflow | Remains unchanged |
| 2 | Null output pointer | Not dereferenced |

The output is committed only after overflow has been ruled out. Failure behavior is deterministic and never exposes a partial result.

## Register contract

| Target ABI | lhs | rhs | out_value | Result |
| --- | --- | --- | --- | --- |
| System V AMD64 | RDI | RSI | RDX | EAX |
| Windows x64 | RCX | RDX | R8 | EAX |

Only RAX and arithmetic flags are clobbered. The routine does not touch nonvolatile registers or the stack. The caller owns the writable output buffer.

## Build integration

The root CMake build detects NASM opportunistically on supported 64-bit Linux and Windows targets. When NASM is present, it adds `pytyliki_asm_x86_64` and links the primitive into `pytyliki_core`. When NASM is absent, the existing portable build remains unchanged and the optional assembly target is skipped.

The independent CI gate always installs NASM and tests both object formats.

## ELF/Linux gate

The Linux job builds a freestanding PIE smoke executable with a direct `_start` entry and the Linux `exit` syscall. It has no CRT startup or libc dependency. A second C11 differential runner links against the same NASM object and is built with AddressSanitizer and UndefinedBehaviorSanitizer.

`verify_elf_hardening.sh` rejects RWX load segments, an executable or missing GNU stack, TEXTREL and non-PIE ELF images. Full RELRO is required whenever the image has dynamic dependencies. A freestanding image without dynamic relocations is reported separately because RELRO has no relocation target there.

## PE/COFF/Windows gate

The Windows job assembles the same source as Win64 COFF, runs the C11 ABI runner with MSVC, and links a no-entry DLL for image-level inspection. The DLL is linked with ASLR, HighEntropyVA and NX compatibility enabled. The PE verification script requires those flags and rejects any section combining write and execute permissions.

The ABI function is not used as a DLL entry point. The exported test DLL uses `/NOENTRY`; the function remains an ordinary exported leaf routine.

## Evidence

The C11 suite checks null output, ordinary addition, zero, the exact `UINT64_MAX` boundary, overflow without output mutation and 100,000 reproducible differential cases. CI also stores object disassembly and ELF/PE inspection output as workflow artifacts.

This gate verifies one x86-64 ABI primitive and its binary hardening path. It does not certify a complete Pytyliki compiler, a general-purpose assembly backend, every x86-64 processor or privileged hardware access.
