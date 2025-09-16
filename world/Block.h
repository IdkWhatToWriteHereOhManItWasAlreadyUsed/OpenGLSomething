#pragma once

#include "../renderer/Mesh.h"
#include <memory>

enum class BlockType {
    Air = 0,
    Cube,
    HalfCube,
    Plant
    // more block types
};

struct Block
{
    BlockType type;
    int id;
    // всякие другие свойства
};


class BlockMeshFactory
{
    // WIP. Всякие загрузки мешей из файла и бла бла бла
private:
    BlockMeshFactory();

    static std::vector<Vertex> cubeVertices;
    static std::vector<unsigned int> cubeIndices;
    //
public:

    static Mesh GetBlockMesh(const Block& block);
private:
   // static void SetTextureCoordinates(std::vector<Vertex>& vertices, int texX, int texY);
    static void ApplyTextures(const Block& block, std::vector<Vertex>& vertices);
    static void SetFaceTextureCoordinates(std::vector<Vertex>& vertices, int faceIndex, int texX, int texY);
};
