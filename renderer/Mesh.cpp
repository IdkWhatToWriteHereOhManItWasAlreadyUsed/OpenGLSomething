#include "Mesh.h"


Mesh::Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices)
    : m_vertices(std::move(vertices)),
    m_indices(std::move(indices))
{
    //SetupMesh();
}

Mesh::Mesh()
{
}

Mesh::Mesh(const Mesh& other)
    : m_VAO(), 
    m_VBO(BufferType::ArrayBuffer),
    m_EBO(BufferType::ElementBuffer),
    m_vertices(other.m_vertices),
    m_indices(other.m_indices)
{
   // SetupMesh();
}


Mesh& Mesh::operator=(const Mesh& other)
{
    if (this != &other) {
        m_vertices = other.m_vertices; 
        m_indices = other.m_indices; 
       // SetupMesh();
    }
    return *this;
}


Mesh::Mesh(Mesh&& other) noexcept
    : m_VAO(std::move(other.m_VAO)),
    m_VBO(std::move(other.m_VBO)),
    m_EBO(std::move(other.m_EBO)),
    m_vertices(std::move(other.m_vertices)),
    m_indices(std::move(other.m_indices))
{

}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (this != &other) {
        m_VAO = std::move(other.m_VAO);
        m_VBO = std::move(other.m_VBO);
        m_EBO = std::move(other.m_EBO);
        m_vertices = std::move(other.m_vertices);
        m_indices = std::move(other.m_indices);
       // SetupMesh();
    }
    return *this;
}

Mesh::~Mesh()
{
}

void Mesh::SetupMesh()
{
    m_VAO.Activate();
    m_VBO.SetData(m_vertices, GL_STATIC_DRAW);
    m_EBO.SetData(m_indices, GL_STATIC_DRAW);

    m_VAO.AttribPointer(0, 3, AttribType::Float, sizeof(Vertex), offsetof(Vertex, Position));
    m_VAO.AttribPointer(1, 2, AttribType::Float, sizeof(Vertex), offsetof(Vertex, TexCoords));
    m_VAO.Deactivate();
}

void Mesh::Draw()
{
    m_VAO.DrawElements(0, m_indices.size());
}

void Mesh::Delete()
{
    m_VAO.Delete();
    m_VBO.Delete();
    m_EBO.Delete();
}
