cmake_minimum_required(VERSION 3.16)
project(Pytyliki VERSION 0.7.0 LANGUAGES C)

find_package(Threads REQUIRED)

option(PYTYLIKI_ENABLE_ASSEMBLY
  "Build the supported architecture-specific Assembly implementation units" ON)
option(PYTYLIKI_REQUIRE_ASSEMBLY
  "Fail configuration unless this target has a linked Assembly implementation" OFF)

set(PYTYLIKI_ASM_AVAILABLE OFF)
set(PYTYLIKI_ASM_TARGET_SELECTED OFF)
if(PYTYLIKI_ENABLE_ASSEMBLY)
  if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8)
    enable_language(ASM_MASM)
    set(PYTYLIKI_ASM_AVAILABLE ON)
  elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    include(CheckLanguage)
    check_language(ASM)
    if(CMAKE_ASM_COMPILER)
      enable_language(ASM)
      set(PYTYLIKI_ASM_AVAILABLE ON)
    endif()
  endif()
endif()

option(PYTYLIKI_ENABLE_ASSEMBLY
  "Build the supported architecture-specific Assembly implementation units" ON)
option(PYTYLIKI_REQUIRE_ASSEMBLY
  "Fail configuration unless this target has a linked Assembly implementation" OFF)

set(PYTYLIKI_ASM_AVAILABLE OFF)
set(PYTYLIKI_ASM_TARGET_SELECTED OFF)
if(PYTYLIKI_ENABLE_ASSEMBLY)
  if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8)
    enable_language(ASM_MASM)
    set(PYTYLIKI_ASM_AVAILABLE ON)
  elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    include(CheckLanguage)
    check_language(ASM)
    if(CMAKE_ASM_COMPILER)
      enable_language(ASM)
      set(PYTYLIKI_ASM_AVAILABLE ON)
    endif()
  endif()
endif()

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

option(PYTYLIKI_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang)" OFF)
option(PYTYLIKI_ENABLE_RUST_EDAC "Build the optional read-only Linux EDAC adapter with Rust" OFF)
option(PYTYLIKI_BUILD_LEGACY_WIN32_GUI "Build the superseded Win32 GUI source (not part of the verified workstation)" OFF)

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

# Opt-in strict C diagnostics. Keep this switch explicit until the existing
# source tree has been verified under the full set on each supported compiler.
option(PYTYLIKI_STRICT_WARNINGS
  "Enable the repository's extended ISO C11 warning policy (GCC/Clang)" OFF)

if(PYTYLIKI_STRICT_WARNINGS)
  if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
      -Werror
      -Wshadow
      -Wconversion
      -Wsign-conversion
      -Wformat=2
      -Wundef
      -Wnull-dereference
      -Wdouble-promotion
    )
  elseif(MSVC)
    add_compile_options(/WX)
  else()
    message(FATAL_ERROR
      "PYTYLIKI_STRICT_WARNINGS is not configured for this C compiler")
  endif()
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
add_subdirectory(modules/physics2d)

add_library(pytyliki_locale_tag STATIC src/locale_tag.c)
target_include_directories(pytyliki_locale_tag PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Portable CPU software device: scalar/SIMD compute, worker dispatch and raster pipeline.
find_package(Threads REQUIRED)
add_library(pytyliki_softgpu STATIC
    src/softgpu.c
    src/softgpu_cpu.c
    src/softgpu_pipeline.c
    src/softgpu_cuda_compat.c
    src/softgpu.h
    src/softgpu_cpu.h
    src/softgpu_pipeline.h
    src/softgpu_cuda_compat.h
)
target_include_directories(pytyliki_softgpu PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pytyliki_softgpu PUBLIC Threads::Threads)
if(UNIX)
  target_link_libraries(pytyliki_softgpu PUBLIC m)
endif()
if(MSVC)
  target_compile_options(pytyliki_softgpu PRIVATE /W4 /sdl)
else()
  target_compile_options(pytyliki_softgpu PRIVATE -Wall -Wextra -Wpedantic)
endif()

# AVX2 code is isolated in a separate translation unit and entered only after
# runtime feature detection. Non-AVX2 processors stay on the baseline path.
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64|i.86)$")
  target_sources(pytyliki_softgpu PRIVATE src/softgpu_simd_avx2.c)
  if(MSVC)
    set_source_files_properties(src/softgpu_simd_avx2.c PROPERTIES COMPILE_OPTIONS "/arch:AVX2")
  endif()
endif()

