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
#include <world/block/Block.h>
#include <renderer/lighting/Lights.h>

struct GlobalState
{
    int windowWidth = 800;
    int windowHeight = 600;

    GLfloat deltaTime = 0.0f;
    GLfloat lastFrame = 0.0f;

    // World
    int loadingDistance = 4;

    // Rendering
    bool useZPrepass = false;

    // Lighting
    DirectionalLight sunLight;
    PointLight tempPlayerLight = PointLight{
        glm::vec3(0.0f, 0.0f, 0.0f),  
        glm::vec3(0.2f, 0.2f, 0.2f), 
        glm::vec3(1.0f, 0.9f, 0.7f), 
        glm::vec3(1.0f, 1.0f, 0.9f),  
        1.0f,                         
        0.09f,                     
        0.032f                  
    };

    // ExtraFX
    float windSpeed = 0.0f;

    // Performance
    float displayedFPS = 0.0f;
    float memoryMB = 0.0f;
    float memoryChangeMB = 0.0f;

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
    void RenderLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color, float thickness) const;
    void RenderHighlightCube(const RayCastResult& rcr) const;
    void RenderCrosshair() const;

    RayCastResult PerformRayCastToBlock() const;

private:
    // temporarily here
    void ProcessInput();
private:
    Camera camera = Camera(glm::vec3(0.0f, 100.0f, 0.0f));
    World world;
    Renderer renderer;
    GLFWwindow* window = nullptr;
    ImGuiIO io;
    Frustum frustum;
};
