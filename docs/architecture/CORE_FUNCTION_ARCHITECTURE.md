# Pytyliki: core function compression architecture

**Version:** 1.0  
**Status:** target architecture / migration blueprint  
**Target public domain operations:** **16** (within the portfolio standard of 4–40)  
**Primary implementation:** C11 native core; existing C++ compatibility headers where required

## 1. Objective and scope

Native host inspection, measurements, compute/resource orchestration, hardware qualification and evidence capture.

The objective is to reduce the *public application surface* to 16 stable domain operations. This is not a requirement to delete every small helper or to fuse the whole codebase into one giant function. Internal helpers, algorithms, parsers, data structures and low-level routines remain private to their owning modules. The consolidation removes duplicate entry points, repeated argument validation, scattered orchestration and parallel implementations of the same policy.

This document is an architecture target, not a claim that the full migration is already complete. The current branch's facade work is the first vertical slice:

> Current branch facade pilot exposes four operations (host scan, ARM capability scan, benchmark suite, reference plan). This is the initial vertical slice, not completion of the 16-operation target.

## 2. Target architecture

```text
CLI / GUI / API / automation / tests
                |
                v
       versioned request adapter
                |
                v
     16 core domain operations
                |
                v
    domain services and subsystem owners
                |
                v
 private helpers / platform drivers / storage
```

The public contract has three levels:

1. **Adapters** translate transport-specific input to a typed request. They do not contain business rules.
2. **Core operations** are the 16 stable domain workflows listed below. Each operation validates its own request and coordinates owners.
3. **Internal services and helpers** retain focused algorithms, state machines and data ownership. They are not exported as application entry points unless a real reuse boundary requires it.

A single dispatcher may route an operation name to the appropriate core workflow, but it must stay a transport/dispatch layer. It must not become the owner of all domain logic.

## 3. Core function catalogue

| # / operation | Responsibility | Existing implementation owners to consolidate behind it |
|---|---|---|
| 1. `inspect_platform()` | processor scan, CPUID/OS-state discovery, architecture and topology reads | src/processor.c; src/processor_arch.c; src/processor_topology.c |
| 2. `qualify_hardware()` | hardware rules, capability qualification, platform adapters and ABI layout checks | src/hw_rules.c; src/hardware_qualification.c; src/platform_adapters.h; src/abi_layout.c |
| 3. `measure_performance()` | CPU suites, counters, metric aggregation and repeatable benchmark receipts | src/cpu_suite.c; src/benchmark_stats.h; src/measurement_engine.c |
| 4. `plan_computation()` | target/stage selection and deterministic computation plans | src/pipeline.c; src/pipeline.h |
| 5. `execute_computation()` | bounded native compute operations and execution budgets | src/compute_ops.c; src/backend_runtime.c; src/core.c |
| 6. `manage_memory()` | checked allocation, quotas, recovery and memory evidence | src/budget.c; src/capacitor_recovery.c; src/linear_resource.c |
| 7. `manage_resources()` | linear ownership, resource handles and synchronization | src/linear_resource.c; src/runtime_transaction.c |
| 8. `compile_source()` | native front-end and compilation hand-off for supported source profiles | src/pytyliki_source.c; src/reaper_frontend_cli.c; src/pipeline.c |
| 9. `verify_artifact()` | file integrity, ABI layout, generated output and preservation checks | src/file_integrity.c; src/abi_layout.c; src/preservation_manifest.c |
| 10. `inspect_evidence()` | processor, RAS, observation and evidence validation | src/processor_evidence.c; src/ras_evidence.c; src/observation_frame.c |
| 11. `record_observation()` | immutable evidence snapshots and receipt lifecycle | src/evidence_record.c; src/snapshot_store.c; src/trace.c |
| 12. `manage_recovery()` | CLife checkpoints, processor-thread recovery and fault containment | src/clife.c; src/processor_thread_recovery.c; src/resilience.c |
| 13. `apply_policy()` | capability and execution admission, project path and safety rules | src/policy.c; src/project_path_policy.c; src/careguard.c |
| 14. `run_diagnostics()` | tracing, diagnostics ABI, self-tests and health snapshots | src/diagnostics_abi.c; src/trace.c; src/qcs.c |
| 15. `manage_project()` | workspace, project and build-profile lifecycle | src/workspace_layout.c; src/project_quality.c; src/flow_contract.c |
| 16. `emit_report()` | stable JSON/text output with schemas and provenance | src/json_output.c; src/metric_registry.c; src/ptfr_evidence_link.c |

## 4. Request and response contract

Every adapter must normalize input into the language-native equivalent of this envelope:

```json
{
  "schema": "pytyliki.command.v1",
  "request_id": "opaque-correlation-id",
  "operation": "one.of.the.core.operations",
  "idempotency_key": "optional-for-side-effects",
  "deadline_ms": 5000,
  "payload": {}
}
```

Successful response:

```json
{
  "schema": "pytyliki.result.v1",
  "request_id": "same-correlation-id",
  "ok": true,
  "result": {},
  "diagnostics": []
}
```

Failure response:

```json
{
  "schema": "pytyliki.result.v1",
  "request_id": "same-correlation-id",
  "ok": false,
  "error": {
    "code": "DOMAIN-ERROR-CODE",
    "message": "safe operator-facing explanation",
    "retryable": false
  },
  "diagnostics": []
}
```

