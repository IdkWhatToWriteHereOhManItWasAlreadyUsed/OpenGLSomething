add_library(core STATIC
    src/Camera.cpp
    src/Game.cpp
)

target_include_directories(core
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/../bindings"
)

target_link_libraries(core PUBLIC
    glad::glad
    glm::glm
    input
    render
    world
    sdl::sdl
    imgui::imgui
)

target_link_libraries(core PRIVATE
    stb::stb
)
