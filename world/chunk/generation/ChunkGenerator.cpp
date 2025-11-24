#include "ChunkGenerator.h"
#include <iostream>

PerlinNoise ChunkGenerator::m_noise;

void ChunkGenerator::GenerateChunk(ChunkInstance& chunk)
{
    /*
    int blocksPlaced = 0;
    int grassBlocks = 0;
    int dirtBlocks = 0;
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
                if (y < intHeight)
                {
                    chunk.SetBlock(x, y, z, { BlockType::Cube, 2, true });
                    dirtBlocks++;
                    blocksPlaced++;
                }
                else 
                    if (y == intHeight)
                    {
                        chunk.SetBlock(x, y, z, { BlockType::Cube, 1, true });
                        grassBlocks++;
                        blocksPlaced++;
                    }
                    else
                    {
                        chunk.SetBlock(x, y, z, { BlockType::Air, 0, false });
                        airBlocks++;
                    }
            }
        }
    }
    */

    /*
    std::cout << "Position: (" << chunk.GetChunkX() << ", " << chunk.GetChunkZ() << ")" << std::endl;
    std::cout << "Height range: " << minHeight << " - " << maxHeight << std::endl;
    std::cout << "Solid blocks: " << blocksPlaced << std::endl;
    std::cout << "  - Grass: " << grassBlocks << std::endl;
    std::cout << "  - Dirt: " << dirtBlocks << std::endl;
    std::cout << "Air blocks: " << airBlocks << std::endl;
    std::cout << "===============================" << std::endl;*/
}