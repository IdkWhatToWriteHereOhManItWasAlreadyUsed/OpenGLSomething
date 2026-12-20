#include <world/chunk/generation/ChunkGenerator.hpp>
#include <algorithm>
#include <world/chunk/model/Chunk.hpp>
#include <world/chunk/ChunkInstance.hpp>
#include <random>
#include <functional>

PerlinNoise ChunkGenerator::m_noise;
std::unordered_map<std::string, const BlockInfo*> ChunkGenerator::m_blockCache;

// Список природных блоков для генерации
const std::vector<std::string> NATURAL_BLOCKS = {
    "dirt",
    "stone",
    "grass_block",
    "sand",
    "oak_wood",
    "leaves",
    "coal_ore",
    "iron_ore",
    "gold_ore",
    "diamond_ore",
    "bedrock",
    "short_grass",
    "tulip",
    "dandelion",
    "dead_bush",
    "sugar_cane"
};

// Растительность с вероятностями появления
const std::vector<std::pair<std::string, float>> VEGETATION = {
    {"short_grass", 0.3f},
    {"tulip", 0.05f},
    {"dandelion", 0.05f},
    {"dead_bush", 0.02f}
};

void ChunkGenerator::InitializeBlocks()
{
    m_blockCache.clear();

    for (const auto& blockName : NATURAL_BLOCKS)
    {
        const BlockInfo* info = BlocksManager::GetBlockInfoByName(blockName);
        if (info)
        {
            m_blockCache[blockName] = info;
        }
    }
}

const BlockInfo* ChunkGenerator::GetBlockInfo(const std::string& name)
{
    /*
    auto it = m_blockCache.find(name);
    if (it != m_blockCache.end())
    {
        return it->second;
    }
    */
    // Если блока нет в кэше, получаем его из менеджера
    const BlockInfo* info = BlocksManager::GetBlockInfoByName(name);
    if (info)
    {
        //m_blockCache[name] = info;
    }
    return info;
}

Block ChunkGenerator::GetBlock(const std::string& name)
{
    const BlockInfo* info = GetBlockInfo(name);
    if (info)
    {
        return Block(info);
    }
    return Block(GetBlockInfo("air")); // Возвращаем воздух для неизвестных блоков
}

bool ChunkGenerator::IsNaturalBlock(const std::string& name)
{
    return std::find(NATURAL_BLOCKS.begin(), NATURAL_BLOCKS.end(), name) != NATURAL_BLOCKS.end();
}

void ChunkGenerator::GenerateChunk(ChunkInstance& chunk)
{
    const int worldX = chunk.GetChunkX() * CHUNK_LENGTH;
    const int worldZ = chunk.GetChunkZ() * CHUNK_WIDTH;

    // Сначала очищаем чанк воздухом
    Block airBlock = GetBlock("air");
    for (int x = 0; x < CHUNK_LENGTH; ++x)
    {
        for (int y = 0; y < CHUNK_HEIGHT; ++y)
        {
            for (int z = 0; z < CHUNK_WIDTH; ++z)
            {
                chunk.SetBlock(x, y, z, airBlock);
            }
        }
    }

    // Генерация слоя бедрока
    GenerateBedrockLayer(chunk);

    // Генерация рельефа
    GenerateTerrain(chunk, worldX, worldZ);

    // Генерация руд
    GenerateOres(chunk, worldX, worldZ);

    // Генерация растительности на поверхности
    GenerateVegetation(chunk, worldX, worldZ);
}

void ChunkGenerator::GenerateBedrockLayer(ChunkInstance& chunk)
{
    Block bedrockBlock = GetBlock("bedrock");
    Block stoneBlock = GetBlock("stone");

    // Инициализируем RNG с seed на основе координат чанка
    std::mt19937 rng(static_cast<unsigned int>(
        std::hash<int>()(chunk.GetChunkX()) ^
        std::hash<int>()(chunk.GetChunkZ()) * 31));
    std::uniform_int_distribution<> dist(0, 2);

    // Самый нижний слой - сплошной бедрок
    for (int x = 0; x < CHUNK_LENGTH; ++x)
    {
        for (int z = 0; z < CHUNK_WIDTH; ++z)
        {
            chunk.SetBlock(x, 0, z, bedrockBlock);

            // Следующие 3 слоя с вероятностью 1/3
            for (int y = 1; y <= 3; ++y)
            {
                if (dist(rng) == 0) // Вероятность 1/3
                {
                    chunk.SetBlock(x, y, z, bedrockBlock);
                }
                else
                {
                    chunk.SetBlock(x, y, z, stoneBlock);
                }
            }
            // Перемешиваем для каждого столбца
            rng.discard(1);
        }
    }
}

