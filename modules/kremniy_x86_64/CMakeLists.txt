add_library(pytyliki_kremniy_x86_64 STATIC
    src/kremniy_x86_64.c
)
target_include_directories(pytyliki_kremniy_x86_64 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(pytyliki_kremniy_x86_64 PUBLIC c_std_11)
set_target_properties(pytyliki_kremniy_x86_64 PROPERTIES POSITION_INDEPENDENT_CODE ON)
install(TARGETS pytyliki_kremniy_x86_64 RUNTIME DESTINATION bin LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)
install(FILES include/pytyliki/kremniy_x86_64.h DESTINATION include/pytyliki)
