/*#pragma once

#include <cstdint>
#include <vector>
#include <array>
#include <render/Mesh.hpp>
#include <world/block/Block.hpp>

class BlockMeshGenerator
{
public:
    static std::pair<std::vector<Vertex>, std::vector<std::uint32_t>> GetBlockMeshData(
        const Block& block,
        const Block* back,
        const Block* front,
        const Block* left,
        const Block* right,
        const Block* bottom,
        const Block* top
    );
private:
};

*/
#pragma once
#include <vector>
#include <array>
#include <render/Mesh.hpp>
#include <world/block/Block.hpp>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>
#include <unordered_map>

class BlockMeshGenerator
{
public:
    static std::unordered_map<std::string, VertexDataPair> m_cachedGeometryMeshes;

public:
    
    static void InitialiseCachesMeshes();
    static std::pair<std::vector<Vertex>, std::vector<std::uint32_t>> GetBlockMeshData(
        const Block& block,
        const Block* back,
        const Block* front,
        const Block* left,
        const Block* right,
        const Block* bottom,
        const Block* top
    );
};