void ChunkGenerator::GenerateTerrain(ChunkInstance& chunk, int worldX, int worldZ)
{
    // Получаем блоки
    Block dirtBlock = GetBlock("dirt");
    Block stoneBlock = GetBlock("stone");
    Block grassBlock = GetBlock("grass_block");
    Block sandBlock = GetBlock("sand");
    Block oakWoodBlock = GetBlock("oak_wood");
    Block leavesBlock = GetBlock("leaves");

    // Параметры генерации рельефа
    const double baseScale = 0.01;
    const double detailScale = 0.05;
    const double mountainScale = 0.003;
    const int baseHeight = 40;
    const int amplitude = 25;
    const int mountainAmplitude = 15;

    // RNG для случайных элементов
    std::mt19937 rng(static_cast<unsigned int>(
        std::hash<int>()(worldX) ^
        std::hash<int>()(worldZ) * 31));
    std::uniform_real_distribution<> dist(0.0, 1.0);

    for (int x = 0; x < CHUNK_LENGTH; ++x)
    {
        for (int z = 0; z < CHUNK_WIDTH; ++z)
        {
            int globalX = worldX + x;
            int globalZ = worldZ + z;

            // Базовый шум для высоты
            double baseNoise = m_noise.octave2D_01(
                globalX * baseScale,
                globalZ * baseScale,
                4, 0.5);

            // Детальный шум для неровностей
            double detailNoise = m_noise.noise2D_01(
                globalX * detailScale,
                globalZ * detailScale);

            // Горный шум для больших образований
            double mountainNoise = m_noise.octave2D_01(
                globalX * mountainScale,
                globalZ * mountainScale,
                2, 0.7);

            // Комбинируем шумы
            double combinedNoise = baseNoise * 0.6 +
                detailNoise * 0.3 +
                mountainNoise * 0.1;

            // Вычисляем высоту рельефа
            int terrainHeight = baseHeight +
                static_cast<int>(combinedNoise * amplitude) +
                static_cast<int>(mountainNoise * mountainAmplitude);

            // Ограничиваем высоту в пределах чанка
            terrainHeight = std::max(4, std::min(terrainHeight, CHUNK_HEIGHT - 1));

            // Определяем тип местности (биом) по другому шуму
            double biomeNoise = m_noise.noise2D_01(
                globalX * 0.002,
                globalZ * 0.002);

            bool isDesert = biomeNoise < 0.3;
            bool isForest = biomeNoise > 0.7;

            // Генерируем столбец блоков
            for (int y = 4; y <= terrainHeight; y++)
            {
                if (y == terrainHeight) // Поверхность
                {
                    if (isDesert)
                    {
                        chunk.SetBlock(x, y, z, sandBlock);
                    }
                    else
                    {
                        chunk.SetBlock(x, y, z, grassBlock);

                        // Под травой - земля
                        if (y > 4)
                        {
                            chunk.SetBlock(x, y - 1, z, dirtBlock);
                        }
                    }
                }
                else if (y > terrainHeight - 5) // Несколько блоков под поверхностью
                {
                    if (isDesert)
                    {
                        chunk.SetBlock(x, y, z, sandBlock);
                    }
                    else
                    {
                        chunk.SetBlock(x, y, z, dirtBlock);
                    }
                }
                else // Глубокая земля/камень
                {
                    chunk.SetBlock(x, y, z, stoneBlock);
                }
            }

            // Генерация деревьев в лесах
            if (isForest && terrainHeight > 10)
            {
                double treeNoise = m_noise.noise2D_01(
                    globalX * 0.1,
                    globalZ * 0.1);

                if (treeNoise > 0.85 && dist(rng) > 0.7) // Вероятность дерева
                {
                    GenerateTree(chunk, x, terrainHeight + 1, z, rng);
                }
            }
        }
    }
}

