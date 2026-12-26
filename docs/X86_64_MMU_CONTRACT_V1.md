# Pytyliki x86-64 MMU contract v1

**Contract:** `pytyliki.x86_64-mmu.v1`  
**Implementation:** `src/x86_64_mmu_contract.c`  
**Header:** `src/x86_64_mmu_contract.h`  
**Qualification:** deterministic C11 host tests; no privileged instruction or physical page-table mutation is performed.

## Ownership boundary

Pytyliki owns the reusable target-level arithmetic and admission rules for x86-64 address translation. Duck owns physical frame allocation, page-table page ownership, page-table writes, CR3 activation, TLB invalidation/shootdown, fault handling and process isolation. Reaper owns process policy and capability decisions; it does not grant page permissions.

This contract is safe to run before a page-table update. A successful validation is a necessary precondition, not proof that a mapping is installed or that the target processor is in the declared paging mode.

## Implemented operations

- Validate a versioned target descriptor for four-level (48-bit canonical) or five-level (57-bit canonical) paging, physical-address width 32..52 and NX support.
- Validate non-wrapping canonical virtual ranges and physical ranges.
- Reject virtual ranges crossing the canonical-address hole; optionally require the lower user half.
- Split a virtual address into root-to-leaf paging indices and its 4 KiB page offset.
- Validate page-aligned mappings, reject unknown flags and user/global combinations, enforce W^X, and refuse non-executable mappings when NX is unavailable.
- Decode present 4 KiB PTEs and 2 MiB large-page PDEs, rejecting reserved bits, unsupported leaf sizes, malformed large-page alignment and unsafe permission combinations.

## Deliberate v1 limits

This library does not discover CPUID features, read or write CR0/CR3/CR4/EFER, construct page-table pages, issue `invlpg`, perform TLB shootdowns, handle page faults, pin DMA pages, or control APIC/interrupt state. It does not replace the DAK kernel's page-table implementation or provide a physical device driver.

The 1 GiB leaf mapping, PAT encoding, software-available PTE bits, protection keys, PCID, encryption bits and processor-specific extensions are rejected/not modelled in v1 rather than guessed.

## Verification

Build and run:

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-x86-64-mmu-contract-tests
ctest --test-dir build -R x86-64-mmu-contract-v1 --output-on-failure
```

Tests cover canonical boundaries, canonical-hole crossing, arithmetic overflow, four/five-level index extraction, user-range admission, W^X, NX absence, physical-address limits, reserved PTE bits, 4 KiB leaves and 2 MiB leaves.
