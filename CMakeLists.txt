cmake_minimum_required(VERSION 3.21)
project(OpenGLSomething VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Определяем ОС
if(APPLE)
    set(MACOS TRUE)
elseif(UNIX AND NOT APPLE)
    set(LINUX TRUE)
endif()

# Флаги компиляции для разных платформ
if(LINUX)
    set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
    set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O3 -g -ffast-math")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -ffast-math -march=native -mtune=native")
elseif(MACOS)
    set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
    set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O3 -g -ffast-math")
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG -ffast-math")
endif()

find_package(SDL3 REQUIRED)
find_package(glad REQUIRED)
find_package(glm REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(stb REQUIRED)
find_package(imgui REQUIRED)

add_subdirectory(thirdparty)
add_subdirectory(core)
add_subdirectory(input)
add_subdirectory(render)
add_subdirectory(world)

add_executable(${PROJECT_NAME}
    main.cpp
    Game.cpp
    GameInitialisation.cpp
    GameRendering.cpp
    GameUI.cpp
    bindings/imgui_impl_opengl3.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/bindings"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    core
    input
    render
    world
    sdl::sdl
    glad::glad
    glm::glm
    nlohmann_json::nlohmann_json
    stb::stb
    imgui::imgui
    ${CMAKE_DL_LIBS}
)

# Conan-пакет SDL3 с Wayland не объявляет libdecor в своих зависимостях
if(LINUX)
    find_library(LIBDECOR_LIBRARY NAMES decor-0 REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBDECOR_LIBRARY})
endif()

add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/res
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/res
    COMMENT "Copying res folder to executable directory"
)
