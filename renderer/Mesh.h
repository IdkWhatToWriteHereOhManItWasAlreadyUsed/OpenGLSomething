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

    void Bind();
    void Unbind();
    void Draw();

    Mesh& operator+=(const Mesh& other);
    void Append(const Mesh& other);
    void ReserveMemory();

    size_t GetVertexCount() const { return m_vertices.size(); }
    size_t GetIndexCount() const { return m_indices.size(); }
    std::vector<Vertex>& GetVertices() { return m_vertices; }
    std::vector<unsigned int>& GetIndices() { return m_indices; }
    void SetupMesh();

private:
    ArrayObject VAO = ArrayObject();
    BufferObject VBO = BufferObject(BufferType::ArrayBuffer); 
    BufferObject EBO = (BufferType::ElementBuffer);
    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;
};