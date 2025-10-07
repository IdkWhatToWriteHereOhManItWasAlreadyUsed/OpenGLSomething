#include "ChunkGenerator.h"

ChunkGenerator::ChunkGenerator(unsigned int seed)
{
    m_noise = PerlinNoise(seed);
}

void ChunkGenerator::GenerateChunk(ChunkInstance& chunk) 
{
    // Считаем, что высота чанка — 64 (y от 0 до 63)
    // x и z — от 0 до 15
    for (int x = 0; x < 16; ++x)
    {
        for (int z = 0; z < 16; ++z)
        {
            // Генерация высоты через шум Перлина
            double height = m_noise.noise(
                (chunk.GetChunkX() * 16 + x) / 100.0, // масштабирование координат
                0.0, // y не используется в шуме
                (chunk.GetChunkZ() * 16 + z) / 100.0
            ) * 16.0 + 32.0; // масштабируем высоту (например, от 16 до 48)

            int intHeight = static_cast<int>(height);

            // Заполняем колонну
            for (int y = 0; y < 64; ++y)
            {
                if (y < intHeight)
                {
                    // Земля (id = 1)
                    chunk.setBlock(x, y, z, { BlockType::Cube, 1 });
                }
                else if (y == intHeight)
                {
                    // Трава (id = 2)
                    chunk.setBlock(x, y, z, { BlockType::Cube, 2 });
                }
                else
                {
                    // Воздух (id = 0)
                    chunk.setBlock(x, y, z, { BlockType::Air, 0 });
                }
            }
        }
    }
}