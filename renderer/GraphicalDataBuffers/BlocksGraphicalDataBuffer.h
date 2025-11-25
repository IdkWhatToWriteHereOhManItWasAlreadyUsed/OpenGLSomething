#pragma once

#include <unordered_map>
#include <utility>
#include <mutex>
#include <renderer/Mesh.h>
#include <unordered_set>
#include <stack>
#include <vector>
#include <world/chunk/rendering/ChunkGraphicalData.h>

using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<GLuint>>;

struct GraphicalBufferItem
{
    bool isDeleted;
    Mesh mesh;
    AABB AABB;
};

class BlocksGraphicalDataBuffer {
public:
    BlocksGraphicalDataBuffer();
    GLuint Write(VertexDataPair& data, AABB aabb);
    void DeleteAt(GLuint id);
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

private:
    std::vector<GraphicalBufferItem> m_graphicalData;
    std::unordered_map<GLuint, std::pair<VertexDataPair, AABB>> m_pending_writes;

    std::stack<GLuint> m_indicesToDelete;
    std::stack<GLuint> m_indicesToAdd;
    GLuint m_maxIndexToAdd = 0;
    mutable std::mutex m_mutex;
};