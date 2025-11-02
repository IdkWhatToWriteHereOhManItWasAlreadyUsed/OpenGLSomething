#include "Chunk.h"

Chunk::Chunk()
{

}

Chunk::~Chunk()
{

}

void Chunk::SetBlock(int x, int z, int y, const Block block)
{
    m_blocks[x][z][y] = block;
}

Block& Chunk::GetBlock(int x, int z, int y)
{
    return m_blocks[x][z][y];
}

const Block* Chunk::GetBlock(int x, int z, int y) const
{
    return &m_blocks[x][z][y];
}