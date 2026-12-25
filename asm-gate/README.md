# Pytyliki x86-64 ASM gate

This is a focused Linux ELF hardening and reproducibility gate for the existing
NASM example at `examples/native-languages/assembly/x86_64/add_nasm.asm`.
`src/kernel_add.asm` includes that canonical source instead of maintaining a
second implementation. The small `_start` program is a dedicated ELF smoke
entry, not a kernel or a new Pytyliki runtime.

## What is checked

- `endbr64` is emitted at `_start` and at the exported NASM function entry.
- ELF `NT_GNU_PROPERTY_TYPE_0` declares `GNU_PROPERTY_X86_FEATURE_1_AND` with
  both IBT (`0x1`) and SHSTK (`0x2`) bits.
- The linked output is ELF64 x86-64 PIE (`ET_DYN`), has `PT_GNU_PROPERTY`, a
  non-executable `GNU_STACK`, `GNU_RELRO`, immediate binding, no RWX `LOAD`
  segment and no `TEXTREL`.
- GNU ld emits a content-derived SHA-1 build-id. A second clean build is
  compared against the first build with SHA-256 artifact hashes.
- The C differential runner calls the NASM function through a function pointer
  and checks ordinary and wrapping `uint64_t` additions.

## Reproducibility boundary

The workflow fixes `SOURCE_DATE_EPOCH`, `LC_ALL`, and `TZ`, then builds twice in
separate output directories with the same runner toolchain. This demonstrates
same-toolchain reproducibility; it does not claim byte identity across
arbitrary compiler, linker, NASM, libc, or operating-system versions. The
build-id identifies the linked artifact; it is not a signature or proof of a
source commit by itself.

The CI verifies CET metadata and executes the smoke binaries, but it does not
claim that the runner has hardware CET enabled. Actual IBT/SHSTK enforcement
still depends on CPU support and OS/loader enablement. A hardware-specific
runtime test must be run separately on a platform that exposes those features.

## Hash manifest paths

`verify_hashes.sh` accepts repository-root-relative artifact paths, removes
leading `./`, rejects absolute paths and `..` traversal, and sorts entries by
path. Filenames containing spaces are supported; filenames containing newlines
are intentionally rejected because they cannot be represented unambiguously in
the line-oriented manifest.
