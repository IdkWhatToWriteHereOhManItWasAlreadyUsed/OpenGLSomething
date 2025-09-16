#include "Renderer.h"
#include "Shader.h"
#include "Mesh.h"
#include <Windows.h>
#include <iostream>
#include <algorithm>
#include <SOIL.h>
#include <GL/glew.h>

Renderer::Renderer()
    : m_width(0), m_height(0)
    , depthTestEnabled(true)
    , faceCullingEnabled(true)
    , currentCullFace(GL_BACK)
    , currentFrontFace(GL_CCW)
{
}

Renderer::~Renderer()
{
    Shutdown();
}

bool Renderer::Initialize(int windowWidth, int windowHeight)
{
    m_width = windowWidth;
    m_height = windowHeight;

    SetupOpenGLState();

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glCullFace(currentCullFace);
    glFrontFace(currentFrontFace);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    std::cout << "Renderer initialized: " << m_width << "x" << m_height << std::endl;
    return true;
}

void Renderer::Shutdown()
{
    batchQueue.clear();
}

void Renderer::SetupOpenGLState()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClearDepth(1.0f);
}

void Renderer::Clear()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::SetClearColor(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
}

void Renderer::SetViewport(int x, int y, int w, int h)
{
    glViewport(x, y, w, h);
    m_width = w;
    m_height = h;
}

void Renderer::RenderMesh(Mesh& mesh, Shader& shader) const
{
    shader.Use();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_blocksTexture);
    //shader.SetUniformTexture("blockstexture", 0);
    mesh.Draw();
    glBindTexture(GL_TEXTURE_2D, 0);  
}

void Renderer::ClearBatchQueue()
{
    batchQueue.clear();
}

void Renderer::Render(glm::mat4& model, glm::mat4& view, glm::mat4& projection)
{
    for (auto& item : batchQueue) {
        item.shader->SetUniformMatrix4fv("view", view);
        item.shader->SetUniformMatrix4fv("projection", projection);
        item.shader->SetUniformMatrix4fv("model", model);
        RenderMesh(*item.mesh, *item.shader);
    }
  //  batchQueue.clear();
}

void Renderer::AddToBatch(Mesh& mesh, Shader& shader)
{
    BatchItem item;
    item.mesh = &mesh;
    item.shader = &shader;
    item.modelMatrix = glm::mat4(1.0f);
    batchQueue.push_back(item);
}

GLuint Renderer::LoadTexture(const std::string& filepath)
{
    GLuint textureID;
    int width, height, channels;

    unsigned char* image = SOIL_load_image(filepath.c_str(),  &width,
        &height,  &channels, SOIL_LOAD_AUTO);

    if (image == nullptr) {
        std::cerr << "Failed to load texture: " << filepath << std::endl;
        std::cerr << "SOIL error: " << SOIL_last_result() << std::endl;
        return 0;
    }

    std::cout << "Loaded texture: " << filepath
        << " (" << width << "x" << height << ", " << channels << " channels)" << std::endl;

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    GLenum format;
    if (channels == 1)
        format = GL_RED;
    else if (channels == 3)
        format = GL_RGB;
    else if (channels == 4)
        format = GL_RGBA;
    else {
        std::cerr << "Unsupported number of channels: " << channels << std::endl;
        SOIL_free_image_data(image);
        return 0;
    }

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (channels == 4) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, image);
    glGenerateMipmap(GL_TEXTURE_2D);

    SOIL_free_image_data(image);
    glBindTexture(GL_TEXTURE_2D, 0);

    m_blocksTexture = textureID;
    return textureID;
}