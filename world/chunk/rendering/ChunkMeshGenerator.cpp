#include "ChunkMeshGenerator.h"

Mesh ChunkMeshGenerator::GetChunkMesh(const Chunk& chunk)
{
    Mesh combinedMesh;
    std::vector<Vertex> allVertices;
    std::vector<unsigned int> allIndices;

    allVertices.reserve(120000);
    allIndices.reserve(180000);

    unsigned baseIndex = 0;

    for (int x = 0; x < 16; ++x)
    {
        for (int z = 0; z < 16; ++z)
        {
            for (int y = 0; y < 64; ++y)
            {
                auto block = chunk.GetBlock(x, z, y);

                // ѕровер€ем, €вл€етс€ ли блок сплошным
                if (!block.isSolid)  // или block.isSolid() Ч если метод
                    continue;

                // ѕровер€ем, все ли 6 соседей сплошные
                bool allNeighborsSolid = true;

                // ѕровер€ем 6 соседей: +x, -x, +y, -y, +z, -z
                int dx[] = { 1, -1, 0, 0, 0, 0 };
                int dz[] = { 0, 0, 1, -1, 0, 0 };
                int dy[] = { 0, 0, 0, 0, 1, -1 };

                for (int i = 0; i < 6; ++i)
                {
                    int nx = x + dx[i];
                    int nz = z + dz[i];
                    int ny = y + dy[i];

                    // ѕровер€ем, в пределах ли координаты
                    if (nx < 0 || nx >= 16 || nz < 0 || nz >= 16 || ny < 0 || ny >= 64)
                    {
                        allNeighborsSolid = false;
                        break;
                    }

                    auto neighbor = chunk.GetBlock(nx, nz, ny);
                    if (!neighbor.isSolid)  // или neighbor.isSolid()
                    {
                        allNeighborsSolid = false;
                        break;
                    }
                }

                if (allNeighborsSolid)
                    continue;  // пропускаем, если все 6 соседей сплошные

                // “еперь генерируем меш
                auto blockMesh = BlockMeshGenerator::GetBlockMesh(block, x, z, y);

                auto& verts = blockMesh.GetVertices();
                auto& inds = blockMesh.GetIndices();

                if (!verts.size())
                    continue;

                // поместить блок на координату
                for (int i = 0; i < verts.size(); i++)
                {
                    verts[i].position.x += x + 16 * chunk.x;
                    verts[i].position.y += y;
                    verts[i].position.z += z + 16 * chunk.z;
                }

                allVertices.insert(allVertices.end(), verts.begin(), verts.end());

                for (unsigned int index : inds)
                    allIndices.push_back(index + baseIndex);

                baseIndex += static_cast<unsigned int>(verts.size());
            }
        }
    }

    if (!allVertices.empty()) 
        combinedMesh.Create(allVertices, allIndices);
    
    return combinedMesh;
}