#pragma once

#include "renderer/Mesh.h"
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


