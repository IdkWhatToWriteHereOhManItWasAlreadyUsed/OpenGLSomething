#include "MeshMapBuffer.h"
#include <unordered_set>

MeshMapBuffer::MeshMapBuffer()
{
    m_meshes.reserve(1000);
    m_pending_writes.reserve(1000);
    m_pending_deletes.reserve(100);
}

void MeshMapBuffer::WriteAt(std::pair<int, int> coords, VertexDataPair&& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_pending_writes[coords] = std::move(data);
}

Mesh* MeshMapBuffer::ReadAt(std::pair<int, int> coords)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    auto it = m_meshes.find(coords);
    if (it != m_meshes.end()) {
        return &(it->second);
    }
    return nullptr;
}

void MeshMapBuffer::DeleteAt(std::pair<int, int> coords)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_pending_deletes.insert(coords);
}

void MeshMapBuffer::Clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_pending_writes.clear();
    m_meshes.clear();
    m_pending_deletes.clear();
}

std::unordered_map<std::pair<int, int>, Mesh, ChunkPositionHash>& MeshMapBuffer::Read()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    for (const auto& [coords, data] : m_pending_writes) {
        Mesh mesh;
        mesh.SetData(std::move(const_cast<VertexDataPair&>(data).first), std::move(const_cast<VertexDataPair&>(data).second));
        mesh.SetupMesh();
        m_meshes[coords] = std::move(mesh);
    }
    m_pending_writes.clear();

    for (const auto& coords : m_pending_deletes)
    {
        m_meshes.at(coords).Delete();
        m_meshes.erase(coords);
    }
    m_pending_deletes.clear();

    return m_meshes;
}