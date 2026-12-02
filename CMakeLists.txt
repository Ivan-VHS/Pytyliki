cmake_minimum_required(VERSION 3.16)
project(PytylikiProcessorWorkstation VERSION 0.8.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(PYTYLIKI_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang)" OFF)

if(MSVC)
  add_compile_options(/W4 /sdl /experimental:c11atomics)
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

# Leaf contracts compile and test independently of the broad workstation core.
add_library(pytyliki_division STATIC src/division.c)
target_include_directories(pytyliki_division PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_locale_tag STATIC src/locale_tag.c)
target_include_directories(pytyliki_locale_tag PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

function(pytyliki_add_core_module target)
  add_library(${target} OBJECT ${ARGN})
  target_include_directories(${target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
  set_target_properties(${target} PROPERTIES POSITION_INDEPENDENT_CODE ON)
endfunction()

pytyliki_add_core_module(pytyliki_foundation_objects
    src/embedded_kernel.c
    src/low_level_contract.c
    src/native_frameworks.c
    src/core.c
    src/concat.c
    src/embedded.c
)

pytyliki_add_core_module(pytyliki_processor_objects
    src/processor.c
    src/processor_catalog.c
    src/cpu_suite.c
    src/hw_rules.c
)

pytyliki_add_core_module(pytyliki_compute_objects
    src/compute_ops.c
    src/memory.c
    src/metric_geometry.c
    src/metric_registry.c
    src/systems_accel.c
    src/qcs.c
    src/atomic_quantum.c
    src/three_medium.c
)

pytyliki_add_core_module(pytyliki_measurement_objects
    src/benchmark_stats.c
    src/benchmark_regression.c
    src/trace.c
    src/budget.c
)

pytyliki_add_core_module(pytyliki_flow_runtime_objects
    src/flow_contract.c
    src/pfl_dependency.c
    src/pipeline.c
    src/policy.c
    src/runtime_transaction.c
    src/snapshot_store.c
    src/system_array.c
    src/workframe.c
)

pytyliki_add_core_module(pytyliki_evolution_objects
    src/improvement.c
    src/evolution.c
    src/apsia.c
    src/syntax_pie.c
    src/berry_core.c
    src/mtte.c
    src/ironclad_systems.c
    src/forge66.c
    src/trimatrix_autoforge.c
    src/architecture_atlas.c
    src/self_product.c
    src/linguistic_system.c
)

# Compatibility aggregate: executables and FFI consumers keep the same target
# while each subsystem is independently compiled and can gain its own tests.
add_library(pytyliki_core
    $<TARGET_OBJECTS:pytyliki_foundation_objects>
    $<TARGET_OBJECTS:pytyliki_processor_objects>
    $<TARGET_OBJECTS:pytyliki_compute_objects>
    $<TARGET_OBJECTS:pytyliki_measurement_objects>
    $<TARGET_OBJECTS:pytyliki_flow_runtime_objects>
    $<TARGET_OBJECTS:pytyliki_evolution_objects>
)
target_include_directories(pytyliki_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pytyliki_core PUBLIC pytyliki_division pytyliki_locale_tag)
set_target_properties(pytyliki_core pytyliki_division pytyliki_locale_tag PROPERTIES POSITION_INDEPENDENT_CODE ON)

# Native VHS-IR verifier: caller-owned tables, bounded validation, no allocations.
add_library(pytyliki_vhs_ir STATIC src/vhs_ir_verify.c)
target_include_directories(pytyliki_vhs_ir PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
set_target_properties(pytyliki_vhs_ir PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(MSVC)
  target_compile_options(pytyliki_vhs_ir PRIVATE /W4 /sdl)
else()
  target_compile_options(pytyliki_vhs_ir PRIVATE -Wall -Wextra -Wpedantic)
endif()

# VHS Language Host is an isolated process boundary, not an in-process plugin loader.
add_library(pytyliki_vhs_language_host STATIC src/vhs_language_host.c)
target_link_libraries(pytyliki_vhs_language_host PUBLIC pytyliki_vhs_ir)
target_include_directories(pytyliki_vhs_language_host PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
set_target_properties(pytyliki_vhs_language_host PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(WIN32)
  target_compile_definitions(pytyliki_vhs_language_host PRIVATE _WIN32_WINNT=0x0A00 WINVER=0x0A00)
  target_link_libraries(pytyliki_vhs_language_host PUBLIC userenv advapi32)
endif()
if(MSVC)
  target_compile_options(pytyliki_vhs_language_host PRIVATE /W4 /sdl)
else()
  target_compile_options(pytyliki_vhs_language_host PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Standalone offline audio-analysis companion library. It is intentionally not
# linked into the processor workstation or the general-purpose FFI by default.
add_library(pytyliki_audio_dsp STATIC src/audio_dsp.c src/audio_dsp.h src/audio_genre.c src/audio_genre.h)
target_include_directories(pytyliki_audio_dsp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
set_target_properties(pytyliki_audio_dsp PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
if(UNIX)
  target_link_libraries(pytyliki_audio_dsp PUBLIC m)
endif()
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  foreach(target IN ITEMS
      pytyliki_foundation_objects
      pytyliki_processor_objects
      pytyliki_compute_objects
      pytyliki_measurement_objects
      pytyliki_flow_runtime_objects
      pytyliki_evolution_objects)
    target_compile_options(${target} PRIVATE -Werror=multichar)
  endforeach()
endif()

# Stable C11 ABI for explicitly configured FFI consumers.

add_library(pytyliki_ffi SHARED src/interop.c src/diagnostics_abi.c)
target_link_libraries(pytyliki_ffi PRIVATE pytyliki_core)
target_include_directories(pytyliki_ffi PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(pytyliki_ffi PRIVATE PYTYLIKI_FFI_BUILD)
set_target_properties(pytyliki_ffi PROPERTIES VERSION 1.0.0 SOVERSION 1)
install(TARGETS pytyliki_audio_dsp ARCHIVE DESTINATION lib)
install(FILES src/audio_dsp.h src/audio_genre.h DESTINATION include/pytyliki)
install(TARGETS pytyliki_ffi RUNTIME DESTINATION bin LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)
install(TARGETS pytyliki_vhs_language_host pytyliki_vhs_ir ARCHIVE DESTINATION lib)
install(FILES src/vhs_language_host.h src/vhs_ir_verify.h DESTINATION include/pytyliki)
install(FILES src/locale_tag.h src/linguistic_system.h src/interop.h src/division.h src/qcs.h src/self_product.h src/trace.h src/three_medium.h src/atomic_quantum.h src/budget.h src/runtime_transaction.h src/snapshot_store.h src/system_array.h src/workframe.h src/low_level_contract.h src/native_frameworks.h src/flow_contract.h src/pfl_dependency.h src/benchmark_stats.h src/benchmark_regression.h DESTINATION include/pytyliki)
if(UNIX)
  target_link_libraries(pytyliki_core PUBLIC m)
endif()

if(WIN32)
  add_executable(pytyliki-gui WIN32 src/win_gui.c)
  target_link_libraries(pytyliki-gui PRIVATE pytyliki_core comdlg32 advapi32)
  add_executable(vhs-foundry WIN32 src/vhs_foundry_win32.c)
  target_link_libraries(vhs-foundry PRIVATE pytyliki_vhs_language_host comctl32 comdlg32 userenv advapi32)
  target_compile_definitions(vhs-foundry PRIVATE _WIN32_WINNT=0x0A00 WINVER=0x0A00)
endif()
add_executable(pytyliki src/cli.c)
target_link_libraries(pytyliki PRIVATE pytyliki_core)
target_sources(pytyliki PRIVATE src/division_cli.c)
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

include(CTest)
if(BUILD_TESTING)
  add_executable(pytyliki-vhs-language-host-tests tests/test_vhs_language_host.c)
  target_link_libraries(pytyliki-vhs-language-host-tests PRIVATE pytyliki_vhs_language_host)
  add_test(NAME vhs-language-host-v1-tests COMMAND pytyliki-vhs-language-host-tests)

  add_executable(pytyliki-vhs-ir-tests tests/test_vhs_ir_verify.c)
  target_link_libraries(pytyliki-vhs-ir-tests PRIVATE pytyliki_vhs_ir)
  add_test(NAME vhs-ir-v1-tests COMMAND pytyliki-vhs-ir-tests)
  add_executable(pytyliki-locale-tag-tests tests/test_locale_tag.c)
  target_link_libraries(pytyliki-locale-tag-tests PRIVATE pytyliki_locale_tag)
  add_test(NAME native-locale-tag-v1-tests COMMAND pytyliki-locale-tag-tests)

  add_executable(pytyliki-audio-dsp-tests tests/test_audio_dsp.c)
  target_link_libraries(pytyliki-audio-dsp-tests PRIVATE pytyliki_audio_dsp)
  add_test(NAME offline-audio-analysis-v1-tests COMMAND pytyliki-audio-dsp-tests)
  add_executable(pytyliki-audio-genre-tests tests/test_audio_genre.c)
  target_link_libraries(pytyliki-audio-genre-tests PRIVATE pytyliki_audio_dsp)
  add_test(NAME offline-audio-genre-v1-tests COMMAND pytyliki-audio-genre-tests)

  find_package(Python3 QUIET COMPONENTS Interpreter)
  if(Python3_Interpreter_FOUND)
    add_test(NAME plugin-federation-contract COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/validate_plugin_federation.py)
    add_test(NAME report-envelope-tests COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_report_envelope.py)
    add_test(NAME benchmark-archive-tests COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_benchmark_archive.py)
    add_test(NAME profile-import-tests COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_profile_import.py)
    add_test(NAME sensor-snapshot-tests COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_sensor_snapshot.py)
  add_test(NAME processor-profile-json COMMAND pytyliki --profile --json)
  set_tests_properties(processor-profile-json PROPERTIES
    PASS_REGULAR_EXPRESSION "pytyliki.report.v1")
  add_test(NAME processor-suite-repeat-json COMMAND pytyliki --suite --repeat 3 --json)
  set_tests_properties(processor-suite-repeat-json PROPERTIES
    PASS_REGULAR_EXPRESSION "\"measured_runs\":2")

  endif()
  add_executable(pytyliki-ui-ux-40026-tests tests/test_ui_ux_40026.c)
  target_include_directories(pytyliki-ui-ux-40026-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
  if(UNIX)
    target_link_libraries(pytyliki-ui-ux-40026-tests PRIVATE m)
  endif()
  add_test(NAME ui-ux-codex-40026 COMMAND pytyliki-ui-ux-40026-tests)

  add_executable(pytyliki-interop-tests tests/test_interop.c)
  target_link_libraries(pytyliki-interop-tests PRIVATE pytyliki_ffi)
  add_test(NAME interop-abi-tests COMMAND pytyliki-interop-tests)

  add_executable(pytyliki-diagnostics-abi-tests tests/test_diagnostics_abi.c)
  target_link_libraries(pytyliki-diagnostics-abi-tests PRIVATE pytyliki_ffi)
  add_test(NAME diagnostics-abi-v1-tests COMMAND pytyliki-diagnostics-abi-tests)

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
  add_test(NAME metric-lab-cli-smoke COMMAND pytyliki-metrics --demo)
  add_test(NAME metric-registry-list-smoke COMMAND pytyliki-metrics --list)
  set_tests_properties(metric-registry-list-smoke PROPERTIES PASS_REGULAR_EXPRESSION "vector.dot")
  add_test(NAME metric-registry-search-smoke COMMAND pytyliki-metrics --search variance)
  set_tests_properties(metric-registry-search-smoke PROPERTIES PASS_REGULAR_EXPRESSION "statistics.mean_variance")

  add_executable(pytyliki-snapshot-store-tests tests/test_snapshot_store.c)
  target_link_libraries(pytyliki-snapshot-store-tests PRIVATE pytyliki_core)
  add_test(NAME durable-snapshot-recovery COMMAND pytyliki-snapshot-store-tests)

  add_executable(pytyliki-memory-tests tests/test_memory.c)
  target_link_libraries(pytyliki-memory-tests PRIVATE pytyliki_core)
  add_test(NAME memory-view-arena-pool-tests COMMAND pytyliki-memory-tests)

  add_executable(pytyliki-division-tests tests/test_division.c)
  target_link_libraries(pytyliki-division-tests PRIVATE pytyliki_division)
  add_test(NAME division-engine-tests COMMAND pytyliki-division-tests)
  add_test(NAME division-cli-smoke COMMAND pytyliki --divide -17 5)
  set_tests_properties(division-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "quotient=-4")
  add_test(NAME partition-cli-smoke COMMAND pytyliki --partition 10 3)
  set_tests_properties(partition-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "recommended-workers=3")



  add_executable(pytyliki-benchmark-stats-tests tests/test_benchmark_stats.c)
  target_link_libraries(pytyliki-benchmark-stats-tests PRIVATE pytyliki_core)
  add_test(NAME benchmark-statistics-tests COMMAND pytyliki-benchmark-stats-tests)
  add_executable(pytyliki-benchmark-regression-tests tests/test_benchmark_regression.c)
  target_link_libraries(pytyliki-benchmark-regression-tests PRIVATE pytyliki_core)
  add_test(NAME benchmark-regression-gate-tests COMMAND pytyliki-benchmark-regression-tests)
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
  add_test(NAME system-enhancement-cli-smoke COMMAND pytyliki --systems)
  set_tests_properties(system-enhancement-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "Twenty-system engineering contract catalogue")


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

  add_test(NAME apsia-cli-cpu COMMAND pytyliki-apsia cpu 2.0 0.1 0.2)
  add_test(NAME apsia-cli-plugin COMMAND pytyliki-apsia plugin 1.0 0.0 0.0 --wasm)
  add_test(NAME apsia-cli-gpu COMMAND pytyliki-apsia gpu 2.0 0.1 0.0 --gpu)
  add_test(NAME apsia-cli-gpu-without-declared-backend COMMAND pytyliki-apsia gpu 2.0 0.05 0.10)
  set_tests_properties(apsia-cli-gpu-without-declared-backend PROPERTIES PASS_REGULAR_EXPRESSION "Language: host")
  add_test(NAME apsia-cli-gpu-capabilities-gpu-first COMMAND pytyliki-apsia gpu 2.0 0.05 0.10 --gpu --capabilities shared-memory)
  set_tests_properties(apsia-cli-gpu-capabilities-gpu-first PROPERTIES PASS_REGULAR_EXPRESSION "Language: CUDA")
  add_test(NAME apsia-cli-gpu-capabilities-list-first COMMAND pytyliki-apsia gpu 2.0 0.05 0.10 --capabilities shared-memory --gpu)
  set_tests_properties(apsia-cli-gpu-capabilities-list-first PROPERTIES PASS_REGULAR_EXPRESSION "Language: CUDA")
  add_test(NAME apsia-cli-plugin-without-wasm COMMAND pytyliki-apsia plugin 1.0 0.0 0.0)
  set_tests_properties(apsia-cli-plugin-without-wasm PROPERTIES WILL_FAIL TRUE)
  add_test(NAME apsia-cli-sandbox-without-wasm COMMAND pytyliki-apsia cpu 2.0 0.05 0.10 --sandbox)
  set_tests_properties(apsia-cli-sandbox-without-wasm PROPERTIES WILL_FAIL TRUE)
  add_test(NAME apsia-cli-legacy-positional COMMAND pytyliki-apsia cpu 2.0 0.1 0.2 0 0 0 0)
  set_tests_properties(apsia-cli-legacy-positional PROPERTIES PASS_REGULAR_EXPRESSION "Language: Rust")
  add_test(NAME apsia-cli-rejects-unknown-capability COMMAND pytyliki-apsia cpu 2.0 0.1 0.2 --capabilities unknown)
  set_tests_properties(apsia-cli-rejects-unknown-capability PROPERTIES WILL_FAIL TRUE)

  add_executable(pytyliki-embedded-tests tests/test_embedded.c)
  target_link_libraries(pytyliki-embedded-tests PRIVATE pytyliki_core)
  add_test(NAME embedded-c-core-tests COMMAND pytyliki-embedded-tests)

  add_executable(pytyliki-embedded-kernel-tests tests/test_embedded_kernel.c)
  target_link_libraries(pytyliki-embedded-kernel-tests PRIVATE pytyliki_core)
  add_test(NAME embedded-kernel-control-model-tests COMMAND pytyliki-embedded-kernel-tests)

  add_executable(pytyliki-low-level-contract-tests tests/test_low_level_contract.c)
  target_link_libraries(pytyliki-low-level-contract-tests PRIVATE pytyliki_core)
  add_test(NAME low-level-hardware-contract-tests COMMAND pytyliki-low-level-contract-tests)

  add_executable(pytyliki-native-frameworks-tests tests/test_native_frameworks.c)
  target_link_libraries(pytyliki-native-frameworks-tests PRIVATE pytyliki_core)
  add_test(NAME native-hardware-frameworks-v1-tests COMMAND pytyliki-native-frameworks-tests)

  add_executable(pytyliki-flow-contract-tests tests/test_flow_contract.c)
  target_link_libraries(pytyliki-flow-contract-tests PRIVATE pytyliki_core)
  add_executable(pytyliki-linguistic-system-tests tests/test_linguistic_system.c)
  target_link_libraries(pytyliki-linguistic-system-tests PRIVATE pytyliki_core)
  add_test(NAME linguistic-system-contract-v1-tests COMMAND pytyliki-linguistic-system-tests)

  add_test(NAME reaper-flow-contract-v1-tests COMMAND pytyliki-flow-contract-tests)

  add_executable(pytyliki-pfl-dependency-tests tests/test_pfl_dependency.c)
  target_link_libraries(pytyliki-pfl-dependency-tests PRIVATE pytyliki_core)
  add_test(NAME pfl-dependency-core-v1-tests COMMAND pytyliki-pfl-dependency-tests)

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

  add_executable(pytyliki-workframe-tests tests/test_workframe.c)
  target_link_libraries(pytyliki-workframe-tests PRIVATE pytyliki_core)
  add_test(NAME workframe-autoscaling-tests COMMAND pytyliki-workframe-tests)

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


# Each public-API example is built and run by CTest on Linux and Windows.
if(BUILD_TESTING)
  add_executable(pytyliki-example-processor-profile examples/01_processor_profile.c)
  target_link_libraries(pytyliki-example-processor-profile PRIVATE pytyliki_core)
  add_test(NAME example-processor-profile COMMAND pytyliki-example-processor-profile)

  add_executable(pytyliki-example-memory-arena examples/02_memory_arena.c)
  target_link_libraries(pytyliki-example-memory-arena PRIVATE pytyliki_core)
  add_test(NAME example-memory-arena COMMAND pytyliki-example-memory-arena)

  add_executable(pytyliki-example-metric-geometry examples/03_metric_geometry.c)
  target_link_libraries(pytyliki-example-metric-geometry PRIVATE pytyliki_core)
  add_test(NAME example-metric-geometry COMMAND pytyliki-example-metric-geometry)

  add_executable(pytyliki-example-benchmark-stats examples/04_benchmark_stats.c)
  target_link_libraries(pytyliki-example-benchmark-stats PRIVATE pytyliki_core)
  add_test(NAME example-benchmark-stats COMMAND pytyliki-example-benchmark-stats)

  add_executable(pytyliki-example-audio-analysis examples/05_audio_analysis.c)
  target_link_libraries(pytyliki-example-audio-analysis PRIVATE pytyliki_audio_dsp)
  add_test(NAME example-audio-analysis COMMAND pytyliki-example-audio-analysis)
endif()