void ChunkGenerator::GenerateTree(ChunkInstance& chunk, int x, int baseY, int z, std::mt19937& rng)
{
    Block oakWoodBlock = GetBlock("oak_wood");
    Block leavesBlock = GetBlock("leaves");

    std::uniform_int_distribution<> heightDist(4, 6);
    int treeHeight = heightDist(rng);

    // Ствол
    for (int y = 0; y < treeHeight; y++)
    {
        if (baseY + y < CHUNK_HEIGHT)
        {
            chunk.SetBlock(x, baseY + y, z, oakWoodBlock);
        }
    }

    // Листва
    int leavesStart = baseY + treeHeight - 2;
    int leavesEnd = baseY + treeHeight + 1;

    for (int ly = leavesStart; ly <= leavesEnd; ly++)
    {
        if (ly >= CHUNK_HEIGHT) continue;

        for (int lx = -2; lx <= 2; lx++)
        {
            for (int lz = -2; lz <= 2; lz++)
            {
                // Пропускаем углы для более естественной формы
                if ((abs(lx) == 2 && abs(lz) == 2) && ly == leavesEnd)
                    continue;

                if (x + lx >= 0 && x + lx < CHUNK_LENGTH &&
                    z + lz >= 0 && z + lz < CHUNK_WIDTH)
                {
                    // На верхнем слое делаем меньше листвы
                    if (ly == leavesEnd && (abs(lx) > 1 || abs(lz) > 1))
                        continue;

                    chunk.SetBlock(x + lx, ly, z + lz, leavesBlock);
                }
            }
        }
    }
}

