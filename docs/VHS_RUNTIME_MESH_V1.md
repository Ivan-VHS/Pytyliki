# VHS Runtime Mesh v1

**Native owner:** Pytyliki  
**Policy and orchestration owner:** Reaper  
**Primitive:** \`pl_vlf_mesh_execute_parallel\`  
**Status:** bounded parallel-batch implementation introduced; target sandbox qualification remains required

## Purpose

VHS Runtime Mesh runs multiple independently admitted language-host requests at the same time. It reuses the existing VHS Language Host and does not introduce another language registry, adapter ABI, or process-launch implementation.

A repository can describe its runtime workers in a versioned mesh profile. Reaper owns the execution plan and policy. Pytyliki owns the native host boundary and the bounded dispatch mechanism.

## API

Include \`vhs_runtime_mesh.h\` and call:

\`\`\`c
pl_vlf_status status = pl_vlf_mesh_execute_parallel(
    &registry,
    requests,
    request_count,
    max_parallel,
    results
);
\`\`\`

The v1 bounds are:

| Limit | Value |
|---|---:|
| Requests in one batch | 64 |
| Concurrent host invocations | 16 |
| Suggested repository default | 4 |

The caller supplies a request for each language/runtime pair. Each request retains the existing requirements: verified adapter, matching locally discovered toolchain, explicit consent, granted capabilities, resource budgets, network denial and a separate sandbox directory.

## Dispatch guarantees

1. The complete batch is preflighted before any child process is launched.
2. A rejected request prevents the batch from starting; accepted siblings receive \`batch_not_started\`.
3. The scheduler launches a full bounded wave before joining its workers.
4. Results are written in input order; each result carries its own process status and exit code.
5. Thread creation failure does not silently drop remaining requests: pending work is completed serially and the batch returns \`process_failed\` to mark degraded parallelism.
6. Each execution still goes through the existing platform sandbox. There is no unsandboxed fallback.

The registry and request data must remain immutable and alive until the call returns. Sandbox directory strings must be distinct within one batch. Callers should also use distinct canonical directories rather than aliases to the same location.

## What this does not claim

This API is a **finite parallel job dispatcher**, not a 24/7 daemon, persistent worker pool, streaming IPC bus, shared-memory transport, or service restart manager. It does not install interpreters, make every catalogued language executable, capture durable stdout/stderr, or infer a service entry point from a source-file extension.

Long-running services need their own explicit service descriptors, health/readiness contracts, cancellation handles and an operating-system service manager. Those are separate gates. A runtime is eligible only after its adapter, toolchain and sandbox contract are verified.

## Verification

The native CTest target \`vhs-runtime-mesh-v1-tests\` checks batch preflight rejection and hard limits. On POSIX runners where Bubblewrap and user namespaces are available, it also launches two bounded process fixtures and verifies that their wall-clock overlap is consistent with concurrent execution. A runner without a usable sandbox reports the integration check as skipped rather than weakening the security boundary.
