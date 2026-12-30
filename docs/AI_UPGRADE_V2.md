# Pytyliki AI and Numerical Validation Upgrade v2

**Role:** deterministic numerical substrate and independent evidence validator for AI workloads.

## Current baseline

Pytyliki has a C11/native computational core and a Reaper adapter for neural-capacity evidence. The adapter evaluates caller-supplied measurements; it does not measure hardware, schedule inference, or change CPU/firmware settings. The shared neural contract remains a contract foundation, not a bundled model runtime.

## Target capabilities

- Reference-precision kernels for tensor transforms, reductions, normalization, convolution, attention primitives and quantization support where justified by real workloads.
- Deterministic test vectors for float32/float64, fixed-point and quantized paths.
- Error-bound reporting for approximation, accumulation order and reduced precision.
- Calibration and profiling tools that report measured throughput, peak memory and thermal/resource context without changing hardware settings.
- Dataset and model evaluation utilities: confusion matrix, precision/recall, calibration error, regression comparisons and confidence intervals.
- Reproducible benchmark manifests with CPU model, compiler, flags, library versions, input digest and seed.
- Numeric conformance adapters for SAM, VentuSample and DIND that reject out-of-range, non-finite or schema-incompatible outputs.

## Design boundaries

Pytyliki owns exact numerical semantics and evidence quality, not model policy or scientific truth. A numeric result is scoped to its input, configuration and tolerance. An AI confidence score is not a proof. Hardware observations remain read-only; scheduling, voltage, clock, IRQ and firmware changes are outside an AI validator's authority.

Prefer scalar reference implementations first, then SIMD/accelerated paths with the same golden vectors. Preserve the native C11 ABI and explicit error codes. Keep model frameworks and vendor SDKs out of the core.

## Required evaluation suites

1. Finite/NaN/Inf and overflow/underflow adversarial vectors.
2. Boundary dimensions, zero-sized inputs, stride/alias and alignment cases.
3. Deterministic repeated-run and cross-compiler checks.
4. Quantization error and dequantization bounds.
5. CPU/GPU parity where a real accelerator adapter is present.
6. Resource-budget admission under concurrent workloads.
7. Fuzzed schema and malformed tensor descriptors.

## Delivery

**P1:** numeric reference corpus and reproducible benchmark schema.

**P2:** stable tensor descriptor and quantization/calibration primitives.

**P3:** evaluation metrics and conformance adapter for external model results.

**P4:** optional accelerator adapters only after scalar parity, profiling and fallback behavior are verified.

No stage should label a model, inference server or accelerator “available” until the executable backend and its tests are shipped.