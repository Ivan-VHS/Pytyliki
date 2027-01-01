# Pytyliki Zig native numeric boundary

This module adds a small allocation-free Zig library for checked signed 64-bit
division used by numeric and memory-sensitive paths. It is an optional C ABI
component; existing C11, Python, GUI and Reaper bridges remain the owning layers.

Compiler: Zig 0.17.1 (stable).

From this directory run `zig fmt --check build.zig src/root.zig`,
`zig build test` and `zig build`. Link the static archive from `zig-out/lib`
only when the host needs this primitive. Include
`include/ivhs_pytyliki_zig.h`; do not transfer allocator ownership across the ABI.

Error codes are stable: 0 success, 1 null output, 2 division by zero,
3 signed overflow. Failed operations leave the output unchanged.
