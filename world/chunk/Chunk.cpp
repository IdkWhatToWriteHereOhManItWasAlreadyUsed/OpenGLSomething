#include "Chunk.h"

void Chunk::SetBlock(const Block block, int x, int z, int y)
{
    blocks[x][z][y] = block;
}


void Chunk::GenerateMesh()
{
    unsigned int vertexOffset = 0;

    combinedVertices.reserve(120000);
    combinedIndices.reserve(180000);

    BlockType lastType = BlockType::Air;
    const Mesh* lastMesh = nullptr;

    for (int x = 0; x < 16; x++) {
        for (int z = 0; z < 16; z++) {
            for (int y = 0; y < 64; y++) {
                const Block& block = m_blocks[x][z][y];
                if (block.type == BlockType::Air || block.id == 0) continue;

                bool shouldRender =
                    (x == 0 || m_blocks[x - 1][z][y].type == BlockType::Air) ||
                    (x == 15 || m_blocks[x + 1][z][y].type == BlockType::Air) ||    
                    (y == 0 || m_blocks[x][z][y - 1].type == BlockType::Air) ||
                    (y == 255 || m_blocks[x][z][y + 1].type == BlockType::Air) ||
                    (z == 0 || m_blocks[x][z - 1][y].type == BlockType::Air) ||
                    (z == 15 || m_blocks[x][z + 1][y].type == BlockType::Air);

                if (!shouldRender) continue;

                const Mesh& blockMesh = BlockMeshFactory::GetBlockMesh(block);
                const auto& vertices = blockMesh.GetVertices();
                const auto& indices = blockMesh.GetIndices();

                for (const auto& vertex : vertices) {
                    combinedVertices.emplace_back(vertex);
                    auto& v = combinedVertices.back();
                    v.position.x += x + m_x * 16;
                    v.position.y += y;
                    v.position.z += z + m_z * 16;
                }

                for (unsigned int index : indices) {
                    combinedIndices.emplace_back(index + vertexOffset);
                }

                vertexOffset += static_cast<unsigned int>(vertices.size());
            }
        }
    }

    if (!combinedVertices.empty() && !combinedIndices.empty()) {
        mesh->Create(combinedVertices, combinedIndices);
        mesh->SetupMesh();
        std::cout << "û\n";
    }
}