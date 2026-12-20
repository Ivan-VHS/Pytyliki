# Integrated Workbench capabilities

The former standalone utility catalogue is retired. Its recoverable functions are assigned to eight application surfaces with new stable IDs and new display names. Historical utility labels are not product names, executable names, CLI switches or visible UI entries.

## Application surfaces

| Application surface | Canonical owner | Capabilities |
|---|---|---:|
| Process Observatory | Pytyliki | 14 |
| File Integrity | Pytyliki | 31 |
| Memory Insights | Pytyliki | 15 |
| Runtime & Boot | DAK / Mora System Control Center | 12 |
| IPC & Network Lab | Pytyliki | 7 |
| Security Posture | DAK / Reaper policy boundary | 6 |
| Device & Storage Evidence | OPlague | 8 |
| System Events | Pytyliki | 3 |

The complete machine-readable catalogue is [workbench-capabilities.v1.json](../catalogs/workbench-capabilities.v1.json). It contains 96 unique new capability IDs. Two have existing source-level implementation evidence: host health monitoring through the current Pytyliki telemetry module, and file content comparison embedded in the native Workbench. The remaining entries are routed plans, not implemented commands.

## File Integrity — implemented slice

The Workbench provides:

```text
pytyliki-workbench-cli --files compare --left PATH --right PATH [--max-rows N]
```

The native API uses fixed 4 KiB buffers, opens input files in binary read-only mode, scans both complete inputs, reports differing byte offsets and handles unequal file lengths explicitly. Displayed rows are capped at 10,000; the default UI preview is 64. It does not patch, repair, rename, delete or overwrite either input.

The desktop UI exposes the comparison through **Compare files…**. The two source paths are passed as separate process arguments; no shell is invoked.

## Effect policy

- Inspection and reporting are read-only.
- Mutating filesystem capabilities are represented as preview-only or explicit-output operations.
- Namespace, sandbox, service, boot, scheduler, permission and kernel controls do not execute from the Workbench capability catalogue.
- Device, storage and driver evidence belongs to OPlague; DAK owns kernel and privileged runtime enforcement.
- The catalogue's `planned` entries remain disabled until source, tests, platform support and exact-head CI exist.

## Maturity and retirement

Historical names have been removed from the active Workbench catalogue and standalone executable surface. Provenance is retained in the central migration register as audit metadata; it does not create parallel products. No individual planned row should be presented as a shipped feature.
