#include "Game.h"

#include <windows.h> // debug memory
#include <psapi.h>  
#include <renderer/Frustum.h>
#include <world/block/BlockMeshGenerator.h>
#include <renderer/Shader.h>

/*
std::vector<Vertex> cubeVertices =
{
    // Back face
    {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}}, // Bottom-left
    {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}}, // top-right
    {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}}, // bottom-right
    {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}}, // top-left

    // Front face
    {{-1.5f, -0.5f,  0.5f}, {0.0f, 0.0f}}, // bottom-left
    {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}}, // bottom-right
    {{ 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f}}, // top-right
    {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f}}, // top-left

    // Left face
    {{-0.5f,  0.5f,  0.5f}, {1.0f, 0.0f}}, // top-right
    {{-0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}}, // top-left
    {{-0.5f, -0.5f, -0.5f}, {0.0f, 1.0f}}, // bottom-left
    {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}}, // bottom-right

    // Right face
    {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f}}, // top-left
    {{ 0.5f, -0.5f, -0.5f}, {0.0f, 1.0f}}, // bottom-right
    {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}}, // top-right
    {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}}, // bottom-left

    // Bottom face
    {{-0.5f, -0.5f, -0.5f}, {0.0f, 1.0f}}, // top-right
    {{ 0.5f, -0.5f, -0.5f}, {1.0f, 1.0f}}, // top-left
    {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}}, // bottom-left
    {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}}, // bottom-right

    // Top face
    {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}}, // top-left
    {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f}}, // bottom-right
    {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}}, // top-right
    {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}}  // bottom-left
};


std::vector<GLuint> cubeIndices =
{
    // Back face
    0, 1, 2,  1, 0, 3,
    // Front face
    4, 5, 6,  6, 7, 4,
    // Left face
    8, 9, 10, 10, 11, 8,
    // Right face
    12, 13, 14, 13, 12, 15,
    // Bottom face
    16, 17, 18, 18, 19, 16,
    // Top face
    20, 21, 22, 21, 20, 23
};
*/

Game::Game()
{
}


bool Game::Initialise(int width, int height)
{
    windowHeight = height;
    windowWidth = width;
    if (!InitWindow())
        return false;
    if (!InitIMGUI())
        return false;
    if (!InitBlocksManager())
        return false;

    m_renderer.Initialise();
    m_world.SetSeed(777);
    m_world.SetLoadingDistance(16);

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

    window = glfwCreateWindow(windowWidth, windowHeight, "Bibidjon", nullptr, nullptr);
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

    glViewport(0, 0, windowWidth, windowHeight);

    InputManager::Initialize(window);
    InputManager::SetMouseCursorVisible(false);
    return true;
}

bool Game::InitBlocksManager()
{
    return BlocksManager::LoadBlocksData("res/blocks/blocks.json", "res/blocks/geometries.json");
}

void Game::Run()
{
    std::thread worldThread(&Game::WorldUpdateLoop, this);
    MainLoop();
    worldThread.join();
}

bool forceUpdate = false;

