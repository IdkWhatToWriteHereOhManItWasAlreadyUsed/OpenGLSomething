#pragma once

#include <vector>

#include "world/block/Block.h"
#include "renderer/Mesh.h"

class Chunk
{
public:
	Block blocks[16][16][128];
	// координаты чанка в чанках (НЕ в блоках)
	int x = 0, z = 0;
	std::unique_ptr<Mesh> mesh = nullptr;
	// другие параметры

	void SetBlock(const Block block, int x, int z, int y);
};
