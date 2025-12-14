#include "BlocksGraphicalDataBuffer.h"
#include <world/chunk/rendering/ChunkGraphicalData.h>
#include <iostream>
#include <utility>

BlocksGraphicalDataBuffer::BlocksGraphicalDataBuffer()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_graphicalData.reserve(3000);
    m_pending_writes.reserve(1000);

    m_graphicalData.resize(3000);
    for (int i = 2999; i >= 1; --i)
        m_indicesToAdd.push(i);
    m_maxIndexToAdd = 3000;
}


GLuint BlocksGraphicalDataBuffer::Write(VertexDataPair data, AABB aabb)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    GLuint id;

    if (!m_indicesToAdd.empty())
    {
        id = m_indicesToAdd.top();
        m_indicesToAdd.pop();
    }
    else
        id = m_maxIndexToAdd++;

    m_pending_writes[id] = { std::move(data), aabb };
    //std::cout << "a " << id << '\n';
    return id;
}

void BlocksGraphicalDataBuffer::DeleteAt(GLuint id)
{
    //std::cout << "d " << id << '\n';
    if (!id) return;

    std::lock_guard<std::mutex> lock(m_mutex);
    if (id < m_graphicalData.size() && !m_graphicalData[id].isDeleted)
        m_indicesToDelete.push(id);
}

void BlocksGraphicalDataBuffer::Clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    for (auto& item : m_graphicalData)
        if (!item.isDeleted)
            item.mesh.Delete();

    m_graphicalData.clear();
    m_pending_writes.clear();
    while (!m_indicesToDelete.empty()) m_indicesToDelete.pop();
    while (!m_indicesToAdd.empty()) m_indicesToAdd.pop();
    m_maxIndexToAdd = 0;
}

std::vector<GraphicalBufferItem>& BlocksGraphicalDataBuffer::LoadGraphicalData()
{
    std::lock_guard<std::mutex> lock(m_mutex);

    while (!m_indicesToDelete.empty())
    {
        GLuint id = m_indicesToDelete.top();
        m_indicesToDelete.pop();
        if (id < m_graphicalData.size() && !m_graphicalData[id].isDeleted)
        {
            m_graphicalData[id].mesh.Delete();
            m_graphicalData[id].isDeleted = true;
            m_indicesToAdd.push(id);
            // std::cout << "d " << id << '\n';
        }
    }

    for (const auto& [id, data] : m_pending_writes)
    {
        if (id >= m_graphicalData.size())
            m_graphicalData.resize(id + 1);

        m_graphicalData[id].mesh.Create();
        m_graphicalData[id].mesh.SetData(data.first.first, data.first.second);
        m_graphicalData[id].mesh.SetupMesh();
        m_graphicalData[id].AABB = data.second;
        m_graphicalData[id].isDeleted = false;
    }

    m_pending_writes.clear();
    return m_graphicalData;
}
