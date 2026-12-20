#include <core/Game.hpp>
#include <cstdint>

#ifdef BOJE_CHEL
#include <windows.h>
#include <psapi.h>
#endif 

#include <render/Frustum.hpp>
#include <world/block/BlockMeshGenerator.hpp>
#include <render/Shader.hpp>
#include <world/chunk/generation/ChunkGenerator.hpp>
#include <world/chunk/rendering/RayCaster.hpp>
#include <thread>
#include <world/block/BlocksManager.hpp>
#include <imgui.h>
#include <input/InputManager.hpp>
#include <imgui_impl_sdl3.h>
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <imgui_impl_opengl3.h>
#include <glm/fwd.hpp>
#include <world/block/Block.hpp>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>
#include <render/lighting/Lights.hpp>

void Game::Run()
{
    m_running = true;
    std::thread worldThread(&Game::WorldUpdateLoop, this);
    world.Update(camera.Position.x - 16, camera.Position.z - 16);
    MainLoop();
    m_running = false;
    worldThread.join();
}

void Game::MainLoop()
{
    while (m_running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL3_ProcessEvent(&event);
            InputManager::ProcessEvent(&event);

            if (event.type == SDL_EVENT_QUIT ||
                event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
            {
                m_running = false;
            }
        }

        ProcessInput();

        UpdateTiming();
        UpdatePerformanceStats();
        UpdateCameraMatrices();

        RenderWorld();
        RenderCrosshair();

        RenderUI();
        SDL_GL_SwapWindow(window);
    }
}

void Game::UpdateTiming()
{
    float currentFrame = static_cast<float>(SDL_GetTicks()) / 1000.0f;
    m_state.deltaTime = currentFrame - m_state.lastFrame;
    m_state.lastFrame = currentFrame;
}

void Game::UpdatePerformanceStats()
{
    static double lastFPSTime = 0.0;
    static int frameCount = 0;
    static size_t initialMemory = 0;

    double currentFrame = static_cast<double>(SDL_GetTicks()) / 1000.0;
    frameCount++;

    double timeSinceLastFPS = currentFrame - lastFPSTime;
    if (timeSinceLastFPS >= 1.0)
    {
        m_state.displayedFPS = static_cast<float>(frameCount) / static_cast<float>(timeSinceLastFPS);
        frameCount = 0;
        lastFPSTime = currentFrame;

#ifdef BOJE_CHEL
        PROCESS_MEMORY_COUNTERS pmc;
        if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)))
        {
            if (initialMemory == 0)
                initialMemory = pmc.WorkingSetSize;

            SIZE_T currentMemory = pmc.WorkingSetSize;
            m_state.memoryMB = static_cast<float>(currentMemory) / (1024.0f * 1024.0f);
            m_state.memoryChangeMB = static_cast<float>(currentMemory - initialMemory) / (1024.0f * 1024.0f);
        }
#endif
    }
}

void Game::UpdateCameraMatrices()
{
    glm::mat4 projection = glm::perspective
    (
        glm::radians(camera.Zoom),
        static_cast<float>(m_state.windowWidth) / static_cast<float>(m_state.windowHeight),
        0.1f,
        1500.0f
    );

    glm::mat4 view = camera.GetViewMatrix();

    frustum.update(projection * view);
}

RayCastResult Game::PerformRayCast() const
{
    glm::vec3 rayStart = camera.Position;
    glm::vec3 rayDir = camera.Front;
    return world.GetBlockPlayerLooksAt(rayStart, rayDir);
}

void Game::WorldUpdateLoop()
{
    while (m_running)
    {
        SDL_Delay(52);
        world.Update(camera.Position.x, camera.Position.z);
    }
}

