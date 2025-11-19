#pragma once
#include <vector>
#include <array>
#include <renderer/Mesh.h>
#include "Block.h"

class BlockMeshGenerator
{
    // WIP. Всякие загрузки мешей из файла и бла бла бла
public:
    static std::vector<Vertex> cubeVertices;
    static std::vector<unsigned int> cubeIndices;
    static bool isInitialized;
private:
    static void Initialize();

public:
    static std::pair<std::vector<Vertex>, std::vector<GLuint>> GetBlockMeshData(
        const Block& block,
        const Block* back,
        const Block* front,
        const Block* left,
        const Block* right,
        const Block* bottom,
        const Block* top
    );

};
