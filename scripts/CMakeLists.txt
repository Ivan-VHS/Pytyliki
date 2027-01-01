cmake_minimum_required(VERSION 3.16)
project(Pytyliki VERSION 0.7.0 LANGUAGES C)
# Keep a native test target, its direct links and CTest registration together.
function(pytyliki_add_native_test target test_name)
  cmake_parse_arguments(TEST "" "" "LINK_LIBRARIES" ${ARGN})
  add_executable(${target} ${TEST_UNPARSED_ARGUMENTS})
  if(TEST_LINK_LIBRARIES)
    target_link_libraries(${target} PRIVATE ${TEST_LINK_LIBRARIES})
  endif()
  add_test(NAME ${test_name} COMMAND ${target})
endfunction()


set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include(CTest)
add_subdirectory(integrations/potreby-telemetry)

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

# Native probe DLLs are deliberately optional and use Reaper's single,
# hash-pinned module loader when that local checkout exposes the target.
if(TARGET reaper_native_module)
  set(PYTYLIKI_HAS_REAPER_NATIVE_MODULE 1)
else()
  set(PYTYLIKI_HAS_REAPER_NATIVE_MODULE 0)
endif()

add_library(pytyliki_native_extension STATIC
  src/native_extension.c
  src/native_extension.h
)
target_include_directories(pytyliki_native_extension
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_definitions(pytyliki_native_extension
  PRIVATE PYTYLIKI_HAS_REAPER_NATIVE_MODULE=${PYTYLIKI_HAS_REAPER_NATIVE_MODULE}
)
if(TARGET reaper_native_module)
  target_link_libraries(pytyliki_native_extension PUBLIC reaper_native_module)
endif()
if(MSVC)
  target_compile_options(pytyliki_native_extension PRIVATE /W4 /sdl)
else()
  target_compile_options(pytyliki_native_extension PRIVATE
    -Wall -Wextra -Wpedantic -Wconversion -Wshadow
  )
endif()
install(TARGETS pytyliki_native_extension ARCHIVE DESTINATION lib)
install(FILES src/native_extension.h DESTINATION include/pytyliki)

option(PYTYLIKI_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang)" OFF)
option(PYTYLIKI_ENABLE_RUST_EDAC "Build the optional read-only Linux EDAC adapter with Rust" OFF)
option(PYTYLIKI_INSTALL_DESKTOP_WORKBENCH "Install the Python desktop Workbench and its runtime resources with the native application" ON)

if(MSVC)
  add_compile_options(
      "$<$<COMPILE_LANGUAGE:C>:/W4>"
      "$<$<COMPILE_LANGUAGE:C>:/sdl>")
else()
  add_compile_options(
      "$<$<COMPILE_LANGUAGE:C>:-Wall>"
      "$<$<COMPILE_LANGUAGE:C>:-Wextra>"
      "$<$<COMPILE_LANGUAGE:C>:-Wpedantic>")
endif()

if(PYTYLIKI_ENABLE_SANITIZERS)
  if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
  else()
    message(FATAL_ERROR "PYTYLIKI_ENABLE_SANITIZERS requires GCC or Clang")
  endif()
endif()

add_subdirectory(modules/memory)
add_subdirectory(modules/duck_system_tools_bootstrap)

add_library(pytyliki_locale_tag STATIC src/locale_tag.c)
target_include_directories(pytyliki_locale_tag PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Portable CPU-only replacement backend for bounded graphics and compute work.
add_library(pytyliki_softgpu STATIC src/softgpu.c src/softgpu.h)
target_include_directories(pytyliki_softgpu PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

include(cmake/NativeGpuProviders.cmake)
if(MSVC)
  target_compile_options(pytyliki_softgpu PRIVATE /W4 /sdl)
else()
  target_compile_options(pytyliki_softgpu PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_library(pytyliki_division STATIC src/division.c src/division.h)
target_include_directories(pytyliki_division PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_k3 STATIC src/k3.c)
target_include_directories(pytyliki_k3 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_preservation STATIC src/preservation_manifest.c src/sha256.c)
target_include_directories(pytyliki_preservation PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_sasv STATIC src/sasv_evaluator.c)
target_include_directories(pytyliki_sasv PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(UNIX)
  target_link_libraries(pytyliki_sasv PUBLIC m)
endif()

function(pytyliki_add_core_module target)
  add_library(${target} OBJECT ${ARGN})
  target_include_directories(${target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
  set_target_properties(${target} PROPERTIES POSITION_INDEPENDENT_CODE ON)
endfunction()

# Object groups own implementation sources exactly once. Public leaf modules
# remain independently buildable and are linked into the compatibility aggregate.
pytyliki_add_core_module(pytyliki_foundation_objects
    src/embedded_kernel.c
    src/low_level_contract.c
    src/native_frameworks.c
    src/core.c
    src/concat.c
    src/embedded.c
    src/errors.c
)

pytyliki_add_core_module(pytyliki_processor_objects
    src/processor.c
    src/facade.c
    src/processor_catalog.c
    src/cpu_suite.c
    src/hw_rules.c
    src/hardware_syntax.c
)
target_include_directories(pytyliki_processor_objects PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

pytyliki_add_core_module(pytyliki_compute_objects
    src/compute_ops.c
    src/metric_geometry.c
    src/metric_registry.c
    src/systems_accel.c
    src/three_medium.c
)

pytyliki_add_core_module(pytyliki_measurement_objects
    src/measurement_engine.c
)

pytyliki_add_core_module(pytyliki_flow_runtime_objects
    src/backend_runtime.c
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
    src/hmga_v3.c
    src/godra.c
    src/evolution.c
    src/apsia.c
    src/syntax_pie.c
    src/berry_core.c
    src/mtte.c
    src/ironclad_systems.c
    src/forge66.c
    src/trimatrix_autoforge.c
    src/linguistic_system.c
)


pytyliki_add_core_module(pytyliki_native_contract_objects
    src/abi_layout.c
    src/evidence_record.c
    src/file_integrity.c
    src/hardware_resource.c
    src/hardware_resources.c
    src/hardware_syntax.c
    src/kremniy_elf64.c
    src/kremniy_frontend.c
    src/kremniy_x86_64.c
    src/layout_contract.c
    src/neuro_suite.c
    src/processor_affinity.c
    src/processor_arch.c
    src/processor_control.c
    src/processor_evidence.c
    src/processor_fabric.c
    src/processor_ide.c
    src/native_intelligence.c
    src/platform_windows_whea.c
    src/processor_placement.c
    src/processor_silicon.c
    src/processor_studio.c
    src/processor_thread_recovery.c
    src/processor_thread_recovery_cli.c
    src/ras_evidence.c
    src/ras_provider_cli.c
    src/processor_topology.c
    src/project_quality.c
    src/ptfr_evidence_link.c
    src/theory_evidence.c
    src/pulse_contract.c
    src/research_math.c
    src/semantic_hardware.c
    src/system_sigil.c
    src/virtual_programmer.c
    src/workspace_layout.c
)

if(MSVC)
  # MSVC gates its C11 atomics implementation behind the experimental switch.
  target_compile_options(pytyliki_native_contract_objects PRIVATE
    /std:c11
    /experimental:c11atomics
  )
endif()

# Compatibility aggregate: executables and FFI consumers keep the same target
# while each subsystem is independently compiled and can gain its own tests.
# Standalone native contracts; these do not depend on workstation implementation symbols.
add_library(pytyliki_qcs STATIC src/qcs.c)
target_include_directories(pytyliki_qcs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_atomic_quantum STATIC src/atomic_quantum.c)
target_include_directories(pytyliki_atomic_quantum PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(UNIX)
  target_link_libraries(pytyliki_atomic_quantum PUBLIC m)
endif()

add_library(pytyliki_trace STATIC src/trace.c)
target_include_directories(pytyliki_trace PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(UNIX)
  target_link_libraries(pytyliki_trace PUBLIC m)
endif()

add_library(pytyliki_budget STATIC src/budget.c)
target_include_directories(pytyliki_budget PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_self_product STATIC src/self_product.c)
target_include_directories(pytyliki_self_product PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_architecture_atlas STATIC src/architecture_atlas.c)
target_include_directories(pytyliki_architecture_atlas PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_vhs_language_host STATIC src/vhs_language_host.c src/vhs_language_host.h)
target_include_directories(pytyliki_vhs_language_host PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(WIN32)
    target_link_libraries(pytyliki_vhs_language_host PUBLIC userenv advapi32)
endif()

add_library(pytyliki_vhs_ir STATIC src/vhs_ir_verify.c src/vhs_ir_verify.h)
target_include_directories(pytyliki_vhs_ir PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pytyliki_vhs_language_host PUBLIC pytyliki_vhs_ir)

add_library(pytyliki_json_output STATIC src/json_output.c src/json_output.h)
target_include_directories(pytyliki_json_output PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_project_path_policy STATIC
    src/project_path_policy.c
    src/project_path_policy.h
)
target_include_directories(pytyliki_project_path_policy PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_x86_64_mmu_contract STATIC
    src/x86_64_mmu_contract.c
    src/x86_64_mmu_contract.h
)
target_include_directories(pytyliki_x86_64_mmu_contract
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_compile_features(pytyliki_x86_64_mmu_contract PUBLIC c_std_11)
set_target_properties(pytyliki_x86_64_mmu_contract PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)
install(TARGETS pytyliki_x86_64_mmu_contract ARCHIVE DESTINATION lib)
install(FILES src/x86_64_mmu_contract.h DESTINATION include/pytyliki)

set_target_properties(
  pytyliki_division pytyliki_locale_tag pytyliki_k3
  pytyliki_qcs pytyliki_atomic_quantum pytyliki_trace
  pytyliki_budget pytyliki_self_product pytyliki_x86_64_mmu_contract
  pytyliki_architecture_atlas
  pytyliki_vhs_language_host pytyliki_vhs_ir pytyliki_json_output
  pytyliki_project_path_policy
  PROPERTIES POSITION_INDEPENDENT_CODE ON
)

add_library(pytyliki_offline_tensor STATIC src/offline_tensor.c)
target_include_directories(pytyliki_offline_tensor PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
set_target_properties(pytyliki_offline_tensor PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
if(MSVC)
  target_compile_options(pytyliki_offline_tensor PRIVATE /W4 /sdl)
else()
  target_compile_options(pytyliki_offline_tensor PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror)
endif()

# Core object groups own each implementation source exactly once. A source file
# appearing in two groups would be compiled twice into the aggregate library and
# could create duplicate symbols or split ownership. Fail during configure.
set(_pytyliki_core_object_groups
    pytyliki_foundation_objects
    pytyliki_processor_objects
    pytyliki_compute_objects
    pytyliki_measurement_objects
    pytyliki_flow_runtime_objects
    pytyliki_evolution_objects
    pytyliki_native_contract_objects
)
set(_pytyliki_seen_core_sources "")
foreach(_group IN LISTS _pytyliki_core_object_groups)
  get_target_property(_group_sources ${_group} SOURCES)
  foreach(_source IN LISTS _group_sources)
    get_filename_component(_source_real "${_source}" REALPATH BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
    list(FIND _pytyliki_seen_core_sources "${_source_real}" _source_index)
    if(NOT _source_index EQUAL -1)
      message(FATAL_ERROR
        "Pytyliki core source has multiple owners: ${_source_real} (duplicate in ${_group})")
    endif()
    list(APPEND _pytyliki_seen_core_sources "${_source_real}")
  endforeach()
endforeach()

add_library(pytyliki_core STATIC
    $<TARGET_OBJECTS:pytyliki_foundation_objects>
    $<TARGET_OBJECTS:pytyliki_processor_objects>
    $<TARGET_OBJECTS:pytyliki_compute_objects>
    $<TARGET_OBJECTS:pytyliki_measurement_objects>
    $<TARGET_OBJECTS:pytyliki_flow_runtime_objects>
    $<TARGET_OBJECTS:pytyliki_evolution_objects>
    $<TARGET_OBJECTS:pytyliki_native_contract_objects>
)
target_include_directories(pytyliki_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pytyliki_core PUBLIC
    pytyliki_division
    pytyliki_locale_tag
    pytyliki_qcs
    pytyliki_atomic_quantum
    pytyliki_trace
    pytyliki_budget
    pytyliki_self_product
    pytyliki_x86_64_mmu_contract
    pytyliki_architecture_atlas
    pytyliki_memory
    pytyliki_preservation
    pytyliki_project_path_policy
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(pytyliki_core PRIVATE -Werror=multichar)
endif()

# Stable C11 ABI for explicitly configured FFI consumers.
set_target_properties(pytyliki_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
add_library(pytyliki_ffi SHARED src/interop.c src/diagnostics_abi.c)
target_link_libraries(pytyliki_ffi PRIVATE pytyliki_core)
target_include_directories(pytyliki_ffi PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src ${CMAKE_CURRENT_SOURCE_DIR}/../sdk/reaper/include)
target_compile_definitions(pytyliki_ffi PRIVATE PYTYLIKI_FFI_BUILD)
if(REAPER_SOURCE_DIR)
  target_link_libraries(pytyliki_ffi PRIVATE reaper_ffi)
  target_compile_definitions(pytyliki_ffi PRIVATE PYTYLIKI_WITH_REAPER=1)
endif()
set_target_properties(pytyliki_ffi PROPERTIES VERSION 1.0.0 SOVERSION 1)
install(TARGETS
    pytyliki_ffi
    pytyliki_softgpu
    pytyliki_core
    pytyliki_division
    pytyliki_locale_tag
    pytyliki_k3
    pytyliki_preservation
    pytyliki_sasv
    pytyliki_qcs
    pytyliki_atomic_quantum
    pytyliki_trace
    pytyliki_budget
    pytyliki_self_product
    pytyliki_architecture_atlas
    pytyliki_vhs_language_host
    pytyliki_vhs_ir
    pytyliki_json_output
    pytyliki_project_path_policy
    pytyliki_x86_64_mmu_contract
    pytyliki_offline_tensor
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
install(FILES src/softgpu.h src/sasv_evaluator.h src/preservation_manifest.h src/interop.h src/embedded.h src/division.h src/qcs.h src/self_product.h src/trace.h src/three_medium.h src/atomic_quantum.h src/budget.h src/backend_runtime.h src/runtime_transaction.h src/snapshot_store.h src/k3.h src/vhs_language_host.h src/vhs_ir_verify.h src/json_output.h src/project_path_policy.h src/x86_64_mmu_contract.h src/theory_evidence.h src/offline_tensor.h DESTINATION include/pytyliki)
if(UNIX)
  target_link_libraries(pytyliki_core PUBLIC m)
endif()

target_sources(pytyliki_core PRIVATE src/silicon_runtime.c src/silicon_runtime_integrity.c)
install(FILES src/silicon_runtime.h src/silicon_atomic.h src/portable_atomic.h DESTINATION include/pytyliki)

# Retire the legacy Processor Systems Workstation form. VHS Foundry is a
# separate language-host frontend and remains a supported Windows application.
if(WIN32)
  add_executable(vhs-foundry WIN32 src/vhs_foundry_win32.c)
  target_link_libraries(vhs-foundry PRIVATE pytyliki_vhs_language_host comctl32 comdlg32 userenv advapi32)
  target_compile_definitions(vhs-foundry PRIVATE _WIN32_WINNT=0x0A00 WINVER=0x0A00)
endif()
add_library(pytyliki_source_frontend STATIC src/pytyliki_source.c)
target_include_directories(pytyliki_source_frontend PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
add_executable(pytyliki-source-check tools/pytyliki_source_check.c)
target_link_libraries(pytyliki-source-check PRIVATE pytyliki_source_frontend)
install(TARGETS pytyliki-source-check RUNTIME DESTINATION bin)

add_executable(pytyliki src/cli.c)
target_link_libraries(pytyliki PRIVATE pytyliki_core pytyliki_json_output)
install(TARGETS pytyliki RUNTIME DESTINATION bin)
target_sources(pytyliki PRIVATE src/division_cli.c)
# Focused desktop adapter: keeps the native workbench independent from
# historical CLI commands whose module contracts are being reconciled.
add_executable(pytyliki-workbench-cli src/workbench_cli.c)
target_link_libraries(pytyliki-workbench-cli PRIVATE pytyliki_core pytyliki_project_path_policy)
install(TARGETS pytyliki-workbench-cli RUNTIME DESTINATION bin)

# One installed application: the desktop shell, native CLI, capability catalog,
# and product resources live under the same install prefix.
if(PYTYLIKI_INSTALL_DESKTOP_WORKBENCH)
  find_package(Python3 QUIET COMPONENTS Interpreter)
  if(Python3_Interpreter_FOUND)
    install(FILES
      desktop/pytyliki_desktop.py
      desktop/control_center.py
      desktop/native_theme.py
      DESTINATION share/pytyliki/desktop
    )
    install(DIRECTORY assets/ DESTINATION share/pytyliki/assets)
    install(DIRECTORY catalogs/ DESTINATION share/pytyliki/catalogs)
    if(WIN32)
      install(FILES scripts/pytyliki-studio.cmd DESTINATION bin)
    elseif(UNIX)
      install(PROGRAMS scripts/pytyliki-studio DESTINATION bin)
    endif()
  else()
    message(STATUS "Pytyliki desktop Workbench packaging skipped: Python 3 interpreter not found")
  endif()
endif()
add_executable(pytyliki-apsia src/apsia_cli.c)
target_link_libraries(pytyliki-apsia PRIVATE pytyliki_core)
add_executable(pytyliki-metrics src/metric_cli.c)
target_link_libraries(pytyliki-metrics PRIVATE pytyliki_core)
add_executable(pytyliki-benchstats src/benchstats_cli.c)
target_link_libraries(pytyliki-benchstats PRIVATE pytyliki_core)
add_executable(pytyliki-topology src/processor_topology_cli.c)
target_link_libraries(pytyliki-topology PRIVATE pytyliki_core)
install(TARGETS pytyliki-benchstats pytyliki-topology RUNTIME DESTINATION bin)
add_executable(pytyliki-qcs src/qcs_cli.c)
target_link_libraries(pytyliki-qcs PRIVATE pytyliki_core)
add_executable(pytyliki-k3 src/k3_cli.c)
target_link_libraries(pytyliki-k3 PRIVATE pytyliki_k3)
install(TARGETS pytyliki-k3 RUNTIME DESTINATION bin)

include(CTest)

# Keep the native function-access CLI and GUI in the canonical root build graph.
add_subdirectory(native/function_access)
if(BUILD_TESTING)
  add_executable(pytyliki-offline-tensor-tests tests/test_offline_tensor.c)
  target_link_libraries(pytyliki-offline-tensor-tests PRIVATE pytyliki_offline_tensor)
  if(MSVC)
    target_compile_options(pytyliki-offline-tensor-tests PRIVATE /W4 /UNDEBUG)
  else()
    target_compile_options(pytyliki-offline-tensor-tests PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -UNDEBUG)
  endif()
  add_test(NAME pytyliki-offline-cpu-tensor COMMAND pytyliki-offline-tensor-tests)

  add_executable(pytyliki-softgpu-tests tests/test_softgpu.c)
  target_link_libraries(pytyliki-softgpu-tests PRIVATE pytyliki_softgpu)
  add_test(NAME pytyliki-softgpu-v1 COMMAND pytyliki-softgpu-tests)

  add_executable(pytyliki-x86-64-mmu-contract-tests
    tests/test_x86_64_mmu_contract.c
  )
  target_link_libraries(pytyliki-x86-64-mmu-contract-tests PRIVATE
    pytyliki_x86_64_mmu_contract
  )
  add_test(NAME x86-64-mmu-contract-v1 COMMAND pytyliki-x86-64-mmu-contract-tests)

  add_executable(pytyliki-project-path-policy-tests tests/test_project_path_policy.c)
  target_link_libraries(pytyliki-project-path-policy-tests PRIVATE pytyliki_project_path_policy)
  add_test(NAME native-project-path-policy-v1 COMMAND pytyliki-project-path-policy-tests)

  add_executable(pytyliki-x86-64-mmu-tests tests/test_x86_64_mmu_contract.c)
  target_link_libraries(pytyliki-x86-64-mmu-tests PRIVATE pytyliki_x86_64_mmu_contract)
  target_compile_features(pytyliki-x86-64-mmu-tests PRIVATE c_std_11)
  if(MSVC)
    target_compile_options(pytyliki-x86-64-mmu-tests PRIVATE /W4 /WX /UNDEBUG)
  else()
    target_compile_options(pytyliki-x86-64-mmu-tests PRIVATE
      -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -UNDEBUG
    )
  endif()
  add_test(NAME x86-64-mmu-contract-v1 COMMAND pytyliki-x86-64-mmu-tests)

  add_executable(pytyliki-audio-render-profile-tests tests/test_audio_render_profile.c)
  target_link_libraries(pytyliki-audio-render-profile-tests PRIVATE pytyliki_core)
  add_test(NAME audio-render-profile-v1 COMMAND pytyliki-audio-render-profile-tests)

  add_executable(pytyliki-processor-thread-recovery-tests
    tests/test_processor_thread_recovery.c)
  target_link_libraries(pytyliki-processor-thread-recovery-tests PRIVATE pytyliki_core)
  add_test(NAME processor-thread-recovery-tests
    COMMAND pytyliki-processor-thread-recovery-tests)

  add_executable(pytyliki-vhs-language-host-tests tests/test_vhs_language_host.c)
  target_link_libraries(pytyliki-vhs-language-host-tests PRIVATE pytyliki_vhs_language_host)
  add_test(NAME vhs-language-host-v1-tests COMMAND pytyliki-vhs-language-host-tests)

  add_executable(pytyliki-vhs-runtime-mesh-tests tests/test_vhs_runtime_mesh.c)
  target_link_libraries(pytyliki-vhs-runtime-mesh-tests PRIVATE pytyliki_vhs_language_host)
  add_test(NAME vhs-runtime-mesh-v1-tests COMMAND pytyliki-vhs-runtime-mesh-tests)

  add_executable(pytyliki-vhs-ir-tests tests/test_vhs_ir_verify.c)
  target_link_libraries(pytyliki-vhs-ir-tests PRIVATE pytyliki_vhs_ir)
  add_test(NAME vhs-ir-v1-tests COMMAND pytyliki-vhs-ir-tests)
  add_executable(pytyliki-locale-tag-tests tests/test_locale_tag.c)
  target_link_libraries(pytyliki-locale-tag-tests PRIVATE pytyliki_locale_tag)
  add_test(NAME native-locale-tag-v1-tests COMMAND pytyliki-locale-tag-tests)


  find_package(Python3 QUIET COMPONENTS Interpreter)
  if(Python3_Interpreter_FOUND)
    add_test(NAME pytyliki-200-requirement-traceability-v1
      COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_pytyliki_200_requirement_traceability.py)
    add_test(NAME systems-language-matrix-unique-validation COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/systems_languages.py --verify)
    add_test(NAME plugin-federation-contract COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/validate_plugin_federation.py)
    add_test(NAME pytyre-reciprocal-contract COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_pytyre_contract.py)
    add_test(NAME native-control-center-adapter-v1 COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_control_center.py)
    add_test(NAME report-envelope-tests COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_report_envelope.py)
  add_test(NAME processor-profile-json COMMAND pytyliki --profile --json)
  set_tests_properties(processor-profile-json PROPERTIES
    PASS_REGULAR_EXPRESSION "pytyliki.report.v1")
  add_test(NAME processor-suite-repeat-json COMMAND pytyliki --suite --repeat 3 --json)
  set_tests_properties(processor-suite-repeat-json PROPERTIES
    PASS_REGULAR_EXPRESSION "\"measured_runs\":2")

  endif()
pytyliki_add_native_test("pytyliki-processor-evidence-tests" "processor-platform-evidence-tests" "tests/test_processor_evidence.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-sasv-tests" "sasv-research-sample-tests" "tests/test_sasv_evaluator.c" LINK_LIBRARIES "pytyliki_sasv")
pytyliki_add_native_test("pytyliki-preservation-tests" "preservation-manifest-v1-tests" "tests/test_preservation_manifest.c" LINK_LIBRARIES "pytyliki_preservation")
pytyliki_add_native_test("pytyliki-sha256-tests" "sha256-known-vector-tests" "tests/test_sha256.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-ptfr-evidence-link-tests" "ptfr-evidence-link-tests" "tests/test_ptfr_evidence_link.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-theory-evidence-tests" "kaskad-read-only-theory-snapshot-v1" "tests/test_theory_evidence.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-interop-tests" "interop-abi-tests" "tests/test_interop.c" LINK_LIBRARIES "pytyliki_ffi")
pytyliki_add_native_test("pytyliki-diagnostics-abi-tests" "diagnostics-abi-v1-tests" "tests/test_diagnostics_abi.c" LINK_LIBRARIES "pytyliki_ffi")
pytyliki_add_native_test("pytyliki-layout-contract-tests" "kremniy-layout-contract-v1-tests" "tests/test_layout_contract.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-kremniy-frontend-tests" "kremniy-frontend-v1-tests" "tests/test_kremniy_frontend.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-kremniy-elf64-tests" "kremniy-elf64-writer-v1-tests" "tests/test_kremniy_elf64.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-self-product-tests" "self-product-matrix-tests" "tests/test_self_product.c" LINK_LIBRARIES "pytyliki_self_product")
pytyliki_add_native_test("pytyliki-architecture-atlas-tests" "architecture-atlas-tests" "tests/test_architecture_atlas.c" LINK_LIBRARIES "pytyliki_architecture_atlas")
  add_test(NAME architecture-atlas-cli-smoke COMMAND pytyliki --architectures)
  set_tests_properties(architecture-atlas-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "Architecture systems atlas")
pytyliki_add_native_test("pytyliki-metric-tests" "metric-geometry-tests" "tests/test_metric_geometry.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-research-math-tests" "mathematical-research-kernels" "tests/test_research_math.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-budget-tests" "budget-planner-tests" "tests/test_budget.c" LINK_LIBRARIES "pytyliki_budget" "pytyliki_json_output")
  add_test(NAME budget-planner-cli-smoke COMMAND pytyliki --budget --budget-scenario coffee)
  set_tests_properties(budget-planner-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "460 грн")
pytyliki_add_native_test("pytyliki-atomic-quantum-tests" "atomic-quantum-133-tests" "tests/test_atomic_quantum.c" LINK_LIBRARIES "pytyliki_atomic_quantum")
pytyliki_add_native_test("pytyliki-compute-ops-tests" "compute-ops-tests" "tests/test_compute_ops.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-neuro-suite-tests" "neuro-framework-suite-tests" "tests/test_neuro_suite.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME metric-lab-cli-smoke COMMAND pytyliki-metrics --demo)
  add_test(NAME metric-registry-list-smoke COMMAND pytyliki-metrics --list)
  set_tests_properties(metric-registry-list-smoke PROPERTIES PASS_REGULAR_EXPRESSION "vector.dot")
  add_test(NAME metric-registry-search-smoke COMMAND pytyliki-metrics --search variance)
  set_tests_properties(metric-registry-search-smoke PROPERTIES PASS_REGULAR_EXPRESSION "statistics.mean_variance")
pytyliki_add_native_test("pytyliki-snapshot-store-tests" "durable-snapshot-recovery" "tests/test_snapshot_store.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-backend-runtime-tests" "backend-runtime-cooperative-v1-tests" "tests/test_backend_runtime.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-memory-tests" "memory-view-arena-pool-tests" "tests/test_memory.c" LINK_LIBRARIES "pytyliki_memory")
pytyliki_add_native_test("pytyliki-k3-tests" "kaskad-k3-bounded-native-tests" "tests/test_k3.c" LINK_LIBRARIES "pytyliki_k3")
  add_test(NAME kaskad-k3-cli-parse COMMAND pytyliki-k3 parse 50k0k)
  set_tests_properties(kaskad-k3-cli-parse PROPERTIES PASS_REGULAR_EXPRESSION "word.*50k0k")
  add_test(NAME kaskad-k3-cli-add COMMAND pytyliki-k3 add 999k999 1)
  set_tests_properties(kaskad-k3-cli-add PROPERTIES PASS_REGULAR_EXPRESSION "word.*1k0k")
  add_test(NAME kaskad-k3-cli-multiply COMMAND pytyliki-k3 mul 50k0k 25)
  set_tests_properties(kaskad-k3-cli-multiply PROPERTIES PASS_REGULAR_EXPRESSION "word.*1k250k0k")
pytyliki_add_native_test("pytyliki-division-tests" "division-engine-tests" "tests/test_division.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME division-cli-smoke COMMAND pytyliki --divide -17 5)
  set_tests_properties(division-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "quotient=-4")
  add_test(NAME partition-cli-smoke COMMAND pytyliki --partition 10 3)
  set_tests_properties(partition-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "recommended-workers=3")
  add_test(NAME partition-stats-cli-smoke COMMAND pytyliki --partition 10 3 1 --partition-stats --alignment 4 --serial-fraction 0.25)
  set_tests_properties(partition-stats-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "amdahl-speedup-bound=2.000000")
pytyliki_add_native_test("pytyliki-error-registry-tests" "error-registry-tests" "tests/test_errors.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME error-explain-cli COMMAND pytyliki --explain PYT-E0107)
  set_tests_properties(error-explain-cli PROPERTIES PASS_REGULAR_EXPRESSION "Low-pass cutoff")
  add_test(NAME error-explain-unknown-cli COMMAND pytyliki --explain PYT-E9999)
  set_tests_properties(error-explain-unknown-cli PROPERTIES WILL_FAIL TRUE)
pytyliki_add_native_test("pytyliki-benchmark-stats-tests" "benchmark-statistics-tests" "tests/test_benchmark_stats.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME benchmark-statistics-cli-smoke COMMAND pytyliki-benchstats 1,2,3,4,5,100)
  set_tests_properties(benchmark-statistics-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.benchmark-statistics.v1")
pytyliki_add_native_test("pytyliki-godra-tests" "godra-c11-conformance" "tests/test_godra.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-tests" "core-tests" "tests/test_core.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-concat-tests" "concat-buffer-tests" "tests/test_concat.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-improvement-tests" "improvement-engine-tests" "tests/test_improvement.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-hw-rule-tests" "hardware-rule-tests" "tests/test_hw_rules.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-governance-tests" "consent-governance-tests" "tests/test_governance.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-foundation-tests" "engineering-foundation-tests" "tests/test_engineering_foundations.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-evolution-tests" "evolution-tests" "tests/test_evolution.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-hmga-v3-tests" "hmga-v3-matrix-tests" "tests/test_hmga_v3.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-apsia-tests" "apsia-routing-tests" "tests/test_apsia.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-syntax-pie-tests" "syntax-pie-tests" "tests/test_syntax_pie.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-berry-core-tests" "berry-core-tests" "tests/test_berry_core.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-mtte-tests" "mtte-tests" "tests/test_mtte.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-system-enhancement-tests" "system-enhancement-registry-tests" "tests/test_ironclad_systems.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-processor-ide-tests" "processor-ide-session-tests" "tests/test_processor_ide.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME system-enhancement-cli-smoke COMMAND pytyliki --systems)
  set_tests_properties(system-enhancement-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "Twenty-system engineering contract catalogue")
pytyliki_add_native_test("pytyliki-forge66-tests" "forge66-tests" "tests/test_forge66.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-cpu-suite-tests" "cpu-suite-tests" "tests/test_cpu_suite.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME e2k-profile-cli-smoke COMMAND pytyliki --e2k-profile)
  set_tests_properties(e2k-profile-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "AETHER-ANAS native backend: not implemented")
pytyliki_add_native_test("pytyliki-trimatrix-tests" "trimatrix-autoforge-tests" "tests/test_trimatrix_autoforge.c" LINK_LIBRARIES "pytyliki_core")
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
pytyliki_add_native_test("pytyliki-processor-silicon-tests" "processor-silicon-tests" "tests/test_processor_silicon.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-embedded-tests" "embedded-c-core-tests" "tests/test_embedded.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME embedded-silicon-cli-smoke COMMAND pytyliki --embedded silicon)
  set_tests_properties(embedded-silicon-cli-smoke PROPERTIES
    PASS_REGULAR_EXPRESSION "Native/JIT execution: disabled")
pytyliki_add_native_test("pytyliki-embedded-kernel-tests" "embedded-kernel-control-model-tests" "tests/test_embedded_kernel.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-virtual-programmer-tests" "embedded-virtual-programmer-tests" "tests/test_virtual_programmer.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-low-level-contract-tests" "low-level-hardware-contract-tests" "tests/test_low_level_contract.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-abi-layout-tests" "abi-layout-v1-tests" "tests/test_abi_layout.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-native-frameworks-tests" "native-hardware-frameworks-v1-tests" "tests/test_native_frameworks.c" LINK_LIBRARIES "pytyliki_core")

  add_executable(pytyliki-flow-contract-tests tests/test_flow_contract.c)
  target_link_libraries(pytyliki-flow-contract-tests PRIVATE pytyliki_core)
pytyliki_add_native_test("pytyliki-pulse-contract-tests" "pulse-plan-contract-v1-tests" "tests/test_pulse_contract.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-linguistic-system-tests" "linguistic-system-contract-v1-tests" "tests/test_linguistic_system.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-project-quality-tests" "native-project-quality-v1-tests" "tests/test_project_quality.c" LINK_LIBRARIES "pytyliki_core")

  add_test(NAME reaper-flow-contract-v1-tests COMMAND pytyliki-flow-contract-tests)
pytyliki_add_native_test("pytyliki-pfl-dependency-tests" "pfl-dependency-core-v1-tests" "tests/test_pfl_dependency.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-systems-accel-tests" "systems-accel-tests" "tests/test_systems_accel.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME systems-lab-cli-smoke COMMAND pytyliki --systems-lab)
  set_tests_properties(systems-lab-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "33-function blockchain and processor systems lab")
pytyliki_add_native_test("pytyliki-trace-tests" "measurement-trace-tests" "tests/test_trace.c" LINK_LIBRARIES "pytyliki_trace")
pytyliki_add_native_test("pytyliki-trace-ledger-tests" "trace-ledger-v1" "tests/test_trace_ledger.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-qcs-tests" "qcs-native-frontend-tests" "tests/test_qcs.c" LINK_LIBRARIES "pytyliki_qcs")
  add_test(NAME qcs-cli-smoke COMMAND pytyliki-qcs check ${CMAKE_CURRENT_SOURCE_DIR}/examples/qcs_irq.qcs)
  set_tests_properties(qcs-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "QCS valid")
pytyliki_add_native_test("pytyliki-hardware-syntax-tests" "hardware-syntax-catalog-tests" "tests/test_hardware_syntax.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME hardware-syntax-catalog-json COMMAND pytyliki-hw-syntax --catalog --json)
  set_tests_properties(hardware-syntax-catalog-json PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.hardware-construct-ast.v1")
  add_test(NAME hardware-syntax-physical-model-example COMMAND pytyliki-hw-syntax --check ${CMAKE_CURRENT_SOURCE_DIR}/examples/hardware-constructs/21_physical_model.syntax)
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
    add_test(NAME processor-domain-example-${example}
      COMMAND pytyliki-hw-syntax --check ${CMAKE_CURRENT_SOURCE_DIR}/examples/processor-domain/${example}.syntax)
  endforeach()
pytyliki_add_native_test("pytyliki-system-array-tests" "system-array-syntax-tests" "tests/test_system_array.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME system-array-cli-normalize COMMAND pytyliki-system-array --normalize system_array)
  set_tests_properties(system-array-cli-normalize PROPERTIES PASS_REGULAR_EXPRESSION "system")
  add_test(NAME system-array-cli-json COMMAND pytyliki-system-array --json "system_array")
  set_tests_properties(system-array-cli-json PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.system-array-ast.v2")
pytyliki_add_native_test("pytyliki-processor-fabric-tests" "processor-fabric-inventory-and-planner" "tests/test_processor_fabric.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME processor-fabric-catalogue-cli COMMAND pytyliki-fabric --catalogues-json)
  set_tests_properties(processor-fabric-catalogue-cli PROPERTIES PASS_REGULAR_EXPRESSION "processor-fabric-catalogues.v1.*hardware_access_performed.*false")

  add_executable(pytyliki-processor-topology-tests tests/test_processor_topology.c)
  target_link_libraries(pytyliki-processor-topology-tests PRIVATE pytyliki_core)
  add_test(NAME processor-topology-read-only-collector COMMAND pytyliki-processor-topology-tests)

  add_test(NAME processor-topology-cli-json COMMAND pytyliki-topology --json)
  set_tests_properties(processor-topology-cli-json PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.processor-topology-evidence.v2.*hardware_access_performed.*false")
pytyliki_add_native_test("pytyliki-processor-placement-tests" "processor-placement-v2-deterministic-cost" "tests/test_processor_placement.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-hardware-resource-tests" "typed-hardware-resource-ownership" "tests/test_hardware_resource.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-system-sigil-tests" "system-sigil-registry-tests" "tests/test_system_sigil.c" LINK_LIBRARIES "pytyliki_core")
  add_test(NAME system-sigil-catalog COMMAND pytyliki-system-sigil --catalog-json)
  set_tests_properties(system-sigil-catalog PROPERTIES PASS_REGULAR_EXPRESSION "logic.equal_with_validity.*operator_execution_performed.*false")
  add_test(NAME system-sigil-cli-ast COMMAND pytyliki-system-sigil --ast-json "systemArray ^>==!")
  set_tests_properties(system-sigil-cli-ast PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.system-sigil-ast.v1.*hardware_access_performed.*false")

  add_test(NAME hardware-construct-syntax-tests COMMAND pytyliki-hardware-syntax-tests)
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
pytyliki_add_native_test("pytyliki-three-medium-tests" "three-medium-compute-contract-tests" "tests/test_three_medium.c" LINK_LIBRARIES "pytyliki_core")
endif()


if(BUILD_TESTING)
pytyliki_add_native_test("pytyliki-runtime-transaction-tests" "runtime-transaction-contract-tests" "tests/test_runtime_transaction.c" LINK_LIBRARIES "pytyliki_core")
endif()


# Each public-API example is built and run by CTest on Linux and Windows.
if(BUILD_TESTING)
pytyliki_add_native_test("pytyliki-example-processor-profile" "example-processor-profile" "examples/01_processor_profile.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-example-memory-arena" "example-memory-arena" "examples/02_memory_arena.c" LINK_LIBRARIES "pytyliki_memory")
pytyliki_add_native_test("pytyliki-example-metric-geometry" "example-metric-geometry" "examples/03_metric_geometry.c" LINK_LIBRARIES "pytyliki_core")
pytyliki_add_native_test("pytyliki-example-benchmark-stats" "example-benchmark-stats" "examples/04_benchmark_stats.c" LINK_LIBRARIES "pytyliki_core")

endif()


# Pytyliki Core v1 source-check slice for Duck system foundations.
if(BUILD_TESTING)
  if(MSVC)
    target_compile_options(pytyliki-source-check PRIVATE /W4 /WX)
  else()
    target_compile_options(pytyliki-source-check PRIVATE
      -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror
    )
  endif()

  add_test(
    NAME duck-system-foundation-source-check
    COMMAND pytyliki-source-check
      ${CMAKE_CURRENT_SOURCE_DIR}/examples/function-first/duck_system_foundation.ptl
  )
  set_tests_properties(duck-system-foundation-source-check PROPERTIES
    PASS_REGULAR_EXPRESSION "verified functions=16"
  )

  add_test(
    NAME duck-system-foundation-rejects-missing-io-effect
    COMMAND pytyliki-source-check
      ${CMAKE_CURRENT_SOURCE_DIR}/conformance/function-first/v1/invalid/missing-io-effect.ptl
  )
  set_tests_properties(duck-system-foundation-rejects-missing-io-effect PROPERTIES
    WILL_FAIL TRUE
  )
endif()


if(BUILD_TESTING)
  add_executable(pytyliki-native-extension-tests tests/test_native_extension.c)
  target_link_libraries(pytyliki-native-extension-tests PRIVATE pytyliki_native_extension)

  if(TARGET reaper_native_module)
    add_library(pytyliki-test-native-probe SHARED tests/native_probe_fixture.c)
    target_include_directories(pytyliki-test-native-probe PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_compile_definitions(pytyliki-native-extension-tests PRIVATE PYTYLIKI_TEST_WITH_REAPER=1)
    target_link_libraries(pytyliki-native-extension-tests PRIVATE reaper_sha256)
    add_dependencies(pytyliki-native-extension-tests pytyliki-test-native-probe)
    add_test(
      NAME pytyliki-native-dll-probe-v1
      COMMAND pytyliki-native-extension-tests "$<TARGET_FILE:pytyliki-test-native-probe>"
    )
  else()
    add_test(
      NAME pytyliki-native-dll-standalone-mode
      COMMAND pytyliki-native-extension-tests
    )
  endif()
endif()

# Read-only admission provider for Duck system-tool contracts.
add_library(pytyliki_duck_tool_provider STATIC src/duck_tool_provider.c)
target_include_directories(pytyliki_duck_tool_provider
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src
)
set_target_properties(pytyliki_duck_tool_provider PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
if(MSVC)
    target_compile_options(pytyliki_duck_tool_provider PRIVATE /W4 /sdl)
else()
    target_compile_options(pytyliki_duck_tool_provider PRIVATE
        -Wall -Wextra -Wpedantic -Wconversion -Wshadow
    )
endif()
install(TARGETS pytyliki_duck_tool_provider ARCHIVE DESTINATION lib)
install(FILES src/duck_tool_provider.h DESTINATION include/pytyliki)

if(BUILD_TESTING)
pytyliki_add_native_test("pytyliki-duck-tool-provider-tests" "duck-tool-provider-admission" "tests/test_duck_tool_provider.c" LINK_LIBRARIES "pytyliki_duck_tool_provider")
    add_test(
        NAME duck-system-primitives-source-check
        COMMAND pytyliki-source-check
            ${CMAKE_CURRENT_SOURCE_DIR}/examples/function-first/duck_system_primitives.ptl
    )
    set_tests_properties(duck-system-primitives-source-check PROPERTIES
        PASS_REGULAR_EXPRESSION "verified functions=8"
    )
endif()

# Optional Zig implementation for the checked arithmetic kernel.
# Default C11 behavior remains unchanged unless the option is explicitly enabled.
option(PYTYLIKI_ENABLE_ZIG_NATIVE_ABI "Use the opt-in Zig checked-division adapter in the native partitioning core" OFF)
set(PYTYLIKI_ZIG_TARGET "" CACHE STRING "Zig target triple matching the active CMake toolchain (optional)")
if(PYTYLIKI_ENABLE_ZIG_NATIVE_ABI)
    find_program(PYTYLIKI_ZIG_EXECUTABLE NAMES zig)
    if(NOT PYTYLIKI_ZIG_EXECUTABLE)
        message(FATAL_ERROR "PYTYLIKI_ENABLE_ZIG_NATIVE_ABI requires Zig 0.17.1 or newer on PATH")
    endif()
    if(CMAKE_CROSSCOMPILING AND PYTYLIKI_ZIG_TARGET STREQUAL "")
        message(FATAL_ERROR "Set PYTYLIKI_ZIG_TARGET when enabling Zig for a cross-compiled build")
    endif()
    set(PYTYLIKI_ZIG_PREFIX "${CMAKE_CURRENT_BINARY_DIR}/zig-native")
    if(WIN32)
        set(PYTYLIKI_ZIG_ARCHIVE "${PYTYLIKI_ZIG_PREFIX}/lib/ivhs_pytyliki_zig.lib")
    else()
        set(PYTYLIKI_ZIG_ARCHIVE "${PYTYLIKI_ZIG_PREFIX}/lib/libivhs_pytyliki_zig.a")
    endif()
    set(PYTYLIKI_ZIG_BUILD_ARGUMENTS --prefix "${PYTYLIKI_ZIG_PREFIX}")
    if(NOT PYTYLIKI_ZIG_TARGET STREQUAL "")
        list(APPEND PYTYLIKI_ZIG_BUILD_ARGUMENTS "-Dtarget=${PYTYLIKI_ZIG_TARGET}")
    endif()
    add_custom_command(
        OUTPUT "${PYTYLIKI_ZIG_ARCHIVE}"
        COMMAND "${PYTYLIKI_ZIG_EXECUTABLE}" fmt --check build.zig src/root.zig
        COMMAND "${PYTYLIKI_ZIG_EXECUTABLE}" build test --summary all
        COMMAND "${PYTYLIKI_ZIG_EXECUTABLE}" build ${PYTYLIKI_ZIG_BUILD_ARGUMENTS} --summary all
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/zig"
        DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/zig/build.zig"
            "${CMAKE_CURRENT_SOURCE_DIR}/zig/src/root.zig"
        VERBATIM
    )
    add_custom_target(pytyliki_zig_native_abi_build DEPENDS "${PYTYLIKI_ZIG_ARCHIVE}")
    add_library(pytyliki_zig_native_abi STATIC IMPORTED GLOBAL)
    set_target_properties(pytyliki_zig_native_abi PROPERTIES
        IMPORTED_LOCATION "${PYTYLIKI_ZIG_ARCHIVE}"
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/zig/include"
    )
    add_dependencies(pytyliki_division pytyliki_zig_native_abi_build)
    target_include_directories(pytyliki_division PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/zig/include")
    target_compile_definitions(pytyliki_division PRIVATE PYTYLIKI_USE_ZIG_NATIVE_ABI=1)
    target_link_libraries(pytyliki_division PUBLIC pytyliki_zig_native_abi)
    if(BUILD_TESTING)
        add_executable(pytyliki-zig-abi-tests zig/tests/c_abi_smoke.c)
        target_include_directories(pytyliki-zig-abi-tests PRIVATE src zig/include)
        target_link_libraries(pytyliki-zig-abi-tests PRIVATE pytyliki_division)
        add_dependencies(pytyliki-zig-abi-tests pytyliki_zig_native_abi_build)
        add_test(NAME pytyliki-zig-c-abi COMMAND pytyliki-zig-abi-tests)
    endif()
endif()
