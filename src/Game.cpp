#include "Game.hpp"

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
        static_cast<GLfloat>(m_state.windowWidth) / static_cast<GLfloat>(m_state.windowHeight),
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
