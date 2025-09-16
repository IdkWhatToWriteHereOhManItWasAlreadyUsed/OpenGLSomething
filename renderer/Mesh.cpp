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
}

Mesh::~Mesh()
{
    Destroy();
}

void Mesh::Create(const std::vector<Vertex>& verts, const std::vector<unsigned int>& inds)
{
    vertices = verts;
    indices = inds;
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
    VBO->SetData(vertices, GL_STATIC_DRAW);
    EBO->SetData(indices, GL_STATIC_DRAW);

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
    VAO->DrawElements(0, indices.size(), ElementType::UnsignedInt);
}

Mesh& Mesh::operator+=(const Mesh& other)
{
    Append(other);
    return *this;
}

// call setup after a sequence of this method's calls
void Mesh::Append(const Mesh& other)
{
    if (other.vertices.empty() && other.indices.empty()) {
        return;
    }

    unsigned int vertexOffset = static_cast<unsigned int>(vertices.size());

    vertices.insert(vertices.end(), other.vertices.begin(), other.vertices.end());

    for (unsigned int index : other.indices) {
        indices.push_back(index + vertexOffset);
    }
}