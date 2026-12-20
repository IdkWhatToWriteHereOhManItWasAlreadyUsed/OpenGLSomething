#include <input/InputManager.hpp>
#include <cstring>

bool InputManager::keys[SDL_SCANCODE_COUNT] = { false };
bool InputManager::prevKeys[SDL_SCANCODE_COUNT] = { false };

bool InputManager::mouseButtons[8] = { false };
bool InputManager::prevMouseButtons[8] = { false };

double InputManager::currentMouseX = 0.0;
double InputManager::currentMouseY = 0.0;
double InputManager::mouseDeltaX = 0.0;
double InputManager::mouseDeltaY = 0.0;

float InputManager::mouseWheelDelta = 0.0f;
float InputManager::mouseWheelCurrent = 0.0f;

SDL_Window* InputManager::window = nullptr;

bool InputManager::lockCursor = false;

InputManager::InputManager()
{
    lockCursor = false;
}

InputManager::~InputManager()
{
}

void InputManager::Initialize(SDL_Window* win)
{
    window = win;
    int width = 0, height = 0;
    SDL_GetWindowSizeInPixels(window, &width, &height);

    float mx = 0.0f, my = 0.0f;
    SDL_GetMouseState(&mx, &my);
    currentMouseX = mx;
    currentMouseY = my;
    mouseDeltaX = 0.0;
    mouseDeltaY = 0.0;

    memset(keys, 0, sizeof(keys));
    memset(prevKeys, 0, sizeof(prevKeys));
    memset(mouseButtons, 0, sizeof(mouseButtons));
    memset(prevMouseButtons, 0, sizeof(prevMouseButtons));
}

void InputManager::ProcessEvent(const SDL_Event* event)
{
    switch (event->type)
    {
    case SDL_EVENT_KEY_DOWN:
    {
        const int scancode = event->key.scancode;
        if (scancode >= 0 && scancode < SDL_SCANCODE_COUNT)
            keys[scancode] = true;
        break;
    }
    case SDL_EVENT_KEY_UP:
    {
        const int scancode = event->key.scancode;
        if (scancode >= 0 && scancode < SDL_SCANCODE_COUNT)
            keys[scancode] = false;
        break;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    {
        const int button = event->button.button;
        if (button >= 0 && button < 8)
            mouseButtons[button] = true;
        break;
    }
    case SDL_EVENT_MOUSE_BUTTON_UP:
    {
        const int button = event->button.button;
        if (button >= 0 && button < 8)
            mouseButtons[button] = false;
        break;
    }
    case SDL_EVENT_MOUSE_MOTION:
    {
        currentMouseX = event->motion.x;
        currentMouseY = event->motion.y;
        mouseDeltaX += event->motion.xrel;
        mouseDeltaY -= event->motion.yrel;
        break;
    }
    case SDL_EVENT_MOUSE_WHEEL:
    {
        mouseWheelDelta += event->wheel.y;
        mouseWheelCurrent += event->wheel.y;
        break;
    }
    default:
        break;
    }
}

void InputManager::Update()
{
    memcpy(prevKeys, keys, sizeof(keys));
    memcpy(prevMouseButtons, mouseButtons, sizeof(mouseButtons));

    mouseWheelDelta = 0.0f;
}

glm::vec2 InputManager::GetMouseDelta()
{
    const glm::vec2 delta(static_cast<float>(mouseDeltaX), static_cast<float>(mouseDeltaY));
    mouseDeltaX = 0.0;
    mouseDeltaY = 0.0;
    return delta;
}

bool InputManager::IsKeyPressed(int key)
{
    if (key >= 0 && key < SDL_SCANCODE_COUNT)
        return keys[key] && !prevKeys[key];
    return false;
}

bool InputManager::IsKeyReleased(int key)
{
    if (key >= 0 && key < SDL_SCANCODE_COUNT)
        return !keys[key] && prevKeys[key];
    return false;
}

bool InputManager::IsKeyDown(int key)
{
    if (key >= 0 && key < SDL_SCANCODE_COUNT)
        return keys[key];
    return false;
}

bool InputManager::IsKeyUp(int key)
{
    if (key >= 0 && key < SDL_SCANCODE_COUNT)
        return !keys[key];
    return true;
}

glm::vec2 InputManager::GetMousePosition()
{
    return glm::vec2(static_cast<float>(currentMouseX), static_cast<float>(currentMouseY));
}

float InputManager::GetMouseWheelDelta()
{
    return mouseWheelDelta;
}

bool InputManager::IsMouseButtonDown(int button)
{
    if (button >= 0 && button < 8)
        return mouseButtons[button];
    return false;
}

bool InputManager::IsMouseButtonPressed(int button)
{
    if (button >= 0 && button < 8)
        return mouseButtons[button] && !prevMouseButtons[button];
    return false;
}

bool InputManager::IsMouseButtonReleased(int button)
{
    if (button >= 0 && button < 8)
        return !mouseButtons[button] && prevMouseButtons[button];
    return false;
}

void InputManager::SetMouseCursorVisible(bool visible)
{
    if (!window)
        return;

    if (visible)
    {
        SDL_SetWindowRelativeMouseMode(window, false);
        SDL_ShowCursor();
    }
    else
    {
        SDL_HideCursor();
        SDL_SetWindowRelativeMouseMode(window, true);
    }
}

void InputManager::SetMouseCursorMode(int mode)
{
    if (window)
        SDL_SetWindowRelativeMouseMode(window, mode != 0);
}

void InputManager::UpdateCursorLock()
{
    static bool prevCtrlState = false;
    bool currentCtrlState = IsKeyDown(SDL_SCANCODE_LCTRL) || IsKeyDown(SDL_SCANCODE_RCTRL);

    if (currentCtrlState && !prevCtrlState)
    {
        lockCursor = !lockCursor;
        SetMouseCursorVisible(!lockCursor);
    }

    prevCtrlState = currentCtrlState;
}

InputState InputManager::GetInputState()
{
    InputState state;

    memcpy(state.keys, keys, sizeof(keys));
    for (int i = 0; i < SDL_SCANCODE_COUNT; i++)
    {
        state.keysPressed[i] = keys[i] && !prevKeys[i];
        state.keysReleased[i] = !keys[i] && prevKeys[i];
    }

    memcpy(state.mouseButtons, mouseButtons, sizeof(mouseButtons));
    for (int i = 0; i < 8; i++)
    {
        state.mouseButtonsPressed[i] = mouseButtons[i] && !prevMouseButtons[i];
        state.mouseButtonsReleased[i] = !mouseButtons[i] && prevMouseButtons[i];
    }

    state.mousePosition = GetMousePosition();
    state.mouseDelta = GetMouseDelta();
    state.mouseWheelDelta = GetMouseWheelDelta();

    return state;
}
