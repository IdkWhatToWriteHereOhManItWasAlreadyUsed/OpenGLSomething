#pragma once

#include "glm/glm.hpp"
#include <GL/glew.h>
#include <utility>
#include <vector>
#include <renderer/Mesh.h>
#include "world/chunk/model/Chunk.h"

using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<GLuint>>;
typedef std::pair<glm::vec3, glm::vec3> AABB;

typedef struct MeshData
{
    VertexDataPair Data;
    GLuint IDinBuffer;
};

struct ChunkGraphicalData
{
    /*
    * 0 - solid
    * 1 - affected by wind
    * 2 - transparent
    * 3 - liqud
    */
    std::vector<MeshData> allBlockTypesMeshData;
    AABB AABB;
    void setAABB(int chunkX, int chunkZ)
    {
        AABB = std::pair<glm::vec3, glm::vec3>
        (
            glm::vec3(chunkX * CHUNK_LENGTH, 0, chunkZ * CHUNK_WIDTH),
            glm::vec3(chunkX * CHUNK_LENGTH + CHUNK_LENGTH, CHUNK_HEIGHT, chunkZ * CHUNK_WIDTH + CHUNK_WIDTH)
        );
    }
};
