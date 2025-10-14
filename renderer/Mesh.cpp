#include "Mesh.h"

Mesh::Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices)
{
    m_vertices = vertices;
    m_indices = indices;
    SetupMesh();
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
