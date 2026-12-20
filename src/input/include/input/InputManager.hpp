#pragma once

#include <glm/glm.hpp>
#include <SDL3/SDL.h>

class InputManager
{
public:
    InputManager();
    ~InputManager();

    static void Initialize(SDL_Window* window);
    static void ProcessEvent(const SDL_Event* event);
    static void Update();

    static bool IsKeyPressed(int key);
    static bool IsKeyReleased(int key);
    static bool IsKeyDown(int key);
    static bool IsKeyUp(int key);

    static glm::vec2 GetMousePosition();
    static glm::vec2 GetMouseDelta();
    static float GetMouseWheelDelta();

    static bool IsMouseButtonDown(int button);
    static bool IsMouseButtonPressed(int button);
    static bool IsMouseButtonReleased(int button);

    static void SetMouseCursorVisible(bool visible);
    static void SetMouseCursorMode(int mode);

    static struct InputState GetInputState();

    static void UpdateCursorLock();
    static bool lockCursor;

protected:
    static bool keys[SDL_SCANCODE_COUNT];
    static bool prevKeys[SDL_SCANCODE_COUNT];

    static bool mouseButtons[8];
    static bool prevMouseButtons[8];

    static double currentMouseX;
    static double currentMouseY;
    static double mouseDeltaX;
    static double mouseDeltaY;

    static float mouseWheelDelta;
    static float mouseWheelCurrent;

    static SDL_Window* window;
};

struct InputState
{
    bool keys[SDL_SCANCODE_COUNT];
    bool keysPressed[SDL_SCANCODE_COUNT];
    bool keysReleased[SDL_SCANCODE_COUNT];

    bool mouseButtons[8];
    bool mouseButtonsPressed[8];
    bool mouseButtonsReleased[8];

    glm::vec2 mousePosition;
    glm::vec2 mouseDelta;
    float mouseWheelDelta;
};
