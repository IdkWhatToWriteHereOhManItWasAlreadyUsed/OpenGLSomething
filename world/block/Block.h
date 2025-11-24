#pragma once

enum class BlockType 
{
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
    bool isSolid;
    // всякие другие свойства
};


