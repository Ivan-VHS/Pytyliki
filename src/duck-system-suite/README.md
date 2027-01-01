# Duck System Suite 563

A versioned inventory of 563 user-space system programs for Duck, backed by the
Pytyliki C11 native layer and Duck-owned dak-tools utilities.

## Maturity

| State | Count | Meaning |
|---|---:|---|
| Native implemented | 17 | Compiled into pytyliki-duck-system and covered by the catalogue/runtime contract |
| Delegated to Duck | 17 | Existing dak-tools commands remain implemented and owned by DAK |
| Specified | 529 | Stable IDs and safety contracts exist; native implementation is not shipped |

The registry count is not a claim that all 563 programs are complete. Each entry
carries a maturity state so DAK can expose only verified operations. Promote
specified entries only with a handler, bounded inputs, tests and evidence.

## Build and use

    cmake -S . -B build -DBUILD_TESTING=ON
    cmake --build build --target pytyliki-duck-system --parallel
    ctest --test-dir build -R duck-system-suite --output-on-failure
    pytyliki-duck-system list
    pytyliki-duck-system list --status implemented
    pytyliki-duck-system run duck-hardware-cpu-inspect
    pytyliki-duck-system run duck-filesystem-file-hash ./README.md

Delegated entries identify the DAK-owned dak-tools command and are not launched
by this binary. Specified entries are intentionally non-executable.

## Safety

Default policy is deny. Native tools are read-only and bounded. Process listing
reads names and IDs only. File hashing is limited to 64 MiB, directory and
process listings have fixed caps, and no shell is used. Device writes, MMIO,
DMA, firmware, driver installation, power tuning and service mutation are
outside this suite's authority. atomic-write and inotify-exec remain delegated
to DAK and retain their own caller-side confirmation and capability rules.

catalog.v1.json is the source of truth. Run generate_catalog.py after updating
it; CI checks the generated C table for drift.
