#pragma once

#include <memory>
#include <vector>
#include <utility> 

#include "model/Chunk.h"
#include <renderer/Mesh.h>

using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<GLuint>>;

class ChunkInstance
{
private:
    std::unique_ptr<Chunk> m_chunk;

    VertexDataPair m_meshData;
    bool m_isMeshDataValid = false;

public:
    ChunkInstance(int x, int z);
    ~ChunkInstance();
    void setBlock(int x, int y, int z, const Block& block);
    Block getBlock(int x, int y, int z);
    int GetChunkX() { return m_chunk->x; }
    int GetChunkZ() { return m_chunk->z; }

    const VertexDataPair& GetRawMeshData();

    bool IsMeshValid() { return m_isMeshDataValid; }
    void InvalidateMeshData() { m_isMeshDataValid = false; meshIDinBuffer = 0; }
    void GenerateMeshDataIfNeeded(ChunkInstance* left, ChunkInstance* right, ChunkInstance* front, ChunkInstance* back);
    GLuint meshIDinBuffer = 0;
};