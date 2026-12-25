add_library(pytyliki_checked STATIC src/checked.c)
target_include_directories(pytyliki_checked
    PUBLIC \${CMAKE_CURRENT_SOURCE_DIR}/include
)
set_target_properties(pytyliki_checked PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

install(TARGETS pytyliki_checked
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
install(FILES include/pytyliki/checked.h DESTINATION include/pytyliki)
