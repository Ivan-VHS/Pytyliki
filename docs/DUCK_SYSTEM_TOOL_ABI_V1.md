# Duck System Tool ABI v1 — Pytyliki Integration Contract

**Status:** specification only; no executable adapter is claimed  
**Owner:** Duck OS for policy and integration; Pytyliki for qualified native mechanisms  
**Target:** x86_64 / DABI64  
**ABI identifier:** `duck.system-tool.v1`

## 1. Purpose and boundary

This contract defines how a Pytyliki-native system tool may be admitted by Duck. It is not a shell protocol, a generic plugin loader, or permission to access host resources.

- Pytyliki owns bounded processor, memory, ABI and target-specific native mechanisms.
- Duck owns system-tool identity, OS policy, capability admission, user-space lifecycle, packaging and release evidence.
- Reaper remains the owner of general application policy, service contracts and orchestration.
- A catalogue entry, source parser result or capability declaration does not prove compilation or execution.

## 2. Request envelope

A future implementation must use a bounded, versioned request record with at least:

| Field | Meaning |
|---|---|
| `abi_version` | Exact ABI version; v1 is required. |
| `request_id` | Unique request identifier for audit and cancellation. |
| `program_id` | Stable Duck tool ID, such as `duck.tool.sysmon-pulse`. |
| `operation` | Enumerated operation owned by the tool; never a shell command string. |
| `target_profile` | Qualified architecture/ABI profile. |
| `scope` | Explicit resource scope selected by the caller. |
| `capability_refs` | Opaque grants issued by Duck's capability broker. |
| `arguments` | Typed, length-bounded arguments; no implicit environment expansion. |
| `deadline_ms` | Absolute execution budget relative to admission. |
| `max_memory_bytes` | Upper bound on tool memory. |
| `max_output_bytes` | Upper bound on returned data. |
| `cancel_ref` | Cancellation handle controlled by the supervisor. |

The request must be rejected before execution when the ABI is unknown, the program is absent, the target is unsupported, an argument is malformed, a budget is exceeded, or required capability references are invalid.

## 3. Result envelope

A result must include the ABI version, request and program IDs, stable status code, bounded payload, elapsed time, resource accounting and evidence provenance. Partial output must be explicitly marked; errors must not be converted into success.

## 4. Effects and admission

The catalogue's requested capabilities are declarations only. Duck revalidates every operation against its capability ledger.

- Read operations use the narrowest read capability and return bounded evidence.
- State-changing operations start in plan-only mode, describe the exact target and expected delta, and require explicit operator confirmation.
- Privileged operations require a separate privileged capability, a target-specific recovery plan and an audit receipt.
- MMIO, DMA, firmware, driver installation and kernel mutation are disabled unless a concrete backend and hardware target are independently qualified.
- Network probes are bounded by endpoint, protocol, deadline and byte budget.

No tool receives authority from its name, file path, parser acceptance or catalogue metadata.

## 5. Process and resource lifecycle

A future supervisor must own process creation, isolation, cancellation, output capture and exit-status translation. It must not use shell interpolation. Each tool has explicit time, memory, output and handle limits; cancellation and shutdown must be bounded and tested.

Importing, inspecting or validating source is never execution. External-process execution through a matching installed toolchain, semantic integration, and native DABI64 execution are separate maturity states.

## 6. Required implementation evidence

A tool may advance from `specified` only after its source and checks exist:

1. Pytyliki parser/semantic acceptance for the exact source feature used.
2. Qualified x86_64 backend output and reproducible build metadata.
3. Native unit tests: success, invalid input, overflow, resource exhaustion and cancellation.
4. Duck adapter tests for ABI, capability denial, scope mismatch and malformed request.
5. QEMU/host integration evidence for the exact tested target.
6. Package manifest, hash and release verification before installation.

The current Pytyliki Core frontend is a bounded bootstrap parser/type checker, not a complete native compiler/runtime. This contract therefore does not claim that the 563 tools can be built or launched today.
