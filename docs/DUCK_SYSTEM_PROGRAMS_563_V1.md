# Pytyliki System Tools for Duck — suite of 563 userland utilities

**Owner:** Pytyliki · **Target:** Duck userland · **Version:** 1.0.0

## Scope

This suite defines exactly 563 distinct system-tool identities across twelve domains. It is a supplement to Duck's existing 563 Reaper policy entry points; the two ID namespaces are intentionally separate. Reaper owns application policy, request admission and cross-domain orchestration. Pytyliki owns bounded native primitives and read-only host evidence. No entry in this suite replaces a Reaper policy check or grants a kernel capability.

| Domain | Count |
|---|---:|
| Shell and terminal (`shell_terminal`) | 36 |
| Filesystem and storage (`filesystem_storage`) | 66 |
| Processes and scheduling (`process_scheduler`) | 52 |
| Memory and virtual memory (`memory_virtual`) | 42 |
| CPU and hardware inventory (`cpu_hardware`) | 44 |
| Network and sockets (`network_sockets`) | 55 |
| Security and access control (`security_access`) | 52 |
| Devices and driver evidence (`device_driver_evidence`) | 44 |
| Services and boot (`service_boot`) | 40 |
| Packages and deployment (`packages_deployment`) | 40 |
| Logs and diagnostics (`logs_diagnostics`) | 40 |
| Developer and recovery tools (`developer_recovery`) | 52 |
| **Total** | **563** |

## Verified native foundation

The first implementation slice provides:
- a fixed 563-record descriptor registry with stable IDs `PYT-SYS-0001` through `PYT-SYS-0563`;
- catalog validation, bounded index access and exact slug lookup;
- read-only CRC-32 calculation, bounded hex rendering, text metrics and strict UTF-8 validation;
- lexical path normalization that rejects any parent-traversal component;
- a host-side CLI with `list`, `show`, `verify`, `text-stats`, `utf8-check`, `crc32`, `hex-dump` and `normalize-path`.

Eight descriptors are marked `implemented`. The other 555 remain `specified` and need real providers, dedicated tests and Duck integration before being called executable programs. The CLI reads only caller-selected files, caps input at 16 MiB, limits hex output to 4 KiB and performs no network, process-launch, write, device or kernel operation. CTest also runs the function-first source checker against the 10-function `.ptl` foundation module when that checker target is available.

## Build and test

The root CMake build includes this directory:

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --target pytyliki-system-tools pytyliki-system-tools-tests --parallel
ctest --test-dir build -R pytyliki-system-tools --output-on-failure
```

Standalone commands:

```sh
pytyliki-system-tools verify
pytyliki-system-tools list filesystem_storage
pytyliki-system-tools show calculate_file_crc32
pytyliki-system-tools text-stats ./system.log
pytyliki-system-tools utf8-check ./system.log
pytyliki-system-tools crc32 ./image.bin
pytyliki-system-tools hex-dump ./header.bin
pytyliki-system-tools normalize-path /var/log/./system.log
```

## Pytyliki language evolution

The checked-in `system_tools/language/system_tools_foundation.ptl` module records typed/effect-qualified system-tool contracts. A dedicated CTest case passes it to the current function-first source checker; CI must confirm that check. The checker is syntax/type/effect validation only; no code generation or execution is claimed. The checked-in C11 code is the current native bootstrap. It does not claim that the current Pytyliki frontend can yet compile this module. The language workstream therefore records explicit prerequisites: module imports and exports, fixed-width integer types, caller-owned byte slices, checked arithmetic, typed result/error values, bounded loops, effect annotations and target ABI declarations. These features should be implemented in the language frontend and backend with positive, negative, malformed-input, overflow and deterministic replay tests. C11 bootstrap code may be retired only after equivalent Pytyliki-native build and runtime evidence exists.

## Security and ownership

All programs are userland tools. The default effect is read-only; unknown tools fail closed. Device inspection needs a separately authorized read-only adapter. MMIO, DMA, firmware writes, driver loading, package installation, network access and privileged kernel operations are not included.
