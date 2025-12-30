#include "Game.h"

#ifdef BOJE_CHEL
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

    renderer.Initialise(width, height);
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
    glfwWindowHint(GLFW_CONTEXT_CREATION_API, GLFW_NATIVE_CONTEXT_API);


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
    return true;
}

void Game::Run()
{
    std::thread worldThread(&Game::WorldUpdateLoop, this);
    world.Update(camera.Position.x - 16, camera.Position.z - 16);
    MainLoop();
    worldThread.join();
}

void Game::MainLoop()
{
    while (!glfwWindowShouldClose(window))
    {
        ProcessInput();

        UpdateTiming();
        UpdatePerformanceStats();
        UpdateCameraMatrices();

        RenderWorld();
        RenderCrosshair();

        RenderUI();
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
    static double lastFPSTime = 0.0;
    static int frameCount = 0;
    static size_t initialMemory = 0;

    double currentFrame = glfwGetTime();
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

static void DirectionalLightEditor(DirectionalLight& sunLight)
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

static void RenderPointLightControls(PointLight& pointLight)
{
    if (ImGui::CollapsingHeader("Player Light", ImGuiTreeNodeFlags_DefaultOpen))
    {
        // Сохраняем оригинальные значения для предустановок
        static glm::vec3 baseAmbient = glm::vec3(0.1f);
        static glm::vec3 baseDiffuse = glm::vec3(1.0f);
        static glm::vec3 baseSpecular = glm::vec3(1.0f);

        static float ambientIntensity = 1.0f;
        static float diffuseIntensity = 1.0f;
        static float specularIntensity = 1.0f;
        static float radius = 20.0f; // Радиус света

        // Флаг включения света
        static bool enabled = true;
        ImGui::Checkbox("Enabled", &enabled);

        ImGui::SameLine();
        ImGui::TextDisabled("(?)");
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("Включает/выключает точечный свет игрока");

        ImGui::Separator();

        // ==================== ИНТЕНСИВНОСТЬ ====================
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

        // ==================== ЦВЕТА ====================
        ImGui::SeparatorText("Colors");

        // Ambient цвет
        ImGui::Text("Ambient Color");
        if (ImGui::ColorEdit3("##AmbientColor", &baseAmbient[0], ImGuiColorEditFlags_NoInputs))
        {
            pointLight.ambient = baseAmbient * ambientIntensity;
        }

        // Diffuse цвет
        ImGui::Text("Diffuse Color");
        if (ImGui::ColorEdit3("##DiffuseColor", &baseDiffuse[0], ImGuiColorEditFlags_NoInputs))
        {
            pointLight.diffuse = baseDiffuse * diffuseIntensity;
        }

        // Specular цвет
        ImGui::Text("Specular Color");
        if (ImGui::ColorEdit3("##SpecularColor", &baseSpecular[0], ImGuiColorEditFlags_NoInputs))
        {
            pointLight.specular = baseSpecular * specularIntensity;
        }

        // ==================== ДИСТАНЦИЯ И ЗАТУХАНИЕ ====================
        ImGui::SeparatorText("Distance & Falloff");

        // Радиус света
        ImGui::Text("Light Radius:");
        if (ImGui::SliderFloat("##Radius", &radius, 5.0f, 100.0f, "%.1f units"))
        {
            // Автоматически вычисляем коэффициенты затухания на основе радиуса
            // Используем формулу: attenuation = 1.0 / (1.0 + linear*distance + quadratic*distance²)
            // При distance = radius, attenuation ≈ 0.01 (почти полное затухание)
            pointLight.linear = 2.0f / radius;
            pointLight.quadratic = 1.0f / (radius * radius);
        }

        // Ручная настройка затухания (продвинутые пользователи)
        if (ImGui::TreeNode("Advanced Falloff Settings"))
        {
            ImGui::Text("Constant: %.2f", pointLight.constant);
            ImGui::Text("Linear: %.4f", pointLight.linear);
            ImGui::Text("Quadratic: %.6f", pointLight.quadratic);

            // Ручная настройка
            ImGui::DragFloat("Linear##Manual", &pointLight.linear, 0.001f, 0.001f, 0.5f, "%.4f");
            ImGui::DragFloat("Quadratic##Manual", &pointLight.quadratic, 0.0001f, 0.0001f, 0.05f, "%.6f");

            ImGui::TreePop();
        }

        // ==================== ПРЕДУСТАНОВКИ ====================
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

        // ==================== СБРОС ====================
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
            pointLight.linear = 2.0f / radius; // 0.1f
            pointLight.quadratic = 1.0f / (radius * radius); // 0.0025f
        }

        ImGui::SameLine();

        if (ImGui::Button("Toggle ON/OFF"))
        {
            static bool wasEnabled = true;
            if (wasEnabled)
            {
                // Сохраняем текущие значения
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
                // Восстанавливаем значения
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
    glm::mat4 view = camera.GetViewMatrix();
    glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) /
        static_cast<GLfloat>(m_state.windowHeight),
        0.1f, 1500.0f
    );

    auto& blocksGraphicalData = world.GetBlocksGraphicalData();

    auto& solidGeometry = blocksGraphicalData[static_cast<int>(GeometryType::Solid)];
    solidGeometry.LoadGraphicalData();

    for (auto& bufferItem : solidGeometry)
    {
        auto [min, max] = bufferItem.AABB;
        if (frustum.isAABBVisible(min, max))
            renderer.AddToBatch(&bufferItem.mesh);
    }

    if (m_state.useZPrepass)
    {
        renderer.SetZPrepassState();

        renderer.zPrepassShader->Use();
        renderer.zPrepassShader->SetUniformMatrix4fv("view", view);
        renderer.zPrepassShader->SetUniformMatrix4fv("projection", projection);
        renderer.zPrepassShader->SetUniformMatrix4fv("model", glm::mat4(1.0f));

        renderer.RenderMeshes();

        renderer.ResetRenderState();
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        renderer.CopyDepthFromZBufferToGBuffer();

        renderer.SetGeometryPassState(true);

        renderer.geometryShader->Use();
        renderer.geometryShader->SetUniformMatrix4fv("model", glm::mat4(1.0f));
        renderer.geometryShader->SetUniformMatrix4fv("view", view);
        renderer.geometryShader->SetUniformMatrix4fv("projection", projection);
        renderer.geometryShader->SetUniform1i("blocksTexture", 5);

        renderer.RenderMeshes();

        renderer.ResetRenderState();
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
    else
    {
        renderer.SetGeometryPassState(false);

        renderer.geometryShader->Use();
        renderer.geometryShader->SetUniformMatrix4fv("model", glm::mat4(1.0f));
        renderer.geometryShader->SetUniformMatrix4fv("view", view);
        renderer.geometryShader->SetUniformMatrix4fv("projection", projection);
        renderer.geometryShader->SetUniform1i("blocksTexture", 5);

        renderer.RenderMeshes();

        renderer.ResetRenderState();
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    renderer.ClearBarchQueue();

    // lighting pass
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDisable(GL_DEPTH_TEST);
        glClearColor(0.52f, 0.8f, 0.96f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        renderer.lightingShader->Use();
        renderer.lightingShader->SetUniform3f("viewPos", camera.Position);
        // Установка uniform переменных для DirectionalLight
        renderer.lightingShader->SetUniform3f("sunLight.direction",
            glm::vec3(m_state.sunLight.direction));
        renderer.lightingShader->SetUniform3f("sunLight.ambient",
            glm::vec3(m_state.sunLight.ambient));
        renderer.lightingShader->SetUniform3f("sunLight.diffuse",
            glm::vec3(m_state.sunLight.diffuse));
        renderer.lightingShader->SetUniform3f("sunLight.specular",
            glm::vec3(m_state.sunLight.specular));

        // Установка uniform переменных для PointLight
        renderer.lightingShader->SetUniform3f("tempPlayerLight.position",
            glm::vec3(camera.Position));
        renderer.lightingShader->SetUniform3f("tempPlayerLight.ambient",
            glm::vec3(m_state.tempPlayerLight.ambient));
        renderer.lightingShader->SetUniform3f("tempPlayerLight.diffuse",
            glm::vec3(m_state.tempPlayerLight.diffuse));
        renderer.lightingShader->SetUniform3f("tempPlayerLight.specular",
            glm::vec3(m_state.tempPlayerLight.specular));
        renderer.lightingShader->SetUniform1f("tempPlayerLight.constant",
            m_state.tempPlayerLight.constant);
        renderer.lightingShader->SetUniform1f("tempPlayerLight.linear",
            m_state.tempPlayerLight.linear);
        renderer.lightingShader->SetUniform1f("tempPlayerLight.quadratic",
            m_state.tempPlayerLight.quadratic);

        renderer.SetupLightingPassTextures();
        renderer.RenderQuad();

        glEnable(GL_DEPTH_TEST);
    }

    auto& transparentGeometry = blocksGraphicalData[static_cast<int>(GeometryType::Transparent)];
    transparentGeometry.LoadGraphicalData();

    for (auto& bufferItem : transparentGeometry)
    {
        auto [min, max] = bufferItem.AABB;
        if (frustum.isAABBVisible(min, max))
            renderer.AddToBatch(&bufferItem.mesh);
    }

    renderer.CopyDepthFromGBufferToQuad();
    renderer.defaultShader->Use();
    renderer.defaultShader->SetUniformMatrix4fv("model", glm::mat4(1.0f));
    renderer.defaultShader->SetUniformMatrix4fv("view", view);
    renderer.defaultShader->SetUniformMatrix4fv("projection", projection);
    renderer.defaultShader->SetUniform1i("blocksTexture", 5);
    renderer.defaultShader->SetUniform1i("useWindFX", 1);
    renderer.defaultShader->SetUniform1f("time", static_cast<float>(glfwGetTime()));
    renderer.defaultShader->SetUniform1f("windSpeed", m_state.windSpeed);
    renderer.defaultShader->SetUniform3f("viewPos", camera.Position);

    renderer.defaultShader->SetUniform3f("sunLight.direction",
        glm::vec3(m_state.sunLight.direction));
    renderer.defaultShader->SetUniform3f("sunLight.ambient",
        glm::vec3(m_state.sunLight.ambient));
    renderer.defaultShader->SetUniform3f("sunLight.diffuse",
        glm::vec3(m_state.sunLight.diffuse));
    renderer.defaultShader->SetUniform3f("sunLight.specular",
        glm::vec3(m_state.sunLight.specular));

    // Установка uniform переменных для PointLight
    renderer.defaultShader->SetUniform3f("tempPlayerLight.position",
        glm::vec3(camera.Position));
    renderer.defaultShader->SetUniform3f("tempPlayerLight.ambient",
        glm::vec3(m_state.tempPlayerLight.ambient));
    renderer.defaultShader->SetUniform3f("tempPlayerLight.diffuse",
        glm::vec3(m_state.tempPlayerLight.diffuse));
    renderer.defaultShader->SetUniform3f("tempPlayerLight.specular",
        glm::vec3(m_state.tempPlayerLight.specular));
    renderer.defaultShader->SetUniform1f("tempPlayerLight.constant",
        m_state.tempPlayerLight.constant);
    renderer.defaultShader->SetUniform1f("tempPlayerLight.linear",
        m_state.tempPlayerLight.linear);
    renderer.defaultShader->SetUniform1f("tempPlayerLight.quadratic",
        m_state.tempPlayerLight.quadratic);

    renderer.ActivateTexture();
    renderer.RenderMeshes();

    renderer.ClearBarchQueue();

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

    // Предзагруженные данные для всех 6 граней
    static bool initialized = false;
    static GLuint VAOs[6] = { 0 };
    static GLuint VBOs[6] = { 0 };

    // Вершины для каждой грани (по 6 вершин на грань = 2 треугольника)
    static const glm::vec3 faceVertices[6][6] = {
        // Передняя грань (Z-)
        {
            {-0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, -0.5f, -0.5f},
            {0.5f, 0.5f, -0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}
        },
        // Задняя грань (Z+)
        {
            {-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.5f, 0.5f, 0.5f},
            {0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}, {-0.5f, -0.5f, 0.5f}
        },
        // Левая грань (X-)
        {
            {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, -0.5f},
            {-0.5f, 0.5f, 0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f, 0.5f}
        },
        // Правая грань (X+)
        {
            {0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, 0.5f, 0.5f},
            {0.5f, 0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, -0.5f}
        },
        // Нижняя грань (Y-)
        {
            {-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, 0.5f},
            {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, -0.5f}
        },
        // Верхняя грань (Y+)
        {
            {-0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, 0.5f},
            {0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}
        }
    };

    // Индексы нормалей
    static const glm::vec3 normals[6] = {
        glm::vec3(0.0f, 0.0f, -1.0f),  // 0: Передняя
        glm::vec3(0.0f, 0.0f, 1.0f),   // 1: Задняя
        glm::vec3(-1.0f, 0.0f, 0.0f),  // 2: Левая
        glm::vec3(1.0f, 0.0f, 0.0f),   // 3: Правая
        glm::vec3(0.0f, -1.0f, 0.0f),  // 4: Нижняя
        glm::vec3(0.0f, 1.0f, 0.0f)    // 5: Верхняя
    };

    // Инициализация один раз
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

    // Находим индекс грани по нормали
    int faceIndex = -1;
    for (int i = 0; i < 6; i++)
    {
        if (glm::all(glm::epsilonEqual(rcr.normal, normals[i], 0.001f)))
        {
            faceIndex = i;
            break;
        }
    }

    if (faceIndex == -1) return; // Неизвестная нормаль

    glm::mat4 projection = glm::perspective(
        glm::radians(camera.Zoom),
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
        0.1f,
        1500.0f
    );
    glm::mat4 view = camera.GetViewMatrix();

    // Смещаем грань немного наружу (0.01f от блока)
    glm::vec3 offset = rcr.normal * 0.01f;
    glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(rcr.blockPos) + offset);

    renderer.hilightShader->Use();
    renderer.hilightShader->SetUniformMatrix4fv("projection", projection);
    renderer.hilightShader->SetUniformMatrix4fv("view", view);
    renderer.hilightShader->SetUniformMatrix4fv("model", model);


    renderer.hilightShader->SetUniform4f("color", glm::vec4(1.0f, 1.0f, 1.0f, 0.2f));

    // Настройки рендеринга
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDisable(GL_DEPTH_TEST);

    // Рисуем выбранную грань
    glBindVertexArray(VAOs[faceIndex]);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND);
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