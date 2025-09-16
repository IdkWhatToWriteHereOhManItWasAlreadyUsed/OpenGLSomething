#pragma once

#include <vector>

#include "Block.h"
#include "../renderer/Mesh.h"

class Chunk
{
public:
	Chunk();
	Chunk(int x, int z);
	void Generate(const int seed);	
	void GenerateMesh();
	int GetX() const { return m_x; } 
	int GetZ() const { return m_z; }
	bool IsVisible() const { return m_visible; }
	std::unique_ptr<Mesh> mesh;

	// методы установки, разрушения блоков и так далее...
private:
	Block m_blocks[16][16][128];

	std::vector<Vertex> combinedVertices;
	std::vector<unsigned int> combinedIndices;
	int m_x = 0, m_z = 0;
	bool m_visible = true;
};