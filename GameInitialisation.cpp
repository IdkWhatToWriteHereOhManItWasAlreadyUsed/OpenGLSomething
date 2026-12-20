#include "Game.hpp"

#ifdef BOJE_CHEL
#include <windows.h>
#include <psapi.h>
#endif

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <render/Frustum.hpp>
#include <world/block/BlockMeshGenerator.hpp>
#include <render/Shader.hpp>
#include <world/chunk/generation/ChunkGenerator.hpp>
#include <world/chunk/rendering/RayCaster.hpp>
#include <world/block/BlocksManager.hpp>
#include <imgui.h>
#include <memory>
#include <input/InputManager.hpp>
#include <iostream>
#include <cmath>
#include <core/Camera.hpp>
#include <imgui_impl_sdl3.h>
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <imgui_impl_opengl3.h>
#include <glm/fwd.hpp>
#include <world/block/Block.hpp>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>
#include <render/lighting/Lights.hpp>
#include <filesystem>
namespace fs = std::filesystem;


Game::Game()
{
    m_batchQueue.reserve(5000);
}

bool Game::Initialise(int width, int height)
{
    m_state.windowHeight = height;
    m_state.windowWidth = width;

    if (!InitWindow())
        return false;
    if (!InitIMGUI())
        return false;
    if (!InitBlocksManager())
        return false;
    if (!InitShaders())
        return false;

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    SDL_GL_SetSwapInterval(0);

    InitTexture();
    InitGBuffer();
    InitZBuffer();

    float quadVertices[] =
    {
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f, 0.0f,
         1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        -1.0f,  1.0f, 0.0f, 0.0f, 1.0f,
         1.0f, -1.0f, 0.0f, 1.0f, 0.0f,
         1.0f,  1.0f, 0.0f, 1.0f, 1.0f
    };

    glGenVertexArrays(1, &m_quadVAO);
    glGenBuffers(1, &m_quadVBO);

    glBindVertexArray(m_quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    world.SetSeed(777);
    world.SetLoadingDistance(m_state.loadingDistance);

    ChunkGenerator::InitializeBlocks();
    BlockMeshGenerator::InitialiseCachesMeshes();

    return true;
}

bool Game::InitIMGUI()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io = ImGui::GetIO();

    ImGui::StyleColorsDark();
    if (!ImGui_ImplSDL3_InitForOpenGL(window, glContext))
        return false;
    return ImGui_ImplOpenGL3_Init("#version 330");
}

bool Game::InitWindow()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cout << "Failed to initialize SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    window = SDL_CreateWindow(
        "OpenGLSomething",
        m_state.windowWidth,
        m_state.windowHeight,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
    );
    if (window == nullptr)
    {
        std::cout << "Failed to create SDL window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    glContext = SDL_GL_CreateContext(window);
    if (glContext == nullptr)
    {
        std::cout << "Failed to create OpenGL context: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        window = nullptr;
        SDL_Quit();
        return false;
    }

    if (!SDL_GL_MakeCurrent(window, glContext))
    {
        std::cout << "Failed to make OpenGL context current: " << SDL_GetError() << std::endl;
        SDL_GL_DestroyContext(glContext);
        glContext = nullptr;
        SDL_DestroyWindow(window);
        window = nullptr;
        SDL_Quit();
        return false;
    }

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress)))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        SDL_GL_DestroyContext(glContext);
        glContext = nullptr;
        SDL_DestroyWindow(window);
        window = nullptr;
        SDL_Quit();
        return false;
    }

    std::cout << "Video driver: " << SDL_GetCurrentVideoDriver()
              << ", OpenGL version: " << glGetString(GL_VERSION) << std::endl;

    SDL_GetWindowSizeInPixels(window, &m_state.windowWidth, &m_state.windowHeight);
    glViewport(0, 0, m_state.windowWidth, m_state.windowHeight);

    InputManager::Initialize(window);
    InputManager::SetMouseCursorVisible(false);
    return true;
}

bool Game::InitBlocksManager()
{
    fs::path basePath = fs::current_path();
    
    fs::path blocksJson = basePath / "res" / "blocks" / "blocks.json";
    fs::path geometriesJson = basePath / "res" / "blocks" / "geometries.json";
    
    if (!fs::exists(blocksJson)) {
        std::cout << "Blocks JSON not found: " << blocksJson << std::endl;
        return false;
    }
    if (!fs::exists(geometriesJson)) {
        std::cout << "Geometries JSON not found: " << geometriesJson << std::endl;
        return false;
    }
    
    return BlocksManager::LoadBlocksData(
        blocksJson.string().c_str(), 
        geometriesJson.string().c_str()
    );
}

