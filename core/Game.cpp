#include "Game.h"

#ifdef БОЖЕ_ЧЕЛ
    #include <windows.h>
    #include <psapi.h>
#endif 

#include <renderer/Frustum.h>
#include <world/block/BlockMeshGenerator.h>
#include <renderer/Shader.h>
#include <world/chunk/generation/ChunkGenerator.h>
#include <world/chunk/rendering/RayCaster.h>
#include <thread>
#include <world/block/BlocksManager.h>
#include <imgui/imgui.h>
#include <exception>
#include <memory>
#include "InputManager.h"
#include <iostream>
#include <cmath>
#include "Camera.h"
#include <imgui/imgui_impl_glfw.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <imgui/imgui_impl_opengl3.h>
#include <glm/fwd.hpp>
#include <world/block/Block.h>

Game::Game()
{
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

    m_state.renderer.Initialise();
    m_state.world.SetSeed(777);
    m_state.world.SetLoadingDistance(m_state.loadingDistance);

    ChunkGenerator::InitializeBlocks();
    BlockMeshGenerator::InitialiseCachesMeshes();

    return true;
}

bool Game::InitIMGUI()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    m_state.io = ImGui::GetIO();

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(m_state.window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    return true;
}

bool Game::InitWindow()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_state.window = glfwCreateWindow(m_state.windowWidth, m_state.windowHeight, "Bibidjon", nullptr, nullptr);
    if (m_state.window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_state.window);
    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return false;
    }

    glViewport(0, 0, m_state.windowWidth, m_state.windowHeight);

    InputManager::Initialize(m_state.window);
    InputManager::SetMouseCursorVisible(false);
    return true;
}

bool Game::InitBlocksManager()
{
    BlocksManager::LoadBlocksData("res/blocks/blocks.json", "res/blocks/geometries.json");
}

bool Game::InitShaders()
{
    try
    {
        m_state.solidShader = std::make_unique<Shader>("res/shaders/default.vs", "res/shaders/default.frag");
        m_state.transparentShader = std::make_unique<Shader>("res/shaders/transparent.vs", "res/shaders/default.frag");
        m_state.hilightShader = std::make_unique<Shader>("res/shaders/hilight.vs", "res/shaders/hilight.frag");
        return true;
    }
    catch (const std::exception& e)
    {
        std::cout << "Failed to initialize shaders: " << e.what() << std::endl;
        return false;
    }
}

void Game::Run()
{
    std::thread worldThread(&Game::WorldUpdateLoop, this);
    MainLoop();
    worldThread.join();
}

void Game::MainLoop()
{
    m_state.world.UpdateChunks(m_state.camera.Position.x, m_state.camera.Position.z, true);

    while (!glfwWindowShouldClose(m_state.window))
    {
        m_state.renderer.Clear();
        ProcessInput();

        UpdateTiming();
        UpdatePerformanceStats();
        UpdateCameraMatrices();

        RenderUI();
        RenderWorld();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(m_state.window);
        glfwPollEvents();
    }
}

void Game::UpdateTiming()
{
    float currentFrame = glfwGetTime();
    m_state.deltaTime = currentFrame - m_state.lastFrame;
    m_state.lastFrame = currentFrame;
}

