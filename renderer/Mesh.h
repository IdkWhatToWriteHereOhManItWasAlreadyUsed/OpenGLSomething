#pragma once

#include <vector>
#include <utility> 
#include "ArrayObject.h"
#include "BufferObject.h"

struct Vertex
{
    glm::vec3 Position;
    glm::vec2 TexCoords;
};

class Mesh
{
public:

    Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices);

    Mesh();
    ~Mesh();

    Mesh(const Mesh& other);
    Mesh& operator=(const Mesh& other);

    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void SetupMesh();
    void Draw();
    void Delete();

    std::vector<Vertex>& getVertices() { return m_vertices; }
    std::vector<GLuint>& getIndices() { return m_indices; }

private:
    ArrayObject m_VAO = ArrayObject();
    BufferObject m_VBO = BufferObject(BufferType::ArrayBuffer);
    BufferObject m_EBO = BufferObject(BufferType::ElementBuffer);

    std::vector<Vertex> m_vertices;
    std::vector<GLuint> m_indices;
};