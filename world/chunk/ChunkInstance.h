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
    Block* GetBlock(int x, int y, int z);
    int GetChunkX() { return m_chunk->x; }
    int GetChunkZ() { return m_chunk->z; }

    const ChunkGraphicalData& GetGraphicalData() const;
    AABB getAABB() { return m_graphicalData.AABB; }
    void SetSolidBlocksMeshID(GLuint id) { m_graphicalData.solidBlocksMeshIDinBuffer = id; };
    void SetTransparentBlocksMeshID(GLuint id) { m_graphicalData.transparentBlocksMeshIDinBuffer = id; };
    GLuint GetSolidBlocksMeshID() { return m_graphicalData.solidBlocksMeshIDinBuffer; }
    GLuint GetTransparentBlocksMeshID() { return m_graphicalData.transparentBlocksMeshIDinBuffer; }

    bool IsMeshValid() { return m_isMeshDataValid; }
    void InvalidateMeshData() { m_isMeshDataValid = false; m_graphicalData.solidBlocksMeshIDinBuffer = 0;
                                 m_graphicalData.transparentBlocksMeshIDinBuffer = 0;}
    void GenerateGraphicalDataIfNeeded(ChunkInstance* left, ChunkInstance* right, ChunkInstance* front, ChunkInstance* back);

};