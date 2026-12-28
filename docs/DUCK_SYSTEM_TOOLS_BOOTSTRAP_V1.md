# Duck 563 system tools — Pytyliki provider bootstrap v1

**Primary workstream:** Hardware & Native Engineering  
**Native owner:** Pytyliki  
**OS policy owner:** Duck / Reaper  
**Status:** bounded Linux host-probe bootstrap; not a production OS provider

## Purpose

Duck already owns the canonical `DKSYS-0001` through `DKSYS-0563` catalogue in its Reaper policy layer. This change does not create a second catalogue or change those stable IDs. It adds a first native provider slice for 14 read-only entries and defines the contract by which Duck can request those operations.

The provider is deliberately conservative. It reads Linux `/proc`, `/sys`, process identity, `uname`, and monotonic clock metadata. It does not launch or terminate processes, modify files, mount storage, reconfigure networking, enumerate secret credentials, bind/reset devices, issue MMIO or DMA operations, load drivers, install packages, or alter power state.

## Important implementation status

The module is currently a **C11 bootstrap compatibility implementation inside the Pytyliki repository**. It is not yet code compiled from the Pytyliki source language. Pytyliki's current function-first frontend checks a bounded subset of `.ptl` source but does not generate or execute these native system tools. A production claim would be false until the compiler, typed native IR, I/O effects, target backend, DABI64 ABI, and runtime adapter are qualified.

The bootstrap exists to establish a bounded ABI and measurable behavior while the language work proceeds. Its public C ABI is versioned (`PL_DUCK_SYSTEM_TOOLS_ABI_V1`), heap-free in the provider code, bounded to 64 KiB of output, and accepts no arguments. The module returns structured JSON Lines records through a caller-owned writer.

## First native handler slice

All 14 entries are read-only and require the capability shown. The Reaper policy layer validates capability grants and only emits a typed host request; it does not execute an OS effect itself.

| DKSYS | Utility | Capability | Data collected |
|---|---|---|---|
| 0025 | `process-registry-inspect` | `system.process.read` | Count of numeric process entries visible through `/proc` |
| 0041 | `process-descriptor-table-inspect` | `system.process.read` | Descriptor count for the current process only |
| 0057 | `scheduler-run-queue-inspect` | `system.scheduler.read` | Load averages and runnable/total task counters |
| 0063 | `scheduler-cpu-topology-inspect` | `system.scheduler.read` | Online CPU list/count from sysfs |
| 0085 | `memory-virtual-map-inspect` | `system.memory.read` | Mapping count and total virtual bytes for the current process |
| 0109 | `filesystem-mount-table-inspect` | `system.filesystem.read` | Mount row count visible to the current namespace |
| 0141 | `storage-block-devices-inspect` | `system.storage.read` | Block-device entry count from sysfs |
| 0199 | `network-interface-inspect` | `system.network.read` | Interface names, operational state and MTU; no addresses or MACs |
| 0203 | `network-route-inspect` | `system.network.read` | IPv4 route row count |
| 0209 | `network-socket-table-inspect` | `system.network.read` | TCP/UDP v4/v6 socket table entry counts |
| 0265 | `identity-user-account-inspect` | `system.identity.read` | UID/GID and supplementary group count of the current process |
| 0361 | `diagnostics-system-snapshot-inspect` | `system.diagnostics.read` | OS name/release/architecture, online CPUs, page size and monotonic time |
| 0531 | `locale-clock-source-inspect` | `system.locale.read` | `CLOCK_MONOTONIC` resolution |
| 0533 | `locale-monotonic-clock-inspect` | `system.locale.read` | Monotonic clock sample and resolution |

The `--catalog` command shows 563 as the upstream Duck catalogue size and 14 as the number of native bootstrap handlers. It intentionally does not pretend that the remaining 549 entries have native handlers.

## Build and inspect

From the Pytyliki repository root:

```sh
cmake --preset release
cmake --build --preset release --target pytyliki_duck_system_tools_bootstrap pytyliki-duck-system-tools-bootstrap test_pytyliki_duck_system_tools_bootstrap
ctest --preset release -R pytyliki_duck_system_tools_bootstrap
./build/release/modules/duck_system_tools_bootstrap/pytyliki-duck-system-tools-bootstrap --catalog
./build/release/modules/duck_system_tools_bootstrap/pytyliki-duck-system-tools-bootstrap --run DKSYS-0361
```

The exact binary path may vary with the selected CMake generator. `--run` is a local, unprivileged host probe; it is not a remote Duck OS RPC endpoint.

## Result and error contract

- ABI schema: `duck.system-provider-result.v1`.
- Output: newline-delimited JSON, maximum 65,536 bytes per invocation.
- Arguments: none in v1.
- Status codes: `PYT-DUCK-SYS-0000` through `PYT-DUCK-SYS-0007`.
- Unknown IDs return `NOT_FOUND`; known catalogue IDs without a handler return `PROVIDER_UNAVAILABLE`.
- Non-Linux targets return `UNSUPPORTED_PLATFORM`; no fake Linux result is fabricated.
- File and directory read failures return a structured status code from the CLI and do not silently become a successful zero count.

## Duck integration boundary

Duck's Reaper provider contract maps the 14 native handlers to the canonical DKSYS records. A request is admitted only when:

1. the DKSYS ID exists in Duck's 563-entry catalogue;
2. the caller's grant set contains that record's exact read capability;
3. the ID has one of the 14 provider bindings;
4. the trusted host adapter has supplied the expected `linux-host-readonly-v1` target profile;
5. the argument byte count is zero.

The Reaper contract returns `host-bootstrap-only` with a typed request envelope. It does not invoke the C ABI and does not claim that Duck's kernel or userland has attached the provider. A future host adapter must independently verify the caller identity/grant provenance and target profile before dispatching to the native ABI.

## Language evolution and retirement gates

This bootstrap must be replaced, not indefinitely expanded as C11 product code. The next Pytyliki language milestones are:

1. stable I/O handle and effect declarations for bounded host reads;
2. typed system-provider IR with explicit target, resource budget, ownership and failure semantics;
3. verifier rules for paths, handles, buffer lengths and effect allowlists;
4. native backend emission and DABI64-compatible versioned ABI calls;
5. standard-library modules for procfs/sysfs snapshots, process metadata, network state and monotonic clocks;
6. differential tests proving byte-for-byte schema parity and status parity with this bootstrap;
7. target-specific integration tests on Duck, including non-Linux rejection and failure-path recovery.

Only after those gates pass may a Pytyliki implementation replace the C11 bootstrap. Remove the compatibility module only after all 14 handlers have parity evidence, the DAK host adapter is integrated, the release/CI path no longer depends on the bootstrap, and ABI v1 consumers have completed a documented migration window.

## Explicitly not complete

- 563 executable native utilities: **not complete**. Duck has 563 policy catalogue entries; this provider implements 14 bootstrap host probes.
- Pytyliki compiler/runtime: **not complete** for these system utilities.
- DAK kernel/userland runtime attachment: **not complete**; the submitted Reaper integration is a typed admission contract only.
- Non-Linux native providers: **not implemented**.
- Write/privileged operations: **not implemented and intentionally excluded** from this slice.
