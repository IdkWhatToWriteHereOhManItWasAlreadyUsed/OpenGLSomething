#include <world/GraphicalDataBuffers/BlocksGraphicalDataBuffer.hpp>
#include <cstdint>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>
#include <iostream>
#include <utility>
#include <vector>
#include <mutex>

BlocksGraphicalDataBuffer::BlocksGraphicalDataBuffer()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_graphicalData.reserve(3000);
    m_pending_writes.reserve(1000);
    m_pending_ids.reserve(1000);

    m_graphicalData.resize(3000);

    // тут так и должна быть 1
    // без нее самый первый чанк почему-то не удаляется
    // я не помню в чём заключается прикол
    // когда-то это обязательно будет починено
    for (int i = 2999; i >= 1; --i)
        m_indicesToAdd.push(i);
    m_maxIndexToAdd = 3000;
}

std::uint32_t BlocksGraphicalDataBuffer::Write(VertexDataPair data, AABB aabb)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    std::uint32_t id;

    if (!m_indicesToAdd.empty())
    {
        id = m_indicesToAdd.top();
        m_indicesToAdd.pop();
    }
    else
        id = m_maxIndexToAdd++;

    m_pending_ids.insert(id);
    m_pending_writes.push_back({ std::move(data), aabb, id });
    return id;
}

void BlocksGraphicalDataBuffer::DeleteAt(std::uint32_t id)
{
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
    m_pending_ids.clear();

    while (!m_indicesToDelete.empty()) m_indicesToDelete.pop();
    while (!m_indicesToAdd.empty()) m_indicesToAdd.pop();
    m_maxIndexToAdd = 0;
}

std::vector<GraphicalBufferItem>& BlocksGraphicalDataBuffer::LoadGraphicalData()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    while (!m_indicesToDelete.empty())
    {
        std::uint32_t id = m_indicesToDelete.top();
        m_indicesToDelete.pop();
        if (id < m_graphicalData.size() && !m_graphicalData[id].isDeleted)
        {
            m_graphicalData[id].mesh.Delete();
            m_graphicalData[id].isDeleted = true;
            m_indicesToAdd.push(id);
        }
    }

    for (auto& pending : m_pending_writes)
    {
        std::uint32_t id = pending.id;
        if (id >= m_graphicalData.size())
            m_graphicalData.resize(id + 1);

        m_graphicalData[id].mesh.Create();
        m_graphicalData[id].mesh.SetData(pending.vertexData.first, pending.vertexData.second);
        m_graphicalData[id].mesh.SetupMesh();
        m_graphicalData[id].aabb = pending.aabb;
        m_graphicalData[id].isDeleted = false;
    }

    m_pending_writes.clear();
    m_pending_ids.clear();
    return m_graphicalData;
}