#include "ChunkGenerator.h"
#include <iostream>
#include <world/block/BlocksManager.h>
#include <ctime>

PerlinNoise ChunkGenerator::m_noise;

void ChunkGenerator::InitializeBlocks()
{
}

void ChunkGenerator::GenerateChunk(ChunkInstance& chunk)
{
    srand(time(0));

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
                    chunk.SetBlock(x, y, z, Block(BlocksManager::GetBlockInfoByName("stone")));
                    stoneBlocks++;
                    blocksPlaced++;
                }
                else if (y < intHeight)
                {
                    chunk.SetBlock(x, y, z, Block(BlocksManager::GetBlockInfoByName("dirt")));
                    dirtBlocks++;
                    blocksPlaced++;
                }
                else if (y == intHeight)
                {
                    chunk.SetBlock(x, y, z, Block(BlocksManager::GetBlockInfoByName("grass_block")));
                    grassBlocks++;
                    blocksPlaced++;
                }
                else if (y == intHeight + 1)
                {
                    unsigned randNum = rand();

                    if (randNum % 8 == 0)
                    {
                        chunk.SetBlock(x, y, z, Block(BlocksManager::GetBlockInfoByName("short_grass")));
                    }
                    else
                    {
                        if (randNum % 52 == 0)
                            chunk.SetBlock(x, y, z, Block(BlocksManager::GetBlockInfoByName("tulip")));
                        else
                        {
                            if (randNum % 53 == 0)
                            {
                                chunk.SetBlock(x, y, z, Block(BlocksManager::GetBlockInfoByName("dandelion")));
                            }
                            else
                            {
                                chunk.SetBlock(x, y, z, Block(BlocksManager::GetBlockInfoByName("air")));
                                airBlocks++;
                            }
                        }
                    }

                    blocksPlaced++;
                }
                else
                {
                    chunk.SetBlock(x, y, z, Block(BlocksManager::GetBlockInfoByName("air")));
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