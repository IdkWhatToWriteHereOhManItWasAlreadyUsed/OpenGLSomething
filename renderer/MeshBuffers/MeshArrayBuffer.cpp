#include "MeshArrayBuffer.h"
#include <iostream>

void MeshArrayBuffer::Write(VertexDataPair&& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_pending_data.emplace_back(std::move(data));
}

std::vector<Mesh>& MeshArrayBuffer::Read()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_current_meshes.clear();

    for (auto& pair : m_pending_data) {
        Mesh mesh;
        mesh.SetData(std::move(pair.first), std::move(pair.second));
        mesh.SetupMesh();
        m_current_meshes.push_back(std::move(mesh));
    }
    m_pending_data.clear();
    return m_current_meshes;
}

void MeshArrayBuffer::Clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_pending_data.clear();
    m_current_meshes.clear();
}