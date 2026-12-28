# Pytyliki // Potreby Frame Telemetry

C11 bounded frame contract for the eight-cell combat runtime.

PtlPotrebyCombatFrame records the 60 Hz simulation frame, seed, HP, fighter positions, current cell, micro-step, action IDs, combo IDs, phase and flags. The validator rejects out-of-contract values. The digest hashes fields in canonical little-endian order and never reads C struct padding.

The checksum is a deterministic replay diagnostic, not cryptographic authentication.

Build from the repository root:

~~~sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~
