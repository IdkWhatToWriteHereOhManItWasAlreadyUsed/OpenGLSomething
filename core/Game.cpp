#include "Game.h"

Game::Game() 
{

}

bool Game::Initialise(int width, int height, std::string title)
{
    const char* glsl_version = "#version 130";
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    float main_scale = ImGui_ImplGlfw_GetContentScaleForMonitor(glfwGetPrimaryMonitor());
    this->m_window = glfwCreateWindow((int)(width * main_scale), (int)(height * main_scale), title.c_str(), nullptr, nullptr);
    if (this->m_window == nullptr)
        return false;
    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);
    m_inputManager.Initialize(m_window);
    glewExperimental = GL_TRUE;
    glewInit();
    
    // имгуи
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        m_inguiIO = std::make_unique<ImGuiIO>(ImGui::GetIO());
        m_inguiIO->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

        ImGui::StyleColorsDark();
        m_imguiStyle = std::make_unique<ImGuiStyle>(ImGui::GetStyle());
        m_imguiStyle->ScaleAllSizes(main_scale);
        m_imguiStyle->FontScaleDpi = main_scale;
        ImGui_ImplGlfw_InitForOpenGL(m_window, true);
        ImGui_ImplOpenGL3_Init(glsl_version);
        glfwSetCursorPosCallback(m_window, ImGui_ImplGlfw_CursorPosCallback);
        glfwSetMouseButtonCallback(m_window, ImGui_ImplGlfw_MouseButtonCallback);
        glfwSetScrollCallback(m_window, ImGui_ImplGlfw_ScrollCallback);
        glfwSetKeyCallback(m_window, ImGui_ImplGlfw_KeyCallback);
        glfwSetCharCallback(m_window, ImGui_ImplGlfw_CharCallback);
    }

    m_camera = std::make_unique<Camera>(glm::vec3(0.0f, 80.0f, 0.0f));
    m_renderer.Initialize(width * main_scale, height * main_scale);
    m_renderer.LoadTexture("res/textures/blocks.png");
    m_width = width;
    m_height = height;
    m_inputManager.Initialize(m_window);
    m_world = World(rand());
    return true;
}

void Game::Run()
{     
    running = true;
    auto worldUpdateLoop = std::thread(&Game::WorldUpdateLoop, this);
    MainLoop();
    worldUpdateLoop.join();
}

static bool show_demo_window = true;