void Game::MainLoop()
{
    m_world.UpdateChunks(camera.Position.x, camera.Position.z, true);
    float lastTime = glfwGetTime();
    int frameCount = 0;
    float lastFPSTime = lastTime;
    float displayedFPS = 0.0f;

    float windSpeed = 0.0f;

    PROCESS_MEMORY_COUNTERS pmc;
    SIZE_T initialMemory = 0;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)))
    {
        initialMemory = pmc.WorkingSetSize;
    }

    int loadingDistance = 16;

    Frustum frustum;
    auto solidShader = Shader("res/shaders/default.vs", "res/shaders/default.frag");

    auto transparentShader = Shader("res/shaders/transparent.vs", "res/shaders/default.frag");

    float lightAngle = 90.0f;
    float lightRadius = 2000.0f;

    while (!glfwWindowShouldClose(window))
    {
        m_renderer.Clear();

        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        ProcessInput(window);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        frameCount++;
        float timeSinceLastFPS = currentFrame - lastFPSTime;
        if (timeSinceLastFPS >= 1.0f)
        {
            displayedFPS = static_cast<float>(frameCount) / timeSinceLastFPS;
            frameCount = 0;
            lastFPSTime = currentFrame;
        }

        SIZE_T currentMemory = 0;
        if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)))
        {
            currentMemory = pmc.WorkingSetSize;
        }
        float memoryMB = static_cast<float>(currentMemory) / (1024.0f * 1024.0f);
        float memoryChangeMB = static_cast<float>(currentMemory - initialMemory) / (1024.0f * 1024.0f);

        ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Position: (%.2f, %.2f, %.2f)", camera.Position.x, camera.Position.y, camera.Position.z);
        ImGui::Text("Yaw: %.2f", camera.Yaw);
        ImGui::Text("Pitch: %.2f", camera.Pitch);
        ImGui::Text("FPS: %.1f", displayedFPS);
        ImGui::Text("Memory: %.2f MB", memoryMB);
        ImGui::Text("Memory Change: %+f MB", memoryChangeMB);

        if (ImGui::SliderInt("Loading Distance", &loadingDistance, 1, 52))
        {
            m_world.SetLoadingDistance(loadingDistance);
            forceUpdate = true;
            //m_world.UpdateChunks(camera.Position.x, camera.Position.z, true);
        }      

        ImGui::SliderFloat("Speed", &camera.MovementSpeed, 10.0f, 520.0f);
        ImGui::SliderFloat("windSpeed", &windSpeed, 0.0f, 40.0f);
        ImGui::SliderFloat("FOV", &camera.Zoom, 1.0f, 100.0f);
        ImGui::SliderFloat("Light Angle", &lightAngle, 30.0f, 150.0f);
        ImGui::SliderFloat("Light Radius", &lightRadius, 100.0f, 50000.0f);

        ImGui::End();

        glm::mat4 projection = glm::perspective
        (
            glm::radians(camera.Zoom), 
            static_cast<GLfloat>(windowWidth) / static_cast<GLfloat>(windowHeight), 0.1f,
            1500.0f
        );
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(-1.0f, 0.0f, 0.0f));

        float lightX = cos(glm::radians(lightAngle)) * lightRadius;
        float lightY = sin(glm::radians(lightAngle)) * lightRadius;
        glm::vec3 lightPos = glm::vec3(lightX, lightY, 0.0f);

        frustum.update(projection * view);

        solidShader.Use();
        solidShader.SetUniformMatrix4fv("projection", projection);
        solidShader.SetUniformMatrix4fv("view", view);
        solidShader.SetUniformMatrix4fv("model", model);
        solidShader.SetUniform3f("cameraPos", camera.Position);
        solidShader.SetUniform4f("fogColor", 0.52f, 0.8f, 0.96f, 1.0f);

        solidShader.SetUniform1f("fogEnd", static_cast<GLfloat>(m_world.GetLoadingDistance() - 1) * 16.0f);
        solidShader.SetUniform1f("fogStart", static_cast<GLfloat>(m_world.GetLoadingDistance() - 3) * 16.0f);

        solidShader.SetUniform3f("lightPos", lightPos);

        auto& solidBlocksGraphicalData = m_world.GetSolidBlocksGraphicalData();
        solidBlocksGraphicalData.LoadGraphicalData();

        for (auto& bufferItem : solidBlocksGraphicalData)
        {
            auto [min, max] = bufferItem.AABB;
            if (frustum.isAABBVisible(min, max))
                m_renderer.AddToBatch(&bufferItem.mesh);
        }

        m_renderer.RenderMeshes(model, view, projection);

        // сейчас быстро напишем изменялку скорости ветра

        transparentShader.Use();
        transparentShader.SetUniformMatrix4fv("projection", projection);
        transparentShader.SetUniformMatrix4fv("view", view);
        transparentShader.SetUniformMatrix4fv("model", model);
        transparentShader.SetUniform3f("cameraPos", camera.Position);
        transparentShader.SetUniform4f("fogColor", 0.52f, 0.8f, 0.96f, 1.0f);

        transparentShader.SetUniform1f("fogEnd", static_cast<GLfloat>(m_world.GetLoadingDistance() - 1) * 16.0f);
        transparentShader.SetUniform1f("fogStart", static_cast<GLfloat>(m_world.GetLoadingDistance() - 3) * 16.0f);

        transparentShader.SetUniform1f("time", currentFrame);
        transparentShader.SetUniform1f("windSpeed", windSpeed);

        transparentShader.SetUniform3f("lightPos", lightPos);
        
        auto& transparentBlocksGraphicalData = m_world.GetTransparentBlocksGraphicalData();
        transparentBlocksGraphicalData.LoadGraphicalData();

        for (auto& bufferItem : transparentBlocksGraphicalData)
        {
            auto [min, max] = bufferItem.AABB;
            if (frustum.isAABBVisible(min, max))
                m_renderer.AddToBatch(&bufferItem.mesh);
        }

        m_renderer.RenderMeshes(model, view, projection);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void Game::WorldUpdateLoop()
{
    while (!glfwWindowShouldClose(window))
    {
       
        ImGui_ImplGlfw_Sleep(100);
        if (forceUpdate)
        {
            m_world.UpdateChunks(camera.Position.x, camera.Position.z, forceUpdate);
            forceUpdate = false;
        }
        else
            m_world.UpdateChunks(camera.Position.x, camera.Position.z, forceUpdate);
    }
}


void Game::ProcessInput(GLFWwindow* window)
{
    glm::vec2 mouseOffset = InputManager::GetMouseDelta();
    if (InputManager::IsKeyDown(GLFW_KEY_W))
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_S))
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_A))
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_D))
        camera.ProcessKeyboard(RIGHT, deltaTime);
    if (InputManager::IsKeyDown(GLFW_KEY_ESCAPE))
        glfwSetWindowShouldClose(window, true);

    InputManager::UpdateCursorLock();

    if (InputManager::lockCursor)
    {
        camera.ProcessMouseMovement(mouseOffset.x, mouseOffset.y);
    }
}

void Game::Cleanup()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
}
