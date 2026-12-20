#pragma once

#include <cstdint>

#include <utility>
#include <mutex>
#include <render/Mesh.hpp>
#include <stack>
#include <vector>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>
#include <robin_hood.h>
using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<std::uint32_t>>;

struct GraphicalBufferItem
{
    Mesh mesh;
    AABB aabb {};
    bool isDeleted = true;
};

struct PendingWriteData 
{
    VertexDataPair vertexData;
    AABB aabb;
    std::uint32_t id;
};

class BlocksGraphicalDataBuffer
{
private:
    using PendingWritesVector = std::vector<PendingWriteData>;

public:
    BlocksGraphicalDataBuffer();
    std::uint32_t Write(VertexDataPair data, AABB aabb);
    void DeleteAt(std::uint32_t id);
    void Clear();
    std::vector<GraphicalBufferItem>& LoadGraphicalData();

    class Iterator {
    public:
        Iterator(std::vector<GraphicalBufferItem>& items, size_t index)
            : m_items(items), m_index(index)
        {
            skipDeleted();
        }

        GraphicalBufferItem& operator*() { return m_items[m_index]; }
        GraphicalBufferItem* operator->() { return &m_items[m_index]; }

        Iterator& operator++()
        {
            ++m_index;
            skipDeleted();
            return *this;
        }

        Iterator operator++(int)
        {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const
        {
            return m_index == other.m_index;
        }

        bool operator!=(const Iterator& other) const
        {
            return m_index != other.m_index;
        }

    private:
        std::vector<GraphicalBufferItem>& m_items;
        size_t m_index;

        void skipDeleted()
        {
            while (m_index < m_items.size() && m_items[m_index].isDeleted)
            {
                ++m_index;
            }
        }
    };

    Iterator begin()
    {
        auto& items = LoadGraphicalData();
        return Iterator(items, 0);
    }

    Iterator end()
    {
        auto& items = LoadGraphicalData();
        return Iterator(items, items.size());
    }

    class PendingWritesIterator {
    public:
        PendingWritesIterator(PendingWritesVector::iterator it) : m_it(it) {}

        auto& operator*() { return *m_it; }
        auto* operator->() { return &(*m_it); }

        PendingWritesIterator& operator++() { ++m_it; return *this; }
        PendingWritesIterator operator++(int) { auto tmp = *this; ++m_it; return tmp; }

        bool operator==(const PendingWritesIterator& other) const { return m_it == other.m_it; }
        bool operator!=(const PendingWritesIterator& other) const { return m_it != other.m_it; }

    private:
        PendingWritesVector::iterator m_it;
    };

    PendingWritesIterator pending_begin()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return PendingWritesIterator(m_pending_writes.begin());
    }

    PendingWritesIterator pending_end()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return PendingWritesIterator(m_pending_writes.end());
    }

    size_t pending_size() const
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_pending_writes.size();
    }

private:
    std::vector<GraphicalBufferItem> m_graphicalData;
    PendingWritesVector m_pending_writes;
    robin_hood::unordered_flat_set<std::uint32_t> m_pending_ids;

    std::stack<std::uint32_t> m_indicesToDelete;
    std::stack<std::uint32_t> m_indicesToAdd;
    std::uint32_t m_maxIndexToAdd = 0;
    mutable std::mutex m_mutex;
};