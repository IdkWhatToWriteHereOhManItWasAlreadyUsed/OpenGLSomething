#include "ChunkInstance.h"
#include "rendering/ChunkMeshGenerator.h"

ChunkInstance::ChunkInstance(int x, int z)
    : m_chunk(std::make_unique<Chunk>())
{
    m_chunk->x = x;
    m_chunk->z = z;
}

ChunkInstance::~ChunkInstance() = default;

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
    GenerateMeshDataIfNeeded();
    return m_meshData;
}

void ChunkInstance::GenerateMeshDataIfNeeded()
{
    if (!m_isMeshDataValid)
    {
        m_meshData = ChunkMeshGenerator::GetChunkMeshData(*m_chunk);
        m_isMeshDataValid = true;
    }
}