void Game::ProcessInput()
{
    glm::vec2 mouseOffset = InputManager::GetMouseDelta();
    if (InputManager::IsKeyDown(SDL_SCANCODE_W))
        camera.ProcessKeyboard(FORWARD, m_state.deltaTime);
    if (InputManager::IsKeyDown(SDL_SCANCODE_S))
        camera.ProcessKeyboard(BACKWARD, m_state.deltaTime);
    if (InputManager::IsKeyDown(SDL_SCANCODE_A))
        camera.ProcessKeyboard(LEFT, m_state.deltaTime);
    if (InputManager::IsKeyDown(SDL_SCANCODE_D))
        camera.ProcessKeyboard(RIGHT, m_state.deltaTime);
    if (InputManager::IsKeyDown(SDL_SCANCODE_ESCAPE))
        m_running = false;

    InputManager::UpdateCursorLock();

    if (InputManager::lockCursor)
    {
        camera.ProcessMouseMovement(mouseOffset.x, mouseOffset.y);
        if (InputManager::IsMouseButtonPressed(SDL_BUTTON_RIGHT))
        {
            if (m_state.selectedBlock.blockInfo)
            {
                world.SetBlock(m_state.lastRCR.facePos.x,
                    m_state.lastRCR.facePos.y,
                    m_state.lastRCR.facePos.z, m_state.selectedBlock);
            }
        }
        else
        {
            if (InputManager::IsMouseButtonPressed(SDL_BUTTON_LEFT))
            {
                if (m_state.lastRCR.blockInfo)
                {
                    auto block = Block(BlocksManager::GetBlockInfoByName("air"));
                    world.SetBlock(m_state.lastRCR.blockPos.x, m_state.lastRCR.blockPos.y, m_state.lastRCR.blockPos.z, block);
                }
            }
        }
    }

    InputManager::Update();
}

void Game::Cleanup()
{
    m_running = false;

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    if (glContext)
    {
        SDL_GL_DestroyContext(glContext);
        glContext = nullptr;
    }
    if (window)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    SDL_Quit();
}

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

    std::uint32_t textureID;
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

    std::uint32_t attachments[3] =
    {
        GL_COLOR_ATTACHMENT0,
        GL_COLOR_ATTACHMENT1,
        GL_COLOR_ATTACHMENT2
    };
    glDrawBuffers(3, attachments);

    std::uint32_t status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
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
#ifdef BOJE_CHEL
#include <windows.h>
#include <psapi.h>
#endif 

#include <render/Frustum.hpp>
#include <render/Shader.hpp>
#include <world/chunk/rendering/RayCaster.hpp>
#include <memory>
#include <core/Camera.hpp>
#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <glm/fwd.hpp>
#include <world/block/Block.hpp>
#include <world/chunk/rendering/ChunkGraphicalData.hpp>
#include <render/lighting/Lights.hpp>

