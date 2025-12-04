#include "Renderer.h"
#include <soil.h>
#include <iostream>
#include <ostream>
#include <GL/glew.h>
#include <glm/fwd.hpp>
#include "Mesh.h"
#include "Shader.h"
#include <world/chunk/rendering/ChunkGraphicalData.h>

Renderer::Renderer()
{
    m_batchQueue.reserve(5000);
}

Renderer::~Renderer()
{
}

void Renderer::Initialise()
{
    glEnable(GL_DEPTH_TEST);

    // параша
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    //

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
    InitTexture();
}

void Renderer::InitTexture()
{
    GLuint textureID;
    int width, height, channels;

    unsigned char* image = SOIL_load_image("res/textures/blocks.png", &width,
        &height, &channels, SOIL_LOAD_RGBA);

    if (image == nullptr) {
        std::cerr << "Failed to load texture: " <<  "res/textures/blocks.png" << std::endl;
        std::cerr << "SOIL error: " << SOIL_last_result() << std::endl;
        return;
    }

    std::cout << "Loaded texture: " << "res/textures/blocks.png"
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
        return;
    }

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    if (channels == 4) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, image);
    glGenerateMipmap(GL_TEXTURE_2D);

    SOIL_free_image_data(image);
    glBindTexture(GL_TEXTURE_2D, 0);

    m_blocksTextureAtlas = textureID;
}

bool Renderer::InitShaders()
{
    try
    {
        solidShader = std::make_unique<Shader>("res/shaders/default.vs", "res/shaders/default.frag");
        transparentShader = std::make_unique<Shader>("res/shaders/affectedByWind.vs", "res/shaders/default.frag");
        hilightShader = std::make_unique<Shader>("res/shaders/hilight.vs", "res/shaders/hilight.frag");
        return true;
    }
    catch (const std::exception& e)
    {
        std::cout << "Failed to initialize shaders: " << e.what() << std::endl;
        return false;
    }
}

void Renderer::ActivateTexture()
{
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_blocksTextureAtlas);
}

void Renderer::AddToBatch(Mesh* mesh)
{
    m_batchQueue.push_back(mesh);
}

void Renderer::Clear()
{
    glClearColor(0.52f, 0.8f, 0.96f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::RenderMeshes(const glm::mat4& model, const glm::mat4& view, const glm::mat4& projection)
{
    ActivateTexture();

    for (auto mesh : m_batchQueue)
    {
        mesh->Draw();
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    m_batchQueue.clear();
}

void Renderer::SetRenderingParams(int i)
{
    switch (static_cast<GeometryType>(i))
    {
    case GeometryType::Solid:
    {
        SetSolidRenderingParams();
        break;
    }
    case GeometryType::Transparent:
    {
        SetTransparentRenderingParams();
        break;
    }
    case GeometryType::AffectedByWind:
    {
        break;
    }
    default:
    {
        break;
    }
    }
}

void Renderer::SetSolidRenderingParams()
{
}

void Renderer::SetTransparentRenderingParams()
{
}
