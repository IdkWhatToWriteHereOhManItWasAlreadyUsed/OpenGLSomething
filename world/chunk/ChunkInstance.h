#pragma once

#include <memory>

#include <renderer/Mesh.h>
#include "model/Chunk.h"
#include "rendering/ChunkMesh.h"

class ChunkInstance
{
private:
    std::unique_ptr<Chunk> m_chunk;
    std::unique_ptr<ChunkMesh> m_mesh;

    // std::unique_ptr<Collider> collider;
public:
    ChunkInstance(int x, int z, int seed);
    ~ChunkInstance();
    void setBlock(int x, int y, int z, const Block& block);
    Block getBlock(int x, int y, int z);
    int GetChunkX() { return m_chunk->x; }
    int GetChunkZ() { return m_chunk->z; }
};