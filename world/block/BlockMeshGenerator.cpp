#include "BlockMeshGenerator.h"
#include <array>


std::vector<Vertex> BlockMeshGenerator::cubeVertices;
std::vector<unsigned int> BlockMeshGenerator::cubeIndices;
bool BlockMeshGenerator::isInitialized = false;


/*

    0   1
    3   2    


    надо так стремиться каждую грань везд
    порядок     // 0 3 1   1 3 2
*/

void BlockMeshGenerator::Initialize()
{
    if (isInitialized) return;
    // 0 3 1   1 3 2
    cubeVertices =
    {
        // Back face (z = -0.5f) 
   {{ 0.5f,  0.5f, -0.5f}, {0.125f, 0.0f}},        // TR (+2*0.0625)
   {{-0.5f,  0.5f, -0.5f}, {0.1875f, 0.0f}},     // TL (+2*0.0625)
   {{-0.5f, -0.5f, -0.5f}, {0.1875f, 0.0625f}},  // BL (+2*0.0625)
   {{ 0.5f, -0.5f, -0.5f}, {0.125f, 0.0625f}},     // BR (+2*0.0625)

   // Front face (z = 0.5f) 
   {{-0.5f,  0.5f,  0.5f}, {0.0625f, 0.0f}},        // TL (+1*0.0625)
   {{ 0.5f,  0.5f,  0.5f}, {0.125f, 0.0f}},     // TR (+1*0.0625)
   {{ 0.5f, -0.5f,  0.5f}, {0.125f, 0.0625f}},  // BR (+1*0.0625)
   {{-0.5f, -0.5f,  0.5f}, {0.0625f, 0.0625f}},     // BL (+1*0.0625)

   // Top face (y = 0.5f)
   {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f}},     // BL (far left)
   {{ 0.5f,  0.5f, -0.5f}, {0.0625f, 0.0f}},  // BR (far right)
   {{ 0.5f,  0.5f,  0.5f}, {0.0625f, 0.0625f}},     // TR (near right)
   {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0625f}},        // TL (near left)

   // Bottom face (y = -0.5f)
   {{-0.5f,  -0.5f,  0.5f}, {0.3125f, 0.0f}},        // TL (+5*0.0625)
   {{ 0.5f,  -0.5f,  0.5f}, {0.375f, 0.0f}},     // TR (+5*0.0625)
   {{ 0.5f,  -0.5f, -0.5f}, {0.375f, 0.0625f}},  // BR (+5*0.0625)
   {{-0.5f,  -0.5f, -0.5f}, {0.3125f, 0.0625f}},     // BL (+5*0.0625)

   // Left face (x = -0.5f)
   {{-0.5f,  0.5f, -0.5f}, {0.1875f, 0.0f}},        // TL (+3*0.0625)
   {{-0.5f,  0.5f,  0.5f}, {0.25f, 0.0f}},     // TR (+3*0.0625)
   {{-0.5f, -0.5f,  0.5f}, {0.25f, 0.0625f}},  // BR (+3*0.0625)
   {{-0.5f, -0.5f, -0.5f}, {0.1875f, 0.0625f}},     // BL (+3*0.0625)

   // Right face (x = 0.5f)
   {{ 0.5f,  0.5f,  0.5f}, {0.25f, 0.0f}},        // TL (+4*0.0625)
   {{ 0.5f,  0.5f, -0.5f}, {0.3125f, 0.0f}},     // TR (+4*0.0625)
   {{ 0.5f, -0.5f, -0.5f}, {0.3125f, 0.0625f}},  // BR (+4*0.0625)
   {{ 0.5f, -0.5f,  0.5f}, {0.25f, 0.0625f}},     // BL (+4*0.0625)



        /*
        // Front face (z = 0.5f) - Порядок: BL, TL, TR, BR (инвертирован)
        {{-0.5f, -0.5f,  0.5f}, {0.0625f, 0.0f}}, // BL - 4 (+0.0625)
        {{-0.5f,  0.5f,  0.5f}, {0.0625f, 0.0625f}}, // TL (старая 7) - 5 (+0.0625)
        {{ 0.5f,  0.5f,  0.5f}, {0.125f, 0.0625f}}, // TR - 6 (+0.0625)
        {{ 0.5f, -0.5f,  0.5f}, {0.125f, 0.0f}}, // BR (старая 5) - 7 (+0.0625)

        // Left face (x = -0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{-0.5f, -0.5f,  0.5f}, {0.1875f, 0.0f}}, // BL - 8 (+3*0.0625)
        {{-0.5f, -0.5f, -0.5f}, {0.25f, 0.0f}}, // BR - 9 (+3*0.0625)
        {{-0.5f,  0.5f, -0.5f}, {0.25f, 0.0625f}}, // TR - 10 (+3*0.0625)
        {{-0.5f,  0.5f,  0.5f}, {0.1875f, 0.0625f}}, // TL - 11 (+3*0.0625)

        // Right face (x = 0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{ 0.5f, -0.5f, -0.5f}, {0.25f, 0.0f}}, // BL - 12 (+4*0.0625)
        {{ 0.5f, -0.5f,  0.5f}, {0.3125f, 0.0f}}, // BR - 13 (+4*0.0625)
        {{ 0.5f,  0.5f,  0.5f}, {0.3125f, 0.0625f}}, // TR - 14 (+4*0.0625)
        {{ 0.5f,  0.5f, -0.5f}, {0.25f, 0.0625f}}, // TL - 15 (+4*0.0625)

        // Bottom face (y = -0.5f) - Порядок: BL, TL, TR, BR (инвертирован)
        {{-0.5f, -0.5f, -0.5f}, {0.3125f, 0.0625f}}, // BL - 16 (+5*0.0625)
        {{-0.5f, -0.5f,  0.5f}, {0.3125f, 0.0f}}, // TL (старая 19) - 17 (+5*0.0625)
        {{ 0.5f, -0.5f,  0.5f}, {0.375f, 0.0f}}, // TR - 18 (+5*0.0625)
        {{ 0.5f, -0.5f, -0.5f}, {0.375f, 0.0625f}}, // BR (старая 17) - 19 (+5*0.0625)

        // Top face (y = 0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0625f}}, // BL - 20 (без изменений)
        {{ 0.5f,  0.5f, -0.5f}, {0.0625f, 0.0625f}}, // BR - 21 (без изменений)
        {{ 0.5f,  0.5f,  0.5f}, {0.0625f, 0.0f}}, // TR - 22 (без изменений)
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}}, // TL - 23 (без изменений)*/
    };

    isInitialized = true;
}