bool Game::InitShaders()
{
    try
    {
        fs::path basePath = fs::current_path();
        
        fs::path defaultVert = basePath / "res" / "shaders" / "default.vs.glsl";
        fs::path defaultFrag = basePath / "res" / "shaders" / "default.frag.glsl";
        
        if (!fs::exists(defaultVert)) {
            std::cout << "Shader not found: " << defaultVert << std::endl;
            return false;
        }
        if (!fs::exists(defaultFrag)) {
            std::cout << "Shader not found: " << defaultFrag << std::endl;
            return false;
        }
        
        defaultShader = std::make_unique<Shader>(
            defaultVert.string().c_str(),
            defaultFrag.string().c_str()
        );
        
        fs::path hilightVert = basePath / "res" / "shaders" / "hilight.vs.glsl";
        fs::path hilightFrag = basePath / "res" / "shaders" / "hilight.frag.glsl";
        
        if (!fs::exists(hilightVert) || !fs::exists(hilightFrag)) {
            std::cout << "Hilight shaders not found" << std::endl;
            return false;
        }
        
        hilightShader = std::make_unique<Shader>(
            hilightVert.string().c_str(),
            hilightFrag.string().c_str()
        );
        
        fs::path zPrepassVert = basePath / "res" / "shaders" / "zPrepass.vs.glsl";
        fs::path zPrepassFrag = basePath / "res" / "shaders" / "zPrepass.frag.glsl";
        
        if (!fs::exists(zPrepassVert) || !fs::exists(zPrepassFrag)) {
            std::cout << "ZPrepass shaders not found" << std::endl;
            return false;
        }
        
        zPrepassShader = std::make_unique<Shader>(
            zPrepassVert.string().c_str(),
            zPrepassFrag.string().c_str()
        );
        
        fs::path geometryVert = basePath / "res" / "shaders" / "gPass.vs.glsl";
        fs::path geometryFrag = basePath / "res" / "shaders" / "gPass.frag.glsl";
        
        if (!fs::exists(geometryVert) || !fs::exists(geometryFrag)) {
            std::cout << "Geometry shaders not found" << std::endl;
            return false;
        }
        
        geometryShader = std::make_unique<Shader>(
            geometryVert.string().c_str(),
            geometryFrag.string().c_str()
        );
        
        fs::path lightingVert = basePath / "res" / "shaders" / "lightPass.vs.glsl";
        fs::path lightingFrag = basePath / "res" / "shaders" / "lightPass.frag.glsl";
        
        if (!fs::exists(lightingVert) || !fs::exists(lightingFrag)) {
            std::cout << "Lighting shaders not found" << std::endl;
            return false;
        }
        
        lightingShader = std::make_unique<Shader>(
            lightingVert.string().c_str(),
            lightingFrag.string().c_str()
        );

        return true;
    }
    catch (const std::exception& e)
    {
        std::cout << "Failed to initialize shaders: " << e.what() << std::endl;
        return false;
    }
}

void Game::InitTexture()
{
    fs::path basePath = fs::current_path();
    fs::path texturePath = basePath / "res" / "textures" / "blocks.png";
    
    if (!fs::exists(texturePath)) {
        std::cerr << "Texture file not found: " << texturePath << std::endl;
        return;
    }
    
    int width, height, channels;
    unsigned char* image = stbi_load(texturePath.string().c_str(), &width, &height, &channels, STBI_rgb_alpha);

    if (image == nullptr) {
        std::cerr << "Failed to load texture: " << texturePath << std::endl;
        std::cerr << "STBI error: " << stbi_failure_reason() << std::endl;
        return;
    }

    std::cout << "Loaded texture: " << texturePath 
              << " (" << width << "x" << height << ", " << channels << " channels)" << std::endl;

    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    if (channels == 4) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(image);
    glBindTexture(GL_TEXTURE_2D, 0);

    m_blocksTextureAtlas = textureID;
}

void Game::InitGBuffer()
{
    glGenFramebuffers(1, &gBuffer.FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, gBuffer.FBO);

    glGenTextures(static_cast<int>(GBufferTexture::Count), gBuffer.textures);

    glBindTexture(GL_TEXTURE_2D, gBuffer.textures[static_cast<int>(GBufferTexture::Positions)]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, m_state.windowWidth, m_state.windowHeight, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
        gBuffer.textures[static_cast<int>(GBufferTexture::Positions)], 0);

    glBindTexture(GL_TEXTURE_2D, gBuffer.textures[static_cast<int>(GBufferTexture::Normal)]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, m_state.windowWidth, m_state.windowHeight, 0, GL_RGB, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D,
        gBuffer.textures[static_cast<int>(GBufferTexture::Normal)], 0);

    glBindTexture(GL_TEXTURE_2D, gBuffer.textures[static_cast<int>(GBufferTexture::AlbedoSpec)]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_state.windowWidth, m_state.windowHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D,
        gBuffer.textures[static_cast<int>(GBufferTexture::AlbedoSpec)], 0);

    glGenTextures(1, &gBuffer.depthTexture);
    glBindTexture(GL_TEXTURE_2D, gBuffer.depthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, m_state.windowWidth, m_state.windowHeight, 0,
        GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
        gBuffer.depthTexture, 0);

    GLuint attachments[3] =
    {
        GL_COLOR_ATTACHMENT0,
        GL_COLOR_ATTACHMENT1,
        GL_COLOR_ATTACHMENT2
    };
    glDrawBuffers(3, attachments);

    GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE) {
        std::cout << "G-Buffer FBO error: " << status << std::endl;
        switch (status) {
        case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
            std::cout << "Incomplete attachment" << std::endl; break;
        case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
            std::cout << "Missing attachment" << std::endl; break;
        case GL_FRAMEBUFFER_UNSUPPORTED:
            std::cout << "Unsupported format" << std::endl; break;
        }
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Game::InitZBuffer()
{
    glGenFramebuffers(1, &zBuffer.FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, zBuffer.FBO);

    glGenTextures(1, &zBuffer.depthTexture);
    glBindTexture(GL_TEXTURE_2D, zBuffer.depthTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, m_state.windowWidth, m_state.windowHeight, 0,
        GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,
        zBuffer.depthTexture, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cout << "Can not initialise z-prepass" << std::endl;
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
