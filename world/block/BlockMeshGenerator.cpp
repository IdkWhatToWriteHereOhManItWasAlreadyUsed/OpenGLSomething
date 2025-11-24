/*

    0   1
    3   2    


    надо так стремитьс€ каждую грань везд
    пор€док     // 0 3 1   1 3 2
    // 0 3 1   1 3 2
    cubeVertices =
    {
        // Back face (z = -0.5f) 
        {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f}},        // TR
        {{-0.5f,  0.5f, -0.5f}, {0.0625f, 0.0f}},     // TL
        {{-0.5f, -0.5f, -0.5f}, {0.0625f, 0.0625f}},  // BL
        {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0625f}},     // BR

        // Front face (z = 0.5f) 
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}},        // TL
        {{ 0.5f,  0.5f,  0.5f}, {0.0625f, 0.0f}},     // TR
        {{ 0.5f, -0.5f,  0.5f}, {0.0625f, 0.0625f}},  // BR
        {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0625f}},     // BL

        // Top face (y = 0.5f)
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f}},        // BL (far left)
        {{ 0.5f,  0.5f, -0.5f}, {0.0625f, 0.0f}},     // BR (far right)
        {{ 0.5f,  0.5f,  0.5f}, {0.0625f, 0.0625f}},  // TR (near right)
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0625f}},     // TL (near left)

        // Bottom face (y = -0.5f)
        {{-0.5f,  -0.5f,  0.5f}, {0.0f, 0.0f}},       // TL
        {{ 0.5f,  -0.5f,  0.5f}, {0.0625f, 0.0f}},    // TR
        {{ 0.5f,  -0.5f, -0.5f}, {0.0625f, 0.0625f}}, // BR
        {{-0.5f,  -0.5f, -0.5f}, {0.0f, 0.0625f}},    // BL

        // Left face (x = -0.5f)
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f}},        // TL
        {{-0.5f,  0.5f,  0.5f}, {0.0625f, 0.0f}},     // TR
        {{-0.5f, -0.5f,  0.5f}, {0.0625f, 0.0625f}},  // BR
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0625f}},     // BL

        // Right face (x = 0.5f)
        {{ 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}},        // TL
        {{ 0.5f,  0.5f, -0.5f}, {0.0625f, 0.0f}},     // TR
        {{ 0.5f, -0.5f, -0.5f}, {0.0625f, 0.0625f}},  // BR
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0625f}},     // BL

    };
*/



#include "BlockMeshGenerator.h"
#include "BlocksManager.h"
#include <array>
#include <iostream>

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
    std::vector<Vertex> blockVertices;
    std::vector<unsigned int> blockIndices;

    if (!block.blockInfo)
        return std::pair(blockVertices, blockIndices);

    const Geometry* geometry = BlocksManager::GetGeometryForBlockType(block.blockInfo);
    if (!geometry)
        return std::pair(blockVertices, blockIndices);

    if (geometry->geometry_type == "air")
        return std::pair(blockVertices, blockIndices);

    std::array<const Block*, 6> neighbors = { back, front, top, bottom, left, right };
    std::array<std::string, 6> faceNames = { "back_face", "front_face", "top_face", "bottom_face", "left_face", "right_face" };

    unsigned int vertexOffset = 0;
    int facesAdded = 0;

    // —труктура дл€ отслеживани€ добавленных граней
    struct AddedFace {
        std::string name;
        size_t startVertex;
        size_t vertexCount;
    };
    std::vector<AddedFace> addedFaces;

    for (size_t i = 0; i < faceNames.size(); ++i)
    {
        const std::string& faceName = faceNames[i];
        const Block* neighbor = neighbors[i];

        bool shouldCull = false;
        if (neighbor && neighbor->getName() != "air")
        {
            for (const auto& cullFace : geometry->can_cull_faces)
            {
                if (cullFace == faceName)
                {
                    shouldCull = true;
                    break;
                }
            }
        }

        if (shouldCull)
            continue;

        for (const auto& face : geometry->faces)
        {
            if (face.name == faceName)
            {
                size_t startVertex = blockVertices.size();

                for (const auto& vertex : face.vertices)
                {
                    blockVertices.push_back(vertex);
                }

                for (const auto& index : face.indices)
                {
                    blockIndices.push_back(vertexOffset + index);
                }

                vertexOffset += face.vertices.size();
                facesAdded++;

                // —охран€ем информацию о добавленной грани
                addedFaces.push_back({ faceName, startVertex, face.vertices.size() });
                break;
            }
        }
    }

    // ѕримен€ем текстуры к добавленным гран€м
    for (const auto& addedFace : addedFaces)
    {
        // Ќаходим текстуру дл€ этой грани из BlockInfo
        int texture_x = 0;
        int texture_z = 0;
        for (const auto& blockFace : block.blockInfo->faces)
        {
            if (blockFace.face_name == addedFace.name)
            {
                texture_x = blockFace.texture_x;
                texture_z = blockFace.texture_z;
                break;
            }
        }

        // ѕримен€ем текстуры к вершинам этой грани
        for (size_t j = 0; j < addedFace.vertexCount; ++j)
        {
            Vertex& vertex = blockVertices[addedFace.startVertex + j];
            vertex.TexCoords.x = (texture_x * 0.0625f) + (vertex.TexCoords.x);
            vertex.TexCoords.y = (texture_z * 0.0625f) + (vertex.TexCoords.y);
        }
    }

    return std::pair(blockVertices, blockIndices);
}


