#include "ChunkInstance.h"

ChunkInstance::ChunkInstance(int x, int z, int seed)
    : m_chunk(std::make_unique<Chunk>())
    , m_mesh(std::make_unique<ChunkMesh>())
{
    m_chunk->x = x;
    m_chunk->z = z;
    // Здесь в будущем будет генерация
}

ChunkInstance::~ChunkInstance() = default;

void ChunkInstance::setBlock(int x, int y, int z, const Block & block)
{
    m_chunk->SetBlock(x, z, y, block);
    m_mesh->SetBlockMesh(x, y, z, BlockMeshGenerator::GetBlockMesh(block));
}

Block ChunkInstance::getBlock(int x, int y, int z)
{
    return m_chunk->GetBlock(x, z, y);
}