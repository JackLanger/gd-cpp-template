add_library(don_core STATIC src/greeter.cpp)
target_include_directories(don_core PUBLIC include)
target_compile_features(don_core PUBLIC cxx_std_17)
set_target_properties(don_core PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    ARCHIVE_OUTPUT_DIRECTORY "$<1:${CMAKE_CURRENT_BINARY_DIR}>"
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