//#include "BlockMeshGenerator.h"
/*
std::vector<Vertex> BlockMeshGenerator::cubeVertices;
std::vector<unsigned int> BlockMeshGenerator::cubeIndices;
bool BlockMeshGenerator::isInitialized = false;*/


/*

    0   1
    3   2


    надо так стремитьс€ каждую грань везд
    пор€док     // 0 3 1   1 3 2
*/
/*
void Initialize()
{
    // 0 3 1   1 3 2
    cubeVertices =
    {
        // Back face (z = -0.5f) 
        {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f}},        // TR
        {{-0.5f,  0.5f, -0.5f}, {0.0625f, 0.0f}},     // TL
        {{-0.5f, -0.5f, -0.5f}, {0.0625f, 0.0625f}},  // BL
        {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0625f}},     // BR

        // Front face (z = 0.5f) 
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}},        // TL
        {{ 0.5f,  0.5f,  0.5f}, {0.0625f, 0.0f}},     // TR
        {{ 0.5f, -0.5f,  0.5f}, {0.0625f, 0.0625f}},  // BR
        {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0625f}},     // BL

        // Top face (y = 0.5f)
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f}},        // BL (far left)
        {{ 0.5f,  0.5f, -0.5f}, {0.0625f, 0.0f}},     // BR (far right)
        {{ 0.5f,  0.5f,  0.5f}, {0.0625f, 0.0625f}},  // TR (near right)
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0625f}},     // TL (near left)

        // Bottom face (y = -0.5f)
        {{-0.5f,  -0.5f,  0.5f}, {0.0f, 0.0f}},       // TL
        {{ 0.5f,  -0.5f,  0.5f}, {0.0625f, 0.0f}},    // TR
        {{ 0.5f,  -0.5f, -0.5f}, {0.0625f, 0.0625f}}, // BR
        {{-0.5f,  -0.5f, -0.5f}, {0.0f, 0.0625f}},    // BL

        // Left face (x = -0.5f)
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f}},        // TL
        {{-0.5f,  0.5f,  0.5f}, {0.0625f, 0.0f}},     // TR
        {{-0.5f, -0.5f,  0.5f}, {0.0625f, 0.0625f}},  // BR
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0625f}},     // BL

        // Right face (x = 0.5f)
        {{ 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}},        // TL
        {{ 0.5f,  0.5f, -0.5f}, {0.0625f, 0.0f}},     // TR
        {{ 0.5f, -0.5f, -0.5f}, {0.0625f, 0.0625f}},  // BR
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0625f}},     // BL

    };
}
*/
