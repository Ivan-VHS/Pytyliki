# Pytyliki — Complete Product System

## Product boundary

**Pytyliki** is a hardware-characterization and performance-evidence laboratory. Its primary application is **Pytyliki Workbench**. It measures and explains the host; it is not a kernel control plane, general operating system, compiler or audio workstation.

## Canonical application stack

```text
Pytyliki Workbench — inventory, runbooks, results and evidence review
  ├─ Host / CPU inventory
  ├─ Probe and diagnostics console
  ├─ Benchmark and measurement runner
  └─ Receipt comparison and export
Application services — run orchestration, profiles, result validation
Measurement framework — clocks, affinity, warm-up, repetitions and statistics
Domain engines — Atlas, Probe, Gauge, Runbook, Receipt and Compare
Platform adapters — OS / CPU / memory / cache / topology observation
Data layer — hardware-profile.v1, benchmark-run.v1 and evidence receipts
Developer tools — CLI, fixture builder, verifier and report renderer
```

## Main application and helper tools

- **Workbench** is the single graphical centre for host snapshots, controlled workloads, profile inspection, comparisons and export.
- **Inventory** is a bounded view of processor, memory, cache, topology and instruction-set facts.
- **Probe** runs short-lived, source-attributed observations.
- **Gauge** executes declared workloads with measurement metadata and stop conditions.
- **Runbook** validates benchmark plans before execution.
- **Receipt Inspector** verifies provenance, inputs, tool version and result integrity.
- **Compare** compares only compatible receipts and reports uncertainty rather than inventing a single universal score.
- CLI utilities remain scriptable front ends over these same domain services.

## Visual and interaction system

Use the repository's `design-system/` tokens and the Ivan-VHS black / white / yellow visual language. Workbench should present measurements as evidence: units, sample counts, timing source, host profile, validity and limitations stay visible. Charts must label scales and never imply that incomparable workloads share a ranking. Keep warning and invalid-result semantics distinct from brand accents.

Support keyboard navigation, high-DPI scaling, accessible data tables, copy/export actions and clear cancellation. Long-running measurements need a visible stop condition and must never freeze the interface.

## Frameworks and ownership

The measurement framework owns timing, workload lifecycle, affinity and statistical aggregation. Platform adapters own host-specific probes and must record which source produced each fact. Schema validators own compatibility and migration. The report layer renders receipts but cannot modify their raw evidence.

VentuSample owns all audio, DSP, music analysis, sample generation and mastering. Reaper owns compiler semantics. DAK owns privileged OS and kernel policy. OPlague owns supported device/driver lifecycle changes. Pytyliki may report facts to these projects via versioned artifacts, but may not become their privileged dependency.

## Completion gates

A workload is complete only with a bounded plan, warm-up policy, repetition model, clock source, affinity policy where supported, validity checks, cancellation behavior, test fixtures and reproducible receipt. A UI feature is complete only after it can inspect real domain records and pass accessibility and error-state tests. Use maturity states from specified through release-verified; never infer 100% from the existence of source files.
