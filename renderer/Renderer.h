#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <memory>
#include <unordered_map>
#include <vector>

#include "Shader.h"

class Shader;
class Mesh;
class Texture;
class Camera;

class Renderer
{

public:
    Renderer();
    ~Renderer();

    bool Initialize(int width, int height);
    void Shutdown();

    void Clear();
    void SetClearColor(float r, float g, float b, float a = 1.0f);
    void SetViewport(int x, int y, int width, int height);
   
    void ClearBatchQueue();
    void Render(glm::mat4& model, glm::mat4& view, glm::mat4& projection);
    void AddToBatch(Mesh& mesh, Shader& shader);

    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    float GetAspectRatio() const { return (float)m_width / (float)m_height; }
    GLuint LoadTexture(const std::string& filepath);

private:
    void SetupOpenGLState();
    void RenderMesh(Mesh& mesh, Shader& shader) const;
private:
    int m_width, m_height;
    GLuint m_blocksTextureAtlas = -1;

    bool depthTestEnabled;
    bool faceCullingEnabled;
    GLenum currentCullFace;
    GLenum currentFrontFace;

    struct BatchItem {
        Mesh* mesh;
        Shader* shader;
        glm::mat4 modelMatrix;
    };
    std::vector<BatchItem> batchQueue;
};