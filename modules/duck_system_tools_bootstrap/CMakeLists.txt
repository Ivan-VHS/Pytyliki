add_library(pytyliki_duck_system_tools_bootstrap STATIC
    src/duck_system_tools.c
    include/pytyliki/duck_system_tools.h
)

target_include_directories(pytyliki_duck_system_tools_bootstrap
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(pytyliki_duck_system_tools_bootstrap PUBLIC c_std_11)
set_target_properties(pytyliki_duck_system_tools_bootstrap PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)

add_executable(pytyliki-duck-system-tools-bootstrap
    src/duck_system_tools_cli.c
)
target_link_libraries(pytyliki-duck-system-tools-bootstrap
    PRIVATE pytyliki_duck_system_tools_bootstrap
)
target_compile_features(pytyliki-duck-system-tools-bootstrap PRIVATE c_std_11)
set_target_properties(pytyliki-duck-system-tools-bootstrap PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_pytyliki_duck_system_tools_bootstrap
        tests/test_duck_system_tools.c
    )
    target_link_libraries(test_pytyliki_duck_system_tools_bootstrap
        PRIVATE pytyliki_duck_system_tools_bootstrap
    )
    target_compile_features(test_pytyliki_duck_system_tools_bootstrap PRIVATE c_std_11)
    set_target_properties(test_pytyliki_duck_system_tools_bootstrap PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS OFF
    )
    add_test(NAME pytyliki_duck_system_tools_bootstrap_contracts
        COMMAND test_pytyliki_duck_system_tools_bootstrap
    )
    add_test(NAME pytyliki_duck_system_tools_bootstrap_catalog
        COMMAND pytyliki-duck-system-tools-bootstrap --catalog
    )
endif()
