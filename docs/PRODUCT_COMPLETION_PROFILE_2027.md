# Pytyliki — Product Completion Profile (2027)


> **Portfolio baseline:** [Free Toolchain and Product Quality Standard — 2027](https://github.com/Ivan-VHS/Reaper/blob/docs/free-toolchain-standard-2027/docs/FREE_TOOLCHAIN_AND_PRODUCT_QUALITY_2027.md). The shared contract owns default free toolchains, release evidence and common security gates; this profile defines the product-specific implementation.
**Product boundary:** Native C11 processor-systems workbench. Keep host discovery observational; measurements bounded; source inspection read-only. Reaper adapters and Rust EDAC remain optional.

## Primary toolchain
- Core: C11 with GCC and Clang/clang-cl; retain MSVC compatibility on Windows.
- Build: CMake 4.5.2 + Ninja + CTest; keep CMAKE_C_STANDARD=11.
- Supporting tools: Python 3.15.3 for repository automation; Rust 1.101.0 only for explicitly optional Rust components.
- QA: clang-format, clang-tidy, Cppcheck, ASan/UBSan/LSan, Valgrind on supported Linux hosts, libFuzzer/AFL++ for parsers and binary boundaries.

## Release gates
1. Build the C11 core on Linux and Windows from a clean checkout.
2. Run all CTest suites with assertions enabled; run sanitizers on the native test lane.
3. Validate CPU feature discovery on heterogeneous x86-64 hosts; gracefully report unavailable counters/instructions.
4. Prove benchmark bounds, overflow handling, timeouts and no-host-mutation behavior.
5. Exercise malformed and oversized source/package inputs with fuzz seeds and regression fixtures.
6. Verify the exported C ABI and optional Rust/Reaper adapters independently from the core build.
7. Package the desktop workbench and CLI; test launch and read-only operation on a clean user profile.

## Acceptance evidence
Record the exact compiler, CMake, OS, architecture, test command, workflow URL and artifact digest for each release candidate. Do not describe an optional hardware feature as supported without a host-level test. A successful parser or documentation job is not a substitute for a native build.
