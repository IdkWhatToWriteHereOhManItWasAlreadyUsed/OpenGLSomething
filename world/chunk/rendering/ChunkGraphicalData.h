#pragma once

#include "glm/glm.hpp"
#include <GL/glew.h>
#include <utility>
#include <vector>
#include <renderer/Mesh.h>
#include "world/chunk/model/Chunk.h"

using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<GLuint>>;
typedef std::pair<glm::vec3, glm::vec3> AABB;

struct ChunkGraphicalData
{
    GLuint meshIDinBuffer;
    VertexDataPair meshData;

    AABB getAABB(int chunkX, int chunkZ) const
    {
        return AABB{
            glm::vec3(chunkX * CHUNK_LENGTH, -999.0f, chunkZ * CHUNK_WIDTH),
            glm::vec3(chunkX * CHUNK_LENGTH + CHUNK_LENGTH, 999.0f, chunkZ * CHUNK_WIDTH + CHUNK_WIDTH)
        };
    }
};