void Game::UpdatePerformanceStats()
{
    static float lastFPSTime = 0.0f;
    static int frameCount = 0;
    static size_t initialMemory = 0;

    float currentFrame = glfwGetTime();
    frameCount++;

    float timeSinceLastFPS = currentFrame - lastFPSTime;
    if (timeSinceLastFPS >= 1.0f)
    {
        m_state.displayedFPS = static_cast<float>(frameCount) / timeSinceLastFPS;
        frameCount = 0;
        lastFPSTime = currentFrame;

#ifdef БОЖЕ_ЧЕЛ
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

void Game::RenderUI()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("Position: (%.2f, %.2f, %.2f)", m_state.camera.Position.x, m_state.camera.Position.y, m_state.camera.Position.z);
    ImGui::Text("Yaw: %.2f", m_state.camera.Yaw);
    ImGui::Text("Pitch: %.2f", m_state.camera.Pitch);
    ImGui::Text("FPS: %.1f", m_state.displayedFPS);

#ifdef БОЖЕ_ЧЕЛ
    ImGui::Text("Memory: %.2f MB", m_state.memoryMB);
    ImGui::Text("Memory Change: %+f MB", m_state.memoryChangeMB);
#endif

    if (ImGui::SliderInt("Loading Distance", &m_state.loadingDistance, 1, 52))
    {
        m_state.world.SetLoadingDistance(m_state.loadingDistance);
        m_state.forceWorldUpdate = true;
    }

    ImGui::SliderFloat("Speed", &m_state.camera.MovementSpeed, 10.0f, 520.0f);
    ImGui::SliderFloat("windSpeed", &m_state.windSpeed, 0.0f, 40.0f);
    ImGui::SliderFloat("FOV", &m_state.camera.Zoom, 1.0f, 100.0f);
    ImGui::SliderFloat("Light Angle", &m_state.lightAngle, 30.0f, 150.0f);
    ImGui::SliderFloat("Light Radius", &m_state.lightRadius, 100.0f, 50000.0f);

    ImGui::Separator();
    if (ImGui::BeginCombo("Selected Block", m_state.selectedBlock.blockInfo ? m_state.selectedBlock.blockInfo->block_name.c_str() : "None"))
    {
        for (const auto& blockInfo : BlocksManager::GetAllBlockTypes())
        {
            bool isSelected = m_state.selectedBlock.blockInfo && m_state.selectedBlock.blockInfo->block_name == blockInfo->block_name;
            if (ImGui::Selectable(blockInfo->block_name.c_str(), isSelected)) {
                m_state.selectedBlock = Block(blockInfo.get());
            }
            if (isSelected) {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }
    ImGui::End();
}

void Game::UpdateCameraMatrices()
{
    glm::mat4 projection = glm::perspective(
        glm::radians(m_state.camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );

    glm::mat4 view = m_state.camera.GetViewMatrix();

    m_state.frustum.update(projection * view);
}

RayCastResult Game::PerformRayCast()
{
    glm::vec3 rayStart = m_state.camera.Position;
    glm::vec3 rayDir = m_state.camera.Front;
    return m_state.world.GetBlockPlayerLooksAt(rayStart + (rayDir * glm::vec3(1.2,1.2,1.2)), rayDir);
}

void Game::RenderWorld()
{
    float lightX = cos(glm::radians(m_state.lightAngle)) * m_state.lightRadius;
    float lightY = sin(glm::radians(m_state.lightAngle)) * m_state.lightRadius;
    glm::vec3 lightPos = glm::vec3(lightX, lightY, 0.0f);


    glm::mat4 projection = glm::perspective(
        glm::radians(m_state.camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );

    glm::mat4 view = m_state.camera.GetViewMatrix();
    glm::mat4 model = glm::mat4(1.0f);

    m_state.solidShader->Use();
    m_state.solidShader->SetUniformMatrix4fv("projection", projection);
    m_state.solidShader->SetUniformMatrix4fv("view", view);
    m_state.solidShader->SetUniformMatrix4fv("model", model);
    m_state.solidShader->SetUniform3f("cameraPos", m_state.camera.Position);
    m_state.solidShader->SetUniform4f("fogColor", 0.52f, 0.8f, 0.96f, 1.0f);
    m_state.solidShader->SetUniform1f("fogEnd", static_cast<GLfloat>(m_state.loadingDistance - 1) * 16.0f);
    m_state.solidShader->SetUniform1f("fogStart", static_cast<GLfloat>(m_state.loadingDistance - 3) * 16.0f);
    m_state.solidShader->SetUniform3f("lightPos", lightPos);   

    auto& solidBlocksGraphicalData = m_state.world.GetSolidBlocksGraphicalData();
    solidBlocksGraphicalData.LoadGraphicalData();

    for (auto& bufferItem : solidBlocksGraphicalData)
    {
        auto [min, max] = bufferItem.AABB;
        if (m_state.frustum.isAABBVisible(min, max))
            m_state.renderer.AddToBatch(&bufferItem.mesh);
    }

    m_state.renderer.RenderMeshes(model, view, projection);

    m_state.transparentShader->Use();
    m_state.transparentShader->SetUniformMatrix4fv("projection", projection);
    m_state.transparentShader->SetUniformMatrix4fv("view", view);
    m_state.transparentShader->SetUniformMatrix4fv("model", model);
    m_state.transparentShader->SetUniform3f("cameraPos", m_state.camera.Position);
    m_state.transparentShader->SetUniform4f("fogColor", 0.52f, 0.8f, 0.96f, 1.0f);
    m_state.transparentShader->SetUniform1f("fogEnd", static_cast<GLfloat>(m_state.loadingDistance - 1) * 16.0f);
    m_state.transparentShader->SetUniform1f("fogStart", static_cast<GLfloat>(m_state.loadingDistance - 3) * 16.0f);
    m_state.transparentShader->SetUniform1f("time", static_cast<float>(glfwGetTime()));
    m_state.transparentShader->SetUniform1f("windSpeed", m_state.windSpeed);
    m_state.transparentShader->SetUniform3f("lightPos", lightPos);

    auto& transparentBlocksGraphicalData = m_state.world.GetTransparentBlocksGraphicalData();
    transparentBlocksGraphicalData.LoadGraphicalData();

    for (auto& bufferItem : transparentBlocksGraphicalData)
    {
        auto [min, max] = bufferItem.AABB;
        if (m_state.frustum.isAABBVisible(min, max))
            m_state.renderer.AddToBatch(&bufferItem.mesh);
    }

    m_state.renderer.RenderMeshes(model, view, projection);
    
    m_state.lastRCR = PerformRayCast();
    RenderHighlightCube(m_state.lastRCR);
   // RenderHighlightCube(m_state.lastRCR);

   // RenderLine(glm::vec3(0, 100, 0), m_state.lastRCR.blockPos, { 1.0f, 0, 0, 1 }, 5.3);

   // RenderLine(glm::vec3(0, 100, 0), m_state.lastRCR.hitPoint, { 1.0f, 0, 0, 1 }, 5.3);
    /*
    RenderLine(m_state.camera.Position + glm::vec3(0.1f, 0.1f, 0.1f), m_state.lastRCR.blockPos, { 1.0f, 0, 0, 1 }, 5.3);

    RenderLine(m_state.camera.Position + glm::vec3(0.1f, 0.1f, 0.1f), m_state.lastRCR.hitPoint, { 1.0f, 0, 0, 1 }, 5.3);
    

    auto debug_raycast = RayCaster::castRayThroughBlocks(glm::vec3(100, 100, 100), m_state.camera.Front, m_state.world, 100);
    for (auto& rcr : debug_raycast)
    {
        RenderHighlightCube(rcr);
        RenderLine(m_state.camera.Position + glm::vec3(0.1f, 0.1f, 0.1f), rcr.hitPoint, { 1.0f, 0, 0, 1 }, 5.3);
    }
    */

    /*
    glm::vec3 rayStart = m_state.camera.Position + glm::vec3(1.0f, 1.0f, 1.0f);
    glm::vec3 rayDir = m_state.camera.Front;
    auto debug_raycast = RayCaster::castRayThroughBlocks(rayStart, rayDir, m_state.world);
    for (auto& rcr : debug_raycast)
    {
        RenderLineCube(rcr.blockPos, { 0.0f, 1, 0,1  }, 2.0f);
    }

    RenderLine(m_state.camera.Position + glm::vec3(-1.0f, -1.0f, -1.0f), rcr.blockPos, {1.0f, 0, 0,1}, 5.3);
    */
    RenderCrosshair();
}

void Game::RenderLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color, float thickness)
{
    static GLuint VAO = 0, VBO = 0;

    // Вершины линии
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

    // Используем шейдер выделения для простоты (можно создать отдельный шейдер для линий)
    m_state.hilightShader->Use();

    glm::mat4 projection = glm::perspective(
        glm::radians(m_state.camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );
    glm::mat4 view = m_state.camera.GetViewMatrix();
    glm::mat4 model = glm::mat4(1.0f);



    m_state.hilightShader->SetUniformMatrix4fv("projection", projection);
    m_state.hilightShader->SetUniformMatrix4fv("view", view);
    m_state.hilightShader->SetUniformMatrix4fv("model", model);
    m_state.hilightShader->SetUniform4f("color", color);

    // Устанавливаем толщину линии
    glLineWidth(thickness);

    // Включаем сглаживание линий для лучшего вида
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 2);
    glBindVertexArray(0);

    // Возвращаем настройки по умолчанию
    glDisable(GL_LINE_SMOOTH);
    glDisable(GL_BLEND);
    glLineWidth(1.0f);
}

void Game::RenderHighlightCube(const RayCastResult& rcr)
{
   // if (!rcr.hit) return;

    static GLuint VAO = 0, VBO = 0;
    static glm::vec3 vertices[] =
    {
        // Передняя грань (CW)
        {-0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, -0.5f, -0.5f},
        {0.5f, 0.5f, -0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f},

        // Задняя грань (CW)
        {-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.5f, 0.5f, 0.5f},
        {0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}, {-0.5f, -0.5f, 0.5f},

        // Левая грань (CW)
        {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, -0.5f},
        {-0.5f, 0.5f, 0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f, 0.5f},

        // Правая грань (CW)
        {0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, 0.5f, 0.5f},
        {0.5f, 0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, -0.5f},

        // Нижняя грань (CW)
        {-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, 0.5f},
        {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, -0.5f},

        // Верхняя грань (CW)
        {-0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, 0.5f},
        {0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}
    };

    if (VAO == 0)
    {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);
    }

    glm::mat4 projection = glm::perspective(
        glm::radians(m_state.camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );
    glm::mat4 view = m_state.camera.GetViewMatrix();

    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(rcr.blockPos));
    model = glm::scale(model, glm::vec3(1.01f));

    m_state.hilightShader->Use();
    m_state.hilightShader->SetUniformMatrix4fv("projection", projection);
    m_state.hilightShader->SetUniformMatrix4fv("view", view);
    m_state.hilightShader->SetUniformMatrix4fv("model", model);
    m_state.hilightShader->SetUniform4f("color", glm::vec4(1.0f, 1.0f, 1.0f, 0.2f));

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void Game::RenderCrosshair()
{
    static GLuint VAO = 0, VBO = 0;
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

    m_state.hilightShader->Use();

    static glm::mat4 projection = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
    static glm::mat4 view = glm::mat4(1.0f);
    static glm::mat4 model = glm::mat4(1.0f);

    m_state.hilightShader->SetUniformMatrix4fv("projection", projection);
    m_state.hilightShader->SetUniformMatrix4fv("view", view);
    m_state.hilightShader->SetUniformMatrix4fv("model", model);
    m_state.hilightShader->SetUniform4f("color", glm::vec4(1.0f, 1.0f, 1.0f, 0.9f));

    glDisable(GL_DEPTH_TEST);

    glLineWidth(2.0f);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 4);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
}

void Game::WorldUpdateLoop()
{
    while (!glfwWindowShouldClose(m_state.window))
    {
        ImGui_ImplGlfw_Sleep(100);
        // вот переделать эту хуету кринжовую надо
        // какой нахуй форс апдейт
        m_state.world.UpdateChunks(m_state.camera.Position.x, m_state.camera.Position.z, m_state.forceWorldUpdate);
        // вот переделать эту хуету кринжовую надо
        // какой нахуй форс апдейт
        if (m_state.forceWorldUpdate)
        {
            m_state.forceWorldUpdate = false;
        }
    }
}

void Game::ProcessInput()
{
    glm::vec2 mouseOffset = InputManager::GetMouseDelta();
    if (InputManager::IsKeyDown(GLFW_KEY_W))
        m_state.camera.ProcessKeyboard(FORWARD, m_state.deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_S))
        m_state.camera.ProcessKeyboard(BACKWARD, m_state.deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_A))
        m_state.camera.ProcessKeyboard(LEFT, m_state.deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_D))
        m_state.camera.ProcessKeyboard(RIGHT, m_state.deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_ESCAPE))
        glfwSetWindowShouldClose(m_state.window, true);

    InputManager::UpdateCursorLock();

    if (InputManager::lockCursor)
    {
        m_state.camera.ProcessMouseMovement(mouseOffset.x, mouseOffset.y);
        if (InputManager::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
        {
            if (m_state.selectedBlock.blockInfo)
            {
                m_state.world.SetBlock(m_state.lastRCR.facePos.x,
                    m_state.lastRCR.facePos.y,
                    m_state.lastRCR.facePos.z, m_state.selectedBlock);

                // вот переделать эту хуету кринжовую надо
                // какой нахуй форс апдейт
                m_state.forceWorldUpdate = true;
            }
        }
        else
        {
            if (InputManager::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT))
            {
                if (m_state.lastRCR.blockInfo)
                {
                    auto block = Block(BlocksManager::GetBlockInfoByName("air"));
                    m_state.world.SetBlock(m_state.lastRCR.blockPos.x, m_state.lastRCR.blockPos.y, m_state.lastRCR.blockPos.z, block);
                    m_state.forceWorldUpdate = true;
                }
            }
        }
    }

    

    InputManager::Update();
}

void Game::Cleanup()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
}