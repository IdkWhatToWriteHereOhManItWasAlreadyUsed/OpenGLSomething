#pragma once

#include <vector>
#include <utility>
#include <mutex>
#include <deque>
#include <renderer/Mesh.h>

using VertexDataPair = std::pair<std::vector<Vertex>, std::vector<GLuint>>;

class MeshArrayBuffer
{
public:
    void Write(VertexDataPair&& data);
    std::vector<Mesh>& Read();
    void Clear();

private:
    std::deque<VertexDataPair> m_pending_data;
    std::vector<Mesh> m_current_meshes;
    mutable std::mutex m_mutex;
};