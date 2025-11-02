#include "ChunkInstance.h"

ChunkInstance::ChunkInstance(int x, int z)
    : m_chunk(std::make_unique<Chunk>())
    
{
    m_chunk->x = x;
    m_chunk->z = z;
    Block block = { BlockType::Cube, 2, true };
    m_mesh = BlockMeshGenerator::GetBlockMesh(block, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
}

ChunkInstance::~ChunkInstance() = default;

void ChunkInstance::setBlock(int x, int y, int z, const Block & block)
{
    m_chunk->SetBlock(x, z, y, block);
    m_isMeshValid = false;
}

Block ChunkInstance::getBlock(int x, int y, int z)
{
    return m_chunk->GetBlock(x, z, y);
}

Mesh& ChunkInstance::GetMesh()
{
    if (!m_isMeshValid)
    {
        Block block = { BlockType::Cube, 2, true };
        m_mesh = ChunkMeshGenerator::GetChunkMesh(*m_chunk);
       // m_mesh = BlockMeshGenerator::GetBlockMesh(block, NULL, NULL, NULL, NULL, NULL, NULL);
        m_isMeshValid = true;
    }
    return m_mesh;
}