Rules:
- Preserve the exact request identifier from input through every response path.
- Validate required fields, ranges, enum values and payload size before dispatch.
- Unknown operations fail closed with a stable error code.
- Side-effecting commands require idempotency or an explicit operation identity.
- Timeouts/cancellation are explicit; no hidden unbounded loops or implicit retries.
- Never serialize secrets, raw credentials or sensitive local payloads into diagnostics.
- Keep schema versions additive; incompatible changes require a new version and a migration window.

## 5. Ownership and dependency rules

- One domain concept has one canonical owner. Other modules call it; they do not reimplement it.
- The facade owns request validation, authorization hand-off, routing, result normalization and correlation IDs.
- Domain services own business invariants and state transitions.
- Platform adapters own OS, filesystem, network, audio-device, GPU or GitHub side effects.
- Data stores own persistence, transactions and provenance.
- Presentation layers do not mutate domain state directly.
- Dependency direction is inward: adapters -> facade -> domain services -> abstractions. Domain services must not depend on CLI/GUI code.
- Avoid circular imports and hidden global state. Pass context, cancellation and clocks explicitly.

## 6. Reliability, security and performance requirements

- **Fail closed:** malformed, unsupported, stale or unauthorized requests are rejected before side effects.
- **Bounded work:** each operation defines input, memory, concurrency and execution-time ceilings.
- **Transactional updates:** validate first, mutate second; partial state must either roll back or produce a recoverable receipt.
- **Determinism:** operations that claim reproducibility receive explicit seeds, configuration and versioned inputs.
- **Concurrency:** shared mutable state is protected by a documented owner; cancellation is cooperative and bounded.
- **Observability:** structured diagnostics include operation, request ID, stable error code and duration, but not secret data.
- **Compatibility:** legacy public functions become thin adapters to the new core operation; do not fork business logic.
- **Supply-chain:** pin toolchains/dependencies where practical and retain hashes for generated or delivered artifacts.

## 7. Migration plan

| Wave | Work | Exit condition |
|---|---|---|
| 0 — inventory | Enumerate exported symbols, CLI commands, GUI handlers, scripts, workflows and external consumers. Classify each as public operation, adapter, internal helper or dead code candidate. | Every discovered entry point has an owner and destination operation; unknown callers are listed. |
| 1 — contracts | Define typed request/response types, error codes, schema version and authorization/cancellation rules for all 16 operations. | Contract tests cover valid, invalid, boundary and unknown-operation inputs. |
| 2 — ownership | Move duplicated validation/orchestration into the canonical service owner. Keep algorithm implementations focused and private. | No duplicate business rule remains in adapters. |
| 3 — facade routing | Implement the 16-operation API and route CLI/GUI/API through it. Keep compatibility wrappers. | Every legacy entry point maps to exactly one core operation. |
| 4 — verification | Add unit, contract, integration, property/fuzz, security and reproducible-build checks. | Relevant CI matrix is green on the exact PR head SHA. |
| 5 — deprecation | Mark wrappers deprecated only after downstream callers move; remove them only in a separately reviewed breaking release. | Deprecation telemetry or repository-wide search confirms no supported consumers remain. |

**Inventory status:** the source-file groupings above are an initial ownership map, not a completed exported-symbol/call-site census. Before declaring compression complete, Wave 0 must enumerate actual exported functions, command handlers, GUI callbacks, scripts and workflow entry points and record each mapping in the symbol-level ledger. Do not infer that every helper in a listed file is already routed through the facade.

## 8. Traceability and acceptance

A migration ledger must be maintained next to this document with these columns:

`legacy_symbol`, `source_path`, `new_operation`, `owner_module`, `adapter_path`, `tests`, `status`, `removal_release`.

No symbol is considered migrated merely because a facade enum value exists. It is migrated only when:
- the original implementation is reachable through the selected operation;
- all callers have been mapped or intentionally retained as compatibility wrappers;
- error and ownership semantics are unchanged or explicitly versioned;
- regression tests cover both the direct service and the facade route.

Project-specific acceptance focus:

No CPU feature is reported usable unless hardware and OS state both permit it; benchmark receipts are deterministic and include configuration/checksum; every allocation has a bounded failure path; JSON and C ABI contracts remain versioned.

## 9. Definition of done

- [ ] The core public catalogue contains 16 operations — no fewer than 4 and no more than 40.
- [ ] Every exported command, CLI verb and GUI action is mapped to one operation or explicitly designated as an adapter.
- [ ] The function-to-operation traceability ledger is complete for the source inventory.
- [ ] No giant dispatch function contains domain algorithms; dispatch delegates to owner services.
- [ ] Request ID, error code, cancellation, timeout and idempotency contracts are consistent.
- [ ] Compatibility wrappers do not duplicate logic.
- [ ] Unit, contract, integration and relevant security tests pass.
- [ ] Native builds pass on supported operating systems and target architectures.
- [ ] Performance-sensitive paths have operation-specific budgets and benchmark evidence.
- [ ] The exact PR SHA has green required CI; only then may the PR be made ready for review.

---

**Architecture decision:** consolidate public workflows, not implementation detail. The goal is a small, stable domain API with clear ownership — not fewer lines at any cost.