void ChunkGenerator::GenerateOres(ChunkInstance& chunk, int worldX, int worldZ)
{
    Block stoneBlock = GetBlock("stone");
    Block coalOreBlock = GetBlock("coal_ore");
    Block ironOreBlock = GetBlock("iron_ore");
    Block goldOreBlock = GetBlock("gold_ore");
    Block diamondOreBlock = GetBlock("diamond_ore");

    // Разные типы руд на разных высотах с разной частотой
    struct OreType {
        Block block;
        int minY;
        int maxY;
        double frequency;
        int clusterSize;
    };

    std::vector<OreType> ores = {
        {coalOreBlock, 5, 60, 0.02, 10},
        {ironOreBlock, 5, 40, 0.015, 8},
        {goldOreBlock, 5, 20, 0.008, 5},
        {diamondOreBlock, 5, 15, 0.004, 3}
    };

    std::mt19937 rng(static_cast<unsigned int>(
        std::hash<int>()(worldX) ^
        std::hash<int>()(worldZ) * 31));
    std::uniform_real_distribution<> dist(0.0, 1.0);
    std::uniform_int_distribution<> clusterDist(3, 8);

    for (const auto& ore : ores)
    {
        for (int x = 0; x < CHUNK_LENGTH; ++x)
        {
            for (int z = 0; z < CHUNK_WIDTH; ++z)
            {
                // Используем 3D шум для генерации руд
                double noise = m_noise.noise3D_01(
                    (worldX + x) * 0.1,
                    ore.minY * 0.1,
                    (worldZ + z) * 0.1);

                if (noise < ore.frequency)
                {
                    // Определяем высоту для руды
                    std::uniform_int_distribution<> heightDist(ore.minY, ore.maxY);
                    int oreY = heightDist(rng);

                    if (oreY >= CHUNK_HEIGHT) continue;

                    // Проверяем, что на этой позиции камень
                    Block* currentBlock = chunk.GetBlock(x, oreY, z);
                    if (currentBlock->getName() == "stone")
                    {
                        // Создаем кластер руды
                        int clusterSize = clusterDist(rng);
                        for (int cx = -1; cx <= 1; cx++)
                        {
                            for (int cy = -1; cy <= 1; cy++)
                            {
                                for (int cz = -1; cz <= 1; cz++)
                                {
                                    if (dist(rng) < 0.7 && clusterSize > 0)
                                    {
                                        int nx = x + cx;
                                        int ny = oreY + cy;
                                        int nz = z + cz;

                                        if (nx >= 0 && nx < CHUNK_LENGTH &&
                                            ny >= ore.minY && ny <= ore.maxY && ny < CHUNK_HEIGHT &&
                                            nz >= 0 && nz < CHUNK_WIDTH)
                                        {
                                            Block* neighborBlock = chunk.GetBlock(nx, ny, nz);
                                            if (neighborBlock->getName() == "stone")
                                            {
                                                chunk.SetBlock(nx, ny, nz, ore.block);
                                                clusterSize--;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void ChunkGenerator::GenerateVegetation(ChunkInstance& chunk, int worldX, int worldZ)
{
    Block airBlock = GetBlock("air");
    Block grassBlock = GetBlock("grass_block");
    Block sandBlock = GetBlock("sand");

    std::mt19937 rng(static_cast<unsigned int>(
        std::hash<int>()(worldX) ^
        std::hash<int>()(worldZ) * 31));
    std::uniform_real_distribution<> dist(0.0, 1.0);

    for (int x = 0; x < CHUNK_LENGTH; ++x)
    {
        for (int z = 0; z < CHUNK_WIDTH; ++z)
        {
            int globalX = worldX + x;
            int globalZ = worldZ + z;

            // Получаем блок поверхности
            int surfaceY = -1;
            for (int y = CHUNK_HEIGHT - 1; y >= 0; y--)
            {
                Block* block = chunk.GetBlock(x, y, z);
                if (block->getName() != "air")
                {
                    surfaceY = y;
                    break;
                }
            }

            if (surfaceY <= 0 || surfaceY >= CHUNK_HEIGHT - 1)
                continue;

            Block* surfaceBlock = chunk.GetBlock(x, surfaceY, z);

            // Определяем тип местности для растительности
            double biomeNoise = m_noise.noise2D_01(
                globalX * 0.003,
                globalZ * 0.003);

            bool isGrass = surfaceBlock->getName() == "grass_block";
            bool isSand = surfaceBlock->getName() == "sand";

            if (isGrass)
            {
                // Шум для распределения растительности
                double vegNoise = m_noise.noise2D_01(
                    globalX * 0.05,
                    globalZ * 0.05);

                // Генерация обычной травы и цветов
                for (const auto& [plantName, probability] : VEGETATION)
                {
                    if (vegNoise < probability && dist(rng) < 0.3)
                    {
                        // Проверяем, что над поверхностью воздух
                        Block* aboveBlock = chunk.GetBlock(x, surfaceY + 1, z);
                        if (aboveBlock->getName() == "air")
                        {
                            chunk.SetBlock(x, surfaceY + 1, z, GetBlock(plantName));
                            break; // Только одно растение на блок
                        }
                    }
                }

                // Сахарный тростник возле воды
                if (biomeNoise > 0.4 && biomeNoise < 0.45)
                {
                    // Проверяем соседние блоки на наличие воды (в будущем)
                    // Пока просто случайная генерация
                    if (dist(rng) < 0.02)
                    {
                        Block* aboveBlock = chunk.GetBlock(x, surfaceY + 1, z);
                        if (aboveBlock->getName() == "air")
                        {
                            int caneHeight = 2 + static_cast<int>(dist(rng) * 3);
                            Block sugarCaneBlock = GetBlock("sugar_cane");
                            for (int h = 0; h < caneHeight && surfaceY + 1 + h < CHUNK_HEIGHT; h++)
                            {
                                chunk.SetBlock(x, surfaceY + 1 + h, z, sugarCaneBlock);
                            }
                        }
                    }
                }
            }
            else if (isSand)
            {
                // Мертвый куст в пустыне
                if (biomeNoise < 0.3 && dist(rng) < 0.01)
                {
                    Block* aboveBlock = chunk.GetBlock(x, surfaceY + 1, z);
                    if (aboveBlock->getName() == "air")
                    {
                        chunk.SetBlock(x, surfaceY + 1, z, GetBlock("dead_bush"));
                    }
                }
            }
        }
    }
}