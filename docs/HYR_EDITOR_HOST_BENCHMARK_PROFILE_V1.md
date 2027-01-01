# HYR editor host benchmark profile v1

**Task:** 2027-01-01-hyr-zig-native-profile  
**Owner:** Pytyliki diagnostics  
**Consumer:** HopeYouRise Studio  
**Mode:** read-only observation; no host tuning or configuration mutation

## Purpose

Provide a repeatable measurement contract for the C# / Avalonia editor and the C17 CPU reference viewport. Pytyliki measures the host and reports evidence; it does not become a renderer, simulate game state, change CPU policy or claim GPU performance from a CPU-only path.

## Capture manifest

Every run records:

- HopeYouRise repository commit and editor/native artifact SHA-256;
- OS name/version/architecture, CPU model, logical core count and memory size;
- compiler and CMake versions for HYR C17;
- .NET SDK/runtime and Avalonia package versions;
- Release/Debug configuration and sanitizer state;
- viewport size, pixel format, entity count and scene fixture hash;
- warm-up frame count, measured frame count and monotonic clock source.

Use a fixed scene fixture and the same viewport dimensions for comparisons. Do not compare Debug/sanitized runs to Release performance baselines.

## Measurement protocol

1. Start the editor with the native library loaded and verify the ABI version is 1.
2. Load the same .hyrscene fixture and confirm world ID, entity count and deterministic world hash.
3. Warm up for 120 viewport frames without changing scene content.
4. Measure at least 1,000 frames using a monotonic high-resolution clock.
5. Record p50, p95 and p99 frame duration, maximum duration, process resident memory and process CPU time.
6. Repeat three times after a cold editor start. Report every run, not only the fastest.
7. Keep the editor's play state and fixed tick rate identical across measurements.

## Evidence schema

A benchmark report must include schema_version, task_id, repository, commit_sha, native_library_sha256, scene_fixture_sha256, viewport_width, viewport_height, entity_count, warmup_frames, measured_frames, frame_time_ns_p50, frame_time_ns_p95, frame_time_ns_p99, frame_time_ns_max, process_cpu_ns and process_rss_bytes.

Missing provenance invalidates the comparison. A CPU reference viewport measurement must be labelled renderer=cpu-reference; it is not a GPU benchmark.

## Safety and ownership

- Read process counters and hardware inventory only.
- Do not alter CPU affinity, governor, scheduler, power plan, registry or device settings.
- Do not install drivers or load kernel components.
- Do not infer support for Vulkan, D3D12, Metal or WebGPU from device names alone.
- Keep the HYR simulation and world state authoritative in HopeYouRise.

## Acceptance

A valid report contains a stable scene hash, exact build provenance, at least 1,000 measured frames, all three percentile values and a clear CPU-reference label. Missing fields or mixed build modes are rejected.
