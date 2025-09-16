#include "Block.h"

std::vector<Vertex> BlockMeshFactory::cubeVertices;
std::vector<unsigned int> BlockMeshFactory::cubeIndices;

BlockMeshFactory::BlockMeshFactory()
{
    cubeVertices = {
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
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {0.0625f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}} };

    cubeIndices = {
        0, 1, 2,  0, 2, 3,
        4, 5, 6,  4, 6, 7,
        8, 9, 10, 8, 10, 11,
        12, 13, 14, 12, 14, 15,
        16, 17, 18, 16, 18, 19,
        20, 21, 22, 20, 22, 23
    };;
}

Mesh BlockMeshFactory::GetBlockMesh(const Block& block)
{
    // WIP
    if (cubeIndices.empty())
    {
        BlockMeshFactory();
    }
    Mesh newMesh;
    std::vector<Vertex> blockVertices;
    switch (block.type)
    {
        case BlockType::Cube:
        {
            blockVertices = cubeVertices;
            ApplyTextures(block, blockVertices);
            newMesh.Create(blockVertices, cubeIndices);
            return newMesh;
            break;
        }
        case BlockType::HalfCube:
        {
            //
        }
        case BlockType::Plant:
        {
            //
        }
        case BlockType::Air:
        {
            break;
        }
        default:
            break;
    }
    return newMesh;
}

void BlockMeshFactory::ApplyTextures(const Block& block, std::vector<Vertex>& vertices)
{
    // пока упрощенная версия по понятным причинам
    switch (block.id)
    {
    case 1:
    {
        SetFaceTextureCoordinates(vertices, 0, 3, 0);
        SetFaceTextureCoordinates(vertices, 1, 3, 0);
        SetFaceTextureCoordinates(vertices, 2, 3, 0);
        SetFaceTextureCoordinates(vertices, 3, 3, 0);
        SetFaceTextureCoordinates(vertices, 4, 2, 0);
        SetFaceTextureCoordinates(vertices, 5, 0, 0);
        break;
    }
    case 2:
    {
        SetFaceTextureCoordinates(vertices, 0, 2, 0);
        SetFaceTextureCoordinates(vertices, 1, 2, 0);
        SetFaceTextureCoordinates(vertices, 2, 2, 0);
        SetFaceTextureCoordinates(vertices, 3, 2, 0);
        SetFaceTextureCoordinates(vertices, 4, 2, 0);
        SetFaceTextureCoordinates(vertices, 5, 2, 0);
         SetFaceTextureCoordinates(vertices, 4, 2, 0);
         break;
    }
    case 3:
    {
        //
    }
    case 4:
    {
        break;
    }
    default:
        break;
    }
}

void BlockMeshFactory::SetFaceTextureCoordinates(std::vector<Vertex>& vertices, int faceIndex, int texX, int texY)
// Индексация граней куба:
// 0 - Back face (задняя грань, z = -0.5f) - нормаль (0,0,-1)
// 1 - Front face (передняя грань, z = 0.5f) - нормаль (0,0,1)  
// 2 - Left face (левая грань, x = -0.5f) - нормаль (-1,0,0)
// 3 - Right face (правая грань, x = 0.5f) - нормаль (1,0,0)
// 4 - Bottom face (нижняя грань, y = -0.5f) - нормаль (0,-1,0)
// 5 - Top face (верхняя грань, y = 0.5f) - нормаль (0,1,0)

// Соответствие индексов в массиве вершин:
// 0-3: Back face (грани 0)
// 4-7: Front face (грани 1)  
// 8-11: Left face (грани 2)
// 12-15: Right face (грани 3)
// 16-19: Bottom face (грани 4)
// 20-23: Top face (грани 5)
{
    if (faceIndex < 0 || faceIndex > 5 || texX < 0 || texX > 15 || texY < 0 || texY > 15) {
        return;
    }

    const float tileSize = 1.0f / 16.0f;
    const float offsetX = texX * tileSize;
    const float offsetY = (texY) * tileSize;

    const float uMin = offsetX ;
    const float uMax = offsetX + tileSize;
    const float vMin = offsetY;
    const float vMax = offsetY + tileSize;

    int baseIndex = faceIndex * 4;


    switch (faceIndex)
    {
    case 0:
        vertices[baseIndex + 2].texCoords = glm::vec2(uMin, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 0].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMin, vMax);
        break;
    case 1:
        vertices[baseIndex + 2].texCoords = glm::vec2(uMin, vMin);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 0].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMin, vMax);
        break;
    case 2:
        vertices[baseIndex + 3].texCoords = glm::vec2(uMin, vMin);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 1].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        break;
    case 3:
        vertices[baseIndex + 1].texCoords = glm::vec2(uMin, vMin);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        break;
    case 4:
        vertices[baseIndex + 1].texCoords = glm::vec2(uMin, vMin);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        break;
    case 5:
        vertices[baseIndex + 1].texCoords = glm::vec2(uMin, vMin);
        vertices[baseIndex + 2].texCoords = glm::vec2(uMax, vMin);
        vertices[baseIndex + 3].texCoords = glm::vec2(uMax, vMax);
        vertices[baseIndex + 0].texCoords = glm::vec2(uMin, vMax);
        break;
     
    }
    
}



/*
void BlockMeshFactory::SetTextureCoordinates(std::vector<Vertex>& vertices, int texX, int texY)
{
    // Проверка корректности параметров
    if (texX < 0 || texX > 15 || texY < 0 || texY > 15) {
        std::cerr << "Texture coordinates out of range (0-15)" << std::endl;
        return;
    }

    // Размер одного квадрата в текстурных координатах (1/16 = 0.0625)
    const float tileSize = 1.0f / 16.0f;

    // Смещение для выбранного квадрата
    const float offsetX = texX * tileSize;
    const float offsetY = (15 - texY) * tileSize; // OpenGL переворачивает Y координату

    // Базовые текстурные координаты для одного квадрата
    glm::vec2 baseTexCoords[4] = {
        glm::vec2(0.0f, 0.0f),     // bottom-left
        glm::vec2(0.0f, tileSize), // top-left
        glm::vec2(tileSize, tileSize), // top-right
        glm::vec2(tileSize, 0.0f)  // bottom-right
    };

    // Обновляем текстурные координаты для всех вершин
    for (size_t i = 0; i < vertices.size(); i++) {
        // Определяем, какой тип вершины (по индексу в группах по 4)
        int faceVertexIndex = i % 4;

        // Обновляем текстурные координаты
        vertices[i].texCoords.x = offsetX + baseTexCoords[faceVertexIndex].x;
        vertices[i].texCoords.y = offsetY + baseTexCoords[faceVertexIndex].y;
    }
}
*/
