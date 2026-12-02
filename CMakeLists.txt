cmake_minimum_required(VERSION 3.16)
project(PytylikiProcessorWorkstation VERSION 0.7.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(PYTYLIKI_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang)" OFF)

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

add_library(pytyliki_core src/core.c src/processor.c src/dsp.c src/improvement.c src/hw_rules.c src/pipeline.c src/policy.c src/processor_catalog.c src/evolution.c src/apsia.c)
target_include_directories(pytyliki_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(UNIX)
  target_link_libraries(pytyliki_core PUBLIC m)
endif()

add_executable(pytyliki src/cli.c)
target_link_libraries(pytyliki PRIVATE pytyliki_core)
include(CTest)
if(BUILD_TESTING)
  add_executable(pytyliki-tests tests/test_core.c)
  target_link_libraries(pytyliki-tests PRIVATE pytyliki_core)
  add_test(NAME core-tests COMMAND pytyliki-tests)

  add_executable(pytyliki-evolution-tests tests/test_evolution.c)
  target_link_libraries(pytyliki-evolution-tests PRIVATE pytyliki_core)
  add_test(NAME evolution-tests COMMAND pytyliki-evolution-tests)

  add_executable(pytyliki-hw-rule-tests tests/test_hw_rules.c)
  target_link_libraries(pytyliki-hw-rule-tests PRIVATE pytyliki_core)
  add_test(NAME hardware-rule-tests COMMAND pytyliki-hw-rule-tests)

  add_executable(pytyliki-foundation-tests tests/test_engineering_foundations.c)
  target_link_libraries(pytyliki-foundation-tests PRIVATE pytyliki_core)
  add_test(NAME engineering-foundation-tests COMMAND pytyliki-foundation-tests)

  add_executable(pytyliki-evolution-tests tests/test_evolution.c)
  target_link_libraries(pytyliki-evolution-tests PRIVATE pytyliki_core)
  add_test(NAME evolution-tests COMMAND pytyliki-evolution-tests)
endif()