void Game::RenderWorld()
{
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom),
        static_cast<float>(m_state.windowWidth) /
        static_cast<float>(m_state.windowHeight),
        0.1f, 1500.0f
    );

    auto& blocksGraphicalData = world.GetBlocksGraphicalData();

    auto& solidGeometry = blocksGraphicalData[static_cast<int>(GeometryType::Solid)];
    solidGeometry.LoadGraphicalData();

    ClearBatchQueue();
    for (auto& bufferItem : solidGeometry)
    {
        auto [min, max] = bufferItem.aabb;

        if (frustum.isAABBVisible(min, max))
            AddToBatch(&bufferItem.mesh);
    }

    if (m_state.useZPrepass)
    {
        SetZPrepassState();

        zPrepassShader->Use();
        zPrepassShader->SetUniformMatrix4fv("view", view);
        zPrepassShader->SetUniformMatrix4fv("projection", projection);
        zPrepassShader->SetUniformMatrix4fv("model", glm::mat4(1.0f));

        RenderMeshes();

        ResetRenderState();
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        CopyDepthFromZBufferToGBuffer();
    }

    SetGeometryPassState(m_state.useZPrepass);

    geometryShader->Use();
    geometryShader->SetUniformMatrix4fv("model", glm::mat4(1.0f));
    geometryShader->SetUniformMatrix4fv("view", view);
    geometryShader->SetUniformMatrix4fv("projection", projection);
    geometryShader->SetUniform1i("blocksTexture", 5);

    RenderMeshes();

    ResetRenderState();
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    ClearBatchQueue();

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDisable(GL_DEPTH_TEST);
    glClearColor(0.52f, 0.8f, 0.96f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    lightingShader->Use();
    lightingShader->SetUniform3f("viewPos", camera.Position);

    lightingShader->SetUniform3f("sunLight.direction",
        glm::vec3(m_state.sunLight.direction));
    lightingShader->SetUniform3f("sunLight.ambient",
        glm::vec3(m_state.sunLight.ambient));
    lightingShader->SetUniform3f("sunLight.diffuse",
        glm::vec3(m_state.sunLight.diffuse));
    lightingShader->SetUniform3f("sunLight.specular",
        glm::vec3(m_state.sunLight.specular));

    lightingShader->SetUniform3f("tempPlayerLight.position",
        glm::vec3(camera.Position));
    lightingShader->SetUniform3f("tempPlayerLight.ambient",
        glm::vec3(m_state.tempPlayerLight.ambient));
    lightingShader->SetUniform3f("tempPlayerLight.diffuse",
        glm::vec3(m_state.tempPlayerLight.diffuse));
    lightingShader->SetUniform3f("tempPlayerLight.specular",
        glm::vec3(m_state.tempPlayerLight.specular));
    lightingShader->SetUniform1f("tempPlayerLight.constant",
        m_state.tempPlayerLight.constant);
    lightingShader->SetUniform1f("tempPlayerLight.linear",
        m_state.tempPlayerLight.linear);
    lightingShader->SetUniform1f("tempPlayerLight.quadratic",
        m_state.tempPlayerLight.quadratic);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, gBuffer.textures[static_cast<int>(GBufferTexture::Positions)]);
    lightingShader->SetUniform1i("gPosition", 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, gBuffer.textures[static_cast<int>(GBufferTexture::Normal)]);
    lightingShader->SetUniform1i("gNormal", 1);

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, gBuffer.textures[static_cast<int>(GBufferTexture::AlbedoSpec)]);
    lightingShader->SetUniform1i("gAlbedoSpec", 2);

    RenderQuad();

    glEnable(GL_DEPTH_TEST);

    auto& transparentGeometry = blocksGraphicalData[static_cast<int>(GeometryType::Transparent)];
    transparentGeometry.LoadGraphicalData();

    ClearBatchQueue();
    for (auto& bufferItem : transparentGeometry)
    {
        auto [min, max] = bufferItem.aabb;
        if (frustum.isAABBVisible(min, max))
            AddToBatch(&bufferItem.mesh);
    }

    CopyDepthFromGBufferToDefault();
    defaultShader->Use();
    defaultShader->SetUniformMatrix4fv("model", glm::mat4(1.0f));
    defaultShader->SetUniformMatrix4fv("view", view);
    defaultShader->SetUniformMatrix4fv("projection", projection);
    defaultShader->SetUniform1i("blocksTexture", 5);
    defaultShader->SetUniform1i("useWindFX", 1);
    defaultShader->SetUniform1f("time", static_cast<float>(SDL_GetTicks()) / 1000.0f);
    defaultShader->SetUniform1f("windSpeed", m_state.windSpeed);
    defaultShader->SetUniform3f("viewPos", camera.Position);

    defaultShader->SetUniform3f("sunLight.direction",
        glm::vec3(m_state.sunLight.direction));
    defaultShader->SetUniform3f("sunLight.ambient",
        glm::vec3(m_state.sunLight.ambient));
    defaultShader->SetUniform3f("sunLight.diffuse",
        glm::vec3(m_state.sunLight.diffuse));
    defaultShader->SetUniform3f("sunLight.specular",
        glm::vec3(m_state.sunLight.specular));

    defaultShader->SetUniform3f("tempPlayerLight.position",
        glm::vec3(camera.Position));
    defaultShader->SetUniform3f("tempPlayerLight.ambient",
        glm::vec3(m_state.tempPlayerLight.ambient));
    defaultShader->SetUniform3f("tempPlayerLight.diffuse",
        glm::vec3(m_state.tempPlayerLight.diffuse));
    defaultShader->SetUniform3f("tempPlayerLight.specular",
        glm::vec3(m_state.tempPlayerLight.specular));
    defaultShader->SetUniform1f("tempPlayerLight.constant",
        m_state.tempPlayerLight.constant);
    defaultShader->SetUniform1f("tempPlayerLight.linear",
        m_state.tempPlayerLight.linear);
    defaultShader->SetUniform1f("tempPlayerLight.quadratic",
        m_state.tempPlayerLight.quadratic);

    ActivateTexture();
    RenderMeshes();

    ClearBatchQueue();

    m_state.lastRCR = PerformRayCast();
    RenderHighlightCube(m_state.lastRCR);
}

