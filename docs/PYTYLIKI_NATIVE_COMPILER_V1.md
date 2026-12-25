# Pytyliki Native Compiler — bounded bootstrap slice v1

**Status:** experimental / partial.  
**Implementation boundary:** C11 bootstrap compiler consuming the Pytyliki Core v1 frontend.  
**Targets:** x86_64 machine code, System V AMD64 + ELF64, Win64 + COFF64.

This is the first executable compiler slice, not a claim that the complete compiler architecture is finished or self-hosted. LLVM is not used. The compiler intentionally rejects source programs outside the subset listed below.

## 1. Pipeline implemented in v1

\`\`\`text
.ptl source
  -> existing bounded Pytyliki Core lexer/parser/type+effect checker
  -> arena-resident flat SSA-like IR pools (uint32_t refs)
  -> one-block scalar lowering
  -> spill-only stack frame
  -> x86_64 encoder
  -> raw code | ELF64 ET_REL | COFF AMD64 object
\`\`\`

The source frontend remains the existing \`pytyliki_source_frontend\`; its parser is allocation-free and produces the versioned \`pytyliki_source_module_v1\`. The native compiler places that bounded module and all IR arrays in caller-owned arena storage. IR arrays are reached through \`uint32_t\` byte offsets; instruction operands and block/function ranges are numeric indexes. The arena owns all temporary compiler data and can be reset between compilations.

## 2. Source operations supported

The function must be a single pure scalar function with one straight-line basic block. The supported parameter/result scalar types are \`bool\`, \`u32\`, \`u64\`, and \`usize\` (\`usize\` lowers as 64-bit on x86_64).

| Source operation | Lowering |
|---|---|
| return parameter/local | scalar return in RAX |
| \`bits.rotate_left_u64(x, n)\` | \`ROL r64, CL\` |
| \`add.wrap(a, b)\` | 64-bit modulo addition |
| \`add.sat(a, b)\` | unsigned saturating addition |
| integer literal in supported expression positions | \`MOV r64, imm64\` |

\`add.chk(a, b)\` is part of the typed source vocabulary and returns \`result_u64\`, but code generation rejects it until the result-carrier ABI and error representation are normative. It is never silently lowered to wrapping arithmetic.

Example:

\`\`\`pytyliki
module native.add_sat;
target x86_64;

fn add_sat(left: u64, right: u64) -> u64 effects(pure) {
    return add.sat(left, right);
}
\`\`\`

## 3. ABI and frame rules

- **System V AMD64:** integer arguments 1–6 arrive in \`RDI, RSI, RDX, RCX, R8, R9\`.
- **Win64:** integer arguments 1–4 arrive in \`RCX, RDX, R8, R9\`.
- Return values use \`RAX\`; \`u32\`/\`bool\` incoming values are zero-extended before being stored in the stack slot.
- Every virtual register currently receives an eight-byte \`FrameSlot\`. The frame is rounded to 16 bytes. The prologue preserves \`RBP\`; the emitted body uses only caller-saved scratch registers.
- No calls are emitted in v1. Consequently Win64 outgoing shadow-space reservation, call clobber modelling and stack-passed arguments are not implemented yet. Functions exceeding the ABI's available integer argument registers are rejected.
- Optional CET IBT emits \`endbr64\` and the ELF GNU property note for IBT.

The ABI adapter is selected independently from the encoder/object writer. ELF64 is paired with SysV AMD64; COFF64 is paired with Win64. Unsupported pairings fail before emission.

## 4. Object and relocation boundary

ELF64 output is an x86-64 relocatable object with \`.text\`, \`.note.GNU-stack\`, \`.symtab\`, \`.strtab\`, \`.shstrtab\`, and optional \`.note.gnu.property\`. COFF64 output is an AMD64 COFF object with \`.text\`, an external function symbol, and a string table. These formats are sufficient for the current self-contained scalar functions, which contain no external references.

The public relocation patch helper implements range-checked \`R_X86_64_PC32\`, \`R_X86_64_PLT32\`, and \`IMAGE_REL_AMD64_REL32\` arithmetic. The v1 object writers do **not** yet emit relocation records or unresolved external symbol references. They also do not emit \`.eh_frame\` / \`.pdata\` unwind information.

## 5. Explicitly not implemented yet

- Pratt expression parser, general AST arena and source-level structure/type layout resolver;
- multi-function modules, calls, control-flow edges, block-parameter copies, \`cond_br\`, loops, and trap blocks;
- full SSA verifier across arbitrary CFGs;
- CFG cleanup, constant folding, liveness-driven DCE, address-taken analysis, and linear-scan GPR/VEC register allocation;
- call lowering, caller/callee clobber masks, Win64 shadow space and stack-passed parameters;
- pointer loads/stores, globals, PIC data references, emitted relocation sections, linker integration and unwind metadata;
- vector/SIMD register allocation and emission;
- \`result_u64\` ABI, checked-add branching/trap/error propagation;
- self-hosted compiler implementation in Pytyliki source.

The IR data model reserves block, predecessor/successor, parameter and effect fields for those stages, but reserved fields are not implemented capabilities. In particular, v1 lowering currently creates one block and the backend uses deterministic spill-only allocation rather than linear scan.

## 6. Build and use

Build the dedicated compiler and CLI:

\`\`\`sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --target pytyliki-native-compile
ctest --test-dir build --output-on-failure
\`\`\`

Compile a source file to an ELF object (SysV):

\`\`\`sh
build/pytyliki-native-compile --abi sysv --format elf64 -ibt \\
  -o add_sat.o examples/native-compiler/add_sat.ptl
\`\`\`

Produce a Win64 COFF object from any host:

\`\`\`sh
build/pytyliki-native-compile --abi win64 --format coff64 \\
  -o add_sat.obj examples/native-compiler/add_sat.ptl
\`\`\`

\`raw\` emits only the function's machine-code bytes. The v1 input limit is 64 KiB; the CLI uses a 1 MiB compiler arena and a bounded 64 KiB output buffer. The CLI does not invoke a linker or produce an executable.

## 7. Evidence required for the next milestone

Before claiming a full compiler, add differential semantic tests for each supported source operation, multi-block CFG lowering and SSA-edge copy resolution, linear-scan allocation with ABI clobber tests, relocation-record round trips, unwind verification, and cross-host tests on Linux and Windows. Keep unsupported source constructs as explicit diagnostics until their semantics and ABI are implemented.


## 8. Runnable Linux executable slice

The compiler CLI also exposes an intentionally narrow end-to-end executable path:

```sh
build/pytyliki-native-compile --abi sysv --format elf-exe \\
  -o build/pytyliki-app examples/native-compiler/executable_smoke.ptl
./build/pytyliki-app
```

This mode emits a static x86-64 Linux ELF64 `ET_EXEC` file. It accepts exactly one pure, non-`comptime` `main() -> u64` function for the `x86_64` target. A small entry stub calls the compiled source function and exits through the Linux x86-64 `exit` syscall; the low eight bits of the return value become the process exit status. No libc, dynamic loader, import table, external call, global data, linker or relocation resolution is involved.

The image has one read/execute `PT_LOAD` segment and an explicit read/write, non-executable `PT_GNU_STACK` segment. The CLI marks the output executable on POSIX hosts. The CTest regression is authored to compile an in-memory source module, write the ELF image to a temporary file, run it as a child process and check exit status 37. A separate CLI smoke test is authored to compile and run the example. These tests are not acceptance evidence until a Linux x86-64 CI run passes.

This closes only the single-function executable path. It does **not** add general calls, multiple functions, control flow, globals, dynamic linking, relocations, unwind tables, checked-result ABI, Win64 PE executables, or a production runtime. The `elf-exe` mode targets Linux x86-64 even when the compiler itself is built on another host; it is not a portable executable format.
