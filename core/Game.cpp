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
#include <renderer/lighting/Lights.h>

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
    return BlocksManager::LoadBlocksData("res/blocks/blocks.json", "res/blocks/geometries.json");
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

void DirectionalLightEditor(DirectionalLight& sunLight)
{
    if (ImGui::CollapsingHeader("Sun Light", ImGuiTreeNodeFlags_DefaultOpen))
    {
        static float timeOfDay = 12.0f;
        ImGui::SliderFloat("Time of Day", &timeOfDay, 0.0f, 24.0f, "%.1f h");

        // ==================== РАСЧЕТ ПОЛОЖЕНИЯ ====================
        float t = timeOfDay / 24.0f;
        float angle = (t - 0.25f) * 2.0f * glm::pi<float>();
        float height = glm::sin(angle) * 0.85f;

        // Направление лучей
        float horizontal = glm::sqrt(1.0f - height * height);
        sunLight.direction = glm::normalize(glm::vec3(
            glm::cos(angle) * horizontal,
            height,
            -glm::sin(angle) * horizontal
        ));

        // ==================== ЦВЕТА (МЕНЕЕ НАСЫЩЕННЫЕ) ====================
        glm::vec3 sunColor;

        if (timeOfDay >= 22.0f || timeOfDay < 4.0f) {
            // Ночь - ЧУТЬ ЯРЧЕ
            float nightFactor = (timeOfDay >= 22.0f)
                ? (timeOfDay - 22.0f) / 2.0f
                : (timeOfDay + 2.0f) / 6.0f;
            nightFactor = glm::clamp(nightFactor, 0.0f, 1.0f);

            sunColor = glm::mix(
                glm::vec3(0.08f, 0.08f, 0.12f),   // Полночь (ярче!)
                glm::vec3(0.12f, 0.12f, 0.18f),   // Граница ночи (ярче!)
                glm::abs(nightFactor - 0.5f) * 2.0f
            );
        }
        else if (timeOfDay >= 4.0f && timeOfDay < 8.0f) {
            // Восход - МЕНЕЕ НАСЫЩЕННЫЙ
            float dawnFactor = (timeOfDay - 4.0f) / 4.0f;
            sunColor = glm::mix(
                glm::vec3(0.12f, 0.12f, 0.18f),   // Ночь
                glm::vec3(0.7f, 0.5f, 0.25f),     // Восход (менее насыщенный)
                dawnFactor
            );
        }
        else if (timeOfDay >= 8.0f && timeOfDay < 16.0f) {
            // День - БЛЕДНО-БЕЛЫЙ
            float dayFactor = (timeOfDay - 8.0f) / 8.0f;
            float whiteness = 1.0f - glm::abs(dayFactor - 0.5f) * 2.0f;

            // Более бледные цвета
            sunColor = glm::mix(
                glm::vec3(0.8f, 0.75f, 0.65f),    // Утро/вечер (бледный)
                glm::vec3(1.0f, 0.98f, 0.95f),    // Полдень (почти белый)
                whiteness
            );
        }
        else {
            // Закат - МЕНЕЕ НАСЫЩЕННЫЙ
            float duskFactor = (timeOfDay - 16.0f) / 6.0f;
            sunColor = glm::mix(
                glm::vec3(1.0f, 0.98f, 0.95f),    // День
                glm::vec3(0.75f, 0.45f, 0.2f),    // Закат (менее насыщенный)
                glm::min(duskFactor * 1.5f, 1.0f)
            );

            if (timeOfDay > 20.0f) {
                float toNight = (timeOfDay - 20.0f) / 2.0f;
                sunColor = glm::mix(
                    sunColor,
                    glm::vec3(0.12f, 0.12f, 0.18f), // Ночь (ярче!)
                    toNight
                );
            }
        }

        // ==================== ОСВЕЩЕНИЕ С МЕНЬШИМ КОНТРАСТОМ ====================
        // Общая яркость - делаем более плавной
        float brightness = glm::clamp(height * 0.7f + 0.6f, 0.15f, 1.0f); // Меньше контраста

        // Ambient: УВЕЛИЧИВАЕМ для меньшего контраста
        // Раньше было 0.15f + 0.15f * brightness
        sunLight.ambient = sunColor * (0.25f + 0.15f * brightness); // Ярче!

        // Diffuse: УМЕНЬШАЕМ диапазон для меньшего контраста
        // Раньше было 0.3f + 0.5f * brightness
        sunLight.diffuse = sunColor * (0.4f + 0.3f * brightness); // Меньше контраста

        // Specular: еще менее яркие
        sunLight.specular = glm::vec3(0.35f, 0.35f, 0.4f) * brightness * 0.8f;

        // ==================== ДОПОЛНИТЕЛЬНЫЙ КОНТРОЛЬ КОНТРАСТА ====================
        ImGui::SeparatorText("Light Balance");

        static float ambientMult = 1.0f;
        static float diffuseMult = 0.8f; // Уменьшаем diffuse по умолчанию

        ImGui::SliderFloat("Ambient Boost", &ambientMult, 0.5f, 1.5f, "x%.2f");
        ImGui::SliderFloat("Diffuse Scale", &diffuseMult, 0.5f, 1.2f, "x%.2f");

        // Применяем множители
        sunLight.ambient *= ambientMult;
        sunLight.diffuse *= diffuseMult;

        // Гарантируем, что diffuse не станет слишком ярким
        float maxDiffuse = 1.2f;
        sunLight.diffuse = glm::min(sunLight.diffuse, glm::vec3(maxDiffuse));

        // ==================== ИНФОРМАЦИЯ ====================
        ImGui::Separator();

        // Контрастность (отношение diffuse к ambient)
        float contrastRatio = glm::length(sunLight.diffuse) / glm::length(sunLight.ambient);
        ImGui::Text("Contrast ratio: %.2f:1", contrastRatio);

        // Яркость ночью
        if (timeOfDay >= 22.0f || timeOfDay < 4.0f) {
            ImGui::TextColored(ImVec4(0.5f, 0.5f, 1.0f, 1.0f), "Night (brighter)");
        }

        // Быстрые пресеты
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
        renderer.defaultShader->Use();
        renderer.defaultShader->SetUniformMatrix4fv("projection", projection);
        renderer.defaultShader->SetUniformMatrix4fv("view", view);
        renderer.defaultShader->SetUniformMatrix4fv("model", model);
        renderer.defaultShader->SetUniform3f("viewPos", camera.Position);
        renderer.defaultShader->SetUniform4f("fogColor", 0.52f, 0.8f, 0.96f, 1.0f);
        renderer.defaultShader->SetUniform1f("fogEnd", static_cast<GLfloat>(m_state.loadingDistance - 1) * 16.0f);
        renderer.defaultShader->SetUniform1f("time", static_cast<float>(glfwGetTime()));
        renderer.defaultShader->SetUniform1f("fogStart", static_cast<GLfloat>(m_state.loadingDistance - 3) * 16.0f);
        renderer.defaultShader->SetUniform1f("time", static_cast<float>(glfwGetTime()));
        renderer.defaultShader->SetUniform1f("windSpeed", m_state.windSpeed);

        renderer.defaultShader->SetUniform3f("sunLight.direction", m_state.sunLight.direction);
        renderer.defaultShader->SetUniform3f("sunLight.ambient", m_state.sunLight.ambient);
        renderer.defaultShader->SetUniform3f("sunLight.diffuse", m_state.sunLight.diffuse);
        renderer.defaultShader->SetUniform3f("sunLight.specular", m_state.sunLight.specular);

        switch (static_cast<GeometryType>(i))
        {
        case GeometryType::Solid:
        {

            break;
        }
        case GeometryType::Transparent:
        {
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
    model = glm::scale(model, glm::vec3(1.02f));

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
        ImGui_ImplGlfw_Sleep(52);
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