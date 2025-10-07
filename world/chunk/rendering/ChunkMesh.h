#pragma once

#include <vector>
#include <memory>
#include <array>
#include <renderer/Mesh.h>
#include <world/chunk/model/Chunk.h>
#include <world/block/BlockMeshGenerator.h>

class ChunkMesh
{
private:
    ChunkModelArray<std::unique_ptr<Mesh>> m_blockMeshes;

public:
    ChunkMesh();
    ~ChunkMesh();

    void SetBlockMesh(int x, int y, int z, const Mesh& blockMesh);
  //  void SetBlockMesh(int x, int y, int z, Mesh blockMesh);
    std::unique_ptr<Mesh> GetCombinedMesh() const;
};