std::pair<std::vector<Vertex>, std::vector<GLuint>> BlockMeshGenerator::GetBlockMeshData(
    const Block& block,
    const Block* back,
    const Block* front,
    const Block* left,
    const Block* right,
    const Block* bottom,
    const Block* top
)
{
    if (!isInitialized) {
        BlockMeshGenerator::Initialize();
    }


    std::vector<Vertex> blockVertices;
    std::vector<unsigned int> blockIndices;

    blockVertices.reserve(24);
    blockIndices.reserve(36);

    if (block.type == BlockType::Air) {
        return std::pair(blockVertices, blockIndices);
    }

    // Грани: 0: Back, 1: Front, 2: Left, 3: Right, 4: Bottom, 5: Top
    std::array<bool, 6> excludeFace = {
       back && back->isSolid,     // Back face (0-3)
       front && front->isSolid,   // Front face (4-7)
       top&& top->isSolid,       // Top face (8-11)
       bottom&& bottom->isSolid, // Bottom face (12-15)
       left && left->isSolid,     // Left face (20-23)
       right && right->isSolid   // Right face (16-19)
    };

    unsigned int vertexOffset = 0;

    for (int face = 0; face < 6; ++face) {
        if (excludeFace[face]) {
            continue;
        }

        int vertexBaseIndex = face * 4;

        // Добавляем 4 вершины грани (в порядке BL, BR, TR, TL)
        for (int i = 0; i < 4; ++i) {
            blockVertices.push_back(cubeVertices[vertexBaseIndex + i]);
        }

        // Добавляем индексы для CCW треугольников
        // Порядок вершин в буфере: BL(0), BR(1), TR(2), TL(3)
        // CCW треугольники: BL-TR-BR (0,2,1) и BL-TL-TR (0,3,2)
        blockIndices.push_back(vertexOffset + 0); // BL
        blockIndices.push_back(vertexOffset + 3); // TR
        blockIndices.push_back(vertexOffset + 1); // BR

        blockIndices.push_back(vertexOffset + 1); // BL
        blockIndices.push_back(vertexOffset + 3); // TL
        blockIndices.push_back(vertexOffset + 2); // TR

        vertexOffset += 4;
    }

    return std::pair(blockVertices, blockIndices);
}