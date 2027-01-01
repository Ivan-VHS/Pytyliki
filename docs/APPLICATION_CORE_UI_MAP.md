# Pytyliki — Application Core & UI Reachability Map

## Product boundary

**One product:** Pytyliki Workbench.  
**Domain core:** the existing C11 measurement, host-inspection and evidence services.  
**Native shell:** `desktop/pytyliki_desktop.py` (Tk/ttk).  
**Shared entry model:** one Workbench application facade used by desktop, CLI and automation.

This is a modular monolith, not a rewrite into one oversized source file. The C11 core remains authoritative; the Python desktop is a presentation and orchestration adapter.

## Application kernel

The application kernel owns startup/shutdown, service registration, capability discovery, command dispatch, workspace/settings state, cancellable jobs, error presentation and immutable operation receipts. It must call the C11/domain services; it must not reimplement measurement logic inside widgets.

## Capability-to-UI map

| Capability family | Main UI destination | Required reachable actions |
|---|---|---|
| Process Observatory | Process | Inspect process identity, descriptors, services and crash evidence |
| File Integrity | Files | Inspect files/archives, compare metadata and preview output |
| Memory Insights | Memory | Run bounded measurements, view pressure and concurrency results |
| Runtime & Boot | Runtime | Inspect host/runtime evidence; privileged operations remain gated by DAK |
| IPC & Network Lab | IPC | Inspect local IPC and bounded event-loop measurements |
| Security Posture | Security | Run policy/configuration audits and review-only previews |
| Device & Storage Evidence | Devices | Inspect USB/PCI/storage evidence through OPlague contracts |
| System Events | Events | Observe filesystem/system events and inspect source-attributed results |

The existing capability catalog reports **96 capability records: 8 implemented/existing and 88 pending**. The UI must expose all implemented capabilities and visibly classify the pending ones as unavailable/planned; it must not present planned work as executable.

## Reachability contract

Every implemented capability needs a stable ID, owning service, input schema, UI page/action, permission/effect policy, result view, error/cancel state and automated UI/service test. The navigation tree and command search are projections of this same registry. No capability may exist only as an undocumented CLI switch.

## Native and safety rules

- Keep Tk/ttk as the current native desktop shell and C11 as the measurement authority.
- No HTML/CSS/JavaScript runtime surface in the application.
- Default to read-only measurement; do not expose destructive process, cache, firewall or kernel-tuning actions from this catalogue.
- Keep offline/headless CLI operation available through the same facade.
- Preserve unknown, unavailable, inconclusive, failed and cancelled as distinct states.

## Completion gate

Inventory every exported command/service and reconcile it with the catalog. Completion requires 100% UI coverage of implemented capabilities, a truthful pending list, parity tests between CLI and Workbench, DPI/accessibility checks, and a clean native build.