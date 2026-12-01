# Kaskad-derived mathematical capabilities for Pytyliki

**Status:** implementation roadmap; proposed capabilities are not current features until implemented and tested.

## Product goal

Turn Kaskad's exactness, boundary analysis and evidence provenance into practical C11 numerical and systems diagnostics. Pytyliki remains a bounded local measurement and inspection toolkit.

## Proposed capabilities

### 1. Exact reference arithmetic

Add a small C11 reference module for checked integer/rational calculations used by numerical tools. Define numerator/denominator bounds, normalization rules, division-by-zero behavior and overflow outcomes. Use it as an oracle for bounded differential tests, not as an unbounded big-number promise.

### 2. Domain-aware numerical reports

Every metric declares its input domain, units, valid range, algorithm, precision assumptions and failure/unknown states. Separate exact values, floating-point estimates and measured observations.

### 3. Boundary and counterexample suite

Extend tests with zero, sign changes, minimum/maximum values, near-overflow inputs, degenerate vectors/matrices, singular forms and invalid dimensions. Each fixture identifies the property it challenges.

### 4. Benchmark evidence envelope

Attach CPU/topology context, compiler/build flags, workload parameters, run count, warm-up policy, summary statistics and source revision to benchmark output. Comparisons must disclose non-equivalent machines and conditions.

### 5. Dependency-aware validation

Connect schemas, C ABI records, source diagnostics, tests and documentation through stable IDs. Detect stale ABI evidence and missing negative tests when a public contract changes.

## Engineering constraints

- Keep C11 core, caller-owned buffers and explicit capacity checks.
- Avoid undefined behavior, signed overflow and unchecked pointer arithmetic.
- Do not turn benchmark results into universal rankings or mathematical proofs.
- Keep hardware discovery read-only; no CPU tuning, firmware writes, driver installation or implicit tool execution.
- No hidden network access or unbounded allocation.

## Delivery slices

1. Specify exact-reference arithmetic limits and error codes.
2. Implement checked primitives and exhaustive small-domain tests.
3. Add domain/unit metadata to one numerical report family.
4. Extend benchmark provenance without breaking existing report envelopes.
5. Add ABI/schema dependency validation to CI.

## Acceptance

All arithmetic has explicit bounds and error behavior; sanitizer and CTest coverage includes negative cases; benchmark output is reproducible enough to interpret; exact, estimated and measured values remain distinct.
