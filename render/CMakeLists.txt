add_library(render STATIC
    src/ArrayObject.cpp
    src/BufferObject.cpp
    src/Frustum.cpp
    src/Mesh.cpp
    src/Shader.cpp
)

target_include_directories(render
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(render PUBLIC
    glad::glad
    glm::glm
    thirdparty
)
