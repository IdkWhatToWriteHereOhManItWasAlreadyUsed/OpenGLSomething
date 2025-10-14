#pragma once

#include <vector>
#include "ArrayObject.h"
#include "BufferObject.h"
#include "Shader.h"

struct Vertex
{
    glm::vec3 Position;
    glm::vec2 TexCoords;
};

class Mesh
{
public:
    Mesh(std::vector<Vertex> vertices, std::vector<GLuint> indices);
    ~Mesh();

    void SetupMesh();
    void Draw();
private:
    ArrayObject m_VAO = ArrayObject();
    BufferObject m_VBO = BufferObject(BufferType::ArrayBuffer);
    BufferObject m_EBO = BufferObject(BufferType::ElementBuffer);

    std::vector<Vertex> m_vertices;
    std::vector<GLuint> m_indices;
    // множества текстур пока не будет. а мб и вообще не будет
    // std::vector<Texture>      textures;
};

