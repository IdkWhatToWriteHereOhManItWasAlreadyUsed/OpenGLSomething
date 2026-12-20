add_library(input STATIC
    src/InputManager.cpp
)

target_include_directories(input
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(input PUBLIC
    glm::glm
    sdl::sdl
)
