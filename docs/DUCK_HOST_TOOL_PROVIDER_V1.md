# Duck host-tool provider v1

This provider exposes three existing Pytyliki host commands to Duck's
user-space supervisor admission layer. It is not a process runner and does
not install packages or add kernel authority.

## Mapping to the canonical DAK catalogue

| DAK ID | Existing tool | Capability | Output budget |
|---|---|---|---:|
| DKSYS-0065 | pytyliki-workbench-cli --profile --json | system.scheduler.read | 64 KiB |
| DKSYS-0063 | pytyliki-topology --json | system.scheduler.read | 1 MiB |
| DKSYS-0389 | pytyliki-benchstats samples_csv | system.diagnostics.read | 64 KiB |

The topology CLI was present in source and already referenced by a CTest
smoke test, but its executable target was missing from CMake. This change
registers and installs it.

## Security and ownership

The C11 provider checks the stable DKSYS ID, exact argv shape, active caller,
exact capability grant and output budget. It never invokes a shell, spawns a
process, changes affinity, opens a device, binds a driver, writes MMIO, maps
DMA, changes firmware or controls power.

The Duck service supervisor must independently implement process creation,
isolation, deadlines, cancellation, bounded stdout/stderr capture, exit-status
handling and audit logging. A passing Reaper admission decision does not prove
that such a runtime is connected.

## Additional checked Pytyliki source module

The PR also adds examples/function-first/duck_system_primitives.ptl with eight
function declarations for memory compare/slice, atomic load/fetch-add, I/O
flush and compile-time size/alignment/repeated-byte operations. The source
checker verifies their signatures and declared effects. This is a language
front-end/conformance step only; there is not yet native code generation or
runtime execution for these functions.

## Language maturity

The current Pytyliki Core source frontend is a bounded bootstrap parser and
type/effect checker. It does not yet generate machine code, link executables
or run source functions. This provider is C11 native compatibility code. A
future Pytyliki source port must pass semantic, ABI and target conformance.

## Build and test

    cmake -S . -B build -DBUILD_TESTING=ON
    cmake --build build --target pytyliki-duck-tool-provider-tests pytyliki-topology
    ctest --test-dir build --output-on-failure -R 'duck-tool-provider|processor-topology-cli-json'
