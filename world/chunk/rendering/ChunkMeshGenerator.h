#pragma once

#include <vector>
#include <memory>
#include <array>
#include <renderer/Mesh.h>
#include <world/chunk/model/Chunk.h>
#include <world/block/BlockMeshGenerator.h>

class ChunkMeshGenerator
{
public:
    static std::pair<std::vector<Vertex>, std::vector<GLuint>> GetChunkMeshData(const Chunk& chunk, const Chunk* left, const Chunk* right, const Chunk* front, const Chunk* back);
};