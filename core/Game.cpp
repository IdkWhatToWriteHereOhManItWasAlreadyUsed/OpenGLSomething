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
#include <world/chunk/rendering/ChunkGraphicalData.h>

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

    renderer.Initialise();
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
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    return true;
}

bool Game::InitWindow()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(m_state.windowWidth, m_state.windowHeight, "OpenGLSomething", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return false;
    }

    glViewport(0, 0, m_state.windowWidth, m_state.windowHeight);

    InputManager::Initialize(window);
    InputManager::SetMouseCursorVisible(false);
    return true;
}

bool Game::InitBlocksManager()
{
    BlocksManager::LoadBlocksData("res/blocks/blocks.json", "res/blocks/geometries.json");
}

bool Game::InitShaders()
{
    return renderer.InitShaders();
}

void Game::Run()
{
    std::thread worldThread(&Game::WorldUpdateLoop, this);
    MainLoop();
    worldThread.join();
}

void Game::MainLoop()
{
    world.Update(camera.Position.x - 16, camera.Position.z - 16);
    while (!glfwWindowShouldClose(window))
    {
        renderer.Clear();
        ProcessInput();

        UpdateTiming();
        UpdatePerformanceStats();
        UpdateCameraMatrices();

        RenderUI();
        RenderWorld();
        RenderCrosshair();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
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
    ImGui::SliderFloat("Light Angle", &m_state.lightAngle, 30.0f, 150.0f);
    ImGui::SliderFloat("Light Radius", &m_state.lightRadius, 100.0f, 50000.0f);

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
    ImGui::End();
}

void Game::UpdateCameraMatrices()
{
    glm::mat4 projection = glm::perspective
    (
        glm::radians(camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );

    glm::mat4 view = camera.GetViewMatrix();

    frustum.update(projection * view);
}

RayCastResult Game::PerformRayCastToBlock() const
{
    glm::vec3 rayStart = camera.Position;
    glm::vec3 rayDir = camera.Front;
    return world.GetBlockPlayerLooksAt(rayStart, rayDir);
}

void Game::RenderWorld()
{
    float lightX = cos(glm::radians(m_state.lightAngle)) * m_state.lightRadius;
    float lightY = sin(glm::radians(m_state.lightAngle)) * m_state.lightRadius;
    glm::vec3 lightPos = glm::vec3(lightX, lightY, 0.0f);

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view =camera.GetViewMatrix();
    glm::mat4 projection = glm::perspective
    (
        glm::radians(camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );

    auto& blocksGraphicalData = world.GetBlocksGraphicalData();
    
    for (auto i = 0; i < static_cast<int>(GeometryType::Count); i++)
    {
        // apply shader variables
        switch (static_cast<GeometryType>(i))
        {
        case GeometryType::Solid:
        {
            renderer.solidShader->Use();
            renderer.solidShader->SetUniformMatrix4fv("projection", projection);
            renderer.solidShader->SetUniformMatrix4fv("view", view);
            renderer.solidShader->SetUniformMatrix4fv("model", model);
            renderer.solidShader->SetUniform3f("cameraPos", camera.Position);
            renderer.solidShader->SetUniform4f("fogColor", 0.52f, 0.8f, 0.96f, 1.0f);
            renderer.solidShader->SetUniform1f("fogEnd", static_cast<GLfloat>(m_state.loadingDistance - 1) * 16.0f);
            renderer.solidShader->SetUniform1f("fogStart", static_cast<GLfloat>(m_state.loadingDistance - 3) * 16.0f);
            renderer.solidShader->SetUniform3f("lightPos", lightPos);
            break;
        }
        case GeometryType::Transparent:
        {
            renderer.transparentShader->Use();
            renderer.transparentShader->SetUniformMatrix4fv("projection", projection);
            renderer.transparentShader->SetUniformMatrix4fv("view", view);
            renderer.transparentShader->SetUniformMatrix4fv("model", model);
            renderer.transparentShader->SetUniform3f("cameraPos", camera.Position);
            renderer.transparentShader->SetUniform4f("fogColor", 0.52f, 0.8f, 0.96f, 1.0f);
            renderer.transparentShader->SetUniform1f("fogEnd", static_cast<GLfloat>(m_state.loadingDistance - 1) * 16.0f);
            renderer.transparentShader->SetUniform1f("fogStart", static_cast<GLfloat>(m_state.loadingDistance - 3) * 16.0f);
            renderer.transparentShader->SetUniform1f("time", static_cast<float>(glfwGetTime()));
            renderer.transparentShader->SetUniform1f("windSpeed", m_state.windSpeed);
            renderer.transparentShader->SetUniform3f("lightPos", lightPos);
            break;
        }
        default:
        {
            break;
        }
        }

        renderer.SetRenderingParams(i);
        blocksGraphicalData[i].LoadGraphicalData();
        for (auto& bufferItem : blocksGraphicalData[i])
        {
            auto [min, max] = bufferItem.AABB;
            if (frustum.isAABBVisible(min, max))
                renderer.AddToBatch(&bufferItem.mesh);
        }
        renderer.RenderMeshes(model, view, projection);
    }

    m_state.lastRCR = PerformRayCastToBlock();
    RenderHighlightCube(m_state.lastRCR);

}

void Game::RenderLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color, float thickness) const
{
    static GLuint VAO = 0, VBO = 0;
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

    renderer.hilightShader->Use();

    glm::mat4 projection = glm::perspective(
        glm::radians(camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 model = glm::mat4(1.0f);

    renderer.hilightShader->SetUniformMatrix4fv("projection", projection);
    renderer.hilightShader->SetUniformMatrix4fv("view", view);
    renderer.hilightShader->SetUniformMatrix4fv("model", model);
    renderer.hilightShader->SetUniform4f("color", color);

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
        glm::radians(camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );
    glm::mat4 view = camera.GetViewMatrix();

    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(rcr.blockPos));
    model = glm::scale(model, glm::vec3(1.01f));

    renderer.hilightShader->Use();
    renderer.hilightShader->SetUniformMatrix4fv("projection", projection);
    renderer.hilightShader->SetUniformMatrix4fv("view", view);
    renderer.hilightShader->SetUniformMatrix4fv("model", model);
    renderer.hilightShader->SetUniform4f("color", glm::vec4(1.0f, 1.0f, 1.0f, 0.2f));

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void Game::RenderCrosshair() const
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

    renderer.hilightShader->Use();

    static glm::mat4 projection = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
    static glm::mat4 view = glm::mat4(1.0f);
    static glm::mat4 model = glm::mat4(1.0f);

    renderer.hilightShader->SetUniformMatrix4fv("projection", projection);
    renderer.hilightShader->SetUniformMatrix4fv("view", view);
    renderer.hilightShader->SetUniformMatrix4fv("model", model);
    renderer.hilightShader->SetUniform4f("color", glm::vec4(1.0f, 1.0f, 1.0f, 0.9f));

    glDisable(GL_DEPTH_TEST);

    glLineWidth(2.0f);
    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 4);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
}

void Game::WorldUpdateLoop()
{
    while (!glfwWindowShouldClose(window))
    {
        ImGui_ImplGlfw_Sleep(100);
        world.Update(camera.Position.x, camera.Position.z);
    }
}

void Game::ProcessInput()
{
    glm::vec2 mouseOffset = InputManager::GetMouseDelta();
    if (InputManager::IsKeyDown(GLFW_KEY_W))
        camera.ProcessKeyboard(FORWARD, m_state.deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_S))
        camera.ProcessKeyboard(BACKWARD, m_state.deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_A))
        camera.ProcessKeyboard(LEFT, m_state.deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_D))
        camera.ProcessKeyboard(RIGHT, m_state.deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_ESCAPE))
        glfwSetWindowShouldClose(window, true);

    InputManager::UpdateCursorLock();

    if (InputManager::lockCursor)
    {
        camera.ProcessMouseMovement(mouseOffset.x, mouseOffset.y);
        if (InputManager::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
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
            if (InputManager::IsMouseButtonPressed(GLFW_MOUSE_BUTTON_LEFT))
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
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
}