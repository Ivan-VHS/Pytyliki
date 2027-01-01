add_library(pytyliki_potreby_telemetry STATIC
    src/potreby_combat_frame.c
    include/pytyliki/potreby_combat_frame.h
)
target_include_directories(pytyliki_potreby_telemetry PUBLIC include)
set_target_properties(pytyliki_potreby_telemetry PROPERTIES
    C_STANDARD 11 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
if(MSVC)
    target_compile_options(pytyliki_potreby_telemetry PRIVATE /W4 /sdl)
else()
    target_compile_options(pytyliki_potreby_telemetry PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()
if(BUILD_TESTING)
    add_executable(pytyliki_potreby_telemetry_tests tests/test_potreby_combat_frame.c)
    target_link_libraries(pytyliki_potreby_telemetry_tests PRIVATE pytyliki_potreby_telemetry)
    add_test(NAME pytyliki_potreby_telemetry COMMAND pytyliki_potreby_telemetry_tests)
endif()