# Optional native API providers. Their absence never breaks the CPU fallback.
find_package(Vulkan QUIET)
if(Vulkan_FOUND)
  add_library(pytyliki_softgpu_vulkan STATIC src/softgpu_vulkan.c src/softgpu_vulkan.h)
  target_include_directories(pytyliki_softgpu_vulkan PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
  target_link_libraries(pytyliki_softgpu_vulkan PUBLIC Vulkan::Vulkan)
  if(MSVC)
    target_compile_options(pytyliki_softgpu_vulkan PRIVATE /W4 /sdl)
  else()
    target_compile_options(pytyliki_softgpu_vulkan PRIVATE -Wall -Wextra -Wpedantic)
  endif()
  install(TARGETS pytyliki_softgpu_vulkan ARCHIVE DESTINATION lib)
  install(FILES src/softgpu_vulkan.h DESTINATION include/pytyliki)
endif()

if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.17")
  find_package(CUDAToolkit QUIET)
  if(CUDAToolkit_FOUND AND TARGET CUDA::cuda_driver)
    add_library(pytyliki_softgpu_cuda_driver STATIC
      src/softgpu_cuda_driver.c src/softgpu_cuda_driver.h)
    target_include_directories(pytyliki_softgpu_cuda_driver PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(pytyliki_softgpu_cuda_driver PUBLIC CUDA::cuda_driver)
    if(MSVC)
      target_compile_options(pytyliki_softgpu_cuda_driver PRIVATE /W4 /sdl)
    else()
      target_compile_options(pytyliki_softgpu_cuda_driver PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    install(TARGETS pytyliki_softgpu_cuda_driver ARCHIVE DESTINATION lib)
    install(FILES src/softgpu_cuda_driver.h DESTINATION include/pytyliki)
  endif()
endif()

if(WIN32)
  enable_language(CXX)
  set(CMAKE_CXX_STANDARD 17)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)
  add_library(pytyliki_softgpu_d3d12 STATIC src/softgpu_d3d12.cpp src/softgpu_d3d12.h)
  target_include_directories(pytyliki_softgpu_d3d12 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
  target_link_libraries(pytyliki_softgpu_d3d12 PUBLIC d3d12 dxgi)
  if(MSVC)
    target_compile_options(pytyliki_softgpu_d3d12 PRIVATE /W4 /sdl)
  endif()
  install(TARGETS pytyliki_softgpu_d3d12 ARCHIVE DESTINATION lib)
  install(FILES src/softgpu_d3d12.h DESTINATION include/pytyliki)
endif()

# Unified read-only provider probe. Missing SDKs/devices are reported, not fatal.
add_executable(pytyliki-gpu-probe src/softgpu_probe_cli.c)
target_link_libraries(pytyliki-gpu-probe PRIVATE pytyliki_softgpu)
if(TARGET pytyliki_softgpu_vulkan)
  target_link_libraries(pytyliki-gpu-probe PRIVATE pytyliki_softgpu_vulkan)
  target_compile_definitions(pytyliki-gpu-probe PRIVATE PYTYLIKI_HAVE_VULKAN=1)
endif()
if(TARGET pytyliki_softgpu_cuda_driver)
  target_link_libraries(pytyliki-gpu-probe PRIVATE pytyliki_softgpu_cuda_driver)
  target_compile_definitions(pytyliki-gpu-probe PRIVATE PYTYLIKI_HAVE_CUDA_DRIVER=1)
endif()
if(TARGET pytyliki_softgpu_d3d12)
  target_link_libraries(pytyliki-gpu-probe PRIVATE pytyliki_softgpu_d3d12)
  target_compile_definitions(pytyliki-gpu-probe PRIVATE PYTYLIKI_HAVE_D3D12=1)
endif()
install(TARGETS pytyliki-gpu-probe RUNTIME DESTINATION bin)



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
    src/hw_syntax.c
)
target_include_directories(pytyliki_processor_objects PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

pytyliki_add_core_module(pytyliki_compute_objects
    src/compute_ops.c
    src/abi_layout.c
    src/system_sigil.c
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
    src/errors.c
    src/evidence_record.c
    src/file_integrity.c
    src/godra.c
    src/hardware_resource.c
    src/resource_authority.c
    src/hardware_resources.c
    src/hardware_syntax.c
    src/hmga_v3.c
    src/kremniy_elf64.c
    src/kremniy_x86_64.c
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

# Assembly leaf operations are selected by the configured target triple.
# Their only public boundary is the checked processor_arch C interface.
if(PYTYLIKI_ENABLE_ASSEMBLY AND PYTYLIKI_ASM_AVAILABLE)
  string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" _pytyliki_processor)
  if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND
     _pytyliki_processor MATCHES "^(amd64|x86_64|x64)$")
    target_sources(pytyliki_native_contract_objects PRIVATE
      src/arch/x86_64/ptfr_cpu_relax.asm
      src/asm/ptfr_cpuid_x86_64.asm
    )
    target_compile_definitions(pytyliki_native_contract_objects PRIVATE
      PYTYLIKI_HAVE_ASM_CPU_RELAX=1
      PYTYLIKI_HAVE_ASM_CPUID=1
    )
    set(PYTYLIKI_ASM_TARGET_SELECTED ON)
  elseif(UNIX AND NOT APPLE AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND
         _pytyliki_processor MATCHES "^(x86_64|amd64|x64)$" AND
         CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_sources(pytyliki_native_contract_objects PRIVATE
      src/arch/x86_64/ptfr_cpu_relax.S
      src/asm/ptfr_cpuid_x86_64.S
    )
    target_compile_definitions(pytyliki_native_contract_objects PRIVATE
      PYTYLIKI_HAVE_ASM_CPU_RELAX=1
      PYTYLIKI_HAVE_ASM_CPUID=1
    )
    set(PYTYLIKI_ASM_TARGET_SELECTED ON)
  elseif(_pytyliki_processor MATCHES "^(aarch64|arm64)$" AND
         CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_sources(pytyliki_native_contract_objects PRIVATE
      src/arch/aarch64/ptfr_cpu_relax.S
    )
    target_compile_definitions(pytyliki_native_contract_objects PRIVATE
      PYTYLIKI_HAVE_ASM_CPU_RELAX=1
    )
    set(PYTYLIKI_ASM_TARGET_SELECTED ON)
  elseif(_pytyliki_processor MATCHES "^(armv7e-m|armv7m|thumbv7em)$" AND
         CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_sources(pytyliki_native_contract_objects PRIVATE
      src/arch/armv7m/ptfr_cpu_relax.S
    )
    target_compile_definitions(pytyliki_native_contract_objects PRIVATE
      PYTYLIKI_HAVE_ASM_CPU_RELAX=1
    )
    set(PYTYLIKI_ASM_TARGET_SELECTED ON)
  elseif(_pytyliki_processor MATCHES "^(riscv64|rv64)$" AND
         CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_sources(pytyliki_native_contract_objects PRIVATE
      src/arch/riscv64/ptfr_cpu_relax.S
    )
    target_compile_definitions(pytyliki_native_contract_objects PRIVATE
      PYTYLIKI_HAVE_ASM_CPU_RELAX=1
    )
    set(PYTYLIKI_ASM_TARGET_SELECTED ON)
  endif()
endif()

if(PYTYLIKI_REQUIRE_ASSEMBLY AND NOT PYTYLIKI_ASM_TARGET_SELECTED)
  message(FATAL_ERROR
    "PYTYLIKI_REQUIRE_ASSEMBLY is ON, but no supported Assembly target was selected")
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

# Freestanding-friendly x86-64 MMU arithmetic and PTE contract.
add_library(pytyliki_x86_64_mmu_contract STATIC
    src/x86_64_mmu_contract.c
    src/x86_64_mmu_contract.h
)
target_include_directories(pytyliki_x86_64_mmu_contract PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
set_target_properties(pytyliki_x86_64_mmu_contract PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
set_target_properties(pytyliki_x86_64_mmu_contract PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
if(MSVC)
  target_compile_options(pytyliki_x86_64_mmu_contract PRIVATE /W4 /sdl)
else()
  target_compile_options(pytyliki_x86_64_mmu_contract PRIVATE
    -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror
    -ffreestanding -fno-builtin
  )
endif()

add_library(pytyliki_architecture_atlas STATIC src/architecture_atlas.c)
target_include_directories(pytyliki_architecture_atlas PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(pytyliki_vhs_language_host STATIC
    src/vhs_language_host.c
    src/vhs_language_host.h
    src/vhs_runtime_mesh.c
    src/vhs_runtime_mesh.h
)
target_include_directories(pytyliki_vhs_language_host PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pytyliki_vhs_language_host PUBLIC Threads::Threads)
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

# The bounded Pytyliki Core v1 frontend is part of the standard build.
# It checks source and effects; it does not generate or execute machine code.
add_library(pytyliki_source_frontend STATIC src/pytyliki_source.c)
target_include_directories(pytyliki_source_frontend PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(pytyliki-source-check tools/pytyliki_source_check.c)
target_link_libraries(pytyliki-source-check PRIVATE pytyliki_source_frontend)

set_target_properties(
  pytyliki_division pytyliki_locale_tag pytyliki_k3
  pytyliki_qcs pytyliki_atomic_quantum pytyliki_trace
  pytyliki_budget pytyliki_self_product pytyliki_x86_64_mmu_contract
  pytyliki_architecture_atlas
  pytyliki_vhs_language_host pytyliki_vhs_ir pytyliki_json_output
  pytyliki_project_path_policy pytyliki_source_frontend
  PROPERTIES POSITION_INDEPENDENT_CODE ON
)

# Optional native x86_64 ABI primitive. The source contract is shared while
# NASM emits the target-specific ELF64 or Win64 COFF object format.
if(PYTYLIKI_ENABLE_X86_64_NASM AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND
   CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
  set(_pytyliki_nasm_object_format "")
  if(WIN32)
    set(_pytyliki_nasm_object_format "win64")
  elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(_pytyliki_nasm_object_format "elf64")
  endif()
  if(NOT _pytyliki_nasm_object_format STREQUAL "")
    find_program(PYTYLIKI_NASM_EXECUTABLE NAMES nasm)
    if(PYTYLIKI_NASM_EXECUTABLE)
      set(CMAKE_ASM_NASM_COMPILER "${PYTYLIKI_NASM_EXECUTABLE}" CACHE FILEPATH "NASM assembler" FORCE)
      set(CMAKE_ASM_NASM_OBJECT_FORMAT "${_pytyliki_nasm_object_format}")
      enable_language(ASM_NASM)
      add_library(pytyliki_asm_x86_64 STATIC src/asm/x86_64/checked_add.asm)
      target_include_directories(pytyliki_asm_x86_64 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/asm/x86_64)
      if(WIN32)
        target_compile_options(pytyliki_asm_x86_64 PRIVATE "$<$<COMPILE_LANGUAGE:ASM_NASM>:-DABI_WIN64>")
      endif()
    else()
      message(STATUS "NASM not found; optional pytyliki_asm_x86_64 target is disabled")
    endif()
  endif()
endif()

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
target_include_directories(pytyliki_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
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
    pytyliki_spsc_queue
    pytyliki_preservation
    pytyliki_project_path_policy
)
if(WIN32)
  target_link_libraries(pytyliki_core PUBLIC wevtapi)
endif()

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(pytyliki_core PRIVATE -Werror=multichar)
endif()

# Stable C11 ABI for explicitly configured FFI consumers.
set_target_properties(pytyliki_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
add_library(pytyliki_ffi SHARED src/interop.c src/diagnostics_abi.c)
target_link_libraries(pytyliki_ffi PRIVATE pytyliki_core)
target_include_directories(pytyliki_ffi PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(pytyliki_ffi PRIVATE PYTYLIKI_FFI_BUILD)
if(REAPER_SOURCE_DIR)
  target_link_libraries(pytyliki_ffi PRIVATE reaper_ffi)
  target_compile_definitions(pytyliki_ffi PRIVATE PYTYLIKI_WITH_REAPER=1)
endif()
set_target_properties(pytyliki_ffi PROPERTIES VERSION 1.0.0 SOVERSION 1)

# DABI64 backend: source functions are lowered only after the Core v1 parser
# has validated their types/effects; unsupported shapes are rejected.
add_library(pytyliki_dabi64_codegen STATIC src/pytyliki_dabi64_codegen.c)
target_include_directories(pytyliki_dabi64_codegen PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(pytyliki_dabi64_codegen PUBLIC pytyliki_source_frontend pytyliki_core)
set_target_properties(pytyliki_dabi64_codegen PROPERTIES
    C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)

add_executable(pytyliki-dabi64-compile tools/pytyliki_dabi64_compile.c)
target_link_libraries(pytyliki-dabi64-compile PRIVATE pytyliki_dabi64_codegen)

install(TARGETS
    pytyliki_ffi
    pytyliki_softgpu
    pytyliki_core
    pytyliki_spsc_queue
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
    pytyliki_x86_64_mmu_contract
    pytyliki_architecture_atlas
    pytyliki_vhs_language_host
    pytyliki_vhs_ir
    pytyliki_json_output
    pytyliki_project_path_policy
    pytyliki_source_frontend
    pytyliki_dabi64_codegen
    pytyliki-dabi64-compile
    pytyliki-source-check
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
install(FILES src/softgpu.h src/sasv_evaluator.h src/preservation_manifest.h src/interop.h src/embedded.h src/division.h src/qcs.h src/self_product.h src/trace.h src/three_medium.h src/atomic_quantum.h src/budget.h src/backend_runtime.h src/runtime_transaction.h src/snapshot_store.h src/k3.h src/vhs_language_host.h src/vhs_runtime_mesh.h src/vhs_ir_verify.h src/json_output.h src/project_path_policy.h src/theory_evidence.h DESTINATION include/pytyliki)
if(UNIX)
  target_link_libraries(pytyliki_core PUBLIC m)
endif()

target_sources(pytyliki_core PRIVATE src/silicon_runtime.c src/silicon_runtime_integrity.c)

install(FILES src/silicon_runtime.h src/silicon_atomic.h src/portable_atomic.h DESTINATION include/pytyliki)

# Retire the legacy Processor Systems Workstation form. VHS Foundry is a
# separate language-host frontend and remains a supported Windows application.
if(WIN32)
  # The historical src/win_gui.c still consumes a removed DSP interface.
  # The supported desktop UI is desktop/pytyliki_desktop.py over the verified CLI.
  if(PYTYLIKI_BUILD_LEGACY_WIN32_GUI)
    add_executable(pytyliki-gui WIN32 src/win_gui.c)
    target_link_libraries(pytyliki-gui PRIVATE pytyliki_core comdlg32 advapi32)
  endif()
  add_executable(vhs-foundry WIN32 src/vhs_foundry_win32.c)
  target_link_libraries(vhs-foundry PRIVATE pytyliki_vhs_language_host comctl32 comdlg32 userenv advapi32)
  target_compile_definitions(vhs-foundry PRIVATE _WIN32_WINNT=0x0A00 WINVER=0x0A00)
endif()
add_executable(pytyliki src/cli.c)
target_link_libraries(pytyliki PRIVATE pytyliki_core pytyliki_json_output)
install(TARGETS pytyliki RUNTIME DESTINATION bin)
target_sources(pytyliki PRIVATE src/division_cli.c)

# Pytyliki Core source checker and deterministic typed-IR emitter.
add_executable(pytyliki-source src/pytyliki_source_cli.c)
target_link_libraries(pytyliki-source PRIVATE pytyliki_core)
install(TARGETS pytyliki-source RUNTIME DESTINATION bin)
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

# The language frontend and source-check executable are declared once above.
install(FILES src/pytyliki_source.h DESTINATION include/pytyliki)

include(CTest)

# Include the GNU AS/NASM ABI fixture in the root build only when an x86-64
# Assembly backend was actually selected.
if(PYTYLIKI_ASM_TARGET_SELECTED AND UNIX AND NOT APPLE AND
   CMAKE_SIZEOF_VOID_P EQUAL 8 AND
   CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
  add_subdirectory(examples/native-languages)
endif()

if(BUILD_TESTING)
  add_executable(pytyliki-facade-tests tests/test_facade.c)
  target_link_libraries(pytyliki-facade-tests PRIVATE pytyliki_core)
  add_test(NAME pytyliki-facade-contract COMMAND pytyliki-facade-tests)

  add_executable(pytyliki-softgpu-tests tests/test_softgpu.c)
  target_link_libraries(pytyliki-softgpu-tests PRIVATE pytyliki_softgpu)
  add_test(NAME pytyliki-softgpu-v1 COMMAND pytyliki-softgpu-tests)

  add_executable(pytyliki-project-path-policy-tests tests/test_project_path_policy.c)
  target_link_libraries(pytyliki-project-path-policy-tests PRIVATE pytyliki_project_path_policy)
  add_test(NAME native-project-path-policy-v1 COMMAND pytyliki-project-path-policy-tests)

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

  add_executable(pytyliki-hope-you-rise-tests
    src/hope_you_rise_native.c
    tests/test_hope_you_rise_native.c
  )
  target_include_directories(pytyliki-hope-you-rise-tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
  )
  if(UNIX)
    target_link_libraries(pytyliki-hope-you-rise-tests PRIVATE m)
  endif()
  add_test(NAME hope-you-rise-native-contract-v1-tests
    COMMAND pytyliki-hope-you-rise-tests
  )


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
    PASS_REGULAR_EXPRESSION "\"measured_runs\":3")

  endif()
  add_executable(pytyliki-processor-evidence-tests tests/test_processor_evidence.c)
  target_link_libraries(pytyliki-processor-evidence-tests PRIVATE pytyliki_core)
  add_test(NAME processor-platform-evidence-tests COMMAND pytyliki-processor-evidence-tests)

  add_executable(pytyliki-processor-control-tests tests/test_processor_control.c)
  target_include_directories(pytyliki-processor-control-tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
  target_link_libraries(pytyliki-processor-control-tests PRIVATE pytyliki_core)
  set_target_properties(pytyliki-processor-control-tests PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
  )
  add_test(NAME processor-control-plan-v1-tests COMMAND pytyliki-processor-control-tests)

  add_executable(pytyliki-sasv-tests tests/test_sasv_evaluator.c)
  target_link_libraries(pytyliki-sasv-tests PRIVATE pytyliki_sasv)
  add_test(NAME sasv-research-sample-tests COMMAND pytyliki-sasv-tests)

  add_executable(pytyliki-preservation-tests tests/test_preservation_manifest.c)
  target_link_libraries(pytyliki-preservation-tests PRIVATE pytyliki_preservation)
  add_test(NAME preservation-manifest-v1-tests COMMAND pytyliki-preservation-tests)

  add_executable(pytyliki-sha256-tests tests/test_sha256.c)
  target_link_libraries(pytyliki-sha256-tests PRIVATE pytyliki_core)
  add_test(NAME sha256-known-vector-tests COMMAND pytyliki-sha256-tests)

  add_executable(pytyliki-ptfr-evidence-link-tests tests/test_ptfr_evidence_link.c)
  target_link_libraries(pytyliki-ptfr-evidence-link-tests PRIVATE pytyliki_core)
  add_test(NAME ptfr-evidence-link-tests COMMAND pytyliki-ptfr-evidence-link-tests)

  add_executable(pytyliki-theory-evidence-tests tests/test_theory_evidence.c)
  target_link_libraries(pytyliki-theory-evidence-tests PRIVATE pytyliki_core)
  add_test(NAME kaskad-read-only-theory-snapshot-v1 COMMAND pytyliki-theory-evidence-tests)

  add_executable(pytyliki-interop-tests tests/test_interop.c)
  target_link_libraries(pytyliki-interop-tests PRIVATE pytyliki_ffi)
  add_test(NAME interop-abi-tests COMMAND pytyliki-interop-tests)

  add_executable(pytyliki-diagnostics-abi-tests tests/test_diagnostics_abi.c)
  target_link_libraries(pytyliki-diagnostics-abi-tests PRIVATE pytyliki_ffi)
  add_test(NAME diagnostics-abi-v1-tests COMMAND pytyliki-diagnostics-abi-tests)

  add_executable(pytyliki-layout-contract-tests tests/test_layout_contract.c)
  target_link_libraries(pytyliki-layout-contract-tests PRIVATE pytyliki_core)
  add_test(NAME kremniy-layout-contract-v1-tests COMMAND pytyliki-layout-contract-tests)

  add_executable(pytyliki-kremniy-frontend-tests tests/test_kremniy_frontend.c)
  target_link_libraries(pytyliki-kremniy-frontend-tests PRIVATE pytyliki_core)
  add_test(NAME kremniy-frontend-v1-tests COMMAND pytyliki-kremniy-frontend-tests)

  add_executable(pytyliki-kremniy-elf64-tests tests/test_kremniy_elf64.c)
  target_link_libraries(pytyliki-kremniy-elf64-tests PRIVATE pytyliki_core)
  add_test(NAME kremniy-elf64-writer-v1-tests COMMAND pytyliki-kremniy-elf64-tests)

  add_executable(pytyliki-kremniy-x86-64-tests tests/test_kremniy_x86_64.c)
  target_link_libraries(pytyliki-kremniy-x86-64-tests PRIVATE pytyliki_core)
  add_test(NAME kremniy-x86-64-encoder-v1-tests
    COMMAND pytyliki-kremniy-x86-64-tests)


  add_executable(pytyliki-self-product-tests tests/test_self_product.c)
  target_link_libraries(pytyliki-self-product-tests PRIVATE pytyliki_self_product)
  add_test(NAME self-product-matrix-tests COMMAND pytyliki-self-product-tests)

  add_executable(pytyliki-architecture-atlas-tests tests/test_architecture_atlas.c)
  target_link_libraries(pytyliki-architecture-atlas-tests PRIVATE pytyliki_architecture_atlas)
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
  target_link_libraries(pytyliki-budget-tests PRIVATE pytyliki_budget pytyliki_json_output)
  add_test(NAME budget-planner-tests COMMAND pytyliki-budget-tests)
  add_test(NAME budget-planner-cli-smoke COMMAND pytyliki --budget --budget-scenario coffee)
  set_tests_properties(budget-planner-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "460 грн")

  add_executable(pytyliki-atomic-quantum-tests tests/test_atomic_quantum.c)
  target_link_libraries(pytyliki-atomic-quantum-tests PRIVATE pytyliki_atomic_quantum)
  add_test(NAME atomic-quantum-133-tests COMMAND pytyliki-atomic-quantum-tests)

  add_executable(pytyliki-compute-ops-tests tests/test_compute_ops.c)
  target_link_libraries(pytyliki-compute-ops-tests PRIVATE pytyliki_core)
  add_test(NAME compute-ops-tests COMMAND pytyliki-compute-ops-tests)

  add_executable(pytyliki-neuro-suite-tests tests/test_neuro_suite.c)
  target_link_libraries(pytyliki-neuro-suite-tests PRIVATE pytyliki_core)
  add_test(NAME neuro-framework-suite-tests COMMAND pytyliki-neuro-suite-tests)
  add_test(NAME metric-lab-cli-smoke COMMAND pytyliki-metrics --demo)
  add_test(NAME metric-registry-list-smoke COMMAND pytyliki-metrics --list)
  set_tests_properties(metric-registry-list-smoke PROPERTIES PASS_REGULAR_EXPRESSION "vector.dot")
  add_test(NAME metric-registry-search-smoke COMMAND pytyliki-metrics --search variance)
  set_tests_properties(metric-registry-search-smoke PROPERTIES PASS_REGULAR_EXPRESSION "statistics.mean_variance")

  add_executable(pytyliki-snapshot-store-tests tests/test_snapshot_store.c)
  target_link_libraries(pytyliki-snapshot-store-tests PRIVATE pytyliki_core)
  add_test(NAME durable-snapshot-recovery COMMAND pytyliki-snapshot-store-tests)

  add_executable(pytyliki-backend-runtime-tests tests/test_backend_runtime.c)
  target_link_libraries(pytyliki-backend-runtime-tests PRIVATE pytyliki_core)
  add_test(NAME backend-runtime-cooperative-v1-tests COMMAND pytyliki-backend-runtime-tests)

  add_executable(pytyliki-memory-tests tests/test_memory.c)
  target_link_libraries(pytyliki-memory-tests PRIVATE pytyliki_memory)
  add_test(NAME memory-view-arena-pool-tests COMMAND pytyliki-memory-tests)

  add_executable(pytyliki-physics2d-tests tests/test_physics2d.c)
  target_link_libraries(pytyliki-physics2d-tests PRIVATE pytyliki_physics2d)
  add_test(NAME physics2d-aabb-broadphase-v1 COMMAND pytyliki-physics2d-tests)

  add_executable(pytyliki-k3-tests tests/test_k3.c)
  target_link_libraries(pytyliki-k3-tests PRIVATE pytyliki_k3)
  add_test(NAME kaskad-k3-bounded-native-tests COMMAND pytyliki-k3-tests)
  add_test(NAME kaskad-k3-cli-parse COMMAND pytyliki-k3 parse 50k0k)
  set_tests_properties(kaskad-k3-cli-parse PROPERTIES PASS_REGULAR_EXPRESSION "word.*50k0k")
  add_test(NAME kaskad-k3-cli-add COMMAND pytyliki-k3 add 999k999 1)
  set_tests_properties(kaskad-k3-cli-add PROPERTIES PASS_REGULAR_EXPRESSION "word.*1k0k")
  add_test(NAME kaskad-k3-cli-multiply COMMAND pytyliki-k3 mul 50k0k 25)
  set_tests_properties(kaskad-k3-cli-multiply PROPERTIES PASS_REGULAR_EXPRESSION "word.*1k250k0k")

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

  add_executable(pytyliki-godra-tests tests/test_godra.c)
  target_link_libraries(pytyliki-godra-tests PRIVATE pytyliki_core)
  add_test(NAME godra-c11-conformance COMMAND pytyliki-godra-tests)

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

  add_executable(pytyliki-embedded-kernel-tests tests/test_embedded_kernel.c)
  target_link_libraries(pytyliki-embedded-kernel-tests PRIVATE pytyliki_core)
  add_test(NAME embedded-kernel-control-model-tests COMMAND pytyliki-embedded-kernel-tests)

  add_executable(pytyliki-virtual-programmer-tests tests/test_virtual_programmer.c)
  target_link_libraries(pytyliki-virtual-programmer-tests PRIVATE pytyliki_core)
  add_test(NAME embedded-virtual-programmer-tests COMMAND pytyliki-virtual-programmer-tests)

  add_executable(pytyliki-low-level-contract-tests tests/test_low_level_contract.c)
  target_link_libraries(pytyliki-low-level-contract-tests PRIVATE pytyliki_core)
  add_test(NAME low-level-hardware-contract-tests COMMAND pytyliki-low-level-contract-tests)


  add_executable(pytyliki-processor-arch-tests tests/test_processor_arch.c)
  target_link_libraries(pytyliki-processor-arch-tests PRIVATE pytyliki_core)
  add_test(NAME processor-arch-assembly COMMAND pytyliki-processor-arch-tests)

  add_executable(pytyliki-abi-layout-tests tests/test_abi_layout.c)
  target_link_libraries(pytyliki-abi-layout-tests PRIVATE pytyliki_core)
  add_test(NAME abi-layout-v1-tests COMMAND pytyliki-abi-layout-tests)

  add_executable(pytyliki-native-frameworks-tests tests/test_native_frameworks.c)
  target_link_libraries(pytyliki-native-frameworks-tests PRIVATE pytyliki_core)
  add_test(NAME native-hardware-frameworks-v1-tests COMMAND pytyliki-native-frameworks-tests)

  add_executable(pytyliki-flow-contract-tests tests/test_flow_contract.c)
  target_link_libraries(pytyliki-flow-contract-tests PRIVATE pytyliki_core)

  add_executable(pytyliki-pulse-contract-tests tests/test_pulse_contract.c)
  target_link_libraries(pytyliki-pulse-contract-tests PRIVATE pytyliki_core)
  add_test(NAME pulse-plan-contract-v1-tests COMMAND pytyliki-pulse-contract-tests)
  add_executable(pytyliki-linguistic-system-tests tests/test_linguistic_system.c)
  target_link_libraries(pytyliki-linguistic-system-tests PRIVATE pytyliki_core)
  add_test(NAME linguistic-system-contract-v1-tests COMMAND pytyliki-linguistic-system-tests)
  add_executable(pytyliki-project-quality-tests tests/test_project_quality.c)
  target_link_libraries(pytyliki-project-quality-tests PRIVATE pytyliki_core)
  add_test(NAME native-project-quality-v1-tests COMMAND pytyliki-project-quality-tests)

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
  target_link_libraries(pytyliki-trace-tests PRIVATE pytyliki_trace)
  add_test(NAME measurement-trace-tests COMMAND pytyliki-trace-tests)

  add_executable(pytyliki-trace-ledger-tests tests/test_trace_ledger.c)
  target_link_libraries(pytyliki-trace-ledger-tests PRIVATE pytyliki_core)
  add_test(NAME trace-ledger-v1 COMMAND pytyliki-trace-ledger-tests)

  add_executable(pytyliki-qcs-tests tests/test_qcs.c)
  target_link_libraries(pytyliki-qcs-tests PRIVATE pytyliki_qcs)
  add_test(NAME qcs-native-frontend-tests COMMAND pytyliki-qcs-tests)
  add_test(NAME qcs-cli-smoke COMMAND pytyliki-qcs check ${CMAKE_CURRENT_SOURCE_DIR}/examples/qcs_irq.qcs)
  set_tests_properties(qcs-cli-smoke PROPERTIES PASS_REGULAR_EXPRESSION "QCS valid")

  add_executable(pytyliki-hardware-syntax-tests tests/test_hardware_syntax.c)
  target_link_libraries(pytyliki-hardware-syntax-tests PRIVATE pytyliki_core)
  add_test(NAME hardware-syntax-catalog-tests COMMAND pytyliki-hardware-syntax-tests)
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

  add_executable(pytyliki-system-array-tests tests/test_system_array.c)
  target_link_libraries(pytyliki-system-array-tests PRIVATE pytyliki_core)
  add_test(NAME system-array-syntax-tests COMMAND pytyliki-system-array-tests)
  add_test(NAME system-array-cli-normalize COMMAND pytyliki-system-array --normalize system_array)
  set_tests_properties(system-array-cli-normalize PROPERTIES PASS_REGULAR_EXPRESSION "system")
  add_test(NAME system-array-cli-json COMMAND pytyliki-system-array --json "system_array")
  set_tests_properties(system-array-cli-json PROPERTIES PASS_REGULAR_EXPRESSION "pytyliki.system-array-ast.v2")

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

  add_executable(pytyliki-resource-authority-tests tests/test_resource_authority.c)
  target_link_libraries(pytyliki-resource-authority-tests PRIVATE pytyliki_core)
  add_test(NAME typed-resource-authority-leases COMMAND pytyliki-resource-authority-tests)

  add_executable(pytyliki-system-sigil-tests tests/test_system_sigil.c)
  target_link_libraries(pytyliki-system-sigil-tests PRIVATE pytyliki_core)
  add_test(NAME system-sigil-registry-tests COMMAND pytyliki-system-sigil-tests)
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
  target_link_libraries(pytyliki-example-memory-arena PRIVATE pytyliki_memory)
  add_test(NAME example-memory-arena COMMAND pytyliki-example-memory-arena)

  add_executable(pytyliki-example-metric-geometry examples/03_metric_geometry.c)
  target_link_libraries(pytyliki-example-metric-geometry PRIVATE pytyliki_core)
  add_test(NAME example-metric-geometry COMMAND pytyliki-example-metric-geometry)

  add_executable(pytyliki-example-benchmark-stats examples/04_benchmark_stats.c)
  target_link_libraries(pytyliki-example-benchmark-stats PRIVATE pytyliki_core)
  add_test(NAME example-benchmark-stats COMMAND pytyliki-example-benchmark-stats)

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

  # Pytyliki Core v1 system-capability regression and Duck toolkit modules.
  add_executable(pytyliki-source-tests
    src/pytyliki_source.c
    tests/test_pytyliki_source.c
  )
  target_include_directories(pytyliki-source-tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
  )
  if(MSVC)
    target_compile_options(pytyliki-source-tests PRIVATE /W4 /WX)
  else()
    target_compile_options(pytyliki-source-tests PRIVATE
      -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror
    )
  endif()
  add_test(NAME pytyliki-source-function-frontend-v1
    COMMAND pytyliki-source-tests)

  set(PYTYLIKI_DUCK_SYSKIT_MODULES
    system_observability
    system_storage_runtime
    system_events_security
  )
  foreach(module IN LISTS PYTYLIKI_DUCK_SYSKIT_MODULES)
    add_test(
      NAME duck-syskit-${module}-type-effect-check
      COMMAND pytyliki-source-check
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/function-first/duck_syskit/${module}.ptl
    )
    set_tests_properties(duck-syskit-${module}-type-effect-check PROPERTIES
      PASS_REGULAR_EXPRESSION "verified functions=15"
    )
  endforeach()

endif()


# Pytyliki Core v1 compiler slice: source -> typed IR -> DABI64 x86-64 assembly.
if(BUILD_TESTING)
  add_executable(pytyliki-tir-tests
    src/pytyliki_source.c
    src/pytyliki_tir.c
    tests/test_pytyliki_tir.c
  )
  target_include_directories(pytyliki-tir-tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
  )

  add_executable(pytyliki-compile
    src/pytyliki_source.c
    src/pytyliki_tir.c
    src/pytyliki_dabi64.c
    tools/pytyliki_compile.c
  )
  target_include_directories(pytyliki-compile PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
  )

  foreach(target pytyliki-tir-tests pytyliki-compile)
    if(MSVC)
      target_compile_options(${target} PRIVATE /W4 /WX)
    else()
      target_compile_options(${target} PRIVATE
        -Wall -Wextra -Wpedantic -Werror
      )
    endif()
  endforeach()

  add_test(
    NAME pytyliki-typed-ir-v1
    COMMAND pytyliki-tir-tests
  )

  if(UNIX AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    enable_language(ASM)

    set(PYTYLIKI_DABI64_ASM
      ${CMAKE_CURRENT_BINARY_DIR}/pytyliki_dabi64_generated.S
    )
    set(PYTYLIKI_DABI64_OBJECT
      ${CMAKE_CURRENT_BINARY_DIR}/pytyliki_dabi64_generated.o
    )

    add_custom_command(
      OUTPUT ${PYTYLIKI_DABI64_ASM}
      COMMAND $<TARGET_FILE:pytyliki-compile>
        --emit-dabi64-asm
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/function-first/dabi64_arithmetic.ptl
        ${PYTYLIKI_DABI64_ASM}
      DEPENDS
        pytyliki-compile
        ${CMAKE_CURRENT_SOURCE_DIR}/examples/function-first/dabi64_arithmetic.ptl
      VERBATIM
      COMMENT "Compile Pytyliki source into DABI64 x86-64 assembly"
    )

    add_custom_command(
      OUTPUT ${PYTYLIKI_DABI64_OBJECT}
      COMMAND ${CMAKE_ASM_COMPILER} -c
        ${PYTYLIKI_DABI64_ASM}
        -o ${PYTYLIKI_DABI64_OBJECT}
      DEPENDS ${PYTYLIKI_DABI64_ASM}
      VERBATIM
      COMMENT "Assemble the generated DABI64 x86-64 object"
    )

    add_custom_target(pytyliki-dabi64-generated-object
      DEPENDS ${PYTYLIKI_DABI64_OBJECT}
    )
    set_source_files_properties(${PYTYLIKI_DABI64_OBJECT} PROPERTIES
      GENERATED TRUE
      EXTERNAL_OBJECT TRUE
    )

    add_executable(pytyliki-dabi64-generated-smoke
      tests/test_pytyliki_dabi64_smoke.c
      tests/pytyliki_dabi64_call_bridge.S
      ${PYTYLIKI_DABI64_OBJECT}
    )
    add_dependencies(pytyliki-dabi64-generated-smoke
      pytyliki-dabi64-generated-object
    )
    target_include_directories(pytyliki-dabi64-generated-smoke PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}/tests
    )
    target_compile_options(pytyliki-dabi64-generated-smoke PRIVATE
      -Wall -Wextra -Wpedantic -Werror
    )

    add_test(
      NAME pytyliki-dabi64-generated-code-smoke
      COMMAND pytyliki-dabi64-generated-smoke
    )
  endif()
endif()


# Bounded host reference runtime ABI for scalar values, errors and resource budgets.
if(BUILD_TESTING)
  add_executable(pytyliki-runtime-tests
    src/pytyliki_runtime.c
    tests/test_pytyliki_runtime.c
  )
  target_include_directories(pytyliki-runtime-tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
  )
  if(MSVC)
    target_compile_options(pytyliki-runtime-tests PRIVATE /W4 /WX)
  else()
    target_compile_options(pytyliki-runtime-tests PRIVATE
      -Wall -Wextra -Wpedantic -Werror
    )
  endif()
  add_test(
    NAME pytyliki-runtime-abi-v1
    COMMAND pytyliki-runtime-tests
  )
endif()


# Fundamental Atoms 136: bounded C11 primitives and conformance tests.
if(BUILD_TESTING)
  add_executable(pytyliki-fundamental-atoms-tests
    src/fundamental_atoms.c
    tests/test_fundamental_atoms.c
  )
  target_include_directories(pytyliki-fundamental-atoms-tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
  )
  if(MSVC)
    target_compile_options(pytyliki-fundamental-atoms-tests PRIVATE /W4 /WX)
  else()
    target_compile_options(pytyliki-fundamental-atoms-tests PRIVATE
      -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror
    )
  endif()
  add_test(NAME pytyliki-fundamental-atoms-v1
    COMMAND pytyliki-fundamental-atoms-tests)
endif()

# Three-layer framework contract, composition and evidence core.
add_subdirectory(frameworks/scale3)
