#include "Game.h"

#include <windows.h> // debug memory
#include <psapi.h>  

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

    m_renderer.Initialise();
    m_world.SetSeed(777);
    m_world.SetLoadingDistance(1);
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
    return true;
}

void Game::Run()
{
    std::thread worldThread(&Game::WorldUpdateLoop, this);
    MainLoop();
    worldThread.join();
}

void renderAxisWidget(const glm::mat4& viewMatrix, const glm::mat4& projectionMatrix) {
    // Отключаем запись в буфер глубины для всегда видимого виджета
    glDisable(GL_DEPTH_TEST);

    // Сохраняем текущие матрицы
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadMatrixf(glm::value_ptr(projectionMatrix));

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadMatrixf(glm::value_ptr(viewMatrix));

    // Позиция виджета в правом верхнем углу
    glm::mat4 widgetTransform = glm::translate(glm::mat4(1.0f), glm::vec3(0.8f, 0.8f, -1.0f));
    widgetTransform = glm::scale(widgetTransform, glm::vec3(0.1f)); // Масштаб

    glMultMatrixf(glm::value_ptr(widgetTransform));

    // Рисуем оси
    glBegin(GL_LINES);

    // Ось X - красный
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(1.0f, 0.0f, 0.0f);

    // Ось Y - зеленый
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 1.0f, 0.0f);

    // Ось Z - синий
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 1.0f);

    glEnd();

    // Восстанавливаем состояние
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glEnable(GL_DEPTH_TEST);
}

void Game::MainLoop()
{
    //m_world.UpdateChunks(camera.Position.x, camera.Position.z);
    float lastTime = glfwGetTime();
    int frameCount = 0;
    float lastFPSTime = lastTime;
    float displayedFPS = 0.0f;

    PROCESS_MEMORY_COUNTERS pmc;
    SIZE_T initialMemory = 0;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc)))
    {
        initialMemory = pmc.WorkingSetSize;
    }

    static int loadingDistance = 1;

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

        if (ImGui::SliderInt("Loading Distance", &loadingDistance, 1, 30))
        {
            m_world.SetLoadingDistance(loadingDistance);
        }

        ImGui::End();

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), 800.0f / 600.0f, 0.1f, 1600.0f);
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(-1.0f, 0.0f, 0.0f));

        auto& worldMesh = m_world.GetWorldMesh();
        for (auto& mesh : worldMesh)
            if (!mesh.isDeleted)
                m_renderer.AddToBatch(&mesh.mesh);

        m_renderer.RenderMeshes(model, view, projection);

        renderAxisWidget(view, projection);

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
        m_world.UpdateChunks(camera.Position.x, camera.Position.z);
        ImGui_ImplGlfw_Sleep(100);
    }
}

void Game::ProcessInput(GLFWwindow* window)
{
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

    glm::vec2 mouseOffset = InputManager::GetMouseDelta();
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS)
        camera.ProcessMouseMovement(mouseOffset.x, mouseOffset.y);
}

void Game::Cleanup()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
}
