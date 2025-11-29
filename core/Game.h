#pragma once

#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>

#include "Camera.h"
#include "renderer/Renderer.h"
#include <world/World.h>
#include <renderer/Frustum.h>
#include <world/chunk/rendering/RayCaster.h>
#include <memory>
#include <GL/glew.h>
#include <glm/fwd.hpp>
#include <renderer/Shader.h>

struct GlobalState
{
    // Window
    int windowWidth = 800;
    int windowHeight = 600;
    GLFWwindow* window = nullptr;

    // Camera
    Camera camera = Camera(glm::vec3(0.0f, 100.0f, 0.0f));
    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = 0.0f;

    // World
    World world;
    int loadingDistance = 16;
    bool forceWorldUpdate = false;

    // Rendering
    Renderer renderer;
    Frustum frustum;

    // Shaders
    std::unique_ptr<Shader> solidShader;
    std::unique_ptr<Shader> transparentShader;
    std::unique_ptr<Shader> hilightShader;

    // Lighting
    float lightAngle = 90.0f;
    float lightRadius = 2000.0f;
    float windSpeed = 0.0f;

    // Performance
    float displayedFPS = 0.0f;
    float memoryMB = 0.0f;
    float memoryChangeMB = 0.0f;

    // UI
    ImGuiIO io;

    RayCastResult lastRCR;
    Block selectedBlock;
};

class Game
{
private:
    GlobalState m_state;

public:
    bool Initialise(int width, int height);
    void Run();
    void Cleanup();
    Game();

private:
    bool InitIMGUI();
    bool InitWindow();
    bool InitBlocksManager();
    bool InitShaders();

    void MainLoop();
    void WorldUpdateLoop();

    void UpdateTiming();
    void UpdatePerformanceStats();
    void RenderUI();
    void UpdateCameraMatrices();
    void RenderWorld();
    void RenderLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color, float thickness);
    void RenderHighlightCube(const RayCastResult& rcr);
    void RenderCrosshair();

    RayCastResult PerformRayCast();

private:
    // temporarily here
    void ProcessInput();
};
