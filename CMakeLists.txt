cmake_minimum_required(VERSION 3.16)
project(PytylikiProcessorWorkstation VERSION 0.7.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Optional reciprocal PytyRe link. The user supplies a trusted local Reaper
# source checkout; this build never fetches or searches for a peer repository.
set(REAPER_SOURCE_DIR "" CACHE PATH
  "Optional local Reaper source checkout for the PytyRe native C17 bridge")
if(REAPER_SOURCE_DIR)
  get_filename_component(_pytyre_reaper_source "${REAPER_SOURCE_DIR}" REALPATH)
  if(NOT EXISTS "${_pytyre_reaper_source}/CMakeLists.txt")
    message(FATAL_ERROR
      "REAPER_SOURCE_DIR must point to a local Reaper source checkout with CMakeLists.txt")
  endif()
  if(NOT TARGET reaper_ffi)
    add_subdirectory(
      "${_pytyre_reaper_source}"
      "${CMAKE_CURRENT_BINARY_DIR}/_deps/reaper"
      EXCLUDE_FROM_ALL)
  endif()
  if(NOT TARGET reaper_ffi)
    message(FATAL_ERROR
      "The supplied Reaper checkout does not define the required reaper_ffi target")
  endif()
endif()

option(PYTYLIKI_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang)" OFF)
option(PYTYLIKI_ENABLE_RUST_EDAC "Build the optional read-only Linux EDAC adapter with Rust" OFF)

if(MSVC)
  add_compile_options(/W4 /sdl)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

if(PYTYLIKI_ENABLE_SANITIZERS)
  if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
  else()
    message(FATAL_ERROR "PYTYLIKI_ENABLE_SANITIZERS requires GCC or Clang")
  endif()
endif()

add_library(pytyliki_core src/embedded_kernel.c src/benchmark_stats.c src/concat.c src/core.c src/processor.c src/improvement.c src/hw_rules.c src/pipeline.c src/policy.c src/processor_catalog.c src/evolution.c src/apsia.c src/syntax_pie.c src/berry_core.c src/mtte.c src/ironclad_systems.c src/forge66.c src/cpu_suite.c src/trimatrix_autoforge.c src/metric_geometry.c src/compute_ops.c src/memory.c src/metric_registry.c src/architecture_atlas.c src/self_product.c src/embedded.c src/systems_accel.c src/qcs.c src/trace.c src/three_medium.c src/division.c src/atomic_quantum.c src/budget.c src/runtime_transaction.c src/snapshot_store.c src/system_array.c src/system_sigil.c src/hardware_syntax.c src/mos_switch.c src/processor_fabric.c src/processor_topology.c src/processor_placement.c src/hardware_resource.c)
target_include_directories(pytyliki_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_sources(pytyliki_core PRIVATE
  src/processor_thread_recovery.c
  src/processor_placement.c
  src/ras_evidence.c
)
if(WIN32)
  target_sources(pytyliki_core PRIVATE src/ras_provider_windows.c)
  target_link_libraries(pytyliki_core PUBLIC wevtapi)
  target_compile_definitions(pytyliki_core PRIVATE _WIN32_WINNT=0x0A00 WINVER=0x0A00)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  find_program(PYTYLIKI_CARGO_EXECUTABLE cargo)
  if(PYTYLIKI_CARGO_EXECUTABLE)
    set(PTFR_RAS_RUST_TARGET_DIR "${CMAKE_CURRENT_BINARY_DIR}/rust")
    set(PTFR_RAS_RUST_LIBRARY "${PTFR_RAS_RUST_TARGET_DIR}/release/libptfr_ras_edac.a")
    add_custom_command(
      OUTPUT "${PTFR_RAS_RUST_LIBRARY}"
      COMMAND ${PYTYLIKI_CARGO_EXECUTABLE} build --release
        --manifest-path "${CMAKE_CURRENT_SOURCE_DIR}/adapters/rust/Cargo.toml"
        --target-dir "${PTFR_RAS_RUST_TARGET_DIR}"
      DEPENDS adapters/rust/Cargo.toml adapters/rust/src/lib.rs .cargo/config.toml
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
      VERBATIM
    )
    add_custom_target(ptfr_ras_edac_build DEPENDS "${PTFR_RAS_RUST_LIBRARY}")
    add_dependencies(pytyliki_core ptfr_ras_edac_build)
    target_link_libraries(pytyliki_core PUBLIC
      "${PTFR_RAS_RUST_LIBRARY}" ${CMAKE_DL_LIBS} pthread)
    target_compile_definitions(pytyliki_core PUBLIC PL_RAS_PROVIDER_LINUX_EDAC=1)
  else()
    target_sources(pytyliki_core PRIVATE src/ras_provider_stub.c)
    message(STATUS "Cargo was not found; Linux EDAC provider is disabled")
  endif()
else()
  target_sources(pytyliki_core PRIVATE src/ras_provider_stub.c)
endif()

if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND
   CMAKE_SYSTEM_PROCESSOR MATCHES "AMD64|x86_64")
  enable_language(ASM_MASM)
  target_sources(pytyliki_core PRIVATE src/arch/x86_64/ptfr_cpu_relax.asm)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND
       CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64" AND
       CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  enable_language(ASM)
  target_sources(pytyliki_core PRIVATE src/arch/x86_64/ptfr_cpu_relax.S)
else()
  target_sources(pytyliki_core PRIVATE src/processor_thread_recovery_arch_stub.c)
endif()
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(pytyliki_core PRIVATE -Werror=multichar)
endif()

# Stable C11 ABI for explicitly configured FFI consumers.
set_target_properties(pytyliki_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
add_library(pytyliki_ffi SHARED src/interop.c src/rfs_contract.c)
target_link_libraries(pytyliki_ffi PRIVATE pytyliki_core)
target_include_directories(pytyliki_ffi PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(pytyliki_ffi PRIVATE PYTYLIKI_FFI_BUILD)
if(REAPER_SOURCE_DIR)
  target_link_libraries(pytyliki_ffi PRIVATE reaper_ffi)
  target_compile_definitions(pytyliki_ffi PRIVATE PYTYLIKI_WITH_REAPER=1)
endif()
set_target_properties(pytyliki_ffi PROPERTIES VERSION 1.0.0 SOVERSION 1)
install(TARGETS pytyliki_core ARCHIVE DESTINATION lib)
install(TARGETS pytyliki_ffi RUNTIME DESTINATION bin LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)
install(FILES src/interop.h src/division.h src/qcs.h src/self_product.h src/trace.h src/three_medium.h src/atomic_quantum.h src/budget.h src/runtime_transaction.h src/snapshot_store.h src/system_array.h src/system_sigil.h src/hardware_syntax.h src/mos_switch.h src/processor_fabric.h src/processor_topology.h src/processor_placement.h src/hardware_resource.h DESTINATION include/pytyliki)
if(UNIX)
  target_link_libraries(pytyliki_core PUBLIC m)
endif()

target_sources(pytyliki_core PRIVATE src/silicon_runtime.c src/silicon_runtime_integrity.c)
install(FILES src/silicon_runtime.h DESTINATION include/pytyliki)

if(WIN32)
  add_executable(pytyliki-gui WIN32 src/win_gui.c)
  target_link_libraries(pytyliki-gui PRIVATE pytyliki_core comdlg32 advapi32)
endif()
add_executable(pytyliki src/cli.c)
target_link_libraries(pytyliki PRIVATE pytyliki_core)
target_sources(pytyliki PRIVATE src/division_cli.c src/processor_languages_cli.c)
add_executable(pytyliki-apsia src/apsia_cli.c)
target_link_libraries(pytyliki-apsia PRIVATE pytyliki_core)
add_executable(pytyliki-metrics src/metric_cli.c)
target_link_libraries(pytyliki-metrics PRIVATE pytyliki_core)
add_executable(pytyliki-benchstats src/benchstats_cli.c)
target_link_libraries(pytyliki-benchstats PRIVATE pytyliki_core)
add_executable(pytyliki-qcs src/qcs_cli.c)
target_link_libraries(pytyliki-qcs PRIVATE pytyliki_core)
add_executable(pytyliki-system-array src/system_array_cli.c)
target_link_libraries(pytyliki-system-array PRIVATE pytyliki_core)
add_executable(pytyliki-hw-syntax src/hardware_syntax_cli.c)
target_link_libraries(pytyliki-hw-syntax PRIVATE pytyliki_core)
add_executable(pytyliki-semantic src/semantic_hardware_cli.c)
target_link_libraries(pytyliki-semantic PRIVATE pytyliki_core)
add_executable(pytyliki-system-sigil src/system_sigil_cli.c)
target_link_libraries(pytyliki-system-sigil PRIVATE pytyliki_core)
add_executable(pytyliki-fabric src/processor_fabric_cli.c)
target_link_libraries(pytyliki-fabric PRIVATE pytyliki_core)
add_executable(pytyliki-mos src/mos_switch_cli.c)
target_link_libraries(pytyliki-mos PRIVATE pytyliki_core)
add_executable(pytyliki-topology src/processor_topology_cli.c)
target_link_libraries(pytyliki-topology PRIVATE pytyliki_core)

# Bounded 20-domain Processor Studio reference model; no physical bus access.
add_library(pytyliki_processor_studio src/processor_studio.c)
target_include_directories(pytyliki_processor_studio PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
add_executable(pytyliki-studio src/processor_studio_cli.c)
target_link_libraries(pytyliki-studio PRIVATE pytyliki_processor_studio)

include(CTest)
if(BUILD_TESTING)
  find_package(Python3 QUIET COMPONENTS Interpreter)
  if(Python3_Interpreter_FOUND)
    add_test(NAME systems-language-matrix-unique-validation COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/systems_languages.py --verify)
    add_test(NAME plugin-federation-contract COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/validate_plugin_federation.py)
    add_test(NAME pytyre-reciprocal-contract COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_pytyre_contract.py)
    add_test(NAME report-envelope-tests COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_report_envelope.py)
  add_test(NAME processor-profile-json COMMAND pytyliki --profile --json)
  set_tests_properties(processor-profile-json PROPERTIES
    PASS_REGULAR_EXPRESSION "pytyliki.report.v1")
  add_test(NAME processor-suite-repeat-json COMMAND pytyliki --suite --repeat 3 --json)
  set_tests_properties(processor-suite-repeat-json PROPERTIES
    PASS_REGULAR_EXPRESSION "\"measured_runs\":2")
  add_test(NAME wav-info-cli-option COMMAND pytyliki --help)
  set_tests_properties(wav-info-cli-option PROPERTIES
    PASS_REGULAR_EXPRESSION "--wav-info")

  endif()
  add_executable(pytyliki-ui-ux-40026-tests tests/test_ui_ux_40026.c)
  target_include_directories(pytyliki-ui-ux-40026-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
  if(UNIX)
    target_link_libraries(pytyliki-ui-ux-40026-tests PRIVATE m)
  endif()
  add_test(NAME ui-ux-codex-40026 COMMAND pytyliki-ui-ux-40026-tests)

  add_executable(pytyliki-processor-evidence-tests tests/test_processor_evidence.c)
  target_link_libraries(pytyliki-processor-evidence-tests PRIVATE pytyliki_core)
  add_test(NAME processor-platform-evidence-tests COMMAND pytyliki-processor-evidence-tests)

  add_executable(pytyliki-sha256-tests tests/test_sha256.c)
  target_link_libraries(pytyliki-sha256-tests PRIVATE pytyliki_core)
  add_test(NAME sha256-known-vector-tests COMMAND pytyliki-sha256-tests)

  add_executable(pytyliki-ptfr-evidence-link-tests tests/test_ptfr_evidence_link.c)
  target_link_libraries(pytyliki-ptfr-evidence-link-tests PRIVATE pytyliki_core)
  add_test(NAME ptfr-evidence-link-tests COMMAND pytyliki-ptfr-evidence-link-tests)

  add_executable(pytyliki-interop-tests tests/test_interop.c)
  target_link_libraries(pytyliki-interop-tests PRIVATE pytyliki_ffi)
  add_test(NAME interop-abi-tests COMMAND pytyliki-interop-tests)

  add_executable(pytyliki-rfs-contract-tests tests/test_rfs_contract.c)
  target_link_libraries(pytyliki-rfs-contract-tests PRIVATE pytyliki_ffi)
  add_test(NAME rfs-01-c11-contract COMMAND pytyliki-rfs-contract-tests)

  add_executable(pytyliki-self-product-tests tests/test_self_product.c)
  target_link_libraries(pytyliki-self-product-tests PRIVATE pytyliki_core)
  add_test(NAME self-product-matrix-tests COMMAND pytyliki-self-product-tests)

  add_executable(pytyliki-architecture-atlas-tests tests/test_architecture_atlas.c)
  target_link_libraries(pytyliki-architecture-atlas-tests PRIVATE pytyliki_core)
  add_test(NAME architecture-atlas-tests COMMAND pytyliki-architecture-atlas-tests)
  add_test(NAME architecture-atlas-cli-smoke COMMAND pytyliki --architectures)
  set_tests_properties(architecture-atlas-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "Architecture systems atlas")

  add_executable(pytyliki-metric-tests tests/test_metric_geometry.c)
  target_link_libraries(pytyliki-metric-tests PRIVATE pytyliki_core)
  add_test(NAME metric-geometry-tests COMMAND pytyliki-metric-tests)
  add_executable(pytyliki-research-math-tests tests/test_research_math.c)
  target_link_libraries(pytyliki-research-math-tests PRIVATE pytyliki_core)
  add_test(NAME mathematical-research-kernels COMMAND pytyliki-research-math-tests)

  add_executable(pytyliki-budget-tests tests/test_budget.c)
  target_link_libraries(pytyliki-budget-tests PRIVATE pytyliki_core)
  add_test(NAME budget-planner-tests COMMAND pytyliki-budget-tests)
  add_test(NAME budget-planner-cli-smoke COMMAND pytyliki --budget --budget-scenario coffee)
  set_tests_properties(budget-planner-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "460 грн")

  add_executable(pytyliki-atomic-quantum-tests tests/test_atomic_quantum.c)
  target_link_libraries(pytyliki-atomic-quantum-tests PRIVATE pytyliki_core)
  add_test(NAME atomic-quantum-133-tests COMMAND pytyliki-atomic-quantum-tests)

  add_executable(pytyliki-compute-ops-tests tests/test_compute_ops.c)
  target_link_libraries(pytyliki-compute-ops-tests PRIVATE pytyliki_core)
  add_test(NAME compute-ops-tests COMMAND pytyliki-compute-ops-tests)

  add_executable(pytyliki-neuro-suite-tests tests/test_neuro_suite.c)
  target_link_libraries(pytyliki-neuro-suite-tests PRIVATE pytyliki_core)
  add_test(NAME neuro-framework-suite-tests COMMAND pytyliki-neuro-suite-tests)
  add_test(NAME metric-lab-cli-smoke COMMAND pytyliki-metrics --demo)

  add_executable(pytyliki-division-tests tests/test_division.c)
  target_link_libraries(pytyliki-division-tests PRIVATE pytyliki_core)
  add_test(NAME division-engine-tests COMMAND pytyliki-division-tests)
  add_test(NAME division-cli-smoke COMMAND pytyliki --divide -17 5)
  set_tests_properties(division-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "quotient=-4")
  add_test(NAME partition-cli-smoke COMMAND pytyliki --partition 10 3)
  set_tests_properties(partition-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "recommended-workers=3")
  add_test(NAME partition-stats-cli-smoke COMMAND pytyliki --partition 10 3 1 --partition-stats --alignment 4 --serial-fraction 0.25)
  set_tests_properties(partition-stats-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "amdahl-speedup-bound=2.000000")


  add_executable(pytyliki-error-registry-tests tests/test_errors.c)
  target_link_libraries(pytyliki-error-registry-tests PRIVATE pytyliki_core)
  add_test(NAME error-registry-tests COMMAND pytyliki-error-registry-tests)
  add_test(NAME error-explain-cli COMMAND pytyliki --explain PYT-E0107)
  set_tests_properties(error-explain-cli PROPERTIES PASS_REGULAR_EXPRESSION "Low-pass cutoff")
  add_test(NAME error-explain-unknown-cli COMMAND pytyliki --explain PYT-E9999)
  set_tests_properties(error-explain-unknown-cli PROPERTIES WILL_FAIL TRUE)

  add_executable(pytyliki-benchmark-stats-tests tests/test_benchmark_stats.c)
  target_link_libraries(pytyliki-benchmark-stats-tests PRIVATE pytyliki_core)
  add_test(NAME benchmark-statistics-tests COMMAND pytyliki-benchmark-stats-tests)
  add_test(NAME benchmark-statistics-cli-smoke COMMAND pytyliki-benchstats 1,2,3,4,5,100)
  set_tests_properties(benchmark-statistics-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.benchmark-statistics.v1")

  add_executable(pytyliki-tests tests/test_core.c)
  target_link_libraries(pytyliki-tests PRIVATE pytyliki_core)
  add_test(NAME core-tests COMMAND pytyliki-tests)

  add_executable(pytyliki-concat-tests tests/test_concat.c)
  target_link_libraries(pytyliki-concat-tests PRIVATE pytyliki_core)
  add_test(NAME concat-buffer-tests COMMAND pytyliki-concat-tests)

  add_executable(pytyliki-improvement-tests tests/test_improvement.c)
  target_link_libraries(pytyliki-improvement-tests PRIVATE pytyliki_core)
  add_test(NAME improvement-engine-tests COMMAND pytyliki-improvement-tests)

  add_executable(pytyliki-hw-rule-tests tests/test_hw_rules.c)
  target_link_libraries(pytyliki-hw-rule-tests PRIVATE pytyliki_core)
  add_test(NAME hardware-rule-tests COMMAND pytyliki-hw-rule-tests)

  add_executable(pytyliki-governance-tests tests/test_governance.c)
  target_link_libraries(pytyliki-governance-tests PRIVATE pytyliki_core)
  add_test(NAME consent-governance-tests COMMAND pytyliki-governance-tests)

  add_executable(pytyliki-foundation-tests tests/test_engineering_foundations.c)
  target_link_libraries(pytyliki-foundation-tests PRIVATE pytyliki_core)
  add_test(NAME engineering-foundation-tests COMMAND pytyliki-foundation-tests)

  add_executable(pytyliki-evolution-tests tests/test_evolution.c)
  target_link_libraries(pytyliki-evolution-tests PRIVATE pytyliki_core)
  add_test(NAME evolution-tests COMMAND pytyliki-evolution-tests)

  add_executable(pytyliki-hmga-v3-tests tests/test_hmga_v3.c)
  target_link_libraries(pytyliki-hmga-v3-tests PRIVATE pytyliki_core)
  add_test(NAME hmga-v3-matrix-tests COMMAND pytyliki-hmga-v3-tests)

  add_executable(pytyliki-apsia-tests tests/test_apsia.c)
  target_link_libraries(pytyliki-apsia-tests PRIVATE pytyliki_core)
  add_test(NAME apsia-routing-tests COMMAND pytyliki-apsia-tests)

  add_executable(pytyliki-syntax-pie-tests tests/test_syntax_pie.c)
  target_link_libraries(pytyliki-syntax-pie-tests PRIVATE pytyliki_core)
  add_test(NAME syntax-pie-tests COMMAND pytyliki-syntax-pie-tests)

  add_executable(pytyliki-berry-core-tests tests/test_berry_core.c)
  target_link_libraries(pytyliki-berry-core-tests PRIVATE pytyliki_core)
  add_test(NAME berry-core-tests COMMAND pytyliki-berry-core-tests)

  add_executable(pytyliki-mtte-tests tests/test_mtte.c)
  target_link_libraries(pytyliki-mtte-tests PRIVATE pytyliki_core)
  add_test(NAME mtte-tests COMMAND pytyliki-mtte-tests)

  add_executable(pytyliki-system-enhancement-tests tests/test_ironclad_systems.c)
  target_link_libraries(pytyliki-system-enhancement-tests PRIVATE pytyliki_core)
  add_test(NAME system-enhancement-registry-tests COMMAND pytyliki-system-enhancement-tests)

  add_executable(pytyliki-processor-ide-tests tests/test_processor_ide.c)
  target_link_libraries(pytyliki-processor-ide-tests PRIVATE pytyliki_core)
  add_test(NAME processor-ide-session-tests COMMAND pytyliki-processor-ide-tests)
  add_test(NAME system-enhancement-cli-smoke COMMAND pytyliki --systems)
  set_tests_properties(system-enhancement-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "Twenty-system engineering contract catalogue")

  add_executable(pytyliki-dsp-engine-tests tests/test_dsp_engine.c)
  target_link_libraries(pytyliki-dsp-engine-tests PRIVATE pytyliki_core)
  add_test(NAME dsp-engine-tests COMMAND pytyliki-dsp-engine-tests)

  add_executable(pytyliki-forge66-tests tests/test_forge66.c)
  target_link_libraries(pytyliki-forge66-tests PRIVATE pytyliki_core)
  add_test(NAME forge66-tests COMMAND pytyliki-forge66-tests)

  add_executable(pytyliki-cpu-suite-tests tests/test_cpu_suite.c)
  target_link_libraries(pytyliki-cpu-suite-tests PRIVATE pytyliki_core)
  add_test(NAME cpu-suite-tests COMMAND pytyliki-cpu-suite-tests)
  add_test(NAME e2k-profile-cli-smoke COMMAND pytyliki --e2k-profile)
  set_tests_properties(e2k-profile-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "AETHER-ANAS native backend: not implemented")

  add_executable(pytyliki-trimatrix-tests tests/test_trimatrix_autoforge.c)
  target_link_libraries(pytyliki-trimatrix-tests PRIVATE pytyliki_core)
  add_test(NAME trimatrix-autoforge-tests COMMAND pytyliki-trimatrix-tests)
  add_test(NAME trimatrix-cli-smoke COMMAND pytyliki --trimatrix 1)

  add_test(NAME apsia-cli-cpu COMMAND pytyliki-apsia cpu 2.0 0.1 0.2 0 0 0 0)
  add_test(NAME apsia-cli-plugin COMMAND pytyliki-apsia plugin 1.0 0.0 0.0 0 0 0 0)
  set_tests_properties(apsia-cli-plugin PROPERTIES WILL_FAIL TRUE)
  add_test(NAME apsia-cli-gpu COMMAND pytyliki-apsia gpu 2.0 0.1 0.0 8 1 0 0)
  set_tests_properties(apsia-cli-gpu PROPERTIES PASS_REGULAR_EXPRESSION "Language candidate: CUDA")
  add_test(NAME apsia-cli-gpu-without-declared-backend COMMAND pytyliki-apsia gpu 2.0 0.05 0.10 8 0 0 0)
  set_tests_properties(apsia-cli-gpu-without-declared-backend PROPERTIES PASS_REGULAR_EXPRESSION "Language candidate: host")
  add_test(NAME apsia-cli-gpu-capabilities-gpu-first COMMAND pytyliki-apsia gpu 2.0 0.05 0.10 8 1 0 0)
  set_tests_properties(apsia-cli-gpu-capabilities-gpu-first PROPERTIES PASS_REGULAR_EXPRESSION "Language candidate: CUDA")
  add_test(NAME apsia-cli-gpu-capabilities-list-first COMMAND pytyliki-apsia gpu 2.0 0.05 0.10 24 1 0 0)
  set_tests_properties(apsia-cli-gpu-capabilities-list-first PROPERTIES PASS_REGULAR_EXPRESSION "Language candidate: CUDA")
  add_test(NAME apsia-cli-plugin-without-wasm COMMAND pytyliki-apsia plugin 1.0 0.0 0.0 0 0 0 0)
  set_tests_properties(apsia-cli-plugin-without-wasm PROPERTIES WILL_FAIL TRUE)
  add_test(NAME apsia-cli-sandbox-without-wasm COMMAND pytyliki-apsia cpu 2.0 0.05 0.10 0 0 0 1)
  set_tests_properties(apsia-cli-sandbox-without-wasm PROPERTIES WILL_FAIL TRUE)

  add_executable(pytyliki-processor-silicon-tests tests/test_processor_silicon.c)
  target_link_libraries(pytyliki-processor-silicon-tests PRIVATE pytyliki_core)
  add_test(NAME processor-silicon-tests COMMAND pytyliki-processor-silicon-tests)

  add_executable(pytyliki-embedded-tests tests/test_embedded.c)
  target_link_libraries(pytyliki-embedded-tests PRIVATE pytyliki_core)
  add_test(NAME embedded-c-core-tests COMMAND pytyliki-embedded-tests)
  add_test(NAME embedded-silicon-cli-smoke COMMAND pytyliki --embedded silicon)
  set_tests_properties(embedded-silicon-cli-smoke PROPERTIES
    PASS_REGULAR_EXPRESSION "Native/JIT execution: disabled")

  add_executable(pytyliki-silicon-runtime-tests tests/test_silicon_runtime.c)
  target_link_libraries(pytyliki-silicon-runtime-tests PRIVATE pytyliki_core)
  add_test(NAME silicon-runtime-contract-tests COMMAND pytyliki-silicon-runtime-tests)

  add_executable(pytyliki-systems-accel-tests tests/test_systems_accel.c)
  target_link_libraries(pytyliki-systems-accel-tests PRIVATE pytyliki_core)
  add_test(NAME systems-accel-tests COMMAND pytyliki-systems-accel-tests)
  add_test(NAME systems-lab-cli-smoke COMMAND pytyliki --systems-lab)
  set_tests_properties(systems-lab-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "33-function blockchain and processor systems lab")

  add_executable(pytyliki-trace-tests tests/test_trace.c)
  target_link_libraries(pytyliki-trace-tests PRIVATE pytyliki_core)
  add_test(NAME measurement-trace-tests COMMAND pytyliki-trace-tests)

  add_executable(pytyliki-qcs-tests tests/test_qcs.c)
  target_link_libraries(pytyliki-qcs-tests PRIVATE pytyliki_core)
  add_test(NAME qcs-native-frontend-tests COMMAND pytyliki-qcs-tests)
  add_test(NAME qcs-cli-smoke COMMAND pytyliki-qcs check ${CMAKE_CURRENT_SOURCE_DIR}/examples/qcs_irq.qcs)
  set_tests_properties(qcs-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "QCS valid")

  add_executable(pytyliki-system-array-tests tests/test_system_array.c)
  target_link_libraries(pytyliki-system-array-tests PRIVATE pytyliki_core)
  add_test(NAME system-array-syntax-tests COMMAND pytyliki-system-array-tests)
  add_test(NAME system-array-cli-normalize COMMAND pytyliki-system-array --normalize system_array)
  set_tests_properties(system-array-cli-normalize PROPERTIES PASS_REGULAR_EXPRESSION "system")
  add_test(NAME system-array-cli-json COMMAND pytyliki-system-array --json "{]+/* systemArray >^")
  set_tests_properties(system-array-cli-json PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.system-array-ast.v1")

  add_executable(pytyliki-processor-fabric-tests tests/test_processor_fabric.c)
  target_link_libraries(pytyliki-processor-fabric-tests PRIVATE pytyliki_core)
  add_test(NAME processor-fabric-inventory-and-planner COMMAND pytyliki-processor-fabric-tests)
  add_test(NAME processor-fabric-catalogue-cli COMMAND pytyliki-fabric --catalogues-json)
  set_tests_properties(processor-fabric-catalogue-cli PROPERTIES PASS_REGULAR_EXPRESSION "processor-fabric-catalogues.v1.*hardware_access_performed.*false")

  add_executable(pytyliki-processor-topology-tests tests/test_processor_topology.c)
  target_link_libraries(pytyliki-processor-topology-tests PRIVATE pytyliki_core)
  add_test(NAME processor-topology-read-only-collector COMMAND pytyliki-processor-topology-tests)
  add_test(NAME processor-topology-cli-json COMMAND pytyliki-topology --json)
  set_tests_properties(processor-topology-cli-json PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.processor-topology-evidence.v2.*hardware_access_performed.*false")

  add_executable(pytyliki-processor-placement-tests tests/test_processor_placement.c)
  target_link_libraries(pytyliki-processor-placement-tests PRIVATE pytyliki_core)
  add_test(NAME processor-placement-v2-deterministic-cost COMMAND pytyliki-processor-placement-tests)

  add_executable(pytyliki-hardware-resource-tests tests/test_hardware_resource.c)
  target_link_libraries(pytyliki-hardware-resource-tests PRIVATE pytyliki_core)
  add_test(NAME typed-hardware-resource-ownership COMMAND pytyliki-hardware-resource-tests)

  add_executable(pytyliki-system-sigil-tests tests/test_system_sigil.c)
  target_link_libraries(pytyliki-system-sigil-tests PRIVATE pytyliki_core)
  add_test(NAME system-sigil-registry-tests COMMAND pytyliki-system-sigil-tests)
  add_test(NAME system-sigil-catalog COMMAND pytyliki-system-sigil --catalog-json)
  set_tests_properties(system-sigil-catalog PROPERTIES PASS_REGULAR_EXPRESSION "logic.equal_with_validity.*operator_execution_performed.*false")
  add_test(NAME system-sigil-cli-ast COMMAND pytyliki-system-sigil --ast-json "systemArray ^>==!")
  set_tests_properties(system-sigil-cli-ast PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.system-sigil-ast.v1.*hardware_access_performed.*false")

  add_executable(pytyliki-hardware-syntax-tests tests/test_hardware_syntax.c)
  target_link_libraries(pytyliki-hardware-syntax-tests PRIVATE pytyliki_core)
  add_test(NAME hardware-construct-syntax-tests COMMAND pytyliki-hardware-syntax-tests)

  add_executable(pytyliki-semantic-hardware-tests tests/test_semantic_hardware.c)
  target_link_libraries(pytyliki-semantic-hardware-tests PRIVATE pytyliki_core)
  add_test(NAME semantic-hardware-compiler-tests COMMAND pytyliki-semantic-hardware-tests)
  add_test(NAME semantic-hardware-kinematics COMMAND pytyliki-semantic --check
    ${CMAKE_CURRENT_SOURCE_DIR}/examples/semantic-hardware/kinematics.shw)
  add_test(NAME semantic-hardware-radioactive-activity COMMAND pytyliki-semantic --check
    ${CMAKE_CURRENT_SOURCE_DIR}/examples/semantic-hardware/radioactive_activity.shw)
  add_test(NAME semantic-hardware-mmio-effect-contract COMMAND pytyliki-semantic --check
    ${CMAKE_CURRENT_SOURCE_DIR}/examples/semantic-hardware/mmio_probe.shw)
  add_test(NAME hardware-construct-catalog COMMAND pytyliki-hw-syntax --catalog)
  set_tests_properties(hardware-construct-catalog PROPERTIES PASS_REGULAR_EXPRESSION "trace_script")

  set(PYTYLIKI_HARDWARE_SYNTAX_EXAMPLES
    01_irq_dispatch
    02_cpu_pulse
    03_boot_guard
    04_core_power_state
    05_bus_alignment_rule
    06_microcode_section
    07_cache_react
    08_trace_mode_matrix
    09_fold_address_tree
    10_quantum_wheel
    11_apocrypha_noise_gate
    12_register_transaction
    13_pipeline_graph
    14_vector_lane_shift
    15_overlay_swap
    16_ipc_watch
    17_dma_ring_worker
    18_hardware_sanity
    19_cpu_window_layout
    20_step_debugger
    21_physical_model
  )
  foreach(example IN LISTS PYTYLIKI_HARDWARE_SYNTAX_EXAMPLES)
    add_test(
      NAME hardware-syntax-example-${example}
      COMMAND pytyliki-hw-syntax --check
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/hardware-constructs/${example}.syntax
    )
  endforeach()

  add_test(
    NAME hardware-syntax-profile-hyper-switch
    COMMAND pytyliki-hw-syntax --check
      ${CMAKE_CURRENT_SOURCE_DIR}/examples/profiles/01_hyper_switch_reality_synthesizer.syntax
  )
  add_test(
    NAME hardware-syntax-profile-epoch-4m
    COMMAND pytyliki-hw-syntax --check
      ${CMAKE_CURRENT_SOURCE_DIR}/examples/profiles/02_epoch_4m_vacuum_lattice.syntax
  )

endif()


if(BUILD_TESTING)
  add_executable(pytyliki-three-medium-tests tests/test_three_medium.c)
  target_link_libraries(pytyliki-three-medium-tests PRIVATE pytyliki_core)
  add_test(NAME three-medium-compute-contract-tests COMMAND pytyliki-three-medium-tests)
endif()


if(BUILD_TESTING)
  add_executable(pytyliki-runtime-transaction-tests tests/test_runtime_transaction.c)
  target_link_libraries(pytyliki-runtime-transaction-tests PRIVATE pytyliki_core)
  add_test(NAME runtime-transaction-contract-tests COMMAND pytyliki-runtime-transaction-tests)
endif()

# Iron Core v1: bounded structural grammar and source AST.
add_library(pytyliki_iron_core src/iron_core.c)
target_include_directories(pytyliki_iron_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
add_executable(pytyliki-iron src/iron_core_cli.c)
target_link_libraries(pytyliki-iron PRIVATE pytyliki_iron_core)
if(BUILD_TESTING)
  add_executable(pytyliki-iron-core-tests tests/test_iron_core.c)
  target_link_libraries(pytyliki-iron-core-tests PRIVATE pytyliki_iron_core)
  add_test(NAME iron-core-marker-tests COMMAND pytyliki-iron-core-tests)
  add_test(NAME iron-core-pr-rollout-example COMMAND pytyliki-iron --check ${CMAKE_CURRENT_SOURCE_DIR}/examples/iron/01_sequential_pr_rollout.iron)
  add_test(NAME iron-core-catalog-smoke COMMAND pytyliki-iron --catalog --json)
  set_tests_properties(iron-core-catalog-smoke PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.iron-core-catalog.v1")

  add_test(
    NAME processor-domain-iron-source
    COMMAND pytyliki-iron --check
      ${CMAKE_CURRENT_SOURCE_DIR}/examples/processor-domain/processor-domain.iron
  )
  set(PYTYLIKI_PROCESSOR_DOMAIN_EXAMPLES
    01_target_contract
    02_processor_pipeline
    03_processor_lifecycle
    04_dma_ownership
    05_physical_decay
    06_detector_stream
    07_decay_function
  )
  foreach(example IN LISTS PYTYLIKI_PROCESSOR_DOMAIN_EXAMPLES)
    add_test(
      NAME processor-domain-example-${example}
      COMMAND pytyliki-hw-syntax --check
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/processor-domain/${example}.syntax
    )
  endforeach()
  add_executable(pytyliki-processor-studio-tests tests/test_processor_studio.c)
  target_link_libraries(pytyliki-processor-studio-tests PRIVATE pytyliki_processor_studio)
  add_test(NAME processor-studio-20-domain-contract COMMAND pytyliki-processor-studio-tests)
  add_test(NAME processor-studio-catalog-smoke COMMAND pytyliki-studio --catalog)
  set_tests_properties(processor-studio-catalog-smoke PROPERTIES PASS_REGULAR_EXPRESSION "20-domain Processor Studio catalog")
  add_test(NAME processor-studio-run-smoke COMMAND pytyliki-studio --run)
  set_tests_properties(processor-studio-run-smoke PROPERTIES PASS_REGULAR_EXPRESSION "20-domain Processor Studio committed")
  add_test(NAME processor-studio-json-smoke COMMAND pytyliki-studio --json)
  set_tests_properties(processor-studio-json-smoke PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.processor-studio-report.v1")
  add_test(NAME processor-studio-iron-example COMMAND pytyliki-iron --check
    ${CMAKE_CURRENT_SOURCE_DIR}/examples/processor-studio/20_domain_processor_studio.iron
  )
endif()


if(BUILD_TESTING)
  add_executable(pytyliki-mos-switch-tests tests/test_mos_switch.c)
  target_link_libraries(pytyliki-mos-switch-tests PRIVATE pytyliki_core)
  add_test(NAME mos-switch-level-tests COMMAND pytyliki-mos-switch-tests)
  add_test(NAME mos-inverter-low-smoke COMMAND pytyliki-mos --inverter low)
  set_tests_properties(mos-inverter-low-smoke PROPERTIES PASS_REGULAR_EXPRESSION "output=high")
  add_test(NAME mos-inverter-high-smoke COMMAND pytyliki-mos --inverter high)
  set_tests_properties(mos-inverter-high-smoke PROPERTIES PASS_REGULAR_EXPRESSION "output=low")
  add_test(NAME mos-inverter-unknown-smoke COMMAND pytyliki-mos --inverter unknown)
  set_tests_properties(mos-inverter-unknown-smoke PROPERTIES PASS_REGULAR_EXPRESSION "output=indeterminate")
endif()

# Read-only processor topology and typed hardware resource contracts.
add_executable(pytyliki-topology src/processor_topology_cli.c)
target_link_libraries(pytyliki-topology PRIVATE pytyliki_core)
if(BUILD_TESTING)
  add_executable(pytyliki-topology-tests tests/test_processor_topology.c)
  target_link_libraries(pytyliki-topology-tests PRIVATE pytyliki_core)
  add_test(NAME processor-topology-read-only-collector COMMAND pytyliki-topology-tests)
  add_executable(pytyliki-hardware-resource-tests tests/test_hardware_resources.c)
  target_link_libraries(pytyliki-hardware-resource-tests PRIVATE pytyliki_core)
  add_test(NAME hardware-resource-range-and-ownership COMMAND pytyliki-hardware-resource-tests)
  add_test(NAME processor-topology-json-smoke COMMAND pytyliki-topology --json)
  set_tests_properties(processor-topology-json-smoke PROPERTIES PASS_REGULAR_EXPRESSION "processor-topology-evidence.v2.*hardware_access_performed")
endif()

if(BUILD_TESTING)
  add_executable(pytyliki-processor-placement-tests tests/test_processor_placement.c)
  target_link_libraries(pytyliki-processor-placement-tests PRIVATE pytyliki_core)
  add_test(NAME processor-placement-numa-cache-contention COMMAND pytyliki-processor-placement-tests)
endif()

if(BUILD_TESTING)
  add_executable(pytyliki-processor-fabric-topology-tests tests/test_processor_fabric_topology.c)
  target_link_libraries(pytyliki-processor-fabric-topology-tests PRIVATE pytyliki_core)
  add_test(NAME processor-fabric-topology-evidence-bridge COMMAND pytyliki-processor-fabric-topology-tests)
endif()

add_executable(pytyliki-placement src/processor_placement_cli.c)
target_link_libraries(pytyliki-placement PRIVATE pytyliki_core)

if(BUILD_TESTING)
  add_test(NAME processor-placement-report-cli COMMAND pytyliki-placement
    --task 1,1,unknown,100,1024,0,0,0,0,0,0,0)
  set_tests_properties(processor-placement-report-cli PROPERTIES
    PASS_REGULAR_EXPRESSION "processor-placement-report.v2.*execution_performed")
endif()
