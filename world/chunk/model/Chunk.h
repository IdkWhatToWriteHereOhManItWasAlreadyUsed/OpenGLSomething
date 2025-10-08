#pragma once

#include <array>
#include "world/block/Block.h"

template<typename T>
using ChunkModelArray = std::array<std::array<std::array<T, 64>, 16>, 16>;

class Chunk
{
	ChunkModelArray<Block> m_blocks;
public:
	Chunk();
	~Chunk();
	// координаты чанка в чанках (НЕ в блоках)
	int x = 0, z = 0;
	
	// другие параметры

	void SetBlock(int x, int z, int y, const Block block);
	const Block& GetBlock(int x, int z, int y) const;  
	Block& GetBlock(int x, int z, int y);
};
