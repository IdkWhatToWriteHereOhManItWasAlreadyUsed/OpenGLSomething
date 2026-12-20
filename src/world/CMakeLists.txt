add_library(world STATIC
    src/World.cpp
    src/GraphicalDataBuffers/BlocksGraphicalDataBuffer.cpp
    src/block/BlockMeshGenerator.cpp
    src/block/BlocksManager.cpp
    src/chunk/ChunkInstance.cpp
    src/chunk/generation/ChunkGenerator.cpp
    src/chunk/model/Chunk.cpp
    src/chunk/rendering/ChunkMeshGenerator.cpp
)

target_include_directories(world
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(world PUBLIC
    render
    glad::glad
    glm::glm
    thirdparty
    nlohmann_json::nlohmann_json
)
