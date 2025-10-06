
#include <cmath>
#include <memory>
#include <iostream>
#include <Windows.h>

#include <GL/glew.h>

#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_glfw.h"
#include "../imgui/imgui_impl_opengl3.h"

#define GL_SILENCE_DEPRECATION    

#include <GLFW/glfw3.h>
#include <SOIL.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "../renderer/Renderer.h"
#include "../renderer/Mesh.h"
#include "../player/Player.h"
#include "../world/World.h"

#include "Camera.h"
#include "InputManager.h"

class Game
{
public:
	Game();
	bool Initialise(int windth, int height, std::string title);
	void Run();
	bool running = false;
private:
	GLFWwindow* m_window = nullptr;
	InputManager m_inputManager;
	std::unique_ptr <ImGuiIO> m_inguiIO = nullptr;
	std::unique_ptr <ImGuiStyle> m_imguiStyle = nullptr;
private:
	GLfloat m_deltaTime = 0.0f;
	GLfloat m_lastFrame = 0.0f;

	GLuint m_width = 0, m_height = 0;
private:
	std::unique_ptr<Renderer> m_renderer = nullptr;
	std::unique_ptr<Camera> m_camera = nullptr;


	void MainLoop();
	void WorldUpdateLoop();

	// временно тут 
	void DoMovement();

	//Player player;
	void Cleanup();
private:
	World world;
	int renderDistance = 8;
};
