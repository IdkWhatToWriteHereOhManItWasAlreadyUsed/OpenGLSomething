#pragma once

#include <GL/glew.h>
#include <vector>
#include <glm/glm.hpp>
#include "ArrayObject.h"
#include "BufferObject.h"

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoords;
    glm::vec3 tangent;
    glm::vec3 bitangent;
};

class Mesh
{
public:
    Mesh();
    Mesh(const Mesh& mesh);
    ~Mesh();

    void Create(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    void Destroy();

    void Bind() const;
    void Unbind() const;
    void Draw();

    Mesh& operator+=(const Mesh& other);
    void Append(const Mesh& other);
    void ReserveMemory();

    size_t GetVertexCount() const { return m_vertices.size(); }
    size_t GetIndexCount() const { return m_indices.size(); }
    const std::vector<Vertex>& GetVertices() const { return m_vertices; }
    const std::vector<unsigned int>& GetIndices() const { return m_indices; }
    void SetupMesh();

private:
    std::unique_ptr<ArrayObject> VAO;
    std::unique_ptr<BufferObject> VBO, EBO;
    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;
};