#define GLEW_STATIC

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <SOIL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include "core/Game.h"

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


/*
std::vector<Vertex> cubeVertices =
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

int main()
{
    Game game;
    if (game.Initialise(800, 600))
        game.Run();
    game.Cleanup();

    return 0;
}