void Game::MainLoop()
{
    m_world.SetLoadingDistance(6);
    m_world.UpdateChunks(m_camera->Position.x, m_camera->Position.z);
    auto defaultShader = std::make_unique<Shader>("res/shaders/default.vs", "res/shaders/default.frag");
    
    while (!glfwWindowShouldClose(m_window))
    {
        glfwPollEvents();
        if (glfwGetWindowAttrib(m_window, GLFW_ICONIFIED) != 0)
        {
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // имгуи
        {
            ImGui::Begin("Settings");

            static float renderDistanceSetting = renderDistance;
            if (ImGui::SliderFloat("Render Distance", &renderDistanceSetting, 16.0f, 256.0f)) {
                renderDistance = renderDistanceSetting;
            }

            static float movementSpeed = m_camera->MovementSpeed;
            if (ImGui::SliderFloat("Movement Speed", &movementSpeed, 1.0f, 30.0f)) {
                m_camera->MovementSpeed = movementSpeed;
            }

            static float mouseSensitivity = m_camera->MouseSensitivity;
            if (ImGui::SliderFloat("Mouse Sensitivity", &mouseSensitivity, 0.01f, 1.0f)) {
                m_camera->MouseSensitivity = mouseSensitivity;
            }

            if (ImGui::Button("Reset Camera")) {
                m_camera->Position = glm::vec3(0.0f, 0.0f, 3.0f);
                m_camera->Yaw = -90.0f;
                m_camera->Pitch = 0.0f;
                m_camera->updateCameraVectors();
            }

            ImGui::End();
        }

        GLfloat currentFrame = glfwGetTime();
        m_deltaTime = currentFrame - m_lastFrame;
        m_lastFrame = currentFrame;

        DoMovement();       

        m_renderer.Clear();
        m_renderer.ClearBatchQueue();


        // ВРЕМЕННО! удалить!!
       // m_world.UpdateChunks(m_camera->Position.x, m_camera->Position.z);

        auto getLoadedChunksTime = GetTickCount64();
        //
        auto& chunksMeshes = m_world.GetWorldMesh();
        //
        getLoadedChunksTime = GetTickCount64() - getLoadedChunksTime;
        auto AddToBatchTime = GetTickCount64();

        for (auto& mesh : chunksMeshes)
        {          
            m_renderer.AddToBatch(mesh, *defaultShader);
        }

        AddToBatchTime = GetTickCount64() - AddToBatchTime;
        auto model = glm::mat4(1.0f);
        auto view = m_camera->GetViewMatrix();
        auto projection = glm::perspective(m_camera->Zoom, (float)m_width / (float)m_height,   0.1f, static_cast<float>(renderDistance) * 100.0f);

        auto renderTime = GetTickCount64();

        m_renderer.Render(model, view, projection);

        renderTime = GetTickCount64() - renderTime;

        // имгуи
    {
            ImGui::Begin("Debug Info");

            ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
            ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

            ImGui::Text("Delta Time: %.6f", m_deltaTime);
            ImGui::Text("Total Time: %.2f", m_lastFrame);

            glm::vec3 cameraPos = m_camera->Position;
            ImGui::Text("Camera Position: (%.2f, %.2f, %.2f)",
                cameraPos.x, cameraPos.y, cameraPos.z);

            ImGui::Text("Camera Rotation: Yaw=%.2f, Pitch=%.2f",
                m_camera->Yaw, m_camera->Pitch);

            ImGui::Text("Camera Zoom: %.2f", m_camera->Zoom);

            ImGui::Text("Loaded Chunks: %zu", chunksMeshes.size());

            ImGui::Text("Render Distance: %.1f", renderDistance);

            int playerChunkX = static_cast<int>(floor(cameraPos.x / 16.0f));
            int playerChunkZ = static_cast<int>(floor(cameraPos.z / 16.0f));
            ImGui::Text("Player Chunk: (%d, %d)", playerChunkX, playerChunkZ);

            static int frameCounter = 0;
            static float timeCounter = 0.0f;
            frameCounter++;
            timeCounter += m_deltaTime;

            ImGui::Text("Frame Counter: %d", frameCounter);
            ImGui::Text("Time Counter: %.2f", timeCounter);

            ImGui::Text("getLoadedChunksTime: %d", getLoadedChunksTime);
            ImGui::Text("AddToBatchTime: %d", AddToBatchTime);
            ImGui::Text("renderTime: %d", renderTime);

            static bool showWireframe = false;
            ImGui::Checkbox("Wireframe Mode", &showWireframe);

            ImGui::End();
        }

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(m_window);
    }


    running = false;
}

void Game::WorldUpdateLoop()
{
    while (running)
    {
       // m_world.UpdateChunks(m_camera->Position.x, m_camera->Position.z);
        Sleep(1000);
    }
}

// времепнно
void Game::DoMovement()
{
    if (m_inputManager.IsKeyDown(GLFW_KEY_W))
        m_camera->ProcessKeyboard(FORWARD, m_deltaTime);
    if (m_inputManager.IsKeyDown(GLFW_KEY_S))
        m_camera->ProcessKeyboard(BACKWARD, m_deltaTime);
    if (m_inputManager.IsKeyDown(GLFW_KEY_A))
        m_camera->ProcessKeyboard(LEFT, m_deltaTime);
    if (m_inputManager.IsKeyDown(GLFW_KEY_D))
        m_camera->ProcessKeyboard(RIGHT, m_deltaTime);

    glm::vec2 mouseOffset = m_inputManager.GetMouseDelta();
    if (glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS)
    m_camera->ProcessMouseMovement(mouseOffset.x, mouseOffset.y);
}

void Game::Cleanup()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
}