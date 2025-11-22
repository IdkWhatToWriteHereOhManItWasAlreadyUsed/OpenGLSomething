#pragma once

#include <memory>
#include <vector>
#include <utility> 

#include "model/Chunk.h"
#include "rendering/ChunkGraphicalData.h"
#include <renderer/Mesh.h>

using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<GLuint>>;

class ChunkInstance
{
private:
    std::unique_ptr<Chunk> m_chunk;
    ChunkGraphicalData m_graphicalData;
    bool m_isMeshDataValid = false;
public:
    ChunkInstance(int x, int z);
    ~ChunkInstance();
    void SetBlock(int x, int y, int z, const Block& block);
    Block GetBlock(int x, int y, int z);
    int GetChunkX() { return m_chunk->x; }
    int GetChunkZ() { return m_chunk->z; }

    const ChunkGraphicalData& GetGraphicalData();
    AABB getAABB() { return m_graphicalData.getAABB(m_chunk->x, m_chunk->z); }
    void SetMeshID(GLuint id) { m_graphicalData.meshIDinBuffer = id; };
    GLuint GetMeshID() { return m_graphicalData.meshIDinBuffer; }

    bool IsMeshValid() { return m_isMeshDataValid; }
    void InvalidateMeshData() { m_isMeshDataValid = false; m_graphicalData.meshIDinBuffer = 0; }
    void GenerateGraphicalDataIfNeeded(ChunkInstance* left, ChunkInstance* right, ChunkInstance* front, ChunkInstance* back);

};