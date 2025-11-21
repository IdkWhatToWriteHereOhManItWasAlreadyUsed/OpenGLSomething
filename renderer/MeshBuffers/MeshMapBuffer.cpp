#include "MeshMapBuffer.h"
#include <iostream>

MeshMapBuffer::MeshMapBuffer()
{
    m_meshes.reserve(1000);
    m_pending_writes.reserve(1000);
}

GLuint MeshMapBuffer::getLowestAvaliableID()
{
    for (int i = 0; i < m_meshes.size(); ++i)
    {
        if (m_meshes[i].isDeleted)
            return i;
    }
    return m_meshes.size();
}


GLuint MeshMapBuffer::Write(VertexDataPair&& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    GLuint id;
    if (!m_indicesToAdd.empty())
    {
        id = m_indicesToAdd.top();
        m_indicesToAdd.pop();
    }
    else
    {
        id = ++m_maxIndexToAdd;
    }

    m_pending_writes[id] = std::move(data);
  //  std::cout << "a " << id << '\n';
    return id;
}

void MeshMapBuffer::DeleteAt(GLuint id)
{
    if (!id)
        return;
    std::lock_guard<std::mutex> lock(m_mutex);
    if (id < m_meshes.size() && !m_meshes[id].isDeleted)
    {
        m_indicesToDelete.push(id);
    }
}

void MeshMapBuffer::Clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto& item : m_meshes) 
        if (!item.isDeleted) 
            item.mesh.Delete();

    m_meshes.clear();
    m_pending_writes.clear();
    while (!m_indicesToDelete.empty()) m_indicesToDelete.pop();
    while (!m_indicesToAdd.empty()) m_indicesToAdd.pop();
    m_maxIndexToAdd = 0;
}

std::vector<BufferItem>& MeshMapBuffer::Read()
{
    std::lock_guard<std::mutex> lock(m_mutex);

    int delCount = 0;
    while (!m_indicesToDelete.empty())
    {
        GLuint id = m_indicesToDelete.top();
        m_indicesToDelete.pop();
        if (id < m_meshes.size() && !m_meshes[id].isDeleted)
        {
            m_meshes[id].mesh.Delete();
            m_meshes[id].isDeleted = true;
            m_indicesToAdd.push(id);
            // std::cout << "d " << id << '\n';
            ++delCount;
        }
    }

    int writeCount = 0;

    for (const auto& [id, data] : m_pending_writes) 
    {
        if (id >= m_meshes.size()) 
            m_meshes.resize(id + 1);
        m_meshes[id].mesh.Create();
        m_meshes[id].mesh.SetData(data.first, data.second);
        m_meshes[id].mesh.SetupMesh();
        m_meshes[id].isDeleted = false;
        ++writeCount;
    }

    if(writeCount - delCount)
    std::cout << writeCount - delCount << '\n';
    m_pending_writes.clear();
    return m_meshes;
}
