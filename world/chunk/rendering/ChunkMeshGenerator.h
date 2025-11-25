#pragma once

#include <vector>
#include <memory>
#include <array>
#include <renderer/Mesh.h>
#include <world/chunk/model/Chunk.h>
#include <world/chunk/rendering/ChunkGraphicalData.h>

class ChunkMeshGenerator
{
public:
    static ChunkGraphicalData GetChunkGraphicalData(const Chunk& chunk, const Chunk* left, const Chunk* right, const Chunk* front, const Chunk* back);
};