#include "Mesh.h"

Mesh::Mesh()
{
    VAO = std::make_unique<ArrayObject>();
    VBO = std::make_unique<BufferObject>(BufferType::ArrayBuffer);
    EBO = std::make_unique<BufferObject>(BufferType::ElementBuffer);
}

Mesh::Mesh(const Mesh& mesh)
{
    VAO = std::make_unique<ArrayObject>();
    VBO = std::make_unique<BufferObject>(BufferType::ArrayBuffer);
    EBO = std::make_unique<BufferObject>(BufferType::ElementBuffer);
    m_vertices = mesh.m_vertices;
    m_indices = mesh.m_indices;
}

Mesh::~Mesh()
{
    Destroy();
}

void Mesh::Create(const std::vector<Vertex>& verts, const std::vector<unsigned int>& inds)
{
    m_vertices = verts;
    m_indices = inds;
    SetupMesh();
}

void Mesh::Destroy()
{
    VAO->Delete();
    VBO->Delete();
    EBO->Delete();
}

void Mesh::SetupMesh()
{
    VBO->SetData(m_vertices, GL_STATIC_DRAW);
    EBO->SetData(m_indices, GL_STATIC_DRAW);

    VAO->Activate();
    VAO->AttachBuffer(VBO.get());
    VAO->AttachBuffer(EBO.get());
    VAO->AttribPointer(0, 3, AttribType::Float, sizeof(Vertex), offsetof(Vertex, position));
    VAO->AttribPointer(1, 3, AttribType::Float, sizeof(Vertex), offsetof(Vertex, normal));
    VAO->AttribPointer(2, 2, AttribType::Float, sizeof(Vertex), offsetof(Vertex, texCoords));
    VAO->AttribPointer(3, 3, AttribType::Float, sizeof(Vertex), offsetof(Vertex, tangent));
    VAO->AttribPointer(4, 3, AttribType::Float, sizeof(Vertex), offsetof(Vertex, bitangent));
    VAO->Deactivate();
}

void Mesh::Bind() const
{
    VAO->Activate();
}

void Mesh::Unbind() const
{
    VAO->Deactivate();
}

void Mesh::Draw()
{
    VAO->DrawElements(0, m_indices.size(), ElementType::UnsignedInt);
}

Mesh& Mesh::operator+=(const Mesh& other)
{
    Append(other);
    return *this;
}

// call setup after a sequence of this method's calls
void Mesh::Append(const Mesh& other)
{
    if (other.m_vertices.empty() && other.m_indices.empty()) {
        return;
    }

    unsigned int vertexOffset = static_cast<unsigned int>(m_vertices.size());

    m_vertices.insert(m_vertices.end(), other.m_vertices.begin(), other.m_vertices.end());

    for (unsigned int index : other.m_indices) {
        m_indices.push_back(index + vertexOffset);
    }
}

void Mesh::ReserveMemory()
{
    m_vertices.reserve(120000);
    m_indices.reserve(180000);
}
