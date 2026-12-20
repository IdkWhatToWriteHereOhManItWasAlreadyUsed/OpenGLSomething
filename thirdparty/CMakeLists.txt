add_library(thirdparty INTERFACE)
target_include_directories(thirdparty INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
