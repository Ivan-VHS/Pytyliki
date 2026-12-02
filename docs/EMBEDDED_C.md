# Embedded C integration

Status: implemented as a bounded target catalogue, read-only source inspection API and an additive C ABI v1 extension. It does not flash devices, execute firmware, write processor registers or perform covert runtime injection.

## Target profiles

Pytyliki exposes seven reference profiles through `pl_embedded_target_count`, `pl_embedded_target_at` and `pl_embedded_target_find`:

| Profile | Target | Toolchain hint |
|---|---|---|
| `native-c11` | Host C11 | `cc` |
| `avr-atmega328p` | 8-bit AVR / ATmega328P | `avr-gcc` |
| `arm-cortex-m0` | 32-bit ARM Cortex-M0 | `arm-none-eabi-gcc` |
| `riscv32-imac` | 32-bit RISC-V IMAC | `riscv64-unknown-elf-gcc` |
| `msp430-g2553` | 16-bit MSP430G2553 | `msp430-elf-gcc` |
| `xtensa-esp32` | Xtensa LX6 / ESP32 | `xtensa-esp32-elf-gcc` |
| `wasm32-wasi` | WebAssembly32 / WASI | `clang` |

Profiles are reference metadata, not a claim that the toolchains or board SDKs are installed. The project does not guess MCU clock rates, peripheral register maps, pin assignments or board-specific linker scripts.

## Static source inspection

`pl_embedded_inspect_source` accepts at most 1 MiB and reports source bytes, lines, include directives, likely heap calls, blocking calls, register-oriented markers and host-I/O calls. The scanner is lexical and advisory; it is not a C parser, MISRA checker, timing proof or safety certification. Comments and string literals can contribute to counts.

Warning categories: dynamic allocation (`malloc`, `calloc`, `realloc`, `free`); blocking delays (`sleep`, `usleep`, `HAL_Delay`, `vTaskDelay`); register-oriented code (`volatile`, `GPIO`, `PORT`, `REG_`, `_MMIO`); host I/O (`printf`, `fprintf`, `fopen`).

## Additive C ABI v1 extension

The existing `pytyliki_abi_version() == 1` contract remains unchanged. New functions expose target metadata and source reports: `pytyliki_v1_embedded_target_count`, `pytyliki_v1_embedded_target_at` and `pytyliki_v1_embedded_inspect_source`. Consumers should compile against the current `interop.h`. Calls are synchronous; the library does not retain source pointers or output buffers.

## CLI

```sh
pytyliki --embedded-c
pytyliki --embedded-inspect path/to/firmware.c
```

The budget arguments are \`TEXT RODATA DATA BSS STACK\`. FLASH accounting is
\`TEXT + RODATA + DATA\`; SRAM accounting is \`DATA + BSS + NOINIT + STACK\`.
All additions are overflow-checked. An over-budget result returns exit code 3.

The generated C starter is hardware-neutral and has no board-specific GPIO,
reset vector, clock tree or startup initialization. Add the vendor startup
sequence and confirm the linker memory regions before using an image on hardware.

## Native API

\`src/embedded.h\` exports:

- MCU profile enumeration and lookup.
- overflow-checked FLASH/SRAM budget evaluation;
- a bounded simulated register bank with read/write access and writable masks;
- a C starter-file generator and a compact CLI dispatcher.

The simulated register bank stores values in ordinary process memory. It never
dereferences an MCU address, maps host MMIO or communicates with a physical
device. A write containing bits outside the writable mask is rejected.

## Desktop and Reaper integration

The Win32 desktop has an Embedded C profile inspector. Reaper supplies the
project scaffolding, GNU cross-toolchain invocation, linker-map / ELF section
analysis, CMSIS-SVD import and simulator/telemetry utilities. The two components
share the same reference profile intent, but they do not yet exchange a binary
profile file or provide flash/debug transport.

## Build and tests

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
~~~

The \`embedded-c-core-tests\` target exercises profile lookup, memory budget
boundaries, integer overflow rejection and simulated register permissions.


## Public C ABI v1 bridge

The existing `pytyliki_ffi` shared library also exports the native Embedded C
catalogue and the same overflow-checked memory-budget calculation used by the
CLI. Reaper and other explicit FFI consumers can call:

- `pytyliki_v1_embedded_profile_count(uint64_t *out)`
- `pytyliki_v1_embedded_profile_at(uint64_t index, pytyliki_embedded_profile_v1 *out)`
- `pytyliki_v1_embedded_budget_evaluate(const char *profile_id, const pytyliki_embedded_sections_v1 *sections, pytyliki_embedded_budget_v1 *out)`

The structs use fixed-width fields and fixed-size text arrays. They expose
profile metadata, compiler flags, clock hints and FLASH/SRAM regions. Budget
evaluation is host-side arithmetic; it never maps physical MMIO or writes a
device register. Profile addresses are reference metadata and must be verified
against the exact MCU and board.

Consumers should compile against the installed `include/pytyliki/interop.h`.
The ABI version remains 1; these functions are additive and do not change the
existing vector API.
