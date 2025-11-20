#pragma once

#include <unordered_map>
#include <utility>
#include <mutex>
#include <renderer/Mesh.h>
#include <unordered_set>
#include <stack>
#include <vector>

using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<GLuint>>;

struct BufferItem
{
    Mesh mesh;
    bool isDeleted;
};

class MeshMapBuffer
{
public:
    MeshMapBuffer();
    GLuint Write(VertexDataPair&& data);
    void DeleteAt(GLuint id);
    void Clear();
    std::vector<BufferItem>& Read();

private:
    std::vector<BufferItem> m_meshes;
    std::unordered_map<GLuint, VertexDataPair> m_pending_writes;
    std::stack<GLuint> m_indicesToDelete;
    std::stack<GLuint> m_indicesToAdd;
    GLuint m_maxIndexToAdd = 0;
    mutable std::mutex m_mutex;

    //std::vector<Mesh> m_read_vector;
};