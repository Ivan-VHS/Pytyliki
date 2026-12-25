# Pytyliki System Tools for Duck. C11 is the current bounded native bootstrap;
# the function-first .ptl file is syntax/type/effect checked, not code-generated.
add_library(pytyliki_system_tools STATIC
  src/system_tools.c
)
target_include_directories(pytyliki_system_tools PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(pytyliki_system_tools PUBLIC c_std_11)
set_target_properties(pytyliki_system_tools PROPERTIES
  C_STANDARD 11
  C_STANDARD_REQUIRED ON
  C_EXTENSIONS OFF
)
if(MSVC)
  target_compile_options(pytyliki_system_tools PRIVATE /W4 /sdl)
else()
  target_compile_options(pytyliki_system_tools PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()

add_executable(pytyliki-system-tools src/system_tools_cli.c)
target_link_libraries(pytyliki-system-tools PRIVATE pytyliki_system_tools)
install(TARGETS pytyliki-system-tools RUNTIME DESTINATION bin)

if(BUILD_TESTING)
  add_executable(pytyliki-system-tools-tests tests/test_system_tools.c)
  target_link_libraries(pytyliki-system-tools-tests PRIVATE pytyliki_system_tools)
  add_test(NAME pytyliki-system-tools-v1 COMMAND pytyliki-system-tools-tests)

  if(TARGET pytyliki-source-check)
    add_test(
      NAME pytyliki-system-tools-function-first-source
      COMMAND pytyliki-source-check
        ${CMAKE_CURRENT_SOURCE_DIR}/language/system_tools_foundation.ptl
    )
    set_tests_properties(pytyliki-system-tools-function-first-source PROPERTIES
      PASS_REGULAR_EXPRESSION "verified functions=11"
    )
  endif()
endif()
