#include "Chunk.h"
#include "PerlinNoize.h"

Chunk::Chunk()
{
    m_x = 0;
    m_z = 0;
    mesh = std::make_unique<Mesh>();
}

Chunk::Chunk(int x, int z)
{
	m_x = x;
	m_z = z;
    mesh = std::make_unique<Mesh>();
}

void Chunk::Generate(const int seed)
{
    static PerlinNoise perlin(seed);

    const double frequency = 0.02;
    const double amplitude = 32.0;
    const int baseHeight = 16;

    // Генерируем высоты для каждой колонки
    for (int x = 0; x < 16; x++) {
        for (int z = 0; z < 16; z++) {
            // Вычисляем мировые координаты для шума
            double worldX = (m_x * 16 + x) * frequency;
            double worldZ = (m_z * 16 + z) * frequency;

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
                    m_blocks[x][z][y] = { BlockType::Air, 0 };
                }
                else if (y == height) {
                    // Блок земли с травой на поверхности
                    m_blocks[x][z][y] = { BlockType::Cube, 1 }; // ID = 1 для земли с травой
                }
                else {
                    // Блок земли под поверхностью
                    m_blocks[x][z][y] = { BlockType::Cube, 2 }; // ID = 2 для земли
                }
            }
        }
    }
    GenerateMesh();

    std::cout << "Generated chunk at (" << m_x << ", " << m_z << ")" << std::endl;
}

void Chunk::GenerateMesh()
{
    unsigned int vertexOffset = 0;

    combinedVertices.reserve(120000);
    combinedIndices.reserve(180000);

    BlockType lastType = BlockType::Air;
    const Mesh* lastMesh = nullptr;

    for (int x = 0; x < 16; x++) {
        for (int z = 0; z < 16; z++) {
            for (int y = 0; y < 64; y++) {
                const Block& block = m_blocks[x][z][y];
                if (block.type == BlockType::Air || block.id == 0) continue;

                bool shouldRender =
                    (x == 0 || m_blocks[x - 1][z][y].type == BlockType::Air) ||
                    (x == 15 || m_blocks[x + 1][z][y].type == BlockType::Air) ||
                    (y == 0 || m_blocks[x][z][y - 1].type == BlockType::Air) ||
                    (y == 255 || m_blocks[x][z][y + 1].type == BlockType::Air) ||
                    (z == 0 || m_blocks[x][z - 1][y].type == BlockType::Air) ||
                    (z == 15 || m_blocks[x][z + 1][y].type == BlockType::Air);

                if (!shouldRender) continue;

                const Mesh& blockMesh = BlockMeshFactory::GetBlockMesh(block);
                const auto& vertices = blockMesh.GetVertices();
                const auto& indices = blockMesh.GetIndices();

                for (const auto& vertex : vertices) {
                    combinedVertices.emplace_back(vertex);
                    auto& v = combinedVertices.back();
                    v.position.x += x + m_x * 16;
                    v.position.y += y;
                    v.position.z += z + m_z * 16;
                }

                for (unsigned int index : indices) {
                    combinedIndices.emplace_back(index + vertexOffset);
                }

                vertexOffset += static_cast<unsigned int>(vertices.size());
            }
        }
    }

    if (!combinedVertices.empty() && !combinedIndices.empty()) {
        mesh->Create(combinedVertices, combinedIndices);
        mesh->SetupMesh();
        std::cout << "ы\n";
    }
}