#pragma once

#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

#include "Camera.h"
#include "InputManager.h"
#include "renderer/Renderer.h"
#include "core/Camera.h"
#include "core/InputManager.h"
#include <world/chunk/ChunkInstance.h>
#include <world/chunk/generation/ChunkGenerator.h>
#include "world/chunk/rendering/ChunkMeshGenerator.h"
#include <world/World.h>
#include <world/block/BlocksManager.h>


class Game
{
private:
	int windowWidth = 800, windowHeight = 600;
public:
	bool Initialise(int width, int height);
	void Run();
	void Cleanup();
	Game();
private:
	bool InitIMGUI();
	bool InitWindow();
	bool InitBlocksManager();
private:
	void MainLoop();
private:
	GLFWwindow* window = nullptr;
	ImGuiIO io;
	Camera camera = Camera(glm::vec3(0.0f, 100.0f, 0.0f));
	GLfloat deltaTime = 0.0f;
	GLfloat lastFrame = 0.0f;

	Renderer m_renderer;
private:
	// temporarily here
	void ProcessInput(GLFWwindow* window);
	void WorldUpdateLoop();
	World m_world;
};
