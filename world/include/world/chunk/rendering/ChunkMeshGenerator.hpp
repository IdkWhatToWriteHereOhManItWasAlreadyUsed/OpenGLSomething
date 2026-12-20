#pragma once

#include <vector>
#include <memory>
#include <array>
#include <render/Mesh.hpp>
#include <world/chunk/model/Chunk.hpp>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>

class ChunkMeshGenerator
{
public:
    static ChunkGraphicalData GetChunkGraphicalData(const Chunk& chunk, const Chunk* left, const Chunk* right, const Chunk* front, const Chunk* back);
};