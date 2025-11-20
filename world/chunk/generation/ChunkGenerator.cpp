#include "ChunkGenerator.h"
#include <iostream>

PerlinNoise ChunkGenerator::m_noise;

void ChunkGenerator::GenerateChunk(ChunkInstance& chunk)
{
    int blocksPlaced = 0;
    int grassBlocks = 0;
    int dirtBlocks = 0;
    int airBlocks = 0;
    int minHeight = 64;
    int maxHeight = 0;

    for (int x = 0; x < 16; ++x)
    {
        for (int z = 0; z < 16; ++z)
        {
            double height = m_noise.noise(
                (chunk.GetChunkX() * 16 + x) / 100.0,
                0.0,
                (chunk.GetChunkZ() * 16 + z) / 100.0
            ) * 16.0 + 32.0;

            int intHeight = static_cast<int>(height);

            // ќбновл€ем минимальную и максимальную высоту
            if (intHeight < minHeight) minHeight = intHeight;
            if (intHeight > maxHeight) maxHeight = intHeight;

            for (int y = 0; y < 64; ++y)
            {
                if (y < intHeight)
                {
                    chunk.setBlock(x, y, z, { BlockType::Cube, 2, true });
                    dirtBlocks++;
                    blocksPlaced++;
                }
                else if (y == intHeight)
                {
                    chunk.setBlock(x, y, z, { BlockType::Cube, 1, true });
                    grassBlocks++;
                    blocksPlaced++;
                }
                else
                {
                    chunk.setBlock(x, y, z, { BlockType::Air, 0, false });
                    airBlocks++;
                }
            }
        }
    }
    /*
    std::cout << "Position: (" << chunk.GetChunkX() << ", " << chunk.GetChunkZ() << ")" << std::endl;
    std::cout << "Height range: " << minHeight << " - " << maxHeight << std::endl;
    std::cout << "Total blocks: " << (16 * 16 * 64) << std::endl;
    std::cout << "Solid blocks: " << blocksPlaced << std::endl;
    std::cout << "  - Grass: " << grassBlocks << std::endl;
    std::cout << "  - Dirt: " << dirtBlocks << std::endl;
    std::cout << "Air blocks: " << airBlocks << std::endl;
    std::cout << "===============================" << std::endl;*/
}