#include <iostream>
#include <cmath>
#include <Windows.h>

#define GLEW_STATIC
#include <GL/glew.h>

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include <stdio.h>

#include "core/Game.h"

int main()
{
    Game game;
    if (game.Initialise(1200, 900, "Ya hz chto tut pisat"))
    {
        game.Run();
    }
    return 0;
}