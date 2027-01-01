# Optional vendor compute providers. These are user-space libraries.
# The freestanding Duck kernel never links CUDA, HIP, ROCm or graphics SDKs.

option(PYTYLIKI_ENABLE_CUDA_DRIVER "Build NVIDIA CUDA Driver API provider when its SDK is installed" ON)
option(PYTYLIKI_ENABLE_HIP_DRIVER "Build AMD ROCm/HIP provider when its SDK is installed" ON)

if(PYTYLIKI_ENABLE_CUDA_DRIVER)
  find_path(PYTYLIKI_CUDA_INCLUDE_DIR NAMES cuda.h
    HINTS "$ENV{CUDA_PATH}" "$ENV{CUDA_HOME}" PATH_SUFFIXES include)
  find_library(PYTYLIKI_CUDA_DRIVER_LIBRARY NAMES cuda nvcuda
    HINTS "$ENV{CUDA_PATH}" "$ENV{CUDA_HOME}"
    PATH_SUFFIXES lib64 lib/x64 lib/stubs lib/x64/stubs)
  if(PYTYLIKI_CUDA_INCLUDE_DIR AND PYTYLIKI_CUDA_DRIVER_LIBRARY)
    add_library(pytyliki_softgpu_cuda_driver STATIC
      src/softgpu_cuda_driver.c src/softgpu_cuda_driver.h)
    target_include_directories(pytyliki_softgpu_cuda_driver
      PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src PRIVATE ${PYTYLIKI_CUDA_INCLUDE_DIR})
    target_link_libraries(pytyliki_softgpu_cuda_driver
      PUBLIC pytyliki_softgpu PRIVATE ${PYTYLIKI_CUDA_DRIVER_LIBRARY})
    set_target_properties(pytyliki_softgpu_cuda_driver PROPERTIES
      C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
      POSITION_INDEPENDENT_CODE ON)
    install(TARGETS pytyliki_softgpu_cuda_driver ARCHIVE DESTINATION lib)
    install(FILES src/softgpu_cuda_driver.h DESTINATION include/pytyliki)
    message(STATUS "Pytyliki: NVIDIA CUDA Driver API provider enabled")
  else()
    message(STATUS "Pytyliki: NVIDIA CUDA provider skipped (SDK headers or driver library not found)")
  endif()
endif()

if(PYTYLIKI_ENABLE_HIP_DRIVER)
  find_path(PYTYLIKI_HIP_INCLUDE_DIR NAMES hip/hip_runtime_api.h
    HINTS "$ENV{ROCM_PATH}" /opt/rocm PATH_SUFFIXES include)
  find_library(PYTYLIKI_HIP_RUNTIME_LIBRARY NAMES amdhip64
    HINTS "$ENV{ROCM_PATH}" /opt/rocm
    PATH_SUFFIXES lib lib64 lib/x86_64-linux-gnu)
  if(PYTYLIKI_HIP_INCLUDE_DIR AND PYTYLIKI_HIP_RUNTIME_LIBRARY)
    add_library(pytyliki_softgpu_hip_driver STATIC
      src/softgpu_hip_driver.c src/softgpu_hip_driver.h)
    target_include_directories(pytyliki_softgpu_hip_driver
      PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src PRIVATE ${PYTYLIKI_HIP_INCLUDE_DIR})
    target_link_libraries(pytyliki_softgpu_hip_driver
      PUBLIC pytyliki_softgpu PRIVATE ${PYTYLIKI_HIP_RUNTIME_LIBRARY})
    set_target_properties(pytyliki_softgpu_hip_driver PROPERTIES
      C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
      POSITION_INDEPENDENT_CODE ON)
    install(TARGETS pytyliki_softgpu_hip_driver ARCHIVE DESTINATION lib)
    install(FILES src/softgpu_hip_driver.h DESTINATION include/pytyliki)
    message(STATUS "Pytyliki: AMD ROCm/HIP provider enabled")
  else()
    message(STATUS "Pytyliki: AMD HIP provider skipped (ROCm headers or amdhip64 library not found)")
  endif()
endif()

add_executable(pytyliki-vendor-gpu-probe src/softgpu_vendor_probe_cli.c)
target_include_directories(pytyliki-vendor-gpu-probe PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(TARGET pytyliki_softgpu_cuda_driver)
  target_link_libraries(pytyliki-vendor-gpu-probe PRIVATE pytyliki_softgpu_cuda_driver)
  target_compile_definitions(pytyliki-vendor-gpu-probe PRIVATE PYTYLIKI_HAVE_CUDA_DRIVER=1)
endif()
if(TARGET pytyliki_softgpu_hip_driver)
  target_link_libraries(pytyliki-vendor-gpu-probe PRIVATE pytyliki_softgpu_hip_driver)
  target_compile_definitions(pytyliki-vendor-gpu-probe PRIVATE PYTYLIKI_HAVE_HIP_DRIVER=1)
endif()
set_target_properties(pytyliki-vendor-gpu-probe PROPERTIES
  C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
install(TARGETS pytyliki-vendor-gpu-probe RUNTIME DESTINATION bin)

if(BUILD_TESTING)
  if(TARGET pytyliki_softgpu_cuda_driver)
    add_executable(pytyliki-softgpu-cuda-driver-tests tests/test_softgpu_cuda_driver.c)
    target_link_libraries(pytyliki-softgpu-cuda-driver-tests PRIVATE pytyliki_softgpu_cuda_driver)
    add_test(NAME pytyliki-softgpu-cuda-driver COMMAND pytyliki-softgpu-cuda-driver-tests)
    set_tests_properties(pytyliki-softgpu-cuda-driver PROPERTIES SKIP_RETURN_CODE 77)
  endif()
  if(TARGET pytyliki_softgpu_hip_driver)
    add_executable(pytyliki-softgpu-hip-driver-tests tests/test_softgpu_hip_driver.c)
    target_link_libraries(pytyliki-softgpu-hip-driver-tests PRIVATE pytyliki_softgpu_hip_driver)
    add_test(NAME pytyliki-softgpu-hip-driver COMMAND pytyliki-softgpu-hip-driver-tests)
    set_tests_properties(pytyliki-softgpu-hip-driver PROPERTIES SKIP_RETURN_CODE 77)
  endif()
endif()
