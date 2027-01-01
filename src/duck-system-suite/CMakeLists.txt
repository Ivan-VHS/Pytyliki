add_library(pytyliki_duck_system_suite STATIC
    src/catalog.c
    src/duck_system_suite.c
)
target_include_directories(pytyliki_duck_system_suite
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src
)
target_link_libraries(pytyliki_duck_system_suite PUBLIC pytyliki_preservation)
if(MSVC)
    target_compile_options(pytyliki_duck_system_suite PRIVATE /W4 /sdl)
else()
    target_compile_options(pytyliki_duck_system_suite PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(pytyliki-duck-system src/main.c)
target_link_libraries(pytyliki-duck-system PRIVATE pytyliki_duck_system_suite)
install(TARGETS pytyliki-duck-system RUNTIME DESTINATION bin)

if(BUILD_TESTING)
    add_executable(pytyliki-duck-system-catalog-tests tests/test_catalog.c)
    target_link_libraries(pytyliki-duck-system-catalog-tests PRIVATE pytyliki_duck_system_suite)
    add_test(NAME duck-system-suite-catalog COMMAND pytyliki-duck-system-catalog-tests)

    find_package(Python3 QUIET COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_test(
            NAME duck-system-suite-catalog-generated
            COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tools/generate_catalog.py --check
        )
    endif()
endif()
