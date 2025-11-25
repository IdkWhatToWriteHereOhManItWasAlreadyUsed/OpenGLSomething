#include "ChunkGenerator.h"
#include <iostream>
#include <world/block/BlocksManager.h>

PerlinNoise ChunkGenerator::m_noise;
const BlockInfo* ChunkGenerator::m_dirtBlock = nullptr;
const BlockInfo* ChunkGenerator::m_dernBlock = nullptr;
const BlockInfo* ChunkGenerator::m_stoneBlock = nullptr;
const BlockInfo* ChunkGenerator::m_airBlock = nullptr;
const BlockInfo* ChunkGenerator::m_grassBlock = nullptr;

void ChunkGenerator::InitializeBlocks()
{
    m_dirtBlock = BlocksManager::GetBlockInfoByName("dirt");
    m_dernBlock = BlocksManager::GetBlockInfoByName("grass");
    m_stoneBlock = BlocksManager::GetBlockInfoByName("stone");
    m_airBlock = BlocksManager::GetBlockInfoByName("air");
    m_grassBlock = BlocksManager::GetBlockInfoByName("trava");

    if (!m_dirtBlock) std::cout << "Warning: Dirt block not found" << std::endl;
    if (!m_dernBlock) std::cout << "Warning: Grass block not found" << std::endl;
    if (!m_stoneBlock) std::cout << "Warning: Stone block not found" << std::endl;
}

void ChunkGenerator::GenerateChunk(ChunkInstance& chunk)
{
    if (!m_dirtBlock || !m_dernBlock || !m_stoneBlock)
    {
        std::cout << "Blocks not initialized. Call InitializeBlocks() first." << std::endl;
        return;
    }

    int blocksPlaced = 0;
    int grassBlocks = 0;
    int dirtBlocks = 0;
    int stoneBlocks = 0;
    int airBlocks = 0;
    int minHeight = CHUNK_HEIGHT;
    int maxHeight = 0;

    for (int x = 0; x < CHUNK_LENGTH; ++x)
    {
        for (int z = 0; z < CHUNK_WIDTH; ++z)
        {
            double height = m_noise.noise(
                (chunk.GetChunkX() * 16 + x),
                0.0,
                (chunk.GetChunkZ() * 16 + z)
            );

            int intHeight = static_cast<int>(height);

            if (intHeight < minHeight)
                minHeight = intHeight;
            if (intHeight > maxHeight)
                maxHeight = intHeight;

            for (int y = 0; y < CHUNK_HEIGHT; ++y)
            {
                if (y < intHeight - 3)
                {
                    chunk.SetBlock(x, y, z, Block(m_stoneBlock));
                    stoneBlocks++;
                    blocksPlaced++;
                }
                else if (y < intHeight)
                {
                    chunk.SetBlock(x, y, z, Block(m_dirtBlock));
                    dirtBlocks++;
                    blocksPlaced++;
                }
                else if (y == intHeight)
                {
                    chunk.SetBlock(x, y, z, Block(m_dernBlock));
                    grassBlocks++;
                    blocksPlaced++;
                }
                else if (y == intHeight + 1)
                {
                    chunk.SetBlock(x, y, z, Block(m_grassBlock));
                    grassBlocks++;
                    blocksPlaced++;
                }
                else
                {
                    chunk.SetBlock(x, y, z, Block(m_airBlock));
                    airBlocks++;
                }
            }
        }
    }
    /*
    std::cout << "Position: (" << chunk.GetChunkX() << ", " << chunk.GetChunkZ() << ")" << std::endl;
    std::cout << "Height range: " << minHeight << " - " << maxHeight << std::endl;
    std::cout << "Solid blocks: " << blocksPlaced << std::endl;
    std::cout << "  - Grass: " << grassBlocks << std::endl;
    std::cout << "  - Dirt: " << dirtBlocks << std::endl;
    std::cout << "  - Stone: " << stoneBlocks << std::endl;
    std::cout << "Air blocks: " << airBlocks << std::endl;
    std::cout << "===============================" << std::endl;
    */
}