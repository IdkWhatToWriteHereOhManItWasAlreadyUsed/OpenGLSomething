#define GLEW_STATIC

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <SOIL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "renderer/Shader.h"
#include "renderer/ArrayObject.h"
#include "renderer/BufferObject.h"
#include "core/Camera.h"
#include "core/InputManager.h"

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"


struct Vertex
{
    glm::vec3 Position;
    glm::vec2 TexCoords;
};

/*
            Face:

     0 --------------------------> X  (TexCoords.X)
     |   
     |         <-
     |       0---1
     |    |  |  /|  ^
     |    V  | / |  |
     |       |/  |   
     |       2---3
     |         ->
     |
     V
     
    Y (TexCoords.y)
*/

const std::vector<Vertex> cubeVertices =
{
    // Back face
    {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}}, // Bottom-left
    {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}}, // top-right
    {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}}, // bottom-right
    {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}}, // top-left

    // Front face
    {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}}, // bottom-left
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


const std::vector<GLuint> cubeIndices =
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

GLFWwindow* window = nullptr;
Camera camera(glm::vec3(0.0f, 0.0f, 5.0f));
GLfloat deltaTime = 0.0f;
GLfloat lastFrame = 0.0f;

bool firstMouse = true;
double lastX = 400, lastY = 300;

void processInput(GLFWwindow* window);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(800, 600, "Bibidjon", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    glViewport(0, 0, 800, 600);

    InputManager::Initialize(window);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    Shader shader("res/shaders/default.vs", "res/shaders/default.frag");

    ArrayObject VAO;
    BufferObject VBO(BufferType::ArrayBuffer), EBO(BufferType::ElementBuffer);

    VAO.Activate();
    VBO.Activate();
    VBO.SetData(cubeVertices, GL_STATIC_DRAW);
    EBO.Activate();
    EBO.SetData(cubeIndices, GL_STATIC_DRAW);
    VAO.AttribPointer(0, 3, AttribType::Float, sizeof(Vertex), offsetof(Vertex, Vertex::Position));
    VAO.AttribPointer(1, 3, AttribType::Float, sizeof(Vertex), offsetof(Vertex, Vertex::TexCoords));

    VAO.Deactivate();

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    int width, height;
    unsigned char* image = SOIL_load_image("res/textures/blocks.png", &width, &height, 0, SOIL_LOAD_RGB);
    if (image)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    SOIL_free_image_data(image);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    while (!glfwWindowShouldClose(window))
    {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Camera Info");
        ImGui::Text("Position: (%.2f, %.2f, %.2f)", camera.Position.x, camera.Position.y, camera.Position.z);
        ImGui::Text("Yaw: %.2f", camera.Yaw);
        ImGui::Text("Pitch: %.2f", camera.Pitch);
        ImGui::End();

        shader.Use();

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);
        shader.SetUniform1i("blocksTexture", 0);

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), 800.0f / 600.0f, 0.1f, 100.0f);
        shader.SetUniformMatrix4fv("projection", projection);

        glm::mat4 view = camera.GetViewMatrix();
        shader.SetUniformMatrix4fv("view", view);

        VAO.Activate();

        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(-1.0f, 0.0f, 0.0f));
        shader.SetUniformMatrix4fv("model", model);

        VAO.DrawElements(0, cubeIndices.size());

        VAO.Deactivate();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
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