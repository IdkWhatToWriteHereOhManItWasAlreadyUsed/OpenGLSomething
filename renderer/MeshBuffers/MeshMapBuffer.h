#pragma once

#include <unordered_map>
#include <utility>
#include <mutex>
#include <renderer/Mesh.h>
#include <unordered_set>

using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<GLuint>>;

struct ChunkPositionHash
{
    std::size_t operator()(const std::pair<int, int>& pos) const
    {
        auto hash1 = std::hash<int>{}(pos.first);
        auto hash2 = std::hash<int>{}(pos.second);
        if (hash1 != hash2)
            return hash1 ^ (hash2 << 1);
        return hash1;
    }
};

class MeshMapBuffer
{
public:
    MeshMapBuffer();
    void WriteAt(std::pair<int, int> coords, VertexDataPair&& data);
    Mesh* ReadAt(std::pair<int, int> coords);
    void DeleteAt(std::pair<int, int> coords);
    void Clear();
    std::unordered_map<std::pair<int, int>, Mesh, ChunkPositionHash>& Read();

private:
    std::unordered_map<std::pair<int, int>, VertexDataPair, ChunkPositionHash> m_pending_writes;
    std::unordered_map<std::pair<int, int>, Mesh, ChunkPositionHash> m_meshes;
    std::unordered_set<std::pair<int, int>, ChunkPositionHash> m_pending_deletes;
    mutable std::mutex m_mutex;
};

