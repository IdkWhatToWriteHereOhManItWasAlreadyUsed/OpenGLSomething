#include "BlockMeshGenerator.h"
#include <array>


std::vector<Vertex> BlockMeshGenerator::cubeVertices;
std::vector<unsigned int> BlockMeshGenerator::cubeIndices;
bool BlockMeshGenerator::isInitialized = false;

void BlockMeshGenerator::Initialize()
{
    if (isInitialized) return;
    /*
    cubeVertices =
    {
        // Back face (z = -0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}}, // BL - 0
        {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}}, // BR - 1
        {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}}, // TR - 2
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}}, // TL - 3

        // Front face (z = 0.5f) - Порядок: BL, TL, TR, BR (инвертирован)
        {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}}, // BL - 4
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f}}, // TL (старая 7) - 5
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f}}, // TR - 6
        {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}}, // BR (старая 5) - 7

        // Left face (x = -0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}}, // BL - 8
        {{-0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}}, // BR - 9
        {{-0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}}, // TR - 10
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f}}, // TL - 11

        // Right face (x = 0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}}, // BL - 12
        {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}}, // BR - 13
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f}}, // TR - 14
        {{ 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}}, // TL - 15

        // Bottom face (y = -0.5f) - Порядок: BL, TL, TR, BR (инвертирован)
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 1.0f}}, // BL - 16
        {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}}, // TL (старая 19) - 17
        {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}}, // TR - 18
        {{ 0.5f, -0.5f, -0.5f}, {1.0f, 1.0f}}, // BR (старая 17) - 19

        // Top face (y = 0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}}, // BL - 20
        {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}}, // BR - 21
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f}}, // TR - 22
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}}, // TL - 23
    };*/

    cubeVertices =
    {
        // Back face (z = -0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{-0.5f, -0.5f, -0.5f}, {0.1875f, 0.9375f}}, // BL - 0
        {{ 0.5f, -0.5f, -0.5f}, {0.25f, 0.9375f}}, // BR - 1
        {{ 0.5f,  0.5f, -0.5f}, {0.25f, 1.0f}}, // TR - 2
        {{-0.5f,  0.5f, -0.5f}, {0.1875f, 1.0f}}, // TL - 3

        // Front face (z = 0.5f) - Порядок: BL, TL, TR, BR (инвертирован)
        {{-0.5f, -0.5f,  0.5f}, {0.1875f, 0.9375f}}, // BL - 4
        {{-0.5f,  0.5f,  0.5f}, {0.1875f, 1.0f}}, // TL (старая 7) - 5
        {{ 0.5f,  0.5f,  0.5f}, {0.25f, 1.0f}}, // TR - 6
        {{ 0.5f, -0.5f,  0.5f}, {0.25f, 0.9375f}}, // BR (старая 5) - 7

        // Left face (x = -0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{-0.5f, -0.5f,  0.5f}, {0.1875f, 0.9375f}}, // BL - 8
        {{-0.5f, -0.5f, -0.5f}, {0.25f, 0.9375f}}, // BR - 9
        {{-0.5f,  0.5f, -0.5f}, {0.25f, 1.0f}}, // TR - 10
        {{-0.5f,  0.5f,  0.5f}, {0.1875f, 1.0f}}, // TL - 11

        // Right face (x = 0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{ 0.5f, -0.5f, -0.5f}, {0.1875f, 0.9375f}}, // BL - 12
        {{ 0.5f, -0.5f,  0.5f}, {0.25f, 0.9375f}}, // BR - 13
        {{ 0.5f,  0.5f,  0.5f}, {0.25f, 1.0f}}, // TR - 14
        {{ 0.5f,  0.5f, -0.5f}, {0.1875f, 1.0f}}, // TL - 15

        // Bottom face (y = -0.5f) - Порядок: BL, TL, TR, BR (инвертирован)
        {{-0.5f, -0.5f, -0.5f}, {0.125f, 1.0f}}, // BL - 16
        {{-0.5f, -0.5f,  0.5f}, {0.125f, 0.9375f}}, // TL (старая 19) - 17
        {{ 0.5f, -0.5f,  0.5f}, {0.1875f, 0.9375f}}, // TR - 18
        {{ 0.5f, -0.5f, -0.5f}, {0.1875f, 1.0f}}, // BR (старая 17) - 19

        // Top face (y = 0.5f) - Порядок: BL, BR, TR, TL (стандартный)
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}}, // BL - 20
        {{ 0.5f,  0.5f, -0.5f}, {0.0625f, 1.0f}}, // BR - 21
        {{ 0.5f,  0.5f,  0.5f}, {0.0625f, 0.9375f}}, // TR - 22
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.9375f}}, // TL - 23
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
        back && back->isSolid,
        front && front->isSolid,
        left && left->isSolid,
        right && right->isSolid,
        bottom && bottom->isSolid,
        top && top->isSolid
    };

    unsigned int vertexOffset = 0;

    for (int face = 0; face < 6; ++face) {
        if (excludeFace[face]) {
            continue;
        }

        int vertexBaseIndex = face * 4;

        // Добавляем 4 вершины грани (в порядке BL, BR, TR, TL)
        for (int i = 0; i < 4; ++i) {
            Vertex vertex = cubeVertices[vertexBaseIndex + i];

            // Если block.id равно 2, то для всех граней используем текстуру нижней грани
            if (block.id == 2) {
                // Берем текстурные координаты из нижней грани (индексы 16-19)
                vertex.TexCoords = cubeVertices[16 + i].TexCoords;
            }

            blockVertices.push_back(vertex);
        }

        // Добавляем индексы для CCW треугольников
        // Порядок вершин в буфере: BL(0), BR(1), TR(2), TL(3)
        // CCW треугольники: BL-TR-BR (0,2,1) и BL-TL-TR (0,3,2)
        blockIndices.push_back(vertexOffset + 0); // BL
        blockIndices.push_back(vertexOffset + 2); // TR
        blockIndices.push_back(vertexOffset + 1); // BR

        blockIndices.push_back(vertexOffset + 0); // BL
        blockIndices.push_back(vertexOffset + 3); // TL
        blockIndices.push_back(vertexOffset + 2); // TR

        vertexOffset += 4;
    }

    return std::pair(blockVertices, blockIndices);
}