void Game::RenderLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color, float thickness) const
{
    static std::uint32_t VAO = 0, VBO = 0;
    glm::vec3 vertices[] = { start, end };

    if (VAO == 0)
    {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
    }

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    hilightShader->Use();

    glm::mat4 projection = glm::perspective(
        glm::radians(camera.Zoom),
        static_cast<float>(m_state.windowWidth) / static_cast<float>(m_state.windowHeight),
        0.1f,
        1500.0f
    );
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 model = glm::mat4(1.0f);

    hilightShader->SetUniformMatrix4fv("projection", projection);
    hilightShader->SetUniformMatrix4fv("view", view);
    hilightShader->SetUniformMatrix4fv("model", model);
    hilightShader->SetUniform4f("color", color);

    glLineWidth(thickness);

    glEnable(GL_LINE_SMOOTH);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 2);
    glBindVertexArray(0);
    glLineWidth(1.0f);
}

void Game::RenderHighlightCube(const RayCastResult& rcr) const
{
    if (!rcr.hit) return;

    static bool initialized = false;
    static std::uint32_t VAOs[6] = { 0 };
    static std::uint32_t VBOs[6] = { 0 };

    static const glm::vec3 faceVertices[6][6] = {
        {
            {-0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, -0.5f, -0.5f},
            {0.5f, 0.5f, -0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}
        },
        {
            {-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.5f, 0.5f, 0.5f},
            {0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}, {-0.5f, -0.5f, 0.5f}
        },
        {
            {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, -0.5f},
            {-0.5f, 0.5f, 0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f, 0.5f}
        },
        {
            {0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, 0.5f, 0.5f},
            {0.5f, 0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, -0.5f}
        },
        {
            {-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, 0.5f},
            {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, -0.5f}
        },
        {
            {-0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, 0.5f},
            {0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}
        }
    };

    static const glm::vec3 normals[6] = {
        glm::vec3(0.0f, 0.0f, -1.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(-1.0f, 0.0f, 0.0f),
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, -1.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    };

    if (!initialized)
    {
        for (int i = 0; i < 6; i++)
        {
            glGenVertexArrays(1, &VAOs[i]);
            glGenBuffers(1, &VBOs[i]);

            glBindVertexArray(VAOs[i]);
            glBindBuffer(GL_ARRAY_BUFFER, VBOs[i]);
            glBufferData(GL_ARRAY_BUFFER, sizeof(faceVertices[i]), faceVertices[i], GL_STATIC_DRAW);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);

            glBindVertexArray(0);
        }
        initialized = true;
    }

    int faceIndex = -1;
    for (int i = 0; i < 6; i++)
    {
        if (glm::all(glm::epsilonEqual(rcr.normal, normals[i], 0.001f)))
        {
            faceIndex = i;
            break;
        }
    }

    if (faceIndex == -1) return;

    glm::mat4 projection = glm::perspective(
        glm::radians(camera.Zoom),
        static_cast<float>(m_state.windowWidth) / static_cast<float>(m_state.windowHeight),
        0.1f,
        1500.0f
    );
    glm::mat4 view = camera.GetViewMatrix();

    glm::vec3 offset = rcr.normal * 0.01f;
    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(rcr.blockPos) + offset);

    hilightShader->Use();
    hilightShader->SetUniformMatrix4fv("projection", projection);
    hilightShader->SetUniformMatrix4fv("view", view);
    hilightShader->SetUniformMatrix4fv("model", model);

    hilightShader->SetUniform4f("color", glm::vec4(1.0f, 1.0f, 1.0f, 0.2f));

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDisable(GL_DEPTH_TEST);

    glBindVertexArray(VAOs[faceIndex]);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
}

void Game::RenderCrosshair() const
{
    static std::uint32_t VAO = 0, VBO = 0;
    static glm::vec2 vertices[] =
    {
        {-0.02f, 0.0f}, {0.02f, 0.0f},
        {0.0f, -0.025f}, {0.0f, 0.025f}
    };

    if (VAO == 0)
    {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);
    }

    hilightShader->Use();

    static glm::mat4 projection = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
    static glm::mat4 view = glm::mat4(1.0f);
    static glm::mat4 model = glm::mat4(1.0f);

    hilightShader->SetUniformMatrix4fv("projection", projection);
    hilightShader->SetUniformMatrix4fv("view", view);
    hilightShader->SetUniformMatrix4fv("model", model);
    hilightShader->SetUniform4f("color", glm::vec4(1.0f, 1.0f, 1.0f, 0.9f));

    glDisable(GL_DEPTH_TEST);

    glLineWidth(2.0f);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 4);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
}

