#include "BlockMeshGenerator.h"

std::vector<Vertex> BlockMeshGenerator::cubeVertices;
std::vector<unsigned int> BlockMeshGenerator::cubeIndices;
bool BlockMeshGenerator::isInitialized = false;

void BlockMeshGenerator::Initialize()
{
    if (isInitialized) return;
    {
        cubeVertices =
        {
            // Back face (face 0) - нормаль (0,0,-1)
            {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, // 0
            {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0625f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, // 1
            {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0625f, 0.0625f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, // 2
            {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0625f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, // 3

            // Front face (face 1) - нормаль (0,0,1)
            {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, // 4
            {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0625f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, // 5
            {{ 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {0.0625f, 0.0625f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, // 6
            {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {0.0625f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, // 7

            // Left face (face 2) - нормаль (-1,0,0)
            {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}}, // 8
            {{-0.5f, -0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0625f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}}, // 9
            {{-0.5f,  0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0625f, 0.0625f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}}, // 10
            {{-0.5f,  0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0625f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}}, // 11

            // Right face (face 3) - нормаль (1,0,0)
            {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}}, // 12
            {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0625f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}}, // 13
            {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}, {0.0625f, 0.0625f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}}, // 14
            {{ 0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0625f, 0.0f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f, 0.0f}}, // 15

            // Bottom face (face 4) - нормаль (0,-1,0)
            {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, // 16
            {{-0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0625f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, // 17
            {{ 0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {0.0625f, 0.0625f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, // 18
            {{ 0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0625f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, // 19

            // Top face (face 5) - нормаль (0,1,0)
            {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, // 20
            {{ 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0625f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, // 21
            {{ 0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {0.0625f, 0.0625f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}, // 22
            {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {0.0625f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}}
        };

        cubeIndices = {
            0, 1, 2,  0, 2, 3,
            4, 5, 6,  4, 6, 7,
            8, 9, 10, 8, 10, 11,
            12, 13, 14, 12, 14, 15,
            16, 17, 18, 16, 18, 19,
            20, 21, 22, 20, 22, 23
        };;
    }
}

Mesh BlockMeshGenerator::GetBlockMesh(
    const Block& block,
    const Block* back,
    const Block* front,
    const Block* left,
    const Block* right,
    const Block* bottom,
    const Block* top
)
{
    if (cubeIndices.empty())
    {
        BlockMeshGenerator::Initialize();
    }

    if (block.type == BlockType::Air)
        return Mesh();

    std::vector<Vertex> blockVertices;
    std::vector<unsigned int> blockIndices;

    // √рани: 0-3: Back, 4-7: Front, 8-11: Left, 12-15: Right, 16-19: Bottom, 20-23: Top
    std::array<bool, 6> exclude = {
        back && back->isSolid,
        front && front->isSolid,
        left && left->isSolid,
        right && right->isSolid,
        bottom && bottom->isSolid,
        top && top->isSolid
    };

    unsigned vertexOffset = 0;

    for (int face = 0; face < 6; ++face)
    {
        if (exclude[face])
            continue;

        int base = face * 4;
        // ƒобавл€ем вершины этой грани
        for (int i = 0; i < 4; ++i)
        {
            blockVertices.push_back(cubeVertices[(size_t)(base + i)]);
        }

        // ƒобавл€ем индексы (с учетом смещени€)
        blockIndices.insert(blockIndices.end(), {
            vertexOffset + 0,
            vertexOffset + 1,
            vertexOffset + 2,
            vertexOffset + 0,
            vertexOffset + 2,
            vertexOffset + 3
            });

        vertexOffset += 4;
    }

    if (blockVertices.empty())
        return Mesh();

    // “еперь передаЄм список присутствующих граней
    ApplyTextures(block, blockVertices, exclude);

    Mesh newMesh;
    newMesh.Create(blockVertices, blockIndices);
    return newMesh;
}

void BlockMeshGenerator::ApplyTextures(const Block& block, std::vector<Vertex>& vertices, const std::array<bool, 6>& exclude)
{
    // пока упрощенна€ верси€ по пон€тным причинам
    switch (block.id)
    {
    case 1:
    {
        int faceOffset = 0;
        if (!exclude[0]) { SetFaceTextureCoordinates(vertices, faceOffset, 3, 0); faceOffset += 4; }  // back
        if (!exclude[1]) { SetFaceTextureCoordinates(vertices, faceOffset, 3, 0); faceOffset += 4; }  // front
        if (!exclude[2]) { SetFaceTextureCoordinates(vertices, faceOffset, 3, 0); faceOffset += 4; }  // left
        if (!exclude[3]) { SetFaceTextureCoordinates(vertices, faceOffset, 3, 0); faceOffset += 4; }  // right
        if (!exclude[4]) { SetFaceTextureCoordinates(vertices, faceOffset, 2, 0); faceOffset += 4; }  // bottom
        if (!exclude[5]) { SetFaceTextureCoordinates(vertices, faceOffset, 0, 0); faceOffset += 4; }  // top
        break;
    }
    case 2:
    {
        int faceOffset = 0;
        if (!exclude[0]) { SetFaceTextureCoordinates(vertices, faceOffset, 2, 0); faceOffset += 4; }
        if (!exclude[1]) { SetFaceTextureCoordinates(vertices, faceOffset, 2, 0); faceOffset += 4; }
        if (!exclude[2]) { SetFaceTextureCoordinates(vertices, faceOffset, 2, 0); faceOffset += 4; }
        if (!exclude[3]) { SetFaceTextureCoordinates(vertices, faceOffset, 2, 0); faceOffset += 4; }
        if (!exclude[4]) { SetFaceTextureCoordinates(vertices, faceOffset, 2, 0); faceOffset += 4; }
        if (!exclude[5]) { SetFaceTextureCoordinates(vertices, faceOffset, 2, 0); faceOffset += 4; }
        break;
    }
    case 3:
    {
        break;
    }
    case 4:
    {
        break;
    }
    default:
        break;
    }
}

void BlockMeshGenerator::SetFaceTextureCoordinates(std::vector<Vertex>& vertices, int baseIndex, int texX, int texY)
{
    const float tileSize = 1.0f / 16.0f;
    const float offsetX = texX * tileSize;
    const float offsetY = (texY)*tileSize;

    const float uMin = offsetX;
    const float uMax = offsetX + tileSize;
    const float vMin = offsetY;
    const float vMax = offsetY + tileSize;

    // ѕримен€ем UV-координаты дл€ 4 вершин грани
    switch ((baseIndex / 4) % 6)  // определ€ем, кака€ грань по счЄту
    {
    case 0:  // Back
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMin, vMin);
        break;
    case 1:  // Front
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMin, vMin);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMax, vMax);
        break;
    case 2:  // Left
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMin, vMin);
        break;
    case 3:  // Right
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMin, vMin);
        break;
    case 4:  // Bottom
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMin, vMin);
        break;
    case 5:  // Top
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMin, vMin);
        break;
    }
}