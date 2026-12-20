#pragma once

#include <cstdint>

#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <SDL3/SDL.h>

#include <core/Camera.hpp>
#include <world/World.hpp>
#include <render/Frustum.hpp>
#include <world/chunk/rendering/RayCaster.hpp>
#include <memory>
#include <atomic>
#include <glm/fwd.hpp>
#include <world/block/Block.hpp>
#include <render/lighting/Lights.hpp>

#include <vector>
#include <render/Mesh.hpp>
#include <render/Shader.hpp>

struct GlobalState
{
    int windowWidth = 800;
    int windowHeight = 600;

    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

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
    enum class GBufferTexture
    {
        Positions = 0,
        Normal,
        AlbedoSpec,
        Count
    };

    struct GBuffer
    {
        std::uint32_t FBO;
        std::uint32_t textures[static_cast<int>(GBufferTexture::Count)];
        std::uint32_t depthTexture;
    };

    struct ZBuffer
    {
        std::uint32_t FBO;
        std::uint32_t depthTexture;
    };

private:
    GlobalState m_state;

    std::unique_ptr<Shader> defaultShader;
    std::unique_ptr<Shader> transparentShader;
    std::unique_ptr<Shader> hilightShader;
    std::unique_ptr<Shader> zPrepassShader;
    std::unique_ptr<Shader> geometryShader;
    std::unique_ptr<Shader> lightingShader;

    GBuffer gBuffer;
    ZBuffer zBuffer;

    std::uint32_t m_blocksTextureAtlas = 0;
    std::uint32_t m_quadVAO = 0;
    std::uint32_t m_quadVBO = 0;

    std::vector<Mesh*> m_batchQueue;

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
    void InitTexture();
    void InitGBuffer();
    void InitZBuffer();

    void MainLoop();
    void WorldUpdateLoop();

    void UpdateTiming();
    void UpdatePerformanceStats();
    void UpdateCameraMatrices();
    void ProcessInput();
    RayCastResult PerformRayCast() const;

    void RenderUI();
    void RenderWorld();
    void RenderSolidGeometry();
    void RenderTransparentGeometry();
    void SetupLightingPass();
    void SetupDefaultShaderForTransparent();

    void RenderLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color, float thickness) const;
    void RenderHighlightCube(const RayCastResult& rcr) const;
    void RenderCrosshair() const;
    void RenderQuad() const;

    void SetZPrepassState() const;
    void SetGeometryPassState(bool usePrepass) const;
    void ResetRenderState();
    void CopyDepthFromZBufferToGBuffer() const;
    void CopyDepthFromGBufferToDefault() const;
    void ActivateTexture() const;
    void ClearBatchQueue() { m_batchQueue.clear(); }
    void AddToBatch(Mesh* mesh) { m_batchQueue.push_back(mesh); }

    void RenderMeshes();

private:
    Camera camera = Camera(glm::vec3(0.0f, 100.0f, 0.0f));
    World world;
    SDL_Window* window = nullptr;
    SDL_GLContext glContext = nullptr;
    std::atomic<bool> m_running{ false };
    ImGuiIO io;
    Frustum frustum;
};