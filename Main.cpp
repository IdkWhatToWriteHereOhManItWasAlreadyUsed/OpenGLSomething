#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <SOIL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "renderer/Shader.h"
#include "core/Camera.h"
#include "core/InputManager.h"

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

#include <iostream>
#include <vector>

struct Vertex {
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec2 TexCoords;
    glm::vec3 Tangent;
    glm::vec3 Bitangent;
};

// Ваши вершины и индексы куба
const std::vector<GLfloat> cubeVertices = {
    // Back face
    -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, // (1,1) -> (1,0)
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f, // (0,0) -> (0,1)
     0.5f, -0.5f, -0.5f,  1.0f, 1.0f, // (0,1) -> (1,1)
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f, // (0,0) -> (0,1)
    -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, // (1,1) -> (1,0)
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, // (1,0) -> (0,0)

    // Front face
    -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, // (1,1) -> (1,0)
     0.5f, -0.5f,  0.5f,  1.0f, 1.0f, // (0,1) -> (1,1)
     0.5f,  0.5f,  0.5f,  0.0f, 1.0f, // (0,0) -> (0,1)
     0.5f,  0.5f,  0.5f,  0.0f, 1.0f, // (0,0) -> (0,1)
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, // (1,0) -> (0,0)
    -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, // (1,1) -> (1,0)

    // Left face
    -0.5f,  0.5f,  0.5f,  1.0f, 1.0f, // (0,1) -> (1,1)
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, // (0,0) -> (0,1)
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, // (1,0) -> (0,0)
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, // (1,0) -> (0,0)
    -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, // (1,1) -> (1,0)
    -0.5f,  0.5f,  0.5f,  1.0f, 1.0f, // (0,1) -> (1,1)

    // Right face
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // (1,1) -> (1,0)
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, // (1,1) -> (0,0)
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f, // (1,0) -> (0,1)
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f, // (1,1) -> (0,0)
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f, // (1,1) -> (1,0)
     0.5f, -0.5f,  0.5f,  0.0f, 1.0f, // (1,0) -> (0,1)

    // Bottom face
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, // (1,0) -> (0,0)
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f, // (0,0) -> (0,1)
     0.5f, -0.5f,  0.5f,  1.0f, 1.0f, // (0,1) -> (1,1)
     0.5f, -0.5f,  0.5f,  1.0f, 1.0f, // (0,1) -> (1,1)
    -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, // (1,1) -> (1,0)
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, // (1,0) -> (0,0)

    // Top face
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, // (1,0) -> (0,0)
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f, // (0,1) -> (1,1)
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f, // (0,0) -> (0,1)
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f, // (0,1) -> (1,1)
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, // (1,0) -> (0,0)
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f  // (1,1) -> (1,0)
};

const std::vector<GLuint> cubeIndices = {
    // Back face
    0, 2, 1,  0, 3, 2,
    // Front face
    4, 6, 5,  4, 7, 6,
    // Left face
    8, 10, 9, 8, 11, 10,
    // Right face
    12, 14, 13, 12, 15, 14,
    // Bottom face
    16, 18, 17, 16, 19, 18,
    // Top face
    20, 22, 21, 20, 23, 22
};

// Глобальные переменные
GLFWwindow* window = nullptr;
Camera camera(glm::vec3(0.0f, 0.0f, 5.0f));
GLfloat deltaTime = 0.0f;
GLfloat lastFrame = 0.0f;

// Для мыши
bool firstMouse = true;
double lastX = 400, lastY = 300;

void processInput(GLFWwindow* window);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(800, 600, "Two Cubes with Textures", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Инициализация GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    glViewport(0, 0, 800, 600);

    // Инициализация InputManager
    InputManager::Initialize(window);

    // Инициализация ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // Загрузка шейдера
    Shader shader("res/shaders/default.vs", "res/shaders/default.frag");

    // Создание VAO, VBO, EBO
    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, cubeVertices.size() * sizeof(GLfloat), cubeVertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, cubeIndices.size() * sizeof(GLuint), cubeIndices.data(), GL_STATIC_DRAW);

    // Позиция
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void*)0);
    glEnableVertexAttribArray(0);

    /*
    // Нормаль
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 14 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);
    */



    // Текстурные координаты
    //glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 14 * sizeof(GLfloat), (void*)(6 * sizeof(GLfloat)));


    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);



    /*
    // Тангент
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 14 * sizeof(GLfloat), (void*)(8 * sizeof(GLfloat)));
    glEnableVertexAttribArray(3);

    // Битангент
    glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, 14 * sizeof(GLfloat), (void*)(11 * sizeof(GLfloat)));
    glEnableVertexAttribArray(4);
    */


    glBindVertexArray(0);

    // Загрузка текстуры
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

    // Включить отсечение граней
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    // Скрыть курсор и захватить его
   // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    while (!glfwWindowShouldClose(window))
    {
        GLfloat currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // ImGui window
        ImGui::Begin("Camera Info");
        ImGui::Text("Position: (%.2f, %.2f, %.2f)", camera.Position.x, camera.Position.y, camera.Position.z);
        ImGui::Text("Yaw: %.2f", camera.Yaw);
        ImGui::Text("Pitch: %.2f", camera.Pitch);
        ImGui::End();

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.Use();

        // Привязываем текстуру
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);
        shader.SetUniform1i("blocksTexture", 0);

        // Матрица проекции
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), 800.0f / 600.0f, 0.1f, 100.0f);
        shader.SetUniformMatrix4fv("projection", projection);

        // Матрица вида
        glm::mat4 view = camera.GetViewMatrix();
        shader.SetUniformMatrix4fv("view", view);

        glBindVertexArray(VAO);

        // Первый куб
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(-1.0f, 0.0f, 0.0f));
        shader.SetUniformMatrix4fv("model", model);
       // glDrawElements(GL_TRIANGLES, cubeIndices.size(), GL_UNSIGNED_INT, 0);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        /*
        // Второй куб
        model = glm::translate(glm::mat4(1.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        shader.SetUniformMatrix4fv("model", model);
        glDrawElements(GL_TRIANGLES, cubeIndices.size(), GL_UNSIGNED_INT, 0);
        */
        glBindVertexArray(0);

        // Render ImGui
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteTextures(1, &texture);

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