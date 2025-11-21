#include "ChunkInstance.h"
#include "rendering/ChunkMeshGenerator.h"
#include <iostream>

ChunkInstance::ChunkInstance(int x, int z)
{
    m_chunk = std::make_unique<Chunk>();
    m_chunk->x = x;
    m_chunk->z = z;
}

ChunkInstance::~ChunkInstance()
{
}

void ChunkInstance::setBlock(int x, int y, int z, const Block& block)
{
    m_chunk->SetBlock(x, z, y, block);
    InvalidateMeshData();
}

Block ChunkInstance::getBlock(int x, int y, int z)
{
    return m_chunk->GetBlock(x, z, y);
}

const VertexDataPair& ChunkInstance::GetRawMeshData()
{
   // GenerateMeshDataIfNeeded();
    return m_meshData;
}

void ChunkInstance::GenerateMeshDataIfNeeded(ChunkInstance* left, ChunkInstance* right, ChunkInstance* front, ChunkInstance* back)
{
    if (!m_isMeshDataValid)
    {
        m_meshData = ChunkMeshGenerator::GetChunkMeshData
        (
            *m_chunk, 
            (left != nullptr) ? left->m_chunk.get(): nullptr,
            (right != nullptr) ? right->m_chunk.get() : nullptr,
            (front != nullptr) ? front->m_chunk.get() : nullptr,
            (back != nullptr) ? back->m_chunk.get() : nullptr 
        );

        m_isMeshDataValid = true;
    }
}