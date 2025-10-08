#pragma once
#include <vector>
#include <array>
#include <renderer/Mesh.h>
#include "Block.h"

class BlockMeshGenerator
{
    // WIP. Всякие загрузки мешей из файла и бла бла бла
private:
    static std::vector<Vertex> cubeVertices;
    static std::vector<unsigned int> cubeIndices;
    static bool isInitialized;
private:
    static void Initialize();
    static void ApplyTextures(const Block& block, std::vector<Vertex>& vertices, const std::array<bool, 6>& exclude);
    static void SetFaceTextureCoordinates(std::vector<Vertex>& vertices, int faceIndex, int texX, int texY);

public:
    static Mesh GetBlockMesh(
        const Block& block,
        const Block* back,
        const Block* front,
        const Block* left,
        const Block* right,
        const Block* bottom,
        const Block* top
    );

};
