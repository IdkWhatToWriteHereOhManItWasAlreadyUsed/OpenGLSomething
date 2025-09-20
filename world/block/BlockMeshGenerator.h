#pragma once
#include <vector>
#include "Block.h"

class BlockMeshGenerator
{
    // WIP. Всякие загрузки мешей из файла и бла бла бла
private:
    static std::vector<Vertex> cubeVertices;
    static std::vector<unsigned int> cubeIndices;

    BlockMeshGenerator();
    //
public:

    static Mesh GetBlockMesh(const Block& block);
private:
    // static void SetTextureCoordinates(std::vector<Vertex>& vertices, int texX, int texY);
    static void ApplyTextures(const Block& block, std::vector<Vertex>& vertices);
    static void SetFaceTextureCoordinates(std::vector<Vertex>& vertices, int faceIndex, int texX, int texY);
};