void Game::SetZPrepassState() const
{
    glBindFramebuffer(GL_FRAMEBUFFER, zBuffer.FBO);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDisable(GL_BLEND);
}

void Game::SetGeometryPassState(bool usePrepass) const
{
    glDisable(GL_BLEND);
    glBindFramebuffer(GL_FRAMEBUFFER, gBuffer.FBO);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    if (usePrepass)
    {
        glClear(GL_COLOR_BUFFER_BIT);
        glDepthFunc(GL_EQUAL);
        glDepthMask(GL_FALSE);
    }
    else
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_TRUE);
    }
}

void Game::ResetRenderState()
{
    glDepthFunc(GL_LESS);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
}

void Game::CopyDepthFromZBufferToGBuffer() const
{
    glBindFramebuffer(GL_READ_FRAMEBUFFER, zBuffer.FBO);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, gBuffer.FBO);
    glBlitFramebuffer(0, 0, m_state.windowWidth, m_state.windowHeight, 0, 0,
        m_state.windowWidth, m_state.windowHeight,
        GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Game::CopyDepthFromGBufferToDefault() const
{
    glBindFramebuffer(GL_READ_FRAMEBUFFER, gBuffer.FBO);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glBlitFramebuffer(0, 0, m_state.windowWidth, m_state.windowHeight, 0, 0,
        m_state.windowWidth, m_state.windowHeight,
        GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Game::ActivateTexture() const
{
    glActiveTexture(GL_TEXTURE5);
    glBindTexture(GL_TEXTURE_2D, m_blocksTextureAtlas);
}

void Game::RenderQuad() const
{
    glBindVertexArray(m_quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void Game::RenderMeshes()
{
    ActivateTexture();

    for (auto mesh : m_batchQueue)
    {
        mesh->Draw();
    }
    //std::cout << m_batchQueue.size() << '\n';

    glBindTexture(GL_TEXTURE_2D, 0);
}
#ifdef BOJE_CHEL
#include <windows.h>
#include <psapi.h>
#endif 

#include <render/Frustum.hpp>
#include <world/block/BlockMeshGenerator.hpp>
#include <render/Shader.hpp>
#include <world/chunk/generation/ChunkGenerator.hpp>
#include <world/chunk/rendering/RayCaster.hpp>
#include <world/block/BlocksManager.hpp>
#include <imgui.h>
#include <memory>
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

static void DirectionalLightEditor(DirectionalLight& sunLight)
{
    if (ImGui::CollapsingHeader("Sun Light", ImGuiTreeNodeFlags_DefaultOpen))
    {
        static float timeOfDay = 12.0f;
        ImGui::SliderFloat("Time of Day", &timeOfDay, 0.0f, 24.0f, "%.1f h");

        float t = timeOfDay / 24.0f;
        float angle = (t - 0.25f) * 2.0f * glm::pi<float>();
        float height = glm::sin(angle) * 0.85f;

        float horizontal = glm::sqrt(1.0f - height * height);
        sunLight.direction = glm::normalize(glm::vec3(
            glm::cos(angle) * horizontal,
            height,
            -glm::sin(angle) * horizontal
        ));

        glm::vec3 sunColor;

        if (timeOfDay >= 22.0f || timeOfDay < 4.0f) {
            float nightFactor = (timeOfDay >= 22.0f)
                ? (timeOfDay - 22.0f) / 2.0f
                : (timeOfDay + 2.0f) / 6.0f;
            nightFactor = glm::clamp(nightFactor, 0.0f, 1.0f);

            sunColor = glm::mix(
                glm::vec3(0.08f, 0.08f, 0.12f),
                glm::vec3(0.12f, 0.12f, 0.18f),
                glm::abs(nightFactor - 0.5f) * 2.0f
            );
        }
        else if (timeOfDay >= 4.0f && timeOfDay < 8.0f) {
            float dawnFactor = (timeOfDay - 4.0f) / 4.0f;
            sunColor = glm::mix(
                glm::vec3(0.12f, 0.12f, 0.18f),
                glm::vec3(0.7f, 0.5f, 0.25f),
                dawnFactor
            );
        }
        else if (timeOfDay >= 8.0f && timeOfDay < 16.0f) {
            float dayFactor = (timeOfDay - 8.0f) / 8.0f;
            float whiteness = 1.0f - glm::abs(dayFactor - 0.5f) * 2.0f;

            sunColor = glm::mix(
                glm::vec3(0.8f, 0.75f, 0.65f),
                glm::vec3(1.0f, 0.98f, 0.95f),
                whiteness
            );
        }
        else {
            float duskFactor = (timeOfDay - 16.0f) / 6.0f;
            sunColor = glm::mix(
                glm::vec3(1.0f, 0.98f, 0.95f),
                glm::vec3(0.75f, 0.45f, 0.2f),
                glm::min(duskFactor * 1.5f, 1.0f)
            );

            if (timeOfDay > 20.0f) {
                float toNight = (timeOfDay - 20.0f) / 2.0f;
                sunColor = glm::mix(
                    sunColor,
                    glm::vec3(0.12f, 0.12f, 0.18f),
                    toNight
                );
            }
        }

        float brightness = glm::clamp(height * 0.7f + 0.6f, 0.15f, 1.0f);

        sunLight.ambient = sunColor * (0.25f + 0.15f * brightness);

        sunLight.diffuse = sunColor * (0.4f + 0.3f * brightness);

        sunLight.specular = glm::vec3(0.35f, 0.35f, 0.4f) * brightness * 0.8f;

        ImGui::SeparatorText("Light Balance");

        static float ambientMult = 1.0f;
        static float diffuseMult = 0.8f;

        ImGui::SliderFloat("Ambient Boost", &ambientMult, 0.5f, 1.5f, "x%.2f");
        ImGui::SliderFloat("Diffuse Scale", &diffuseMult, 0.5f, 1.2f, "x%.2f");

        sunLight.ambient *= ambientMult;
        sunLight.diffuse *= diffuseMult;

        float maxDiffuse = 1.2f;
        sunLight.diffuse = glm::min(sunLight.diffuse, glm::vec3(maxDiffuse));

        ImGui::Separator();

        float contrastRatio = glm::length(sunLight.diffuse) / glm::length(sunLight.ambient);
        ImGui::Text("Contrast ratio: %.2f:1", contrastRatio);

        if (timeOfDay >= 22.0f || timeOfDay < 4.0f) {
            ImGui::TextColored(ImVec4(0.5f, 0.5f, 1.0f, 1.0f), "Night (brighter)");
        }

        ImGui::Separator();
        if (ImGui::Button("Soft Morning")) {
            timeOfDay = 7.0f;
            ambientMult = 1.1f;
            diffuseMult = 0.7f;
        }
        ImGui::SameLine();
        if (ImGui::Button("Bright Noon")) {
            timeOfDay = 12.0f;
            ambientMult = 1.0f;
            diffuseMult = 0.9f;
        }
        ImGui::SameLine();
        if (ImGui::Button("Cozy Evening")) {
            timeOfDay = 19.0f;
            ambientMult = 1.2f;
            diffuseMult = 0.6f;
        }
    }
}

static void RenderPointLightControls(PointLight& pointLight)
{
    if (ImGui::CollapsingHeader("Player Light", ImGuiTreeNodeFlags_DefaultOpen))
    {
        static glm::vec3 baseAmbient = glm::vec3(0.1f);
        static glm::vec3 baseDiffuse = glm::vec3(1.0f);
        static glm::vec3 baseSpecular = glm::vec3(1.0f);

        static float ambientIntensity = 1.0f;
        static float diffuseIntensity = 1.0f;
        static float specularIntensity = 1.0f;
        static float radius = 20.0f;

        ImGui::Separator();

        ImGui::SeparatorText("Intensity");

        ImGui::Text("Overall Brightness:");
        if (ImGui::SliderFloat("##OverallBrightness", &diffuseIntensity, 0.0f, 3.0f, "%.2f"))
        {
            pointLight.diffuse = baseDiffuse * diffuseIntensity;
        }

        ImGui::Text("Ambient:");
        if (ImGui::SliderFloat("##AmbientIntensity", &ambientIntensity, 0.0f, 2.0f, "%.2f"))
        {
            pointLight.ambient = baseAmbient * ambientIntensity;
        }

        ImGui::Text("Specular:");
        if (ImGui::SliderFloat("##SpecularIntensity", &specularIntensity, 0.0f, 2.0f, "%.2f"))
        {
            pointLight.specular = baseSpecular * specularIntensity;
        }

        ImGui::SeparatorText("Colors");

        ImGui::Text("Ambient Color");
        if (ImGui::ColorEdit3("##AmbientColor", &baseAmbient[0], ImGuiColorEditFlags_NoInputs))
        {
            pointLight.ambient = baseAmbient * ambientIntensity;
        }

        ImGui::Text("Diffuse Color");
        if (ImGui::ColorEdit3("##DiffuseColor", &baseDiffuse[0], ImGuiColorEditFlags_NoInputs))
        {
            pointLight.diffuse = baseDiffuse * diffuseIntensity;
        }

        ImGui::Text("Specular Color");
        if (ImGui::ColorEdit3("##SpecularColor", &baseSpecular[0], ImGuiColorEditFlags_NoInputs))
        {
            pointLight.specular = baseSpecular * specularIntensity;
        }

        ImGui::SeparatorText("Distance & Falloff");

        ImGui::Text("Light Radius:");
        if (ImGui::SliderFloat("##Radius", &radius, 5.0f, 100.0f, "%.1f units"))
        {
            pointLight.linear = 2.0f / radius;
            pointLight.quadratic = 1.0f / (radius * radius);
        }

        if (ImGui::TreeNode("Advanced Falloff Settings"))
        {
            ImGui::Text("Constant: %.2f", pointLight.constant);
            ImGui::Text("Linear: %.4f", pointLight.linear);
            ImGui::Text("Quadratic: %.6f", pointLight.quadratic);

            ImGui::DragFloat("Linear##Manual", &pointLight.linear, 0.001f, 0.001f, 0.5f, "%.4f");
            ImGui::DragFloat("Quadratic##Manual", &pointLight.quadratic, 0.0001f, 0.0001f, 0.05f, "%.6f");

            ImGui::TreePop();
        }

        ImGui::SeparatorText("Presets");

        ImGui::Text("Quick presets:");

        if (ImGui::Button("Torch"))
        {
            baseDiffuse = glm::vec3(1.0f, 0.4f, 0.1f);
            baseAmbient = glm::vec3(0.3f, 0.12f, 0.03f);
            baseSpecular = glm::vec3(1.0f, 0.5f, 0.2f);
            diffuseIntensity = 1.5f;
            radius = 15.0f;

            pointLight.diffuse = baseDiffuse * diffuseIntensity;
            pointLight.ambient = baseAmbient * ambientIntensity;
            pointLight.specular = baseSpecular * specularIntensity;
            pointLight.linear = 2.0f / radius;
            pointLight.quadratic = 1.0f / (radius * radius);
        }

        ImGui::SameLine();

        if (ImGui::Button("Magic"))
        {
            baseDiffuse = glm::vec3(0.2f, 0.6f, 1.0f);
            baseAmbient = glm::vec3(0.06f, 0.18f, 0.3f);
            baseSpecular = glm::vec3(0.4f, 0.8f, 1.0f);
            diffuseIntensity = 1.2f;
            radius = 25.0f;

            pointLight.diffuse = baseDiffuse * diffuseIntensity;
            pointLight.ambient = baseAmbient * ambientIntensity;
            pointLight.specular = baseSpecular * specularIntensity;
            pointLight.linear = 2.0f / radius;
            pointLight.quadratic = 1.0f / (radius * radius);
        }

        ImGui::SameLine();

        if (ImGui::Button("Bright"))
        {
            baseDiffuse = glm::vec3(1.0f, 1.0f, 0.9f);
            baseAmbient = glm::vec3(0.4f, 0.4f, 0.35f);
            baseSpecular = glm::vec3(1.0f, 1.0f, 0.95f);
            diffuseIntensity = 2.0f;
            radius = 30.0f;

            pointLight.diffuse = baseDiffuse * diffuseIntensity;
            pointLight.ambient = baseAmbient * ambientIntensity;
            pointLight.specular = baseSpecular * specularIntensity;
            pointLight.linear = 2.0f / radius;
            pointLight.quadratic = 1.0f / (radius * radius);
        }

        ImGui::SameLine();

        if (ImGui::Button("Dim"))
        {
            baseDiffuse = glm::vec3(0.8f, 0.8f, 0.8f);
            baseAmbient = glm::vec3(0.2f, 0.2f, 0.2f);
            baseSpecular = glm::vec3(0.5f, 0.5f, 0.5f);
            diffuseIntensity = 0.7f;
            radius = 10.0f;

            pointLight.diffuse = baseDiffuse * diffuseIntensity;
            pointLight.ambient = baseAmbient * ambientIntensity;
            pointLight.specular = baseSpecular * specularIntensity;
            pointLight.linear = 2.0f / radius;
            pointLight.quadratic = 1.0f / (radius * radius);
        }

        ImGui::Separator();

        if (ImGui::Button("Reset to Default"))
        {
            pointLight.position = glm::vec3(0.0f, 1.0f, 0.0f);
            baseAmbient = glm::vec3(0.2f, 0.2f, 0.2f);
            baseDiffuse = glm::vec3(1.0f, 0.9f, 0.7f);
            baseSpecular = glm::vec3(1.0f, 1.0f, 0.9f);

            ambientIntensity = 1.0f;
            diffuseIntensity = 1.0f;
            specularIntensity = 1.0f;
            radius = 20.0f;

            pointLight.ambient = baseAmbient * ambientIntensity;
            pointLight.diffuse = baseDiffuse * diffuseIntensity;
            pointLight.specular = baseSpecular * specularIntensity;
            pointLight.constant = 1.0f;
            pointLight.linear = 2.0f / radius;
            pointLight.quadratic = 1.0f / (radius * radius);
        }

        ImGui::SameLine();

        if (ImGui::Button("Toggle ON/OFF"))
        {
            static bool wasEnabled = false;
            if (wasEnabled)
            {
                static glm::vec3 savedAmbient = pointLight.ambient;
                static glm::vec3 savedDiffuse = pointLight.diffuse;
                static glm::vec3 savedSpecular = pointLight.specular;

                pointLight.ambient = glm::vec3(0.0f);
                pointLight.diffuse = glm::vec3(0.0f);
                pointLight.specular = glm::vec3(0.0f);
                wasEnabled = false;
            }
            else
            {
                pointLight.ambient = baseAmbient * ambientIntensity;
                pointLight.diffuse = baseDiffuse * diffuseIntensity;
                pointLight.specular = baseSpecular * specularIntensity;
                wasEnabled = true;
            }
        }
    }
}

void Game::RenderUI()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("Position: (%.2f, %.2f, %.2f)", camera.Position.x, camera.Position.y, camera.Position.z);
    ImGui::Text("Yaw: %.2f", camera.Yaw);
    ImGui::Text("Pitch: %.2f", camera.Pitch);
    ImGui::Text("FPS: %.1f", m_state.displayedFPS);

#ifdef БОЖЕ_ЧЕЛ
    ImGui::Text("Memory: %.2f MB", m_state.memoryMB);
    ImGui::Text("Memory Change: %+f MB", m_state.memoryChangeMB);
#endif

    if (ImGui::SliderInt("Loading Distance", &m_state.loadingDistance, 1, 52))
    {
        world.SetLoadingDistance(m_state.loadingDistance);
    }

    ImGui::SliderFloat("Speed", &camera.MovementSpeed, 10.0f, 520.0f);
    ImGui::SliderFloat("windSpeed", &m_state.windSpeed, 0.0f, 40.0f);
    ImGui::SliderFloat("FOV", &camera.Zoom, 1.0f, 100.0f);
    ImGui::Checkbox("Z-Prepass", &m_state.useZPrepass);

    ImGui::Separator();
    if (ImGui::BeginCombo("Selected Block", m_state.selectedBlock.blockInfo ? m_state.selectedBlock.blockInfo->block_name.c_str() : "None"))
    {
        for (const auto& blockInfo : BlocksManager::GetAllBlockTypes())
        {
            bool isSelected = m_state.selectedBlock.blockInfo && m_state.selectedBlock.blockInfo->block_name == blockInfo->block_name;
            if (ImGui::Selectable(blockInfo->block_name.c_str(), isSelected))
                m_state.selectedBlock = Block(blockInfo.get());

            if (isSelected)
                ImGui::SetItemDefaultFocus();

        }
        ImGui::EndCombo();
    }

    DirectionalLightEditor(m_state.sunLight);
    RenderPointLightControls(m_state.tempPlayerLight);

    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
