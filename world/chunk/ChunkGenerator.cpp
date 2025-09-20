#include "ChunkGenerator.h"

void ChunkGenerator::Generate(Chunk& chunk, const int seed)
{
    static PerlinNoise perlin(seed);

    const double frequency = 0.02;
    const double amplitude = 32.0;
    const int baseHeight = 16;

    // Генерируем высоты для каждой колонки
    for (int x = 0; x < 16; x++) {
        for (int z = 0; z < 16; z++) {
            // Вычисляем мировые координаты для шума
            double worldX = (chunk.x * 16 + x) * frequency;
            double worldZ = (chunk.x * 16 + z) * frequency;

            // Генерируем высоту с помощью Perlin Noise
            double noiseValue = perlin.noise(worldX, worldZ, 0.0);
            int height = static_cast<int>(noiseValue * amplitude) + baseHeight;

            // Ограничиваем высоту
            if (height < 1) height = 1;
            if (height > 254) height = 254;

            // Заполняем блоки
            for (int y = 0; y < 128; y++) {
                if (y > height) {
                    // Воздух над поверхностью
                    chunk.blocks[x][z][y] = { BlockType::Air, 0 };
                }
                else if (y == height) {
                    // Блок земли с травой на поверхности
                    chunk.blocks[x][z][y] = { BlockType::Cube, 1 }; // ID = 1 для земли с травой
                }
                else {
                    // Блок земли под поверхностью
                    chunk.blocks[x][z][y] = { BlockType::Cube, 2 }; // ID = 2 для земли
                }
            }
        }
    }

    std::cout << "Generated chunk at (" << chunk.x << ", " << chunk.z << ")" << std::endl;
}