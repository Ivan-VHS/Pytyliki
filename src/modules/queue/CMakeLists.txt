add_library(pytyliki_spsc_queue STATIC
    src/bounded_spsc_queue.c
    include/pytyliki/bounded_spsc_queue.h
)

target_include_directories(pytyliki_spsc_queue
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(pytyliki_spsc_queue PUBLIC c_std_11)
set_target_properties(pytyliki_spsc_queue PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
    POSITION_INDEPENDENT_CODE ON
)
